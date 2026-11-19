/* Test generic embedded lists.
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

#include "EList_defs.hh"
#include <array>
#include <cstddef>
#include <exception>
#include <iostream>
#include <new>

namespace I = Parma_Polyhedra_Library::Implementation;

namespace {

/* @verifies PPL-SPEC-000637
   @verifies PPL-SPEC-000640
   @verifies PPL-SPEC-000646
   @verifies PPL-SPEC-000647
   @verifies PPL-SPEC-000648
   @verifies PPL-SPEC-000649 */
struct alignas(64) Node : I::Doubly_Linked_Object {
  unsigned value;
  unsigned& destroyed;

  /* @verifies PPL-SPEC-000637
     @verifies PPL-SPEC-000640
     @verifies PPL-SPEC-000646
     @verifies PPL-SPEC-000647
     @verifies PPL-SPEC-000648
     @verifies PPL-SPEC-000649 */
  Node(unsigned v, unsigned& count) : value(v), destroyed(count) {
  }

  /* @verifies PPL-SPEC-000637
     @verifies PPL-SPEC-000640
     @verifies PPL-SPEC-000646
     @verifies PPL-SPEC-000647
     @verifies PPL-SPEC-000648
     @verifies PPL-SPEC-000649 */
  ~Node() {
    ++destroyed;
  }

  /* @verifies PPL-SPEC-000637
     @verifies PPL-SPEC-000640
     @verifies PPL-SPEC-000646
     @verifies PPL-SPEC-000647
     @verifies PPL-SPEC-000648
     @verifies PPL-SPEC-000649 */
  bool
  OK() const {
    return true;
  }
};

/* @verifies PPL-SPEC-000637
   @verifies PPL-SPEC-000640
   @verifies PPL-SPEC-000646
   @verifies PPL-SPEC-000647
   @verifies PPL-SPEC-000648
   @verifies PPL-SPEC-000649 */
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

/*! @verifies PPL-SPEC-000646 Checks owner destruction releases remaining
   over-aligned nodes exactly once.
    @verifies PPL-SPEC-000647 Checks exact positional insertion identities and
   independent list order.
    @verifies PPL-SPEC-000648 Checks erasure successors and transfer without
   premature deletion.
    @verifies PPL-SPEC-000649 Checks mutable/const forward/reverse ranges.
*/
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
  bool ok = &*i1 == one && &*i2 == two && &*i3 == three && &*i4 == four &&
            node_order(*list, std::array<unsigned, 4>{{1, 2, 3, 4}}) &&
            destroyed == 0;
  ok = list->erase(i1) == i2 && ok;
  ok = list->erase(i4) == list->end() && ok;
  // Erase detaches; ownership of the detached node returns to this test.
  delete one;
  delete four;
  ok = destroyed == 2 && node_order(*list, std::array<unsigned, 2>{{2, 3}}) &&
       ok;
  list->~List();
  return ok && destroyed == 4;
}

/*! @verifies PPL-SPEC-000646 Checks surviving heap-node ownership on
   destruction.
    @verifies PPL-SPEC-000647 Checks front/back insertion and singleton reuse.
    @verifies PPL-SPEC-000648 Checks first/interior/last erasure and empty
   reuse.
    @verifies PPL-SPEC-000649 Checks exact forward/reverse range identities.
*/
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
    ok = list.empty() && list.begin() == list.end() && list.OK() &&
         destroyed == 3 && ok;
    list.insert(list.end(), *new Node(4, destroyed));
    ok = node_order(list, std::array<unsigned, 1>{{4}}) && ok;
  }
  return ok && destroyed == 4;
}

/*! @verifies PPL-SPEC-000637 Checks retained typed node identities and
   nonowning iterator copies.
    @verifies PPL-SPEC-000640 Checks mutable/const postfix old positions and
   valid end-to-last retreat.
    @verifies PPL-SPEC-000646 Checks list destruction retains exact node
   ownership.
    @verifies PPL-SPEC-000649 Checks owning-list endpoints and traversal.
*/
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
    ok = first->value == 1 && second->value == 2 && third->value == 3 &&
         current == list.end() && destroyed == 0;
    // Postdecrement from end returns the old sentinel, which is compared
    // but never dereferenced, and moves current onto a real node.
    const List::iterator old_end = current--;
    ok = old_end == list.end() && current == third && ok;
    const List::iterator old_third = current--;
    const List::iterator old_second = current--;
    ok = old_third == third && old_second == second && current == first &&
         node_order(list, std::array<unsigned, 3>{{1, 2, 3}}) && ok;
    const List& observed = list;
    List::const_iterator read = observed.begin();
    List::const_iterator before = read++;
    ok = before->value == 1 && read->value == 2 && ok;
    read = observed.end();
    const List::const_iterator sentinel = read--;
    ok = sentinel == observed.end() && read->value == 3 && list.OK() &&
         destroyed == 0 && ok;
  }
  return ok && destroyed == 3;
}

} // namespace

/*!
  \brief Run the embeddedlistlegacy1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000637
  @verifies PPL-SPEC-000640
  @verifies PPL-SPEC-000646
  @verifies PPL-SPEC-000647
  @verifies PPL-SPEC-000648
  @verifies PPL-SPEC-000649
*/
int
main() {
  struct Test {
    const char* name;
    bool (*run)();
  };

  const Test tests[] = {
    {"embedded_insert_and_erase", embedded_insert_and_erase},
    {"embedded_push_and_singleton", embedded_push_and_singleton},
    {"embedded_postfix_traversal_preserves_old_positions_and_ownership",
     embedded_postfix_traversal_preserves_old_positions_and_ownership}};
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
