/* Test directed native integer conversion and numeric borrowed views.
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
#include <cstdint>
#include <limits>
#include <string>
#include <type_traits>
#include <vector>

namespace {

#if PPL_CAN_CONTROL_FPU &&                                                   \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)

/* @verifies PPL-SPEC-000328
   @verifies PPL-SPEC-000341
   @verifies PPL-SPEC-000342
   @verifies PPL-SPEC-000576 */
class Upward_Mode {
  fpu_rounding_direction_type saved;

public:
  /* @verifies PPL-SPEC-000328
     @verifies PPL-SPEC-000341
     @verifies PPL-SPEC-000342
     @verifies PPL-SPEC-000576 */
  Upward_Mode() : saved(fpu_get_rounding_direction()) {
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  }

  /* @verifies PPL-SPEC-000328
     @verifies PPL-SPEC-000341
     @verifies PPL-SPEC-000342
     @verifies PPL-SPEC-000576 */
  ~Upward_Mode() {
    fpu_set_rounding_direction(saved);
  }
};

/* @verifies PPL-SPEC-000328
   @verifies PPL-SPEC-000341
   @verifies PPL-SPEC-000342
   @verifies PPL-SPEC-000576 */
template <typename T>
mpq_class
literal_native_rational(T value) {
  if (value == T(0)) {
    return mpq_class(0);
  }
  const bool negative = std::signbit(value);
  if (negative) {
    value = -value;
  }
  int exponent = 0;
  T fraction = std::frexp(value, &exponent);
  mpz_class numerator(0), denominator(1);
  for (int i = 0; i != std::numeric_limits<T>::digits; ++i) {
    numerator <<= 1;
    fraction = std::ldexp(fraction, 1);
    if (fraction >= T(1)) {
      ++numerator;
      fraction -= T(1);
    }
  }
  const int shift = exponent - std::numeric_limits<T>::digits;
  if (shift < 0) {
    denominator <<= static_cast<unsigned int>(-shift);
  } else {
    numerator <<= static_cast<unsigned int>(shift);
  }
  if (negative) {
    numerator = -numerator;
  }
  mpq_class result(numerator, denominator);
  result.canonicalize();
  return result;
}

// At magnitude bit length b, binary precision p has quantum 2^(b-p).
// This computes the two enclosing representable integers without converting
// the source or either endpoint to a native floating-point type.
/* @verifies PPL-SPEC-000341
   @verifies PPL-SPEC-000342 */
void
integer_bracket(const mpz_class& integer, unsigned int precision,
                mpz_class& lower, mpz_class& upper) {
  mpz_class magnitude = integer < 0 ? -integer : integer;
  const std::size_t bits =
    magnitude == 0 ? 0 : mpz_sizeinbase(magnitude.get_mpz_t(), 2);
  mpz_class floor_magnitude(magnitude), ceil_magnitude(magnitude);
  if (bits > precision) {
    const mp_bitcnt_t shift = static_cast<mp_bitcnt_t>(bits - precision);
    mpz_fdiv_q_2exp(floor_magnitude.get_mpz_t(), magnitude.get_mpz_t(),
                    shift);
    floor_magnitude <<= shift;
    if (floor_magnitude != magnitude) {
      ceil_magnitude = floor_magnitude + (mpz_class(1) << shift);
    }
  }
  if (integer < 0) {
    lower = -ceil_magnitude;
    upper = -floor_magnitude;
  } else {
    lower = floor_magnitude;
    upper = ceil_magnitude;
  }
}

/* @verifies PPL-SPEC-000341
   @verifies PPL-SPEC-000342 */
template <typename To, typename From>
bool
conversion_cell(From value) {
  using Number = Checked_Number<To, Extended_Number_Policy>;
  const mpz_class integer(std::to_string(value));
  mpz_class lower, upper;
  integer_bracket(integer, std::numeric_limits<To>::digits, lower, upper);
  const From saved_value = value;
  for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
    for (bool strict : {false, true}) {
      const Rounding_Dir request =
        strict ? direction | ROUND_STRICT_RELATION : direction;
      const auto saved_rounding = fpu_get_rounding_direction();
      Number result;
      const Result status = assign_r(result, value, request);
      if (fpu_get_rounding_direction() != saved_rounding ||
          result_class(status) != VC_NORMAL ||
          !std::isfinite(result.raw_value()) || value != saved_value) {
        return false;
      }
      const mpq_class observed = literal_native_rational(result.raw_value());
      const mpz_class& endpoint = direction == ROUND_DOWN ? lower : upper;
      const Result_Relation truth = integer < observed   ? VR_LT
                                    : integer > observed ? VR_GT
                                                         : VR_EQ;
      if (observed != endpoint || (result_relation(status) & truth) == 0) {
        return false;
      }
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
      if (strict && result_relation(status) != truth) {
        return false;
      }
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
    }
  }
  if (lower == upper) {
    Number exact;
    const Result status = assign_r(exact, value, ROUND_NOT_NEEDED);
    if (result_class(status) != VC_NORMAL ||
        (result_relation(status) & VR_EQ) == 0 ||
        literal_native_rational(exact.raw_value()) != integer) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000341
   @verifies PPL-SPEC-000342 */
template <typename To>
bool
conversion_family(unsigned int which) {
  // These bounds concern native binary formats with enough exponent range
  // for every long long value. Other formats need different literal models.
  if constexpr (std::numeric_limits<To>::radix != 2 ||
                std::numeric_limits<To>::max_exponent <= 64) {
    return true;
  }
  Upward_Mode mode;
  if (which == 0) {
    for (long long value : {0LL, 1LL, -1LL, 3LL, -3LL, 64LL, -64LL}) {
      if (!conversion_cell<To>(value)) {
        return false;
      }
    }
    return true;
  }
  const unsigned int precision = std::numeric_limits<To>::digits;
  if (which == 1) {
    if constexpr (precision < std::numeric_limits<long long>::digits) {
      const long long power = static_cast<long long>(1ULL << precision);
      for (long long value : {power - 1, power, power + 1, power + 3}) {
        if (!conversion_cell<To>(value) || !conversion_cell<To>(-value)) {
          return false;
        }
      }
    }
    return true;
  }
  if (which == 2) {
    if constexpr (precision <
                  std::numeric_limits<unsigned long long>::digits) {
      const unsigned long long power = 1ULL << precision;
      for (unsigned long long value :
           {power - 1, power, power + 1, power + 3}) {
        if (!conversion_cell<To>(value)) {
          return false;
        }
      }
    }
    return true;
  }
  if (which == 3) {
    const long long minimum = std::numeric_limits<long long>::min();
    const long long maximum = std::numeric_limits<long long>::max();
    for (long long value : {minimum, minimum + 1, minimum + 3, maximum - 3,
                            maximum - 1, maximum}) {
      if (!conversion_cell<To>(value)) {
        return false;
      }
    }
    return true;
  }
  if (which == 4) {
    const unsigned long long maximum =
      std::numeric_limits<unsigned long long>::max();
    for (unsigned long long value :
         {0ULL, 1ULL, maximum - 3, maximum - 1, maximum}) {
      if (!conversion_cell<To>(value)) {
        return false;
      }
    }
    return true;
  }
  return false;
}

#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
       // || PPL_SUPPORTED_LONG_DOUBLE)

/* @verifies PPL-SPEC-000341
   @verifies PPL-SPEC-000342 */
bool
supported_conversion_family(unsigned int which) {
  bool ok = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  ok = conversion_family<float>(which) && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  ok = conversion_family<double>(which) && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  ok = conversion_family<long double>(which) && ok;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
#if !(PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || \
                              PPL_SUPPORTED_LONG_DOUBLE))
  PPL_USED(which);
#endif // !(PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT ||
       // PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE))
  return ok;
}

/*!
  \brief Check signed exact native integer conversions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
*/
bool
signed_exact_native_integer_conversions() {
  return supported_conversion_family(0);
}

/*!
  \brief Check signed first inexact native integer conversions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
*/
bool
signed_first_inexact_native_integer_conversions() {
  return supported_conversion_family(1);
}

/*!
  \brief Check unsigned first inexact native integer conversions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
*/
bool
unsigned_first_inexact_native_integer_conversions() {
  return supported_conversion_family(2);
}

/*!
  \brief Check signed full width native integer conversions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
*/
bool
signed_full_width_native_integer_conversions() {
  return supported_conversion_family(3);
}

/*!
  \brief Check unsigned full width native integer conversions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
*/
bool
unsigned_full_width_native_integer_conversions() {
  return supported_conversion_family(4);
}

/* @verifies PPL-SPEC-000558 */
template <typename T>
bool
checked_reference_history() {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  Number owner;
  if (assign_r(owner, 17, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  const Number& const_owner = owner;
  T& mutable_view = raw_value(owner);
  const T& const_view = raw_value(const_owner);
  static_assert(std::is_same<decltype(raw_value(owner)), T&>::value,
                "Mutable checked numbers expose a mutable reference.");
  static_assert(
    std::is_same<decltype(raw_value(const_owner)), const T&>::value,
    "Const checked numbers expose a const reference.");
  if (&mutable_view != &owner.raw_value() ||
      &const_view != &owner.raw_value()) {
    return false;
  }
  const Number snapshot(owner);
  if (assign_r(owner, -9, ROUND_NOT_NEEDED) != V_EQ || mutable_view != -9 ||
      const_view != -9 || snapshot.raw_value() != 17) {
    return false;
  }
  Number other(snapshot);
  swap(owner, other);
  if (mutable_view != 17 || const_view != 17 || other.raw_value() != -9 ||
      &const_view != &owner.raw_value()) {
    return false;
  }
  mutable_view = 0;
  return owner.raw_value() == 0 && const_view == 0 &&
         other.raw_value() == -9 && snapshot.raw_value() == 17;
}

/*!
  \brief Check free checked raw views stay bound to their live owner.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000558
*/
bool
free_checked_raw_views_stay_bound_to_their_live_owner() {
  return checked_reference_history<int>() &&
         checked_reference_history<mpz_class>() &&
         checked_reference_history<mpq_class>();
}

/*!
  \brief Check raw double low word carry and restore has literal signed
  encodings.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001586
  @verifies PPL-SPEC-001587
*/
bool
raw_double_low_word_carry_and_restore_has_literal_signed_encodings() {
  struct Boundary {
    uint32_t lower_high;
    uint32_t upper_high;
    bool upper_infinite;
  };

  const std::array<Boundary, 4> boundaries = {
    {{UINT32_C(0x000fffff), UINT32_C(0x00100000), false},
     {UINT32_C(0x3fefffff), UINT32_C(0x3ff00000), false},
     {UINT32_C(0x3fffffff), UINT32_C(0x40000000), false},
     {UINT32_C(0x7fefffff), UINT32_C(0x7ff00000), true}}};
  for (const Boundary& boundary : boundaries) {
    for (bool negative : {false, true}) {
      const uint32_t sign = negative ? UINT32_C(0x80000000) : 0;
      float_ieee754_double value;
      value.msp = boundary.lower_high | sign;
      value.lsp = UINT32_C(0xffffffff);
      value.inc();
      const int infinity = boundary.upper_infinite ? negative ? -1 : 1 : 0;
      if (value.msp != (boundary.upper_high | sign) || value.lsp != 0 ||
          value.sign_bit() != negative || value.is_nan() ||
          value.inf_sign() != infinity) {
        return false;
      }
      value.dec();
      if (value.msp != (boundary.lower_high | sign) ||
          value.lsp != UINT32_C(0xffffffff) || value.sign_bit() != negative ||
          value.is_nan() || value.inf_sign() != 0) {
        return false;
      }
    }
  }
  return true;
}

// Comparisons at precision seams use exact rational values of the original
// operands, not a comparison between two rounded copies.
#if PPL_CAN_CONTROL_FPU &&                                                   \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
/* @verifies PPL-SPEC-000576 */
template <typename Raw>
mpq_class
seam_exact_value(const Raw& value) {
  if constexpr (std::is_integral<Raw>::value) {
    return mpq_class(std::to_string(value));
  } else if constexpr (std::is_same<Raw, mpz_class>::value ||
                       std::is_same<Raw, mpq_class>::value) {
    return mpq_class(value);
  } else {
    return literal_native_rational(value);
  }
}

/* @verifies PPL-SPEC-000576 */
template <typename Left, typename Right>
bool
precision_seam_comparison_cell(const Left& left, const Right& right) {
  using L = Checked_Number<Left, Extended_Number_Policy>;
  using R = Checked_Number<Right, Extended_Number_Policy>;
  const L x(left, ROUND_NOT_NEEDED);
  const R y(right, ROUND_NOT_NEEDED);
  const mpq_class exact_x = seam_exact_value(left);
  const mpq_class exact_y = seam_exact_value(right);
  const bool eq = exact_x == exact_y, lt = exact_x < exact_y;
  const bool gt = exact_x > exact_y;
  const auto mode = fpu_get_rounding_direction();
  if (equal(x, y) != eq || equal(y, x) != eq || not_equal(x, y) != !eq ||
      not_equal(y, x) != !eq || less_than(x, y) != lt ||
      less_than(y, x) != gt || less_or_equal(x, y) != !gt ||
      less_or_equal(y, x) != !lt || greater_than(x, y) != gt ||
      greater_than(y, x) != lt || greater_or_equal(x, y) != !lt ||
      greater_or_equal(y, x) != !gt ||
      seam_exact_value(x.raw_value()) != exact_x ||
      seam_exact_value(y.raw_value()) != exact_y ||
      fpu_get_rounding_direction() != mode) {
    nout << "precision seam x=" << exact_x << " y=" << exact_y << '\n';
    return false;
  }
  return true;
}

/* @verifies PPL-SPEC-000576 */
template <typename Native, typename Integer>
bool
native_integer_precision_seams() {
  constexpr int precision = std::numeric_limits<Native>::digits;
  if constexpr (std::numeric_limits<Native>::radix != 2 ||
                precision + 3 >= std::numeric_limits<Integer>::digits ||
                std::numeric_limits<Native>::max_exponent <= precision + 2) {
    return true;
  } else {
    const Integer power = Integer(1) << precision;
    const Native center = std::ldexp(Native(1), precision);
    const std::array<Native, 5> floats = {
      {center - Native(4), center - Native(1), center, center + Native(2),
       center + Native(4)}};
    const std::array<Integer, 7> integers = {
      {power - Integer(3), power - Integer(1), power, power + Integer(1),
       power + Integer(2), power + Integer(3), power + Integer(5)}};
    for (Native f : floats) {
      for (Integer i : integers) {
        if (!precision_seam_comparison_cell(f, i)) {
          return false;
        }
        if constexpr (std::numeric_limits<Integer>::is_signed) {
          if (!precision_seam_comparison_cell(-f, Integer(-i))) {
            return false;
          }
        }
      }
    }
    return true;
  }
}

/* @verifies PPL-SPEC-000576 */
template <typename Native>
bool
gmp_integer_precision_seams() {
  if constexpr (std::numeric_limits<Native>::radix != 2) {
    return true;
  } else {
    for (int extra : {0, 5, 31}) {
      const int exponent = std::numeric_limits<Native>::digits + extra;
      if (exponent + 2 >= std::numeric_limits<Native>::max_exponent) {
        continue;
      }
      const Native center = std::ldexp(Native(1), exponent);
      const Native previous = std::nextafter(center, Native(0));
      const Native following =
        std::nextafter(center, std::numeric_limits<Native>::infinity());
      const mpz_class power = mpz_class(1) << static_cast<unsigned>(exponent);
      const std::array<mpz_class, 7> integers = {{power - 3, power - 1, power,
                                                  power + 1, power + 2,
                                                  power + 3, power + 5}};
      for (Native f : {previous, center, following}) {
        for (const mpz_class& i : integers) {
          if (!precision_seam_comparison_cell(f, i) ||
              !precision_seam_comparison_cell(-f, mpz_class(-i))) {
            return false;
          }
        }
      }
    }
    return true;
  }
}

/* @verifies PPL-SPEC-000576 */
template <typename Native>
bool
rational_floating_precision_seams() {
  if constexpr (std::numeric_limits<Native>::radix != 2) {
    return true;
  } else {
    const Native one = Native(1);
    const std::array<Native, 5> natives = {
      {Native(0), std::nextafter(one, Native(0)), one,
       std::nextafter(one, std::numeric_limits<Native>::infinity()),
       Native(2)}};
    mpz_class denominator = mpz_class(1) << static_cast<unsigned>(
                              std::numeric_limits<Native>::digits + 2);
    const std::array<mpq_class, 8> rationals = {
      {mpq_class(0), mpq_class(1, 3), mpq_class(2, 3), mpq_class(1),
       mpq_class(4, 3), mpq_class(denominator - 1, denominator),
       mpq_class(denominator + 1, denominator), mpq_class(2)}};
    for (Native f : natives) {
      for (const mpq_class& q : rationals) {
        if (!precision_seam_comparison_cell(f, q) ||
            !precision_seam_comparison_cell(-f, mpq_class(-q))) {
          return false;
        }
      }
    }
    return true;
  }
}

/* @verifies PPL-SPEC-000328 */
template <typename Narrow, typename Wide>
bool
native_cross_precision_seams() {
  if constexpr (std::numeric_limits<Narrow>::radix != 2 ||
                std::numeric_limits<Wide>::radix != 2 ||
                std::numeric_limits<Narrow>::digits >=
                  std::numeric_limits<Wide>::digits) {
    return true;
  } else {
    const Wide unit =
      std::ldexp(Wide(1), -std::numeric_limits<Narrow>::digits);
    const std::array<Wide, 5> wider = {
      {Wide(1) - unit, Wide(1), Wide(1) + unit, Wide(1) + Wide(2) * unit,
       Wide(1) + Wide(3) * unit}};
    const std::array<Narrow, 3> narrower = {
      {std::nextafter(Narrow(1), Narrow(0)), Narrow(1),
       std::nextafter(Narrow(1), std::numeric_limits<Narrow>::infinity())}};
    for (Narrow x : narrower) {
      for (Wide y : wider) {
        if (!precision_seam_comparison_cell(x, y) ||
            !precision_seam_comparison_cell(-x, -y)) {
          return false;
        }
      }
    }
    return true;
  }
}
#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
       // || PPL_SUPPORTED_LONG_DOUBLE)

/*!
  \brief Check signed integer and native float comparisons at precision
  seams.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000576
*/
bool
signed_integer_and_native_float_comparisons_at_precision_seams() {
  bool good = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  good = native_integer_precision_seams<float, long long>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  good = native_integer_precision_seams<double, long long>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  return good;
}

/*!
  \brief Check unsigned integer and native float comparisons at precision
  seams.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000576
*/
bool
unsigned_integer_and_native_float_comparisons_at_precision_seams() {
  bool good = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  good = native_integer_precision_seams<float, unsigned long long>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  good = native_integer_precision_seams<double, unsigned long long>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  return good;
}

/*!
  \brief Check gmp integer and native float comparisons at precision seams.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000576
*/
bool
gmp_integer_and_native_float_comparisons_at_precision_seams() {
  bool good = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  good = gmp_integer_precision_seams<float>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  good = gmp_integer_precision_seams<double>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  good = gmp_integer_precision_seams<long double>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Check rational and native float comparisons at precision seams.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000576
*/
bool
rational_and_native_float_comparisons_at_precision_seams() {
  bool good = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
  good = rational_floating_precision_seams<float>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
  good = rational_floating_precision_seams<double>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  good = rational_floating_precision_seams<long double>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Check native cross precision comparisons at representable neighbors.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000328
*/
bool
native_cross_precision_comparisons_at_representable_neighbors() {
  bool good = true;
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
  good = native_cross_precision_seams<float, double>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
#if PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  good = native_cross_precision_seams<double, long double>() && good;
#endif // PPL_CAN_CONTROL_FPU && PPL_SUPPORTED_DOUBLE &&
       // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

} // namespace

BEGIN_MAIN
DO_TEST(signed_exact_native_integer_conversions);
DO_TEST(signed_first_inexact_native_integer_conversions);
DO_TEST(unsigned_first_inexact_native_integer_conversions);
DO_TEST(signed_full_width_native_integer_conversions);
DO_TEST(unsigned_full_width_native_integer_conversions);
DO_TEST(free_checked_raw_views_stay_bound_to_their_live_owner);
DO_TEST(raw_double_low_word_carry_and_restore_has_literal_signed_encodings);
DO_TEST(signed_integer_and_native_float_comparisons_at_precision_seams);
DO_TEST(unsigned_integer_and_native_float_comparisons_at_precision_seams);
DO_TEST(gmp_integer_and_native_float_comparisons_at_precision_seams);
DO_TEST(rational_and_native_float_comparisons_at_precision_seams);
DO_TEST(native_cross_precision_comparisons_at_representable_neighbors);
END_MAIN
