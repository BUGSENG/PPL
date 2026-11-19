/* Test Box status and soundness after integer-point refinement.
   Copyright (C) 2001-2010 Roberto Bagnara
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
#include <sstream>
#include <string>
#include <initializer_list>

namespace {

/*!
  \brief Check box integer-filter status agrees with its represented set.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
  @verifies PPL-SPEC-000681
*/
bool
integer_drop_all_coordinates_keeps_a_valid_empty_result() {
  const Variable A(0), B(1);
  TBox original(2);
  original.add_constraint(4 * A >= 1);
  original.add_constraint(4 * A <= 3);
  original.add_constraint(B >= -2);
  original.add_constraint(B <= 2);
  if (original.is_empty()) {
    return false;
  }
  TBox value(original);
  value.drop_some_non_integer_points();
  return value.OK() && value.space_dimension() == 2 &&
         original.contains(value) && !value.contains_integer_point();
}

/*!
  \brief Check box integer-filter status agrees with its represented set.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
  @verifies PPL-SPEC-000681
*/
bool
integer_drop_selected_coordinate_keeps_a_valid_empty_result() {
  const Variable A(0), B(1);
  TBox original(2);
  original.add_constraint(A >= -2);
  original.add_constraint(A <= 2);
  original.add_constraint(4 * B >= 1);
  original.add_constraint(4 * B <= 3);
  if (original.is_empty()) {
    return false;
  }
  TBox value(original);
  value.drop_some_non_integer_points(Variables_Set(B));
  return value.OK() && value.space_dimension() == 2 &&
         original.contains(value) && !value.contains_integer_point();
}

/*!
  \brief Check box integer-filter status agrees with its represented set.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
  @verifies PPL-SPEC-000681
*/
bool
integer_drop_preserves_nonempty_selected_real_fibers() {
  const Variable A(0), B(1);
  TBox value(2);
  value.add_constraint(4 * A >= 1);
  value.add_constraint(4 * A <= 7);
  value.add_constraint(2 * B >= -3);
  value.add_constraint(2 * B <= 5);
  if (value.is_empty()) {
    return false;
  }
  const NNC_Polyhedron original(value);
  value.drop_some_non_integer_points(Variables_Set(A));
  NNC_Polyhedron expected(2);
  expected.add_constraint(A == 1);
  expected.add_constraint(2 * B >= -3);
  expected.add_constraint(2 * B <= 5);
  // Refinement may retain additional fractional A values: optimality is not
  // promised.  Every point on this integral-A fiber must nevertheless
  // survive.
  const NNC_Polyhedron result(value);
  return value.OK() && value.space_dimension() == 2 &&
         original.contains(result) && result.contains(expected);
}
} // namespace

BEGIN_MAIN
DO_TEST(integer_drop_all_coordinates_keeps_a_valid_empty_result);
DO_TEST(integer_drop_selected_coordinate_keeps_a_valid_empty_result);
DO_TEST(integer_drop_preserves_nonempty_selected_real_fibers);
END_MAIN
