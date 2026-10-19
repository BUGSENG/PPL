/* Test reachable checked arithmetic sign and fault boundaries.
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
#include <array>
#include <cfenv>
#include <cmath>
#include <limits>
#include <string>
#include <vector>

namespace {

// Use exact native extrema and subnormal spacing at format boundaries:
// some nextafter implementations mishandle them. Interior finite adjacency
// is checked independently with nextafter. Every input meets the primitives'
// documented non-NaN/infinity conditions.
#if (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE) || (PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && defined(FE_INEXACT))
class Environment_Guard {
  std::fenv_t saved;
  bool held;
public:
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {}
  ~Environment_Guard() { if (held) std::fesetenv(&saved); }
  bool valid() const { return held; }
};
#endif // (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE) || (PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && defined(FE_INEXACT))

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
template <typename T>
bool same_number_and_zero_sign(T left, T right) {
  return left == right && (left != 0 || std::signbit(left) == std::signbit(right));
}

template <typename T>
bool neighbor_cells(unsigned scenario) {
  Environment_Guard environment;
  if (!environment.valid()) return false;
  const T inf = std::numeric_limits<T>::infinity();
  const T tiny = std::numeric_limits<T>::denorm_min();
  const T least_normal = std::numeric_limits<T>::min();
  const T greatest = std::numeric_limits<T>::max();
  if (scenario < 4) {
    const bool successor = scenario >= 2;
    const bool negative = (scenario % 2) != 0;
    // Separate scalar calls avoid a miscompiled extreme-value initializer
    // table in GCC 12 on aarch64; every value and native type is still tested.
    const auto test_value = [=](T value) {
      if (negative) value = -value;
      T expected;
      if ((successor && value == greatest)
          || (!successor && value == -greatest))
        expected = successor ? inf : -inf;
      else if (tiny != 0 && (value == least_normal || value == -least_normal))
        expected = successor ? value + tiny : value - tiny;
      else
        expected = std::nextafter(value, successor ? inf : -inf);
      T actual = value;
      if (successor) Checked::succ_float(actual);
      else Checked::pred_float(actual);
      if (!same_number_and_zero_sign(actual, expected)
          || (successor ? actual <= value : actual >= value)) {
        nout << "neighbor scenario=" << scenario << " source=" << value
             << " expected=" << expected << " computed=" << actual << '\n';
        return false;
      }
      return true;
    };
    return test_value(tiny) && test_value(least_normal)
      && test_value(T(0.5)) && test_value(T(1))
      && test_value(T(2)) && test_value(greatest);
  }
  if (scenario == 4) {
    for (T zero : {T(0), std::copysign(T(0), T(-1))}) {
      T before = zero, after = zero;
      Checked::pred_float(before);
      Checked::succ_float(after);
      if (!same_number_and_zero_sign(before, std::nextafter(zero, -inf))
          || !same_number_and_zero_sign(after, std::nextafter(zero, inf))
          || before != -tiny || after != tiny)
        return false;
    }
    return true;
  }
  T before_positive_infinity = inf;
  T after_negative_infinity = -inf;
  Checked::pred_float(before_positive_infinity);
  Checked::succ_float(after_negative_infinity);
  return before_positive_infinity == greatest
    && after_negative_infinity == -greatest;
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

bool supported_neighbor_cells(unsigned scenario) {
#if !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  PPL_USED(scenario);
#endif // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = neighbor_cells<float>(scenario) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = neighbor_cells<double>(scenario) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = neighbor_cells<long double>(scenario) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

bool positive_finite_predecessors_match_native_neighbors() {
  return supported_neighbor_cells(0);
}
bool negative_finite_predecessors_match_native_neighbors() {
  return supported_neighbor_cells(1);
}
bool positive_finite_successors_match_native_neighbors() {
  return supported_neighbor_cells(2);
}
bool negative_finite_successors_match_native_neighbors() {
  return supported_neighbor_cells(3);
}
bool both_zero_signs_have_strict_adjacent_values() {
  return supported_neighbor_cells(4);
}
bool inward_infinity_neighbors_are_extreme_finite_values() {
  return supported_neighbor_cells(5);
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
template <typename T>
bool unordered_native_relations(bool compare) {
  Environment_Guard environment;
  if (!environment.valid()) return false;
  const T nan = std::numeric_limits<T>::quiet_NaN();
  if (!compare)
    return Checked::sgn_float<Extended_Number_Policy>(nan) == VR_EMPTY;
  for (T other : {T(-1), T(0), T(1), nan,
                  std::numeric_limits<T>::infinity(),
                  -std::numeric_limits<T>::infinity()}) {
    if (Checked::cmp_float<Extended_Number_Policy, Extended_Number_Policy>
          (nan, other) != VR_EMPTY
        || Checked::cmp_float<Extended_Number_Policy, Extended_Number_Policy>
          (other, nan) != VR_EMPTY)
      return false;
  }
  return true;
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

bool supported_unordered_relations(bool compare) {
#if !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  PPL_USED(compare);
#endif // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = unordered_native_relations<float>(compare) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = unordered_native_relations<double>(compare) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = unordered_native_relations<long double>(compare) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}
bool native_nan_sign_relation_is_empty() {
  return supported_unordered_relations(false);
}
bool native_nan_comparisons_are_unordered_in_both_positions() {
  return supported_unordered_relations(true);
}

template <typename T>
struct Zero_Checked_Policy : Check_Overflow_Policy<T> {
  static constexpr bool check_div_zero = true;
};

template <typename T>
bool signed_remainder_zero_cells(bool recover) {
  using Number = Checked_Number<T, Zero_Checked_Policy<T>>;
  for (int value : {-17, -1, 0, 1, 17}) {
    Number numerator, denominator, output;
    if (assign_r(numerator, T(value), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(denominator, T(0), ROUND_NOT_NEEDED) != V_EQ
        || assign_r(output, T(23), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    const Result fault = rem_assign_r(output, numerator, denominator, ROUND_IGNORE);
    if ((fault != V_MOD_ZERO && fault != (V_MOD_ZERO | V_UNREPRESENTABLE))
        || numerator.raw_value() != T(value) || denominator.raw_value() != T(0))
      return false;
    // A failed payload has no specified finite value. Reuse it only as the
    // destination of a subsequent valid operation, not as an input.
    if (recover) {
      if (assign_r(denominator, T(5), ROUND_NOT_NEEDED) != V_EQ)
        return false;
      const Result status = rem_assign_r(output, numerator, denominator, ROUND_UP);
      mpz_class exact(std::to_string(value));
      mpz_tdiv_r_ui(exact.get_mpz_t(), exact.get_mpz_t(), 5);
      if (status != V_EQ
          || mpz_class(std::to_string(output.raw_value())) != exact
          || numerator.raw_value() != T(value) || denominator.raw_value() != T(5))
        return false;
    }
  }
  return true;
}
bool signed_remainder_faults(bool recover) {
  return signed_remainder_zero_cells<signed char>(recover)
    && signed_remainder_zero_cells<short>(recover)
    && signed_remainder_zero_cells<int>(recover)
    && signed_remainder_zero_cells<long>(recover)
    && signed_remainder_zero_cells<long long>(recover);
}
bool signed_zero_remainders_report_the_modulus_cause() {
  return signed_remainder_faults(false);
}
bool signed_remainders_recover_after_zero_denominator() {
  return signed_remainder_faults(true);
}

bool nonfloating_inexact_helpers_leave_native_flags_untouched() {
  if (maybe_check_fpu_inexact<int>() != 0
      || maybe_check_fpu_inexact<mpz_class>() != 0
      || maybe_check_fpu_inexact<mpq_class>() != 0)
    return false;
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && defined(FE_INEXACT)
  Environment_Guard environment;
  if (!environment.valid() || std::feraiseexcept(FE_INEXACT) != 0)
    return false;
  const int expected = std::fetestexcept(FE_ALL_EXCEPT);
  maybe_reset_fpu_inexact<int>();
  maybe_reset_fpu_inexact<mpz_class>();
  maybe_reset_fpu_inexact<mpq_class>();
  return std::fetestexcept(FE_ALL_EXCEPT) == expected
    && maybe_check_fpu_inexact<int>() == 0
    && maybe_check_fpu_inexact<mpz_class>() == 0
    && maybe_check_fpu_inexact<mpq_class>() == 0;
#else // !(PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && defined(FE_INEXACT))
  maybe_reset_fpu_inexact<int>();
  maybe_reset_fpu_inexact<mpz_class>();
  maybe_reset_fpu_inexact<mpq_class>();
  return true;
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && defined(FE_INEXACT)
}

} // namespace

BEGIN_MAIN
  DO_TEST(positive_finite_predecessors_match_native_neighbors);
  DO_TEST(negative_finite_predecessors_match_native_neighbors);
  DO_TEST(positive_finite_successors_match_native_neighbors);
  DO_TEST(negative_finite_successors_match_native_neighbors);
  DO_TEST(both_zero_signs_have_strict_adjacent_values);
  DO_TEST(inward_infinity_neighbors_are_extreme_finite_values);
  DO_TEST(native_nan_sign_relation_is_empty);
  DO_TEST(native_nan_comparisons_are_unordered_in_both_positions);
  DO_TEST(signed_zero_remainders_report_the_modulus_cause);
  DO_TEST(signed_remainders_recover_after_zero_denominator);
  DO_TEST(nonfloating_inexact_helpers_leave_native_flags_untouched);
END_MAIN
