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
#include <limits>
#include <sstream>
#include <string>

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

// These policies represent both exact infinity points and the empty interval.
// The parser must distinguish the literal from an infinity caused by rounding.
template <typename Test_Interval>
bool
same_infinity_brackets_have_their_literal_set(int sign) {
  static_assert(Test_Interval::info_type::may_be_empty,
                "empty interval must be representable");
  static_assert(Test_Interval::info_type::may_contain_infinity
                  && !Test_Interval::info_type::store_special
                  && std::numeric_limits<typename Test_Interval::boundary_type>
                       ::has_infinity,
                "infinity singleton must be representable");
  const char* const number = sign < 0 ? "-inf" : "+inf";
  bool ok = true;
  for (const bool lower_open : {false, true}) {
    for (const bool upper_open : {false, true}) {
      for (const unsigned history : {0U, 1U, 2U}) {
        Test_Interval actual(EMPTY);
        if (history == 1) {
          actual.build(i_constraint(GREATER_THAN, -3),
                       i_constraint(LESS_THAN, 5));
        }
        else if (history == 2) {
          if (sign < 0)
            actual.assign(PLUS_INFINITY);
          else
            actual.assign(MINUS_INFINITY);
        }
        const std::string literal = std::string(lower_open ? "(" : "[")
          + number + ',' + number + (upper_open ? ")" : "]");
        std::istringstream input(literal + " frame_end");
        std::string frame;
        const bool parsed = static_cast<bool>(input >> actual);
        if (parsed)
          input >> frame;
        bool good = parsed && !input.fail() && frame == "frame_end";
        if (good) {
          const bool empty = lower_open || upper_open;
          Test_Interval expected(EMPTY);
          if (!empty) {
            if (sign < 0)
              expected.assign(MINUS_INFINITY);
            else
              expected.assign(PLUS_INFINITY);
          }
          good = actual.OK() && actual == expected
            && (empty ? actual.is_empty()
                      : actual.is_singleton() && infinity_sign(actual) == sign);
          nout << literal << ", history=" << history << ", parsed=" << parsed
               << ", result=" << actual << ", literal-set=" << good << '\n';
        }
        ok = good && ok;
      }
    }
  }
  return ok;
}

bool
positive_same_infinity_brackets_preserve_the_literal_set() {
  return same_infinity_brackets_have_their_literal_set<Extended_Interval>(1);
}

bool
negative_same_infinity_brackets_preserve_the_literal_set() {
  return same_infinity_brackets_have_their_literal_set<Extended_Interval>(-1);
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
template <typename Boundary>
bool
native_same_infinity_brackets() {
  using I = Interval<Boundary,
    Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;
  const bool positive = same_infinity_brackets_have_their_literal_set<I>(1);
  return same_infinity_brackets_have_their_literal_set<I>(-1) && positive;
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

#if PPL_SUPPORTED_FLOAT
bool float_same_infinity_brackets() {
  return native_same_infinity_brackets<float>();
}
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
bool double_same_infinity_brackets() {
  return native_same_infinity_brackets<double>();
}
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
bool long_double_same_infinity_brackets() {
  return native_same_infinity_brackets<long double>();
}
#endif // PPL_SUPPORTED_LONG_DOUBLE

// These policies enable the new infinity dispatch. Finite input and unequal
// infinite endpoints must still follow their ordinary literal-set paths.
template <typename Test_Interval>
bool
finite_and_mixed_text_in_point_domain() {
  Test_Interval actual(EMPTY);
  actual.assign(MINUS_INFINITY);
  const auto check = [&](const char* literal, const Test_Interval& expected) {
    std::istringstream input(std::string(literal) + " frame_end");
    if (!(input >> actual))
      return false;
    std::string tail;
    return bool(input >> tail) && tail == "frame_end"
      && actual.OK() && actual == expected;
  };
  Test_Interval expected(EMPTY);
  expected.build(i_constraint(GREATER_OR_EQUAL, 1),
                 i_constraint(LESS_OR_EQUAL, 2));
  if (!check("[1,2]", expected))
    return false;
  mpq_class lower(-3, 2), upper(5, 2);
  expected.build(i_constraint(GREATER_THAN, lower),
                 i_constraint(LESS_OR_EQUAL, upper));
  if (!check("(-3/2,5/2]", expected))
    return false;
  expected.build(i_constraint(GREATER_OR_EQUAL, 0),
                 i_constraint(LESS_OR_EQUAL, 0));
  if (!check("[0,0]", expected))
    return false;
  expected.assign(EMPTY);
  if (!check("(0,0]", expected) || !check("[+inf,-inf]", expected))
    return false;
  expected.assign(UNIVERSE);
  return check("[-inf,+inf]", expected);
}

bool rational_point_domain_finite_and_mixed_text() {
  return finite_and_mixed_text_in_point_domain<Extended_Interval>();
}
#if PPL_SUPPORTED_FLOAT
bool float_point_domain_finite_and_mixed_text() {
  using I = Interval<float,
    Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;
  return finite_and_mixed_text_in_point_domain<I>();
}
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
bool double_point_domain_finite_and_mixed_text() {
  using I = Interval<double,
    Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;
  return finite_and_mixed_text_in_point_domain<I>();
}
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
bool long_double_point_domain_finite_and_mixed_text() {
  using I = Interval<long double,
    Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;
  return finite_and_mixed_text_in_point_domain<I>();
}
#endif // PPL_SUPPORTED_LONG_DOUBLE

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
  DO_TEST(positive_same_infinity_brackets_preserve_the_literal_set);
  DO_TEST(negative_same_infinity_brackets_preserve_the_literal_set);
#if PPL_SUPPORTED_FLOAT
  DO_TEST(float_same_infinity_brackets);
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(double_same_infinity_brackets);
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(long_double_same_infinity_brackets);
#endif // PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(rational_point_domain_finite_and_mixed_text);
#if PPL_SUPPORTED_FLOAT
  DO_TEST(float_point_domain_finite_and_mixed_text);
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  DO_TEST(double_point_domain_finite_and_mixed_text);
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  DO_TEST(long_double_point_domain_finite_and_mixed_text);
#endif // PPL_SUPPORTED_LONG_DOUBLE
END_MAIN
