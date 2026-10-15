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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
namespace {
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
      !right.linearize(store, forms, before_right))
    return false;
  left.m_swap(right);
  if (!left.linearize(store, forms, after_left) ||
      !right.linearize(store, forms, after_right) ||
      after_left != before_right || after_right != before_left)
    return false;
  left.m_swap(left);
  return left.linearize(store, forms, after_left) &&
         after_left == before_right;
}
#if PPL_SUPPORTED_FLOAT
bool
float_single_cast_swap() {
  return swap_constants<float, float_ieee754_single>();
}
bool
float_double_cast_swap() {
  return swap_constants<float, float_ieee754_double>();
}
bool
float_quad_cast_swap() {
  return swap_constants<float, float_ieee754_quad>();
}
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
bool
double_single_cast_swap() {
  return swap_constants<double, float_ieee754_single>();
}
bool
double_double_cast_swap() {
  return swap_constants<double, float_ieee754_double>();
}
bool
double_quad_cast_swap() {
  return swap_constants<double, float_ieee754_quad>();
}
#endif // PPL_SUPPORTED_DOUBLE
}
BEGIN_MAIN
#if PPL_SUPPORTED_FLOAT
  DO_TEST(float_single_cast_swap);
  DO_TEST(float_double_cast_swap);
  DO_TEST(float_quad_cast_swap);
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(double_single_cast_swap);
  DO_TEST(double_double_cast_swap);
  DO_TEST(double_quad_cast_swap);
#endif // PPL_SUPPORTED_DOUBLE
END_MAIN
