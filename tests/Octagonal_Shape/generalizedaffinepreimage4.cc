/* Test Octagonal_Shape::generalized_affine_preimage().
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
#include "rationalreference.hh"

namespace {

/*!
  @verifies PPL-SPEC-001209
*/
bool
unbounded_multivariate_upper_update_preserves_projected_axis_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B <= 14);

  oct.generalized_affine_preimage(A, LESS_OR_EQUAL, B + 3*C + 2, 5);
  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, B + 3*C + 2, 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
bounded_negative_contributor_preserves_projected_rectangle() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);
  oct.add_constraint(C >= -12);
  oct.add_constraint(C - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(C >= -12);
  known_result.add_constraint(C <= 14);


  oct.generalized_affine_preimage(A, LESS_OR_EQUAL, B - 3*C + 2, 5);
  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, B - 3*C + 2, 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
positive_free_contributor_derives_fractional_sum_and_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(2*C >= -31);
  known_result.add_constraint(2*(B - C) <= 27);
  known_result.add_constraint(2*(B + C) >= -35);

  oct.generalized_affine_preimage(A, LESS_OR_EQUAL, B + 2*C + 5, 2);
  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, B + 2*C + 5, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
permuted_positive_free_contributor_preserves_fractional_facets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(C <= 10);
  oct.add_constraint(C >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - C <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(2*A >= -31);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(2*(B - A) <= 27);
  known_result.add_constraint(2*(B + A) >= -35);


  oct.generalized_affine_preimage(C, LESS_OR_EQUAL, B + 2*A + 5, 2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C, "
                    "LESS_OR_EQUAL, B + 2*A + 5, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_free_contributor_reverses_sum_and_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(2*C <= 31);
  known_result.add_constraint(2*(C - B) <= 35);
  known_result.add_constraint(2*(B + C) <= 27);

  oct.generalized_affine_preimage(A, LESS_OR_EQUAL, B - 2*C + 5, 2);
  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, B - 2*C + 5, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_upper_update_uses_correlated_postcondition() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(C <= 10);
  oct.add_constraint(C >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - C <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(2*A <= 9);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(2*(A - B) <= 27);
  known_result.add_constraint(2*(B + A) <= 5);

  oct.generalized_affine_preimage(C, LESS_OR_EQUAL, B + 2*A + 5, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C, "
                    "LESS_OR_EQUAL, B + 2*A + 5, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_upper_update_without_correlation_relaxes_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(B >= -2);
  oct.add_constraint(C <= 10);
  oct.add_constraint(C >= -11);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(2*A <= 19);
  known_result.add_constraint(2*(A - B) <= 23);
  known_result.add_constraint(B >= -2);

  oct.generalized_affine_preimage(C, LESS_OR_EQUAL, B + 2*A + 5, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C, "
                    "LESS_OR_EQUAL, B + 2*A + 5, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_lower_update_uses_opposite_source_halfspace() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(B <= -2);
  oct.add_constraint(C <= 10);
  oct.add_constraint(C >= -11);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(2*A >= -23);
  known_result.add_constraint(2*(B - A) <= 19);
  known_result.add_constraint(B <= -2);

  oct.generalized_affine_preimage(C, GREATER_OR_EQUAL, B + 2*A + 5, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C, "
                    "GREATER_OR_EQUAL, B + 2*A + 5, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
positive_free_contributor_lower_preimage_contains_literal_valid_witness() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(2*C <= 17);
  known_result.add_constraint(2*(C - B) <= 21);
  known_result.add_constraint(2*(B + C) <= 45);

  // Eliminating the post-state A gives -2 <= B <= 14, B + 2*C <= 15.
  // The old A is free; A_post = 10 witnesses every point of this preimage.
  Rational_Reference::Polyhedron exact_preimage(3);
  exact_preimage.add_constraint(B >= -2);
  exact_preimage.add_constraint(B <= 14);
  exact_preimage.add_constraint(B + 2*C <= 15);
  Rational_Reference::Polyhedron pre_witness(3);
  pre_witness.add_constraint(B == -2);
  pre_witness.add_constraint(C == 8);
  Rational_Reference::Polyhedron post_witness(pre_witness);
  post_witness.add_constraint(A == 10);
  const Rational_Reference::Polyhedron postcondition(oct);
  Rational_Reference::Polyhedron transfer(3);
  transfer.add_constraint(2*A >= B + 2*C + 5);

  oct.generalized_affine_preimage(A, GREATER_OR_EQUAL, B + 2*C + 5, 2);
  const Rational_Reference::Polyhedron actual_preimage(oct);
  const bool includes_exact = actual_preimage.contains(exact_preimage);
  const bool witness_ok = !pre_witness.is_empty()
    && !post_witness.is_empty()
    && exact_preimage.contains(pre_witness)
    && actual_preimage.contains(pre_witness)
    && postcondition.contains(post_witness)
    && transfer.contains(post_witness);
  bool ok = check_result(oct, known_result) && includes_exact && witness_ok;

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "GREATER_OR_EQUAL, B + 2*C + 5, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
permuted_lower_preimage_preserves_fractional_facets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(C <= 10);
  oct.add_constraint(C >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - C <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(2*A <= 17);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(2*(A - B) <= 21);
  known_result.add_constraint(2*(B + A) <= 45);


  oct.generalized_affine_preimage(C, GREATER_OR_EQUAL, B + 2*A + 5, 2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C, "
                    "GREATER_OR_EQUAL, B + 2*A + 5, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_free_contributor_lower_preimage_derives_opposite_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(2*C >= -17);
  known_result.add_constraint(2*(B - C) <= 45);
  known_result.add_constraint(2*(B + C) >= -21);

  oct.generalized_affine_preimage(A, GREATER_OR_EQUAL, B - 2*C + 5, 2);
  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "GREATER_OR_EQUAL, B - 2*C + 5, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_lower_preimage_preserves_fractional_facets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(C <= 10);
  oct.add_constraint(C >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - C <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(2*A >= -39);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(2*(B - A) <= 67);
  known_result.add_constraint(2*(B + A) >= -43);

  oct.generalized_affine_preimage(C, GREATER_OR_EQUAL, B + 2*A + 5, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C, "
                    "GREATER_OR_EQUAL, B + 2*A + 5, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
multiple_free_contributors_lower_preimage_forgets_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oct(4);
  oct.add_constraint(C <= 10);
  oct.add_constraint(C >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - C <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(B >= -2);
  oct.generalized_affine_preimage(C, GREATER_OR_EQUAL, D + 2*A + 5, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C, "
                    "GREATER_OR_EQUAL, D + 2*A + 5, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
multiple_free_contributors_upper_preimage_forgets_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oct(4);
  oct.add_constraint(C <= 10);
  oct.add_constraint(C >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - C <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(B <= 14);
  known_result.add_constraint(B >= -2);

  oct.generalized_affine_preimage(C, LESS_OR_EQUAL, D + 2*A + 5, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C, "
                    "LESS_OR_EQUAL, D + 2*A + 5, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
overlapping_expression_preimage_preserves_hidden_emptiness() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(A - C + B - 2);
  Linear_Expression e2(A + B + 1);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= -4);
  oct.add_constraint(B - C <= -4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  oct.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A - C + B - 2, "
                    "LESS_OR_EQUAL, A + B + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
negative_single_axis_lhs_projects_valid_target() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(-B + 3);
  Linear_Expression e2(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= -1);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(-B + 3, "
                    "GREATER_OR_EQUAL, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
three_updated_axes_equality_preimage_keeps_only_untouched_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Linear_Expression e1(A + 2*C - 3*D + 1);
  Linear_Expression e2(B - 2);

  TOctagonal_Shape oct(4);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 1);
  oct.add_constraint(B - D >= 2);
  oct.add_constraint(C + A <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(B <= 1);

  oct.generalized_affine_preimage(e1, EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A + 2*C - 3*D + 1, "
                    "EQUAL, B - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
scaled_single_axis_equality_preimage_preserves_other_facets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Linear_Expression e1(3*D + 1);
  Linear_Expression e2(B - 2);

  TOctagonal_Shape oct(4);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 1);
  oct.add_constraint(B - D >= 2);
  oct.add_constraint(C + A <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B - A >= 2);
  known_result.add_constraint(C + A <= 1);

  oct.generalized_affine_preimage(e1, EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(3*D + 1, "
                    "EQUAL, B - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
all_updated_axes_equality_preimage_has_universe_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Linear_Expression e1(A + 2*B - 3*D + 1);
  Linear_Expression e2(B - 2);

  TOctagonal_Shape oct(4);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 1);
  oct.add_constraint(B - D >= 2);
  oct.add_constraint(C + A <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(4);

  oct.generalized_affine_preimage(e1, EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A + 2*B - 3*D + 1, "
                    "EQUAL, B - 2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(unbounded_multivariate_upper_update_preserves_projected_axis_bounds);
  DO_TEST(bounded_negative_contributor_preserves_projected_rectangle);
  DO_TEST(positive_free_contributor_derives_fractional_sum_and_difference_bounds);
  DO_TEST(permuted_positive_free_contributor_preserves_fractional_facets);
  DO_TEST(negative_free_contributor_reverses_sum_and_difference_bounds);
  DO_TEST(negative_denominator_upper_update_uses_correlated_postcondition);
  DO_TEST(negative_denominator_upper_update_without_correlation_relaxes_bound);
  DO_TEST(negative_denominator_lower_update_uses_opposite_source_halfspace);
  DO_TEST(positive_free_contributor_lower_preimage_contains_literal_valid_witness);
  DO_TEST(permuted_lower_preimage_preserves_fractional_facets);
  DO_TEST(negative_free_contributor_lower_preimage_derives_opposite_bounds);
  DO_TEST(negative_denominator_lower_preimage_preserves_fractional_facets);
  DO_TEST(multiple_free_contributors_lower_preimage_forgets_target);
  DO_TEST(multiple_free_contributors_upper_preimage_forgets_target);
  DO_TEST(overlapping_expression_preimage_preserves_hidden_emptiness);
  DO_TEST(negative_single_axis_lhs_projects_valid_target);
  DO_TEST(three_updated_axes_equality_preimage_keeps_only_untouched_bound);
  DO_TEST(scaled_single_axis_equality_preimage_preserves_other_facets);
  DO_TEST(all_updated_axes_equality_preimage_has_universe_hull);
END_MAIN
