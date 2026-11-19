/* Test native floating conversions and delegated strict relations.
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
#include "floatingtestoracle.hh"

#include <cfenv>
#include <cmath>
#include <limits>
#include <utility>
#include <vector>

namespace {

/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205
   @verifies PPL-SPEC-000481
   @verifies PPL-SPEC-000482
   @verifies PPL-SPEC-000483
   @verifies PPL-SPEC-000484
   @verifies PPL-SPEC-000501
   @verifies PPL-SPEC-000505 */
using Rational = Checked_Number<mpq_class, Extended_Number_Policy>;

/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205
   @verifies PPL-SPEC-000481
   @verifies PPL-SPEC-000482
   @verifies PPL-SPEC-000483
   @verifies PPL-SPEC-000484
   @verifies PPL-SPEC-000501
   @verifies PPL-SPEC-000505 */
mpq_class
dyadic(int power) {
  mpq_class result(1);
  if (power >= 0) {
    result.get_num() <<= static_cast<unsigned>(power);
  } else {
    result.get_den() <<= static_cast<unsigned>(-power);
  }
  return result;
}

// Independent bit-at-a-time extraction: no PPL numeric conversion and no
// intermediate double, even when the source has a 113-bit significand.
/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205
   @verifies PPL-SPEC-000481
   @verifies PPL-SPEC-000482
   @verifies PPL-SPEC-000483
   @verifies PPL-SPEC-000484
   @verifies PPL-SPEC-000501
   @verifies PPL-SPEC-000505 */
template <typename T>
mpq_class
literal_native_value(T value) {
  if (value == T(0)) {
    return 0;
  }
  const bool negative = value < T(0);
  int exponent = 0;
  T fraction = std::frexp(negative ? -value : value, &exponent);
  mpz_class significand(0);
  const int precision = std::numeric_limits<T>::digits;
  for (int bit = 0; bit != precision; ++bit) {
    significand <<= 1;
    fraction *= T(2);
    if (fraction >= T(1)) {
      ++significand;
      fraction -= T(1);
    }
  }
  mpq_class exact(negative ? -significand : significand);
  exact *= dyadic(exponent - precision);
  return exact;
}

// Check the shared oracle against exact dyadics, without PPL conversion or
// another nextafter call supplying the expected boundary.
/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205
   @verifies PPL-SPEC-000481
   @verifies PPL-SPEC-000482
   @verifies PPL-SPEC-000483
   @verifies PPL-SPEC-000484
   @verifies PPL-SPEC-000501
   @verifies PPL-SPEC-000505 */
template <typename T>
bool
analytic_boundary_neighbors() {
  const T maximum = std::numeric_limits<T>::max();
  const T minimum = std::numeric_limits<T>::min();
  const T infinity = std::numeric_limits<T>::infinity();
  const int precision = std::numeric_limits<T>::digits;
  const int largest_exponent = std::numeric_limits<T>::max_exponent;
  const T positive = Floating_Test_Oracle::neighbor(maximum, infinity);
  const T negative = Floating_Test_Oracle::neighbor(-maximum, -infinity);
  if (!std::isinf(positive) || std::signbit(positive) ||
      !std::isinf(negative) || !std::signbit(negative)) {
    return false;
  }
  const mpq_class quantum = dyadic(largest_exponent - precision);
  const mpq_class previous = dyadic(largest_exponent) - 2 * quantum;
  if (literal_native_value(Floating_Test_Oracle::neighbor(maximum, T(0))) !=
        previous ||
      literal_native_value(Floating_Test_Oracle::neighbor(-maximum, T(0))) !=
        -previous) {
    return false;
  }
  if constexpr (std::numeric_limits<T>::has_denorm == std::denorm_present) {
    const int smallest_exponent = std::numeric_limits<T>::min_exponent;
    const mpq_class last_subnormal =
      dyadic(smallest_exponent - 1) - dyadic(smallest_exponent - precision);
    if (literal_native_value(Floating_Test_Oracle::neighbor(minimum, T(0))) !=
          last_subnormal ||
        literal_native_value(Floating_Test_Oracle::neighbor(
          -minimum, T(0))) != -last_subnormal) {
      return false;
    }
  }
  return literal_native_value(Floating_Test_Oracle::neighbor(T(1), T(2))) ==
           mpq_class(1) + dyadic(1 - precision) &&
         literal_native_value(Floating_Test_Oracle::neighbor(T(1), T(0))) ==
           mpq_class(1) - dyadic(-precision);
}

/*!
  \brief Check analytic boundary neighbors are rounding independent.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000505
*/
bool
analytic_boundary_neighbors_are_rounding_independent() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  bool ok = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      ok = false;
      break;
    }
#if PPL_SUPPORTED_FLOAT
    ok = analytic_boundary_neighbors<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
    ok = analytic_boundary_neighbors<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
    ok = analytic_boundary_neighbors<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
    ok = std::fegetround() == mode && ok;
  }
  return std::fesetenv(&saved) == 0 && ok;
#else  // !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&
       // !PPL_SUPPORTED_LONG_DOUBLE
  return true;
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
}

/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205 */
template <typename T>
struct Literal_Case {
  T value;
  mpq_class expected;
};

/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205 */
template <typename T>
void
append_signed(std::vector<Literal_Case<T>>& cases, T value,
              const mpq_class& expected) {
  cases.push_back({value, expected});
  cases.push_back({-value, -expected});
}

/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205 */
template <typename T>
std::vector<Literal_Case<T>>
conversion_cases(unsigned family) {
  const int precision = std::numeric_limits<T>::digits;
  std::vector<Literal_Case<T>> cases;
  if (family == 1) {
    append_signed(cases, T(0), mpq_class(0));
    for (int exponent : {-3, 0, 5}) {
      append_signed(cases, std::ldexp(T(1), exponent), dyadic(exponent));
    }
  } else if (family == 2 || family == 3) {
    const T significand = family == 2
                            ? Floating_Test_Oracle::neighbor(T(1), T(2))
                            : Floating_Test_Oracle::neighbor(T(2), T(1));
    const mpq_class literal =
      family == 2 ? mpq_class(mpq_class(1) + dyadic(1 - precision))
                  : mpq_class(mpq_class(2) - dyadic(1 - precision));
    for (int exponent : {-precision - 7, 0, precision + 7}) {
      append_signed(cases, std::ldexp(significand, exponent),
                    literal * dyadic(exponent));
    }
  } else if (family == 4) {
    const T minimum = std::numeric_limits<T>::min();
    const mpq_class literal_minimum =
      dyadic(std::numeric_limits<T>::min_exponent - 1);
    append_signed(cases, minimum, literal_minimum);
    if constexpr (std::numeric_limits<T>::has_denorm == std::denorm_present) {
      const mpq_class quantum =
        dyadic(std::numeric_limits<T>::min_exponent - precision);
      append_signed(cases, std::numeric_limits<T>::denorm_min(), quantum);
      append_signed(cases, Floating_Test_Oracle::neighbor(minimum, T(0)),
                    literal_minimum - quantum);
    }
  } else if (family == 5) {
    const int exponent = std::numeric_limits<T>::max_exponent;
    const mpq_class quantum = dyadic(exponent - precision);
    const mpq_class maximum = dyadic(exponent) - quantum;
    append_signed(cases, std::numeric_limits<T>::max(), maximum);
    append_signed(
      cases,
      Floating_Test_Oracle::neighbor(std::numeric_limits<T>::max(), T(0)),
      maximum - quantum);
  }
  return cases;
}

/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205 */
template <typename T>
bool
convert_literal_family(unsigned family) {
  bool ok = true;
  for (const Literal_Case<T>& c : conversion_cases<T>(family)) {
    const T original = c.value;
    const bool original_sign = std::signbit(original);
    if (!std::isfinite(original) ||
        literal_native_value(original) != c.expected) {
      return false;
    }
    const Rational constructed(original, ROUND_NOT_NEEDED);
    ok = constructed.raw_value() == c.expected && ok;
    for (Rounding_Dir direction :
         {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED}) {
      Rational result;
      const Result status = assign_r(result, c.value, direction);
      ok = status == V_EQ && result.raw_value() == c.expected &&
           c.value == original && std::signbit(c.value) == original_sign &&
           ok;
    }
  }
  return ok;
}

/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205 */
template <typename T>
bool
exact_rational_roundtrip() {
  bool ok = true;
  for (unsigned family = 1; family != 6; ++family) {
    for (const Literal_Case<T>& c : conversion_cases<T>(family)) {
      const Rational source(c.expected, ROUND_NOT_NEEDED);
      for (Rounding_Dir direction :
           {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED}) {
        Checked_Number<T, Extended_Number_Policy> restored;
        const Result status = assign_r(restored, source, direction);
        // Rational zero has no sign. Both native zero signs represent it.
        ok = status == V_EQ && std::isfinite(restored.raw_value()) &&
             literal_native_value(restored.raw_value()) == c.expected &&
             source.raw_value() == c.expected && ok;
      }
    }
  }
  return ok;
}

// An unspecified native rounding direction still has a defined result
// relation. When inexact status is available, a strict request can report
// inequality without knowing which of its two possible signs holds.
/* @verifies PPL-SPEC-000481
   @verifies PPL-SPEC-000482
   @verifies PPL-SPEC-000483
   @verifies PPL-SPEC-000484
   @verifies PPL-SPEC-000505 */
template <typename T>
bool
check_strict_binary(unsigned family, T x_value, T y_value,
                    unsigned exponent = 0) {
  volatile T x_runtime = x_value;
  volatile T y_runtime = y_value;
  const T x = x_runtime, y = y_runtime;
  const mpq_class exact_x = literal_native_value(x);
  const mpq_class exact_y = literal_native_value(y);
  mpq_class exact;
  if (family == 7) {
    exact = exact_x + exact_y;
  } else if (family == 8) {
    exact = exact_x - exact_y;
  } else if (family == 9) {
    exact = exact_x * exact_y;
  } else if (family == 10) {
    exact = exact_x / exact_y;
  } else {
    exact = exact_x * dyadic(-static_cast<int>(exponent));
  }
  Checked_Number<T, Extended_Number_Policy> result;
  const Rounding_Dir direction = ROUND_IGNORE | ROUND_STRICT_RELATION;
  const auto old_rounding = fpu_get_rounding_direction();
  Result status;
  if (family == 7) {
    status = add_assign_r(result, x, y, direction);
  } else if (family == 8) {
    status = sub_assign_r(result, x, y, direction);
  } else if (family == 9) {
    status = mul_assign_r(result, x, y, direction);
  } else if (family == 10) {
    status = div_assign_r(result, x, y, direction);
  } else {
    status = div_2exp_assign_r(result, x, exponent, direction);
  }
  const auto new_rounding = fpu_get_rounding_direction();
  const T computed = result.raw_value();
  if (!std::isfinite(computed) || old_rounding != new_rounding) {
    return false;
  }
  const mpq_class observed = literal_native_value(computed);
  const Result_Relation truth = exact < observed   ? VR_LT
                                : exact > observed ? VR_GT
                                                   : VR_EQ;
  if (result_class(status) != VC_NORMAL ||
      (result_relation(status) & truth) == 0) {
    return false;
  }
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
  if (truth == VR_EQ ? result_relation(status) != VR_EQ
                     : (result_relation(status) & VR_EQ) != 0) {
    return false;
  }
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
  if (truth != VR_EQ) {
    const T infinity = std::numeric_limits<T>::infinity();
    const mpq_class predecessor = literal_native_value(
      Floating_Test_Oracle::neighbor(computed, -infinity));
    const mpq_class successor = literal_native_value(
      Floating_Test_Oracle::neighbor(computed, infinity));
    if (!(predecessor < exact && exact < successor)) {
      return false;
    }
  }
  return x == x_value && y == y_value;
}

/* @verifies PPL-SPEC-000481
   @verifies PPL-SPEC-000482
   @verifies PPL-SPEC-000483
   @verifies PPL-SPEC-000484
   @verifies PPL-SPEC-000501
   @verifies PPL-SPEC-000505 */
template <typename T>
bool
delegated_strict_family(unsigned family) {
  if (family == 11) {
    for (T value : {T(0), T(1), T(2), T(4), T(9)}) {
      volatile T runtime = value;
      const T source = runtime;
      Checked_Number<T, Extended_Number_Policy> result;
      const auto old_rounding = fpu_get_rounding_direction();
      const Result status =
        sqrt_assign_r(result, source, ROUND_IGNORE | ROUND_STRICT_RELATION);
      const auto new_rounding = fpu_get_rounding_direction();
      const T computed = result.raw_value();
      if (!std::isfinite(computed) || computed < T(0) ||
          old_rounding != new_rounding) {
        return false;
      }
      const mpq_class exact_source = literal_native_value(source);
      const mpq_class observed = literal_native_value(computed);
      const mpq_class square = observed * observed;
      const Result_Relation truth = exact_source < square   ? VR_LT
                                    : exact_source > square ? VR_GT
                                                            : VR_EQ;
      if (result_class(status) != VC_NORMAL ||
          (result_relation(status) & truth) == 0) {
        return false;
      }
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
      if (truth == VR_EQ ? result_relation(status) != VR_EQ
                         : (result_relation(status) & VR_EQ) != 0) {
        return false;
      }
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
      if (truth != VR_EQ) {
        const T infinity = std::numeric_limits<T>::infinity();
        const mpq_class lo = literal_native_value(
          Floating_Test_Oracle::neighbor(computed, -infinity));
        const mpq_class hi = literal_native_value(
          Floating_Test_Oracle::neighbor(computed, infinity));
        if (!(lo * lo < exact_source && exact_source < hi * hi)) {
          return false;
        }
      }
      if (source != value) {
        return false;
      }
    }
    return true;
  }
  bool ok = true;
  const int precision = std::numeric_limits<T>::digits;
  for (int sign : {-1, 1}) {
    const T s = static_cast<T>(sign);
    if (family == 7 || family == 8) {
      const T half_ulp = std::ldexp(T(1), -precision);
      ok = check_strict_binary(family, s,
                               family == 7 ? s * half_ulp : -s * half_ulp) &&
           ok;
      ok = check_strict_binary(family, s * T(3), T(5)) && ok;
    } else if (family == 9) {
      const T neighbor = Floating_Test_Oracle::neighbor(T(1), T(2));
      ok = check_strict_binary(family, s * neighbor, neighbor) && ok;
      ok = check_strict_binary(family, s * T(3), T(5)) && ok;
    } else if (family == 10) {
      ok = check_strict_binary(family, s, T(3)) && ok;
      ok = check_strict_binary(family, s * T(6), T(3)) && ok;
    } else {
      if constexpr (std::numeric_limits<T>::has_denorm ==
                    std::denorm_present) {
        ok = check_strict_binary(
               family, s * std::numeric_limits<T>::denorm_min(), T(1), 1) &&
             ok;
      }
      ok = check_strict_binary(family, s * T(12), T(1), 2) && ok;
    }
  }
  return ok;
}

/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205
   @verifies PPL-SPEC-000481
   @verifies PPL-SPEC-000482
   @verifies PPL-SPEC-000483
   @verifies PPL-SPEC-000484
   @verifies PPL-SPEC-000501
   @verifies PPL-SPEC-000505 */
template <typename T>
bool
run_family(unsigned family) {
  return family <= 5   ? convert_literal_family<T>(family)
         : family == 6 ? exact_rational_roundtrip<T>()
                       : delegated_strict_family<T>(family);
}

/* @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205
   @verifies PPL-SPEC-000481
   @verifies PPL-SPEC-000482
   @verifies PPL-SPEC-000483
   @verifies PPL-SPEC-000484
   @verifies PPL-SPEC-000501
   @verifies PPL-SPEC-000505 */
bool
all_enabled_formats(unsigned family) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = run_family<float>(family) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = run_family<double>(family) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = run_family<long double>(family) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check native zero and power rationals.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
bool
native_zero_and_power_rationals() {
  return all_enabled_formats(1);
}

/*!
  \brief Check native sparse significand rationals.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
bool
native_sparse_significand_rationals() {
  return all_enabled_formats(2);
}

/*!
  \brief Check native dense significand rationals.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
bool
native_dense_significand_rationals() {
  return all_enabled_formats(3);
}

/*!
  \brief Check native small exponent rationals.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
bool
native_small_exponent_rationals() {
  return all_enabled_formats(4);
}

/*!
  \brief Check native large exponent rationals.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
bool
native_large_exponent_rationals() {
  return all_enabled_formats(5);
}

/*!
  \brief Check native exact rational roundtrips.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
bool
native_exact_rational_roundtrips() {
  return all_enabled_formats(6);
}

/*!
  \brief Check delegated strict addition.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000484
*/
bool
delegated_strict_addition() {
  return all_enabled_formats(7);
}

/*!
  \brief Check delegated strict subtraction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000484
*/
bool
delegated_strict_subtraction() {
  return all_enabled_formats(8);
}

/*!
  \brief Check delegated strict multiplication.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000484
*/
bool
delegated_strict_multiplication() {
  return all_enabled_formats(9);
}

/*!
  \brief Check delegated strict division.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
bool
delegated_strict_division() {
  return all_enabled_formats(10);
}

/*!
  \brief Check delegated strict square root.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000501
*/
bool
delegated_strict_square_root() {
  return all_enabled_formats(11);
}

/*!
  \brief Check delegated strict subnormal scaling.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000505
*/
bool
delegated_strict_subnormal_scaling() {
  return all_enabled_formats(12);
}

} // namespace

BEGIN_MAIN
DO_TEST(analytic_boundary_neighbors_are_rounding_independent);
DO_TEST(native_zero_and_power_rationals);
DO_TEST(native_sparse_significand_rationals);
DO_TEST(native_dense_significand_rationals);
DO_TEST(native_small_exponent_rationals);
DO_TEST(native_large_exponent_rationals);
DO_TEST(native_exact_rational_roundtrips);
DO_TEST(delegated_strict_addition);
DO_TEST(delegated_strict_subtraction);
DO_TEST(delegated_strict_multiplication);
DO_TEST(delegated_strict_division);
DO_TEST(delegated_strict_square_root);
DO_TEST(delegated_strict_subnormal_scaling);
END_MAIN
