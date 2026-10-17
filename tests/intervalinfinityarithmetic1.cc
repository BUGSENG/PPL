/* Test interval arithmetic with actual infinity points and inconsistent bounds.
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

// This supported policy includes actual infinity points, as distinct from
// unbounded intervals whose infinity endpoints are excluded.
struct Extended_Point_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
  static constexpr bool may_contain_infinity = true;
};
struct Extended_Point_Number_Policy
  : Checked_Number_Transparent_Policy<mpq_class> {
  static constexpr bool has_infinity = true;
  static constexpr bool has_nan = true;
};
using Extended_Boundary = Checked_Number<mpq_class, Extended_Point_Number_Policy>;
using Extended_Interval = Interval<Extended_Boundary,
  Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;

Extended_Interval infinity_point(int sign) {
  Extended_Interval result(EMPTY);
  if (sign < 0) result.assign(MINUS_INFINITY);
  else result.assign(PLUS_INFINITY);
  return result;
}

Extended_Interval finite_interval(bool lower_open, bool upper_open) {
  Extended_Interval result(EMPTY);
  result.build(i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL, -3),
               i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, 5));
  return result;
}

bool is_infinity_point(const Extended_Interval& value, int sign) {
  return value.OK() && !value.is_empty() && value.is_singleton()
    && infinity_sign(value) == sign;
}

bool finite_infinity_arithmetic(unsigned operation) {
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      for (int sign : {-1, 1}) {
        const Extended_Interval finite = finite_interval(lower_open, upper_open);
        const Extended_Interval point = infinity_point(sign);
        Extended_Interval result(EMPTY);
        if (!finite.OK() || finite.is_empty() || !is_infinity_point(point, sign))
          return false;
        if (operation == 0) result.add_assign(finite, point);
        else if (operation == 1) result.add_assign(point, finite);
        else if (operation == 2) result.sub_assign(finite, point);
        else result.sub_assign(point, finite);
        const int expected = operation == 2 ? -sign : sign;
        if (!is_infinity_point(result, expected)
            || finite != finite_interval(lower_open, upper_open)
            || !is_infinity_point(point, sign))
          return false;
      }
    }
  }
  return true;
}

bool finite_plus_infinity_has_the_infinity_sign() {
  return finite_infinity_arithmetic(0);
}
bool infinity_plus_finite_has_the_infinity_sign() {
  return finite_infinity_arithmetic(1);
}
bool finite_minus_infinity_reverses_the_infinity_sign() {
  return finite_infinity_arithmetic(2);
}
bool infinity_minus_finite_retains_the_infinity_sign() {
  return finite_infinity_arithmetic(3);
}

// The range includes the results of defined extended-real pairs. Opposite
// infinities have no sum; equal infinities have no difference, so the range
// of each such singleton pair is empty.
bool infinity_pair_arithmetic(bool subtract, bool same_sign) {
  for (int sign : {-1, 1}) {
    const Extended_Interval left = infinity_point(sign);
    const Extended_Interval right = infinity_point(same_sign ? sign : -sign);
    Extended_Interval result(UNIVERSE);
    if (subtract) result.sub_assign(left, right);
    else result.add_assign(left, right);
    const bool empty = subtract ? same_sign : !same_sign;
    if (!result.OK() || (empty ? !result.is_empty()
                                      : !is_infinity_point(result, sign))
        || !is_infinity_point(left, sign)
        || !is_infinity_point(right, same_sign ? sign : -sign))
      return false;
  }
  return true;
}
bool equal_sign_infinity_sums_are_singletons() {
  return infinity_pair_arithmetic(false, true);
}
bool opposite_infinity_sums_have_empty_defined_range() {
  return infinity_pair_arithmetic(false, false);
}
bool equal_infinity_differences_have_empty_defined_range() {
  return infinity_pair_arithmetic(true, true);
}
bool opposite_infinity_differences_retain_the_left_sign() {
  return infinity_pair_arithmetic(true, false);
}

// I_Constraint_Rel accepts normalized checked-result descriptors. V_NAN is
// an inconsistent bound; neither a finite second bound nor order can repair it.
bool inconsistent_first_bound_makes_interval_build_empty() {
  Rational_Interval value(UNIVERSE);
  value.build(i_constraint(V_NAN, 7), i_constraint(LESS_OR_EQUAL, 3));
  return value.OK() && value.is_empty();
}
bool inconsistent_second_bound_makes_interval_build_empty() {
  Rational_Interval value(UNIVERSE);
  value.build(i_constraint(GREATER_OR_EQUAL, -3), i_constraint(V_NAN, 7));
  return value.OK() && value.is_empty();
}

} // namespace

BEGIN_MAIN
  DO_TEST(finite_plus_infinity_has_the_infinity_sign);
  DO_TEST(infinity_plus_finite_has_the_infinity_sign);
  DO_TEST(finite_minus_infinity_reverses_the_infinity_sign);
  DO_TEST(infinity_minus_finite_retains_the_infinity_sign);
  DO_TEST(equal_sign_infinity_sums_are_singletons);
  DO_TEST(opposite_infinity_sums_have_empty_defined_range);
  DO_TEST(equal_infinity_differences_have_empty_defined_range);
  DO_TEST(opposite_infinity_differences_retain_the_left_sign);
  DO_TEST(inconsistent_first_bound_makes_interval_build_empty);
  DO_TEST(inconsistent_second_bound_makes_interval_build_empty);
END_MAIN
