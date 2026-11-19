/* Test generic pending lists.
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
site: https://bugseng.com/ppl . */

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

/* @verifies PPL-SPEC-000806
   @verifies PPL-SPEC-000812
   @verifies PPL-SPEC-000813 */
struct Integer_Traits {
  typedef unsigned Threshold;

  /* @verifies PPL-SPEC-000806 */
  static bool
  less_than(Threshold x, Threshold y) {
    return x < y;
  }
};

// A list needs only link alignment; its separately allocated nodes may need
// stronger alignment.  The placement below meets the list's actual contract.
/* @verifies PPL-SPEC-000801
   @verifies PPL-SPEC-000806
   @verifies PPL-SPEC-000807
   @verifies PPL-SPEC-000808
   @verifies PPL-SPEC-000809
   @verifies PPL-SPEC-000810
   @verifies PPL-SPEC-000811
   @verifies PPL-SPEC-000812 */
struct alignas(64) Aligned_Threshold {
  unsigned value;
};

/* @verifies PPL-SPEC-000801
   @verifies PPL-SPEC-000806
   @verifies PPL-SPEC-000807
   @verifies PPL-SPEC-000808
   @verifies PPL-SPEC-000809
   @verifies PPL-SPEC-000810
   @verifies PPL-SPEC-000811
   @verifies PPL-SPEC-000812 */
struct Aligned_Traits {
  typedef Aligned_Threshold Threshold;

  /* @verifies PPL-SPEC-000806 */
  static bool
  less_than(const Threshold& x, const Threshold& y) {
    return x.value < y.value;
  }
};

/*! @verifies PPL-SPEC-000806 Checks ordered pending-event ownership,
   alignment, exact reference identities and the selected lifecycle behavior.
    @verifies PPL-SPEC-000812
    @verifies PPL-SPEC-000813
*/
bool
empty_integer_list() {
  W::Pending_List<Integer_Traits> list;
  return list.empty() && list.begin() == list.end() && list.OK();
}

/*! @verifies PPL-SPEC-000801 Checks ordered pending-event ownership,
   alignment, exact reference identities and the selected lifecycle behavior.
    @verifies PPL-SPEC-000806
    @verifies PPL-SPEC-000812
*/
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
/* @verifies PPL-SPEC-000806
   @verifies PPL-SPEC-000807
   @verifies PPL-SPEC-000808
   @verifies PPL-SPEC-000809
   @verifies PPL-SPEC-000810
   @verifies PPL-SPEC-000811
   @verifies PPL-SPEC-000812 */
class Counting_Handler : public W::Handler {
public:
  /* @verifies PPL-SPEC-000806
     @verifies PPL-SPEC-000807
     @verifies PPL-SPEC-000808
     @verifies PPL-SPEC-000809
     @verifies PPL-SPEC-000810
     @verifies PPL-SPEC-000811
     @verifies PPL-SPEC-000812 */
  explicit Counting_Handler(unsigned& count) : count_(count) {
  }

  /* @verifies PPL-SPEC-000807
     @verifies PPL-SPEC-000808
     @verifies PPL-SPEC-000809
     @verifies PPL-SPEC-000810
     @verifies PPL-SPEC-000811
     @verifies PPL-SPEC-000812 */
  void
  act() const override {
    ++count_;
  }

private:
  unsigned& count_;
};

/* @verifies PPL-SPEC-000807
   @verifies PPL-SPEC-000808
   @verifies PPL-SPEC-000809
   @verifies PPL-SPEC-000810
   @verifies PPL-SPEC-000811
   @verifies PPL-SPEC-000812 */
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

/*! @verifies PPL-SPEC-000807 Checks ordered pending-event ownership,
   alignment, exact reference identities and the selected lifecycle behavior.
    @verifies PPL-SPEC-000808
    @verifies PPL-SPEC-000809
    @verifies PPL-SPEC-000810
    @verifies PPL-SPEC-000811
    @verifies PPL-SPEC-000812
*/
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
  bool ok = first_is_ten && last_is_thirty && ++i == list.end() &&
            ((first20 == old20 && second20 == new20) ||
             (first20 == new20 && second20 == old20)) &&
            pending_order(list, std::array<unsigned, 4>{{10, 20, 20, 30}}) &&
            &old20->handler() == &handler1 &&
            &new20->handler() == &handler2 &&
            &old20->expired_flag() == &expired1 &&
            &new20->expired_flag() == &expired2;
  // The free list owns erased nodes until reuse or list destruction.
  const void* const recycled_address = &*new20;
  List::iterator expected_next = new20;
  ++expected_next;
  ok = list.erase(new20) == expected_next && ok;
  List::iterator i40 = list.insert(forty, handler1, expired1);
  ok = &*i40 == recycled_address && &i40->handler() == &handler1 &&
       &i40->expired_flag() == &expired1 &&
       pending_order(list, std::array<unsigned, 4>{{10, 20, 30, 40}}) && ok;
  i40->handler().act();
  i40->expired_flag() = true;
  ok = called1 == 1 && called2 == 0 && expired1 && !expired2 && ok;
  while (!list.empty()) {
    list.erase(list.begin());
  }
  ok = list.OK() && list.begin() == list.end() && ok;
  List::iterator reused = list.insert(twenty, handler2, expired2);
  ok = &reused->handler() == &handler2 &&
       &reused->expired_flag() == &expired2 &&
       pending_order(list, std::array<unsigned, 1>{{20}}) && ok;
  reused->handler().act();
  reused->expired_flag() = true;
  return ok && called1 == 1 && called2 == 1 && expired1 && expired2;
}

/* @verifies PPL-SPEC-000806
   @verifies PPL-SPEC-000810
   @verifies PPL-SPEC-000812 */
struct Counted_Threshold {
  static unsigned live;
  static unsigned constructed;
  static unsigned destroyed;
  unsigned value;

  /* @verifies PPL-SPEC-000806
     @verifies PPL-SPEC-000810
     @verifies PPL-SPEC-000812 */
  explicit Counted_Threshold(unsigned v) : value(v) {
    ++live;
    ++constructed;
  }

  /* @verifies PPL-SPEC-000806
     @verifies PPL-SPEC-000810
     @verifies PPL-SPEC-000812 */
  Counted_Threshold(const Counted_Threshold& other) : value(other.value) {
    ++live;
    ++constructed;
  }

  /* @verifies PPL-SPEC-000806
     @verifies PPL-SPEC-000810
     @verifies PPL-SPEC-000812 */
  Counted_Threshold&
  operator=(const Counted_Threshold&) = default;

  /* @verifies PPL-SPEC-000806
     @verifies PPL-SPEC-000810
     @verifies PPL-SPEC-000812 */
  ~Counted_Threshold() {
    --live;
    ++destroyed;
  }
};

unsigned Counted_Threshold::live = 0;
unsigned Counted_Threshold::constructed = 0;
unsigned Counted_Threshold::destroyed = 0;

/* @verifies PPL-SPEC-000806
   @verifies PPL-SPEC-000810
   @verifies PPL-SPEC-000812 */
struct Counted_Traits {
  typedef Counted_Threshold Threshold;

  /* @verifies PPL-SPEC-000806 */
  static bool
  less_than(const Threshold& x, const Threshold& y) {
    return x.value < y.value;
  }
};

/*! @verifies PPL-SPEC-000806 Checks ordered pending-event ownership,
   alignment, exact reference identities and the selected lifecycle behavior.
    @verifies PPL-SPEC-000810
    @verifies PPL-SPEC-000812
*/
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
      ok = Counted_Threshold::live == 6 &&
           Counted_Threshold::constructed == 6 &&
           Counted_Threshold::destroyed == 0;
      list.erase(i10);
      list.erase(i20);
      ok = Counted_Threshold::live == 6 &&
           Counted_Threshold::destroyed == 0 && list.OK() && ok;
      // Reassignment reuses one free element, without constructing a
      // threshold.
      i10 = list.insert(ten, handler, expired);
      ok = i10->deadline().value == 10 &&
           Counted_Threshold::constructed == 6 &&
           Counted_Threshold::destroyed == 0 && list.OK() && ok;
      // Destruction must release two active elements and one free element.
    }
    ok =
      Counted_Threshold::live == 3 && Counted_Threshold::destroyed == 3 && ok;
  }
  return ok && Counted_Threshold::live == 0 &&
         Counted_Threshold::constructed == 6 &&
         Counted_Threshold::destroyed == 6 && called == 0 && !expired;
}

/*!
  \brief Run the pendinglist1 contract controls and report their outcome.
  @verifies PPL-SPEC-000801
  @verifies PPL-SPEC-000806
  @verifies PPL-SPEC-000807
  @verifies PPL-SPEC-000808
  @verifies PPL-SPEC-000809
  @verifies PPL-SPEC-000810
  @verifies PPL-SPEC-000811
  @verifies PPL-SPEC-000812
  @verifies PPL-SPEC-000813
*/
struct Test {
  const char* name;
  bool (*run)();
};

} // namespace

/*!
  \brief Run the pendinglist1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000801
  @verifies PPL-SPEC-000806
  @verifies PPL-SPEC-000807
  @verifies PPL-SPEC-000808
  @verifies PPL-SPEC-000809
  @verifies PPL-SPEC-000810
  @verifies PPL-SPEC-000811
  @verifies PPL-SPEC-000812
  @verifies PPL-SPEC-000813
*/
int
main() {
  const Test tests[] = {
    {"empty_integer_list", empty_integer_list},
    {"empty_overaligned_threshold_list", empty_overaligned_threshold_list},
    {"pending_sorted_recycling_and_references",
     pending_sorted_recycling_and_references},
    {"pending_active_and_free_destruction",
     pending_active_and_free_destruction},
  };
  bool all_ok = true;
  for (const Test& test : tests) {
    bool ok = false;
    try {
      ok = test.run();
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    }
    std::cout << (ok ? "PASS: " : "FAIL: ") << test.name << '\n';
    all_ok = ok && all_ok;
  }
  return all_ok ? 0 : 1;
}
