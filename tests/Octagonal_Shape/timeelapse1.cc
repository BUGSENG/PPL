/* Test time_elapse_assign() for particular polyhedra.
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

namespace {

/*!
  @verifies PPL-SPEC-001222
*/
bool
empty_state_or_rate_octagon_makes_time_elapse_empty() {
  TOctagonal_Shape oc1(2, EMPTY);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);

  print_constraints(oc2, "*** oc2 ***");

  oc1.time_elapse_assign(oc2);

  print_constraints(oc1, "*** oc1_time_elapse_assign(oc2) ***");


  TOctagonal_Shape oc3(2);

  print_constraints(oc3, "*** oc3 ***");

  TOctagonal_Shape oc4(2, EMPTY);

  print_constraints(oc4, "*** oc4 ***");

  oc3.time_elapse_assign(oc4);

  print_constraints(oc3, "*** oc3.time_elapse_assign(oc4) ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result) &&
    (Octagonal_Shape<mpq_class>(oc3) == known_result);

  return ok;
}

/*!
  @verifies PPL-SPEC-001222
*/
bool
positive_rates_remove_initial_triangle_sum_bound() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x >= 0);
  oc1.add_constraint(y >= 0);
  oc1.add_constraint(x + y - 2 <= 0);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x >= 2);
  oc2.add_constraint(x <= 4);
  oc2.add_constraint(y == 3);

  print_constraints(oc2, "*** oc2 ***");

  oc1.time_elapse_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(y >= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1_time_elapse_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001222
*/
bool
free_rate_axis_removes_old_axis_bounds() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x >= 1);
  oc1.add_constraint(x <= 3);
  oc1.add_constraint(y >= 1);
  oc1.add_constraint(y <= 3);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(y == 5);

  oc1.time_elapse_assign(oc2);

  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(y >= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1_time_elapse_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001222
*/
bool
positive_rate_cone_expands_vertical_ray_to_quadrant() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x == 3);
  oc1.add_constraint(y >= 2);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x >= 3);
  oc2.add_constraint(y >= 2);

  print_constraints(oc2, "*** oc2 ***");

  oc1.time_elapse_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1_time_elapse_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001222
*/
bool
rates_of_both_signs_remove_upper_bounds() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(x <= 3);
  oc1.add_constraint(y <= 5);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(x <= 2);
  oc2.add_constraint(y <= 3);

  print_constraints(oc2, "*** oc2 ***");

  oc1.time_elapse_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(3);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1_time_elapse_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001222
*/
bool
contradictory_state_stays_empty_under_time_elapse() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(x <= 3);
  oc1.add_constraint(x >= 1);
  oc1.add_constraint(y <= 5);
  oc1.add_constraint(y >= 6);
  oc1.add_constraint(z >= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(x <= 2);
  oc2.add_constraint(x >= 0);
  oc2.add_constraint(y <= 3);
  oc2.add_constraint(y >= 2);
  oc2.add_constraint(z >= 2);

  print_constraints(oc2, "*** oc2 ***");

  oc1.time_elapse_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1_time_elapse_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001222
*/
bool
nonnegative_rates_preserve_stable_difference_bounds() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(x <= 3);
  oc1.add_constraint(x >= 1);
  oc1.add_constraint(y <= 5);
  oc1.add_constraint(y >= 1);
  oc1.add_constraint(z >= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(x <= 2);
  oc2.add_constraint(x >= 0);
  oc2.add_constraint(y <= 3);
  oc2.add_constraint(y >= 2);
  oc2.add_constraint(z >= 2);

  print_constraints(oc2, "*** oc2 ***");

  oc1.time_elapse_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x >= 1);
  known_result.add_constraint(y >= 1);
  known_result.add_constraint(z >= 1);
  known_result.add_constraint(x - y <= 2);
  known_result.add_constraint(x - z <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1_time_elapse_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001222
*/
bool
contradictory_rate_shape_makes_time_elapse_empty() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(x <= 3);
  oc1.add_constraint(x >= 1);
  oc1.add_constraint(y <= 7);
  oc1.add_constraint(y >= 6);
  oc1.add_constraint(z >= 1);

  print_constraints(oc1, "*** oc1 ***");

  // The octagon oc2 is empty.
  TOctagonal_Shape oc2(3);
  oc2.add_constraint(x <= 2);
  oc2.add_constraint(x >= 0);
  oc2.add_constraint(y <= 3);
  oc2.add_constraint(y >= 4);
  oc2.add_constraint(z >= 2);

  print_constraints(oc2, "*** oc2 ***");

  oc1.time_elapse_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1_time_elapse_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001222
*/
bool
incompatible_rate_constraints_forget_all_finite_facets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);

  TOctagonal_Shape oc1(6);
  oc1.add_constraint(A - B <= 1);
  oc1.add_constraint(C + D <= 3);
  oc1.add_constraint(A + E <= 5);
  oc1.add_constraint(E - F <= 7);
  oc1.add_constraint(F + E <= 3);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(6);
  oc2.add_constraint(A + B <= 0);
  oc2.add_constraint(C + B <= 9);
  oc2.add_constraint(A + E <= 5);
  oc2.add_constraint(F + E <= 2);
  oc2.add_constraint(E - F <= 8);

  print_constraints(oc2, "*** oc2 ***");

  oc1.time_elapse_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(6);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1_time_elapse_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001222
*/
bool
reject_dimension_incompatible_rate_octagon() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct1(1);
  oct1.add_constraint(x == 1);

  TOctagonal_Shape oct2(3);
  oct2.add_constraint(y + z <= 6);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::time_elapse_assign(oct1): it is
    // illegal to apply this method to two polyhedra that are not
    // dimension-compatible.
    oct2.time_elapse_assign(oct1);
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

} // namespace

BEGIN_MAIN
  DO_TEST(empty_state_or_rate_octagon_makes_time_elapse_empty);
  DO_TEST(positive_rates_remove_initial_triangle_sum_bound);
  DO_TEST(free_rate_axis_removes_old_axis_bounds);
  DO_TEST(positive_rate_cone_expands_vertical_ray_to_quadrant);
  DO_TEST(rates_of_both_signs_remove_upper_bounds);
  DO_TEST(contradictory_state_stays_empty_under_time_elapse);
  DO_TEST(nonnegative_rates_preserve_stable_difference_bounds);
  DO_TEST(contradictory_rate_shape_makes_time_elapse_empty);
  DO_TEST(incompatible_rate_constraints_forget_all_finite_facets);
  DO_TEST(reject_dimension_incompatible_rate_octagon);
END_MAIN
