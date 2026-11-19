/* Test interval arithmetic with actual infinity points and inconsistent
bounds. Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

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
#include <limits>
#include <sstream>
#include <string>

namespace {

/*!
  \brief This supported policy includes actual infinity points, as distinct
    from unbounded intervals whose infinity endpoints are excluded.
  @verifies PPL-SPEC-001716
  @verifies PPL-SPEC-001717
  @verifies PPL-SPEC-000703
*/
struct Extended_Point_Info_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_special = false;
  static constexpr bool may_contain_infinity = true;
};

/*!
  \brief Build literal extended interval operands with explicit infinity
    membership.
  @verifies PPL-SPEC-001716
  @verifies PPL-SPEC-001717
  @verifies PPL-SPEC-000703
*/
struct Extended_Point_Number_Policy
  : Checked_Number_Transparent_Policy<mpq_class> {
  static constexpr bool has_infinity = true;
  static constexpr bool has_nan = true;
};

/*!
  \brief Build literal extended interval operands with explicit infinity
    membership.
  @verifies PPL-SPEC-001716
  @verifies PPL-SPEC-001717
  @verifies PPL-SPEC-000703
*/
using Extended_Boundary =
  Checked_Number<mpq_class, Extended_Point_Number_Policy>;
/*!
  \brief Build literal extended interval operands with explicit infinity
    membership.
  @verifies PPL-SPEC-001716
  @verifies PPL-SPEC-001717
  @verifies PPL-SPEC-000703
*/
using Extended_Interval =
  Interval<Extended_Boundary,
           Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;

/*!
  \brief Build literal extended interval operands with explicit infinity
    membership.
  \param sign Selected mathematical sign of the input or expected result.
  \return Independently constructed expected interval or endpoint
    description.
  @verifies PPL-SPEC-001716
  @verifies PPL-SPEC-001717
  @verifies PPL-SPEC-000703
*/
Extended_Interval
infinity_point(int sign) {
  Extended_Interval result(EMPTY);
  if (sign < 0) {
    result.assign(MINUS_INFINITY);
  } else {
    result.assign(PLUS_INFINITY);
  }
  return result;
}

/*!
  \brief Build literal extended interval operands with explicit infinity
    membership.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Independently constructed expected interval or endpoint
    description.
  @verifies PPL-SPEC-001716
  @verifies PPL-SPEC-001717
  @verifies PPL-SPEC-000703
*/
Extended_Interval
finite_interval(bool lower_open, bool upper_open) {
  Extended_Interval result(EMPTY);
  result.build(i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL, -3),
               i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, 5));
  return result;
}

/*!
  \brief Build literal extended interval operands with explicit infinity
    membership.
  \param value Input value inspected or supplied by this control.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the interval is exactly the selected signed infinity point.
  @verifies PPL-SPEC-001716
  @verifies PPL-SPEC-001717
  @verifies PPL-SPEC-000703
*/
bool
is_infinity_point(const Extended_Interval& value, int sign) {
  return value.OK() && !value.is_empty() && value.is_singleton() &&
         infinity_sign(value) == sign;
}

/*!
  \brief Check sums and differences involving included infinity points.
  \param operation Operation index selected by the independent model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
finite_infinity_arithmetic(unsigned operation) {
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      for (int sign : {-1, 1}) {
        const Extended_Interval finite =
          finite_interval(lower_open, upper_open);
        const Extended_Interval point = infinity_point(sign);
        Extended_Interval result(EMPTY);
        if (!finite.OK() || finite.is_empty() ||
            !is_infinity_point(point, sign)) {
          return false;
        }
        if (operation == 0) {
          result.add_assign(finite, point);
        } else if (operation == 1) {
          result.add_assign(point, finite);
        } else if (operation == 2) {
          result.sub_assign(finite, point);
        } else {
          result.sub_assign(point, finite);
        }
        const int expected = operation == 2 ? -sign : sign;
        if (!is_infinity_point(result, expected) ||
            finite != finite_interval(lower_open, upper_open) ||
            !is_infinity_point(point, sign)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check sums and differences involving included infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
finite_plus_infinity_has_the_infinity_sign() {
  return finite_infinity_arithmetic(0);
}

/*!
  \brief Check sums and differences involving included infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
infinity_plus_finite_has_the_infinity_sign() {
  return finite_infinity_arithmetic(1);
}

/*!
  \brief Check sums and differences involving included infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
finite_minus_infinity_reverses_the_infinity_sign() {
  return finite_infinity_arithmetic(2);
}

/*!
  \brief Check sums and differences involving included infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
infinity_minus_finite_retains_the_infinity_sign() {
  return finite_infinity_arithmetic(3);
}

/*!
  \brief The range includes the results of defined extended-real pairs.
    Opposite infinities have no sum; equal infinities have no difference, so
    the range of each such singleton pair is empty.
  \param subtract Select subtraction rather than addition.
  \param same_sign Whether both infinity operands have the same sign.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
infinity_pair_arithmetic(bool subtract, bool same_sign) {
  for (int sign : {-1, 1}) {
    const Extended_Interval left = infinity_point(sign);
    const Extended_Interval right = infinity_point(same_sign ? sign : -sign);
    Extended_Interval result(UNIVERSE);
    if (subtract) {
      result.sub_assign(left, right);
    } else {
      result.add_assign(left, right);
    }
    const bool empty = subtract ? same_sign : !same_sign;
    if (!result.OK() ||
        (empty ? !result.is_empty() : !is_infinity_point(result, sign)) ||
        !is_infinity_point(left, sign) ||
        !is_infinity_point(right, same_sign ? sign : -sign)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check sums and differences involving included infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
equal_sign_infinity_sums_are_singletons() {
  return infinity_pair_arithmetic(false, true);
}

/*!
  \brief Check sums and differences involving included infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
opposite_infinity_sums_have_empty_defined_range() {
  return infinity_pair_arithmetic(false, false);
}

/*!
  \brief Check sums and differences involving included infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
equal_infinity_differences_have_empty_defined_range() {
  return infinity_pair_arithmetic(true, true);
}

/*!
  \brief Check sums and differences involving included infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
opposite_infinity_differences_retain_the_left_sign() {
  return infinity_pair_arithmetic(true, false);
}

/*!
  \brief I_Constraint_Rel accepts normalized checked-result descriptors.
    V_NAN is an inconsistent bound; neither a finite second bound nor order
    can repair it.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000718
*/
bool
inconsistent_first_bound_makes_interval_build_empty() {
  Rational_Interval value(UNIVERSE);
  value.build(i_constraint(V_NAN, 7), i_constraint(LESS_OR_EQUAL, 3));
  return value.OK() && value.is_empty();
}

/*!
  \brief Check inconsistent interval construction yields an empty set.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000718
*/
bool
inconsistent_second_bound_makes_interval_build_empty() {
  Rational_Interval value(UNIVERSE);
  value.build(i_constraint(GREATER_OR_EQUAL, -3), i_constraint(V_NAN, 7));
  return value.OK() && value.is_empty();
}

/*!
  \brief These policies represent both exact infinity points and the empty
    interval. The parser must distinguish the literal from an infinity caused
    by rounding.
  \tparam Test_Interval Scalar or control type selected for this verification
    family.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
template <typename Test_Interval>
bool
same_infinity_brackets_have_their_literal_set(int sign) {
  static_assert(Test_Interval::info_type::may_be_empty,
                "empty interval must be representable");
  static_assert(Test_Interval::info_type::may_contain_infinity &&
                  !Test_Interval::info_type::store_special &&
                  std::numeric_limits<
                    typename Test_Interval::boundary_type>::has_infinity,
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
        } else if (history == 2) {
          if (sign < 0) {
            actual.assign(PLUS_INFINITY);
          } else {
            actual.assign(MINUS_INFINITY);
          }
        }
        const std::string literal = std::string(lower_open ? "(" : "[") +
                                    number + ',' + number +
                                    (upper_open ? ")" : "]");
        std::istringstream input(literal + " frame_end");
        std::string frame;
        const bool parsed = static_cast<bool>(input >> actual);
        if (parsed) {
          input >> frame;
        }
        bool good = parsed && !input.fail() && frame == "frame_end";
        if (good) {
          const bool empty = lower_open || upper_open;
          Test_Interval expected(EMPTY);
          if (!empty) {
            if (sign < 0) {
              expected.assign(MINUS_INFINITY);
            } else {
              expected.assign(PLUS_INFINITY);
            }
          }
          good =
            actual.OK() && actual == expected &&
            (empty ? actual.is_empty()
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

/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
bool
positive_same_infinity_brackets_preserve_the_literal_set() {
  return same_infinity_brackets_have_their_literal_set<Extended_Interval>(1);
}

/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
bool
negative_same_infinity_brackets_preserve_the_literal_set() {
  return same_infinity_brackets_have_their_literal_set<Extended_Interval>(-1);
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \tparam Boundary Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
template <typename Boundary>
bool
native_same_infinity_brackets() {
  using I =
    Interval<Boundary,
             Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;
  const bool positive = same_infinity_brackets_have_their_literal_set<I>(1);
  return same_infinity_brackets_have_their_literal_set<I>(-1) && positive;
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE

#if PPL_SUPPORTED_FLOAT
/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
bool
float_same_infinity_brackets() {
  return native_same_infinity_brackets<float>();
}
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
bool
double_same_infinity_brackets() {
  return native_same_infinity_brackets<double>();
}
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
bool
long_double_same_infinity_brackets() {
  return native_same_infinity_brackets<long double>();
}
#endif // PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief These policies enable the new infinity dispatch. Finite input and
    unequal infinite endpoints must still follow their ordinary literal-set
    paths.
  \tparam Test_Interval Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
template <typename Test_Interval>
bool
finite_and_mixed_text_in_point_domain() {
  Test_Interval actual(EMPTY);
  actual.assign(MINUS_INFINITY);
  const auto check = [&](const char* literal, const Test_Interval& expected) {
    std::istringstream input(std::string(literal) + " frame_end");
    if (!(input >> actual)) {
      return false;
    }
    std::string tail;
    return bool(input >> tail) && tail == "frame_end" && actual.OK() &&
           actual == expected;
  };
  Test_Interval expected(EMPTY);
  expected.build(i_constraint(GREATER_OR_EQUAL, 1),
                 i_constraint(LESS_OR_EQUAL, 2));
  if (!check("[1,2]", expected)) {
    return false;
  }
  mpq_class lower(-3, 2), upper(5, 2);
  expected.build(i_constraint(GREATER_THAN, lower),
                 i_constraint(LESS_OR_EQUAL, upper));
  if (!check("(-3/2,5/2]", expected)) {
    return false;
  }
  expected.build(i_constraint(GREATER_OR_EQUAL, 0),
                 i_constraint(LESS_OR_EQUAL, 0));
  if (!check("[0,0]", expected)) {
    return false;
  }
  expected.assign(EMPTY);
  if (!check("(0,0]", expected) || !check("[+inf,-inf]", expected)) {
    return false;
  }
  expected.assign(UNIVERSE);
  return check("[-inf,+inf]", expected);
}

/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
bool
rational_point_domain_finite_and_mixed_text() {
  return finite_and_mixed_text_in_point_domain<Extended_Interval>();
}
#if PPL_SUPPORTED_FLOAT
/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
bool
float_point_domain_finite_and_mixed_text() {
  using I =
    Interval<float,
             Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;
  return finite_and_mixed_text_in_point_domain<I>();
}
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
bool
double_point_domain_finite_and_mixed_text() {
  using I =
    Interval<double,
             Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;
  return finite_and_mixed_text_in_point_domain<I>();
}
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check interval text preserves the distinction between limits and
    infinity points.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000726
  @verifies PPL-SPEC-000703
*/
bool
long_double_point_domain_finite_and_mixed_text() {
  using I =
    Interval<long double,
             Interval_Info_Bitset<unsigned, Extended_Point_Info_Policy>>;
  return finite_and_mixed_text_in_point_domain<I>();
}
#endif // PPL_SUPPORTED_LONG_DOUBLE

/*!
  \brief Rays have finite members, so they reach endpoint addition rather
    than the singleton-infinity shortcut. Interval constraints are used only
    during build.
  \param sign Selected mathematical sign of the input or expected result.
  \param cutoff Exact cutoff supplied to the interval constraint.
  \param finite_open Whether the finite ray endpoint is excluded.
  \param infinite_open Whether the infinite endpoint is excluded.
  \return Independently constructed expected interval or endpoint
    description.
  @verifies PPL-SPEC-001716
*/
Extended_Interval
infinite_ray(int sign, int cutoff, bool finite_open, bool infinite_open) {
  Extended_Interval result(EMPTY);
  if (sign < 0) {
    result.build(
      i_constraint(finite_open ? LESS_THAN : LESS_OR_EQUAL, cutoff));
    if (infinite_open) {
      result.remove_inf();
    }
  } else {
    result.build(
      i_constraint(finite_open ? GREATER_THAN : GREATER_OR_EQUAL, cutoff));
    if (infinite_open) {
      result.remove_sup();
    }
  }
  const Extended_Boundary& finite =
    sign < 0 ? result.upper() : result.lower();
  const Extended_Boundary& infinite =
    sign < 0 ? result.lower() : result.upper();
  if (!result.OK() || result.is_empty() || result.is_singleton() ||
      finite.raw_value() != cutoff || infinity_sign(infinite) != sign ||
      (sign < 0 ? result.upper_is_open() : result.lower_is_open()) !=
        finite_open ||
      (sign < 0 ? result.lower_is_open() : result.upper_is_open()) !=
        infinite_open) {
    nout << "ray fixture does not match its literal endpoints\n";
    result.assign(EMPTY);
  }
  return result;
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Independently constructed expected interval or endpoint
    description.
  @verifies PPL-SPEC-001716
*/
Extended_Interval
extended_bounded_interval(int lower, int upper, bool lower_open,
                          bool upper_open) {
  Extended_Interval result(EMPTY);
  result.build(
    i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL, lower),
    i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, upper));
  return result;
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Independently constructed expected interval or endpoint
    description.
  @verifies PPL-SPEC-001716
*/
Extended_Interval
two_infinite_ends(bool lower_open, bool upper_open) {
  Extended_Interval result(UNIVERSE);
  if (lower_open) {
    result.remove_inf();
  }
  if (upper_open) {
    result.remove_sup();
  }
  if (!result.OK() || result.is_empty() || result.is_singleton() ||
      infinity_sign(result.lower()) != -1 ||
      infinity_sign(result.upper()) != 1 ||
      result.lower_is_open() != lower_open ||
      result.upper_is_open() != upper_open) {
    nout << "two-infinity fixture does not match its literal endpoints\n";
    result.assign(EMPTY);
  }
  return result;
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \param left Left source or independent reference value.
  \param right Right source or independent reference value.
  \param expected Independent expected value or diagnostic result.
  \param alias Selected output/source alias case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
ray_sum_case(const Extended_Interval& left, const Extended_Interval& right,
             const Extended_Interval& expected, unsigned alias = 0) {
  if (!left.OK() || !right.OK() || !expected.OK() || left.is_empty() ||
      right.is_empty() || left.is_singleton() || right.is_singleton()) {
    return false;
  }
  Extended_Interval first(left), second(right), separate(EMPTY);
  Extended_Interval& output = alias == 1   ? first
                              : alias == 2 ? second
                                           : separate;
  output.add_assign(first, second);
  const bool good = output.OK() && !output.is_empty() && output == expected &&
                    (alias == 1 || first == left) &&
                    (alias == 2 || second == right);
  if (!good) {
    nout << "ray sum: left=" << left << ", right=" << right
         << ", alias=" << alias << ", result=" << output
         << ", expected=" << expected << '\n';
  }
  return good;
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \param left Left source or independent reference value.
  \param right Right source or independent reference value.
  \param expected Independent expected value or diagnostic result.
  \param alias Selected output/source alias case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
ray_sum_both_orders(const Extended_Interval& left,
                    const Extended_Interval& right,
                    const Extended_Interval& expected, unsigned alias = 0) {
  const bool forward = ray_sum_case(left, right, expected, alias);
  return ray_sum_case(right, left, expected, alias) && forward;
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
infinite_ray_plus_finite_interval(int sign) {
  for (bool finite_open : {false, true}) {
    for (bool infinite_open : {false, true}) {
      for (bool lower_open : {false, true}) {
        for (bool upper_open : {false, true}) {
          const Extended_Interval ray =
            infinite_ray(sign, sign, finite_open, infinite_open);
          const Extended_Interval bounded =
            extended_bounded_interval(2, 3, lower_open, upper_open);
          // The finite extreme is the sum of the finite input extremes.
          // It is attained precisely when both input extremes are attained.
          const Extended_Interval expected =
            infinite_ray(sign, sign < 0 ? 2 : 3,
                         finite_open || (sign < 0 ? upper_open : lower_open),
                         infinite_open);
          if (!ray_sum_both_orders(ray, bounded, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
positive_infinite_ray_sums_preserve_finite_endpoint_attainment() {
  return infinite_ray_plus_finite_interval(1);
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
negative_infinite_ray_sums_preserve_finite_endpoint_attainment() {
  return infinite_ray_plus_finite_interval(-1);
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \param sign Selected mathematical sign of the input or expected result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
equal_sign_infinite_ray_sums(int sign) {
  for (bool first_finite_open : {false, true}) {
    for (bool second_finite_open : {false, true}) {
      for (bool first_infinite_open : {false, true}) {
        for (bool second_infinite_open : {false, true}) {
          const Extended_Interval first =
            infinite_ray(sign, sign, first_finite_open, first_infinite_open);
          const Extended_Interval second = infinite_ray(
            sign, sign * 2, second_finite_open, second_infinite_open);
          // A finite extreme needs both finite extremes. Infinity instead
          // needs only one included infinite endpoint and any finite partner.
          const Extended_Interval expected = infinite_ray(
            sign, sign * 3, first_finite_open || second_finite_open,
            first_infinite_open && second_infinite_open);
          if (!ray_sum_both_orders(first, second, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
positive_ray_pair_sums_include_infinity_if_either_input_does() {
  return equal_sign_infinite_ray_sums(1);
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
negative_ray_pair_sums_include_infinity_if_either_input_does() {
  return equal_sign_infinite_ray_sums(-1);
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
opposite_infinite_rays_have_every_finite_sum() {
  for (bool negative_finite_open : {false, true}) {
    for (bool positive_finite_open : {false, true}) {
      for (bool negative_infinite_open : {false, true}) {
        for (bool positive_infinite_open : {false, true}) {
          const Extended_Interval negative = infinite_ray(
            -1, -2, negative_finite_open, negative_infinite_open);
          const Extended_Interval positive =
            infinite_ray(1, 1, positive_finite_open, positive_infinite_open);
          // Finite partners realize every real sum. Each infinite endpoint
          // is attained iff that infinity belongs to its corresponding ray;
          // the undefined opposite-infinity pair contributes no value.
          const Extended_Interval expected =
            two_infinite_ends(negative_infinite_open, positive_infinite_open);
          if (!ray_sum_both_orders(negative, positive, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check extended interval ray sums and endpoint attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
infinite_ray_sums_allow_either_input_to_own_the_result() {
  for (int sign : {-1, 1}) {
    for (bool first_infinite_open : {false, true}) {
      for (bool second_infinite_open : {false, true}) {
        const Extended_Interval first =
          infinite_ray(sign, sign, true, first_infinite_open);
        const Extended_Interval second =
          infinite_ray(sign, sign * 2, false, second_infinite_open);
        const Extended_Interval expected = infinite_ray(
          sign, sign * 3, true, first_infinite_open && second_infinite_open);
        for (unsigned alias : {1U, 2U}) {
          if (!ray_sum_both_orders(first, second, expected, alias)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Build literal rational expected endpoints independently of interval
    arithmetic.
  \param sign Selected mathematical sign of the input or expected result.
  \param cutoff Exact cutoff supplied to the interval constraint.
  \param finite_open Whether the finite ray endpoint is excluded.
  \param infinite_open Whether the infinite endpoint is excluded.
  \return Independently constructed expected interval or endpoint
    description.
  @verifies PPL-SPEC-001717
*/
Extended_Interval
rational_ray(int sign, const mpq_class& cutoff, bool finite_open,
             bool infinite_open) {
  Extended_Interval result(EMPTY);
  result.build(
    i_constraint(sign < 0 ? (finite_open ? LESS_THAN : LESS_OR_EQUAL)
                          : (finite_open ? GREATER_THAN : GREATER_OR_EQUAL),
                 cutoff, true));
  if (infinite_open) {
    if (sign < 0) {
      result.remove_inf();
    } else {
      result.remove_sup();
    }
  }
  const auto& finite = sign < 0 ? result.upper() : result.lower();
  const auto& infinite = sign < 0 ? result.lower() : result.upper();
  if (!result.OK() || result.is_empty() || result.is_singleton() ||
      finite.raw_value() != cutoff || infinity_sign(infinite) != sign ||
      (sign < 0 ? result.upper_is_open() : result.lower_is_open()) !=
        finite_open ||
      (sign < 0 ? result.lower_is_open() : result.upper_is_open()) !=
        infinite_open) {
    result.assign(EMPTY);
  }
  return result;
}

/*!
  \brief Build independent exact sets for sign-stable extended arithmetic.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Independently constructed expected interval or endpoint
    description.
  @verifies PPL-SPEC-001717
*/
Extended_Interval
rational_bounded(const mpq_class& lower, const mpq_class& upper,
                 bool lower_open, bool upper_open) {
  Extended_Interval result(EMPTY);
  result.build(
    i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL, lower, true),
    i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, upper, true));
  if (!result.OK() || result.is_empty() ||
      result.lower().raw_value() != lower ||
      result.upper().raw_value() != upper ||
      result.lower_is_open() != lower_open ||
      result.upper_is_open() != upper_open) {
    result.assign(EMPTY);
  }
  return result;
}

/*!
  \brief Build independent exact sets for sign-stable extended arithmetic.
  \param operation Operation index selected by the independent model.
  \param left Left source or independent reference value.
  \param right Right source or independent reference value.
  \param expected Independent expected value or diagnostic result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001717
*/
bool
extended_arithmetic_case(unsigned operation, const Extended_Interval& left,
                         const Extended_Interval& right,
                         const Extended_Interval& expected) {
  if (!left.OK() || !right.OK() || !expected.OK() || left.is_empty() ||
      right.is_empty() || expected.is_empty()) {
    return false;
  }
  for (unsigned alias : {0U, 1U, 2U}) {
    Extended_Interval first(left), second(right), separate(EMPTY);
    Extended_Interval& output = alias == 1   ? first
                                : alias == 2 ? second
                                             : separate;
    if (operation == 0) {
      output.sub_assign(first, second);
    } else if (operation == 1) {
      output.mul_assign(first, second);
    } else {
      output.div_assign(first, second);
    }
    if (!output.OK() || output != expected || (alias != 1 && first != left) ||
        (alias != 2 && second != right)) {
      nout << "extended arithmetic: op=" << operation << ", alias=" << alias
           << ", left=" << left << ", right=" << right
           << ", result=" << output << ", expected=" << expected << '\n';
      return false;
    }
  }
  return true;
}

/*!
  \brief Check sign-stable extended products and quotient endpoint
    attainment.
  \param first_sign Independent sign of the first source.
  \param second_sign Independent sign of the second source.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001717
*/
bool
signed_ray_product_matrix(int first_sign, int second_sign) {
  for (bool first_finite_open : {false, true}) {
    for (bool second_finite_open : {false, true}) {
      for (bool first_infinite_open : {false, true}) {
        for (bool second_infinite_open : {false, true}) {
          const auto first = infinite_ray(
            first_sign, first_sign, first_finite_open, first_infinite_open);
          const auto second =
            infinite_ray(second_sign, second_sign * 2, second_finite_open,
                         second_infinite_open);
          // The nonzero rays have a fixed sign. Their finite extreme needs
          // both finite extremes; infinity needs either infinite endpoint.
          const auto expected = infinite_ray(
            first_sign * second_sign, first_sign * second_sign * 2,
            first_finite_open || second_finite_open,
            first_infinite_open && second_infinite_open);
          if (!extended_arithmetic_case(1, first, second, expected) ||
              !extended_arithmetic_case(1, second, first, expected)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check sign-stable extended products and quotient endpoint
    attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001717
*/
bool
positive_ray_products_track_finite_and_infinite_attainment() {
  return signed_ray_product_matrix(1, 1);
}

/*!
  \brief Check sign-stable extended products and quotient endpoint
    attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001717
*/
bool
negative_ray_products_have_positive_exact_ranges() {
  return signed_ray_product_matrix(-1, -1);
}

/*!
  \brief Check sign-stable extended products and quotient endpoint
    attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001717
*/
bool
opposite_sign_ray_products_have_negative_exact_ranges() {
  return signed_ray_product_matrix(1, -1) && signed_ray_product_matrix(-1, 1);
}

/*!
  \brief Check sign-stable extended products and quotient endpoint
    attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001717
*/
bool
nonzero_bounded_factors_preserve_ray_infinity_inclusion() {
  for (int ray_sign : {-1, 1}) {
    for (int bounded_sign : {-1, 1}) {
      for (bool finite_open : {false, true}) {
        for (bool infinite_open : {false, true}) {
          for (bool near_open : {false, true}) {
            for (bool far_open : {false, true}) {
              const auto ray =
                infinite_ray(ray_sign, ray_sign, finite_open, infinite_open);
              const auto bounded = extended_bounded_interval(
                bounded_sign < 0 ? -3 : 2, bounded_sign < 0 ? -2 : 3,
                bounded_sign < 0 ? far_open : near_open,
                bounded_sign < 0 ? near_open : far_open);
              const int sign = ray_sign * bounded_sign;
              const auto expected = infinite_ray(
                sign, sign * 2, finite_open || near_open, infinite_open);
              if (!extended_arithmetic_case(1, ray, bounded, expected) ||
                  !extended_arithmetic_case(1, bounded, ray, expected)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check sign-stable extended products and quotient endpoint
    attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001717
*/
bool
bounded_numerators_over_rays_attain_zero_only_at_infinity() {
  for (int numerator_sign : {-1, 1}) {
    for (int denominator_sign : {-1, 1}) {
      for (bool near_open : {false, true}) {
        for (bool far_open : {false, true}) {
          for (bool denominator_finite_open : {false, true}) {
            for (bool denominator_infinite_open : {false, true}) {
              const auto numerator = extended_bounded_interval(
                numerator_sign < 0 ? -3 : 1, numerator_sign < 0 ? -1 : 3,
                numerator_sign < 0 ? far_open : near_open,
                numerator_sign < 0 ? near_open : far_open);
              const auto denominator = infinite_ray(
                denominator_sign, denominator_sign * 2,
                denominator_finite_open, denominator_infinite_open);
              const bool positive = numerator_sign == denominator_sign;
              const mpq_class lower =
                positive ? mpq_class(0) : mpq_class(-3, 2);
              const mpq_class upper =
                positive ? mpq_class(3, 2) : mpq_class(0);
              const bool finite_open = far_open || denominator_finite_open;
              const auto expected = rational_bounded(
                lower, upper,
                positive ? denominator_infinite_open : finite_open,
                positive ? finite_open : denominator_infinite_open);
              if (!extended_arithmetic_case(2, numerator, denominator,
                                            expected)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check sign-stable extended products and quotient endpoint
    attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001717
*/
bool
ray_numerators_over_bounded_sets_preserve_infinity_inclusion() {
  for (int numerator_sign : {-1, 1}) {
    for (int denominator_sign : {-1, 1}) {
      for (bool numerator_finite_open : {false, true}) {
        for (bool numerator_infinite_open : {false, true}) {
          for (bool near_open : {false, true}) {
            for (bool far_open : {false, true}) {
              const auto numerator =
                infinite_ray(numerator_sign, numerator_sign,
                             numerator_finite_open, numerator_infinite_open);
              const auto denominator = extended_bounded_interval(
                denominator_sign < 0 ? -3 : 2, denominator_sign < 0 ? -2 : 3,
                denominator_sign < 0 ? far_open : near_open,
                denominator_sign < 0 ? near_open : far_open);
              const int sign = numerator_sign * denominator_sign;
              const auto expected = rational_ray(
                sign, mpq_class(sign, 3), numerator_finite_open || far_open,
                numerator_infinite_open);
              if (!extended_arithmetic_case(2, numerator, denominator,
                                            expected)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check sign-stable extended products and quotient endpoint
    attainment.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001717
*/
bool
ray_quotients_include_zero_and_infinity_independently() {
  for (int numerator_sign : {-1, 1}) {
    for (int denominator_sign : {-1, 1}) {
      for (bool numerator_finite_open : {false, true}) {
        for (bool numerator_infinite_open : {false, true}) {
          for (bool denominator_finite_open : {false, true}) {
            for (bool denominator_infinite_open : {false, true}) {
              const auto numerator =
                infinite_ray(numerator_sign, numerator_sign,
                             numerator_finite_open, numerator_infinite_open);
              const auto denominator = infinite_ray(
                denominator_sign, denominator_sign * 2,
                denominator_finite_open, denominator_infinite_open);
              const int sign = numerator_sign * denominator_sign;
              // Every finite value with this sign is attainable. Zero needs
              // an included denominator infinity; infinity needs an included
              // numerator infinity. The infinity/infinity pair is undefined.
              const auto expected = infinite_ray(
                sign, 0, denominator_infinite_open, numerator_infinite_open);
              if (!extended_arithmetic_case(2, numerator, denominator,
                                            expected)) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check extended ray differences against exact endpoint sets.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
opposite_ray_differences_preserve_endpoint_attainment() {
  for (int sign : {-1, 1}) {
    for (bool first_finite_open : {false, true}) {
      for (bool second_finite_open : {false, true}) {
        for (bool first_infinite_open : {false, true}) {
          for (bool second_infinite_open : {false, true}) {
            const auto first = infinite_ray(sign, sign, first_finite_open,
                                            first_infinite_open);
            const auto second = infinite_ray(
              -sign, -sign * 2, second_finite_open, second_infinite_open);
            const auto expected = infinite_ray(
              sign, sign * 3, first_finite_open || second_finite_open,
              first_infinite_open && second_infinite_open);
            if (!extended_arithmetic_case(0, first, second, expected)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check extended ray differences against exact endpoint sets.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001716
*/
bool
equal_sign_ray_differences_have_every_finite_value() {
  for (int sign : {-1, 1}) {
    for (bool first_finite_open : {false, true}) {
      for (bool second_finite_open : {false, true}) {
        for (bool first_infinite_open : {false, true}) {
          for (bool second_infinite_open : {false, true}) {
            const auto first = infinite_ray(sign, sign, first_finite_open,
                                            first_infinite_open);
            const auto second = infinite_ray(
              sign, sign * 2, second_finite_open, second_infinite_open);
            const auto expected = two_infinite_ends(
              sign < 0 ? first_infinite_open : second_infinite_open,
              sign < 0 ? second_infinite_open : first_infinite_open);
            if (!extended_arithmetic_case(0, first, second, expected)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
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
DO_TEST(positive_infinite_ray_sums_preserve_finite_endpoint_attainment);
DO_TEST(negative_infinite_ray_sums_preserve_finite_endpoint_attainment);
DO_TEST(positive_ray_pair_sums_include_infinity_if_either_input_does);
DO_TEST(negative_ray_pair_sums_include_infinity_if_either_input_does);
DO_TEST(opposite_infinite_rays_have_every_finite_sum);
DO_TEST(infinite_ray_sums_allow_either_input_to_own_the_result);
DO_TEST(positive_ray_products_track_finite_and_infinite_attainment);
DO_TEST(negative_ray_products_have_positive_exact_ranges);
DO_TEST(opposite_sign_ray_products_have_negative_exact_ranges);
DO_TEST(nonzero_bounded_factors_preserve_ray_infinity_inclusion);
DO_TEST(bounded_numerators_over_rays_attain_zero_only_at_infinity);
DO_TEST(ray_numerators_over_bounded_sets_preserve_infinity_inclusion);
DO_TEST(ray_quotients_include_zero_and_infinity_independently);
DO_TEST(opposite_ray_differences_preserve_endpoint_attainment);
DO_TEST(equal_sign_ray_differences_have_every_finite_value);
END_MAIN
