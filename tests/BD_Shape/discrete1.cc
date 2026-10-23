/* Test BD_Shape::is_discrete().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#include "ppl_test.hh"

namespace {

/*! @verifies PPL-SPEC-001065 */
bool
bounded_difference_with_free_axis_is_not_discrete() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);

  bds.add_constraint(x <= 2);
  bds.add_constraint(x - y == 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.is_discrete();

  return !ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
two_difference_equalities_leave_continuous_directions() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);

  bds.add_constraint(A <= 5);
  bds.add_constraint(A - B == 3);
  bds.add_constraint(C <= 2);
  bds.add_constraint(E - D == 2);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.is_discrete();

  return !ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
fixed_axis_does_not_make_partial_equalities_discrete() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);

  bds.add_constraint(A == 5);
  bds.add_constraint(A - B == 3);
  bds.add_constraint(C <= 2);
  bds.add_constraint(E - D == 2);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.is_discrete();

  return !ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
opposing_difference_bounds_force_singleton() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A <= 3);
  bds.add_constraint(B - A <= -5);
  bds.add_constraint(-B <= 2);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.is_discrete();

  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
empty_shape_is_discrete() {
  TBD_Shape bds(2, EMPTY);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.is_discrete();

  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
positive_dimensional_universe_is_not_discrete() {
  TBD_Shape bds(2);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.is_discrete();

  return !ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
one_difference_equality_leaves_continuous_directions() {
  Variable A(0);
  Variable B(1);
  Variable D(3);

  TBD_Shape bds(4);
  bds.add_constraint(A <= 1);
  bds.add_constraint(A - D == 8);
  bds.add_constraint(B <= 7);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.is_discrete();

  return !ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
partially_fixed_shape_is_not_discrete() {
  Variable A(0);
  Variable B(1);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A == 1);
  bds.add_constraint(E == 1);
  bds.add_constraint(A - D == 8);
  bds.add_constraint(B <= 7);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.is_discrete();

  return !ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
fully_fixed_shape_is_discrete() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A == 0);
  bds.add_constraint(B == 2);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.is_discrete();

  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
inconsistent_unary_and_difference_bounds_are_discrete() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(7);
  bds.add_constraint(A <= 1);
  bds.add_constraint(B == 2);
  bds.add_constraint(B - A <= -6);

  print_constraints(bds, "*** bds ***");

   bool ok = bds.is_discrete();

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(bounded_difference_with_free_axis_is_not_discrete);
  DO_TEST(two_difference_equalities_leave_continuous_directions);
  DO_TEST(fixed_axis_does_not_make_partial_equalities_discrete);
  DO_TEST(opposing_difference_bounds_force_singleton);
  DO_TEST(empty_shape_is_discrete);
  DO_TEST(positive_dimensional_universe_is_not_discrete);
  DO_TEST(one_difference_equality_leaves_continuous_directions);
  DO_TEST(partially_fixed_shape_is_not_discrete);
  DO_TEST(fully_fixed_shape_is_discrete);
  DO_TEST(inconsistent_unary_and_difference_bounds_are_discrete);
END_MAIN


