/* Binary floating-format representation tests.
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
#include <cfenv>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <type_traits>

namespace {

/*!
  @verifies PPL-SPEC-001585
  @verifies PPL-SPEC-001587
  @verifies PPL-SPEC-001588
  @verifies PPL-SPEC-001589
*/
template <typename U>
mpz_class
unsigned_integer(U value) {
  mpz_class result;
  mpz_import(result.get_mpz_t(), 1, 1, sizeof(value), 0, 0, &value);
  return result;
}

/*!
  @verifies PPL-SPEC-001585
  @verifies PPL-SPEC-001587
  @verifies PPL-SPEC-001588
  @verifies PPL-SPEC-001589
*/
template <typename F>
void
poison(F& value) {
  if constexpr (requires { value.word; }) {
    value.word = std::numeric_limits<decltype(value.word)>::max();
  } else {
    value.msp = std::numeric_limits<decltype(value.msp)>::max();
    value.lsp = std::numeric_limits<decltype(value.lsp)>::max();
  }
}

/*!
  @verifies PPL-SPEC-001585
  @verifies PPL-SPEC-001587
  @verifies PPL-SPEC-001588
  @verifies PPL-SPEC-001589
*/
template <typename F>
mpz_class
packed(const F& value) {
  if constexpr (requires { value.word; }) {
    return unsigned_integer(value.word);
  } else {
    mpz_class result = unsigned_integer(value.msp);
    result <<= std::numeric_limits<decltype(value.lsp)>::digits;
    return result + unsigned_integer(value.lsp);
  }
}

/*!
  @verifies PPL-SPEC-001584
*/
template <typename F>
bool
metadata(unsigned exponent, unsigned fraction, int bias,
         Floating_Point_Format format) {
  return F::BASE == 2 && F::EXPONENT_BITS == exponent &&
         F::MANTISSA_BITS == fraction && F::EXPONENT_BIAS == bias &&
         F::EXPONENT_MAX == bias && F::EXPONENT_MIN == 1 - bias &&
         F::EXPONENT_MIN_DENORM == 1 - bias - static_cast<int>(fraction) &&
         F::floating_point_format == format;
}

/*!
  @verifies PPL-SPEC-001584
*/
template <typename F>
bool
word_order() {
#ifdef PPL_WORDS_BIGENDIAN
  return offsetof(F, msp) < offsetof(F, lsp);
#else
  return offsetof(F, lsp) < offsetof(F, msp);
#endif
}

/*! @verifies PPL-SPEC-001584 */
bool
binary_descriptor_metadata_matches_literal_formats() {
  static_assert(
    std::numeric_limits<decltype(float_ieee754_half::word)>::digits == 16);
  static_assert(
    std::numeric_limits<decltype(float_ieee754_single::word)>::digits == 32);
  static_assert(
    std::numeric_limits<decltype(float_ieee754_double::lsp)>::digits == 32);
  static_assert(
    std::numeric_limits<decltype(float_ieee754_quad::lsp)>::digits == 64);
  static_assert(
    std::numeric_limits<decltype(float_intel_double_extended::lsp)>::digits ==
    64);
  if (!word_order<float_ieee754_double>() ||
      !word_order<float_ieee754_quad>() ||
      !word_order<float_intel_double_extended>()) {
    return false;
  }
  return metadata<float_ieee754_half>(5, 10, 15, IEEE754_HALF) &&
         metadata<float_ieee754_single>(8, 23, 127, IEEE754_SINGLE) &&
         metadata<float_ieee754_double>(11, 52, 1023, IEEE754_DOUBLE) &&
         metadata<float_ieee754_quad>(15, 112, 16383, IEEE754_QUAD) &&
         metadata<float_intel_double_extended>(15, 63, 16383,
                                               INTEL_DOUBLE_EXTENDED);
}

/*! @verifies PPL-SPEC-001584 */
bool
binary16_exponent_mask_excludes_sign_and_fraction() {
  for (uint32_t bits = 0; bits != 65536; ++bits) {
    const unsigned expected = (bits / 1024) % 32;
    if ((bits & float_ieee754_half::EXP_MASK) / 1024 != expected) {
      return false;
    }
  }
  return float_ieee754_half::SGN_MASK == UINT16_C(0x8000) &&
         float_ieee754_half::EXP_MASK == UINT16_C(0x7c00) &&
         float_ieee754_single::SGN_MASK == UINT32_C(0x80000000) &&
         float_ieee754_single::EXP_MASK == UINT32_C(0x7f800000);
}

/*! @verifies PPL-SPEC-001594 */
bool
hexadecimal_descriptor_metadata_matches_literal_formats() {
  static_assert(float_ibm_single::BASE == 16);
  static_assert(float_ibm_single::EXPONENT_BITS == 7);
  static_assert(float_ibm_single::MANTISSA_BITS == 24);
  static_assert(float_ibm_single::EXPONENT_BIAS == 64);
  static_assert(float_ibm_single::floating_point_format == IBM_SINGLE);
  static_assert(float_ibm_double::BASE == 16);
  static_assert(float_ibm_double::EXPONENT_BITS == 7);
  static_assert(float_ibm_double::MANTISSA_BITS == 56);
  static_assert(float_ibm_double::EXPONENT_BIAS == 64);
  return true;
}

/*! @verifies PPL-SPEC-001585
    @verifies PPL-SPEC-001586 */
bool
every_binary16_encoding_has_exact_classification_and_sign() {
  for (uint32_t bits = 0; bits != 65536; ++bits) {
    float_ieee754_half value;
    value.word = static_cast<uint16_t>(bits);
    const unsigned exponent = (bits / 1024) % 32;
    const unsigned fraction = bits % 1024;
    const bool negative = bits >= 32768;
    const int sign = negative ? -1 : 1;
    const bool nan = exponent == 31 && fraction != 0;
    const int inf = exponent == 31 && fraction == 0 ? sign : 0;
    const int zero = exponent == 0 && fraction == 0 ? sign : 0;
    if (value.is_nan() != nan || value.inf_sign() != inf ||
        value.zero_sign() != zero || value.sign_bit() != negative ||
        value.word != bits) {
      return false;
    }
    value.negate();
    if (value.word != (bits + 32768) % 65536 ||
        value.sign_bit() == negative || value.is_nan() != nan) {
      return false;
    }
    value.negate();
    if (value.word != bits) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001589
*/
template <typename F>
bool
builds() {
  constexpr bool intel = std::is_same_v<F, float_intel_double_extended>;
  const unsigned fraction = F::MANTISSA_BITS;
  const unsigned shift = intel ? 64 : fraction;
  const unsigned sign_shift = shift + F::EXPONENT_BITS;
  const mpz_class leading = mpz_class(1) << fraction;
  const mpz_class limit = leading * 2;
  const std::array<mpz_class, 6> mantissas = {
    mpz_class(0), mpz_class(1),           mpz_class(leading - 1),
    leading,      mpz_class(leading + 1), mpz_class(limit - 1)};
  for (const mpz_class& mantissa : mantissas) {
    for (int biased : {0, 1, F::EXPONENT_BIAS, 2 * F::EXPONENT_BIAS,
                       2 * F::EXPONENT_BIAS + 1}) {
      for (bool negative : {false, true}) {
        F result;
        poison(result);
        mpz_class work(mantissa);
        result.build(negative, work.get_mpz_t(), biased - F::EXPONENT_BIAS);
        mpz_class expected = mpz_class(biased) << shift;
        expected += intel ? mantissa : mpz_class(mantissa % leading);
        if (negative) {
          mpz_setbit(expected.get_mpz_t(), sign_shift);
        }
        if (packed(result) != expected) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001589 */
bool
field_assembly_overwrites_zero_and_word_spanning_significands() {
  return builds<float_ieee754_half>() && builds<float_ieee754_single>() &&
         builds<float_ieee754_double>() && builds<float_ieee754_quad>() &&
         builds<float_intel_double_extended>();
}

/*!
  @verifies PPL-SPEC-001585
  @verifies PPL-SPEC-001587
  @verifies PPL-SPEC-001588
*/
template <typename F>
bool
maximum() {
  constexpr bool intel = std::is_same_v<F, float_intel_double_extended>;
  const unsigned payload_bits = intel ? 64 : F::MANTISSA_BITS;
  for (bool negative : {false, true}) {
    F value;
    poison(value);
    value.set_max(negative);
    mpz_class expected = (mpz_class(2 * F::EXPONENT_BIAS) << payload_bits) +
                         ((mpz_class(1) << payload_bits) - 1);
    if (negative) {
      mpz_setbit(expected.get_mpz_t(), payload_bits + F::EXPONENT_BITS);
    }
    if (packed(value) != expected || value.is_nan() || value.inf_sign() ||
        value.zero_sign() || value.sign_bit() != negative) {
      return false;
    }
    value.inc();
    if (value.inf_sign() != (negative ? -1 : 1) || value.is_nan()) {
      return false;
    }
    value.dec();
    if (packed(value) != expected) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001585
    @verifies PPL-SPEC-001587
    @verifies PPL-SPEC-001588 */
bool
maximum_finite_fields_and_infinity_neighbors() {
  return maximum<float_ieee754_half>() && maximum<float_ieee754_single>() &&
         maximum<float_ieee754_double>() && maximum<float_ieee754_quad>() &&
         maximum<float_intel_double_extended>();
}

/*!
  @verifies PPL-SPEC-000203
  @verifies PPL-SPEC-001589
*/
template <typename T>
bool
subnormal_bounds() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  using F = typename Float<T>::Binary;
  mpz_class scale = 1;
  scale <<= -F::EXPONENT_MIN_DENORM;
  const mpq_class unit(mpz_class(1), scale);
  for (int numerator : {1, 2, 3, 4, 5, 6, 7, 9, 10}) {
    for (int sign : {-1, 1}) {
      for (Rounding_Dir dir :
           {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION}) {
        mpq_class source(mpz_class(sign * numerator), mpz_class(5 * scale));
        source.canonicalize();
        const mpq_class saved(source);
        const int lower = sign > 0 ? numerator / 5 : -(numerator + 4) / 5;
        const int upper = sign > 0 ? (numerator + 4) / 5 : -(numerator / 5);
        const mpq_class expected = unit * (round_down(dir) ? lower : upper);
        Number result;
        result.raw_value() = T(17);
        const Result relation = assign_r(result, source, dir);
        mpq_class actual;
        if (assign_r(actual, result, ROUND_NOT_NEEDED) != V_EQ ||
            actual != expected || source != saved) {
          return false;
        }
        const int comparison = cmp(source, expected);
        const Result expected_relation = comparison < 0   ? V_LT
                                         : comparison > 0 ? V_GT
                                                          : V_EQ;
        if (relation != expected_relation) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000203
    @verifies PPL-SPEC-001589 */
bool
native_tiny_rational_conversions_obey_exact_subnormal_unit_bounds() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  std::fenv_t saved;
  if (std::feholdexcept(&saved) != 0) {
    return false;
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    std::fesetenv(&saved);
    return false;
  }
  try {
#if PPL_SUPPORTED_FLOAT
    result = subnormal_bounds<float>() && result;
#endif
#if PPL_SUPPORTED_DOUBLE
    result = subnormal_bounds<double>() && result;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    result = subnormal_bounds<long double>() && result;
#endif
  } catch (...) {
    std::fesetenv(&saved);
    throw;
  }
  result = std::fegetround() == FE_UPWARD && result;
  result = std::fesetenv(&saved) == 0 && result;
#endif
  return result;
}
} // namespace

BEGIN_MAIN
DO_TEST(binary_descriptor_metadata_matches_literal_formats);
DO_TEST(binary16_exponent_mask_excludes_sign_and_fraction);
DO_TEST(hexadecimal_descriptor_metadata_matches_literal_formats);
DO_TEST(every_binary16_encoding_has_exact_classification_and_sign);
DO_TEST(field_assembly_overwrites_zero_and_word_spanning_significands);
DO_TEST(maximum_finite_fields_and_infinity_neighbors);
DO_TEST(native_tiny_rational_conversions_obey_exact_subnormal_unit_bounds);
END_MAIN
