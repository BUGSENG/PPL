/* Test BD_Shape::upper_bound_assign().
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

/*! @verifies PPL-SPEC-001097 */
bool
hull_keeps_shared_unary_and_difference_bounds() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);

  TBD_Shape bds1(5);
  bds1.add_constraint(x1 <= 5);
  bds1.add_constraint(x2 <= -1);
  bds1.add_constraint(x1 -x2 <= 10);

  TBD_Shape bds2(5);
  bds2.add_constraint(x1  <= 2);
  bds2.add_constraint(x4 <= 7);
  bds2.add_constraint(x1 - x2 <= 20);
  bds2.add_constraint(x4 - x3 <= 3);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.upper_bound_assign(bds2);

  BD_Shape<mpq_class> known_result(5);
  known_result.add_constraint(x1 <= 5);
  known_result.add_constraint(x1 - x2 <= 20);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001097 */
bool
hull_joins_rectangles_with_difference_constraints() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(3);
  bds1.add_constraint(x <= 4);
  bds1.add_constraint(-x <= -1);
  bds1.add_constraint(y <= 3);
  bds1.add_constraint(-y <= -1);
  bds1.add_constraint(x - y <= 1);

  TBD_Shape bds2(3);
  bds2.add_constraint(y - x <= -1);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(-y <= 5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.upper_bound_assign(bds2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 4);
  known_result.add_constraint(y >= -5);
  known_result.add_constraint(x >= -4);
  known_result.add_constraint(y <= 3);
  known_result.add_constraint(x - y <= 8);
  known_result.add_constraint(y - x <= 2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001097 */
bool
hull_with_empty_right_operand_preserves_shape() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x <= 4);
  bds1.add_constraint(-x <= -1);
  bds1.add_constraint(y <= 3);
  bds1.add_constraint(-y <= -1);
  bds1.add_constraint(x - y <= 1);

  TBD_Shape bds2(2);
  bds2.add_constraint(y - x <= -1);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(x >= 5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result(bds1);

  bds1.upper_bound_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001097 */
bool
hull_tightens_all_closed_difference_bounds() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A <= 4);
  bds1.add_constraint(A >= 1);
  bds1.add_constraint(B <= 3);
  bds1.add_constraint(-B <= -1);
  bds1.add_constraint(A - B <= 1);

  TBD_Shape bds2(2);
  bds2.add_constraint(B - A <= -1);
  bds2.add_constraint(A <= 3);
  bds2.add_constraint(-B <= 5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.upper_bound_assign(bds2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B >= -5);
  known_result.add_constraint(A >= -4);
  known_result.add_constraint(B <= 3);
  known_result.add_constraint(A - B <= 8);
  known_result.add_constraint(B - A <= 2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.upper_bound_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001097 */
bool
reject_hull_with_smaller_dimension() {
  TBD_Shape bds1(12);
  TBD_Shape bds2(5);

  try {
    // This is an incorrect use of method
    // BD_Shape::upper_bound_assign(bds2): it is impossible to apply
    // this method to two polyhedra of different dimensions.
    bds1.upper_bound_assign(bds2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001097 */
bool
reject_hull_with_larger_dimension() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x >= y);

  TBD_Shape bds2(3);

  try {
    // This is an invalid use of method
    // BD_Shape::upper_bound_assign(bds2): it is illegal
    // to apply the method to two polyhedra of different dimensions.
    bds1.upper_bound_assign(bds2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001097 */
bool
empty_receiver_hull_copies_nonempty_operand() {
  Variable A(0);

  TBD_Shape bds1(1);
  bds1.add_constraint(A <= 0);
  bds1.add_constraint(A >= 1);

  TBD_Shape bds2(1);
  bds2.add_constraint(A <= 3);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.upper_bound_assign(bds2);

  BD_Shape<mpq_class> known_result(1);
  known_result.add_constraint(A <= 3);

  bool ok = check_result(bds1, known_result) ;

  print_constraints(bds1, "*** bds1.upper_bound_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001097 */
bool
hull_after_minimization_drops_unshared_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A <= 0);
  bds1.add_constraint(B >= 0);
  bds1.add_constraint(A - B <= 0);

  TBD_Shape bds2(2);
  bds2.add_constraint(A <= 0);
  bds2.add_constraint(A - B <= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  (void) bds1.minimized_constraints();

  bds1.upper_bound_assign(bds2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(A - B <= 0);

  bool ok = check_result(bds1, known_result) ;

  print_constraints(bds1, "*** bds1.upper_bound_assign(bds2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(hull_keeps_shared_unary_and_difference_bounds);
  DO_TEST(hull_joins_rectangles_with_difference_constraints);
  DO_TEST(hull_with_empty_right_operand_preserves_shape);
  DO_TEST(hull_tightens_all_closed_difference_bounds);
  DO_TEST(reject_hull_with_smaller_dimension);
  DO_TEST(reject_hull_with_larger_dimension);
  DO_TEST(empty_receiver_hull_copies_nonempty_operand);
  DO_TEST(hull_after_minimization_drops_unshared_bound);
END_MAIN
