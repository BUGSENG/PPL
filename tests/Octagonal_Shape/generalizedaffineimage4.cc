/* Test Octagonal_Shape::generalized_affine_image().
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
  @verifies PPL-SPEC-001210
*/
bool
scaled_lhs_upper_update_reads_old_rhs() {
  Variable x(0);
  Variable y(1);

  Linear_Expression e1(3*x + 2);
  Linear_Expression e2(2*x - 3);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x == 4);
  oct.add_constraint(y <= 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y <= 0);

  oct.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(3*x + 2, "
                         "LESS_OR_EQUAL, 2*x - 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
constant_lhs_equality_filters_fractional_coordinate() {
  Variable x(0);
  Variable y(1);

  Linear_Expression e1(6);
  Linear_Expression e2(3*x - 4);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x - y <= 7);
  oct.add_constraint(y >= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.affine_image(x, Linear_Expression(10), 3);

  oct.generalized_affine_image(e1, EQUAL, e2);

  bool ok = check_result(oct, known_result, "1.98e-6", "9.26e-7", "5.25e-7");

  print_constraints(oct, "*** oct.generalized_affine_image(6, "
                    "EQUAL, 3*x - 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
multivariate_lhs_halfspace_has_universe_octagonal_hull() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(2*B + 3*A);
  Linear_Expression e2(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B >= 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);

  oct.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(3*A + 2*B, "
                         "LESS_OR_EQUAL, 1) ***");

   return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
negative_lhs_equality_matches_affine_copy() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(-2*A + 5);
  Linear_Expression e2(-4*B);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 0);
  oct.add_constraint(B >= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.affine_image(A, 4*B + 5, 2);

  oct.generalized_affine_image(e1, EQUAL, e2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(-2*A + 5, "
                    "EQUAL, -4*B) ***");

   return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
overlapping_multivariate_lower_update_forgets_sum_equality() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(A + 2*B - 5);
  Linear_Expression e2(3*B);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A + B == 0);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);

  oct.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(A + 2*B - 5, "
                         "GREATER_OR_EQUAL, 3*B) ***");

   return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
multivariate_upper_update_preserves_untouched_axis_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(2*B + C + 1);
  Linear_Expression e2(A - 3*B + 2*C);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 1);

  oct.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(2*B + C + 1, "
                         "LESS_OR_EQUAL, A - 3*B + 2*C) ***");

   return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
multivariate_lower_update_preserves_untouched_axis_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(2*B + C + 1);
  Linear_Expression e2(A - 3*B + 2*C);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 1);

  oct.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(2*B + C + 1, "
                         "GREATER_OR_EQUAL, A - 3*B + 2*C) ***");

   return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
negative_multivariate_lhs_forgets_all_finite_facets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(-2*A - B - 1);
  Linear_Expression e2(3*A + B + 4*C - 2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);

  oct.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(-2*A - B - 1, "
                         "GREATER_OR_EQUAL, 3*A + B + 4*C - 2) ***");

   return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
negative_single_axis_lhs_preserves_other_equality_class() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(-2*C + 3);
  Linear_Expression e2(-3*B + 4);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A + B <= 2);
  known_result.add_constraint(A - B == 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(A <= 1);

  oct.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(-2*C + 3, "
                         "LESS_OR_EQUAL, -3*B + 4) ***");

   return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
false_constant_guard_makes_image_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(3);
  Linear_Expression e2(4);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <=2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  oct.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(3, "
                         "GREATER_OR_EQUAL, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
partially_overlapping_multivariate_lower_update_keeps_untouched_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(A - 2*C + 3);
  Linear_Expression e2(-3*B + 4);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= 1);

  oct.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(A - 2*C + 3, "
                         "GREATER_OR_EQUAL, -3*B + 4) ***");

   return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
partially_overlapping_multivariate_equality_keeps_untouched_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(A - 2*C + 3);
  Linear_Expression e2(-3*B + 4);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= 1);

  oct.generalized_affine_image(e1, EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(A - 2*C + 3, "
                         "EQUAL, -3*B + 4) ***");

   return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(scaled_lhs_upper_update_reads_old_rhs);
  DO_TEST(constant_lhs_equality_filters_fractional_coordinate);
  DO_TEST(multivariate_lhs_halfspace_has_universe_octagonal_hull);
  DO_TEST(negative_lhs_equality_matches_affine_copy);
  DO_TEST(overlapping_multivariate_lower_update_forgets_sum_equality);
  DO_TEST(multivariate_upper_update_preserves_untouched_axis_bound);
  DO_TEST(multivariate_lower_update_preserves_untouched_axis_bound);
  DO_TEST(negative_multivariate_lhs_forgets_all_finite_facets);
  DO_TEST(negative_single_axis_lhs_preserves_other_equality_class);
  DO_TEST(false_constant_guard_makes_image_empty);
  DO_TEST(partially_overlapping_multivariate_lower_update_keeps_untouched_axis);
  DO_TEST(partially_overlapping_multivariate_equality_keeps_untouched_axis);
END_MAIN
