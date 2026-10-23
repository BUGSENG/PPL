/* Test Octagonal_Shape::poly_hull_assign().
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
    @verifies PPL-SPEC-001172
*/
bool
hull_keeps_shared_difference_bound() {
  Variable x1(0);
  Variable x2(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(x1 >= 1);
  oct1.add_constraint(x1 - x2 <= 3);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(x2 <= 1);
  oct2.add_constraint(x1 - x2 <= 2);

  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x1 - x2 <= 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001172
*/
bool
hull_keeps_shared_sum_lower_bound() {
  Variable x1(0);
  Variable x2(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(x1 >= 0);
  oct1.add_constraint(x1 + x2 >= 1);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(x2 >= 1);
  oct2.add_constraint(x1 + x2 >= 3);

  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x1 + x2 >= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001172
*/
bool
hull_keeps_shared_unary_and_difference_upper_bounds() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);

  TOctagonal_Shape oct1(5);
  oct1.add_constraint(x1 <= 5);
  oct1.add_constraint(x2 <= -1);
  oct1.add_constraint(x1 - x2 <= 10);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(5);
  oct2.add_constraint(x1  <= 2);
  oct2.add_constraint(x4 <= 7);
  oct2.add_constraint(x1 - x2 <= 20);
  oct2.add_constraint(x4 - x3 <= 3);

  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(5);
  known_result.add_constraint(x1 <= 5);
  known_result.add_constraint(x1 - x2 <= 20);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001172
*/
bool
hull_joins_sum_constraints_and_fixed_coordinate() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(x1 <= 1);
  oct1.add_constraint(- x1 - x2 >= 1);
  oct1.add_constraint(x3 == 2 );

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(3);
  oct2.add_constraint(x2  >= 1);
  oct2.add_constraint(x1 + x2 <= 2);
  oct2.add_constraint(- x1 - x3 <= 2);

  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x1 <= 1);
  known_result.add_constraint(-x3 <= 3);
  known_result.add_constraint(x1 + x2 <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001172
*/
bool
empty_receiver_hull_copies_nonempty_octagon() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(A <= 1);
  oct1.add_constraint(B >= 7);
  oct1.add_constraint(C <= 3);
  oct1.add_constraint(A >= 3);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(3);
  oct2.add_constraint(A  >= 1);
  oct2.add_constraint(B <= 2);
  oct2.add_constraint(C <= 2);

  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(oct2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001172
*/
bool
hull_ignores_hidden_empty_operand() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs1;
  cs1.insert(A == 1);
  cs1.insert(C - A <= 2);
  cs1.insert(C - B <= 7);
  cs1.insert(B - A <= 3);
  TOctagonal_Shape oct1(cs1);

  print_constraints(oct1, "*** oct1 ***");

  Constraint_System cs2;
  cs2.insert(A == 1);
  cs2.insert(C - A <= 3);
  cs2.insert(C - A >= 7);
  cs2.insert(B - A <= 2);

  TOctagonal_Shape oct2(3);
  oct2.add_constraints(cs2);

  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(cs1);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001172
*/
bool
zero_dimensional_universe_hull_is_identity() {
  TOctagonal_Shape oct1(0, EMPTY);
  TOctagonal_Shape oct2;

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result;

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001172
*/
bool
universe_hull_remains_universe() {
  TOctagonal_Shape oct1(8);
  TOctagonal_Shape oct2(8);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(8);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001172
*/
bool
hull_of_sum_halfspaces_retains_unary_bound() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(x1 <= 2);
  oct1.add_constraint(- x1 - x2 >= 1);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(3);
  oct2.add_constraint(x2  >= 1);
  oct2.add_constraint(x1 + x2 <= 2);

  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x1 <= 2);
  known_result.add_constraint(x1 + x2 <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001172
*/
bool
reject_hull_with_smaller_dimension() {
  TOctagonal_Shape oc1(12);
  TOctagonal_Shape oc2(5);

  try {
    // This is an incorrect use of method
    // Octagonal_Shape::upper_bound_assign(oc2): it is impossible to apply
    // this method to two polyhedra of different dimensions.
    oc1.upper_bound_assign(oc2);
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

// CHEKME: is this a duplication of reject_hull_with_smaller_dimension?
/*!
    @verifies PPL-SPEC-001172
*/
bool
reject_hull_with_larger_dimension() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x >= y);

  TOctagonal_Shape oc2(3);

  try {
    // This is an invalid use of method
    // Octagonal_Shape::upper_bound_assign(oc2): it is illegal
    // to apply this method to two polyhedra of different dimensions.
    oc1.upper_bound_assign(oc2);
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
    @verifies PPL-SPEC-001172
*/
bool
repeated_sum_and_fixed_coordinate_hull_is_consistent() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(x1 <= 1);
  oct1.add_constraint(- x1 - x2 >= 1);
  oct1.add_constraint(x3 == 2 );

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(3);
  oct2.add_constraint(x2  >= 1);
  oct2.add_constraint(x1 + x2 <= 2);
  oct2.add_constraint(- x1 - x3 <= 2);

  print_constraints(oct2, "*** oct2 ***");

  oct1.upper_bound_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x1 <= 1);
  known_result.add_constraint(-x3 <= 3);
  known_result.add_constraint(x1 + x2 <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.upper_bound_assign(oct2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(hull_keeps_shared_difference_bound);
  DO_TEST(hull_keeps_shared_sum_lower_bound);
  DO_TEST(hull_keeps_shared_unary_and_difference_upper_bounds);
  DO_TEST(hull_joins_sum_constraints_and_fixed_coordinate);
  DO_TEST(empty_receiver_hull_copies_nonempty_octagon);
  DO_TEST(hull_ignores_hidden_empty_operand);
  DO_TEST(zero_dimensional_universe_hull_is_identity);
  DO_TEST(universe_hull_remains_universe);
  DO_TEST(hull_of_sum_halfspaces_retains_unary_bound);
  DO_TEST(reject_hull_with_smaller_dimension);
  DO_TEST(reject_hull_with_larger_dimension);
  DO_TEST(repeated_sum_and_fixed_coordinate_hull_is_consistent);
END_MAIN

