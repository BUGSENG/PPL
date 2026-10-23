/* Test BD_Shape::is_disjoint_from(const BD_Shape& y).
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

/*! @verifies PPL-SPEC-001066 */
bool
perpendicular_offset_segments_are_disjoint() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(B == 0);
  bds1.add_constraint(A >= 1);
  bds1.add_constraint(A <= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(A == 0);
  bds2.add_constraint(B >= 1);
  bds2.add_constraint(B <= 2);

  bool ok = bds1.is_disjoint_from(bds2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  return ok;
}

/*! @verifies PPL-SPEC-001066 */
bool
universe_intersects_nonempty_shape() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(3);

  TBD_Shape bds2(3);
  bds2.add_constraint(A <= 3);
  bds2.add_constraint(B - A <= -1);
  bds2.add_constraint(B >= -5);

  bool disjoint = bds1.is_disjoint_from(bds2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  return !disjoint;
}

/*! @verifies PPL-SPEC-001066 */
bool
negative_cycle_shape_is_disjoint_from_bounded_shape() {
  Variable x1(0);
  Variable x2(1);

  Constraint_System cs1;
  cs1.insert(x1 >= -4);
  cs1.insert(x2 - x1 <= 0);
  cs1.insert(x1 - x2 <= -5);

  TBD_Shape bds1(2);
  bds1.add_constraints(cs1);

  print_constraints(bds1, "*** bds1 ***");

  Constraint_System cs2;
  cs2.insert(2*x1 >= 1);
  cs2.insert(2*x1 <= 3);
  cs2.insert(6*x2 <= 1);
  cs2.insert(3*x2 >= -2);

  TBD_Shape bds2(2);
  bds2.add_constraints(cs2);

  print_constraints(bds2, "*** bds2 ***");

  bool disjoint = bds1.is_disjoint_from(bds2);

  return disjoint;
}

/*! @verifies PPL-SPEC-001066 */
bool
reject_disjointness_between_different_dimensions() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x >= y);

  TBD_Shape bds2(3);

  try {
    // This is an invalid use of method
    // BD_Shape::is_disjoint_from(bds2): it is illegal
    // to apply this method to two polyhedra of different dimensions.
    bds1.is_disjoint_from(bds2);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*! @verifies PPL-SPEC-001066 */
bool
empty_left_operand_is_disjoint() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2, EMPTY);

  TBD_Shape bds2(2);
  bds2.add_constraint(A - B <= 5);

  bool disjoint = bds1.is_disjoint_from(bds2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  return disjoint;
}

/*! @verifies PPL-SPEC-001066 */
bool
empty_right_operand_is_disjoint() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= -4);

  TBD_Shape bds2(2, EMPTY);

  bool disjoint = bds1.is_disjoint_from(bds2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  return disjoint;
}

/*! @verifies PPL-SPEC-001066 */
bool
different_parallel_hyperplanes_are_disjoint() {
  Variable A(0);

  TBD_Shape bds1(2);
  bds1.add_constraint(A == 0);

  TBD_Shape bds2(2);
  bds2.add_constraint(A == 1);

  bool ok = bds1.is_disjoint_from(bds2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(perpendicular_offset_segments_are_disjoint);
  DO_TEST(universe_intersects_nonempty_shape);
  DO_TEST(negative_cycle_shape_is_disjoint_from_bounded_shape);
  DO_TEST(reject_disjointness_between_different_dimensions);
  DO_TEST(empty_left_operand_is_disjoint);
  DO_TEST(empty_right_operand_is_disjoint);
  DO_TEST(different_parallel_hyperplanes_are_disjoint);
END_MAIN
