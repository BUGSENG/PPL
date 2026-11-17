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

namespace {

/*!
  @verifies PPL-SPEC-001211
*/
bool
fully_overlapping_multivariate_preimage_has_universe_octagonal_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(A - C + B - 2);
  Linear_Expression e2(A + B + 1);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A >= 1);
  oct.add_constraint(A <= 2);
  oct.add_constraint(B <= 3);
  oct.add_constraint(C >= -1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);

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
reject_expression_preimage_rhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);

  try {
    // This is an incorrect use of method
    // Octagonal_Shape::generalized_affine_preimage(lhs, r, rhs):
    // it is illegal to use a variable in the `rhs' expression that
    // does not appear in the octagon.
    oct.generalized_affine_preimage(A + B, GREATER_OR_EQUAL, B + C);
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
  @verifies PPL-SPEC-001211
*/
bool
reject_expression_preimage_lhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // Octagonal_Shape::generalized_affine_preimage(lhs, r, rhs):
    // it is illegal to use a variable in the `lhs' expression that
    // does not appear in the octagon.
    oct.generalized_affine_preimage(B + C, LESS_OR_EQUAL, A + 1);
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
  @verifies PPL-SPEC-001211
*/
bool
reject_expression_preimage_strict_less_relation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A >= 1);
  oct.add_constraint(C + B >= 1);

  try {
    // This is an incorrect use of method
    // Octagonal_Shape::generalized_affine_preimage(lhs, r, rhs):
    // it is illegal to use a strict relation symbol.
    oct.generalized_affine_preimage(B + C, LESS_THAN, A + 1);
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
  @verifies PPL-SPEC-001211
*/
bool
scaled_multivariate_lhs_preimage_filters_old_rhs_axis() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(2*A + 3*B - 1);
  Linear_Expression e2(B - 1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 1);
  oct.add_constraint(B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= -4);

  oct.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(2*A + 3*B - 1, "
                    "LESS_OR_EQUAL, B - 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
incompatible_sum_postcondition_has_empty_preimage() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(A + B);
  Linear_Expression e2(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B >= -2);
  oct.add_constraint(A + B <= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A + B, "
                    "GREATER_OR_EQUAL, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
multivariate_constant_update_preimage_forgets_all_updated_axes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(A + B - 2*C + 2);
  Linear_Expression e2(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B >= -2);
  oct.add_constraint(C <= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);

  oct.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A + B - 2*C + 2, "
                    "LESS_OR_EQUAL, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
difference_lhs_constant_preimage_preserves_other_axes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Linear_Expression e1(A - B + 2);
  Linear_Expression e2(2);

  TOctagonal_Shape oct(4);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B >= -2);
  oct.add_constraint(C <= -1);
  oct.add_constraint(D >= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(C <= -1);
  known_result.add_constraint(D >= 2);

  oct.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A - B + 2, "
                    "LESS_OR_EQUAL, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
incompatible_difference_postcondition_excludes_constant_rhs() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Linear_Expression e1(C - D - 5);
  Linear_Expression e2(3);

  TOctagonal_Shape oct(4);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B >= -2);
  oct.add_constraint(C <= -1);
  oct.add_constraint(D >= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(4, EMPTY);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C - D - 5, "
                    "GREATER_OR_EQUAL, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
compatible_difference_postcondition_forgets_updated_axes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Linear_Expression e1(C - D - 5);
  Linear_Expression e2(-11);

  TOctagonal_Shape oct(4);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B >= -2);
  oct.add_constraint(C <= -1);
  oct.add_constraint(D >= 2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(B >= -2);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(C - D - 5, "
                    "GREATER_OR_EQUAL, -11) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
false_constant_guard_makes_preimage_empty() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(-5);
  Linear_Expression e2(-1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(-5, "
                    "GREATER_OR_EQUAL, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
true_constant_guard_preserves_postcondition() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(-5);
  Linear_Expression e2(-1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(B >= -2);

  oct.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(-5, "
                    "LESS_OR_EQUAL, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
copy_upper_update_detects_incompatible_difference_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= -4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.generalized_affine_preimage(A, LESS_OR_EQUAL, B + 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, B + 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
scaled_copy_upper_update_projects_bounded_target() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B <= 14);

  oct.generalized_affine_preimage(A, LESS_OR_EQUAL, 2*B + 3, 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, 2*B + 3, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
other_axis_upper_update_tightens_source_interval() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= -5);
  known_result.add_constraint(A <= 10);

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, A + 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, A + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_copy_upper_update_uses_difference_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(4*B <= 5);

  oct.generalized_affine_preimage(A, LESS_OR_EQUAL, 2*B + 3, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "LESS_OR_EQUAL, 2*B + 3, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_copy_upper_update_tightens_both_source_endpoints() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= -6);
  known_result.add_constraint(A <= 5);

  oct.generalized_affine_preimage(B, LESS_OR_EQUAL, -A + 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -A + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
copy_lower_update_preserves_projected_source_interval() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= -6);
  known_result.add_constraint(A <= 10);

  oct.generalized_affine_preimage(B, GREATER_OR_EQUAL, A + 3);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, A + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_denominator_copy_lower_update_projects_target() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B <= 14);

  oct.generalized_affine_preimage(A, GREATER_OR_EQUAL, 2*B + 3, -2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "GREATER_OR_EQUAL, 2*B + 3, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_copy_lower_update_derives_fractional_source_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 10);
  oct.add_constraint(A >= -11);
  oct.add_constraint(B >= -2);
  oct.add_constraint(B - A <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A >= -1);
  known_result.add_constraint(A <= 10);

  oct.generalized_affine_preimage(B, GREATER_OR_EQUAL, -A + 3);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -A + 3) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(fully_overlapping_multivariate_preimage_has_universe_octagonal_hull);
  DO_TEST(reject_expression_preimage_rhs_outside_space);
  DO_TEST(reject_expression_preimage_lhs_outside_space);
  DO_TEST(reject_expression_preimage_strict_less_relation);
  DO_TEST(scaled_multivariate_lhs_preimage_filters_old_rhs_axis);
  DO_TEST(incompatible_sum_postcondition_has_empty_preimage);
  DO_TEST(multivariate_constant_update_preimage_forgets_all_updated_axes);
  DO_TEST(difference_lhs_constant_preimage_preserves_other_axes);
  DO_TEST(incompatible_difference_postcondition_excludes_constant_rhs);
  DO_TEST(compatible_difference_postcondition_forgets_updated_axes);
  DO_TEST(false_constant_guard_makes_preimage_empty);
  DO_TEST(true_constant_guard_preserves_postcondition);
  DO_TEST(copy_upper_update_detects_incompatible_difference_bound);
  DO_TEST(scaled_copy_upper_update_projects_bounded_target);
  DO_TEST(other_axis_upper_update_tightens_source_interval);
  DO_TEST(negative_denominator_copy_upper_update_uses_difference_bound);
  DO_TEST(negative_copy_upper_update_tightens_both_source_endpoints);
  DO_TEST(copy_lower_update_preserves_projected_source_interval);
  DO_TEST(negative_denominator_copy_lower_update_projects_target);
  DO_TEST(negative_copy_lower_update_derives_fractional_source_bound);
END_MAIN
