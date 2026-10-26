/* Test Octagonal_Shape::affine_form_image on interval linear forms.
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

// Tests space_dimensions and trivial cases.
/*! @verifies PPL-SPEC-001236 */
bool
octagonal_affine_form_image_dimension_and_empty_cases() {
  Variable A(0);
  Variable B(1);
  FP_Octagonal_Shape oc1(0);
  bool ok1 = false;
  FP_Linear_Form l(A);

  try {
      oc1.affine_form_image(A, l);
  }
  catch(std::invalid_argument&) {
    nout << "oc1_space_dim < lf_space_dim" << endl;
    ok1 = true;
  }

  bool ok2 = false;
  FP_Octagonal_Shape oc2(1);

  try {
    oc2.affine_form_image(B, l);
  }
  catch(std::invalid_argument&) {
    nout << "space_dim < var_id + 1" << endl;
    oc2.affine_form_image(A, l);
    Constraint_System cs(A < A);
    oc2.add_constraints(cs);
    oc2.affine_form_image(A, l);
    ok2 = true;
  }

  return ok1 && ok2;
}

// Tests affine_form_image(A, [-2, 1]).
/*! @verifies PPL-SPEC-001236 */
bool
octagonal_assign_interval_constant() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Interval free_term(-2);
  free_term.join_assign(1);
  FP_Linear_Form l(free_term);
  oc1.affine_form_image(A, l);
  print_constraints(oc1, "*** oc1.affine_form_image(A, [-2, 1]) ***");

  FP_Octagonal_Shape known_result(3);
  known_result.add_constraint(A >= -2);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(A <= 1);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (oc1 == known_result);

  return ok;
}


// Tests affine_form_image(A, [-1, -1]*A + [0.5, 2]).
/*! @verifies PPL-SPEC-001236 */
bool octagonal_negate_self_with_positive_interval_offset() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Interval free_term(static_cast<FP_Interval::boundary_type>(0.5));
  free_term.join_assign(2);
  FP_Linear_Form l(-A);
  l += free_term;
  print_constraints(oc1, "*** oc1 ***");
  oc1.affine_form_image(A, l);
  print_constraints(oc1, "*** oc1.affine_form_image(A, -A + [0.5, 2]) ***");

  FP_Octagonal_Shape known_result(3);
  known_result.add_constraint(-2 * A <= 3);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(2*B - 2*A <= 7);
  known_result.add_constraint(2*A + 2*B >= -5);
  print_constraints(known_result, "*** known_result ***");
  bool ok = (oc1 == known_result);

  return ok;

}


// Tests affine_form_image(B, [1, 1]*B + [-1.5, 3.5]).
/*! @verifies PPL-SPEC-001236 */
bool octagonal_translate_self_with_mixed_interval_offset() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Interval free_term(static_cast<FP_Interval::boundary_type>(-1.5));
  free_term.join_assign(static_cast<FP_Interval::boundary_type>(3.5));
  FP_Linear_Form l(B);
  l += free_term;
  oc1.affine_form_image(B, l);
  print_constraints(oc1, "*** oc1.affine_form_image(B, B + [-1.5, 3.5]) ***");

  FP_Octagonal_Shape known_result(3);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(2*B <= 11);
  known_result.add_constraint(2*B + 2*A <= 15);
  known_result.add_constraint(-2*B + 2*A <= 9);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (oc1 == known_result);

  return ok;
}

// Tests affine_form_image(A, [1, 1]*B + [-2, 0.5]).
/*! @verifies PPL-SPEC-001236 */
bool octagonal_copy_other_coordinate_with_interval_offset() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Interval free_term(-2);
  free_term.join_assign(static_cast<FP_Interval::boundary_type>(0.5));
  FP_Linear_Form l(B);
  l += free_term;
  oc1.affine_form_image(A, l);
  print_constraints(oc1, "*** oc1.affine_form_image(A, B + [-2, 0.5]) ***");

  FP_Octagonal_Shape known_result(3);
  known_result.add_constraint(2*A <= 5);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(B - A <= 2);
  known_result.add_constraint(2*A - 2*B <= 1);
  known_result.add_constraint(2*A + 2*B <= 9);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (oc1 == known_result);

  return ok;
}

// Tests affine_form_image(B, [1, 1]*A + [-3, 1]).
/*! @verifies PPL-SPEC-001236 */
bool octagonal_copy_first_coordinate_into_second() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Interval free_term(-3);
  free_term.join_assign(1);
  FP_Linear_Form l(A);
  l += free_term;
  oc1.affine_form_image(B, l);
  print_constraints(oc1, "*** oc1.affine_form_image(B, A + [-3, 1]) ***");

  FP_Octagonal_Shape known_result(3);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B <= 3);
  known_result.add_constraint(B - A <= 1);
  known_result.add_constraint(A - B <= 3);
  known_result.add_constraint(A + B <= 5);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (oc1 == known_result);

  return ok;
}

// Tests affine_form_image(B, [-1, -1]*A + [0, 4]).
/*! @verifies PPL-SPEC-001236 */
bool octagonal_negate_first_coordinate_into_second() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Interval free_term(0);
  free_term.join_assign(4);
  FP_Linear_Form l(-A);
  l += free_term;
  oc1.affine_form_image(B, l);
  print_constraints(oc1, "*** oc1.affine_form_image(B, -A + [0, 4]) ***");

  FP_Octagonal_Shape known_result(3);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(-B <= 2);
  known_result.add_constraint(-B - A <= 0);
  known_result.add_constraint(A - B <= 4);
  known_result.add_constraint(A + B <= 4);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (oc1 == known_result);

  return ok;
}

// Tests affine_form_image(A, [-1, -1]*B + [0, 2]).
/*! @verifies PPL-SPEC-001236 */
bool octagonal_negate_second_coordinate_into_first() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Interval free_term(0);
  free_term.join_assign(2);
  FP_Linear_Form l(-B);
  l += free_term;
  oc1.affine_form_image(A, l);
  print_constraints(oc1, "*** oc1.affine_form_image(A, -B + [0, 2]) ***");

  FP_Octagonal_Shape known_result(3);
  known_result.add_constraint(-A <= 2);
  known_result.add_constraint(B <= 2);
  known_result.add_constraint(-B - A <= 0);
  known_result.add_constraint(-A + B <= 4);
  known_result.add_constraint(A + B <= 2);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (oc1 == known_result);

  return ok;
}

// Tests affine_form_image(B, [-0.5, 0.5]*A).
/*! @verifies PPL-SPEC-001236 */
bool octagonal_assign_zero_crossing_interval_coefficient() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Interval coeff(static_cast<FP_Interval::boundary_type>(-0.5));
  coeff.join_assign(static_cast<FP_Interval::boundary_type>(0.5));
  FP_Linear_Form l(A);
  l *= coeff;
  oc1.affine_form_image(B, l);
  print_constraints(oc1, "*** oc1.affine_form_image(B, [-0.5, 0.5]*A) ***");

  FP_Octagonal_Shape known_result(3);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(-B + A <= 3);
  known_result.add_constraint(A + B <= 3);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (oc1 == known_result);

  return ok;
}


// Tests affine_form_image(A, i + i0*A + i1*B) where
// i = [0, 2], i0 = [1, 1] and i1 = [1, 2].
/*! @verifies PPL-SPEC-001236 */
bool octagonal_assign_sum_with_uncertain_positive_coefficient() {

  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(2);
  oc1.add_constraint(A >= 0);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(B >= 0);
  oc1.add_constraint(B <= 2);
  oc1.add_constraint(A - B >= 0);
  FP_Interval tmp(1);
  FP_Linear_Form l(A);
  l *= tmp;
  tmp.lower() = 0;
  tmp.upper() = 2;
  l += tmp;
  tmp.lower() = 1;
  tmp.upper() = 2;
  l += tmp * FP_Linear_Form(B);
  oc1.affine_form_image(A,l);
  print_constraints(oc1, "*** oc1.affine_form_image(A, i + i0*A + i1*B) ***");

  FP_Octagonal_Shape know_result(2);
  know_result.add_constraint(A >= 0);
  know_result.add_constraint(A <= 8);
  know_result.add_constraint(B >= 0);
  know_result.add_constraint(B <= 2);
  know_result.add_constraint(A - B <= 6);
  know_result.add_constraint(A + B <= 10);
  know_result.add_constraint(-A + B <= 0);
  know_result.add_constraint(-A - B <= 0);
  print_constraints(know_result, "*** know_result ***");

  bool ok = (oc1 == know_result);

  return ok;
}

} //namespace

BEGIN_MAIN
  DO_TEST(octagonal_affine_form_image_dimension_and_empty_cases);
  DO_TEST(octagonal_assign_interval_constant);
  DO_TEST(octagonal_negate_self_with_positive_interval_offset);
  DO_TEST(octagonal_translate_self_with_mixed_interval_offset);
  DO_TEST(octagonal_copy_other_coordinate_with_interval_offset);
  DO_TEST(octagonal_copy_first_coordinate_into_second);
  DO_TEST(octagonal_negate_first_coordinate_into_second);
  DO_TEST(octagonal_negate_second_coordinate_into_first);
  DO_TEST(octagonal_assign_zero_crossing_interval_coefficient);
  DO_TEST(octagonal_assign_sum_with_uncertain_positive_coefficient);
END_MAIN
