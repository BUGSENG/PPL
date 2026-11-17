/* Read-only bidirectional iterator adapter tests.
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

#include "ppl_test.hh"
#include <concepts>
#include <iterator>
#include <type_traits>

namespace {

/*!
  @verifies PPL-SPEC-001382
  @verifies PPL-SPEC-001595
  @verifies PPL-SPEC-001596
  @verifies PPL-SPEC-001597
*/
using Domain = Pointset_Powerset<C_Polyhedron>;
/*!
  @verifies PPL-SPEC-001595
  @verifies PPL-SPEC-001596
*/
using Iterator = decltype(std::declval<Domain&>().begin());
/*!
  @verifies PPL-SPEC-001382
  @verifies PPL-SPEC-001595
  @verifies PPL-SPEC-001596
  @verifies PPL-SPEC-001597
*/
using Const_Iterator = decltype(std::declval<const Domain&>().begin());

/*!
  @verifies PPL-SPEC-001382
  @verifies PPL-SPEC-001595
  @verifies PPL-SPEC-001596
  @verifies PPL-SPEC-001597
*/
Domain
values() {
  Domain result(1, EMPTY);
  for (int n = 0; n < 3; ++n) {
    C_Polyhedron value(1);
    value.add_constraint(Variable(0) == n);
    result.add_disjunct(value);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001382
  @verifies PPL-SPEC-001595
  @verifies PPL-SPEC-001596
  @verifies PPL-SPEC-001597
*/
template <typename Position>
bool
has_value(Position pos, int n) {
  C_Polyhedron expected(1);
  expected.add_constraint(Variable(0) == n);
  return pos->pointset() == expected && &*pos == pos.operator->();
}

/*! @verifies PPL-SPEC-001595 */
bool
types_and_position_value_operations() {
  using Value = Domain::value_type;
  using Traits = std::iterator_traits<std::list<Value>::const_iterator>;
  static_assert(std::bidirectional_iterator<Iterator>);
  static_assert(std::bidirectional_iterator<Const_Iterator>);
  static_assert(std::is_same_v<Iterator::value_type, Traits::value_type>);
  static_assert(
    std::is_same_v<Iterator::iterator_category, Traits::iterator_category>);
  static_assert(
    std::is_same_v<Iterator::difference_type, Traits::difference_type>);
  static_assert(std::is_same_v<Iterator::pointer, Traits::pointer>);
  static_assert(std::is_same_v<Iterator::reference, Traits::reference>);
  static_assert(
    std::is_same_v<Const_Iterator::value_type, Traits::value_type>);
  static_assert(std::is_same_v<Const_Iterator::iterator_category,
                               Traits::iterator_category>);
  static_assert(
    std::is_same_v<Const_Iterator::difference_type, Traits::difference_type>);
  static_assert(std::is_same_v<Const_Iterator::pointer, Traits::pointer>);
  static_assert(std::is_same_v<Const_Iterator::reference, Traits::reference>);
  static_assert(std::is_convertible_v<Iterator, Const_Iterator>);
  static_assert(!std::is_convertible_v<Const_Iterator, Iterator>);
  Domain sequence = values();
  Iterator singular, copied_singular(singular), pos;
  if (&(pos = sequence.begin()) != &pos || !has_value(pos, 0) ||
      &(copied_singular = pos) != &copied_singular ||
      copied_singular != pos || &(pos = pos) != &pos) {
    return false;
  }
  Const_Iterator converted(pos), blank, copied_blank(blank);
  return &(blank = converted) == &blank &&
         &(copied_blank = blank) == &copied_blank &&
         copied_blank == converted && has_value(copied_blank, 0) &&
         &(blank = blank) == &blank && has_value(blank, 0);
}

/*! @verifies PPL-SPEC-001595
    @verifies PPL-SPEC-001596 */
bool
const_access_preserves_element_identity_and_lifetime() {
  static_assert(
    std::is_const_v<
      std::remove_reference_t<decltype(*std::declval<Iterator>())>>);
  static_assert(std::is_const_v<std::remove_pointer_t<
                  decltype(std::declval<Iterator>().operator->())>>);
  static_assert(
    std::is_const_v<
      std::remove_reference_t<decltype(*std::declval<Const_Iterator>())>>);
  static_assert(std::is_const_v<std::remove_pointer_t<
                  decltype(std::declval<Const_Iterator>().operator->())>>);
  Domain sequence = values();
  const Domain::value_type* first = &*sequence.begin();
  {
    Iterator pos(sequence.begin()), copied(pos);
    Const_Iterator converted(pos), assigned;
    assigned = copied;
    if (&*pos != first || &*copied != first || &*converted != first ||
        assigned.operator->() != first || !has_value(assigned, 0)) {
      return false;
    }
  }
  int n = 0;
  for (auto pos = sequence.begin(); pos != sequence.end(); ++pos, ++n) {
    if (!has_value(pos, n)) {
      return false;
    }
  }
  return n == 3 && &*sequence.begin() == first && sequence.OK();
}

/*! @verifies PPL-SPEC-001597 */
bool
mutable_and_constant_prefix_postfix_and_mixed_equality() {
  Domain sequence = values();
  auto pos = sequence.begin();
  auto old = pos++;
  if (!has_value(old, 0) || !has_value(pos, 1) || &++pos != &pos ||
      !has_value(pos, 2)) {
    return false;
  }
  old = pos--;
  if (!has_value(old, 2) || !has_value(pos, 1) || &--pos != &pos ||
      !has_value(pos, 0)) {
    return false;
  }
  Const_Iterator constant(pos);
  if (!(pos == constant) || !(constant == pos) || pos != constant ||
      constant != pos) {
    return false;
  }
  auto previous = constant++;
  if (!has_value(previous, 0) || !has_value(constant, 1) || pos == constant ||
      constant == pos || !(pos != constant) || !(constant != pos)) {
    return false;
  }
  if (&++constant != &constant || !has_value(constant, 2)) {
    return false;
  }
  previous = constant--;
  return has_value(previous, 2) && has_value(constant, 1) &&
         &--constant == &constant && has_value(constant, 0);
}

/*! @verifies PPL-SPEC-001597 */
bool
standard_distance_reverse_and_end_decrement() {
  Domain sequence = values();
  const Domain& constant(sequence);
  if (std::distance(sequence.begin(), sequence.end()) != 3 ||
      std::distance(constant.begin(), constant.end()) != 3) {
    return false;
  }
  auto last = sequence.end();
  auto constant_last = constant.end();
  if (!has_value(--last, 2) || !has_value(--constant_last, 2)) {
    return false;
  }
  int n = 2;
  for (auto pos = sequence.rbegin(); pos != sequence.rend(); ++pos, --n) {
    if (!has_value(pos, n)) {
      return false;
    }
  }
  if (n != -1) {
    return false;
  }
  n = 2;
  for (auto pos = constant.rbegin(); pos != constant.rend(); ++pos, --n) {
    if (!has_value(pos, n)) {
      return false;
    }
  }
  return n == -1 && sequence.size() == 3 && sequence.OK();
}

/*! @verifies PPL-SPEC-001595
    @verifies PPL-SPEC-001382 */
bool
retained_positions_survive_unrelated_list_erasure() {
  Domain sequence = values();
  auto first = sequence.begin(), middle = first;
  ++middle;
  auto last = middle;
  ++last;
  Const_Iterator constant_first(first), constant_last(last);
  const auto successor = sequence.drop_disjunct(middle);
  return successor == last && constant_last == successor &&
         constant_first == first && has_value(first, 0) &&
         has_value(last, 2) && sequence.size() == 2 && sequence.OK();
}
} // namespace

BEGIN_MAIN
DO_TEST(types_and_position_value_operations);
DO_TEST(const_access_preserves_element_identity_and_lifetime);
DO_TEST(mutable_and_constant_prefix_postfix_and_mixed_equality);
DO_TEST(standard_distance_reverse_and_end_decrement);
DO_TEST(retained_positions_survive_unrelated_list_erasure);
END_MAIN
