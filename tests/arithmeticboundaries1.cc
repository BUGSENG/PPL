/* Test checked native integer arithmetic boundaries.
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
#include <vector>
#include <type_traits>
#include <climits>
#include <array>
#include <limits>
#include <string>
#include <cfenv>
#include <cmath>

namespace {

/*!
  \brief Decodes the native value independently as GMP so
    arithmetic/accumulator comparisons cannot overflow their oracle.
  \tparam T Scalar or element type selected for this control.
  \param value Value supplied to this contract check.
  \return Exact unbounded integer reference value.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000842
*/
template <typename T>
mpz_class
exact_integer(T value) {
  // Decimal construction avoids platform-dependent GMP overload widths.
  return mpz_class(std::to_string(value));
}

/*!
  \brief Checks accumulated-product intermediate overflow and directed final
    range outcomes against exact GMP arithmetic.
  \tparam T Scalar or element type selected for this control.
  \param negative Select the negative range/overflow case.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
template <typename T>
bool
product_overflow(bool negative) {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const T limit =
    negative ? std::numeric_limits<T>::min() : std::numeric_limits<T>::max();
  const T x_value = static_cast<T>(limit / 2);
  const T y_value = 3;
  const T initial = static_cast<T>(negative ? -1 : 1);
  Number x, y;
  if (assign_r(x, x_value, ROUND_NOT_NEEDED) != V_EQ ||
      assign_r(y, y_value, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  const mpz_class exact =
    exact_integer(initial) + exact_integer(x_value) * exact_integer(y_value);
  const mpz_class minimum = exact_integer(std::numeric_limits<T>::min());
  const mpz_class maximum = exact_integer(std::numeric_limits<T>::max());
  if (negative ? exact >= minimum : exact <= maximum) {
    return false;
  }
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    Number result;
    if (assign_r(result, initial, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    const Result status = add_mul_assign_r(result, x, y, direction);
    const bool finite_saturation =
      negative ? direction == ROUND_UP : direction == ROUND_DOWN;
    if (finite_saturation) {
      const Result expected = negative ? V_LT_INF : V_GT_SUP;
      if (status != expected || result.raw_value() != limit) {
        return false;
      }
      const mpz_class bound = exact_integer(result.raw_value());
      if (negative ? exact >= bound : exact <= bound) {
        return false;
      }
    } else {
      // A finite-only integer has no outward representable result. Its
      // payload is unspecified and must not be read before restoration.
      const Result expected =
        (negative ? V_GT_MINUS_INFINITY : V_LT_PLUS_INFINITY) |
        V_UNREPRESENTABLE;
      if (status != expected) {
        return false;
      }
    }
    if (x.raw_value() != x_value || y.raw_value() != y_value ||
        assign_r(result, T(7), ROUND_NOT_NEEDED) != V_EQ ||
        add_mul_assign_r(result, T(2), T(3), ROUND_NOT_NEEDED) != V_EQ ||
        result.raw_value() != 13) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Checks accumulated-product intermediate overflow and directed final
    range outcomes against exact GMP arithmetic.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
template <typename T>
bool
positive_product_overflow() {
  return product_overflow<T>(false);
}

/*!
  \brief Checks accumulated-product intermediate overflow and directed final
    range outcomes against exact GMP arithmetic.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
template <typename T>
bool
negative_product_overflow() {
  return product_overflow<T>(true);
}

/*!
  \brief Checks accumulated-product intermediate overflow and directed final
    range outcomes against exact GMP arithmetic.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
signed_negative_accumulated_overflow() {
  return negative_product_overflow<signed char>() &&
         negative_product_overflow<short>() &&
         negative_product_overflow<int>() &&
         negative_product_overflow<long>() &&
         negative_product_overflow<long long>();
}

/*!
  \brief Checks accumulated-product intermediate overflow and directed final
    range outcomes against exact GMP arithmetic.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
signed_positive_accumulated_overflow() {
  return positive_product_overflow<signed char>() &&
         positive_product_overflow<short>() &&
         positive_product_overflow<int>() &&
         positive_product_overflow<long>() &&
         positive_product_overflow<long long>();
}

/*!
  \brief Checks accumulated-product intermediate overflow and directed final
    range outcomes against exact GMP arithmetic.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
unsigned_positive_accumulated_overflow() {
  return positive_product_overflow<unsigned char>() &&
         positive_product_overflow<unsigned short>() &&
         positive_product_overflow<unsigned int>() &&
         positive_product_overflow<unsigned long>() &&
         positive_product_overflow<unsigned long long>();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Checks delegated native narrowing with finite endpoint selection and
    recoverable destination state.
  \tparam To Destination scalar storage type.
  \tparam From Source scalar storage type.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename To, typename From>
bool
truncating_conversion() {
  using Number = Checked_Number<To, Check_Overflow_Policy<To>>;
  for (int numerator : {-251, -15, -1, 0, 1, 15, 251}) {
    if (!std::numeric_limits<To>::is_signed && numerator < 0) {
      continue;
    }
    // These dyadic values and the conversion are within every tested range.
    const From source = static_cast<From>(numerator) / From(8);
    const From snapshot = source;
    const mpz_class n(numerator), d(8);
    mpz_class expected;
    mpz_tdiv_q(expected.get_mpz_t(), n.get_mpz_t(), d.get_mpz_t());
    Number result;
    const Result status = assign_r(result, source, ROUND_IGNORE);
    if (status != V_LGE || exact_integer(result.raw_value()) != expected ||
        source != snapshot) {
      return false;
    }
    // The lazy relation may contain several possibilities; it must include
    // the true relation between the exact dyadic source and its truncation.
    mpq_class exact(n, d);
    exact.canonicalize();
    const Result_Relation truth = exact < expected   ? VR_LT
                                  : exact > expected ? VR_GT
                                                     : VR_EQ;
    if ((result_relation(status) & truth) == 0) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Checks delegated native narrowing with finite endpoint selection and
    recoverable destination state.
  \tparam From Source scalar storage type.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename From>
bool
signed_conversion_family() {
  return truncating_conversion<signed char, From>() &&
         truncating_conversion<short, From>() &&
         truncating_conversion<int, From>() &&
         truncating_conversion<long, From>() &&
         truncating_conversion<long long, From>();
}

/*!
  \brief Checks delegated native narrowing with finite endpoint selection and
    recoverable destination state.
  \tparam From Source scalar storage type.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
template <typename From>
bool
unsigned_conversion_family() {
  return truncating_conversion<unsigned char, From>() &&
         truncating_conversion<unsigned short, From>() &&
         truncating_conversion<unsigned int, From>() &&
         truncating_conversion<unsigned long, From>() &&
         truncating_conversion<unsigned long long, From>();
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
signed_truncating_native_conversion() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = signed_conversion_family<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = signed_conversion_family<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = signed_conversion_family<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Checks delegated native narrowing with finite endpoint selection and
    recoverable destination state.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000165
*/
bool
unsigned_truncating_native_conversion() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = unsigned_conversion_family<float>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = unsigned_conversion_family<double>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = unsigned_conversion_family<long double>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Checks native unsigned dyadic residues at storage-width and
    full-mask boundaries.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
template <typename T>
bool
unsigned_modulus_identity() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned width = std::numeric_limits<T>::digits;
  for (T value : {T(0), T(1), T(std::numeric_limits<T>::max() / 2),
                  std::numeric_limits<T>::max()}) {
    Number source;
    if (assign_r(source, value, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    const mpz_class exact = exact_integer(value);
    for (unsigned exponent : {width, width + 1, width + 7}) {
      mpz_class modulus(1), expected;
      modulus <<= exponent;
      mpz_mod(expected.get_mpz_t(), exact.get_mpz_t(), modulus.get_mpz_t());
      Number result;
      if (umod_2exp_assign_r(result, source, exponent, ROUND_NOT_NEEDED) !=
            V_EQ ||
          exact_integer(result.raw_value()) != expected ||
          source.raw_value() != value) {
        return false;
      }
      Number in_place(source);
      if (umod_2exp_assign_r(in_place, in_place, exponent,
                             ROUND_NOT_NEEDED) != V_EQ ||
          exact_integer(in_place.raw_value()) != expected) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks native unsigned dyadic residues at storage-width and
    full-mask boundaries.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000839
*/
bool
unsigned_full_width_modulus() {
  return unsigned_modulus_identity<unsigned char>() &&
         unsigned_modulus_identity<unsigned short>() &&
         unsigned_modulus_identity<unsigned int>() &&
         unsigned_modulus_identity<unsigned long>() &&
         unsigned_modulus_identity<unsigned long long>();
}

/*!
  \brief The raw native interface uses the production transparent policy. All
    literals and results below fit even the smallest supported native
    integer; unchecked arithmetic is never asked to overflow or divide by
    zero.
  \tparam Raw Native integer storage type under test.
  \tparam Operation Callable operation whose value/status is compared.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
template <typename Raw, unsigned Operation>
bool
transparent_binary_native_cells() {
  const int lower = std::numeric_limits<Raw>::is_signed ? -5 : 0;
  for (int x = lower; x <= 10; ++x) {
    for (int y = lower; y <= 10; ++y) {
      if (Operation == 1 && !std::numeric_limits<Raw>::is_signed && x < y) {
        continue;
      }
      const int exact = Operation == 0   ? x + y
                        : Operation == 1 ? x - y
                                         : x * y;
      for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        for (unsigned alias = 0; alias != 3; ++alias) {
          Raw left = static_cast<Raw>(x), right = static_cast<Raw>(y);
          Raw separate = Raw(17);
          Raw& output = alias == 1 ? left : alias == 2 ? right : separate;
          const Result status =
            Operation == 0   ? add_assign_r(output, left, right, direction)
            : Operation == 1 ? sub_assign_r(output, left, right, direction)
                             : mul_assign_r(output, left, right, direction);
          if (status != V_EQ || exact_integer(output) != exact ||
              (alias != 1 && exact_integer(left) != x) ||
              (alias != 2 && exact_integer(right) != y)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Checks admitted representable native arithmetic with transparent
    policies and exact source/alias identities.
  \tparam Operation Callable operation whose value/status is compared.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
template <unsigned Operation>
bool
transparent_signed_binary_family() {
  return transparent_binary_native_cells<signed char, Operation>() &&
         transparent_binary_native_cells<short, Operation>() &&
         transparent_binary_native_cells<int, Operation>() &&
         transparent_binary_native_cells<long, Operation>() &&
         transparent_binary_native_cells<long long, Operation>();
}

/*!
  \brief Checks admitted representable native arithmetic with transparent
    policies and exact source/alias identities.
  \tparam Operation Callable operation whose value/status is compared.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
template <unsigned Operation>
bool
transparent_unsigned_binary_family() {
  return transparent_binary_native_cells<unsigned char, Operation>() &&
         transparent_binary_native_cells<unsigned short, Operation>() &&
         transparent_binary_native_cells<unsigned int, Operation>() &&
         transparent_binary_native_cells<unsigned long, Operation>() &&
         transparent_binary_native_cells<unsigned long long, Operation>();
}

/*!
  \brief Checks admitted representable native arithmetic with transparent
    policies and exact source/alias identities.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
bool
transparent_signed_addition_preserves_alias_and_source_contracts() {
  return transparent_signed_binary_family<0>();
}

/*!
  \brief Checks admitted representable native arithmetic with transparent
    policies and exact source/alias identities.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
bool
transparent_signed_subtraction_preserves_alias_and_source_contracts() {
  return transparent_signed_binary_family<1>();
}

/*!
  \brief Checks admitted representable native arithmetic with transparent
    policies and exact source/alias identities.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
bool
transparent_signed_multiplication_preserves_alias_and_source_contracts() {
  return transparent_signed_binary_family<2>();
}

/*!
  \brief Checks admitted representable native arithmetic with transparent
    policies and exact source/alias identities.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
bool
transparent_unsigned_addition_preserves_alias_and_source_contracts() {
  return transparent_unsigned_binary_family<0>();
}

/*!
  \brief Checks admitted representable native arithmetic with transparent
    policies and exact source/alias identities.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
bool
transparent_unsigned_subtraction_preserves_alias_and_source_contracts() {
  return transparent_unsigned_binary_family<1>();
}

/*!
  \brief Checks admitted representable native arithmetic with transparent
    policies and exact source/alias identities.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000831
*/
bool
transparent_unsigned_multiplication_preserves_alias_and_source_contracts() {
  return transparent_unsigned_binary_family<2>();
}

/*!
  \brief Checks representable transparent native negation/absolute value and
    source aliasing.
  \tparam Raw Native integer storage type under test.
  \tparam Absolute Whether to exercise absolute value rather than negation.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000836
*/
template <typename Raw, bool Absolute>
bool
transparent_unary_native_cells() {
  for (int x = -17; x <= 17; ++x) {
    const int exact = Absolute && x >= 0 ? x : -x;
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      const Raw source = static_cast<Raw>(x);
      Raw output = Raw(19), alias = source;
      const Result status = Absolute
                              ? abs_assign_r(output, source, direction)
                              : neg_assign_r(output, source, direction);
      const Result in_place = Absolute
                                ? abs_assign_r(alias, alias, direction)
                                : neg_assign_r(alias, alias, direction);
      if (status != V_EQ || in_place != V_EQ ||
          exact_integer(output) != exact || exact_integer(alias) != exact ||
          exact_integer(source) != x) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks representable transparent native negation/absolute value and
    source aliasing.
  \tparam Absolute Whether to exercise absolute value rather than negation.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000836
*/
template <bool Absolute>
bool
transparent_signed_unary_family() {
  return transparent_unary_native_cells<signed char, Absolute>() &&
         transparent_unary_native_cells<short, Absolute>() &&
         transparent_unary_native_cells<int, Absolute>() &&
         transparent_unary_native_cells<long, Absolute>() &&
         transparent_unary_native_cells<long long, Absolute>();
}

/*!
  \brief Checks representable transparent native negation/absolute value and
    source aliasing.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000836
*/
bool
transparent_signed_negation_preserves_exact_values_and_aliases() {
  return transparent_signed_unary_family<false>();
}

/*!
  \brief Checks representable transparent native negation/absolute value and
    source aliasing.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000836
*/
bool
transparent_signed_absolute_value_preserves_exact_values_and_aliases() {
  return transparent_signed_unary_family<true>();
}

/*!
  \brief Checks nonzero-divisor truncated native quotient/remainder literal
    identities with transparent policies.
  \tparam Raw Native integer storage type under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
*/
template <typename Raw>
bool
transparent_quotient_remainder_native_cells() {
  const int lower = std::numeric_limits<Raw>::is_signed ? -10 : 0;
  for (int x = lower; x <= 10; ++x) {
    for (int y = lower; y <= 10; ++y) {
      if (y == 0) {
        continue;
      }
      // C++ integer quotient truncates toward zero and the remainder has
      // the numerator's sign. The bounded int oracle cannot overflow.
      const int quotient = x / y, remainder = x % y;
      for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        for (unsigned alias = 0; alias != 3; ++alias) {
          Raw left = static_cast<Raw>(x), right = static_cast<Raw>(y);
          Raw separate = Raw(19);
          Raw& output = alias == 1 ? left : alias == 2 ? right : separate;
          if (idiv_assign_r(output, left, right, direction) != V_EQ ||
              exact_integer(output) != quotient ||
              (alias != 1 && exact_integer(left) != x) ||
              (alias != 2 && exact_integer(right) != y)) {
            return false;
          }
          left = static_cast<Raw>(x);
          right = static_cast<Raw>(y);
          if (rem_assign_r(output, left, right, direction) != V_EQ ||
              exact_integer(output) != remainder ||
              (alias != 1 && exact_integer(left) != x) ||
              (alias != 2 && exact_integer(right) != y)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Checks nonzero-divisor truncated native quotient/remainder literal
    identities with transparent policies.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
*/
bool
transparent_signed_quotients_and_remainders_preserve_literal_identities() {
  return transparent_quotient_remainder_native_cells<signed char>() &&
         transparent_quotient_remainder_native_cells<short>() &&
         transparent_quotient_remainder_native_cells<int>() &&
         transparent_quotient_remainder_native_cells<long>() &&
         transparent_quotient_remainder_native_cells<long long>();
}

/*!
  \brief Checks nonzero-divisor truncated native quotient/remainder literal
    identities with transparent policies.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000833
*/
bool
transparent_unsigned_quotients_and_remainders_preserve_literal_identities() {
  return transparent_quotient_remainder_native_cells<unsigned char>() &&
         transparent_quotient_remainder_native_cells<unsigned short>() &&
         transparent_quotient_remainder_native_cells<unsigned int>() &&
         transparent_quotient_remainder_native_cells<unsigned long>() &&
         transparent_quotient_remainder_native_cells<unsigned long long>();
}

} // namespace

namespace {

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \tparam Number Numerical type whose native/reference results are compared.
  \param result Result code returned by the operation under test.
  \param status Result/status value observed after the operation under test.
  \param exact Independent exact mathematical result.
  \param minimum Lower finite endpoint admitted by the selected policy.
  \param maximum Upper finite endpoint admitted by the selected policy.
  \param direction Rounding request passed to the operation under test.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
template <typename Number>
bool
gmp_integer_conversion_observation(const Number& result, Result status,
                                   const mpz_class& exact,
                                   const mpz_class& minimum,
                                   const mpz_class& maximum,
                                   Rounding_Dir direction) {
  if (exact >= minimum && exact <= maximum) {
    return status == V_EQ && result_class(result.classify()) == VC_NORMAL &&
           exact_integer(result.raw_value()) == exact;
  }
  const bool negative = exact < minimum;
  const bool inward = negative ? round_up(direction) : round_down(direction);
  if (inward) {
    return status == (negative ? V_LT_INF : V_GT_SUP) &&
           result_class(result.classify()) == VC_NORMAL &&
           exact_integer(result.raw_value()) ==
             (negative ? minimum : maximum);
  }
  const Result infinity = negative ? V_GT_MINUS_INFINITY : V_LT_PLUS_INFINITY;
  if constexpr (std::numeric_limits<Number>::has_infinity) {
    return status == infinity && infinity_sign(result) == (negative ? -1 : 1);
  } else {
    // An unrepresentable payload is not inspected before restoration.
    return status == (infinity | V_UNREPRESENTABLE);
  }
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \tparam T Scalar or element type selected for this control.
  \tparam Extended Whether the selected policy admits reserved special
    values.
  \tparam Extended_Source Whether the source policy admits reserved special
    values.
  \param family Scalar/operation family selected by this test driver.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
template <typename T, bool Extended, bool Extended_Source>
bool
gmp_integer_conversion_cells(unsigned family) {
  using Policy = typename std::conditional<Extended, Extended_Number_Policy,
                                           Check_Overflow_Policy<T>>::type;
  using Number = Checked_Number<T, Policy>;
  using Source = Checked_Number<mpz_class, Extended_Number_Policy>;
  const mpz_class minimum =
    exact_integer(std::numeric_limits<Number>::min().raw_value());
  const mpz_class maximum =
    exact_integer(std::numeric_limits<Number>::max().raw_value());
  std::vector<mpz_class> inputs;
  if (family == 0) {
    inputs = {mpz_class(0), mpz_class(1), mpz_class(17), minimum,
              minimum + 1,  maximum - 1,  maximum};
    // Neighboring limb powers exercise fitting and multi-limb source storage.
    for (unsigned exponent : {1U, unsigned(sizeof(mp_limb_t) * CHAR_BIT),
                              unsigned(std::numeric_limits<T>::digits)}) {
      const mpz_class power = mpz_class(1) << exponent;
      for (const mpz_class& value :
           {mpz_class(power - 1), power, mpz_class(power + 1)}) {
        if (value >= minimum && value <= maximum) {
          inputs.push_back(value);
        }
        if (-value >= minimum && -value <= maximum) {
          inputs.push_back(-value);
        }
      }
    }
  } else if (family == 1) {
    inputs = {minimum - 1, minimum - 2,
              minimum -
                (mpz_class(1) << (std::numeric_limits<T>::digits + 1))};
  } else {
    inputs = {maximum + 1, maximum + 2, maximum + 3,
              maximum +
                (mpz_class(1) << (std::numeric_limits<T>::digits + 1))};
  }
  for (const mpz_class& input : inputs) {
    Source checked_source;
    if (assign_r(checked_source, input, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    const mpz_class saved(input);
    for (Rounding_Dir direction : {ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION}) {
      Number result;
      if (assign_r(result, T(7), ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      const Result status = Extended_Source
                              ? assign_r(result, checked_source, direction)
                              : assign_r(result, input, direction);
      if (!gmp_integer_conversion_observation(result, status, input, minimum,
                                              maximum, direction) ||
          input != saved || checked_source.raw_value() != saved ||
          result_class(checked_source.classify()) != VC_NORMAL) {
        return false;
      }
      // Restore before using any result that may have been unrepresentable.
      if (assign_r(result, T(5), ROUND_NOT_NEEDED) != V_EQ ||
          add_assign_r(result, result, T(2), ROUND_NOT_NEEDED) != V_EQ ||
          result.raw_value() != T(7)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \tparam Extended Whether the selected policy admits reserved special
    values.
  \tparam Source Source type used by this conversion control.
  \tparam Family Native scalar family instantiated by this driver.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
template <bool Extended, bool Source, unsigned Family>
bool
signed_gmp_integer_conversion_family() {
  return gmp_integer_conversion_cells<signed char, Extended, Source>(
           Family) &&
         gmp_integer_conversion_cells<short, Extended, Source>(Family) &&
         gmp_integer_conversion_cells<int, Extended, Source>(Family) &&
         gmp_integer_conversion_cells<long, Extended, Source>(Family) &&
         gmp_integer_conversion_cells<long long, Extended, Source>(Family);
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \tparam Extended Whether the selected policy admits reserved special
    values.
  \tparam Source Source type used by this conversion control.
  \tparam Family Native scalar family instantiated by this driver.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
template <bool Extended, bool Source, unsigned Family>
bool
unsigned_gmp_integer_conversion_family() {
  return gmp_integer_conversion_cells<unsigned char, Extended, Source>(
           Family) &&
         gmp_integer_conversion_cells<unsigned short, Extended, Source>(
           Family) &&
         gmp_integer_conversion_cells<unsigned int, Extended, Source>(
           Family) &&
         gmp_integer_conversion_cells<unsigned long, Extended, Source>(
           Family) &&
         gmp_integer_conversion_cells<unsigned long long, Extended, Source>(
           Family);
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
signed_gmp_sources_preserve_finite_native_endpoints_and_limb_seams() {
  return signed_gmp_integer_conversion_family<false, false, 0>() &&
         signed_gmp_integer_conversion_family<false, true, 0>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
unsigned_gmp_sources_preserve_finite_native_endpoints_and_limb_seams() {
  return unsigned_gmp_integer_conversion_family<false, false, 0>() &&
         unsigned_gmp_integer_conversion_family<false, true, 0>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
signed_gmp_sources_respect_extended_destination_finite_endpoints() {
  return signed_gmp_integer_conversion_family<true, false, 0>() &&
         signed_gmp_integer_conversion_family<true, true, 0>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
unsigned_gmp_sources_respect_extended_destination_finite_endpoints() {
  return unsigned_gmp_integer_conversion_family<true, false, 0>() &&
         unsigned_gmp_integer_conversion_family<true, true, 0>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
negative_gmp_overflow_has_directed_finite_signed_bounds_and_recovery() {
  return signed_gmp_integer_conversion_family<false, false, 1>() &&
         signed_gmp_integer_conversion_family<false, true, 1>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
positive_gmp_overflow_has_directed_finite_signed_bounds_and_recovery() {
  return signed_gmp_integer_conversion_family<false, false, 2>() &&
         signed_gmp_integer_conversion_family<false, true, 2>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
negative_gmp_overflow_has_directed_finite_unsigned_bounds_and_recovery() {
  return unsigned_gmp_integer_conversion_family<false, false, 1>() &&
         unsigned_gmp_integer_conversion_family<false, true, 1>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
positive_gmp_overflow_has_directed_finite_unsigned_bounds_and_recovery() {
  return unsigned_gmp_integer_conversion_family<false, false, 2>() &&
         unsigned_gmp_integer_conversion_family<false, true, 2>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
negative_gmp_overflow_selects_extended_signed_bounds_or_infinity() {
  return signed_gmp_integer_conversion_family<true, false, 1>() &&
         signed_gmp_integer_conversion_family<true, true, 1>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
positive_gmp_overflow_selects_extended_signed_bounds_or_infinity() {
  return signed_gmp_integer_conversion_family<true, false, 2>() &&
         signed_gmp_integer_conversion_family<true, true, 2>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
negative_gmp_overflow_selects_extended_unsigned_bounds_or_infinity() {
  return unsigned_gmp_integer_conversion_family<true, false, 1>() &&
         unsigned_gmp_integer_conversion_family<true, true, 1>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
positive_gmp_overflow_selects_extended_unsigned_bounds_or_infinity() {
  return unsigned_gmp_integer_conversion_family<true, false, 2>() &&
         unsigned_gmp_integer_conversion_family<true, true, 2>();
}

/*!
  \brief Checks exact unbounded-to-native integral values, finite policy
    endpoints and directed out-of-range outcomes with subsequent reuse.
  \tparam T Scalar or element type selected for this control.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
template <typename T>
bool
transparent_unsigned_gmp_endpoints() {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  using Source = Checked_Number<mpz_class, Extended_Number_Policy>;
  const mpz_class maximum = exact_integer(std::numeric_limits<T>::max());
  for (const mpz_class& input : {mpz_class(0), mpz_class(1), mpz_class(17),
                                 mpz_class(maximum - 1), maximum}) {
    Source checked_source;
    if (assign_r(checked_source, input, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    for (bool wrapped : {false, true}) {
      for (Rounding_Dir direction : {ROUND_DOWN | ROUND_STRICT_RELATION,
                                     ROUND_UP | ROUND_STRICT_RELATION}) {
        Number result;
        const Result status = wrapped
                                ? assign_r(result, checked_source, direction)
                                : assign_r(result, input, direction);
        if (status != V_EQ || exact_integer(result.raw_value()) != input ||
            checked_source.raw_value() != input ||
            assign_r(result, T(7), ROUND_NOT_NEEDED) != V_EQ ||
            result.raw_value() != T(7)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check unbounded-to-native assignment at all unsigned endpoints.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000165
*/
bool
transparent_unsigned_gmp_sources_preserve_every_native_endpoint() {
  return transparent_unsigned_gmp_endpoints<unsigned char>() &&
         transparent_unsigned_gmp_endpoints<unsigned short>() &&
         transparent_unsigned_gmp_endpoints<unsigned int>() &&
         transparent_unsigned_gmp_endpoints<unsigned long>() &&
         transparent_unsigned_gmp_endpoints<unsigned long long>();
}

} // namespace

namespace {

/*!
  \brief Checks admitted transparent native accumulated products using
    independent literal/GMP results and both accumulator aliases.
  \tparam T Scalar or element type selected for this control.
  \param subtract Select subtraction rather than addition.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
template <typename T>
bool
transparent_fused_cells(bool subtract) {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  const mpz_class minimum = exact_integer(std::numeric_limits<T>::min());
  const mpz_class maximum = exact_integer(std::numeric_limits<T>::max());
  const bool signed_type = std::numeric_limits<T>::is_signed;
  const std::array<int, 3> initial_values = signed_type
                                              ? std::array<int, 3>{{-2, 0, 2}}
                                              : std::array<int, 3>{{0, 2, 7}};
  const int lower = signed_type ? -3 : 0;
  for (int initial : initial_values) {
    for (int a = lower; a <= 3; ++a) {
      for (int b = lower; b <= 3; ++b) {
        const mpz_class product(a * b);
        for (unsigned alias = 0; alias != 3; ++alias) {
          const int start = alias == 1 ? a : alias == 2 ? b : initial;
          const mpz_class exact =
            mpz_class(start) + (subtract ? -product : product);
          // Both the product and final accumulator must fit. In particular,
          // no unsigned subtraction is asked to cross below zero.
          if (product < minimum || product > maximum || exact < minimum ||
              exact > maximum) {
            continue;
          }
          for (Rounding_Dir direction :
               {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
            Number x, y, separate;
            if (assign_r(x, T(a), ROUND_NOT_NEEDED) != V_EQ ||
                assign_r(y, T(b), ROUND_NOT_NEEDED) != V_EQ ||
                assign_r(separate, T(initial), ROUND_NOT_NEEDED) != V_EQ) {
              return false;
            }
            Number& output = alias == 1 ? x : alias == 2 ? y : separate;
            const Result status =
              subtract ? sub_mul_assign_r(output, x, y, direction)
                       : add_mul_assign_r(output, x, y, direction);
            if (status != V_EQ ||
                exact_integer(output.raw_value()) != exact ||
                (alias != 1 && x.raw_value() != T(a)) ||
                (alias != 2 && y.raw_value() != T(b))) {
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
  \brief Checks admitted transparent native accumulated products using
    independent literal/GMP results and both accumulator aliases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
transparent_signed_add_multiply_preserves_exact_accumulator_aliases() {
  return transparent_fused_cells<signed char>(false) &&
         transparent_fused_cells<short>(false) &&
         transparent_fused_cells<int>(false) &&
         transparent_fused_cells<long>(false) &&
         transparent_fused_cells<long long>(false);
}

/*!
  \brief Checks admitted transparent native accumulated products using
    independent literal/GMP results and both accumulator aliases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
transparent_signed_subtract_multiply_preserves_exact_accumulator_aliases() {
  return transparent_fused_cells<signed char>(true) &&
         transparent_fused_cells<short>(true) &&
         transparent_fused_cells<int>(true) &&
         transparent_fused_cells<long>(true) &&
         transparent_fused_cells<long long>(true);
}

/*!
  \brief Checks admitted transparent native accumulated products using
    independent literal/GMP results and both accumulator aliases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
transparent_unsigned_add_multiply_preserves_exact_accumulator_aliases() {
  return transparent_fused_cells<unsigned char>(false) &&
         transparent_fused_cells<unsigned short>(false) &&
         transparent_fused_cells<unsigned int>(false) &&
         transparent_fused_cells<unsigned long>(false) &&
         transparent_fused_cells<unsigned long long>(false);
}

/*!
  \brief Checks admitted transparent native accumulated products using
    independent literal/GMP results and both accumulator aliases.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000842
*/
bool
transparent_unsigned_subtract_multiply_preserves_exact_accumulator_aliases() {
  return transparent_fused_cells<unsigned char>(true) &&
         transparent_fused_cells<unsigned short>(true) &&
         transparent_fused_cells<unsigned int>(true) &&
         transparent_fused_cells<unsigned long>(true) &&
         transparent_fused_cells<unsigned long long>(true);
}

#if PPL_CAN_CONTROL_FPU &&                                                   \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
/*!
  \brief Each input is an exact dyadic. The integer quotient is computed by
    GMP, independently of the implementation and std::rint. PPL operations
    are executed under the documented library rounding mode.
  \tparam To Destination scalar storage type.
  \tparam From Source scalar storage type.
  \param seams Select exact precision-seam values instead of fractional
    cells.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
template <typename To, typename From>
bool
native_directed_integer_cells(bool seams) {
  using Number = Checked_Number<To, Check_Overflow_Policy<To>>;
  std::fenv_t original;
  if (std::fegetenv(&original) != 0) {
    return false;
  }
  bool good = true;
  set_rounding_for_PPL();
  {
    std::vector<std::pair<From, mpq_class>> cells;
    if (!seams) {
      for (int n :
           {-251, -17, -15, -9, -8, -7, -1, 0, 1, 7, 8, 9, 15, 17, 251}) {
        if (!std::numeric_limits<To>::is_signed && n < 0) {
          continue;
        }
        mpq_class exact(n, 8);
        exact.canonicalize();
        cells.emplace_back(From(n) / From(8), exact);
      }
    } else {
      const int exp = std::min(std::numeric_limits<To>::digits - 2,
                               std::numeric_limits<From>::digits - 2);
      const mpz_class power = mpz_class(1) << exp;
      for (int offset : {-3, -2, -1, 0, 1, 2, 3}) {
        const mpq_class integer(power + offset);
        const From native = std::ldexp(From(1), exp) + From(offset);
        cells.emplace_back(native, integer);
        if (std::numeric_limits<To>::is_signed) {
          cells.emplace_back(-native, -integer);
        }
      }
    }
    for (const auto& cell : cells) {
      const From input = cell.first;
      const mpq_class& exact = cell.second;
      for (Rounding_Dir direction :
           {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
        mpz_class expected;
        if (round_down(direction)) {
          mpz_fdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                     exact.get_den().get_mpz_t());
        } else if (round_up(direction)) {
          mpz_cdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                     exact.get_den().get_mpz_t());
        } else {
          mpz_tdiv_q(expected.get_mpz_t(), exact.get_num().get_mpz_t(),
                     exact.get_den().get_mpz_t());
        }
        Number output;
        const int saved_rounding = std::fegetround();
        const Result status = assign_r(output, input, direction);
        const mpz_class actual = exact_integer(output.raw_value());
        const Result_Relation truth = exact < actual   ? VR_LT
                                      : exact > actual ? VR_GT
                                                       : VR_EQ;
        if (actual != expected || result_class(status) != VC_NORMAL ||
            (round_strict_relation(direction)
               ? result_relation(status) != truth
               : (result_relation(status) & truth) == 0) ||
            std::fegetround() != saved_rounding) {
          nout << "directed integer cell: signed="
               << std::numeric_limits<To>::is_signed
               << ", target bits=" << std::numeric_limits<To>::digits
               << ", source bits=" << std::numeric_limits<From>::digits
               << ", exact=" << exact << ", direction=" << direction
               << ", expected=" << expected << ", actual=" << actual
               << ", status=" << status << '\n';
          good = false;
        }
      }
    }
  }
  return std::fesetenv(&original) == 0 && good;
}

/*!
  \brief Checks finite native floating-to-integral directed rounding,
    representability seams and range bounds.
  \tparam From Source scalar storage type.
  \param unsigned_targets Select the unsigned native destination family.
  \param seams Select exact precision-seam values instead of fractional
    cells.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
template <typename From>
bool
native_directed_integer_targets(bool unsigned_targets, bool seams) {
  if (unsigned_targets) {
    return native_directed_integer_cells<unsigned char, From>(seams) &&
           native_directed_integer_cells<unsigned short, From>(seams) &&
           native_directed_integer_cells<unsigned int, From>(seams) &&
           native_directed_integer_cells<unsigned long, From>(seams) &&
           native_directed_integer_cells<unsigned long long, From>(seams);
  }
  return native_directed_integer_cells<signed char, From>(seams) &&
         native_directed_integer_cells<short, From>(seams) &&
         native_directed_integer_cells<int, From>(seams) &&
         native_directed_integer_cells<long, From>(seams) &&
         native_directed_integer_cells<long long, From>(seams);
}
#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
/*!
  \brief || PPL_SUPPORTED_LONG_DOUBLE)
  \param unsigned_targets Select the unsigned native destination family.
  \param seams Select exact precision-seam values instead of fractional
    cells.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
native_directed_integer_sources(bool unsigned_targets, bool seams) {
  (void)unsigned_targets;
  (void)seams;
  bool good = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  good =
    native_directed_integer_targets<float>(unsigned_targets, seams) && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  good =
    native_directed_integer_targets<double>(unsigned_targets, seams) && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  good =
    native_directed_integer_targets<long double>(unsigned_targets, seams) &&
    good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Checks finite native floating-to-integral directed rounding,
    representability seams and range bounds.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
signed_native_fraction_conversion_respects_both_directed_bounds() {
  return native_directed_integer_sources(false, false);
}

/*!
  \brief Checks finite native floating-to-integral directed rounding,
    representability seams and range bounds.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
unsigned_native_fraction_conversion_respects_both_directed_bounds() {
  return native_directed_integer_sources(true, false);
}

/*!
  \brief Checks finite native floating-to-integral directed rounding,
    representability seams and range bounds.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
signed_native_exact_integer_conversion_preserves_precision_seams() {
  return native_directed_integer_sources(false, true);
}

/*!
  \brief Checks finite native floating conversion at integral precision/range
    limits and finite/extended destination reuse; nonfinite-source controls
    are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
unsigned_native_exact_integer_conversion_preserves_precision_seams() {
  return native_directed_integer_sources(true, true);
}

#if PPL_CAN_CONTROL_FPU &&                                                   \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
/*!
  \brief Checks finite native floating conversion at integral precision/range
    limits and finite/extended destination reuse; nonfinite-source controls
    are excluded.
  \tparam To Destination scalar storage type.
  \tparam From Source scalar storage type.
  \tparam Extended Whether the selected policy admits reserved special
    values.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
template <typename To, typename From, bool Extended>
bool
native_outside_integer_range_cells() {
  using Policy = typename std::conditional<Extended, Extended_Number_Policy,
                                           Check_Overflow_Policy<To>>::type;
  using Number = Checked_Number<To, Policy>;
  const mpz_class minimum =
    exact_integer(std::numeric_limits<Number>::min().raw_value());
  const mpz_class maximum =
    exact_integer(std::numeric_limits<Number>::max().raw_value());
  std::fenv_t original;
  if (std::fegetenv(&original) != 0) {
    return false;
  }
  set_rounding_for_PPL();
  bool good = true;
  // Powers of two are represented exactly by every supported native source.
  // They lie strictly outside both the native and extended finite ranges.
  const int exponent = std::numeric_limits<To>::digits + 1;
  const From magnitude = std::ldexp(From(1), exponent);
  const mpz_class power = mpz_class(1) << exponent;
  for (int sign : {-1, 1}) {
    const From source = sign < 0 ? -magnitude : magnitude;
    const mpz_class exact = sign < 0 ? -power : power;
    for (Rounding_Dir direction :
         {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
          ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
      Number output;
      if (assign_r(output, To(7), ROUND_NOT_NEEDED) != V_EQ) {
        good = false;
        continue;
      }
      const int saved_rounding = std::fegetround();
      const Result status = assign_r(output, source, direction);
      if (!gmp_integer_conversion_observation(output, status, exact, minimum,
                                              maximum, direction) ||
          std::fegetround() != saved_rounding) {
        nout << "outside native-to-integer range: target bits="
             << std::numeric_limits<To>::digits
             << ", source bits=" << std::numeric_limits<From>::digits
             << ", extended=" << Extended << ", exact=" << exact
             << ", direction=" << direction << ", status=" << status << '\n';
        good = false;
      }
      // Do not inspect an unrepresentable payload. Recovery is independent.
      if (assign_r(output, To(3), ROUND_NOT_NEEDED) != V_EQ ||
          add_assign_r(output, output, To(2), ROUND_NOT_NEEDED) != V_EQ ||
          output.raw_value() != To(5)) {
        good = false;
      }
    }
  }
  return std::fesetenv(&original) == 0 && good;
}

/*!
  \brief Check native special conversions at finite and reserved destination
    bounds.
  \tparam To Scalar or control type selected for this verification family.
  \tparam From Scalar or control type selected for this verification family.
  \tparam Extended Whether the policy admits the tested special
    representations.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
template <typename To, typename From, bool Extended>
bool
native_special_integer_conversion_cells() {
  using Policy = typename std::conditional<Extended, Extended_Number_Policy,
                                           Check_Overflow_Policy<To>>::type;
  using Number = Checked_Number<To, Policy>;
  const mpz_class minimum =
    exact_integer(std::numeric_limits<Number>::min().raw_value());
  const mpz_class maximum =
    exact_integer(std::numeric_limits<Number>::max().raw_value());
  std::fenv_t original;
  if (std::fegetenv(&original) != 0) {
    return false;
  }
  set_rounding_for_PPL();
  bool good = true;
  for (int kind : {-1, 0, 1}) {
    const From source = kind < 0   ? -std::numeric_limits<From>::infinity()
                        : kind > 0 ? std::numeric_limits<From>::infinity()
                                   : std::numeric_limits<From>::quiet_NaN();
    for (Rounding_Dir direction :
         {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
          ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE}) {
      Number output;
      if (assign_r(output, To(7), ROUND_NOT_NEEDED) != V_EQ) {
        good = false;
        continue;
      }
      const int saved_rounding = std::fegetround();
      const Result status = assign_r(output, source, direction);
      bool cell_good;
      if (kind == 0) {
        cell_good = status == (Extended ? V_NAN : V_NAN | V_UNREPRESENTABLE);
        if constexpr (Extended) {
          cell_good = cell_good && is_not_a_number(output);
        }
      } else if constexpr (Extended) {
        cell_good =
          status == (kind < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY) &&
          infinity_sign(output) == kind;
      } else {
        const bool inward =
          kind < 0 ? round_up(direction) : round_down(direction);
        const Result expected =
          inward ? (kind < 0 ? V_LT_INF : V_GT_SUP)
                 : ((kind < 0 ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY) |
                    V_UNREPRESENTABLE);
        cell_good = status == expected;
        if (inward) {
          cell_good = cell_good &&
                      result_class(output.classify()) == VC_NORMAL &&
                      exact_integer(output.raw_value()) ==
                        (kind < 0 ? minimum : maximum);
        }
      }
      if (!cell_good || std::fegetround() != saved_rounding) {
        nout << "special native-to-integer conversion: kind=" << kind
             << ", target bits=" << std::numeric_limits<To>::digits
             << ", source bits=" << std::numeric_limits<From>::digits
             << ", extended=" << Extended << ", direction=" << direction
             << ", status=" << status << '\n';
        good = false;
      }
      if (assign_r(output, To(3), ROUND_NOT_NEEDED) != V_EQ ||
          add_assign_r(output, output, To(2), ROUND_NOT_NEEDED) != V_EQ ||
          output.raw_value() != To(5)) {
        good = false;
      }
    }
  }
  return std::fesetenv(&original) == 0 && good;
}

/*!
  \brief Check native special conversions at finite and reserved destination
    bounds.
  \tparam To Scalar or control type selected for this verification family.
  \tparam From Scalar or control type selected for this verification family.
  \tparam Extended Whether the policy admits the tested special
    representations.
  \tparam Special Scalar or control type selected for this verification
    family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
template <typename To, typename From, bool Extended, bool Special>
bool
native_integer_boundary_cell() {
  if constexpr (Special) {
    return native_special_integer_conversion_cells<To, From, Extended>();
  } else {
    return native_outside_integer_range_cells<To, From, Extended>();
  }
}

/*!
  \brief Check native special conversions at finite and reserved destination
    bounds.
  \tparam From Scalar or control type selected for this verification family.
  \tparam Extended Whether the policy admits the tested special
    representations.
  \tparam Special Scalar or control type selected for this verification
    family.
  \param unsigned_targets Select unsigned rather than signed native
    destinations.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
template <typename From, bool Extended, bool Special>
bool
native_integer_boundary_targets(bool unsigned_targets) {
  if (unsigned_targets) {
    return native_integer_boundary_cell<unsigned char, From, Extended,
                                        Special>() &&
           native_integer_boundary_cell<unsigned short, From, Extended,
                                        Special>() &&
           native_integer_boundary_cell<unsigned int, From, Extended,
                                        Special>() &&
           native_integer_boundary_cell<unsigned long, From, Extended,
                                        Special>() &&
           native_integer_boundary_cell<unsigned long long, From, Extended,
                                        Special>();
  }
  return native_integer_boundary_cell<signed char, From, Extended,
                                      Special>() &&
         native_integer_boundary_cell<short, From, Extended, Special>() &&
         native_integer_boundary_cell<int, From, Extended, Special>() &&
         native_integer_boundary_cell<long, From, Extended, Special>() &&
         native_integer_boundary_cell<long long, From, Extended, Special>();
}
#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
/*!
  \brief || PPL_SUPPORTED_LONG_DOUBLE)
  \tparam Extended Whether the policy admits the tested special
    representations.
  \tparam Special Scalar or control type selected for this verification
    family.
  \param unsigned_targets Select unsigned rather than signed native
    destinations.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
template <bool Extended, bool Special>
bool
native_integer_boundary_sources(bool unsigned_targets) {
  (void)unsigned_targets;
  bool good = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  good = native_integer_boundary_targets<float, Extended, Special>(
           unsigned_targets) &&
         good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  good = native_integer_boundary_targets<double, Extended, Special>(
           unsigned_targets) &&
         good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  good = native_integer_boundary_targets<long double, Extended, Special>(
           unsigned_targets) &&
         good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Checks finite native floating conversion at integral precision/range
    limits and finite/extended destination reuse; nonfinite-source controls
    are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
native_finite_overflow_selects_finite_signed_integer_bounds_and_recovers() {
  return native_integer_boundary_sources<false, false>(false);
}

/*!
  \brief Checks finite native floating conversion at integral precision/range
    limits and finite/extended destination reuse; nonfinite-source controls
    are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
native_finite_overflow_selects_finite_unsigned_integer_bounds_and_recovers() {
  return native_integer_boundary_sources<false, false>(true);
}

/*!
  \brief Check native special conversions at finite and reserved destination
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
bool
native_special_symbols_select_finite_signed_integer_bounds_and_recovers() {
  return native_integer_boundary_sources<false, true>(false);
}

/*!
  \brief Check native special conversions at finite and reserved destination
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
bool
native_special_symbols_select_finite_unsigned_integer_bounds_and_recovers() {
  return native_integer_boundary_sources<false, true>(true);
}

/*!
  \brief Checks finite native floating conversion at integral precision/range
    limits and finite/extended destination reuse; nonfinite-source controls
    are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
native_finite_overflow_selects_extended_signed_integer_bounds_and_recovers() {
  return native_integer_boundary_sources<true, false>(false);
}

/*!
  \brief Checks finite native floating conversion at integral precision/range
    limits and finite/extended destination reuse; nonfinite-source controls
    are excluded.
  \return Whether the observation satisfies the independent expected result.
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000244
*/
bool
native_finite_overflow_selects_extended_unsigned_integer_bounds_and_recovers() {
  return native_integer_boundary_sources<true, false>(true);
}

/*!
  \brief Check native special conversions at finite and reserved destination
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
bool
native_special_symbols_select_extended_signed_integer_bounds_and_recovers() {
  return native_integer_boundary_sources<true, true>(false);
}

/*!
  \brief Check native special conversions at finite and reserved destination
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001710
  @verifies PPL-SPEC-000844
*/
bool
native_special_symbols_select_extended_unsigned_integer_bounds_and_recovers() {
  return native_integer_boundary_sources<true, true>(true);
}

} // namespace

BEGIN_MAIN
DO_TEST(signed_negative_accumulated_overflow);
DO_TEST(signed_positive_accumulated_overflow);
DO_TEST(unsigned_positive_accumulated_overflow);
DO_TEST(signed_truncating_native_conversion);
DO_TEST(unsigned_truncating_native_conversion);
DO_TEST(unsigned_full_width_modulus);
DO_TEST(transparent_signed_addition_preserves_alias_and_source_contracts);
DO_TEST(transparent_signed_subtraction_preserves_alias_and_source_contracts);
DO_TEST(
  transparent_signed_multiplication_preserves_alias_and_source_contracts);
DO_TEST(transparent_unsigned_addition_preserves_alias_and_source_contracts);
DO_TEST(
  transparent_unsigned_subtraction_preserves_alias_and_source_contracts);
DO_TEST(
  transparent_unsigned_multiplication_preserves_alias_and_source_contracts);
DO_TEST(transparent_signed_negation_preserves_exact_values_and_aliases);
DO_TEST(transparent_signed_absolute_value_preserves_exact_values_and_aliases);
DO_TEST(
  transparent_signed_quotients_and_remainders_preserve_literal_identities);
DO_TEST(
  transparent_unsigned_quotients_and_remainders_preserve_literal_identities);
DO_TEST(signed_gmp_sources_preserve_finite_native_endpoints_and_limb_seams);
DO_TEST(unsigned_gmp_sources_preserve_finite_native_endpoints_and_limb_seams);
DO_TEST(signed_gmp_sources_respect_extended_destination_finite_endpoints);
DO_TEST(unsigned_gmp_sources_respect_extended_destination_finite_endpoints);
DO_TEST(negative_gmp_overflow_has_directed_finite_signed_bounds_and_recovery);
DO_TEST(positive_gmp_overflow_has_directed_finite_signed_bounds_and_recovery);
DO_TEST(
  negative_gmp_overflow_has_directed_finite_unsigned_bounds_and_recovery);
DO_TEST(
  positive_gmp_overflow_has_directed_finite_unsigned_bounds_and_recovery);
DO_TEST(negative_gmp_overflow_selects_extended_signed_bounds_or_infinity);
DO_TEST(positive_gmp_overflow_selects_extended_signed_bounds_or_infinity);
DO_TEST(negative_gmp_overflow_selects_extended_unsigned_bounds_or_infinity);
DO_TEST(positive_gmp_overflow_selects_extended_unsigned_bounds_or_infinity);
DO_TEST(transparent_unsigned_gmp_sources_preserve_every_native_endpoint);
DO_TEST(transparent_signed_add_multiply_preserves_exact_accumulator_aliases);
DO_TEST(
  transparent_signed_subtract_multiply_preserves_exact_accumulator_aliases);
DO_TEST(
  transparent_unsigned_add_multiply_preserves_exact_accumulator_aliases);
DO_TEST(
  transparent_unsigned_subtract_multiply_preserves_exact_accumulator_aliases);
DO_TEST(signed_native_fraction_conversion_respects_both_directed_bounds);
DO_TEST(unsigned_native_fraction_conversion_respects_both_directed_bounds);
DO_TEST(signed_native_exact_integer_conversion_preserves_precision_seams);
DO_TEST(unsigned_native_exact_integer_conversion_preserves_precision_seams);
DO_TEST(
  native_finite_overflow_selects_finite_signed_integer_bounds_and_recovers);
DO_TEST(
  native_finite_overflow_selects_finite_unsigned_integer_bounds_and_recovers);
DO_TEST(
  native_special_symbols_select_finite_signed_integer_bounds_and_recovers);
DO_TEST(
  native_special_symbols_select_finite_unsigned_integer_bounds_and_recovers);
DO_TEST(
  native_finite_overflow_selects_extended_signed_integer_bounds_and_recovers);
DO_TEST(
  native_finite_overflow_selects_extended_unsigned_integer_bounds_and_recovers);
DO_TEST(
  native_special_symbols_select_extended_signed_integer_bounds_and_recovers);
DO_TEST(
  native_special_symbols_select_extended_unsigned_integer_bounds_and_recovers);
END_MAIN
