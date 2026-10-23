/* Test Octagonal_Shape::intersection_assign().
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

/*!
    @verifies PPL-SPEC-001171
*/
bool
intersection_keeps_the_tighter_unary_sum_and_difference_bounds() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(3);

  oc1.add_constraint(x <= 3);
  oc1.add_constraint(x - y <= 4);
  oc1.add_constraint(x + y <= 6);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(-y <= -2);
  oc2.add_constraint(x - y <= 5);
  oc2.add_constraint(x + y <= 7);

  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(-y <= -2);
  known_result.add_constraint(x - y <= 4);
  known_result.add_constraint(x + y <= 6);

  oc1.intersection_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.intersection_assign(oc2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001171
*/
bool
intersection_combines_relations_across_three_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= -1);
  oc1.add_constraint(A + B <= 10);
  oc1.add_constraint(A + C <= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(C <= 2);
  oc2.add_constraint(A - B <= 5);
  oc2.add_constraint(A - C <= 5);
  oc2.add_constraint(A + B <= 7);

  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(A - B <= -1);
  known_result.add_constraint(A + B <= 7);
  known_result.add_constraint(A - C <= 5);
  known_result.add_constraint(A + C <= 1);

  oc1.intersection_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.intersection_assign(oc2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001171
*/
bool
strong_closure_tightens_a_unary_bound_after_intersection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(A <= 5);
  oc1.add_constraint(A - B <= -1);
  oc1.add_constraint(A + B <= -1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(C <= 2);
  oc2.add_constraint(A - B <= 4);
  oc2.add_constraint(A + B <= 7);

  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(A - B <= -1);
  known_result.add_constraint(A + B <= -1);

  oc1.intersection_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.intersection_assign(oc2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001171
*/
bool
empty_left_operand_makes_intersection_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(A <= 5);
  oc1.add_constraint(A - B <= -1);
  oc1.add_constraint(A - B >= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(A - B <= 4);
  oc2.add_constraint(A + B <= 7);

  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  oc1.intersection_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.intersection_assign(oc2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001171
*/
bool
zero_dimensional_empty_intersect_universe_is_empty() {
  TOctagonal_Shape oc1(0, EMPTY);
  TOctagonal_Shape oc2;

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(0, EMPTY);

  oc1.intersection_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.intersection_assign(oc2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001171
*/
bool
zero_dimensional_universes_intersect_to_universe() {
  TOctagonal_Shape oc1;
  TOctagonal_Shape oc2;

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(0);

  oc1.intersection_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.intersection_assign(oc2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001171
*/
bool
intersection_rejects_incompatible_dimensions() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x >= y);

  TOctagonal_Shape oc2(3);

  try {
    // This is an invalid use of method
    // Octagonal_Shape::intersection_assign(oc2): it is illegal
    // to apply this method to two polyhedra of different dimensions.
    oc1.intersection_assign(oc2);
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

/*!
    @verifies PPL-SPEC-001171
*/
bool
empty_right_operand_makes_intersection_empty() {
  Variable A(0);
  Variable B(1);
  // Variable C(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(A <= 5);
  oc1.add_constraint(A + B <= 1);
  oc1.add_constraint(A + B >= -1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3, EMPTY);

  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  oc1.intersection_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.intersection_assign(oc2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001171
*/
bool
intersection_replaces_weaker_sum_and_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A <= 5);
  cs.insert(A - B <= -1);
  cs.insert(A + B <= -1);

  TOctagonal_Shape oc1(3);
  oc1.add_constraints(cs);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(C <= 2);
  oc2.add_constraint(A - B <= -2);
  oc2.add_constraint(A + B <= -3);

  print_constraints(oc2, "*** oc2 ***");

  oc1.intersection_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(A - B <= -2);
  known_result.add_constraint(A + B <= -3);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.intersection_assign(oc2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(intersection_keeps_the_tighter_unary_sum_and_difference_bounds);
  DO_TEST(intersection_combines_relations_across_three_coordinates);
  DO_TEST(strong_closure_tightens_a_unary_bound_after_intersection);
  DO_TEST(empty_left_operand_makes_intersection_empty);
  DO_TEST(zero_dimensional_empty_intersect_universe_is_empty);
  DO_TEST(zero_dimensional_universes_intersect_to_universe);
  DO_TEST(intersection_rejects_incompatible_dimensions);
  DO_TEST(empty_right_operand_makes_intersection_empty);
  DO_TEST(intersection_replaces_weaker_sum_and_difference_bounds);
END_MAIN
