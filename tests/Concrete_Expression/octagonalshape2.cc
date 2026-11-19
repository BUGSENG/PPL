/* Test Octagonal_Shape::refine_fp_interval_abstract_store and
   Octagonal_Shape::refine_with_linear_form_inequality.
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
#include <initializer_list>
#include <vector>

namespace {

// Tests trivial cases.
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_linear_form_refinement_dimension_and_empty_cases() {
  Variable A(0);
  FP_Octagonal_Shape oc1(0);
  bool ok1 = false;
  FP_Linear_Form l1(A);
  FP_Linear_Form l2;
  try {
      oc1.refine_with_linear_form_inequality(l1, l2);
  }
  catch(std::invalid_argument&) {
    nout << "space_dim < left_space_dim" << endl;
    ok1 = true;
  }

  bool ok2 = false;
  try {
    oc1.refine_with_linear_form_inequality(l2, l1);
  }
  catch(std::invalid_argument&) {
    nout << "space_dim < right_space_dim" << endl;
    FP_Octagonal_Shape oc2(1);
    oc2.refine_with_linear_form_inequality(l1, l1);
    oc2.refine_with_linear_form_inequality(-l1, l1);
    oc2.refine_with_linear_form_inequality(l1, -l1);
    FP_Interval tmp(0);
    l1 -= A;
    l1 += tmp;
    l2 += tmp;
    oc2.refine_with_linear_form_inequality(l1, l2);
    ok2 = true;
  }

  return ok1 && ok2;
}

// Tests [-1, 2] <= [-4, -1] + A and [-4, -1] + A <= [-1, 2].
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_shifted_coordinate_against_interval() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(oc1);
  FP_Interval tmp(-1);
  tmp.join_assign(2);
  FP_Linear_Form l1(tmp);
  FP_Linear_Form l2(A);
  tmp.lower() = -4;
  tmp.upper() = -1;
  l2 += tmp;
  oc1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(oc1, "*** [-1, 2] <= [-4, -1] + A ***");

  known_result.add_constraint(-A <= 0);
  print_constraints(known_result, "*** known_result1 ***");

  bool ok1 = (oc1 == known_result);

  oc1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(oc1, "*** [-4, -1] + A <= [-1, 2] ***");

  known_result.add_constraint(A <= 6);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (oc1 == known_result);

  return ok1 && ok2;

}

// Tests [3.5, 6] <= [-2.5, 0] - A and [-2.5, 0] - A <= [3.5, 6].
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_negated_coordinate_against_positive_interval() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(oc1);
  FP_Interval tmp(static_cast<FP_Interval::boundary_type>(3.5));
  tmp.join_assign(6);
  FP_Linear_Form l1(tmp);
  FP_Linear_Form l2(-A);
  tmp.lower() = static_cast<FP_Interval::boundary_type>(-2.5);
  tmp.upper() = 0;
  l2 += tmp;
  oc1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(oc1, "*** [3.5, 6] <= [-2.5, 0] - A ***");

  known_result.add_constraint(2*A <= -7);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (oc1 == known_result);

  oc1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(oc1, "*** [-2.5, 0] - A <= [3.5, 6] ***");

  known_result.add_constraint(2*A >= -17);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (oc1 == known_result);

  return ok1 && ok2;

}

// Tests [-0.5, 1] + A <= [2.5, 5] + B and [2.5, 5] + B <= [-0.5, 1] + A.
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_difference_with_interval_offsets() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(oc1);
  FP_Interval tmp(static_cast<FP_Interval::boundary_type>(-0.5));
  tmp.join_assign(1);
  FP_Linear_Form l1(A);
  l1 += tmp;
  FP_Linear_Form l2(B);
  tmp.lower() = static_cast<FP_Interval::boundary_type>(2.5);
  tmp.upper() = 5;
  l2 += tmp;
  oc1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(oc1, "*** [-0.5, 1] + A <= [2.5, 5] + B ***");

  known_result.add_constraint(2*A - 2*B <= 11);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (oc1 == known_result);

  oc1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(oc1, "*** [2.5, 5] + B <= [-0.5, 1] + A ***");

  known_result.add_constraint(2*B - 2*A <= -3);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (oc1 == known_result);

  return ok1 && ok2;

}

// Tests [1, 3] + A <= [4, 4] - B and [4, 4] - B <= [1, 3] + A.
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_coordinate_sum_via_opposite_sign_forms() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(oc1);
  FP_Interval tmp(4);
  FP_Linear_Form l2(-B);
  l2 += tmp;
  FP_Linear_Form l1(A);
  tmp.lower() = 1;
  tmp.upper() = 3;
  l1 += tmp;
  oc1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(oc1, "*** [1, 3] + A <= [4, 4] - B ***");

  known_result.add_constraint(A + B <= 3);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (oc1 == known_result);

  oc1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(oc1, "*** [4, 4] - B <= [1, 3] + A ***");

  known_result.add_constraint(-B - A <= -1);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (oc1 == known_result);

  return ok1 && ok2;

}

// Tests [1, 4] - A <= [-2, -2] + B and [-2, -2] + B <= [1, 4] - A.
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_negated_sum_via_mixed_sign_forms() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(oc1);
  FP_Interval tmp(-2);
  FP_Linear_Form l2(B);
  l2 += tmp;
  FP_Linear_Form l1(-A);
  tmp.lower() = 1;
  tmp.upper() = 4;
  l1 += tmp;
  oc1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(oc1, "*** [1, 4] - A <= [-2, -2] + B ***");

  known_result.add_constraint(-B - A <= -3);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (oc1 == known_result);

  oc1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(oc1, "*** [4, 4] - B <= [1, 3] + A ***");

  known_result.add_constraint(-B - A <= -1);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (oc1 == known_result);

  return ok1 && ok2;

}

// Tests [-3, -0.5] - A <= [-2, -1] - B and [-2, -1] - B <= [-3, -0.5] - A.
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_reversed_difference_with_negative_offsets() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(oc1);
  FP_Interval tmp(-2);
  tmp.join_assign(-1);
  FP_Linear_Form l2(-B);
  l2 += tmp;
  FP_Linear_Form l1(-A);
  tmp.lower() = -3;
  tmp.upper() = static_cast<FP_Interval::boundary_type>(-0.5);
  l1 += tmp;
  oc1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(oc1, "*** [-3, -0.5] - A <= [-2, -1] - B ***");

  known_result.add_constraint(B - A <= 2);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (oc1 == known_result);

  oc1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(oc1, "*** [-2, -1] - B <= [-3, -0.5] - A ***");

  known_result.add_constraint(-2*B + 2*A <= 3);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (oc1 == known_result);

  return ok1 && ok2;

}

// Tests [1, 3] * B <= [-1.5, 0] * A.
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_uncertain_scaled_coordinates() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(oc1);
  FP_Interval tmp(1);
  tmp.join_assign(3);
  FP_Linear_Form l1(B);
  l1 *= tmp;
  FP_Linear_Form l2(A);
  tmp.lower() = static_cast<FP_Interval::boundary_type>(-1.5);
  tmp.upper() = 0;
  l2 *= tmp;
  oc1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(oc1, "*** [1, 3] * B <= [-1.5, 0] * A ***");

  print_constraints(known_result, "*** known_result ***");

  bool ok = (oc1 == known_result);

  return ok;
}

// Tests [0.25, 0.5] * A + [-2, -1] * B <= [-7, -2]
// and   [-7, -2] <= [0.25, 0.5] * A + [-2, -1] * B.
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_fractional_combination_against_negative_interval() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(oc1);

  FP_Interval tmp(-7);
  tmp.join_assign(-2);
  FP_Linear_Form l2(tmp);
  FP_Linear_Form l1(A);
  tmp.lower() = static_cast<FP_Interval::boundary_type>(0.25);
  tmp.upper() = static_cast<FP_Interval::boundary_type>(0.5);
  l1 *= tmp;
  tmp.lower() = -2;
  tmp.upper() = -1;
  l1 += tmp * FP_Linear_Form(B);
  oc1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(oc1, "*** [0.25, 0.5]*A + [-2, -1]*B <= [-7, -2] ***");

  known_result.add_constraint(2*B + 2*A <= 11);
  known_result.add_constraint(-2*B + 2*A <= 3);
  known_result.add_constraint(2*A <= 7);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (oc1 == known_result);

  oc1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(oc1, "*** [-7, -2] <= [0.25, 0.5]*A + [-2, -1]*B ***");

  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (oc1 == known_result);

  return ok1 && ok2;
}

// Tests [-5, -1] * A <= [2, 3] * B + [0.5, 1].
/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_negative_coefficient_interval_against_positive_term() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A - B <= 3);
  oc1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(oc1);
  FP_Interval tmp(2);
  tmp.join_assign(3);
  FP_Linear_Form l2(B);
  l2 *= tmp;
  tmp.lower() = static_cast<FP_Interval::boundary_type>(0.5);
  tmp.upper() = 1;
  l2 += tmp;
  FP_Linear_Form l1(A);
  tmp.lower() = -5;
  tmp.upper() = -1;
  l1 *= tmp;
  oc1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(oc1, "*** [-5, -1] * A <= [2, 3] * B + [0.5, 1] ***");

  known_result.add_constraint(B - A <= 17);
  known_result.add_constraint(B + A <= 21);
  known_result.add_constraint(-B - A <= 13);
  known_result.add_constraint(-B + A <= 17);
  known_result.add_constraint(A <= 19);
  known_result.add_constraint(-A <= 15);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (oc1 == known_result);

  return ok;
}

// Tests Octagonal_Shape<T>::refine_fp_interval_abstract_store.
/*! @verifies PPL-SPEC-001239 */
bool
octagonal_refine_interval_store_from_unary_bounds() {
  Variable A(0);
  Variable B(1);
  FP_Interval_Abstract_Store store(2);
  FP_Interval tmp(static_cast<FP_Interval::boundary_type>(-2.5));
  tmp.join_assign(static_cast<FP_Interval::boundary_type>(3.5));
  store.set_interval(A, tmp);
  tmp.lower() = -4;
  tmp.upper() = 4;
  store.set_interval(B, tmp);
  Octagonal_Shape<ANALYZER_FP_FORMAT> oc1(2);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(B <= 2);
  oc1.add_constraint(A >= -3);
  oc1.add_constraint(2*B >= -3);
  oc1.refine_fp_interval_abstract_store(store);

  tmp = store.get_interval(A);
  nout << "*** store.get_interval(A) ***" << endl
       << tmp << endl;

  FP_Interval known_result1(static_cast<FP_Interval::boundary_type>(-2.5));
  known_result1.join_assign(2);
  nout << "*** known_result1 ***" << endl
       << known_result1 << endl;

  bool ok1 = (tmp == known_result1);

  tmp = store.get_interval(B);
  nout << "*** store.get_interval(B) ***" << endl
       << tmp << endl;

  FP_Interval known_result2(static_cast<FP_Interval::boundary_type>(-1.5));
  known_result2.join_assign(2);
  nout << "*** known_result2 ***" << endl
       << known_result2 << endl;

  bool ok2 = (tmp == known_result2);

  return ok1 && ok2;
}

// Sparse middle coordinates with singleton and non-singleton coefficients.
/*! @verifies PPL-SPEC-001237 */
bool
check_sparse_interval_refinement(bool interval_coefficient) {
  const Variable A(0);
  const Variable C(2);
  const Variable D(3);
  Rational_Reference::Polyhedron box(4);
  for (dimension_type i = 0; i != 4; ++i) {
    const Variable coordinate(i);
    box.add_constraint(coordinate >= 0);
    box.add_constraint(coordinate <= 4);
  }
  const FP_Octagonal_Shape input(box.octagonal_shape<ANALYZER_FP_FORMAT>());
  Rational_Reference::Polyhedron expected(box);
  expected.add_constraint(A + D <= 3);
  const FP_Octagonal_Shape fp_expected(expected.octagonal_shape<ANALYZER_FP_FORMAT>());

  FP_Interval left_constant(-1);
  left_constant.join_assign(1);
  FP_Interval right_constant(0);
  right_constant.join_assign(2);
  FP_Linear_Form left(A + D);
  left += left_constant;
  const FP_Linear_Form right(right_constant);
  if (interval_coefficient) {
    FP_Interval coefficient(0);
    coefficient.join_assign(1);
    left += coefficient * FP_Linear_Form(C);
  }
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  FP_Octagonal_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);

  // Every selection implies A+D<=3, since C>=0.  The endpoints -1,
  // 2 and (when present) coefficient 0 admit every point satisfying it.
  nout << (interval_coefficient ? "*** A+D+[0,1]*C+[-1,1]<=[0,2] ***\n"
                               : "*** A+D+[-1,1]<=[0,2] ***\n");
  print_constraints(result, "*** sparse interval refinement ***");
  print_constraints(expected, "*** exact union oracle ***");
  return box.OK() && box.space_dimension() == 4
    && result.OK() && result.space_dimension() == 4
    && expected.OK() && expected.space_dimension() == 4
    && fp_expected.OK() && fp_expected.space_dimension() == 4
    && result == fp_expected && Rational_Reference::Polyhedron(result) == expected
    && input.OK() && input.space_dimension() == 4
    && Rational_Reference::Polyhedron(input) == box
    && left.OK() && right.OK()
    && left.space_dimension() == 4 && right.space_dimension() == 0
    && saved_left.space_dimension() == 4 && saved_right.space_dimension() == 0
    && left == saved_left && right == saved_right;
}

/*!
  \brief Check sparse interval refinement.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
sparse_interval_refinement() {
  bool ok = check_sparse_interval_refinement(false);
  ok &= check_sparse_interval_refinement(true);
  return ok;
}

// A constant left form and sparse interval coefficients on the right.
/*! @verifies PPL-SPEC-001237 */
bool
right_sparse_interval_refinement() {
  const Variable A(0);
  const Variable C(2);
  const Variable D(3);
  Rational_Reference::Polyhedron box(4);
  for (dimension_type i = 0; i != 4; ++i) {
    const Variable coordinate(i);
    box.add_constraint(coordinate >= -4);
    box.add_constraint(coordinate <= 0);
  }
  const FP_Octagonal_Shape input(box.octagonal_shape<ANALYZER_FP_FORMAT>());
  Rational_Reference::Polyhedron expected(box);
  expected.add_constraint(A + D >= -3);
  const FP_Octagonal_Shape fp_expected(expected.octagonal_shape<ANALYZER_FP_FORMAT>());

  FP_Interval left_constant(-2);
  left_constant.join_assign(0);
  const FP_Linear_Form left(left_constant);
  FP_Interval right_constant(-1);
  right_constant.join_assign(1);
  FP_Interval coefficient(0);
  coefficient.join_assign(1);
  FP_Linear_Form right(A + D);
  right += coefficient * FP_Linear_Form(C);
  right += right_constant;
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  FP_Octagonal_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);

  // Since C<=0, every selection implies A+D>=-3.  The endpoints -2,
  // 1 and coefficient 0 admit every point satisfying this bound.
  print_constraints(result, "*** [-2,0]<=A+D+[0,1]*C+[-1,1] ***");
  print_constraints(expected, "*** exact union oracle ***");
  return box.OK() && box.space_dimension() == 4
    && result.OK() && result.space_dimension() == 4
    && expected.OK() && expected.space_dimension() == 4
    && fp_expected.OK() && fp_expected.space_dimension() == 4
    && result == fp_expected && Rational_Reference::Polyhedron(result) == expected
    && input.OK() && input.space_dimension() == 4
    && Rational_Reference::Polyhedron(input) == box
    && left.OK() && right.OK()
    && left.space_dimension() == 0 && right.space_dimension() == 4
    && saved_left.space_dimension() == 0 && saved_right.space_dimension() == 4
    && left == saved_left && right == saved_right;
}

// Sparse interval coefficients on both sides of the relation.
/*! @verifies PPL-SPEC-001237 */
bool
mixed_sparse_interval_refinement() {
  const Variable A(0);
  const Variable C(2);
  const Variable D(3);
  Rational_Reference::Polyhedron box(4);
  for (dimension_type i = 0; i != 4; ++i) {
    const Variable coordinate(i);
    box.add_constraint(coordinate >= 0);
    box.add_constraint(coordinate <= 4);
  }
  const FP_Octagonal_Shape input(box.octagonal_shape<ANALYZER_FP_FORMAT>());
  Rational_Reference::Polyhedron expected(box);
  expected.add_constraint(A - C <= 3);
  const FP_Octagonal_Shape fp_expected(expected.octagonal_shape<ANALYZER_FP_FORMAT>());

  FP_Interval left_constant(-1);
  left_constant.join_assign(1);
  FP_Interval right_constant(0);
  right_constant.join_assign(2);
  FP_Interval coefficient(0);
  coefficient.join_assign(1);
  FP_Linear_Form left(A);
  left += coefficient * FP_Linear_Form(D);
  left += left_constant;
  FP_Linear_Form right(C);
  right *= coefficient;
  right += right_constant;
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  FP_Octagonal_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);

  // Nonnegative C and D imply A-C<=3 for every selection.  Choosing
  // coefficients 0 on D and 1 on C, and constants -1 and 2, is sufficient.
  print_constraints(result,
                    "*** A+[0,1]*D+[-1,1]<=[0,1]*C+[0,2] ***");
  print_constraints(expected, "*** exact union oracle ***");
  return box.OK() && box.space_dimension() == 4
    && result.OK() && result.space_dimension() == 4
    && expected.OK() && expected.space_dimension() == 4
    && fp_expected.OK() && fp_expected.space_dimension() == 4
    && result == fp_expected && Rational_Reference::Polyhedron(result) == expected
    && input.OK() && input.space_dimension() == 4
    && Rational_Reference::Polyhedron(input) == box
    && left.OK() && right.OK()
    && left.space_dimension() == 4 && right.space_dimension() == 3
    && saved_left.space_dimension() == 4 && saved_right.space_dimension() == 3
    && left == saved_left && right == saved_right;
}

/*! @verifies PPL-SPEC-001237 */
bool
check_sign_dispatch_refinement(const Rational_Reference::Polyhedron& box,
                              const Rational_Reference::Polyhedron& expected,
                              const FP_Linear_Form& left,
                              const FP_Linear_Form& right,
                              dimension_type left_dimension,
                              dimension_type right_dimension,
                              const char* label) {
  const FP_Octagonal_Shape input(box.octagonal_shape<ANALYZER_FP_FORMAT>());
  const FP_Octagonal_Shape fp_expected(expected.octagonal_shape<ANALYZER_FP_FORMAT>());
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  FP_Octagonal_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);
  print_constraints(result, label);
  print_constraints(expected, "*** exact geometric oracle ***");
  return box.OK() && box.space_dimension() == 4
    && expected.OK() && expected.space_dimension() == 4
    && result.OK() && result.space_dimension() == 4
    && fp_expected.OK() && fp_expected.space_dimension() == 4
    && result == fp_expected && Rational_Reference::Polyhedron(result) == expected
    && input.OK() && input.space_dimension() == 4
    && Rational_Reference::Polyhedron(input) == box
    && left.OK() && right.OK()
    && left.space_dimension() == left_dimension
    && right.space_dimension() == right_dimension
    && saved_left.space_dimension() == left_dimension
    && saved_right.space_dimension() == right_dimension
    && left == saved_left && right == saved_right;
}

// Negative identity, same-variable doubling, and generic zero boundaries.
/*!
  \brief Check sign dispatch refinement.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
sign_dispatch_refinement() {
  const Variable A(0);
  Rational_Reference::Polyhedron negative_box(4);
  Rational_Reference::Polyhedron positive_box(4);
  for (dimension_type i = 0; i != 4; ++i) {
    const Variable coordinate(i);
    negative_box.add_constraint(coordinate >= -4);
    negative_box.add_constraint(coordinate <= 0);
    positive_box.add_constraint(coordinate >= 0);
    positive_box.add_constraint(coordinate <= 4);
  }
  Rational_Reference::Polyhedron doubled(negative_box);
  doubled.add_constraint(A >= -1);
  Rational_Reference::Polyhedron upper_zero(positive_box);
  upper_zero.add_constraint(A == 0);
  Rational_Reference::Polyhedron lower_zero(negative_box);
  lower_zero.add_constraint(A == 0);

  const FP_Linear_Form minus_A(-A);
  const FP_Linear_Form A_plus_two(A + 2);
  const FP_Linear_Form twice_A(2*A);
  const FP_Linear_Form zero;
  bool ok = check_sign_dispatch_refinement(negative_box, negative_box,
                                          minus_A, minus_A, 1, 1,
                                          "*** -A<=-A ***");
  // Opposite signs on one variable give -2*A<=2, hence A>=-1.
  ok &= check_sign_dispatch_refinement(negative_box, doubled,
                                      minus_A, A_plus_two, 1, 1,
                                      "*** -A<=A+2 ***");
  // On these boxes the generic supports of -A and A are both zero.
  ok &= check_sign_dispatch_refinement(positive_box, upper_zero,
                                      twice_A, zero, 1, 0,
                                      "*** 2*A<=0 ***");
  ok &= check_sign_dispatch_refinement(negative_box, lower_zero,
                                      zero, twice_A, 0, 1,
                                      "*** 0<=2*A ***");
  return ok;
}


// Compare all unary and binary octagonal support directions using the exact
// polyhedral optimizer, independently of interval and octagonal arithmetic.
/*!
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
*/
bool
same_octagonal_supports(const Rational_Reference::Polyhedron& exact,
                       const Rational_Reference::Polyhedron& literal) {
  const dimension_type dim = exact.space_dimension();
  if (literal.space_dimension() != dim || exact.is_empty()
      || literal.is_empty() || !literal.contains(exact))
    return false;
  const auto same_support = [&](const Linear_Expression& expression) {
    Coefficient exact_n, exact_d, literal_n, literal_d;
    bool exact_attained, literal_attained;
    const bool exact_bounded
      = exact.maximize(expression, exact_n, exact_d, exact_attained);
    const bool literal_bounded
      = literal.maximize(expression, literal_n, literal_d, literal_attained);
    return exact_bounded == literal_bounded
      && (!exact_bounded
          || (exact_n * literal_d == literal_n * exact_d
              && exact_attained && literal_attained));
  };
  for (dimension_type i = 0; i != dim; ++i) {
    const Variable first(i);
    for (int first_sign : {-1, 1}) {
      if (!same_support(first_sign * first))
        return false;
      for (dimension_type j = i + 1; j != dim; ++j) {
        const Variable second(j);
        for (int second_sign : {-1, 1})
          if (!same_support(first_sign * first + second_sign * second))
            return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238 */
bool
check_literal_octagonal_filter(const Rational_Reference::Polyhedron& domain,
                               const Rational_Reference::Polyhedron& literal,
                               const Rational_Reference::Polyhedron& exact,
                               const FP_Linear_Form& left,
                               const FP_Linear_Form& right,
                               const char* label,
                               bool generalized = false,
                               Relation_Symbol relsym = LESS_OR_EQUAL) {
  const FP_Octagonal_Shape input(domain.octagonal_shape<ANALYZER_FP_FORMAT>());
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  FP_Octagonal_Shape result(input);
  if (generalized)
    result.generalized_refine_with_linear_form_inequality(left, right, relsym);
  else
    result.refine_with_linear_form_inequality(left, right);
  // Run the filter before result queries or printing close its matrix.
  const bool valid = result.OK() && result.space_dimension() == 4;
  const Rational_Reference::Polyhedron actual(result);
  print_constraints(result, label);
  print_constraints(literal, "*** literal octagonal result ***");
  return valid && actual == literal
    && domain.OK() && literal.OK() && exact.OK()
    && domain.space_dimension() == 4 && literal.space_dimension() == 4
    && exact.space_dimension() == 4 && input.OK()
    && Rational_Reference::Polyhedron(input) == domain
    && left.OK() && right.OK() && left == saved_left && right == saved_right
    && same_octagonal_supports(exact, literal);
}

// Only exact singleton coefficients are cancelled across the two arguments.
/*!
  \brief Check cancelled unary filters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
cancelled_unary_filters() {
  const Variable A(0);
  const Variable D(3);
  const Rational_Reference::Polyhedron domain(4);
  bool ok = true;
  for (int sign : {-1, 1}) {
    const FP_Linear_Form expression(sign*A + D);
    const FP_Linear_Form translated(D + 2);
    Rational_Reference::Polyhedron upper(domain);
    upper.add_constraint(sign*A <= 2);
    ok &= check_literal_octagonal_filter(domain, upper, upper,
                                        expression, translated,
                                        "*** shared free D: +/-A<=2 ***");
    Rational_Reference::Polyhedron lower(domain);
    lower.add_constraint(sign*A >= 2);
    ok &= check_literal_octagonal_filter(domain, lower, lower,
                                        translated, expression,
                                        "*** shared free D: +/-A>=2 ***");
  }
  return ok;
}

/*!
  \brief Check cancelled binary filters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
cancelled_binary_filters() {
  const Variable A(0);
  const Variable C(2);
  const Variable D(3);
  const Rational_Reference::Polyhedron domain(4);
  bool ok = true;
  for (int first_sign : {-1, 1}) {
    for (int second_sign : {-1, 1}) {
      const FP_Linear_Form left(first_sign*A + second_sign*D + C);
      const FP_Linear_Form right(C + 2);
      Rational_Reference::Polyhedron literal(domain);
      literal.add_constraint(first_sign*A + second_sign*D <= 2);
      ok &= check_literal_octagonal_filter(domain, literal, literal,
                                          left, right,
                                          "*** shared free C: +/-A+/-D<=2 ***");
    }
  }
  return ok;
}

// A unit endpoint is extremal because the sign of A is known. The other
// endpoint is zero or a nonzero dyadic value; no uncertain values are shared.
/*!
  \brief Check coefficient endpoint unary filters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
coefficient_endpoint_unary_filters() {
  const Variable A(0);
  bool ok = true;
  for (int sign : {-1, 1}) {
    for (bool zero_endpoint : {false, true}) {
      Rational_Reference::Polyhedron domain(4);
      domain.add_constraint(sign*A >= 0);
      domain.add_constraint(sign*A <= 4);
      FP_Interval coefficient(-sign);
      coefficient.join_assign(static_cast<FP_Interval::boundary_type>
                              (zero_endpoint ? 0 : -0.5*sign));
      FP_Linear_Form left(A);
      left *= coefficient;
      const FP_Linear_Form right(FP_Interval(-1));
      Rational_Reference::Polyhedron literal(domain);
      literal.add_constraint(sign*A >= 1);
      ok &= check_literal_octagonal_filter(domain, literal, literal,
                                          left, right,
                                          "*** extremal left endpoint: +/-A>=1 ***");
    }
  }
  return ok;
}

/*!
  \brief Check right endpoint unary filters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
right_endpoint_unary_filters() {
  const Variable A(0);
  bool ok = true;
  for (int sign : {-1, 1}) {
    for (bool zero_endpoint : {false, true}) {
      Rational_Reference::Polyhedron domain(4);
      domain.add_constraint(sign*A >= 0);
      domain.add_constraint(sign*A <= 4);
      FP_Interval coefficient(sign);
      coefficient.join_assign(static_cast<FP_Interval::boundary_type>
                              (zero_endpoint ? 0 : 0.5*sign));
      const FP_Linear_Form left(FP_Interval(1));
      FP_Linear_Form right(A);
      right *= coefficient;
      Rational_Reference::Polyhedron literal(domain);
      literal.add_constraint(sign*A >= 1);
      ok &= check_literal_octagonal_filter(domain, literal, literal,
                                          left, right,
                                          "*** extremal right endpoint: +/-A>=1 ***");
    }
  }
  return ok;
}

/*!
  \brief Check negative left sparse filter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
negative_left_sparse_filter() {
  const Variable A(0);
  const Variable C(2);
  const Variable D(3);
  Rational_Reference::Polyhedron domain(4);
  domain.add_constraint(A >= 0);
  domain.add_constraint(A <= 4);
  domain.add_constraint(D >= 0);
  domain.add_constraint(D <= 4);
  domain.add_constraint(C >= -4);
  domain.add_constraint(C <= 0);
  FP_Interval coefficient(-1);
  coefficient.join_assign(0);
  FP_Interval left_constant(-1);
  left_constant.join_assign(1);
  FP_Interval right_constant(0);
  right_constant.join_assign(2);
  FP_Linear_Form left(A + D);
  left += coefficient * FP_Linear_Form(C);
  left += left_constant;
  const FP_Linear_Form right(right_constant);
  // [-1,0]*C is nonnegative. Its zero endpoint and the extremal constants
  // admit exactly the halfspace A+D<=3 within the input box.
  Rational_Reference::Polyhedron literal(domain);
  literal.add_constraint(A + D <= 3);
  return check_literal_octagonal_filter(domain, literal, literal, left, right,
                                       "*** negative left coefficient on C<=0 ***");
}

/*!
  \brief Check negative right sparse filter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
negative_right_sparse_filter() {
  const Variable A(0);
  const Variable C(2);
  const Variable D(3);
  Rational_Reference::Polyhedron domain(4);
  domain.add_constraint(A >= -4);
  domain.add_constraint(A <= 0);
  domain.add_constraint(D >= -4);
  domain.add_constraint(D <= 0);
  domain.add_constraint(C >= 0);
  domain.add_constraint(C <= 4);
  FP_Interval coefficient(-1);
  coefficient.join_assign(0);
  FP_Interval left_constant(-2);
  left_constant.join_assign(0);
  FP_Interval right_constant(-1);
  right_constant.join_assign(1);
  const FP_Linear_Form left(left_constant);
  FP_Linear_Form right(A + D);
  right += coefficient * FP_Linear_Form(C);
  right += right_constant;
  // [-1,0]*C is nonpositive. Selecting zero, -2 and 1 respectively admits
  // exactly A+D>=-3; no other selection admits additional states.
  Rational_Reference::Polyhedron literal(domain);
  literal.add_constraint(A + D >= -3);
  return check_literal_octagonal_filter(domain, literal, literal, left, right,
                                       "*** negative right coefficient on C>=0 ***");
}

/*!
  \brief Check crossing zero left hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
crossing_zero_left_hull() {
  const Variable A(0);
  const Variable C(2);
  const Variable D(3);
  Rational_Reference::Polyhedron domain(4);
  for (const Variable coordinate : {A, C, D}) {
    domain.add_constraint(coordinate >= 0);
    domain.add_constraint(coordinate <= 4);
  }
  FP_Interval coefficient(-1);
  coefficient.join_assign(1);
  FP_Interval left_constant(-1);
  left_constant.join_assign(1);
  FP_Interval right_constant(0);
  right_constant.join_assign(2);
  FP_Linear_Form left(A + D);
  left += coefficient * FP_Linear_Form(C);
  left += left_constant;
  const FP_Linear_Form right(right_constant);
  // C>=0 makes coefficient -1 extremal. The union over all selections is
  // the exact polyhedron A+D-C<=3, whose octagonal hull has these three cuts.
  Rational_Reference::Polyhedron exact(domain);
  exact.add_constraint(A + D - C <= 3);
  Rational_Reference::Polyhedron literal(domain);
  literal.add_constraint(A + D <= 7);
  literal.add_constraint(A - C <= 3);
  literal.add_constraint(D - C <= 3);
  return check_literal_octagonal_filter(domain, literal, exact, left, right,
                                       "*** crossing zero on the left: octagonal hull ***");
}

/*!
  \brief Check crossing zero right hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
crossing_zero_right_hull() {
  const Variable A(0);
  const Variable C(2);
  const Variable D(3);
  Rational_Reference::Polyhedron domain(4);
  for (const Variable coordinate : {A, D}) {
    domain.add_constraint(coordinate >= 0);
    domain.add_constraint(coordinate <= 4);
  }
  domain.add_constraint(C >= -4);
  domain.add_constraint(C <= 0);
  FP_Interval coefficient(-1);
  coefficient.join_assign(1);
  FP_Interval left_constant(-1);
  left_constant.join_assign(1);
  FP_Interval right_constant(0);
  right_constant.join_assign(2);
  FP_Linear_Form left(A + D);
  left += left_constant;
  FP_Linear_Form right(coefficient * FP_Linear_Form(C));
  right += right_constant;
  // C<=0 makes coefficient -1 the maximal right contribution. The union
  // is A+D+C<=3; its exact octagonal hull is stated independently below.
  Rational_Reference::Polyhedron exact(domain);
  exact.add_constraint(A + D + C <= 3);
  Rational_Reference::Polyhedron literal(domain);
  literal.add_constraint(A + D <= 7);
  literal.add_constraint(A + C <= 3);
  literal.add_constraint(D + C <= 3);
  return check_literal_octagonal_filter(domain, literal, exact, left, right,
                                       "*** crossing zero on the right: octagonal hull ***");
}

/*!
  \brief Check quadrant general filters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
quadrant_general_filters() {
  const Variable A(0);
  const Variable D(3);
  bool ok = true;
  for (int first_sign : {-1, 1}) {
    for (int second_sign : {-1, 1}) {
      Rational_Reference::Polyhedron domain(4);
      domain.add_constraint(first_sign*A >= 0);
      domain.add_constraint(first_sign*A <= 4);
      domain.add_constraint(second_sign*D >= 0);
      domain.add_constraint(second_sign*D <= 4);
      const FP_Linear_Form left(2*first_sign*A + second_sign*D);
      const FP_Linear_Form right;
      // Both summands are nonnegative; their weighted sum can be <=0
      // only at A=D=0. B and C remain free in every quadrant.
      Rational_Reference::Polyhedron exact(domain);
      exact.add_constraint(2*first_sign*A + second_sign*D <= 0);
      Rational_Reference::Polyhedron literal(4);
      literal.add_constraint(A == 0);
      literal.add_constraint(D == 0);
      ok &= check_literal_octagonal_filter(domain, literal, exact, left, right,
                                          "*** generic weighted quadrant reaches A=D=0 ***");
    }
  }
  return ok;
}

/*! @verifies PPL-SPEC-001237 */
bool
staged_sparse_refinements() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  const Variable D(3);
  Rational_Reference::Polyhedron domain(4);
  for (const Variable coordinate : {A, B, C, D}) {
    domain.add_constraint(coordinate >= 0);
    domain.add_constraint(coordinate <= 4);
  }
  const FP_Octagonal_Shape input(domain.octagonal_shape<ANALYZER_FP_FORMAT>());
  FP_Octagonal_Shape result(input);
  const FP_Linear_Form first_left(A + B + C);
  const FP_Linear_Form first_right(B + 3);
  const FP_Linear_Form second_left(A + C + D);
  const FP_Linear_Form second_right(C + 1);
  result.refine_with_linear_form_inequality(first_left, first_right);
  // Do not query or normalize the first result before the second update.
  result.refine_with_linear_form_inequality(second_left, second_right);
  Rational_Reference::Polyhedron literal(domain);
  literal.add_constraint(A + C <= 3);
  literal.add_constraint(A + D <= 1);
  print_constraints(result, "*** staged sparse filters without intervening closure ***");
  return result.OK() && result.space_dimension() == 4
    && Rational_Reference::Polyhedron(result) == literal && Rational_Reference::Polyhedron(input) == domain
    && first_left.OK() && first_right.OK()
    && second_left.OK() && second_right.OK();
}

/*!
  \brief Check generalized cancelled equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001238
*/
bool
generalized_cancelled_equality() {
  const Variable A(0);
  const Variable C(2);
  const Variable D(3);
  const Rational_Reference::Polyhedron domain(4);
  Rational_Reference::Polyhedron unary(domain);
  unary.add_constraint(A == 2);
  bool ok = check_literal_octagonal_filter(domain, unary, unary,
                                          FP_Linear_Form(A + C + D),
                                          FP_Linear_Form(C + D + 2),
                                          "*** shared exact terms: A=2 ***",
                                          true, EQUAL);
  Rational_Reference::Polyhedron binary(domain);
  binary.add_constraint(A + D == 2);
  ok &= check_literal_octagonal_filter(domain, binary, binary,
                                      FP_Linear_Form(A + C + D),
                                      FP_Linear_Form(C + 2),
                                      "*** shared exact C: A+D=2 ***",
                                      true, EQUAL);
  return ok;
}

/*!
  \brief Check generalized strict filters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001238
*/
bool
generalized_strict_filters() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  const Variable D(3);
  Rational_Reference::Polyhedron domain(4);
  for (const Variable coordinate : {A, B, C, D}) {
    domain.add_constraint(coordinate >= 0);
    domain.add_constraint(coordinate <= 4);
  }
  const FP_Linear_Form left(A + C + D);
  const FP_Linear_Form right(C + 2);
  Rational_Reference::Polyhedron less(domain);
  less.add_constraint(A + D <= 2);
  Rational_Reference::Polyhedron greater(domain);
  greater.add_constraint(A + D >= 2);
  Rational_Reference::Polyhedron exact_less(domain);
  exact_less.add_constraint(A + D < 2);
  Rational_Reference::Polyhedron exact_greater(domain);
  exact_greater.add_constraint(A + D > 2);
  Rational_Reference::Polyhedron boundary(4, EMPTY);
  boundary.add_generator(point(2*A));
  // Strict comparisons deliberately use closed inequalities in octagons.
  // The shared boundary is absent from both exact strict filters but present
  // in both literal closed hulls; these are topology-compatible queries.
  bool ok = !exact_less.contains(boundary) && !exact_greater.contains(boundary)
    && exact_less.closure() == less
    && exact_greater.closure() == greater;
  ok &= check_literal_octagonal_filter(domain, less, less, left, right,
                                      "*** generalized strict less closes its boundary ***",
                                      true, LESS_THAN);
  ok &= check_literal_octagonal_filter(domain, greater, greater, left, right,
                                      "*** generalized strict greater closes its boundary ***",
                                      true, GREATER_THAN);
  return ok;
}

// Literal active-plane vertices/rays carry exact rational witnesses. No
// abstraction result or library optimizer is used to construct this oracle.
/*!
  @verifies PPL-SPEC-001237
*/
struct Unit_Filter_Point {
  int a;
  int d;
  int denominator;
};

/*!
  @verifies PPL-SPEC-001237
*/
Rational_Reference::Polyhedron
unit_filter_frame() {
  const Variable B(1), E(4);
  Rational_Reference::Polyhedron result(5);
  result.add_constraint(2*B == 1);
  result.add_constraint(2*E == -1);
  return result;
}

/*!
  @verifies PPL-SPEC-001237
*/
Rational_Reference::Polyhedron
unit_filter_rectangle(int a_lower, int a_upper, int d_lower, int d_upper) {
  const Variable A(0), D(3);
  Rational_Reference::Polyhedron result = unit_filter_frame();
  result.add_constraint(A >= a_lower);
  result.add_constraint(A <= a_upper);
  result.add_constraint(D >= d_lower);
  result.add_constraint(D <= d_upper);
  return result;
}

/*!
  @verifies PPL-SPEC-001237
*/
Rational_Reference::Polyhedron
unit_filter_literal(std::initializer_list<Unit_Filter_Point> vertices,
                     std::initializer_list<Unit_Filter_Point> rays = {}) {
  const Variable A(0), B(1), C(2), D(3), E(4);
  Rational_Reference::Polyhedron result(5, EMPTY);
  for (const Unit_Filter_Point& p : vertices)
    result.add_generator(point(2*p.a*A + p.denominator*B + 2*p.d*D
                                 - p.denominator*E, 2*p.denominator));
  for (const Unit_Filter_Point& r : rays)
    result.add_generator(ray(r.a*A + r.d*D));
  result.add_generator(line(C));
  return result;
}

/*!
  @verifies PPL-SPEC-001237
*/
FP_Interval
unit_filter_dyadic_interval(int lower_twice, int upper_twice) {
  const FP_Interval::boundary_type two
    = static_cast<FP_Interval::boundary_type>(2);
  const FP_Interval::boundary_type lower
    = static_cast<FP_Interval::boundary_type>(lower_twice)/two;
  const FP_Interval::boundary_type upper
    = static_cast<FP_Interval::boundary_type>(upper_twice)/two;
  FP_Interval result(lower);
  result.join_assign(upper);
  return result;
}

/*!
  @verifies PPL-SPEC-001237
*/
FP_Linear_Form
unit_filter_form(Variable axis, int sign, int offset_twice) {
  FP_Linear_Form result(sign*axis);
  result += unit_filter_dyadic_interval(offset_twice, offset_twice);
  return result;
}

/*! @verifies PPL-SPEC-001237 */
bool
check_signed_unit_filter(const Rational_Reference::Polyhedron& domain,
                           const FP_Linear_Form& left,
                           const FP_Linear_Form& right,
                           const Rational_Reference::Polyhedron& exact) {
  const FP_Octagonal_Shape input(domain.octagonal_shape<ANALYZER_FP_FORMAT>());
  const FP_Octagonal_Shape saved(input);
  const FP_Linear_Form saved_left(left), saved_right(right);
  FP_Octagonal_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);
  const Rational_Reference::Polyhedron actual(result);
  const bool ok = input.OK() && result.OK() && exact.OK()
    && result.space_dimension() == 5 && exact.space_dimension() == 5
    && Rational_Reference::Polyhedron(input) == domain && input == saved
    && actual.contains(exact) && domain.contains(actual)
    && left.OK() && right.OK() && left == saved_left && right == saved_right;
  nout << "signed unit filter: sound=" << actual.contains(exact)
       << ", within_input=" << domain.contains(actual)
       << ", exact_reference_equal=" << (actual == exact) << endl;
  if (!ok) {
    print_constraints(actual, "*** signed unit actual ***");
    print_constraints(exact, "*** independent literal reference ***");
  }
  return ok;
}

/*!
  \brief Check same coordinate opposite unit cutoffs.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
same_coordinate_opposite_unit_cutoffs() {
  const Variable D(3);
  const Rational_Reference::Polyhedron domain = unit_filter_rectangle(-2, 3, -1, 2);
  const Rational_Reference::Polyhedron upper = unit_filter_literal({{-2, -1, 1}, {-8, 3, 4}, {12, 3, 4}, {3, -1, 1}});
  const Rational_Reference::Polyhedron lower = unit_filter_literal({{-8, -3, 4}, {-2, 2, 1}, {3, 2, 1}, {12, -3, 4}});
  bool ok = check_signed_unit_filter(domain, unit_filter_form(D, 1, 1),
                                     unit_filter_form(D, -1, 4), upper);
  ok &= check_signed_unit_filter(domain, unit_filter_form(D, -1, 1),
                                 unit_filter_form(D, 1, 4), lower);
  return ok;
}

/*!
  \brief Check distinct positive negative unit filter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
distinct_positive_negative_unit_filter() {
  const Variable A(0), D(3);
  const Rational_Reference::Polyhedron domain = unit_filter_rectangle(-2, 3, -1, 2);
  const Rational_Reference::Polyhedron exact = unit_filter_literal({{-2, -1, 1}, {-2, 2, 1}, {-3, 4, 2}, {3, -2, 2}});
  return check_signed_unit_filter(domain, unit_filter_form(A, 1, 1),
                                  unit_filter_form(D, -1, 2), exact);
}

/*!
  \brief Check distinct negative positive unit filter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
distinct_negative_positive_unit_filter() {
  const Variable A(0), D(3);
  const Rational_Reference::Polyhedron domain = unit_filter_rectangle(-3, 1, -2, 4);
  const Rational_Reference::Polyhedron exact = unit_filter_literal({{-6, 5, 2}, {-3, 4, 1}, {1, 4, 1}, {2, -3, 2}});
  return check_signed_unit_filter(domain, unit_filter_form(D, -1, 1),
                                  unit_filter_form(A, 1, 2), exact);
}

/*!
  \brief Check same sign sparse one sided filter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
same_sign_sparse_one_sided_filter() {
  const Variable A(0), D(3);
  Rational_Reference::Polyhedron domain = unit_filter_frame();
  domain.add_constraint(A <= 3);
  domain.add_constraint(D >= -2);
  const Rational_Reference::Polyhedron exact = unit_filter_literal({{-5, -4, 2}, {3, -2, 1}, {6, 7, 2}});
  bool ok = check_signed_unit_filter(domain, unit_filter_form(A, -1, 1),
                                     unit_filter_form(D, -1, 2), exact);
  ok &= check_signed_unit_filter(domain, unit_filter_form(D, 1, 1),
                                 unit_filter_form(A, 1, 2), exact);
  return ok;
}

/*!
  \brief Check unit sum with one unbounded donor.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
unit_sum_with_one_unbounded_donor() {
  const Variable A(0), D(3);
  Rational_Reference::Polyhedron lower_domain = unit_filter_frame();
  lower_domain.add_constraint(A >= -2);
  const Rational_Reference::Polyhedron upper_reference
    = unit_filter_literal({{-4, 5, 2}}, {{1, -1, 1}, {0, -1, 1}});
  bool ok = check_signed_unit_filter(lower_domain, unit_filter_form(A, 1, 1),
                                     unit_filter_form(D, -1, 2), upper_reference);
  Rational_Reference::Polyhedron upper_domain = unit_filter_frame();
  upper_domain.add_constraint(A <= 3);
  const Rational_Reference::Polyhedron lower_reference
    = unit_filter_literal({{6, -7, 2}}, {{-1, 1, 1}, {0, 1, 1}});
  ok &= check_signed_unit_filter(upper_domain, unit_filter_form(D, -1, 1),
                                 unit_filter_form(A, 1, 2), lower_reference);
  return ok;
}

/*!
  \brief Check negative interval coefficient coordinate quadrants.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
negative_interval_coefficient_coordinate_quadrants() {
  const Variable A(0), D(3);
  FP_Linear_Form left(A);
  left *= unit_filter_dyadic_interval(-2, -1);
  left += unit_filter_dyadic_interval(1, 1);
  const FP_Linear_Form right = unit_filter_form(D, 1, 2);
  const Rational_Reference::Polyhedron positive = unit_filter_rectangle(0, 4, -2, 3);
  const Rational_Reference::Polyhedron positive_reference = unit_filter_literal({{0, -1, 2}, {0, 3, 1}, {4, 3, 1}, {4, -2, 1}, {3, -4, 2}});
  bool ok = check_signed_unit_filter(positive, left, right, positive_reference);
  const Rational_Reference::Polyhedron negative = unit_filter_rectangle(-4, 0, -2, 3);
  const Rational_Reference::Polyhedron negative_reference = unit_filter_literal({{-8, 3, 2}, {-4, 3, 1}, {0, 3, 1}, {0, -1, 2}});
  ok &= check_signed_unit_filter(negative, left, right, negative_reference);
  return ok;
}

/*! @verifies PPL-SPEC-001237 */
bool
alternating_unit_filter_strip_history() {
  const Variable A(0), D(3);
  const Rational_Reference::Polyhedron domain = unit_filter_rectangle(-2, 3, -1, 2);
  const FP_Linear_Form first_left = unit_filter_form(A, 1, 1);
  const FP_Linear_Form first_right = unit_filter_form(D, -1, 2);
  const FP_Linear_Form second_left = unit_filter_form(D, -1, 1);
  const FP_Linear_Form second_right = unit_filter_form(A, 1, 2);
  const FP_Linear_Form saved_first_left(first_left), saved_first_right(first_right);
  const FP_Linear_Form saved_second_left(second_left), saved_second_right(second_right);
  const FP_Octagonal_Shape input(domain.octagonal_shape<ANALYZER_FP_FORMAT>());
  FP_Octagonal_Shape result(input);
  result.refine_with_linear_form_inequality(first_left, first_right);
  const Rational_Reference::Polyhedron after_first(result);
  const Rational_Reference::Polyhedron first_reference = unit_filter_literal({{-2, -1, 1}, {-2, 2, 1}, {-3, 4, 2}, {3, -2, 2}});
  bool ok = result.OK() && after_first.contains(first_reference)
    && domain.contains(after_first);
  const FP_Octagonal_Shape saved_first(result);
  result.refine_with_linear_form_inequality(second_left, second_right);
  const Rational_Reference::Polyhedron actual(result);
  const Rational_Reference::Polyhedron exact = unit_filter_literal({{-4, 3, 2}, {-2, 2, 1}, {-3, 4, 2}, {3, -2, 2}, {1, -2, 2}});
  ok &= result.OK() && actual.contains(exact) && after_first.contains(actual)
    && Rational_Reference::Polyhedron(saved_first) == after_first
    && Rational_Reference::Polyhedron(input) == domain
    && first_left == saved_first_left && first_right == saved_first_right
    && second_left == saved_second_left && second_right == saved_second_right;
  nout << "alternating unit strip: sound=" << actual.contains(exact)
       << ", within_first=" << after_first.contains(actual)
       << ", exact_reference_equal=" << (actual == exact) << endl;
  if (!ok) {
    print_constraints(actual, "*** alternating unit strip actual ***");
    print_constraints(exact, "*** literal strip reference ***");
  }
  return ok;
}


// The two endpoints satisfy A!=0. Every state in [-1,1] is their convex
// combination, so the least closed convex/octagonal hull is unchanged.
/*! @verifies PPL-SPEC-001238 */
bool
generalized_disequality_has_the_literal_closed_segment_hull() {
  const Variable A(0);
  FP_Octagonal_Shape result(1);
  result.add_constraint(A >= -1);
  result.add_constraint(A <= 1);
  const FP_Octagonal_Shape saved(result);
  const FP_Linear_Form left(A), right(FP_Interval(0));
  const FP_Linear_Form saved_left(left), saved_right(right);
  result.generalized_refine_with_linear_form_inequality(left, right, NOT_EQUAL);

  Generator_System endpoints;
  endpoints.insert(point(-A));
  endpoints.insert(point(A));
  const Rational_Reference::Polyhedron literal_segment(endpoints);
  return result.OK() && result.space_dimension() == 1
    && Rational_Reference::Polyhedron(result) == literal_segment
    && Rational_Reference::Polyhedron(saved) == literal_segment
    && left.OK() && right.OK() && left == saved_left && right == saved_right;
}

// The oracle clips rational polygons directly; it does not refine another
// numerical abstraction or ask a library optimizer to construct expected data.
/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001239
*/
struct Dispatch_Point {
  mpq_class x;
  mpq_class y;
};

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001239
*/
typedef std::vector<Dispatch_Point> Dispatch_Polygon;
/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001239
*/
typedef std::vector<Dispatch_Polygon> Dispatch_Pieces;

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
*/
struct Dispatch_Interval {
  int lower;
  int upper;
};

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
*/
Dispatch_Polygon
dispatch_clip(const Dispatch_Polygon& polygon, int x_coefficient,
              int y_coefficient, int bound) {
  Dispatch_Polygon result;
  if (polygon.empty())
    return result;
  Dispatch_Point previous = polygon.back();
  mpq_class previous_distance
    = x_coefficient*previous.x + y_coefficient*previous.y - bound;
  for (const Dispatch_Point& current : polygon) {
    const mpq_class current_distance
      = x_coefficient*current.x + y_coefficient*current.y - bound;
    if ((previous_distance <= 0) != (current_distance <= 0)) {
      const mpq_class fraction
        = previous_distance / (previous_distance - current_distance);
      result.push_back({previous.x + fraction*(current.x - previous.x),
                        previous.y + fraction*(current.y - previous.y)});
    }
    if (current_distance <= 0)
      result.push_back(current);
    previous = current;
    previous_distance = current_distance;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
*/
Dispatch_Pieces
dispatch_rectangle() {
  return {{{-3, -2}, {2, -2}, {2, 3}, {-3, 3}}};
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
*/
Dispatch_Pieces
dispatch_filter(const Dispatch_Pieces& input, Dispatch_Interval left,
                Dispatch_Interval right, unsigned left_variable,
                unsigned right_variable, int bound) {
  Dispatch_Pieces result;
  for (const Dispatch_Polygon& polygon : input) {
    for (int x_sign : {-1, 1}) {
      for (int y_sign : {-1, 1}) {
        Dispatch_Polygon part = dispatch_clip(polygon, -x_sign, 0, 0);
        part = dispatch_clip(part, 0, -y_sign, 0);
        const int signs[] = {x_sign, y_sign};
        const int left_coefficient
          = signs[left_variable] > 0 ? left.lower : left.upper;
        const int right_coefficient
          = signs[right_variable] > 0 ? right.upper : right.lower;
        int coefficients[] = {0, 0};
        coefficients[left_variable] += left_coefficient;
        coefficients[right_variable] -= right_coefficient;
        part = dispatch_clip(part, coefficients[0], coefficients[1], bound);
        if (!part.empty())
          result.push_back(part);
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
*/
Dispatch_Pieces
dispatch_image(const Dispatch_Pieces& input, unsigned target,
               Dispatch_Interval x_coefficient,
               Dispatch_Interval y_coefficient,
               Dispatch_Interval constant) {
  Dispatch_Polygon result;
  for (const Dispatch_Polygon& polygon : input) {
    for (const Dispatch_Point& source : polygon) {
      for (int x : {x_coefficient.lower, x_coefficient.upper}) {
        for (int y : {y_coefficient.lower, y_coefficient.upper}) {
          for (int offset : {constant.lower, constant.upper}) {
            Dispatch_Point image = source;
            const mpq_class value = x*source.x + y*source.y + offset;
            if (target == 0)
              image.x = value;
            else
              image.y = value;
            result.push_back(image);
          }
        }
      }
    }
  }
  return {result};
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
*/
Rational_Reference::Polyhedron
dispatch_polyhedron(const Dispatch_Pieces& pieces,
                    const Dispatch_Polygon& rays = Dispatch_Polygon()) {
  const Variable A(0), B(1), C(2);
  Generator_System generators;
  generators.set_space_dimension(3);
  for (const Dispatch_Polygon& polygon : pieces) {
    for (const Dispatch_Point& p : polygon) {
      const mpz_class divisor = p.x.get_den()*p.y.get_den();
      const mpz_class x = p.x.get_num()*p.y.get_den();
      const mpz_class y = p.y.get_num()*p.x.get_den();
      Coefficient x_numerator, y_numerator, denominator;
      assign_r(x_numerator, x, ROUND_NOT_NEEDED);
      assign_r(y_numerator, y, ROUND_NOT_NEEDED);
      assign_r(denominator, divisor, ROUND_NOT_NEEDED);
      generators.insert(point(x_numerator*A + y_numerator*B
                              + 5*denominator*C, denominator));
    }
  }
  for (const Dispatch_Point& direction : rays) {
    const mpz_class x = direction.x.get_num()*direction.y.get_den();
    const mpz_class y = direction.y.get_num()*direction.x.get_den();
    Coefficient x_numerator, y_numerator;
    assign_r(x_numerator, x, ROUND_NOT_NEEDED);
    assign_r(y_numerator, y, ROUND_NOT_NEEDED);
    if (x_numerator != 0 || y_numerator != 0)
      generators.insert(ray(x_numerator*A + y_numerator*B));
  }
  return Rational_Reference::Polyhedron(generators);
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
*/
FP_Interval
dispatch_interval(Dispatch_Interval bounds) {
  FP_Interval result(static_cast<FP_Interval::boundary_type>(bounds.lower));
  result.join_assign(static_cast<FP_Interval::boundary_type>(bounds.upper));
  return result;
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
*/
FP_Linear_Form
dispatch_form(Dispatch_Interval coefficient, unsigned variable,
              Dispatch_Interval constant) {
  FP_Linear_Form result((Variable(variable)));
  result *= dispatch_interval(coefficient);
  result += dispatch_interval(constant);
  return result;
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001239
*/
mpq_class
dispatch_fraction(const Coefficient& numerator, const Coefficient& denominator) {
  mpq_class result;
  assign_r(result.get_num(), numerator, ROUND_NOT_NEEDED);
  assign_r(result.get_den(), denominator, ROUND_NOT_NEEDED);
  result.canonicalize();
  return result;
}

/*! @verifies PPL-SPEC-001239 */
bool
dispatch_queries_match_literal_supports(const FP_Octagonal_Shape& shape,
                                       const Dispatch_Pieces& pieces) {
  const Rational_Reference::Polyhedron actual(shape);
  const FP_Octagonal_Shape saved(shape);
  FP_Interval_Abstract_Store intervals(3);
  shape.refine_fp_interval_abstract_store(intervals);
  if (!Rational_Reference::Polyhedron(intervals).contains(actual)
      || Rational_Reference::Polyhedron(shape) != Rational_Reference::Polyhedron(saved))
    return false;
  for (unsigned variable : {0U, 1U}) {
    bool first = true;
    mpq_class minimum, maximum;
    for (const Dispatch_Polygon& polygon : pieces) {
      for (const Dispatch_Point& p : polygon) {
        const mpq_class& value = variable == 0 ? p.x : p.y;
        if (first || value < minimum)
          minimum = value;
        if (first || value > maximum)
          maximum = value;
        first = false;
      }
    }
    if (first)
      return false;
    Coefficient numerator, denominator;
    bool included = false;
    Generator witness(point());
    if (!shape.maximize(Variable(variable), numerator, denominator,
                        included, witness)
        || dispatch_fraction(numerator, denominator) < maximum
        || !included
        || !actual.relation_with(witness).implies(Poly_Gen_Relation::subsumes()))
      return false;
    if (!shape.minimize(Variable(variable), numerator, denominator,
                        included, witness)
        || dispatch_fraction(numerator, denominator) > minimum
        || !included
        || !actual.relation_with(witness).implies(Poly_Gen_Relation::subsumes()))
      return false;
  }
  return shape.OK() && intervals.OK();
}

/*! @verifies PPL-SPEC-001237 */
bool
dispatch_check_filter(Dispatch_Interval left_coefficient,
                      Dispatch_Interval right_coefficient,
                      unsigned left_variable, unsigned right_variable,
                      int bound, bool require_exact, unsigned& checked,
                      unsigned& excluded_empty) {
  const Dispatch_Pieces rectangle = dispatch_rectangle();
  const Dispatch_Pieces pieces = dispatch_filter(rectangle, left_coefficient,
    right_coefficient, left_variable, right_variable, bound);
  // The public floating filter assumes a reachable analyzer state. Avoid
  // constant contradictions and other mathematically empty intersections.
  if (pieces.empty()) {
    ++excluded_empty;
    return true;
  }
  const Rational_Reference::Polyhedron input = dispatch_polyhedron(rectangle);
  const Rational_Reference::Polyhedron literal = dispatch_polyhedron(pieces);
  const FP_Octagonal_Shape original(input.octagonal_shape<ANALYZER_FP_FORMAT>());
  FP_Octagonal_Shape result(original);
  const FP_Linear_Form left
    = dispatch_form(left_coefficient, left_variable, {0, 0});
  const FP_Linear_Form right
    = dispatch_form(right_coefficient, right_variable, {bound, bound});
  const FP_Linear_Form saved_left(left), saved_right(right);
  result.refine_with_linear_form_inequality(left, right);
  const Rational_Reference::Polyhedron actual(result);
  const bool ok = result.OK() && actual.contains(literal)
    && input.contains(actual) && (!require_exact || actual == literal)
    && Rational_Reference::Polyhedron(original) == input
    && left == saved_left && right == saved_right;
  ++checked;
  if (!ok) {
    nout << "filter coefficients=[" << left_coefficient.lower << ','
         << left_coefficient.upper << "],[" << right_coefficient.lower << ','
         << right_coefficient.upper << "], variables=" << left_variable << ','
         << right_variable << ", bound=" << bound << endl;
    print_constraints(actual, "*** interval-form filter actual ***");
    print_constraints(literal, "*** independent clipped polygon hull ***");
  }
  return ok;
}

/*!
  \brief Check singleton linear filter dispatch matrix.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
singleton_linear_filter_dispatch_matrix() {
  unsigned checked = 0, excluded_empty = 0;
  for (int left : {-2, -1, 0, 1, 2}) {
    for (int right : {-2, -1, 0, 1, 2}) {
      for (unsigned left_variable : {0U, 1U}) {
        for (unsigned right_variable : {0U, 1U}) {
          for (int bound : {-2, 0, 2}) {
            const bool unit_coefficients
              = left >= -1 && left <= 1 && right >= -1 && right <= 1;
            const bool representable
              = true || left_variable == right_variable
                || left == 0 || right == 0 || left == right;
            if (!dispatch_check_filter({left, left}, {right, right},
                left_variable, right_variable, bound,
                unit_coefficients && representable, checked, excluded_empty))
              return false;
          }
        }
      }
    }
  }
  nout << "singleton filter matrix: checked=" << checked
       << ", excluded_empty=" << excluded_empty << endl;
  return checked + excluded_empty == 300;
}

/*!
  \brief Check interval linear filter dispatch matrix.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001237
*/
bool
interval_linear_filter_dispatch_matrix() {
  const Dispatch_Interval coefficients[]
    = {{-2, -1}, {-1, 0}, {0, 1}, {1, 2}, {-1, 1}};
  unsigned checked = 0, excluded_empty = 0;
  for (Dispatch_Interval left : coefficients) {
    for (Dispatch_Interval right : coefficients) {
      for (unsigned left_variable : {0U, 1U}) {
        for (unsigned right_variable : {0U, 1U}) {
          for (int bound : {0, 2}) {
            if (!dispatch_check_filter(left, right, left_variable,
                right_variable, bound, false, checked, excluded_empty))
              return false;
          }
        }
      }
    }
  }
  nout << "interval filter matrix: checked=" << checked
       << ", excluded_empty=" << excluded_empty << endl;
  return checked == 200 && excluded_empty == 0;
}

/*! @verifies PPL-SPEC-001236 */
bool
affine_form_assignment_dispatch_matrix() {
  const Dispatch_Interval coefficients[]
    = {{-2, -2}, {-1, -1}, {0, 0}, {1, 1}, {2, 2},
       {-1, 0}, {0, 1}, {-1, 1}};
  const Dispatch_Interval constants[]
    = {{-1, -1}, {0, 0}, {-1, 0}, {0, 1}};
  const Dispatch_Pieces rectangle = dispatch_rectangle();
  const Rational_Reference::Polyhedron input = dispatch_polyhedron(rectangle);
  unsigned checked = 0;
  for (Dispatch_Interval x : coefficients) {
    for (Dispatch_Interval y : coefficients) {
      for (Dispatch_Interval constant : constants) {
        const FP_Linear_Form first = dispatch_form(x, 0, constant);
        const FP_Linear_Form second = dispatch_form(y, 1, {0, 0});
        const FP_Linear_Form form = first + second;
        const FP_Linear_Form saved_form(form);
        for (unsigned target : {0U, 1U}) {
          const Dispatch_Pieces pieces
            = dispatch_image(rectangle, target, x, y, constant);
          const Rational_Reference::Polyhedron literal = dispatch_polyhedron(pieces);
          const FP_Octagonal_Shape original(input.octagonal_shape<ANALYZER_FP_FORMAT>());
          FP_Octagonal_Shape result(original);
          result.affine_form_image(Variable(target), form);
          Rational_Reference::Polyhedron unchanged_coordinate(3);
          const Variable other(1 - target), C(2);
          unchanged_coordinate.add_constraint(other >= (target == 0 ? -2 : -3));
          unchanged_coordinate.add_constraint(other <= (target == 0 ? 3 : 2));
          unchanged_coordinate.add_constraint(C == 5);
          const Rational_Reference::Polyhedron actual(result);
          if (!result.OK() || !actual.contains(literal)
              || !unchanged_coordinate.contains(actual)
              || Rational_Reference::Polyhedron(original) != input || form != saved_form
              || !dispatch_queries_match_literal_supports(result, pieces)) {
            nout << "assignment coefficients=[" << x.lower << ',' << x.upper
                 << "],[" << y.lower << ',' << y.upper << "], constant=["
                 << constant.lower << ',' << constant.upper << "], target="
                 << target << endl;
            print_constraints(actual, "*** affine-form image actual ***");
            print_constraints(literal, "*** independent image hull ***");
            return false;
          }
          ++checked;
        }
      }
    }
  }
  nout << "affine-form assignment matrix: checked=" << checked << endl;
  return checked == 512;
}

/*! @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237 */
bool
sequential_linear_filters_assignments_and_store_queries() {
  const Dispatch_Interval intervals[] = {{-1, 0}, {0, 1}, {-1, 1}};
  const Dispatch_Pieces rectangle = dispatch_rectangle();
  const Rational_Reference::Polyhedron input = dispatch_polyhedron(rectangle);
  unsigned checked = 0;
  for (int coefficient : {-1, 1, 2}) {
    for (Dispatch_Interval interval : intervals) {
      for (unsigned first_variable : {0U, 1U}) {
        for (unsigned second_variable : {0U, 1U}) {
          const Dispatch_Interval scalar = {coefficient, coefficient};
          Dispatch_Pieces pieces = dispatch_filter(rectangle, scalar, interval,
            first_variable, second_variable, 2);
          pieces = dispatch_filter(pieces, {1, 1}, {-1, -1},
            second_variable, first_variable, 2);
          if (pieces.empty())
            return false;
          const FP_Octagonal_Shape original(input.octagonal_shape<ANALYZER_FP_FORMAT>());
          FP_Octagonal_Shape result(original);
          const FP_Linear_Form first_left
            = dispatch_form(scalar, first_variable, {0, 0});
          const FP_Linear_Form first_right
            = dispatch_form(interval, second_variable, {2, 2});
          const FP_Linear_Form second_left
            = dispatch_form({1, 1}, second_variable, {0, 0});
          const FP_Linear_Form second_right
            = dispatch_form({-1, -1}, first_variable, {2, 2});
          result.refine_with_linear_form_inequality(first_left, first_right);
          const Rational_Reference::Polyhedron after_first(result);
          result.refine_with_linear_form_inequality(second_left, second_right);
          const Rational_Reference::Polyhedron after_second(result);
          if (!after_first.contains(after_second)
              || !after_second.contains(dispatch_polyhedron(pieces)))
            return false;
          const Dispatch_Interval constant = {-1, 1};
          const FP_Linear_Form assignment
            = dispatch_form(interval, 0, constant) + dispatch_form(scalar, 1, {0, 0});
          const FP_Linear_Form saved_assignment(assignment);
          const Dispatch_Pieces image
            = dispatch_image(pieces, first_variable, interval, scalar, constant);
          result.affine_form_image(Variable(first_variable), assignment);
          if (!result.OK() || !Rational_Reference::Polyhedron(result).contains(dispatch_polyhedron(image))
              || !dispatch_queries_match_literal_supports(result, image)
              || Rational_Reference::Polyhedron(original) != input || assignment != saved_assignment)
            return false;
          ++checked;
        }
      }
    }
  }
  nout << "filter/assignment/query histories: checked=" << checked << endl;
  return checked == 36;
}

// Half-strips, a line-times-segment and a quadrant carry literal recession
// generators. Transforming each endpoint/ray with each coefficient endpoint
// gives exact affine images before the domain's representational approximation.
/*! @verifies PPL-SPEC-001236 */
bool
unbounded_unit_assignments_preserve_literal_recession_geometry() {
  const Dispatch_Interval constants[]
    = {{0, 0}, {-1, 0}, {0, 1}};
  unsigned checked = 0;
  for (unsigned geometry : {0U, 1U, 2U, 3U}) {
    Dispatch_Pieces vertices;
    Dispatch_Polygon rays;
    if (geometry == 0) {
      vertices = {{{-3, -2}, {2, -2}}};
      rays = {{0, 1}};
    }
    else if (geometry == 1) {
      vertices = {{{-3, 3}, {2, 3}}};
      rays = {{0, -1}};
    }
    else if (geometry == 2) {
      vertices = {{{0, -2}, {0, 3}}};
      rays = {{-1, 0}, {1, 0}};
    }
    else {
      vertices = {{{-3, 3}}};
      rays = {{1, 0}, {0, -1}};
    }
    const Rational_Reference::Polyhedron input = dispatch_polyhedron(vertices, rays);
    for (int sign : {-1, 1}) {
      for (unsigned source : {0U, 1U}) {
        for (unsigned target : {0U, 1U}) {
          for (Dispatch_Interval constant : constants) {
            const Dispatch_Interval x = source == 0
              ? Dispatch_Interval{sign, sign} : Dispatch_Interval{0, 0};
            const Dispatch_Interval y = source == 1
              ? Dispatch_Interval{sign, sign} : Dispatch_Interval{0, 0};
            const Dispatch_Pieces image
              = dispatch_image(vertices, target, x, y, constant);
            Dispatch_Polygon image_rays;
            for (const Dispatch_Point& ray : rays) {
              Dispatch_Point image_ray = ray;
              const mpq_class value = sign*(source == 0 ? ray.x : ray.y);
              if (target == 0)
                image_ray.x = value;
              else
                image_ray.y = value;
              if (image_ray.x != 0 || image_ray.y != 0)
                image_rays.push_back(image_ray);
            }
            const Rational_Reference::Polyhedron literal = dispatch_polyhedron(image, image_rays);
            const FP_Octagonal_Shape original(input.octagonal_shape<ANALYZER_FP_FORMAT>());
            FP_Octagonal_Shape result(original);
            const FP_Linear_Form form
              = dispatch_form({sign, sign}, source, constant);
            const FP_Linear_Form saved_form(form);
            result.affine_form_image(Variable(target), form);
            const Rational_Reference::Polyhedron actual(result);
            const bool representable
              = true || source == target || sign == 1;
            if (!result.OK() || !actual.contains(literal)
                || (representable && actual != literal)
                || Rational_Reference::Polyhedron(original) != input || form != saved_form) {
              nout << "unbounded unit image: geometry=" << geometry
                   << ", sign=" << sign << ", source=" << source
                   << ", target=" << target << ", constant=["
                   << constant.lower << ',' << constant.upper << ']' << endl;
              print_constraints(actual, "*** unbounded unit image actual ***");
              print_constraints(literal, "*** literal point/ray image ***");
              return false;
            }
            ++checked;
          }
        }
      }
    }
  }
  nout << "unbounded unit assignments: checked=" << checked << endl;
  return checked == 96;
}

/*! @verifies PPL-SPEC-001237 */
bool
octagonal_refine_negated_coordinate_against_positive_interval_2d() {
  Variable A(0);
  Variable B(1);

  FP_Octagonal_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_Octagonal_Shape known_result(bd1);
  FP_Interval tmp(static_cast<FP_Interval::boundary_type>(3.5));
  tmp.join_assign(6);
  FP_Linear_Form l1(tmp);
  FP_Linear_Form l2(-A);
  tmp.lower() = static_cast<FP_Interval::boundary_type>(-2.5);
  tmp.upper() = 0;
  l2 += tmp;
  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** [3.5, 6] <= [-2.5, 0] - A ***");

  known_result.add_constraint(2*A <= -7);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** [-2.5, 0] - A <= [3.5, 6] ***");

  known_result.add_constraint(2*(-A) <= 17);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;

}

} //namespace

BEGIN_MAIN
  DO_TEST(octagonal_linear_form_refinement_dimension_and_empty_cases);
  DO_TEST(octagonal_refine_shifted_coordinate_against_interval);
  DO_TEST(octagonal_refine_negated_coordinate_against_positive_interval);
  DO_TEST(octagonal_refine_negated_coordinate_against_positive_interval_2d);
  DO_TEST(octagonal_refine_difference_with_interval_offsets);
  DO_TEST(octagonal_refine_coordinate_sum_via_opposite_sign_forms);
  DO_TEST(octagonal_refine_negated_sum_via_mixed_sign_forms);
  DO_TEST(octagonal_refine_reversed_difference_with_negative_offsets);
  DO_TEST(octagonal_refine_uncertain_scaled_coordinates);
  DO_TEST(octagonal_refine_fractional_combination_against_negative_interval);
  DO_TEST(octagonal_refine_negative_coefficient_interval_against_positive_term);
  DO_TEST(octagonal_refine_interval_store_from_unary_bounds);
  DO_TEST(sparse_interval_refinement);
  DO_TEST(right_sparse_interval_refinement);
  DO_TEST(mixed_sparse_interval_refinement);
  DO_TEST(sign_dispatch_refinement);
  DO_TEST(cancelled_unary_filters);
  DO_TEST(cancelled_binary_filters);
  DO_TEST(coefficient_endpoint_unary_filters);
  DO_TEST(right_endpoint_unary_filters);
  DO_TEST(negative_left_sparse_filter);
  DO_TEST(negative_right_sparse_filter);
  DO_TEST(crossing_zero_left_hull);
  DO_TEST(crossing_zero_right_hull);
  DO_TEST(quadrant_general_filters);
  DO_TEST(staged_sparse_refinements);
  DO_TEST(generalized_cancelled_equality);
  DO_TEST(generalized_strict_filters);
  DO_TEST(same_coordinate_opposite_unit_cutoffs);
  DO_TEST(distinct_positive_negative_unit_filter);
  DO_TEST(distinct_negative_positive_unit_filter);
  DO_TEST(same_sign_sparse_one_sided_filter);
  DO_TEST(unit_sum_with_one_unbounded_donor);
  DO_TEST(negative_interval_coefficient_coordinate_quadrants);
  DO_TEST(alternating_unit_filter_strip_history);
  DO_TEST(generalized_disequality_has_the_literal_closed_segment_hull);
  DO_TEST(singleton_linear_filter_dispatch_matrix);
  DO_TEST(interval_linear_filter_dispatch_matrix);
  DO_TEST(affine_form_assignment_dispatch_matrix);
  DO_TEST(sequential_linear_filters_assignments_and_store_queries);
  DO_TEST(unbounded_unit_assignments_preserve_literal_recession_geometry);
END_MAIN
