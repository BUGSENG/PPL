/* Test Octagonal_Shape::affine_preimage().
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
  @verifies PPL-SPEC-001207
*/
bool
sum_preimage_transfers_unary_bound_to_sum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A >= 2);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(B, B + C - 2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(B + C >= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(B, B + C - 2) ***");

 return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
negative_self_preimage_transfers_unary_bound_to_difference() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A >= 2);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(B, -B + C - 2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(B - C <= -2);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(B, -B + C - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
difference_preimage_uses_other_nonnegative_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A >= 2);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(A, A - C + 3);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= -1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C - A <= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(A, A - C + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
negative_sum_preimage_derives_sum_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A >= 2);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(A, -A - C + 3);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(A + C <= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(A, -A - C + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
unbounded_difference_preimage_preserves_other_axis_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(A, B - C + 3);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(A, B - C + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
double_self_preimage_derives_fractional_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(B, 2*B - C - 1);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(2*B >= 1);
  known_result.add_constraint(C >= 0);

  bool ok = check_result(oc, known_result);

  print_constraints(oc, "*** oc.affine_preimage(B, 2*B - C - 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
scaled_difference_preimage_retains_exact_difference() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(B, 2*B - 2*C - 2, 2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C - B <= -1);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(B, 2*B - 2*C - 2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
negative_denominator_difference_preimage_reverses_relation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);
  oc.add_constraint(B >= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(B, 2*B - 2*C - 2, -2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C - B >= -1);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(B, 2*B - 2*C - 2, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
positive_self_multivariate_preimage_derives_fractional_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);
  oc.add_constraint(B <= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(C, 4*B + 6*C + 2, 2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(6*C >= -2);

  bool ok = check_result(oc, known_result, "9.54e-8", "9.54e-8", "9.54e-8");

  print_constraints(oc, "*** oc.affine_preimage(C, 4*B + 6*C + 2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
negative_denominator_self_preimage_forgets_unary_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);
  oc.add_constraint(B <= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(C, 4*B + 6*C + 2, -2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B <= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(C, 4*B + 6*C + 2, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
negative_denominator_other_axis_preimage_projects_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);
  oc.add_constraint(B <= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(A, 4*B + 6*C + 2, -2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(C >= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(A, 4*B + 6*C + 2, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
negative_self_multivariate_preimage_retains_difference_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);
  oc.add_constraint(B <= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(A, -2*A + 3*C + 2, 2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 2);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C - A <= -2);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.affine_preimage(A, -2*A + 3*C + 2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
positive_self_multivariate_preimage_derives_fractional_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(3);
  oc.add_constraint(A <= -1);
  oc.add_constraint(B <= 0);
  oc.add_constraint(C >= 0);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(A, 3*A + C - 1, 2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(3*A <= -1);
  known_result.add_constraint(B <= 0);
  known_result.add_constraint(C >= 0);
  bool ok = check_result(oc, known_result, "9.54e-8", "9.54e-8", "9.54e-8");

  print_constraints(oc, "*** oc.affine_preimage(A, 3*A + C - 1, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001207
*/
bool
fixed_contributors_tighten_four_axis_preimage() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oc(4);
  oc.add_constraint(A == 2);
  oc.add_constraint(B == 0);
  oc.add_constraint(C >= -3);
  oc.add_constraint(D <= 5);

  print_constraints(oc, "*** oc ***");

  oc.affine_preimage(D, 4*A - B + 2*C + 5*D - 1, 3);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A == 2);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C >= -3);
  known_result.add_constraint(5*D <= 14);
  bool ok = check_result(oc, known_result, "1.98e-6", "9.26e-7", "5.25e-7");

  print_constraints(oc,
                    "*** oc.affine_preimage(D, 4*A - B + 2*C + 5*D - 1, 3) ***");

 return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(sum_preimage_transfers_unary_bound_to_sum);
  DO_TEST(negative_self_preimage_transfers_unary_bound_to_difference);
  DO_TEST(difference_preimage_uses_other_nonnegative_axis);
  DO_TEST(negative_sum_preimage_derives_sum_upper_bound);
  DO_TEST(unbounded_difference_preimage_preserves_other_axis_bounds);
  DO_TEST(double_self_preimage_derives_fractional_lower_bound);
  DO_TEST(scaled_difference_preimage_retains_exact_difference);
  DO_TEST(negative_denominator_difference_preimage_reverses_relation);
  DO_TEST(positive_self_multivariate_preimage_derives_fractional_lower_bound);
  DO_TEST(negative_denominator_self_preimage_forgets_unary_bound);
  DO_TEST(negative_denominator_other_axis_preimage_projects_target);
  DO_TEST(negative_self_multivariate_preimage_retains_difference_bound);
  DO_TEST(positive_self_multivariate_preimage_derives_fractional_upper_bound);
  DO_TEST(fixed_contributors_tighten_four_axis_preimage);
END_MAIN
