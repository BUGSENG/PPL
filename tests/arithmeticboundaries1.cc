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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <array>
#include <limits>
#include <string>

namespace {

template <typename T>
mpz_class exact_integer(T value) {
  // Decimal construction avoids platform-dependent GMP overload widths.
  return mpz_class(std::to_string(value));
}

template <typename T>
bool product_overflow(bool negative) {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const T limit = negative ? std::numeric_limits<T>::min()
                           : std::numeric_limits<T>::max();
  const T x_value = static_cast<T>(limit / 2);
  const T y_value = 3;
  const T initial = static_cast<T>(negative ? -1 : 1);
  Number x, y;
  if (assign_r(x, x_value, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(y, y_value, ROUND_NOT_NEEDED) != V_EQ)
    return false;
  const mpz_class exact = exact_integer(initial)
    + exact_integer(x_value)*exact_integer(y_value);
  const mpz_class minimum = exact_integer(std::numeric_limits<T>::min());
  const mpz_class maximum = exact_integer(std::numeric_limits<T>::max());
  if (negative ? exact >= minimum : exact <= maximum)
    return false;
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    Number result;
    if (assign_r(result, initial, ROUND_NOT_NEEDED) != V_EQ)
      return false;
    const Result status = add_mul_assign_r(result, x, y, direction);
    const bool finite_saturation = negative ? direction == ROUND_UP
                                            : direction == ROUND_DOWN;
    if (finite_saturation) {
      const Result expected = negative ? V_LT_INF : V_GT_SUP;
      if (status != expected || result.raw_value() != limit)
        return false;
      const mpz_class bound = exact_integer(result.raw_value());
      if (negative ? exact >= bound : exact <= bound)
        return false;
    }
    else {
      // A finite-only integer has no outward representable result. Its
      // payload is unspecified and must not be read before restoration.
      const Result expected = (negative ? V_GT_MINUS_INFINITY
                                         : V_LT_PLUS_INFINITY)
        | V_UNREPRESENTABLE;
      if (status != expected)
        return false;
    }
    if (x.raw_value() != x_value || y.raw_value() != y_value
        || assign_r(result, T(7), ROUND_NOT_NEEDED) != V_EQ
        || add_mul_assign_r(result, T(2), T(3), ROUND_NOT_NEEDED) != V_EQ
        || result.raw_value() != 13)
      return false;
  }
  return true;
}

template <typename T>
bool positive_product_overflow() {
  return product_overflow<T>(false);
}

template <typename T>
bool negative_product_overflow() {
  return product_overflow<T>(true);
}

bool signed_negative_accumulated_overflow() {
  return negative_product_overflow<signed char>()
    && negative_product_overflow<short>()
    && negative_product_overflow<int>()
    && negative_product_overflow<long>()
    && negative_product_overflow<long long>();
}
bool signed_positive_accumulated_overflow() {
  return positive_product_overflow<signed char>()
    && positive_product_overflow<short>()
    && positive_product_overflow<int>()
    && positive_product_overflow<long>()
    && positive_product_overflow<long long>();
}
bool unsigned_positive_accumulated_overflow() {
  return positive_product_overflow<unsigned char>()
    && positive_product_overflow<unsigned short>()
    && positive_product_overflow<unsigned int>()
    && positive_product_overflow<unsigned long>()
    && positive_product_overflow<unsigned long long>();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
template <typename To, typename From>
bool truncating_conversion() {
  using Number = Checked_Number<To, Check_Overflow_Policy<To>>;
  for (int numerator : {-251, -15, -1, 0, 1, 15, 251}) {
    if (!std::numeric_limits<To>::is_signed && numerator < 0)
      continue;
    // These dyadic values and the conversion are within every tested range.
    const From source = static_cast<From>(numerator) / From(8);
    const From snapshot = source;
    const mpz_class n(numerator), d(8);
    mpz_class expected;
    mpz_tdiv_q(expected.get_mpz_t(), n.get_mpz_t(), d.get_mpz_t());
    Number result;
    const Result status = assign_r(result, source, ROUND_IGNORE);
    if (status != V_LGE || exact_integer(result.raw_value()) != expected
        || source != snapshot)
      return false;
    // The lazy relation may contain several possibilities; it must include
    // the true relation between the exact dyadic source and its truncation.
    mpq_class exact(n, d);
    exact.canonicalize();
    const Result_Relation truth = exact < expected ? VR_LT
      : exact > expected ? VR_GT : VR_EQ;
    if ((result_relation(status) & truth) == 0)
      return false;
  }
  return true;
}

template <typename From>
bool signed_conversion_family() {
  return truncating_conversion<signed char, From>()
    && truncating_conversion<short, From>()
    && truncating_conversion<int, From>()
    && truncating_conversion<long, From>()
    && truncating_conversion<long long, From>();
}

template <typename From>
bool unsigned_conversion_family() {
  return truncating_conversion<unsigned char, From>()
    && truncating_conversion<unsigned short, From>()
    && truncating_conversion<unsigned int, From>()
    && truncating_conversion<unsigned long, From>()
    && truncating_conversion<unsigned long long, From>();
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

bool signed_truncating_native_conversion() {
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
bool unsigned_truncating_native_conversion() {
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

template <typename T>
bool unsigned_modulus_identity() {
  using Number = Checked_Number<T, Check_Overflow_Policy<T>>;
  const unsigned width = std::numeric_limits<T>::digits;
  for (T value : {T(0), T(1), T(std::numeric_limits<T>::max()/2),
                   std::numeric_limits<T>::max()}) {
    Number source;
    if (assign_r(source, value, ROUND_NOT_NEEDED) != V_EQ)
      return false;
    const mpz_class exact = exact_integer(value);
    for (unsigned exponent : {width, width+1, width+7}) {
      mpz_class modulus(1), expected;
      modulus <<= exponent;
      mpz_mod(expected.get_mpz_t(), exact.get_mpz_t(), modulus.get_mpz_t());
      Number result;
      if (umod_2exp_assign_r(result, source, exponent, ROUND_NOT_NEEDED) != V_EQ
          || exact_integer(result.raw_value()) != expected
          || source.raw_value() != value)
        return false;
      Number in_place(source);
      if (umod_2exp_assign_r(in_place, in_place, exponent,
                             ROUND_NOT_NEEDED) != V_EQ
          || exact_integer(in_place.raw_value()) != expected)
        return false;
    }
  }
  return true;
}

bool unsigned_full_width_modulus() {
  return unsigned_modulus_identity<unsigned char>()
    && unsigned_modulus_identity<unsigned short>()
    && unsigned_modulus_identity<unsigned int>()
    && unsigned_modulus_identity<unsigned long>()
    && unsigned_modulus_identity<unsigned long long>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(signed_negative_accumulated_overflow);
  DO_TEST(signed_positive_accumulated_overflow);
  DO_TEST(unsigned_positive_accumulated_overflow);
  DO_TEST(signed_truncating_native_conversion);
  DO_TEST(unsigned_truncating_native_conversion);
  DO_TEST(unsigned_full_width_modulus);
END_MAIN
