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
  @verifies PPL-SPEC-001208
*/
bool
fractional_negative_combination_derives_sum_upper_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(4*B <= 5);
  known_result.add_constraint(4*(A + B) <= 51);
  known_result.add_constraint(4*(C + B) <= 1);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, -2*A - 3*C + 3, 4);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "LESS_OR_EQUAL, -2*A - 3*C + 3, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
one_free_positive_unit_contributor_preserves_difference_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(B - C <= 12);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, A + 2*C + 3, 2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "LESS_OR_EQUAL, A + 2*C + 3, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
free_positive_unit_axis_preserves_fractional_difference_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(4*(B - A) <= 9);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, 4*A - 3*C + 3, 4);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "LESS_OR_EQUAL, 4*A - 3*C + 3, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_denominator_free_contributor_preserves_sum_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(2*(B + C) <= -5);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, A + 2*C + 3, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "LESS_OR_EQUAL, A + 2*C + 3, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
free_negative_unit_axis_preserves_fractional_sum_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(4*(B + A) <= 9);

  oct.generalized_affine_image(B, LESS_OR_EQUAL, -4*A - 3*C + 3, 4);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "LESS_OR_EQUAL, -4*A - 3*C + 3, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
free_positive_unit_axis_preserves_fractional_difference_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(4*(B - A) >= -3);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, 4*A - 3*C + 3, 4);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, 4*A - 3*C + 3, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
bounded_other_axis_preserves_free_contributor_difference_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(2*(B - C) >= 5);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, A + 2*C + 3, 2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, A + 2*C + 3, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
missing_other_axis_lower_bound_forgets_target_relations() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(B >= -1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, A + 2*C + 3, 2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, A + 2*C + 3, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_denominator_free_axis_preserves_sum_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C <= 2);
  oct.add_constraint(B >= -1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(4*(B + A) >= -9);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, 4*A - 3*C + 3, -4);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, 4*A - 3*C + 3, -4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001208
*/
bool
negative_free_contributor_preserves_sum_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 21);
  oct.add_constraint(B <= 1);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B >= -1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 21);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(2*(B + C) >= 5);

  oct.generalized_affine_image(B, GREATER_OR_EQUAL, A - 2*C + 3, 2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(B, "
                    "GREATER_OR_EQUAL, A - 2*C + 3, 2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(fractional_negative_combination_derives_sum_upper_bounds);
  DO_TEST(one_free_positive_unit_contributor_preserves_difference_upper_bound);
  DO_TEST(free_positive_unit_axis_preserves_fractional_difference_upper_bound);
  DO_TEST(negative_denominator_free_contributor_preserves_sum_upper_bound);
  DO_TEST(free_negative_unit_axis_preserves_fractional_sum_upper_bound);
  DO_TEST(free_positive_unit_axis_preserves_fractional_difference_lower_bound);
  DO_TEST(bounded_other_axis_preserves_free_contributor_difference_lower_bound);
  DO_TEST(missing_other_axis_lower_bound_forgets_target_relations);
  DO_TEST(negative_denominator_free_axis_preserves_sum_lower_bound);
  DO_TEST(negative_free_contributor_preserves_sum_lower_bound);
END_MAIN
