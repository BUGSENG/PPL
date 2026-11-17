/* Test Octagonal_Shape::affine_image().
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
  @verifies PPL-SPEC-001206
*/
bool
sum_assignment_uses_both_lower_halfspaces() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(C >= 1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(A + B >= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, C + B, 1);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 1);
  known_result.add_constraint(B - A <= -1);
  known_result.add_constraint(C - A <= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_image(A, C + B, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
sum_assignment_uses_opposite_one_sided_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(C <= 1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(A + B >= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, C + B, 1);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C <= 1);
  known_result.add_constraint(A - B <= 1);
  known_result.add_constraint(A - C >= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_image(A, C + B, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
self_negation_reverses_unary_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(C <= 1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(A + B >= 2);
  oc.add_constraint(A >= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, -A, 1);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C <= 1);
  known_result.add_constraint(A <= -2);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_image(A, -A, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
self_negation_exchanges_sum_and_difference_facets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(C <= 1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(A + B <= 2);
  oc.add_constraint(-A + B <= 1);
  oc.add_constraint(A >= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, -A, 1);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C <= 1);
  known_result.add_constraint(A <= -2);
  known_result.add_constraint(-A + B <= 2);
  known_result.add_constraint(A + B <= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_image(A, -A, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
mixed_self_reflection_preserves_bounded_difference_interval() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oc(4);
  oc.add_constraint(C <= 1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(A + C <= 3);
  oc.add_constraint(A <= 2);
  oc.add_constraint(A >= 1);
  oc.add_constraint(D >= 1);
  oc.add_constraint(D <= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, -A + 2*D, 1);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C <= 1);
  known_result.add_constraint(D >= 1);
  known_result.add_constraint(D <= 2);
  known_result.add_constraint(A <= 3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A - D <= 1);
  known_result.add_constraint(D - A <= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_image(A, -A + 2*D, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
negative_average_derives_fractional_sum_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(C <= 1);
  oc.add_constraint(B <= 0);
  oc.add_constraint(C >= -1);
  oc.add_constraint(B >= -2);
  oc.add_constraint(A + B <= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, -C - B, 2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(2*A >= -1);
  known_result.add_constraint(2*A <= 3);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(C <= 1);
  known_result.add_constraint(C >= -1);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(2*(B + A) >= -3);
  known_result.add_constraint(2*(C + A) >= -1);
  known_result.add_constraint(2*(B + A) <= 1);
  known_result.add_constraint(2*(C + A) <= 3);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(A, -C - B, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
negative_half_copy_derives_sum_interval() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(B <= 0);
  oc.add_constraint(B >= -2);
  oc.add_constraint(A + B <= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, -B, 2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B + A >= -1);
  known_result.add_constraint(B + A <= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_image(A, -B, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
positive_half_copy_derives_fractional_difference_bounds() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(B <= 0);
  oc.add_constraint(B >= -2);
  oc.add_constraint(A + B <= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, B + 3, 2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A >= 1);
  known_result.add_constraint(2*A <= 3);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(2*(A - B) >= 3);
  known_result.add_constraint(2*(A - B) <= 5);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(A, B + 3, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
negative_denominator_half_copy_derives_sum_bounds() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(B <= 0);
  oc.add_constraint(B >= -2);
  oc.add_constraint(A + B <= 2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, B + 1, -2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A >= -1);
  known_result.add_constraint(2*A <= 1);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(2*(B + A) >= -3);
  known_result.add_constraint(2*(B + A) <= -1);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(A, B + 1, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
double_negated_half_copy_derives_difference_bounds() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(B <= 0);
  oc.add_constraint(B >= -2);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(A, -B + 1, -2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A >= -3);
  known_result.add_constraint(2*A <= -1);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(2*(A - B) <= 1);
  known_result.add_constraint(2*(B - A) <= 1);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(A, -B + 1, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
opposite_sign_expression_uses_nonpositive_source_halfspace() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= 0);
  oc.add_constraint(C <= 10);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(B, -A + C + 1);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(C <= 10);
  known_result.add_constraint(A <= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(-A - B <= -1);
  known_result.add_constraint(A + B <= 11);
  known_result.add_constraint(B - C >= 1);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(B, -A + C +1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
opposite_sign_expression_uses_nonnegative_source_halfspace() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A >= 0);
  oc.add_constraint(C <= 10);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(B, -A + C + 1);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= 11);
  known_result.add_constraint(C <= 10);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(-A - B <= -1);
  known_result.add_constraint(A + B <= 11);
  known_result.add_constraint(B - C <= 1);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(B, -A + C + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
unbounded_sum_forgets_target_but_preserves_projection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A - B >= 0);
  oc.add_constraint(C - B <= 10);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(B, A + C + 1);
  print_constraints(oc, "*** oc ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C - A <= 10);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(B, -A + C + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
one_sided_sum_assignment_derives_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A >= 0);
  oc.add_constraint(C <= 10);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(B, A + C + 1);
  print_constraints(oc, "*** oc ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(C <= 10);
  known_result.add_constraint(C - A <= 10);
  known_result.add_constraint(B - A <= 11);
  known_result.add_constraint(B - C >= 1);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(B, A + C + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
negative_denominator_sum_derives_sum_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A >= 0);
  oc.add_constraint(C <= 10);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(B, A + C + 1, -1);
  print_constraints(oc, "*** oc ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(C <= 10);
  known_result.add_constraint(C - A <= 10);
  known_result.add_constraint(A + B >= -11);
  known_result.add_constraint(B + C <= -1);


  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(B, A + C + 1, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
reversed_one_sided_sum_assignment_derives_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(C >= 1);
  oc.add_constraint(A <= 10);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(B, A + C + 1);
  print_constraints(oc, "*** oc ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C >= 1);
  known_result.add_constraint(A <= 10);
  known_result.add_constraint(B - A >= 2);
  known_result.add_constraint(B - C <= 11);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(A, B + C + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001206
*/
bool
negative_denominator_reversed_sum_derives_sum_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(C >= 1);
  oc.add_constraint(A <= 10);

  print_constraints(oc, "*** oc ***");

  oc.affine_image(B, A + C + 1, -1);
  print_constraints(oc, "*** oc ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C >= 1);
  known_result.add_constraint(A <= 10);
  known_result.add_constraint(B + A <= -2);
  known_result.add_constraint(B + C >= -11);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_image(A, B + C + 1, -1) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(sum_assignment_uses_both_lower_halfspaces);
  DO_TEST(sum_assignment_uses_opposite_one_sided_bounds);
  DO_TEST(self_negation_reverses_unary_lower_bound);
  DO_TEST(self_negation_exchanges_sum_and_difference_facets);
  DO_TEST(mixed_self_reflection_preserves_bounded_difference_interval);
  DO_TEST(negative_average_derives_fractional_sum_bounds);
  DO_TEST(negative_half_copy_derives_sum_interval);
  DO_TEST(positive_half_copy_derives_fractional_difference_bounds);
  DO_TEST(negative_denominator_half_copy_derives_sum_bounds);
  DO_TEST(double_negated_half_copy_derives_difference_bounds);
  DO_TEST(opposite_sign_expression_uses_nonpositive_source_halfspace);
  DO_TEST(opposite_sign_expression_uses_nonnegative_source_halfspace);
  DO_TEST(unbounded_sum_forgets_target_but_preserves_projection);
  DO_TEST(one_sided_sum_assignment_derives_difference_bounds);
  DO_TEST(negative_denominator_sum_derives_sum_bounds);
  DO_TEST(reversed_one_sided_sum_assignment_derives_difference_bounds);
  DO_TEST(negative_denominator_reversed_sum_derives_sum_bounds);
END_MAIN
