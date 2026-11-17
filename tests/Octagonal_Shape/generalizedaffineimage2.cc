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
expression_update_preserves_hidden_empty_input() {
  Variable x(0);
  Variable y(1);
  Linear_Expression e1(x + 2);
  Linear_Expression e2(x - 2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= 4);
  oct.add_constraint(x <= -6);
  oct.add_constraint(y == 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(x + 2, "
                         "LESS_OR_EQUAL, x - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
constant_lhs_equality_preserves_explicit_empty_input() {
  Variable x(0);
  Variable y(1);
  Linear_Expression e1(6);
  Linear_Expression e2(x - 4);

  TOctagonal_Shape oct(2, EMPTY);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);

  oct.generalized_affine_image(e1, EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(6, "
                    "EQUAL, x-4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
constant_rhs_expression_upper_update_replaces_target() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(B);
  Linear_Expression e2(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B >= 0);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 1);

  oct.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B, "
                         "LESS_OR_EQUAL, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
offset_lhs_equality_fixes_target() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(A + 5);
  Linear_Expression e2(4);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 0);
  oct.add_constraint(B >= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.affine_image(A, Linear_Expression(-1));

  oct.generalized_affine_image(e1, EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(A+5, "
                    "EQUAL, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
constant_lhs_guard_tightens_axis_in_sum_equality() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(2);
  Linear_Expression e2(B);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A + B == 0);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= -1);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(A + B == 0);

  oct.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(2, "
                         "GREATER_OR_EQUAL, B) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
offset_lhs_upper_update_creates_sum_and_difference_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(C + 1);
  Linear_Expression e2(A - 3);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A - B == 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(C <= -3);
  known_result.add_constraint(A + B <= 2);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(A - C >= 4);

  oct.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(C + 1, "
                         "LESS_OR_EQUAL, A - 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
offset_lhs_equality_matches_affine_copy() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(C + 1);
  Linear_Expression e2(A + 2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.affine_image(C, A + 1);

  oct.generalized_affine_image(e1, EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_image(C+1, EQUAL, A+2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
offset_lhs_lower_update_preserves_untouched_sum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(B - 1);
  Linear_Expression e2(A - 2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B - A >= -1);
  known_result.add_constraint(C + A <= 2);
  known_result.add_constraint(A <= 1);

  oct.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(B - 1, "
                         "GREATER_OR_EQUAL, A - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
negative_lhs_upper_update_reverses_difference_relation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(-C + 3);
  Linear_Expression e2(-B + 4);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C >= B - 1);
  known_result.add_constraint(A - B == 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(C - A >= -1);
  known_result.add_constraint(A <= 1);

  oct.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(-C + 3, "
                         "LESS_OR_EQUAL, -B + 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
negative_lhs_lower_update_preserves_other_equality_class() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(-C + 3);
  Linear_Expression e2(-B + 4);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A - B == 0);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + A <=2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.add_constraint(C <= B - 1);
  known_result.add_constraint(A - B == 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(C + A <= 1);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(B + A <= 2);

  oct.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(-C + 3, "
                         "GREATER_OR_EQUAL, -B + 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001210
*/
bool
contradictory_constant_lhs_guard_makes_image_empty() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(2);
  Linear_Expression e2(B);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A + B == 0);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= -1);
  known_result.add_constraint(B >= 2);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(A + B == 0);

  oct.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct, "*** oct.generalized_affine_image(2, "
                         "LESS_OR_EQUAL, B) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(expression_update_preserves_hidden_empty_input);
  DO_TEST(constant_lhs_equality_preserves_explicit_empty_input);
  DO_TEST(constant_rhs_expression_upper_update_replaces_target);
  DO_TEST(offset_lhs_equality_fixes_target);
  DO_TEST(constant_lhs_guard_tightens_axis_in_sum_equality);
  DO_TEST(offset_lhs_upper_update_creates_sum_and_difference_bounds);
  DO_TEST(offset_lhs_equality_matches_affine_copy);
  DO_TEST(offset_lhs_lower_update_preserves_untouched_sum);
  DO_TEST(negative_lhs_upper_update_reverses_difference_relation);
  DO_TEST(negative_lhs_lower_update_preserves_other_equality_class);
  DO_TEST(contradictory_constant_lhs_guard_makes_image_empty);
END_MAIN
