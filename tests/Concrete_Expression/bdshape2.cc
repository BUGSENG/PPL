/* Test BD_Shape::refine_wiht_linear_form_inequaity on interval linear forms.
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
#include <initializer_list>

namespace {

// Tests trivial cases.
bool
bd_linear_form_refinement_dimension_and_empty_cases() {
  Variable A(0);
  FP_BD_Shape bd1(0);
  bool ok1 = false;
  FP_Linear_Form l1(A);
  FP_Linear_Form l2;

  try{
    bd1.refine_with_linear_form_inequality(l1,l2);
    std::cout <<"no eccezione" <<std::endl;
  }
  catch(std::invalid_argument&) {
    ok1 = true;
  }


  bool ok2 = false;
  try{
    bd1.refine_with_linear_form_inequality(l2,l1);
    std::cout <<"no eccezione" <<std::endl;
  }
  catch(std::invalid_argument&){
    FP_BD_Shape bd2(1);
    bd2.refine_with_linear_form_inequality(l1, l1);
    bd2.refine_with_linear_form_inequality(-l1, l1);
    bd2.refine_with_linear_form_inequality(l1, -l1);
    FP_Interval tmp(0);
    l1 -= A;
    l1 += tmp;
    l2 += tmp;
    bd2.refine_with_linear_form_inequality(l1, l2);
    ok2 = true;
  }

  return ok1 && ok2;
}

// Tests [-1, 2] <= [-4, -1] + A and [-4, -1] + A <= [-1, 2].
bool
bd_refine_shifted_coordinate_against_interval() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
  FP_Interval tmp(-1);
  tmp.join_assign(2);
  FP_Linear_Form l1(tmp);
  FP_Linear_Form l2(A);
  tmp.lower() = -4;
  tmp.upper() = -1;
  l2 += tmp;
  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** [-1, 2] <= [-4, -1] + A ***");

  known_result.add_constraint(-A <= 0);
  print_constraints(known_result, "*** known_result1 ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** [-4, -1] + A <= [-1, 2] ***");

  known_result.add_constraint(A <= 6);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;

}

// Tests [3.5, 6] <= [-2.5, 0] - A and [-2.5, 0] - A <= [3.5, 6].
bool
bd_refine_negated_coordinate_against_positive_interval() {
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

// Tests [-0.5, 1] + A <= [2.5, 5] + B and [2.5, 5] + B <= [-0.5, 1] + A.
bool
bd_refine_difference_with_interval_offsets() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
  FP_Interval tmp(static_cast<FP_Interval::boundary_type>(-0.5));
  tmp.join_assign(1);
  FP_Linear_Form l1(A);
  l1 += tmp;
  FP_Linear_Form l2(B);
  tmp.lower() = static_cast<FP_Interval::boundary_type>(2.5);
  tmp.upper() = 5;
  l2 += tmp;
  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** [-0.5, 1] + A <= [2.5, 5] + B ***");

  known_result.add_constraint(2*A - 2*B <= 11);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** [2.5, 5] + B <= [-0.5, 1] + A ***");

  known_result.add_constraint((2*B) - (2*A) <= -3);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;

}

// Tests [1, 3] + A <= [4, 4] - B and [4, 4] - B <= [1, 3] + A.
bool
bd_refine_coordinate_sum_via_opposite_sign_forms() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
  FP_Interval tmp(4);
  FP_Linear_Form l2(-B);
  l2 += tmp;
  FP_Linear_Form l1(A);
  tmp.lower() = 1;
  tmp.upper() = 3;
  l1 += tmp;
  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** [1, 3] + A <= [4, 4] - B ***");

  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** [4, 4] - B <= [1, 3] + A ***");

  known_result.add_constraint(-A <= 1);
  known_result.add_constraint(-B <= 1);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;

}

// Tests [1, 4] - A <= [-2, -2] + B and [-2, -2] + B <= [1, 4] - A.
bool
bd_refine_negated_sum_via_mixed_sign_forms() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
  FP_Interval tmp(-2);
  FP_Linear_Form l2(B);
  l2 += tmp;
  FP_Linear_Form l1(-A);
  tmp.lower() = 1;
  tmp.upper() = 4;
  l1 += tmp;
  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** [1, 4] - A <= [-2, -2] + B ***");

  known_result.add_constraint(-A <= -1);
  known_result.add_constraint(-B <= -1);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** [-2, -2] + B <= [1, 4] - A ***");

  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;

}

// Tests [-3, -0.5] - A <= [-2, -1] - B and [-2, -1] - B <= [-3, -0.5] - A.
bool
bd_refine_reversed_difference_with_negative_offsets() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
  FP_Interval tmp(-2);
  tmp.join_assign(-1);
  FP_Linear_Form l2(-B);
  l2 += tmp;
  FP_Linear_Form l1(-A);
  tmp.lower() = -3;
  tmp.upper() = static_cast<FP_Interval::boundary_type>(-0.5);
  l1 += tmp;
  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** [-3, -0.5] - A <= [-2, -1] - B ***");

  known_result.add_constraint(B - A <= 2);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** [-2, -1] - B <= [-3, -0.5] - A ***");

  known_result.add_constraint(-2*B + 2*A <= 3);
  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;

}

// Tests [1, 3] * B <= [-1.5, 0] * A.
bool
bd_refine_uncertain_scaled_coordinates() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(3);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
  FP_Interval tmp(1);
  tmp.join_assign(3);
  FP_Linear_Form l1(B);
  l1 *= tmp;
  FP_Linear_Form l2(A);
  tmp.lower() = static_cast<FP_Interval::boundary_type>(-1.5);
  tmp.upper() = 0;
  l2 *= tmp;
  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** [1, 3] * B <= [-1.5, 0] * A ***");

  print_constraints(known_result, "*** known_result ***");

  bool ok = (bd1 == known_result);

  return ok;
}

// Tests [0.25, 0.5] * A + [-2, -1] * B <= [-7, -2]
// and   [-7, -2] <= [0.25, 0.5] * A + [-2, -1] * B.
bool
bd_refine_fractional_combination_against_negative_interval() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);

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
  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** [0.25, 0.5]*A + [-2, -1]*B <= [-7, -2] ***");

  known_result.add_constraint(-2*B + 2*A <= 3);
  known_result.add_constraint(2*A <= 7);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** [-7, -2] <= [0.25, 0.5]*A + [-2, -1]*B ***");

  print_constraints(known_result, "*** known_result2 ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;
}

// Tests [-5, -1] * A <= [2, 3] * B + [0.5, 1].
bool
bd_refine_negative_coefficient_interval_against_positive_term() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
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
  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** [-5, -1] * A <= [2, 3] * B + [0.5, 1] ***");

  known_result.add_constraint(B - A <= 17);
  known_result.add_constraint(-B + A <= 17);
  known_result.add_constraint(A <= 19);
  known_result.add_constraint(-A <= 15);
  known_result.add_constraint(-B <= 15);
  print_constraints(known_result, "*** known_result ***");

  bool ok = (bd1 == known_result);

  return ok;
}

// Tests Octagonal_Shape<T>::refine_fp_interval_abstract_store.
bool
bd_refine_interval_store_from_unary_bounds() {
  Variable A(0);
  Variable B(1);
  FP_Interval_Abstract_Store store(2);
  FP_Interval tmp(static_cast<FP_Interval::boundary_type>(-2.5));
  tmp.join_assign(static_cast<FP_Interval::boundary_type>(3.5));
  store.set_interval(A, tmp);
  tmp.lower() = -4;
  tmp.upper() = 4;
  store.set_interval(B, tmp);
  BD_Shape<ANALYZER_FP_FORMAT> bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(B <= 2);
  bd1.add_constraint(-A <= 3);
  bd1.add_constraint(2*(-B) <= 3);
  bd1.refine_fp_interval_abstract_store(store);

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

// Tests - A <= [-1, 0] and [0, 1] <= A.
bool
bd_refine_negated_coordinate_against_unit_interval() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
  FP_Interval tmp(0);
  tmp.join_assign(-1);
  FP_Linear_Form l2(tmp);
  FP_Linear_Form l1(-A);

  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** - A <= [-1, 0]  ***");

  known_result.add_constraint( - A <= 0);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** [0, 1] <= - A  ***");
  known_result.add_constraint( A <= 1);
  print_constraints(known_result, "*** known_result ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;
}

// Tests  A <= - B + [-1, 0] and - B + [-1, 0] <= A.
bool
bd_refine_coordinate_against_negated_other_with_interval_offset() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
  FP_Interval tmp(0);
  tmp.join_assign(-1);
  FP_Linear_Form l2(-B);
  FP_Linear_Form l1(A);
   l2 += tmp;

  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** A <= - B + [-1, 0]  ***");

  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** - B + [-1, 0] <= A  ***");
  known_result.add_constraint(-A <= 3);
  known_result.add_constraint(-B <= 3);

  print_constraints(known_result, "*** known_result ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;
}

// Tests  A <= - A + [-1, 0] and - A + [0, 1] <= A.
bool
bd_refine_coordinate_against_negated_self() {
  Variable A(0);
  Variable B(1);

  FP_BD_Shape bd1(2);
  bd1.add_constraint(A <= 2);
  bd1.add_constraint(A - B <= 3);
  bd1.add_constraint(B <= 2);
  FP_BD_Shape known_result(bd1);
  FP_Interval tmp(0);
  tmp.join_assign(-1);
  FP_Linear_Form l2(-A);
  FP_Linear_Form l1(A);
  l2 += tmp;

  bd1.refine_with_linear_form_inequality(l1, l2);
  print_constraints(bd1, "*** A <= - A + [-1, 0]  ***");

  known_result.add_constraint(2*A <= 0);
  print_constraints(known_result, "*** known_result ***");

  bool ok1 = (bd1 == known_result);

  bd1.refine_with_linear_form_inequality(l2, l1);
  print_constraints(bd1, "*** - A + [0, 1] <= A  ***");

  known_result.add_constraint(2*(-A) <= 1);
  print_constraints(known_result, "*** known_result ***");

  bool ok2 = (bd1 == known_result);

  return ok1 && ok2;
}

// These singleton coefficients and bounds are exactly representable.
// Cancelling one occurrence of v gives v<=1 or v>=1, which are BD constraints.
bool
check_general_unary_refinement(const Variable v, bool lower) {
  FP_BD_Shape input(4);
  C_Polyhedron expected(4);
  for (dimension_type i = 0; i != 4; ++i) {
    const Variable coordinate(i);
    input.add_constraint(coordinate >= 0);
    input.add_constraint(coordinate <= 4);
    expected.add_constraint(coordinate >= 0);
    expected.add_constraint(coordinate <= 4);
  }
  const FP_BD_Shape saved_input(input);
  const FP_Linear_Form left(lower ? v + 1 : 2*v);
  const FP_Linear_Form right(lower ? 2*v : v + 1);
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  if (lower) {
    expected.add_constraint(v >= 1);
  }
  else {
    expected.add_constraint(v <= 1);
  }

  FP_BD_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);
  print_constraints(result, "*** general unary refinement ***");
  print_constraints(expected, "*** exact cancellation oracle ***");
  return result.OK() && result.space_dimension() == 4
    && C_Polyhedron(result) == expected
    && input.OK() && input == saved_input
    && left.OK() && right.OK()
    && left == saved_left && right == saved_right;
}

bool
general_refine_unary_bounds() {
  // D is the highest active coordinate; preceding A/B/C coefficients vanish.
  bool ok = check_general_unary_refinement(Variable(3), false);
  ok &= check_general_unary_refinement(Variable(3), true);
  // Index zero is still a variable in a 4D domain, not a 0D abstract state.
  ok &= check_general_unary_refinement(Variable(0), false);
  return ok;
}

// Finite integer boxes make these support bounds exactly representable.
// The reflected cases check the corresponding lower and reversed pair bounds.
bool
check_multi_right_refinement(bool constant_left, bool reflected) {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  const dimension_type dim = constant_left ? 2 : 3;
  FP_BD_Shape input(dim);
  C_Polyhedron expected(dim);
  for (dimension_type i = 0; i != dim; ++i) {
    const Variable coordinate(i);
    const int bound = constant_left ? 2 : (i == 0 ? 4 : 1);
    const int lower = reflected ? -bound : 0;
    const int upper = reflected ? 0 : bound;
    input.add_constraint(coordinate >= lower);
    input.add_constraint(coordinate <= upper);
    expected.add_constraint(coordinate >= lower);
    expected.add_constraint(coordinate <= upper);
  }
  FP_Linear_Form left(constant_left ? Linear_Expression(3)
                                   : Linear_Expression(A));
  FP_Linear_Form right(constant_left ? A + B : B + C);
  if (reflected) {
    if (!constant_left) {
      left.negate();
    }
    right.negate();
  }
  if (constant_left) {
    // 3<=A+B in [0,2]^2 has the exact BD abstraction [1,2]^2.
    expected.add_constraint(reflected ? A <= -1 : A >= 1);
    expected.add_constraint(reflected ? B <= -1 : B >= 1);
  }
  else {
    // A<=B+C gives A<=2, A-B<=1 and A-C<=1 in this box.
    expected.add_constraint(reflected ? A >= -2 : A <= 2);
    expected.add_constraint(reflected ? B - A <= 1 : A - B <= 1);
    expected.add_constraint(reflected ? C - A <= 1 : A - C <= 1);
  }
  const FP_BD_Shape saved_input(input);
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  FP_BD_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);
  nout << (constant_left ? "constant left" : "unit left")
       << (reflected ? ", negative right coefficients\n"
                     : ", positive right coefficients\n");
  print_constraints(result, "*** multiple right variables ***");
  print_constraints(expected, "*** exact support-bound oracle ***");
  return result.OK() && result.space_dimension() == dim
    && expected.OK() && expected.space_dimension() == dim
    && C_Polyhedron(result) == expected
    && input.OK() && input.space_dimension() == dim && input == saved_input
    && left.OK() && right.OK()
    && left.space_dimension() == saved_left.space_dimension()
    && right.space_dimension() == saved_right.space_dimension()
    && left == saved_left && right == saved_right;
}

bool
multi_right_refinement() {
  bool ok = check_multi_right_refinement(false, false);
  ok &= check_multi_right_refinement(false, true);
  ok &= check_multi_right_refinement(true, false);
  ok &= check_multi_right_refinement(true, true);
  return ok;
}

// In [0,2], 4<=2*A forces A=2; all coefficients and bounds are exact.
bool
constant_left_nonunit_refinement() {
  const Variable A(0);
  FP_BD_Shape input(1);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 2);
  const FP_BD_Shape saved_input(input);
  const FP_Linear_Form left(Linear_Expression(4));
  const FP_Linear_Form right(2*A);
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  C_Polyhedron expected(1);
  expected.add_constraint(A == 2);

  FP_BD_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);
  print_constraints(result, "*** constant left, nonunit right ***");
  print_constraints(expected, "*** exact singleton oracle ***");
  return result.OK() && result.space_dimension() == 1
    && expected.OK() && expected.space_dimension() == 1
    && C_Polyhedron(result) == expected
    && input.OK() && input.space_dimension() == 1 && input == saved_input
    && left.OK() && right.OK()
    && left.space_dimension() == 0 && right.space_dimension() == 1
    && left.space_dimension() == saved_left.space_dimension()
    && right.space_dimension() == saved_right.space_dimension()
    && left == saved_left && right == saved_right;
}

FP_Interval
bounded_coefficient(int lower, int upper) {
  FP_Interval result(lower);
  result.join_assign(upper);
  return result;
}

bool
check_sparse_interval_filter(const C_Polyhedron& initial,
                             const FP_Linear_Form& left,
                             const FP_Linear_Form& right,
                             const C_Polyhedron& expected) {
  const FP_BD_Shape input(initial);
  const FP_BD_Shape saved_input(input);
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  FP_BD_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);
  print_constraints(result, "*** sparse interval filter ***");
  print_constraints(expected, "*** independent geometric oracle ***");
  return result.OK() && result.space_dimension() == initial.space_dimension()
    && C_Polyhedron(result) == expected
    && input.OK() && input == saved_input
    && C_Polyhedron(input) == initial
    && left.OK() && right.OK()
    && left == saved_left && right == saved_right;
}

bool
upper_only_left_coefficient() {
  const Variable A(0), D(3);
  C_Polyhedron input(4);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 2);
  input.add_constraint(D >= 1);
  input.add_constraint(D <= 2);
  FP_Linear_Form left(D);
  left *= bounded_coefficient(0, 1);
  left += FP_Interval(1);
  const FP_Linear_Form right(A);
  C_Polyhedron expected(input);
  // For D>0, some c in [0,1] satisfies c*D+1<=A exactly when A>=1.
  expected.add_constraint(A >= 1);
  return check_sparse_interval_filter(input, left, right, expected);
}

bool
upper_only_right_coefficient() {
  const Variable A(0), D(3);
  C_Polyhedron input(4);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 2);
  input.add_constraint(D >= 1);
  input.add_constraint(D <= 2);
  const FP_Linear_Form left(A + 1);
  FP_Linear_Form right(D);
  right *= bounded_coefficient(0, 1);
  C_Polyhedron expected(input);
  // The largest c*D is D, so the exact feasible set is A-D<=-1.
  expected.add_constraint(A - D <= -1);
  return check_sparse_interval_filter(input, left, right, expected);
}





bool
sparse_left_pair_filter() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron input(4);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 3);
  input.add_constraint(B >= 0);
  input.add_constraint(B <= 3);
  input.add_constraint(C == 7);
  input.add_constraint(D >= 0);
  input.add_constraint(D <= 1);
  FP_Linear_Form left(D);
  left *= bounded_coefficient(0, 1);
  left += A;
  const FP_Linear_Form right(B + 1);
  C_Polyhedron expected(input);
  // c=0 is the least left-hand value; D stays independent and C is
  // absent from both forms. The exact relation is A-B<=1.
  expected.add_constraint(A - B <= 1);
  return check_sparse_interval_filter(input, left, right, expected);
}

bool
sparse_right_pair_filter() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron input(4);
  input.add_constraint(A >= -1);
  input.add_constraint(A <= 0);
  input.add_constraint(B >= 0);
  input.add_constraint(B <= 3);
  input.add_constraint(C == 7);
  input.add_constraint(D >= 0);
  input.add_constraint(D <= 3);
  const FP_Linear_Form left(B);
  FP_Linear_Form right(A);
  right *= bounded_coefficient(0, 1);
  right += D;
  right += FP_Interval(1);
  C_Polyhedron expected(input);
  // For A<=0 the largest right-hand value uses c=0; hence B-D<=1.
  expected.add_constraint(B - D <= 1);
  return check_sparse_interval_filter(input, left, right, expected);
}

bool
independent_interval_cancellation() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron input(4);
  input.add_constraint(A == 0);
  input.add_constraint(B >= 0);
  input.add_constraint(B <= 3);
  input.add_constraint(C == 7);
  input.add_constraint(D >= 0);
  input.add_constraint(D <= 3);
  FP_Linear_Form left(A);
  left *= bounded_coefficient(0, 1);
  left += D;
  FP_Linear_Form right(A);
  right *= bounded_coefficient(0, 1);
  right += B;
  C_Polyhedron expected(input);
  // Independent interval choices on both sides still multiply zero.
  // The exact filter is D<=B; the unrelated C coordinate stays fixed.
  expected.add_constraint(D <= B);
  return check_sparse_interval_filter(input, left, right, expected);
}

bool
sequential_sparse_interval_filters() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron initial(4);
  initial.add_constraint(A >= 0);
  initial.add_constraint(A <= 1);
  initial.add_constraint(B >= 0);
  initial.add_constraint(B <= 3);
  initial.add_constraint(C == 7);
  initial.add_constraint(D >= 0);
  initial.add_constraint(D <= 3);
  FP_BD_Shape result(initial);
  const FP_BD_Shape saved(result);
  FP_Linear_Form left(A);
  left *= bounded_coefficient(0, 1);
  left += D;
  const FP_Linear_Form right(B + 1);
  const FP_Linear_Form saved_left(left);
  const FP_Linear_Form saved_right(right);
  result.refine_with_linear_form_inequality(left, right);
  const FP_Linear_Form second_left(B);
  const FP_Linear_Form second_right(D - 1);
  result.refine_with_linear_form_inequality(second_left, second_right);
  C_Polyhedron expected(initial);
  // D-B<=1 followed by B-D<=-1 forces D=B+1, with B in [0,2].
  expected.add_constraint(D - B == 1);
  print_constraints(result, "*** sequential sparse filters ***");
  print_constraints(expected, "*** exact equality oracle ***");
  return result.OK() && result.space_dimension() == 4
    && C_Polyhedron(result) == expected
    && saved.OK() && C_Polyhedron(saved) == initial
    && left == saved_left && right == saved_right
    && left.OK() && right.OK() && second_left.OK() && second_right.OK();
}

bool
upper_only_right_pair_coefficient() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron input(4);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 3);
  input.add_constraint(B >= 0);
  input.add_constraint(B <= 3);
  input.add_constraint(C == 7);
  input.add_constraint(D >= 0);
  input.add_constraint(D <= 3);
  const FP_Linear_Form left(A + D);
  FP_Linear_Form right(B);
  right *= bounded_coefficient(0, 1);
  C_Polyhedron expected(input);
  // Since B>=0, the union over c in [0,1] is A+D<=B. Its unary
  // and difference supports are exactly A<=B and D<=B in this box.
  expected.add_constraint(A <= B);
  expected.add_constraint(D <= B);
  return check_sparse_interval_filter(input, left, right, expected);
}

bool
upper_only_two_right_variables() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron input(4);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 1);
  input.add_constraint(B >= 0);
  input.add_constraint(B <= 1);
  input.add_constraint(C == 7);
  input.add_constraint(D >= 0);
  input.add_constraint(D <= 3);
  const FP_Linear_Form left(D);
  FP_Linear_Form right(B);
  right *= bounded_coefficient(0, 1);
  right += A;
  C_Polyhedron expected(input);
  // max(A+c*B)=A+B. The exact triangle has D<=2, D-A<=1,
  // D-B<=1; every other unary/difference support comes from the box.
  expected.add_constraint(D <= 2);
  expected.add_constraint(D - A <= 1);
  expected.add_constraint(D - B <= 1);
  return check_sparse_interval_filter(input, left, right, expected);
}

// Literal active-plane vertices/rays carry exact rational witnesses. No
// abstraction result or library optimizer is used to construct this oracle.
struct Unit_Filter_Point {
  int a;
  int d;
  int denominator;
};

C_Polyhedron
unit_filter_frame() {
  const Variable B(1), E(4);
  C_Polyhedron result(5);
  result.add_constraint(2*B == 1);
  result.add_constraint(2*E == -1);
  return result;
}

C_Polyhedron
unit_filter_rectangle(int a_lower, int a_upper, int d_lower, int d_upper) {
  const Variable A(0), D(3);
  C_Polyhedron result = unit_filter_frame();
  result.add_constraint(A >= a_lower);
  result.add_constraint(A <= a_upper);
  result.add_constraint(D >= d_lower);
  result.add_constraint(D <= d_upper);
  return result;
}

C_Polyhedron
unit_filter_literal(std::initializer_list<Unit_Filter_Point> vertices,
                     std::initializer_list<Unit_Filter_Point> rays = {}) {
  const Variable A(0), B(1), C(2), D(3), E(4);
  C_Polyhedron result(5, EMPTY);
  for (const Unit_Filter_Point& p : vertices)
    result.add_generator(point(2*p.a*A + p.denominator*B + 2*p.d*D
                                 - p.denominator*E, 2*p.denominator));
  for (const Unit_Filter_Point& r : rays)
    result.add_generator(ray(r.a*A + r.d*D));
  result.add_generator(line(C));
  return result;
}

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

FP_Linear_Form
unit_filter_form(Variable axis, int sign, int offset_twice) {
  FP_Linear_Form result(sign*axis);
  result += unit_filter_dyadic_interval(offset_twice, offset_twice);
  return result;
}

bool
check_signed_unit_filter(const C_Polyhedron& domain,
                           const FP_Linear_Form& left,
                           const FP_Linear_Form& right,
                           const C_Polyhedron& exact) {
  const FP_BD_Shape input(domain);
  const FP_BD_Shape saved(input);
  const FP_Linear_Form saved_left(left), saved_right(right);
  FP_BD_Shape result(input);
  result.refine_with_linear_form_inequality(left, right);
  const C_Polyhedron actual(result);
  const bool ok = input.OK() && result.OK() && exact.OK()
    && result.space_dimension() == 5 && exact.space_dimension() == 5
    && C_Polyhedron(input) == domain && input == saved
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

bool
same_coordinate_opposite_unit_cutoffs() {
  const Variable D(3);
  const C_Polyhedron domain = unit_filter_rectangle(-2, 3, -1, 2);
  const C_Polyhedron upper = unit_filter_literal({{-2, -1, 1}, {-8, 3, 4}, {12, 3, 4}, {3, -1, 1}});
  const C_Polyhedron lower = unit_filter_literal({{-8, -3, 4}, {-2, 2, 1}, {3, 2, 1}, {12, -3, 4}});
  bool ok = check_signed_unit_filter(domain, unit_filter_form(D, 1, 1),
                                     unit_filter_form(D, -1, 4), upper);
  ok &= check_signed_unit_filter(domain, unit_filter_form(D, -1, 1),
                                 unit_filter_form(D, 1, 4), lower);
  return ok;
}

bool
distinct_positive_negative_unit_filter() {
  const Variable A(0), D(3);
  const C_Polyhedron domain = unit_filter_rectangle(-2, 3, -1, 2);
  const C_Polyhedron exact = unit_filter_literal({{-2, -1, 1}, {-2, 2, 1}, {-3, 4, 2}, {3, -2, 2}});
  return check_signed_unit_filter(domain, unit_filter_form(A, 1, 1),
                                  unit_filter_form(D, -1, 2), exact);
}

bool
distinct_negative_positive_unit_filter() {
  const Variable A(0), D(3);
  const C_Polyhedron domain = unit_filter_rectangle(-3, 1, -2, 4);
  const C_Polyhedron exact = unit_filter_literal({{-6, 5, 2}, {-3, 4, 1}, {1, 4, 1}, {2, -3, 2}});
  return check_signed_unit_filter(domain, unit_filter_form(D, -1, 1),
                                  unit_filter_form(A, 1, 2), exact);
}

bool
same_sign_sparse_one_sided_filter() {
  const Variable A(0), D(3);
  C_Polyhedron domain = unit_filter_frame();
  domain.add_constraint(A <= 3);
  domain.add_constraint(D >= -2);
  const C_Polyhedron exact = unit_filter_literal({{-5, -4, 2}, {3, -2, 1}, {6, 7, 2}});
  bool ok = check_signed_unit_filter(domain, unit_filter_form(A, -1, 1),
                                     unit_filter_form(D, -1, 2), exact);
  ok &= check_signed_unit_filter(domain, unit_filter_form(D, 1, 1),
                                 unit_filter_form(A, 1, 2), exact);
  return ok;
}

bool
unit_sum_with_one_unbounded_donor() {
  const Variable A(0), D(3);
  C_Polyhedron lower_domain = unit_filter_frame();
  lower_domain.add_constraint(A >= -2);
  const C_Polyhedron upper_reference
    = unit_filter_literal({{-4, 5, 2}}, {{1, -1, 1}, {0, -1, 1}});
  bool ok = check_signed_unit_filter(lower_domain, unit_filter_form(A, 1, 1),
                                     unit_filter_form(D, -1, 2), upper_reference);
  C_Polyhedron upper_domain = unit_filter_frame();
  upper_domain.add_constraint(A <= 3);
  const C_Polyhedron lower_reference
    = unit_filter_literal({{6, -7, 2}}, {{-1, 1, 1}, {0, 1, 1}});
  ok &= check_signed_unit_filter(upper_domain, unit_filter_form(D, -1, 1),
                                 unit_filter_form(A, 1, 2), lower_reference);
  return ok;
}

bool
negative_interval_coefficient_coordinate_quadrants() {
  const Variable A(0), D(3);
  FP_Linear_Form left(A);
  left *= unit_filter_dyadic_interval(-2, -1);
  left += unit_filter_dyadic_interval(1, 1);
  const FP_Linear_Form right = unit_filter_form(D, 1, 2);
  const C_Polyhedron positive = unit_filter_rectangle(0, 4, -2, 3);
  const C_Polyhedron positive_reference = unit_filter_literal({{0, -1, 2}, {0, 3, 1}, {4, 3, 1}, {4, -2, 1}, {3, -4, 2}});
  bool ok = check_signed_unit_filter(positive, left, right, positive_reference);
  const C_Polyhedron negative = unit_filter_rectangle(-4, 0, -2, 3);
  const C_Polyhedron negative_reference = unit_filter_literal({{-8, 3, 2}, {-4, 3, 1}, {0, 3, 1}, {0, -1, 2}});
  ok &= check_signed_unit_filter(negative, left, right, negative_reference);
  return ok;
}

bool
alternating_unit_filter_strip_history() {
  const Variable A(0), D(3);
  const C_Polyhedron domain = unit_filter_rectangle(-2, 3, -1, 2);
  const FP_Linear_Form first_left = unit_filter_form(A, 1, 1);
  const FP_Linear_Form first_right = unit_filter_form(D, -1, 2);
  const FP_Linear_Form second_left = unit_filter_form(D, -1, 1);
  const FP_Linear_Form second_right = unit_filter_form(A, 1, 2);
  const FP_Linear_Form saved_first_left(first_left), saved_first_right(first_right);
  const FP_Linear_Form saved_second_left(second_left), saved_second_right(second_right);
  const FP_BD_Shape input(domain);
  FP_BD_Shape result(input);
  result.refine_with_linear_form_inequality(first_left, first_right);
  const C_Polyhedron after_first(result);
  const C_Polyhedron first_reference = unit_filter_literal({{-2, -1, 1}, {-2, 2, 1}, {-3, 4, 2}, {3, -2, 2}});
  bool ok = result.OK() && after_first.contains(first_reference)
    && domain.contains(after_first);
  const FP_BD_Shape saved_first(result);
  result.refine_with_linear_form_inequality(second_left, second_right);
  const C_Polyhedron actual(result);
  const C_Polyhedron exact = unit_filter_literal({{-4, 3, 2}, {-2, 2, 1}, {-3, 4, 2}, {3, -2, 2}, {1, -2, 2}});
  ok &= result.OK() && actual.contains(exact) && after_first.contains(actual)
    && C_Polyhedron(saved_first) == after_first
    && C_Polyhedron(input) == domain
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

} // namespace

BEGIN_MAIN
  DO_TEST(bd_linear_form_refinement_dimension_and_empty_cases);
  DO_TEST(bd_refine_shifted_coordinate_against_interval);
  DO_TEST(bd_refine_negated_coordinate_against_positive_interval);
  DO_TEST(bd_refine_difference_with_interval_offsets);
  DO_TEST(bd_refine_coordinate_sum_via_opposite_sign_forms);
  DO_TEST(bd_refine_negated_sum_via_mixed_sign_forms);
  DO_TEST(bd_refine_reversed_difference_with_negative_offsets);
  DO_TEST(bd_refine_uncertain_scaled_coordinates);
  DO_TEST(bd_refine_fractional_combination_against_negative_interval);
  DO_TEST(bd_refine_negative_coefficient_interval_against_positive_term);
  DO_TEST(bd_refine_interval_store_from_unary_bounds);
  DO_TEST(bd_refine_negated_coordinate_against_unit_interval);
  DO_TEST(bd_refine_coordinate_against_negated_other_with_interval_offset);
  DO_TEST(bd_refine_coordinate_against_negated_self);
  DO_TEST(general_refine_unary_bounds);
  DO_TEST(multi_right_refinement);
  DO_TEST(constant_left_nonunit_refinement);
  DO_TEST(upper_only_left_coefficient);
  DO_TEST(upper_only_right_coefficient);
  DO_TEST(sparse_left_pair_filter);
  DO_TEST(sparse_right_pair_filter);
  DO_TEST(independent_interval_cancellation);
  DO_TEST(sequential_sparse_interval_filters);
  DO_TEST(upper_only_right_pair_coefficient);
  DO_TEST(upper_only_two_right_variables);
  DO_TEST(same_coordinate_opposite_unit_cutoffs);
  DO_TEST(distinct_positive_negative_unit_filter);
  DO_TEST(distinct_negative_positive_unit_filter);
  DO_TEST(same_sign_sparse_one_sided_filter);
  DO_TEST(unit_sum_with_one_unbounded_donor);
  DO_TEST(negative_interval_coefficient_coordinate_quadrants);
  DO_TEST(alternating_unit_filter_strip_history);
END_MAIN
