/* Test generic pending and embedded lists.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . */

#include "ppl-config.h"
#include "Handler_defs.hh"
#include "Pending_List_defs.hh"
#include <array>
#include <cstddef>
#include <exception>
#include <iostream>
#include <new>

namespace I = Parma_Polyhedra_Library::Implementation;
namespace W = I::Watchdog;

namespace {

struct Integer_Traits {
  typedef unsigned Threshold;

  static bool less_than(Threshold x, Threshold y) {
    return x < y;
  }
};

// A list needs only link alignment; its separately allocated nodes may need
// stronger alignment.  The placement below meets the list's actual contract.
struct alignas(64) Aligned_Threshold {
  unsigned value;
};

struct Aligned_Traits {
  typedef Aligned_Threshold Threshold;

  static bool less_than(const Threshold& x, const Threshold& y) {
    return x.value < y.value;
  }
};

bool
empty_integer_list() {
  W::Pending_List<Integer_Traits> list;
  return list.empty() && list.begin() == list.end() && list.OK();
}

bool
empty_overaligned_threshold_list() {
  typedef W::Pending_List<Aligned_Traits> List;
  static_assert(alignof(List) < alignof(Aligned_Threshold),
                "The node must require stronger alignment than its list.");
  alignas(64) unsigned char storage[sizeof(List) + 64];
  List* const list = new (static_cast<void*>(storage + alignof(List))) List;
  const bool ok = list->empty() && list->begin() == list->end() && list->OK();
  list->~List();
  return ok;
}

// These tests use generic lists directly even on systems without timers.
class Counting_Handler : public W::Handler {
public:
  explicit Counting_Handler(unsigned& count) : count_(count) {
  }

  void act() const override {
    ++count_;
  }

private:
  unsigned& count_;
};

struct alignas(64) Node : I::Doubly_Linked_Object {
  unsigned value;
  unsigned& destroyed;

  Node(unsigned v, unsigned& count) : value(v), destroyed(count) {
  }

  ~Node() {
    ++destroyed;
  }

  bool OK() const {
    return true;
  }
};

template <typename List, std::size_t N>
bool
node_order(const List& list, const std::array<unsigned, N>& expected) {
  typename List::const_iterator i = list.begin();
  for (unsigned value : expected) {
    if (i == list.end() || i->value != value) {
      return false;
    }
    ++i;
  }
  if (i != list.end()) {
    return false;
  }
  // Starting at end() is valid: decrement follows the sentinel's base link
  // before dereferencing an actual element.
  for (std::size_t n = N; n != 0; --n) {
    --i;
    if (i->value != expected[n - 1]) {
      return false;
    }
  }
  return i == list.begin() && list.OK();
}

bool
embedded_insert_and_erase() {
  typedef I::EList<Node> List;
  static_assert(alignof(List) < alignof(Node),
                "Exercise separate list and node alignment.");
  unsigned destroyed = 0;
  alignas(64) unsigned char storage[sizeof(List) + 64];
  List* const list = new (static_cast<void*>(storage + alignof(List))) List;
  Node* const two = new Node(2, destroyed);
  Node* const four = new Node(4, destroyed);
  Node* const one = new Node(1, destroyed);
  Node* const three = new Node(3, destroyed);
  List::iterator i2 = list->insert(list->end(), *two);
  List::iterator i4 = list->insert(list->end(), *four);
  List::iterator i1 = list->insert(list->begin(), *one);
  List::iterator i3 = list->insert(i4, *three);
  bool ok = &*i1 == one && &*i2 == two && &*i3 == three && &*i4 == four
    && node_order(*list, std::array<unsigned, 4>{{1, 2, 3, 4}})
    && destroyed == 0;
  ok = list->erase(i1) == i2 && ok;
  ok = list->erase(i4) == list->end() && ok;
  // Erase detaches; ownership of the detached node returns to this test.
  delete one;
  delete four;
  ok = destroyed == 2
    && node_order(*list, std::array<unsigned, 2>{{2, 3}}) && ok;
  list->~List();
  return ok && destroyed == 4;
}

bool
embedded_push_and_singleton() {
  unsigned destroyed = 0;
  bool ok;
  {
    I::EList<Node> list;
    list.push_back(*new Node(2, destroyed));
    list.push_front(*new Node(1, destroyed));
    list.push_back(*new Node(3, destroyed));
    ok = node_order(list, std::array<unsigned, 3>{{1, 2, 3}});
    I::EList<Node>::iterator i = list.begin();
    Node* const first = &*i;
    i = list.erase(i);
    delete first;
    Node* const second = &*i;
    i = list.erase(i);
    delete second;
    ok = node_order(list, std::array<unsigned, 1>{{3}}) && ok;
    Node* const third = &*i;
    ok = list.erase(i) == list.end() && ok;
    delete third;
    ok = list.empty() && list.begin() == list.end() && list.OK()
      && destroyed == 3 && ok;
    list.insert(list.end(), *new Node(4, destroyed));
    ok = node_order(list, std::array<unsigned, 1>{{4}}) && ok;
  }
  return ok && destroyed == 4;
}

template <typename List, std::size_t N>
bool
pending_order(List& list, const std::array<unsigned, N>& expected) {
  typename List::iterator i = list.begin();
  for (unsigned value : expected) {
    if (i == list.end() || i->deadline().value != value) {
      return false;
    }
    ++i;
  }
  if (i != list.end()) {
    return false;
  }
  for (std::size_t n = N; n != 0; --n) {
    --i;
    if (i->deadline().value != expected[n - 1]) {
      return false;
    }
  }
  return i == list.begin() && list.OK();
}

bool
pending_sorted_recycling_and_references() {
  typedef W::Pending_List<Aligned_Traits> List;
  unsigned called1 = 0;
  unsigned called2 = 0;
  const Counting_Handler handler1(called1), handler2(called2);
  bool expired1 = false;
  bool expired2 = false;
  List list;
  const Aligned_Threshold ten = {10};
  const Aligned_Threshold twenty = {20};
  const Aligned_Threshold thirty = {30};
  const Aligned_Threshold forty = {40};
  List::iterator i30 = list.insert(thirty, handler1, expired1);
  List::iterator i10 = list.insert(ten, handler1, expired1);
  List::iterator old20 = list.insert(twenty, handler1, expired1);
  List::iterator new20 = list.insert(twenty, handler2, expired2);
  List::iterator i = list.begin();
  const bool first_is_ten = i == i10;
  List::iterator first20 = ++i;
  List::iterator second20 = ++i;
  const bool last_is_thirty = ++i == i30;
  // Equal deadlines need not have any particular relative insertion order.
  bool ok = first_is_ten && last_is_thirty && ++i == list.end()
    && ((first20 == old20 && second20 == new20)
        || (first20 == new20 && second20 == old20))
    && pending_order(list, std::array<unsigned, 4>{{10, 20, 20, 30}})
    && &old20->handler() == &handler1 && &new20->handler() == &handler2
    && &old20->expired_flag() == &expired1
    && &new20->expired_flag() == &expired2;
  // The free list owns erased nodes until reuse or list destruction.
  const void* const recycled_address = &*new20;
  List::iterator expected_next = new20;
  ++expected_next;
  ok = list.erase(new20) == expected_next && ok;
  List::iterator i40 = list.insert(forty, handler1, expired1);
  ok = &*i40 == recycled_address && &i40->handler() == &handler1
    && &i40->expired_flag() == &expired1
    && pending_order(list, std::array<unsigned, 4>{{10, 20, 30, 40}}) && ok;
  i40->handler().act();
  i40->expired_flag() = true;
  ok = called1 == 1 && called2 == 0 && expired1 && !expired2 && ok;
  while (!list.empty()) {
    list.erase(list.begin());
  }
  ok = list.OK() && list.begin() == list.end() && ok;
  List::iterator reused = list.insert(twenty, handler2, expired2);
  ok = &reused->handler() == &handler2
    && &reused->expired_flag() == &expired2
    && pending_order(list, std::array<unsigned, 1>{{20}}) && ok;
  reused->handler().act();
  reused->expired_flag() = true;
  return ok && called1 == 1 && called2 == 1 && expired1 && expired2;
}

struct Counted_Threshold {
  static unsigned live;
  static unsigned constructed;
  static unsigned destroyed;
  unsigned value;

  explicit Counted_Threshold(unsigned v) : value(v) {
    ++live;
    ++constructed;
  }

  Counted_Threshold(const Counted_Threshold& other) : value(other.value) {
    ++live;
    ++constructed;
  }

  Counted_Threshold& operator=(const Counted_Threshold&) = default;

  ~Counted_Threshold() {
    --live;
    ++destroyed;
  }
};

unsigned Counted_Threshold::live = 0;
unsigned Counted_Threshold::constructed = 0;
unsigned Counted_Threshold::destroyed = 0;

struct Counted_Traits {
  typedef Counted_Threshold Threshold;

  static bool less_than(const Threshold& x, const Threshold& y) {
    return x.value < y.value;
  }
};

bool
pending_active_and_free_destruction() {
  unsigned called = 0;
  const Counting_Handler handler(called);
  bool expired = false;
  bool ok;
  Counted_Threshold::constructed = 0;
  Counted_Threshold::destroyed = 0;
  {
    const Counted_Threshold ten(10), twenty(20), thirty(30);
    {
      W::Pending_List<Counted_Traits> list;
      auto i10 = list.insert(ten, handler, expired);
      auto i20 = list.insert(twenty, handler, expired);
      list.insert(thirty, handler, expired);
      ok = Counted_Threshold::live == 6
        && Counted_Threshold::constructed == 6
        && Counted_Threshold::destroyed == 0;
      list.erase(i10);
      list.erase(i20);
      ok = Counted_Threshold::live == 6
        && Counted_Threshold::destroyed == 0 && list.OK() && ok;
      // Reassignment reuses one free element, without constructing a threshold.
      i10 = list.insert(ten, handler, expired);
      ok = i10->deadline().value == 10
        && Counted_Threshold::constructed == 6
        && Counted_Threshold::destroyed == 0 && list.OK() && ok;
      // Destruction must release two active elements and one free element.
    }
    ok = Counted_Threshold::live == 3
      && Counted_Threshold::destroyed == 3 && ok;
  }
  return ok && Counted_Threshold::live == 0
    && Counted_Threshold::constructed == 6
    && Counted_Threshold::destroyed == 6 && called == 0 && !expired;
}

struct Test {
  const char* name;
  bool (*run)();
};


bool
embedded_postfix_traversal_preserves_old_positions_and_ownership() {
  using List = I::EList<Node>;
  unsigned destroyed = 0;
  bool ok;
  {
    List list;
    list.push_back(*new Node(1, destroyed));
    list.push_back(*new Node(2, destroyed));
    list.push_back(*new Node(3, destroyed));
    List::iterator current = list.begin();
    List::iterator first = current++;
    List::iterator second = current++;
    List::iterator third = current++;
    ok = first->value == 1 && second->value == 2 && third->value == 3
      && current == list.end() && destroyed == 0;
    // Postdecrement from end returns the old sentinel, which is compared
    // but never dereferenced, and moves current onto a real node.
    const List::iterator old_end = current--;
    ok = old_end == list.end() && current == third && ok;
    const List::iterator old_third = current--;
    const List::iterator old_second = current--;
    ok = old_third == third && old_second == second && current == first
      && node_order(list, std::array<unsigned, 3>{{1, 2, 3}}) && ok;
    const List& observed = list;
    List::const_iterator read = observed.begin();
    List::const_iterator before = read++;
    ok = before->value == 1 && read->value == 2 && ok;
    read = observed.end();
    const List::const_iterator sentinel = read--;
    ok = sentinel == observed.end() && read->value == 3
      && list.OK() && destroyed == 0 && ok;
  }
  return ok && destroyed == 3;
}

} // namespace

int
main() {
  const Test tests[] = {
    {"empty_integer_list", empty_integer_list},
    {"empty_overaligned_threshold_list", empty_overaligned_threshold_list},
    {"embedded_insert_and_erase", embedded_insert_and_erase},
    {"embedded_push_and_singleton", embedded_push_and_singleton},
    {"embedded_postfix_traversal_preserves_old_positions_and_ownership",
     embedded_postfix_traversal_preserves_old_positions_and_ownership},
    {"pending_sorted_recycling_and_references",
     pending_sorted_recycling_and_references},
    {"pending_active_and_free_destruction", pending_active_and_free_destruction},
  };
  bool all_ok = true;
  for (const Test& test : tests) {
    bool ok = false;
    try {
      ok = test.run();
    }
    catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    }
    std::cout << (ok ? "PASS: " : "FAIL: ") << test.name << '\n';
    all_ok = ok && all_ok;
  }
  return all_ok ? 0 : 1;
}
