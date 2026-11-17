/* Test Box::affine_image().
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
  @verifies PPL-SPEC-001021
*/
bool
copy_axis_overwrites_previous_target_bounds() {
  Variable A(0);
  Variable B(1);

  TBox box(3);
  box.add_constraint(A <= 2);
  box.add_constraint(B <= 4);

  print_constraints(box, "*** box ***");

  box.affine_image(A, B);

  Rational_Box known_result(3);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B <= 4);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_image(A, B) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
translate_axis_updates_unary_bounds() {
  Variable A(0);
  Variable B(1);

  TBox box(3);
  box.add_constraint(A <= 2);
  box.add_constraint(B <= 2);

  print_constraints(box, "*** box ***");

  box.affine_image(A, A + 4);

  Rational_Box known_result(3);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(A <= 6);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_image(A, A + 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
assign_constant_fixes_target_axis() {
  Variable A(0);
  Variable B(1);

  TBox box(3);
  box.add_constraint(A <= 2);
  box.add_constraint(B <= 2);

  print_constraints(box, "*** box ***");

  box.affine_image(A, Linear_Expression(4));

  Rational_Box known_result(3);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(A == 4);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_image(A, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
identity_assignment_preserves_constraints() {
  Variable A(0);
  Variable B(1);

  TBox box(3);
  box.add_constraint(A <= 2);
  box.add_constraint(B <= 2);

  print_constraints(box, "*** box ***");

  Rational_Box known_result(box);

  box.affine_image(A, A);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_image(A, A) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
scaled_self_translation_reduces_denominator() {
  Variable A(0);
  Variable B(1);

  TBox box(3);
  box.add_constraint(A <= 2);
  box.add_constraint(B <= 2);

  print_constraints(box, "*** box ***");

  box.affine_image(A, 2*A - 2, 2);

  Rational_Box known_result(3);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(B <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_image(A, 2*A - 2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
scaled_copy_reduces_denominator() {
  Variable A(0);
  Variable B(1);

  TBox box(3);
  box.add_constraint(A <= 2);
  box.add_constraint(B <= 4);

  print_constraints(box, "*** box ***");

  box.affine_image(B, 2*A, 2);

  Rational_Box known_result(3);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_image(B, 2*A, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
scaled_offset_copy_reduces_denominator() {
  Variable A(0);
  Variable B(1);

  TBox box(3);
  box.add_constraint(A <= 2);
  box.add_constraint(B <= 4);

  print_constraints(box, "*** box ***");

  box.affine_image(B, 3*A + 3, 3);

  Rational_Box known_result(3);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B <= 3);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_image(B, 3*A + 3, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
negative_denominator_combination_encloses_extrema() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A <= 1);
  box.add_constraint(A >= 0);
  box.add_constraint(B <= 2);
  box.add_constraint(B >= -1);

  print_constraints(box, "*** box ***");

  box.affine_image(A, -2*A - 3*B + 1, -5);

  Rational_Box known_result(2);
  known_result.add_constraint(5*A >= -4);
  known_result.add_constraint(5*A <= 7);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(B >= -1);

  bool ok = check_result(box, known_result, "1.08e-7", "9.62e-8", "9.54e-8");

  print_constraints(box, "*** box.affine_image(A, -2*A - 3*B + 1, -5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
mixed_sign_three_axis_image_keeps_finite_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 2);
  box.add_constraint(C >= 3);

  print_constraints(box, "*** box ***");

  box.affine_image(C, A + 2*B -3*C + 2, 4);

  Rational_Box known_result(3);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(2*C <= -1);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_image(C, A + 2*B -3*C + 2, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
negative_denominator_image_keeps_one_sided_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBox box(4);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 2);
  box.add_constraint(B >= 1);
  box.add_constraint(C <= 0);
  box.add_constraint(D == 3);

  print_constraints(box, "*** box ***");

  box.affine_image(A, -B + 2*C + 1, -3);

  Rational_Box known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(C <= 0);
  known_result.add_constraint(D == 3);

  bool ok = check_result(box, known_result, "7.95e-8", "7.95e-8", "7.95e-8");

  print_constraints(box, "*** box.affine_image(A, -B + 2*C + 1, -3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
unbounded_expression_operand_frees_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 2);

  print_constraints(box, "*** box ***");

  box.affine_image(A, 2*B + C + 2, 4);

  Rational_Box known_result(3);
  known_result.add_constraint(B <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.affine_image(A, 2*B + C + 2, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
reject_translation_with_zero_denominator() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 2);

  Linear_Expression coeff1 = A + 1;

  try {
    // This is an incorrect use of method
    // Box::affine_image(v, expr, d): it is illegal to apply
    // the method to a linear expression with the denominator equal to
    // zero.
    Coefficient d = 0;
    box.affine_image(A, coeff1, d);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
reject_target_axis_outside_space() {
  Variable A(0);
  Variable B(1);

  TBox box(1);
  box.add_constraint(A >= 1);

  try {
    // This is an invalid used of the method
    // Box::affine_image(v, expr, d): it is illegal to
    // apply this method to a variable that is not in the space of
    // the polyhedron.
    box.affine_image(B, A + 1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
reject_expression_axis_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(B >= 1);

  try {
    // This is an invalid used of the method
    // Box::affine_image(v, expr, d): it is illegal to
    // use a variable in the expression that does not appear in the
    // space of the polyhedron.
    box.affine_image(B, A + C + 1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001021
*/
bool
reject_scaled_image_with_zero_denominator() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 2);

  Linear_Expression coeff1 = 2*A + 1;

  try {
    // This is an incorrect use of method
    // Box::affine_image(v, expr, d): it is illegal to apply
    // the method to a linear expression with the denominator equal to
    // zero.
    Coefficient d = 0;
    box.affine_image(A, coeff1, d);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(copy_axis_overwrites_previous_target_bounds);
  DO_TEST(translate_axis_updates_unary_bounds);
  DO_TEST(assign_constant_fixes_target_axis);
  DO_TEST(identity_assignment_preserves_constraints);
  DO_TEST(scaled_self_translation_reduces_denominator);
  DO_TEST(scaled_copy_reduces_denominator);
  DO_TEST(scaled_offset_copy_reduces_denominator);
  DO_TEST(negative_denominator_combination_encloses_extrema);
  DO_TEST(mixed_sign_three_axis_image_keeps_finite_upper_bound);
  DO_TEST(negative_denominator_image_keeps_one_sided_bound);
  DO_TEST(unbounded_expression_operand_frees_target);
  DO_TEST(reject_translation_with_zero_denominator);
  DO_TEST(reject_target_axis_outside_space);
  DO_TEST(reject_expression_axis_outside_space);
  DO_TEST(reject_scaled_image_with_zero_denominator);
END_MAIN
