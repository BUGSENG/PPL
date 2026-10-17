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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string>
#include <type_traits>
#include <vector>

namespace {

#if PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE \
                            || PPL_SUPPORTED_LONG_DOUBLE)

class Upward_Mode {
  fpu_rounding_direction_type saved;
public:
  Upward_Mode() : saved(fpu_get_rounding_direction()) {
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  }
  ~Upward_Mode() {
    fpu_set_rounding_direction(saved);
  }
};

template <typename T>
mpq_class
literal_native_rational(T value) {
  if (value == T(0))
    return mpq_class(0);
  const bool negative = std::signbit(value);
  if (negative)
    value = -value;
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
  if (shift < 0)
    denominator <<= static_cast<unsigned int>(-shift);
  else
    numerator <<= static_cast<unsigned int>(shift);
  if (negative)
    numerator = -numerator;
  mpq_class result(numerator, denominator);
  result.canonicalize();
  return result;
}

// At magnitude bit length b, binary precision p has quantum 2^(b-p).
// This computes the two enclosing representable integers without converting
// the source or either endpoint to a native floating-point type.
void
integer_bracket(const mpz_class& integer, unsigned int precision,
                mpz_class& lower, mpz_class& upper) {
  mpz_class magnitude = integer < 0 ? -integer : integer;
  const std::size_t bits = magnitude == 0 ? 0
    : mpz_sizeinbase(magnitude.get_mpz_t(), 2);
  mpz_class floor_magnitude(magnitude), ceil_magnitude(magnitude);
  if (bits > precision) {
    const mp_bitcnt_t shift = static_cast<mp_bitcnt_t>(bits - precision);
    mpz_fdiv_q_2exp(floor_magnitude.get_mpz_t(), magnitude.get_mpz_t(), shift);
    floor_magnitude <<= shift;
    if (floor_magnitude != magnitude)
      ceil_magnitude = floor_magnitude + (mpz_class(1) << shift);
  }
  if (integer < 0) {
    lower = -ceil_magnitude;
    upper = -floor_magnitude;
  }
  else {
    lower = floor_magnitude;
    upper = ceil_magnitude;
  }
}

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
      const Rounding_Dir request = strict
        ? direction | ROUND_STRICT_RELATION : direction;
      const auto saved_rounding = fpu_get_rounding_direction();
      Number result;
      const Result status = assign_r(result, value, request);
      if (fpu_get_rounding_direction() != saved_rounding
          || result_class(status) != VC_NORMAL
          || !std::isfinite(result.raw_value()) || value != saved_value)
        return false;
      const mpq_class observed = literal_native_rational(result.raw_value());
      const mpz_class& endpoint = direction == ROUND_DOWN ? lower : upper;
      const Result_Relation truth = integer < observed ? VR_LT
        : integer > observed ? VR_GT : VR_EQ;
      if (observed != endpoint || (result_relation(status) & truth) == 0)
        return false;
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
      if (strict && result_relation(status) != truth)
        return false;
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
    }
  }
  if (lower == upper) {
    Number exact;
    const Result status = assign_r(exact, value, ROUND_NOT_NEEDED);
    if (result_class(status) != VC_NORMAL
        || (result_relation(status) & VR_EQ) == 0
        || literal_native_rational(exact.raw_value()) != integer)
      return false;
  }
  return true;
}

template <typename To>
bool
conversion_family(unsigned int which) {
  // These bounds concern native binary formats with enough exponent range
  // for every long long value. Other formats need different literal models.
  if constexpr (std::numeric_limits<To>::radix != 2
                || std::numeric_limits<To>::max_exponent <= 64)
    return true;
  Upward_Mode mode;
  if (which == 0) {
    for (long long value : {0LL, 1LL, -1LL, 3LL, -3LL, 64LL, -64LL})
      if (!conversion_cell<To>(value))
        return false;
    return true;
  }
  const unsigned int precision = std::numeric_limits<To>::digits;
  if (which == 1) {
    if constexpr (precision < std::numeric_limits<long long>::digits) {
      const long long power = static_cast<long long>(1ULL << precision);
      for (long long value : {power - 1, power, power + 1, power + 3})
        if (!conversion_cell<To>(value) || !conversion_cell<To>(-value))
          return false;
    }
    return true;
  }
  if (which == 2) {
    if constexpr (precision < std::numeric_limits<unsigned long long>::digits) {
      const unsigned long long power = 1ULL << precision;
      for (unsigned long long value : {power - 1, power, power + 1, power + 3})
        if (!conversion_cell<To>(value))
          return false;
    }
    return true;
  }
  if (which == 3) {
    const long long minimum = std::numeric_limits<long long>::min();
    const long long maximum = std::numeric_limits<long long>::max();
    for (long long value : {minimum, minimum + 1, minimum + 3,
                            maximum - 3, maximum - 1, maximum})
      if (!conversion_cell<To>(value))
        return false;
    return true;
  }
  if (which == 4) {
    const unsigned long long maximum
      = std::numeric_limits<unsigned long long>::max();
    for (unsigned long long value : {0ULL, 1ULL, maximum - 3,
                                     maximum - 1, maximum})
      if (!conversion_cell<To>(value))
        return false;
    return true;
  }
  return false;
}

#endif // PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)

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
#if !(PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE))
  PPL_USED(which);
#endif // !(PPL_CAN_CONTROL_FPU && (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE))
  return ok;
}

bool
signed_exact_native_integer_conversions() {
  return supported_conversion_family(0);
}
bool
signed_first_inexact_native_integer_conversions() {
  return supported_conversion_family(1);
}
bool
unsigned_first_inexact_native_integer_conversions() {
  return supported_conversion_family(2);
}
bool
signed_full_width_native_integer_conversions() {
  return supported_conversion_family(3);
}
bool
unsigned_full_width_native_integer_conversions() {
  return supported_conversion_family(4);
}

template <typename T>
bool
checked_reference_history() {
  using Number = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  Number owner;
  if (assign_r(owner, 17, ROUND_NOT_NEEDED) != V_EQ)
    return false;
  const Number& const_owner = owner;
  T& mutable_view = raw_value(owner);
  const T& const_view = raw_value(const_owner);
  static_assert(std::is_same<decltype(raw_value(owner)), T&>::value,
                "Mutable checked numbers expose a mutable reference.");
  static_assert(std::is_same<decltype(raw_value(const_owner)), const T&>::value,
                "Const checked numbers expose a const reference.");
  if (&mutable_view != &owner.raw_value() || &const_view != &owner.raw_value())
    return false;
  const Number snapshot(owner);
  if (assign_r(owner, -9, ROUND_NOT_NEEDED) != V_EQ
      || mutable_view != -9 || const_view != -9 || snapshot.raw_value() != 17)
    return false;
  Number other(snapshot);
  swap(owner, other);
  if (mutable_view != 17 || const_view != 17 || other.raw_value() != -9
      || &const_view != &owner.raw_value())
    return false;
  mutable_view = 0;
  return owner.raw_value() == 0 && const_view == 0
    && other.raw_value() == -9 && snapshot.raw_value() == 17;
}

bool
free_checked_raw_views_stay_bound_to_their_live_owner() {
  return checked_reference_history<int>()
    && checked_reference_history<mpz_class>()
    && checked_reference_history<mpq_class>();
}

bool
raw_double_low_word_carry_and_restore_has_literal_signed_encodings() {
  struct Boundary {
    uint32_t lower_high;
    uint32_t upper_high;
    bool upper_infinite;
  };
  const std::array<Boundary, 4> boundaries = {{
    {UINT32_C(0x000fffff), UINT32_C(0x00100000), false},
    {UINT32_C(0x3fefffff), UINT32_C(0x3ff00000), false},
    {UINT32_C(0x3fffffff), UINT32_C(0x40000000), false},
    {UINT32_C(0x7fefffff), UINT32_C(0x7ff00000), true}
  }};
  for (const Boundary& boundary : boundaries) {
    for (bool negative : {false, true}) {
      const uint32_t sign = negative ? UINT32_C(0x80000000) : 0;
      float_ieee754_double value;
      value.msp = boundary.lower_high | sign;
      value.lsp = UINT32_C(0xffffffff);
      value.inc();
      const int infinity = boundary.upper_infinite ? negative ? -1 : 1 : 0;
      if (value.msp != (boundary.upper_high | sign) || value.lsp != 0
          || value.sign_bit() != negative || value.is_nan()
          || value.inf_sign() != infinity)
        return false;
      value.dec();
      if (value.msp != (boundary.lower_high | sign)
          || value.lsp != UINT32_C(0xffffffff)
          || value.sign_bit() != negative || value.is_nan()
          || value.inf_sign() != 0)
        return false;
    }
  }
  return true;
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
END_MAIN
