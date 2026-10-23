/* Test BD_Shape::intersection_assign().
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

/*! @verifies PPL-SPEC-001096 */
bool
intersect_complementary_unary_bounds() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(3);
  bds1.add_constraint(x <= 3);
  bds1.add_constraint(x - y <= 4);

  TBD_Shape bds2(3);
  bds2.add_constraint(-y <= -2);
  bds2.add_constraint(x - y <= 5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.intersection_assign(bds2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(-y <= -2);
  known_result.add_constraint(x - y <= 4);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.intersection_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001096 */
bool
intersect_bounds_with_extra_free_coordinate() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(4);
  bds1.add_constraint(x - y <= 4);
  bds1.add_constraint(x <= 3);

  TBD_Shape bds2(4);
  bds2.add_constraint(x - y <= 5);
  bds2.add_constraint(-y <= -2);
  bds2.add_constraint(z - x <= 0);
  bds2.add_constraint(y - z <= -1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.intersection_assign(bds2);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(x - y <= 4);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(-y <= -2);
  known_result.add_constraint(z - x <= 0);
  known_result.add_constraint(y - z <= -1);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.intersection_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001096 */
bool
intersect_rectangles_and_tighten_existing_bounds() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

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

  bds1.intersection_assign(bds2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(-x <= -1);
  known_result.add_constraint(y <= 3);
  known_result.add_constraint(-y <= -1);
  known_result.add_constraint(y - x <= -1);
  known_result.add_constraint(x - y <= 1);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.intersection_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001096 */
bool
intersection_with_empty_left_operand_is_empty() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(x <= 4);
  bds1.add_constraint(x >= 5);
  bds1.add_constraint(y <= 3);
  bds1.add_constraint(y >= 1);
  bds1.add_constraint(x - y <= 1);

  TBD_Shape bds2(3);
  bds2.add_constraint(y - x <= -1);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(y >= -5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.intersection_assign(bds2);

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.intersection_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001096 */
bool
intersection_with_empty_right_operand_is_empty() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(x <= 4);
  bds1.add_constraint(x >= 5);
  bds1.add_constraint(y <= 3);
  bds1.add_constraint(y >= 1);
  bds1.add_constraint(x - y <= 1);

  TBD_Shape bds2(3);
  bds2.add_constraint(y - x <= -1);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(y >= -5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds2.intersection_assign(bds1);

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2, "*** bds2.intersection_assign(bds1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001096 */
bool
intersect_zero_dimensional_universes() {
  TBD_Shape bds1;
  TBD_Shape bds2;

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.intersection_assign(bds2);

  BD_Shape<mpq_class> known_result;

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.intersection_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001096 */
bool
universe_intersection_copies_constraints() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBD_Shape bds1(3);

  TBD_Shape bds2(3);
  bds2.add_constraint(y - x <= -1);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(y >= -5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result(bds2);

  bds1.intersection_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.intersection_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001096 */
bool
intersection_from_unconstrained_receiver_preserves_operand() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBD_Shape bds1(3);
  TBD_Shape bds2(3);
  bds2.add_constraint(y - x <= -1);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(y >= -5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result(bds2);

  bds1.intersection_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.intersection_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001096 */
bool
reject_intersection_with_larger_dimension() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x >= y);

  TBD_Shape bds2(3);

  try {
    // This is an invalid use of method
    // BD_Shape::intersection_assign(bds2): it is illegal
    // to apply this method to two polyhedra of different dimensions.
    bds1.intersection_assign(bds2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001096 */
bool
reject_intersection_of_incompatible_universes() {
  TBD_Shape bds1(7);
  TBD_Shape bds2(15);

  try {
    // This is an invalid use of method
    // BD_Shape::intersection_assign(bds2): it is illegal
    // to apply this method to two polyhedra of different dimensions.
    bds1.intersection_assign(bds2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001096 */
bool
empty_shape_intersection_universe_stays_empty() {
  TBD_Shape bds1(3, EMPTY);
  TBD_Shape bds2(3);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.intersection_assign(bds2);

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds1, known_result) ;

  print_constraints(bds1, "*** bds1.intersection_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001096 */
bool
universe_intersection_empty_shape_becomes_empty() {
  TBD_Shape bds1(3);
  TBD_Shape bds2(3, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.intersection_assign(bds2);

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds1, known_result) ;

  print_constraints(bds1, "*** bds1.intersection_assign(bds2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(intersect_complementary_unary_bounds);
  DO_TEST(intersect_bounds_with_extra_free_coordinate);
  DO_TEST(intersect_rectangles_and_tighten_existing_bounds);
  DO_TEST(intersection_with_empty_left_operand_is_empty);
  DO_TEST(intersection_with_empty_right_operand_is_empty);
  DO_TEST(intersect_zero_dimensional_universes);
  DO_TEST(universe_intersection_copies_constraints);
  DO_TEST(intersection_from_unconstrained_receiver_preserves_operand);
  DO_TEST(reject_intersection_with_larger_dimension);
  DO_TEST(reject_intersection_of_incompatible_universes);
  DO_TEST(empty_shape_intersection_universe_stays_empty);
  DO_TEST(universe_intersection_empty_shape_becomes_empty);
END_MAIN
