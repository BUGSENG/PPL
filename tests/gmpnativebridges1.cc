/* Test finite GMP and native checked-number bridges.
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
#include <array>
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

/*!
  \brief Transparent integer carrier for finite unary and rational conversion
    checks.
  @verifies PPL-SPEC-000511
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
*/
using Transparent_Integer =
  Checked_Number<mpz_class, Checked_Number_Transparent_Policy<mpz_class>>;
/*!
  \brief Unbounded-integer carrier for exact native integral assignment
    checks.
  @verifies PPL-SPEC-000261
*/
using Debug_Integer =
  Checked_Number<mpz_class, Debug_WRD_Extended_Number_Policy>;
/*!
  \brief Finite rational carrier for directed unbounded-integer conversion
    checks.
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
*/
using Extended_Rational = Checked_Number<mpq_class, Extended_Number_Policy>;

#if PPL_CAN_CONTROL_FPU &&                                                   \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
/*!
  \brief Unbounded-integer carrier for directed native floating conversion
    checks.
  @verifies PPL-SPEC-000264
*/
using Integer = Checked_Number<mpz_class, Check_Overflow_Policy<mpz_class>>;

/*!
  \brief Checks directed finite native floating assignment into unbounded
    integer storage against independent literal/GMP integer bounds.
  \param value Value supplied to this contract check.
  \param expected Independent expected value used for comparison.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000264
*/
bool
finite_integer(const Integer& value, const mpz_class& expected) {
  return value.raw_value() == expected && !is_not_a_number(value) &&
         !is_minus_infinity(value) && !is_plus_infinity(value);
}

/*!
  \brief Checks directed finite native floating assignment into unbounded
    integer storage against independent literal/GMP integer bounds.
  \tparam Native Supported native floating-point storage type.
  \param value Value supplied to this contract check.
  \param floor Independently calculated lower integral bound.
  \param ceiling Independently calculated upper integral bound.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000264
*/
template <typename Native>
bool
native_integer_cell(Native value, const mpz_class& floor,
                    const mpz_class& ceiling) {
  const Checked_Number<Native, Debug_WRD_Extended_Number_Policy> source(
    value, ROUND_NOT_NEEDED);
  Integer down;
  Integer up;
  const Result lower =
    assign_r(down, source, ROUND_DOWN | ROUND_STRICT_RELATION);
  const Result upper = assign_r(up, source, ROUND_UP | ROUND_STRICT_RELATION);
  return lower == (floor == ceiling ? V_EQ : V_GT) &&
         upper == (floor == ceiling ? V_EQ : V_LT) &&
         finite_integer(down, floor) && finite_integer(up, ceiling) &&
         source.raw_value() == value;
}

/*!
  \brief Checks directed finite native floating assignment into unbounded
    integer storage against independent literal/GMP integer bounds.
  \tparam Native Supported native floating-point storage type.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000264
*/
template <typename Native>
bool
native_integer_cells() {
  // Each numerator and denominator is a small exact native integer; division
  // by4 or8 is exact. No nonbinary or large integer-to-FP conversion occurs.
  const std::array<int, 6> numerators = {{7, -7, 15, -15, 1, -1}};
  const std::array<int, 6> denominators = {{4, 4, 8, 8, 2, 2}};
  const std::array<int, 6> floors = {{1, -2, 1, -2, 0, -1}};
  const std::array<int, 6> ceilings = {{2, -1, 2, -1, 1, 0}};
  for (std::size_t i = 0; i < numerators.size(); ++i) {
    const Native value = static_cast<Native>(numerators[i]) /
                         static_cast<Native>(denominators[i]);
    if (!native_integer_cell(value, mpz_class(floors[i]),
                             mpz_class(ceilings[i]))) {
      return false;
    }
  }
  // The successor of1 has a nonzero binary fraction in every configured
  // format, including binary128 where it exercises more than one64-bit word.
  // Its position strictly between1 and2 gives independent integer bounds.
  const Native successor =
    std::nextafter(static_cast<Native>(1), static_cast<Native>(2));
  if (!(successor > static_cast<Native>(1) &&
        successor < static_cast<Native>(2)) ||
      !native_integer_cell(successor, mpz_class(1), mpz_class(2)) ||
      !native_integer_cell(-successor, mpz_class(-2), mpz_class(-1))) {
    return false;
  }
  // 2^100 is finite/exact even for binary32, and exceeds every64-bit integer.
  //  GMP's independent shift oracle never narrows the native long double.
  const Native large = std::ldexp(static_cast<Native>(1), 100);
  mpz_class expected = 1;
  expected <<= 100;
  const mpz_class negative_expected = -expected;
  return native_integer_cell(static_cast<Native>(0), mpz_class(0),
                             mpz_class(0)) &&
         native_integer_cell(large, expected, expected) &&
         native_integer_cell(-large, negative_expected, negative_expected);
}

#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
/*!
  \brief || PPL_SUPPORTED_LONG_DOUBLE)
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000264
*/
bool
directed_native_dyadics_keep_integer_bounds_beyond_machine_width() {
  bool tested = false;
  bool ok = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  tested = true;
  ok = native_integer_cells<float>() && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  tested = true;
  ok = native_integer_cells<double>() && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  tested = true;
  ok = native_integer_cells<long double>() && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  if (!tested) {
    nout
      << "Native-to-GMP body requires a supported controllable FP format.\n";
  }
  return ok;
}

/*!
  \brief Checks exact finite signed integral assignment into GMP storage with
    an independent decimal-string oracle.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000261
*/
bool
signed_long_long_limits_convert_without_a_signed_negation_or_narrowing_oracle() {
  // Debug_WRD reserves the raw minimum/minimum+1/maximum for special
  // values. Wrapped inputs use its finite neighbors; raw extrema below
  // remain ordinary finite Transparent-policy source values.
  const std::array<long long, 7> values = {
    {0, 1, -1, 37, -37, std::numeric_limits<long long>::min() + 2,
     std::numeric_limits<long long>::max() - 1}};
  for (long long value : values) {
    Checked_Number<long long, Debug_WRD_Extended_Number_Policy> source;
    Debug_Integer actual;
    if (assign_r(source, value, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    // Standard signed decimal formatting plus GMP parsing is independent of
    // the checked integer conversion's native cast/import implementation.
    const mpz_class expected(std::to_string(value), 10);
    if (assign_r(actual, source, ROUND_NOT_NEEDED) != V_EQ ||
        actual.raw_value() != expected || source.raw_value() != value) {
      return false;
    }
  }
  const long long raw_minimum = std::numeric_limits<long long>::min();
  const long long raw_maximum = std::numeric_limits<long long>::max();
  Debug_Integer minimum;
  Debug_Integer maximum;
  return assign_r(minimum, raw_minimum, ROUND_NOT_NEEDED) == V_EQ &&
         assign_r(maximum, raw_maximum, ROUND_NOT_NEEDED) == V_EQ &&
         minimum.raw_value() == mpz_class(std::to_string(raw_minimum), 10) &&
         maximum.raw_value() == mpz_class(std::to_string(raw_maximum), 10);
}

/*!
  \brief Literal unsigned word-seam inputs for exact GMP bridge checks.
  @verifies PPL-SPEC-000261
  @verifies PPL-SPEC-000091
*/
struct Unsigned_GMP_Cell {
  unsigned long long value;
  const char* decimal;
};

/*!
  \brief Literal unsigned word-seam inputs for exact GMP bridge checks.
  @verifies PPL-SPEC-000261
  @verifies PPL-SPEC-000091
*/
const std::array<Unsigned_GMP_Cell, 9> unsigned_gmp_cells = {
  {{0ULL, "0"},
   {1ULL, "1"},
   {37ULL, "37"},
   {4294967295ULL, "4294967295"},
   {4294967296ULL, "4294967296"},
   {4294967297ULL, "4294967297"},
   {9223372036854775808ULL, "9223372036854775808"},
   {18446744073709551612ULL, "18446744073709551612"},
   {18446744073709551615ULL, "18446744073709551615"}}};

/*!
  \brief Checks exact large unsigned native values at GMP limb seams.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000261
*/
bool
unsigned_long_long_word_seams_assign_to_gmp_integers() {
  // Decimal parsing is independent of the native cast or GMP import under
  // test.  The 2^32 neighbors cross the native-long boundary on ILP32.
  const mpz_class seed = (mpz_class(1) << 130) + 17;
  for (const Unsigned_GMP_Cell& cell : unsigned_gmp_cells) {
    mpz_class actual(seed);
    const mpz_class expected(cell.decimal, 10);
    if (assign_r(actual, cell.value, ROUND_NOT_NEEDED) != V_EQ ||
        actual != expected) {
      nout << "unsigned-to-GMP integer: input=" << cell.decimal
           << ", actual=" << actual << '\n';
      return false;
    }
  }
  return true;
}

/*!
  \brief Checks exact assignment replaces both numerator and denominator of a
    previously fractional rational.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000091
*/
bool
unsigned_long_long_assignment_replaces_fractional_gmp_rationals() {
  for (const Unsigned_GMP_Cell& cell : unsigned_gmp_cells) {
    mpq_class actual(7, 11);
    const mpq_class expected(cell.decimal, 10);
    if (assign_r(actual, cell.value, ROUND_NOT_NEEDED) != V_EQ ||
        actual != expected || actual.get_den() != 1) {
      nout << "unsigned-to-GMP rational: input=" << cell.decimal
           << ", actual=" << actual << '\n';
      return false;
    }
  }
  return true;
}

/*!
  \brief Checks unsigned native destination policy endpoints, directed range
    outcomes and reuse against exact GMP values.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
gmp_integer_word_seams_fit_unsigned_policy_ranges() {
  using Finite = Checked_Number<unsigned long long,
                                Check_Overflow_Policy<unsigned long long>>;
  using Extended = Checked_Number<unsigned long long, Extended_Number_Policy>;
  const unsigned long long finite_extended_maximum =
    std::numeric_limits<unsigned long long>::max() - 3;
  for (const Unsigned_GMP_Cell& cell : unsigned_gmp_cells) {
    const mpz_class source(cell.decimal, 10);
    const mpz_class saved(source);
    for (const Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      Finite actual;
      if (assign_r(actual, 17ULL, ROUND_NOT_NEEDED) != V_EQ ||
          assign_r(actual, source, direction | ROUND_STRICT_RELATION) !=
            V_EQ ||
          actual.raw_value() != cell.value || source != saved) {
        return false;
      }
      // The extended unsigned policy reserves the largest three native
      // values. Its largest finite value must still convert exactly.
      if (cell.value <= finite_extended_maximum) {
        Extended extended(17ULL, ROUND_NOT_NEEDED);
        if (assign_r(extended, source, direction | ROUND_STRICT_RELATION) !=
              V_EQ ||
            extended.raw_value() != cell.value || is_not_a_number(extended) ||
            is_minus_infinity(extended) || is_plus_infinity(extended) ||
            source != saved) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Checks unsigned native destination policy endpoints, directed range
    outcomes and reuse against exact GMP values.
  \tparam Policy Numerical policy under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
template <typename Policy>
bool
unsigned_gmp_out_of_range_cells() {
  using Number = Checked_Number<unsigned long long, Policy>;
  const mpz_class above_native_maximum =
    mpz_class(std::to_string(std::numeric_limits<unsigned long long>::max()),
              10) +
    1;
  const std::array<mpz_class, 2> sources = {
    {mpz_class(-1), above_native_maximum}};
  const unsigned long long maximum =
    std::numeric_limits<unsigned long long>::max() -
    (Policy::has_infinity ? 3 : 0);
  for (const mpz_class& source : sources) {
    const bool positive = source > 0;
    const mpz_class saved(source);
    for (const Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      Number actual;
      if (assign_r(actual, 17ULL, ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      const Result result = assign_r(actual, source, direction);
      const bool finite =
        positive ? direction == ROUND_DOWN : direction == ROUND_UP;
      Result expected =
        finite ? (positive ? V_GT_SUP : V_LT_INF)
               : (positive ? V_LT_PLUS_INFINITY : V_GT_MINUS_INFINITY);
      if (!finite && !Policy::has_infinity) {
        expected = expected | V_UNREPRESENTABLE;
      }
      if (result != expected || source != saved) {
        return false;
      }
      if (finite) {
        if (actual.raw_value() != (positive ? maximum : 0ULL) ||
            is_not_a_number(actual) || is_minus_infinity(actual) ||
            is_plus_infinity(actual)) {
          return false;
        }
      } else if (Policy::has_infinity &&
                 !(positive ? is_plus_infinity(actual)
                            : is_minus_infinity(actual))) {
        return false;
      }
      // An unrepresentable result has no observable payload. Recover with
      // a successful assignment before inspecting or reusing the output.
      if (assign_r(actual, 37ULL, ROUND_NOT_NEEDED) != V_EQ ||
          actual.raw_value() != 37 || source != saved) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks unsigned native destination policy endpoints, directed range
    outcomes and reuse against exact GMP values.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
gmp_unsigned_out_of_range_policies_recover_after_directed_conversion() {
  // -1 is below both finite unsigned ranges; ULL_MAX+1 is above both.
  // Directed finite bounds and infinity availability determine each result.
  return unsigned_gmp_out_of_range_cells<
           Check_Overflow_Policy<unsigned long long>>() &&
         unsigned_gmp_out_of_range_cells<Extended_Number_Policy>();
}

/*!
  \brief Checks exact finite unbounded integer absolute values, self-aliasing
    and independent sources.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000511
*/
bool
finite_transparent_gmp_absolute_values_preserve_owned_sources() {
  const mpz_class huge(
    "231584178474632390847141970017375815706539969331281128078915168015826259279909",
    10);
  const std::array<mpz_class, 5> sources = {
    {mpz_class(0), mpz_class(37), mpz_class(-37), huge, mpz_class(-huge)}};
  const std::array<mpz_class, 5> expected = {
    {mpz_class(0), mpz_class(37), mpz_class(37), huge, huge}};
  Transparent_Integer actual;
  for (std::size_t i = 0; i < sources.size(); ++i) {
    const mpz_class saved(sources[i]);
    if (abs_assign_r(actual, sources[i], ROUND_NOT_NEEDED) != V_EQ ||
        actual.raw_value() != expected[i] || sources[i] != saved) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Checks finite rational-to-unbounded integral directed/delegated
    rounding without confusing finite extended policy storage with nonfinite
    input.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
*/
bool
finite_extended_rationals_round_into_unbounded_transparent_integers() {
  const std::array<int, 7> numerators = {{1, -1, 5, -5, 6, -6, 0}};
  const std::array<int, 7> floors = {{0, -1, 2, -3, 3, -3, 0}};
  const std::array<int, 7> ceilings = {{1, 0, 3, -2, 3, -3, 0}};
  for (std::size_t i = 0; i < numerators.size(); ++i) {
    mpq_class rational(numerators[i], 2);
    rational.canonicalize();
    const Extended_Rational source(rational, ROUND_NOT_NEEDED);
    Transparent_Integer down;
    Transparent_Integer up;
    const Result lower =
      assign_r(down, source, ROUND_DOWN | ROUND_STRICT_RELATION);
    const Result upper =
      assign_r(up, source, ROUND_UP | ROUND_STRICT_RELATION);
    if (lower != (floors[i] == ceilings[i] ? V_EQ : V_GT) ||
        upper != (floors[i] == ceilings[i] ? V_EQ : V_LT) ||
        down.raw_value() != floors[i] || up.raw_value() != ceilings[i] ||
        source.raw_value() != rational) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Checks exact raw GMP integer/rational output with ordinary
    signed/base stream formatting.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000529
*/
bool
raw_gmp_public_output_preserves_signed_decimal_and_base_formatting() {
  const mpz_class huge(
    "231584178474632390847141970017375815706539969331281128078915168015826259279909",
    10);
  const mpz_class negative = -huge;
  const mpz_class saved(negative);
  std::ostringstream decimal;
  if (
    Parma_Polyhedra_Library::output(decimal, negative, Numeric_Format(),
                                    ROUND_NOT_NEEDED) != V_EQ ||
    decimal.str() !=
      "-231584178474632390847141970017375815706539969331281128078915168015826259279909") {
    return false;
  }
  const mpz_class minus_forty_two(-42);
  std::ostringstream hexadecimal;
  hexadecimal << std::hex;
  std::ostringstream octal;
  octal << std::oct;
  return Parma_Polyhedra_Library::output(hexadecimal, minus_forty_two,
                                         Numeric_Format(),
                                         ROUND_NOT_NEEDED) == V_EQ &&
         hexadecimal.str() == "-2a" &&
         Parma_Polyhedra_Library::output(octal, minus_forty_two,
                                         Numeric_Format(),
                                         ROUND_NOT_NEEDED) == V_EQ &&
         octal.str() == "-52" && negative == saved && minus_forty_two == -42;
}

/*!
  \brief Global GMP swap overloads retain each complete exact value,
    including its denominator, while subsequent mutation and destruction
    remain independent.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001633
*/
bool
rational_swap_multilimb_values_and_independent_mutation() {
  mpz_class a = 1, b = 1;
  a <<= 257;
  ++a;
  b <<= 193;
  --b;
  const mpq_class first(a, 11), second(-b, 13);
  mpq_class left = first, right = second;
  ::swap(left, right);
  if (left != second || right != first) {
    return false;
  }
  left += mpq_class(3, 17);
  right -= mpq_class(5, 19);
  return left == second + mpq_class(3, 17) &&
         right == first - mpq_class(5, 19) && first.get_num() == a &&
         first.get_den() == 11 && second.get_num() == -b &&
         second.get_den() == 13;
}

/*!
  \brief Checks raw GMP swap exchanges complete independently owned values,
    including multilimb, zero, self-swap and donor destruction cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001633
*/
bool
rational_swap_zero_preserves_signed_fraction_components() {
  mpq_class zero = 0, negative(-23, 29);
  ::swap(zero, negative);
  if (zero.get_num() != -23 || zero.get_den() != 29 ||
      negative.get_num() != 0 || negative.get_den() != 1) {
    return false;
  }
  ::swap(zero, negative);
  return zero.get_num() == 0 && zero.get_den() == 1 &&
         negative.get_num() == -23 && negative.get_den() == 29;
}

/*!
  \brief Checks raw GMP swap exchanges complete independently owned values,
    including multilimb, zero, self-swap and donor destruction cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001633
*/
bool
rational_self_swap_retains_exact_value_and_can_be_reused() {
  for (const mpq_class& expected : {mpq_class(0), mpq_class(-31, 37)}) {
    mpq_class value = expected;
    ::swap(value, value);
    if (value != expected) {
      return false;
    }
    value += mpq_class(41, 43);
    if (value != expected + mpq_class(41, 43)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Checks raw GMP swap exchanges complete independently owned values,
    including multilimb, zero, self-swap and donor destruction cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001633
*/
bool
rational_swap_outlives_the_original_owner() {
  mpq_class survivor(-7, 19);
  mpz_class large = 1;
  large <<= 389;
  large += 3;
  const mpq_class expected(large, 17);
  {
    mpq_class donor = expected;
    ::swap(survivor, donor);
    if (donor != mpq_class(-7, 19)) {
      return false;
    }
    donor *= 53;
  }
  if (survivor != expected) {
    return false;
  }
  survivor /= 59;
  return survivor == expected / 59;
}

/*!
  \brief Checks raw GMP swap exchanges complete independently owned values,
    including multilimb, zero, self-swap and donor destruction cases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-001633
*/
bool
integer_swap_outlives_the_original_owner() {
  mpz_class expected = 1;
  expected <<= 521;
  expected += 7;
  mpz_class survivor = -11;
  {
    mpz_class donor = expected;
    ::swap(survivor, donor);
    if (donor != -11) {
      return false;
    }
    donor <<= 97;
  }
  if (survivor != expected) {
    return false;
  }
  survivor = -survivor;
  ::swap(survivor, survivor);
  return survivor == -expected;
}

/*!
  \brief Declining hardware-inexact observation must not weaken numeric
    enclosure.
  \tparam T Scalar or element type selected for this control.
  @verifies PPL-SPEC-000917
*/
template <typename T>
struct Deferred_Inexact_Bridge_Policy : Check_Overflow_Policy<T> {
  static constexpr bool check_fpu_inexact = false;
};

#if PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE)

/*!
  \brief Builds the exact independent rational model of a finite native
    binary value.
  \tparam T Scalar or element type selected for this control.
  \param value Value supplied to this contract check.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-000092
*/
template <typename T>
mpq_class
bridge_finite_native_value(T value) {
  // Both selected types are represented exactly by double. GMP's exact
  // native-to-rational conversion is independent of the reverse operation
  // whose directed enclosure is checked below.
  return mpq_class(static_cast<double>(value));
}

/*!
  \brief Checks that directed native results are the adjacent finite bounds
    of the exact GMP rational source, including subnormal/range cases.
  \tparam T Scalar or element type selected for this control.
  \param value Value supplied to this contract check.
  \param exact Independent exact mathematical result.
  \param direction Rounding request passed to the operation under test.
  \param result Result code returned by the operation under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
bridge_native_bounds_are_adjacent(T value, const mpq_class& exact,
                                  Rounding_Dir direction, Result result) {
  if (!std::isfinite(value) || result_class(result) != VC_NORMAL) {
    return false;
  }
  const mpq_class actual = bridge_finite_native_value(value);
  const Result_Relation truth = exact < actual   ? VR_LT
                                : exact > actual ? VR_GT
                                                 : VR_EQ;
  if ((result_relation(result) & truth) != truth ||
      (round_down(direction) && actual > exact) ||
      (round_up(direction) && actual < exact)) {
    return false;
  }
  if (actual != exact) {
    const T neighbor = std::nextafter(
      value, round_down(direction) ? std::numeric_limits<T>::infinity()
                                   : -std::numeric_limits<T>::infinity());
    if (!std::isfinite(neighbor) ||
        (round_down(direction) &&
         bridge_finite_native_value(neighbor) <= exact) ||
        (round_up(direction) &&
         bridge_finite_native_value(neighbor) >= exact)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Checks finite native floating-to-integral conversion against an
    exact rational model while inexact-bit observation is deferred.
  \tparam T Scalar or element type selected for this control.
  \tparam To Destination scalar storage type.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
template <typename T, typename To>
bool
bridge_deferred_native_to_integer() {
  if constexpr (std::numeric_limits<T>::radix != 2) {
    return true;
  }
  using Source = Checked_Number<T, Deferred_Inexact_Bridge_Policy<T>>;
  using Target = Checked_Number<To, Check_Overflow_Policy<To>>;
  for (int numerator : {7, -7, 1, -1, 8, -8}) {
    const T value = T(numerator) / T(4);
    mpq_class exact(numerator, 4);
    exact.canonicalize();
    Source source;
    source.raw_value() = value;
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      Target output;
      const auto saved = fpu_get_rounding_direction();
      const Result result =
        assign_r(output, source, direction | ROUND_STRICT_RELATION);
      mpz_class expected;
      if (round_down(direction)) {
        mpz_fdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                   exact.get_den().get_mpz_t());
      } else {
        mpz_cdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                   exact.get_den().get_mpz_t());
      }
      const long literal = expected.get_si();
      const Result_Relation truth = exact == literal  ? VR_EQ
                                    : exact > literal ? VR_GT
                                                      : VR_LT;
      if (fpu_get_rounding_direction() != saved ||
          result_class(result) != VC_NORMAL ||
          (result_relation(result) & truth) != truth ||
          output.raw_value() != static_cast<To>(literal) ||
          source.raw_value() != value) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks finite rational-to-native conversion bounds and deferred
    relation requests at supported precision/range seams.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
bridge_deferred_rational_to_native() {
  if constexpr (std::numeric_limits<T>::radix != 2) {
    return true;
  }
  using Target = Checked_Number<T, Deferred_Inexact_Bridge_Policy<T>>;
  mpz_class seam = 1;
  seam <<= std::numeric_limits<T>::digits;
  const std::array<mpq_class, 6> cases = {
    {mpq_class(1, 3), mpq_class(-7, 5), mpq_class(seam + 1),
     mpq_class(-seam - 1), mpq_class(seam + 1, 3), mpq_class(-seam - 1, 3)}};
  for (const mpq_class& input : cases) {
    mpq_class exact(input);
    exact.canonicalize();
    Extended_Rational source;
    source.raw_value() = exact;
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      Target output;
      const auto saved = fpu_get_rounding_direction();
      const Result result =
        assign_r(output, source, direction | ROUND_STRICT_RELATION);
      if (fpu_get_rounding_direction() != saved ||
          !bridge_native_bounds_are_adjacent(output.raw_value(), exact,
                                             direction, result) ||
          source.raw_value() != exact) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks multilimb exact integer-to-native conversion and adjacent
    directed finite bounds.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
template <typename T>
bool
bridge_deferred_integer_to_native() {
  if constexpr (std::numeric_limits<T>::radix != 2) {
    return true;
  }
  using Target = Checked_Number<T, Deferred_Inexact_Bridge_Policy<T>>;
  mpz_class seam = 1, wide = 1;
  seam <<= std::numeric_limits<T>::digits;
  wide <<= 2 * std::numeric_limits<T>::digits + 3;
  const std::array<mpz_class, 6> cases = {
    {seam - 1, seam + 1, -seam - 1, wide + 3, -wide - 3, wide}};
  for (const mpz_class& integer : cases) {
    Transparent_Integer source;
    source.raw_value() = integer;
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
      Target output;
      const auto saved = fpu_get_rounding_direction();
      const Result result =
        assign_r(output, source, direction | ROUND_STRICT_RELATION);
      if (fpu_get_rounding_direction() != saved ||
          !bridge_native_bounds_are_adjacent(
            output.raw_value(), mpq_class(integer), direction, result) ||
          source.raw_value() != integer) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks exact finite native dyadic conversion into an independently
    owned canonical rational.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000092
*/
template <typename T>
bool
bridge_deferred_native_to_owned_rational() {
  if constexpr (std::numeric_limits<T>::radix != 2) {
    return true;
  }
  using Source = Checked_Number<T, Deferred_Inexact_Bridge_Policy<T>>;
  std::vector<int> exponents = {0, -std::numeric_limits<T>::digits - 3,
                                std::numeric_limits<T>::digits + 3,
                                std::numeric_limits<T>::min_exponent - 1};
  if (std::numeric_limits<T>::denorm_min() != T(0)) {
    exponents.push_back(std::numeric_limits<T>::min_exponent -
                        std::numeric_limits<T>::digits);
  }
  for (int exponent : exponents) {
    for (int sign : {-1, 1}) {
      mpq_class expected(sign);
      if (exponent < 0) {
        expected.get_den() <<= static_cast<unsigned>(-exponent);
      } else {
        expected.get_num() <<= static_cast<unsigned>(exponent);
      }
      Extended_Rational output;
      {
        Source source;
        const T value = std::ldexp(T(sign), exponent);
        source.raw_value() = value;
        const auto saved = fpu_get_rounding_direction();
        if (assign_r(output, source, ROUND_NOT_NEEDED) != V_EQ ||
            fpu_get_rounding_direction() != saved ||
            source.raw_value() != value || output.raw_value() != expected) {
          return false;
        }
        source.raw_value() = T(0);
      }
      if (output.raw_value() != expected) {
        return false;
      }
      output.raw_value() += mpq_class(7, 11);
      if (output.raw_value() != expected + mpq_class(7, 11)) {
        return false;
      }
    }
  }
  return true;
}

#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE)

/* @verifies PPL-SPEC-000092
   @verifies PPL-SPEC-000201
   @verifies PPL-SPEC-000202
   @verifies PPL-SPEC-000203
   @verifies PPL-SPEC-000204
   @verifies PPL-SPEC-000205
   @verifies PPL-SPEC-000242
   @verifies PPL-SPEC-000244 */
bool
deferred_inexact_bridge_family(unsigned family) {
  (void)family;
  bool result = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  if (family == 0) {
    result = bridge_deferred_native_to_integer<float, signed char>() &&
             bridge_deferred_native_to_integer<float, int>() && result;
  } else if (family == 1) {
    result = bridge_deferred_rational_to_native<float>() && result;
  } else if (family == 2) {
    result = bridge_deferred_integer_to_native<float>() && result;
  } else {
    result = bridge_deferred_native_to_owned_rational<float>() && result;
  }
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  if (family == 0) {
    result = bridge_deferred_native_to_integer<double, signed char>() &&
             bridge_deferred_native_to_integer<double, int>() && result;
  } else if (family == 1) {
    result = bridge_deferred_rational_to_native<double>() && result;
  } else if (family == 2) {
    result = bridge_deferred_integer_to_native<double>() && result;
  } else {
    result = bridge_deferred_native_to_owned_rational<double>() && result;
  }
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  return result;
}

/*!
  \brief Checks finite native floating-to-integral conversion against an
    exact rational model while inexact-bit observation is deferred.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
deferred_inexact_native_integer_conversion_models() {
  return deferred_inexact_bridge_family(0);
}

/*!
  \brief Checks finite rational-to-native conversion bounds and deferred
    relation requests at supported precision/range seams.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
bool
deferred_inexact_rational_native_precision_bounds() {
  return deferred_inexact_bridge_family(1);
}

/*!
  \brief Checks multilimb exact integer-to-native conversion and adjacent
    directed finite bounds.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000201
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000204
  @verifies PPL-SPEC-000205
*/
bool
deferred_inexact_multilimb_integer_native_precision_bounds() {
  return deferred_inexact_bridge_family(2);
}

/*!
  \brief Checks exact finite native dyadic conversion into an independently
    owned canonical rational.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000092
*/
bool
deferred_inexact_native_dyadic_rational_ownership() {
  return deferred_inexact_bridge_family(3);
}

} // namespace

BEGIN_MAIN
DO_TEST(directed_native_dyadics_keep_integer_bounds_beyond_machine_width);
DO_TEST(
  signed_long_long_limits_convert_without_a_signed_negation_or_narrowing_oracle);
DO_TEST(unsigned_long_long_word_seams_assign_to_gmp_integers);
DO_TEST(unsigned_long_long_assignment_replaces_fractional_gmp_rationals);
DO_TEST(gmp_integer_word_seams_fit_unsigned_policy_ranges);
DO_TEST(gmp_unsigned_out_of_range_policies_recover_after_directed_conversion);
DO_TEST(finite_transparent_gmp_absolute_values_preserve_owned_sources);
DO_TEST(finite_extended_rationals_round_into_unbounded_transparent_integers);
DO_TEST(raw_gmp_public_output_preserves_signed_decimal_and_base_formatting);
DO_TEST(rational_swap_multilimb_values_and_independent_mutation);
DO_TEST(rational_swap_zero_preserves_signed_fraction_components);
DO_TEST(rational_self_swap_retains_exact_value_and_can_be_reused);
DO_TEST(rational_swap_outlives_the_original_owner);
DO_TEST(integer_swap_outlives_the_original_owner);
DO_TEST(deferred_inexact_native_integer_conversion_models);
DO_TEST(deferred_inexact_rational_native_precision_bounds);
DO_TEST(deferred_inexact_multilimb_integer_native_precision_bounds);
DO_TEST(deferred_inexact_native_dyadic_rational_ownership);
END_MAIN
