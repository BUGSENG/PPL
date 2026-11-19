/* Test attached read-only powerset iterators and mixed const traversal.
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
#include <array>
#include <vector>

namespace {

/* @verifies PPL-SPEC-001382 */
using Cover = Pointset_Powerset<C_Polyhedron>;

/* @verifies PPL-SPEC-001382 */
C_Polyhedron
piece(unsigned index) {
  const Variable A(0), B(1);
  C_Polyhedron result(2);
  result.add_constraint(3 * A == static_cast<int>(index) * 5 - 4);
  result.add_constraint(2 * B >= -3);
  result.add_constraint(2 * B <= 7);
  return result;
}

/* @verifies PPL-SPEC-001382 */
Cover
three_segments() {
  Cover result(2, EMPTY);
  for (unsigned i = 0; i != 3; ++i) {
    result.add_disjunct(piece(i));
  }
  return result;
}

/* @verifies PPL-SPEC-001382 */
bool
literal_order(const Cover& owner, std::vector<C_Polyhedron>& ordered) {
  std::array<unsigned, 3> seen = {{0, 0, 0}};
  for (Cover::const_iterator i = owner.begin(); i != owner.end(); ++i) {
    const C_Polyhedron& geometry = i->pointset();
    bool recognized = false;
    for (unsigned j = 0; j != 3; ++j) {
      if (geometry == piece(j)) {
        ++seen[j];
        recognized = true;
        break;
      }
    }
    if (!recognized) {
      return false;
    }
    ordered.push_back(geometry);
  }
  // The container need not expose any particular order. Establish its
  // literal contents first, then use its observed order as the traversal
  // model.
  return ordered.size() == 3 && seen[0] == 1 && seen[1] == 1 && seen[2] == 1;
}

/*!
  \brief Check default iterators are attached before any observation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001382
*/
bool
default_iterators_are_attached_before_any_observation() {
  Cover owner = three_segments();
  const Cover saved(owner);
  std::vector<C_Polyhedron> order;
  if (!literal_order(owner, order)) {
    return false;
  }
  Cover::iterator cursor;
  Cover::const_iterator readable;
  // Do not compare, increment or dereference a singular default iterator.
  cursor = owner.begin();
  const Cover& const_owner = owner;
  readable = const_owner.begin();
  if (!(cursor == readable) || cursor != readable ||
      cursor->pointset() != order[0] || readable->pointset() != order[0]) {
    return false;
  }
  cursor = owner.end();
  readable = const_owner.end();
  return cursor == readable && !(cursor != readable) && owner == saved &&
         owner.OK();
}

/*!
  \brief Check postincrement preserves the old position and mixed const
  equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001382
*/
bool
postincrement_preserves_the_old_position_and_mixed_const_equality() {
  Cover owner = three_segments();
  const Cover saved(owner);
  const Cover& const_owner = owner;
  std::vector<C_Polyhedron> order;
  if (!literal_order(owner, order)) {
    return false;
  }
  Cover::iterator cursor = owner.begin();
  Cover::const_iterator readable = const_owner.begin();
  for (std::size_t index = 0; index != order.size(); ++index) {
    if (!(cursor == readable) || cursor != readable) {
      return false;
    }
    const Cover::iterator old = cursor++;
    const Cover::const_iterator old_readable = readable++;
    if (old != old_readable || !(old == old_readable) ||
        old->pointset() != order[index] ||
        old_readable->pointset() != order[index]) {
      return false;
    }
    if (index + 1 != order.size() &&
        (old == readable || !(old != readable))) {
      return false;
    }
  }
  return cursor == owner.end() && readable == const_owner.end() &&
         cursor == readable && owner == saved && owner.OK();
}

/*!
  \brief Check postdecrement from end preserves only observed live positions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001382
*/
bool
postdecrement_from_end_preserves_only_observed_live_positions() {
  Cover owner = three_segments();
  const Cover saved(owner);
  const Cover& const_owner = owner;
  std::vector<C_Polyhedron> order;
  if (!literal_order(owner, order)) {
    return false;
  }
  Cover::iterator cursor = owner.end();
  Cover::const_iterator readable = const_owner.end();
  for (std::size_t index = order.size(); index != 0; --index) {
    const Cover::iterator old = cursor--;
    const Cover::const_iterator old_readable = readable--;
    if (old != old_readable || !(old == old_readable) ||
        cursor->pointset() != order[index - 1] ||
        readable->pointset() != order[index - 1]) {
      return false;
    }
    // On the first step old is end(): compare it, never dereference it.
    if (index != order.size() && old->pointset() != order[index]) {
      return false;
    }
  }
  return cursor == owner.begin() && readable == const_owner.begin() &&
         cursor == readable && owner == saved && owner.OK();
}

/*!
  \brief Check assigned and converted iterators remain independent positions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001382
*/
bool
assigned_and_converted_iterators_remain_independent_positions() {
  Cover owner = three_segments();
  const Cover saved(owner);
  std::vector<C_Polyhedron> order;
  if (!literal_order(owner, order)) {
    return false;
  }
  Cover::iterator first;
  first = owner.begin();
  Cover::iterator second(first);
  ++second;
  Cover::const_iterator const_first(first), const_second(second);
  if (first == const_second || !(first != const_second) ||
      second == const_first || !(second != const_first) ||
      const_first->pointset() != order[0] ||
      const_second->pointset() != order[1]) {
    return false;
  }
  first = second;
  if (first != const_second || !(first == const_second) ||
      first->pointset() != order[1]) {
    return false;
  }
  ++second;
  return first->pointset() == order[1] && second->pointset() == order[2] &&
         const_first->pointset() == order[0] &&
         const_second->pointset() == order[1] && owner == saved && owner.OK();
}

} // namespace

BEGIN_MAIN
DO_TEST(default_iterators_are_attached_before_any_observation);
DO_TEST(postincrement_preserves_the_old_position_and_mixed_const_equality);
DO_TEST(postdecrement_from_end_preserves_only_observed_live_positions);
DO_TEST(assigned_and_converted_iterators_remain_independent_positions);
END_MAIN
