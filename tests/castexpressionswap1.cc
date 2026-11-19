/* Test swapping floating-point cast expression ownership.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"

namespace {

/* @verifies PPL-SPEC-001009 */
template <typename Boundary, typename Format>
bool
swap_constants() {
  using I = Interval<Boundary, Floating_Real_Open_Interval_Info>;
  using Constant = Constant_Floating_Point_Expression<I, Format>;
  using Cast = Cast_Floating_Point_Expression<I, Format>;
  Cast left(new Constant(Boundary(1), Boundary(1)));
  Cast right(new Constant(Boundary(2), Boundary(2)));
  typename Cast::FP_Interval_Abstract_Store store(0);
  typename Cast::FP_Linear_Form_Abstract_Store forms;
  typename Cast::FP_Linear_Form before_left, before_right, after_left,
    after_right;
  if (!left.linearize(store, forms, before_left) ||
      !right.linearize(store, forms, before_right)) {
    return false;
  }
  left.m_swap(right);
  if (!left.linearize(store, forms, after_left) ||
      !right.linearize(store, forms, after_right) ||
      after_left != before_right || after_right != before_left) {
    return false;
  }
  left.m_swap(left);
  return left.linearize(store, forms, after_left) &&
         after_left == before_right;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
/* @verifies PPL-SPEC-001009 */
template <typename Boundary, typename Format>
bool
free_swap_disjoint_constant_casts_and_self() {
  using I = Interval<Boundary, Floating_Real_Open_Interval_Info>;
  using Constant = Constant_Floating_Point_Expression<I, Format>;
  using Cast = Cast_Floating_Point_Expression<I, Format>;
  Cast left(new Constant(Boundary(1), Boundary(1)));
  Cast right(new Constant(Boundary(2), Boundary(2)));
  typename Cast::FP_Interval_Abstract_Store store(0);
  typename Cast::FP_Linear_Form_Abstract_Store forms;
  typename Cast::FP_Linear_Form actual_left, actual_right;
  typename Cast::FP_Linear_Form before_left, before_right;
  // Cast linearization includes rounding-error intervals even for exact
  // constants. Check the concrete witnesses, then preserve those enclosures.
  if (!left.linearize(store, forms, before_left) ||
      !right.linearize(store, forms, before_right) ||
      !before_left.inhomogeneous_term().contains(Boundary(1)) ||
      before_left.inhomogeneous_term().contains(Boundary(2)) ||
      !before_right.inhomogeneous_term().contains(Boundary(2)) ||
      before_right.inhomogeneous_term().contains(Boundary(1))) {
    return false;
  }
  // The owned operands are disjoint; neither is an ancestor of the other.
  Parma_Polyhedra_Library::swap(left, right);
  if (!left.linearize(store, forms, actual_left) ||
      !right.linearize(store, forms, actual_right) ||
      actual_left != before_right || actual_right != before_left) {
    return false;
  }
  Parma_Polyhedra_Library::swap(left, left);
  return left.linearize(store, forms, actual_left) &&
         right.linearize(store, forms, actual_right) &&
         actual_left == before_right && actual_right == before_left;
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE

#if PPL_SUPPORTED_FLOAT
/*!
  \brief Check float free cast swap.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001009
*/
bool
float_free_cast_swap() {
  return free_swap_disjoint_constant_casts_and_self<float,
                                                    float_ieee754_single>();
}

/*!
  \brief Check float single cast swap.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001009
*/
bool
float_single_cast_swap() {
  return swap_constants<float, float_ieee754_single>();
}

/*!
  \brief Check float double cast swap.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001009
*/
bool
float_double_cast_swap() {
  return swap_constants<float, float_ieee754_double>();
}

/*!
  \brief Check float quad cast swap.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001009
*/
bool
float_quad_cast_swap() {
  return swap_constants<float, float_ieee754_quad>();
}
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
/*!
  \brief Check double free cast swap.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001009
*/
bool
double_free_cast_swap() {
  return free_swap_disjoint_constant_casts_and_self<double,
                                                    float_ieee754_double>();
}

/*!
  \brief Check double single cast swap.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001009
*/
bool
double_single_cast_swap() {
  return swap_constants<double, float_ieee754_single>();
}

/*!
  \brief Check double double cast swap.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001009
*/
bool
double_double_cast_swap() {
  return swap_constants<double, float_ieee754_double>();
}

/*!
  \brief Check double quad cast swap.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001009
*/
bool
double_quad_cast_swap() {
  return swap_constants<double, float_ieee754_quad>();
}
#endif // PPL_SUPPORTED_DOUBLE
} // namespace

BEGIN_MAIN
#if PPL_SUPPORTED_FLOAT
DO_TEST(float_free_cast_swap);
DO_TEST(float_single_cast_swap);
DO_TEST(float_double_cast_swap);
DO_TEST(float_quad_cast_swap);
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
DO_TEST(double_free_cast_swap);
DO_TEST(double_single_cast_swap);
DO_TEST(double_double_cast_swap);
DO_TEST(double_quad_cast_swap);
#endif // PPL_SUPPORTED_DOUBLE
END_MAIN
