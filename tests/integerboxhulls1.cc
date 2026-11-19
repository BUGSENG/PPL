/* Test integer-endpoint Box hulls under integrality filtering.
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

#include "Integer_Interval.hh"

namespace {

/*!
  \brief Check box integer filtering preserves exact integral endpoint hulls.
  @verifies PPL-SPEC-001040
*/
const Variable A(0);
/*!
  \brief Check box integer filtering preserves exact integral endpoint hulls.
  @verifies PPL-SPEC-001040
*/
const Variable B(1);
/*!
  \brief Check box integer filtering preserves exact integral endpoint hulls.
  @verifies PPL-SPEC-001040
*/
const Variable C(2);

/*!
  \brief Check box integer filtering preserves exact integral endpoint hulls.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool
all_coordinate_filter_preserves_integral_endpoint_hull() {
  Box<Integer_Interval> actual(3);
  actual.add_constraint(A >= -2);
  actual.add_constraint(A <= 3);
  actual.add_constraint(B >= 1);
  actual.add_constraint(C <= -1);
  actual.drop_some_non_integer_points(ANY_COMPLEXITY);
  Rational_Box expected(3);
  expected.add_constraint(A >= -2);
  expected.add_constraint(A <= 3);
  expected.add_constraint(B >= 1);
  expected.add_constraint(C <= -1);
  // This is an interval hull, not a representation of a discrete set.
  // Its integer points contain every finite integer endpoint and unbounded
  // integer ray, so their least closed box is the original real box.
  return actual.OK() && Rational_Box(actual) == expected;
}

/*!
  \brief Check box integer filtering preserves exact integral endpoint hulls.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001040
*/
bool
selected_coordinate_filter_preserves_integral_endpoint_hull() {
  Box<Integer_Interval> actual(3);
  actual.add_constraint(A == -3);
  actual.add_constraint(B <= 4);
  actual.add_constraint(C >= -1);
  actual.add_constraint(C <= 2);
  actual.drop_some_non_integer_points(Variables_Set(A, C),
                                      POLYNOMIAL_COMPLEXITY);
  Rational_Box expected(3);
  expected.add_constraint(A == -3);
  expected.add_constraint(B <= 4);
  expected.add_constraint(C >= -1);
  expected.add_constraint(C <= 2);
  return actual.OK() && Rational_Box(actual) == expected;
}

} // namespace

BEGIN_MAIN
DO_TEST(all_coordinate_filter_preserves_integral_endpoint_hull);
DO_TEST(selected_coordinate_filter_preserves_integral_endpoint_hull);
END_MAIN
