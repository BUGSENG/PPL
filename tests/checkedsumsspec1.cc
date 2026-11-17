/* Numerical result and rounding protocol tests.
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
#include <array>
#include <cmath>
#include <limits>

namespace {

#if PPL_SUPPORTED_DOUBLE && PPL_CAN_CONTROL_FPU
/*!
  @verifies PPL-SPEC-001635
*/
using Number = Checked_Number<double, Extended_Number_Policy>;
#endif

/*!
  @verifies PPL-SPEC-001635
*/
template <unsigned L, unsigned R, typename N>
bool
compare(const std::array<N, 3>& left, const std::array<N, 3>& right) {
  const N* lp[] = {&left[0], &left[1], &left[2]};
  const N* rp[] = {&right[0], &right[1], &right[2]};
  mpq_class exact_left(0), exact_right(0);
  for (unsigned i = 0; i != L; ++i) {
    exact_left +=
      mpq_class(Native_Checked_From_Wrapper<N>::raw_value(left[i]));
  }
  for (unsigned i = 0; i != R; ++i) {
    exact_right +=
      mpq_class(Native_Checked_From_Wrapper<N>::raw_value(right[i]));
  }
  const bool expected = exact_left < exact_right;
  if (Implementation::checked_sum_less<L, R>(lp, rp) != expected) {
    return false;
  }
  N cached;
  const bool exact =
    Implementation::checked_sum_assign<L>(cached, lp, ROUND_UP);
  return Implementation::checked_sum_less<L, R>(lp, rp, cached, exact) ==
           expected &&
         Implementation::checked_finite_sum_less<L, R>(lp, rp, cached,
                                                       exact) == expected;
}

/*!
  @verifies PPL-SPEC-001635
*/
template <typename N>
bool
arities(const std::array<N, 3>& left, const std::array<N, 3>& right) {
  return compare<2, 2>(left, right) && compare<2, 3>(left, right) &&
         compare<3, 2>(left, right) && compare<3, 3>(left, right);
}

/*! @verifies PPL-SPEC-001635 */
bool
finite_sum_order() {
#if PPL_SUPPORTED_DOUBLE && PPL_CAN_CONTROL_FPU
  const double largest = std::numeric_limits<double>::max();
  const double smallest = std::numeric_limits<double>::denorm_min();
  const double tiny = std::ldexp(1.0, -54);
  const std::array<std::array<double, 3>, 12> examples{
    {{0, 0, 0},
     {1, 0, 0},
     {1, tiny, -1},
     {1, -tiny, -1},
     {largest, largest, -largest},
     {-largest, -largest, largest},
     {largest, -largest, smallest},
     {smallest, smallest, -smallest},
     {-smallest, -smallest, smallest},
     {1, 1, 1},
     {-1, -1, -1},
     {largest, smallest, -largest}}};
  for (const auto& left : examples) {
    for (const auto& right : examples) {
      std::array<Number, 3> l, r;
      for (unsigned i = 0; i != 3; ++i) {
        l[i].raw_value() = left[i];
        r[i].raw_value() = right[i];
      }
      if (!arities(l, r)) {
        return false;
      }
      for (unsigned i = 0; i != 3; ++i) {
        if (l[i].raw_value() != left[i] || r[i].raw_value() != right[i]) {
          return false;
        }
      }
    }
  }
#endif
  using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
  std::array<Q, 3> left, right;
  left[0].raw_value() = mpq_class(1, 3);
  left[1].raw_value() = mpq_class(1, 7);
  left[2].raw_value() = mpq_class(-1, 21);
  right[0].raw_value() = mpq_class(10, 21);
  right[1].raw_value() = 0;
  right[2].raw_value() = mpq_class(-1, 21);
  return arities(left, right) && arities(right, left);
}

/*! @verifies PPL-SPEC-001635 */
bool
original_infinite_operands() {
#if PPL_SUPPORTED_DOUBLE && PPL_CAN_CONTROL_FPU
  const double largest = std::numeric_limits<double>::max();
  std::array<Number, 3> left, right;
  for (auto& value : left) {
    value.raw_value() = largest;
  }
  for (unsigned position = 0; position != 3; ++position) {
    for (auto& value : right) {
      value.raw_value() = largest;
    }
    right[position].raw_value() = std::numeric_limits<double>::infinity();
    const Number* lp[] = {&left[0], &left[1], &left[2]};
    const Number* rp[] = {&right[0], &right[1], &right[2]};
    if (!Implementation::checked_sum_has_infinite_right<3, 3>(lp, rp) ||
        !Implementation::checked_sum_less<3, 3>(lp, rp)) {
      return false;
    }
    if (position < 2 && (!Implementation::checked_sum_less<2, 2>(lp, rp) ||
                         !Implementation::checked_sum_less<3, 2>(lp, rp))) {
      return false;
    }
    Number cached;
    const bool exact =
      Implementation::checked_sum_assign<3>(cached, lp, ROUND_UP);
    if (!Implementation::checked_sum_less<3, 3>(lp, rp, cached, exact)) {
      return false;
    }
  }
#endif
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(finite_sum_order);
DO_TEST(original_infinite_operands);
END_MAIN
