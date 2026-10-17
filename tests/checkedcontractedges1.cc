/* Test integer and parser contract boundaries.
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
#include <limits>
#include <sstream>
#include <string>

namespace {

template <typename Unsigned, typename Signed>
bool
positive_signed_to_unsigned_cells() {
  if constexpr (std::numeric_limits<Unsigned>::digits
                >= std::numeric_limits<Signed>::digits) {
    return true;
  }
  else {
    using Number = Checked_Number<Unsigned, Check_Overflow_Policy<Unsigned>>;
    const Signed maximum
      = static_cast<Signed>(std::numeric_limits<Unsigned>::max());
    const std::array<Signed, 5> values = {{
      Signed(0), Signed(1), maximum,
      static_cast<Signed>(maximum + 1), std::numeric_limits<Signed>::max()
    }};
    for (const Signed value : values) {
      const Signed saved = value;
      for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP}) {
        Number output;
        if (assign_r(output, Signed(17), ROUND_NOT_NEEDED) != V_EQ)
          return false;
        const Result status
          = assign_r(output, value, direction | ROUND_STRICT_RELATION);
        if (value <= maximum) {
          if (status != V_EQ || output.raw_value() != static_cast<Unsigned>(value))
            return false;
        }
        else if (direction == ROUND_DOWN) {
          // No larger finite destination value exists below this input.
          if (status != V_GT_SUP
              || output.raw_value() != std::numeric_limits<Unsigned>::max())
            return false;
        }
        else {
          // Native unsigned integers cannot represent the required +infinity.
          // The failed destination has no promised value; do not inspect it.
          if (status != (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE))
            return false;
        }
        if (value != saved || assign_r(output, Signed(3), ROUND_NOT_NEEDED) != V_EQ
            || output.raw_value() != Unsigned(3))
          return false;
      }
    }
    return true;
  }
}

bool
positive_signed_to_smaller_unsigned_bounds_and_recovery() {
  return positive_signed_to_unsigned_cells<unsigned char, short>()
    && positive_signed_to_unsigned_cells<unsigned char, int>()
    && positive_signed_to_unsigned_cells<unsigned char, long long>()
    && positive_signed_to_unsigned_cells<unsigned short, int>()
    && positive_signed_to_unsigned_cells<unsigned short, long long>()
    && positive_signed_to_unsigned_cells<unsigned int, long long>();
}

template <typename T>
struct Checked_Zero_Divisor_Policy : Check_Overflow_Policy<T> {
  static constexpr bool check_div_zero = true;
};

template <typename T>
bool
signed_zero_remainder_cells() {
  using Number = Checked_Number<T, Checked_Zero_Divisor_Policy<T>>;
  const std::array<T, 5> values = {{
    std::numeric_limits<T>::min(), T(-7), T(0), T(7),
    std::numeric_limits<T>::max()
  }};
  for (const T value : values) {
    Number source, zero, output;
    if (assign_r(source, value, ROUND_NOT_NEEDED) != V_EQ
        || assign_r(zero, T(0), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
      const Result status = rem_assign_r(output, source, zero, direction);
      if ((status != V_MOD_ZERO
           && status != (V_MOD_ZERO | V_UNREPRESENTABLE))
          || source.raw_value() != value || zero.raw_value() != T(0))
        return false;
      // No NaN payload exists for this policy. Reuse the destination only
      // after a successful assignment, without inspecting its failed value.
      if (assign_r(output, T(3), ROUND_NOT_NEEDED) != V_EQ
          || output.raw_value() != T(3))
        return false;
    }
  }
  return true;
}

bool
signed_checked_remainder_zero_causes_and_recovery() {
  return signed_zero_remainder_cells<signed char>()
    && signed_zero_remainder_cells<short>()
    && signed_zero_remainder_cells<int>()
    && signed_zero_remainder_cells<long>()
    && signed_zero_remainder_cells<long long>();
}

using Extended_Rational = Checked_Number<mpq_class, Extended_Number_Policy>;

bool
radix36_all_digits_match_a_literal_polynomial() {
  // These two literal words have digits 0,1,...,35. Compute the mathematical
  // polynomial directly; never call the parser or its digit decoder here.
  const std::array<const char*, 2> words = {{
    "0123456789abcdefghijklmnopqrstuvwxyz",
    "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
  }};
  mpz_class expected = 0;
  for (unsigned digit = 0; digit != 36; ++digit)
    expected = expected*36 + digit;
  for (const char* word : words) {
    for (const int sign : {-1, 1}) {
      const std::string text = std::string(sign < 0 ? "-36^^" : "36^^")
        + word + ";tail";
      std::istringstream stream(text);
      Extended_Rational output;
      const Result status = input(output, stream, ROUND_UP);
      if (status != V_EQ || output.raw_value() != sign*expected
          || stream.fail() || stream.peek() != ';')
        return false;
    }
  }
  return true;
}

bool
malformed_special_radix_and_exponent_prefixes_reject_then_recover() {
  const std::array<const char*, 10> malformed = {{
    "na?", "ix", "in?", "36^", "0^^1", "1^^1",
    "1*", "1*x", "36^^a*", "36^^a*x"
  }};
  Extended_Rational output;
  for (const char* text : malformed) {
    if (assign_r(output, mpq_class(17, 5), ROUND_NOT_NEEDED) != V_EQ)
      return false;
    std::istringstream stream(text);
    if (input(output, stream, ROUND_UP) != V_CVT_STR_UNK || !stream.fail())
      return false;
    // Failed input need not preserve the destination. Clear and replace the
    // stream text, then observe only a fresh successful public conversion.
    stream.clear();
    stream.str("7/3;tail");
    if (input(output, stream, ROUND_DOWN) != V_EQ
        || output.raw_value() != mpq_class(7, 3)
        || stream.fail() || stream.peek() != ';')
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(positive_signed_to_smaller_unsigned_bounds_and_recovery);
  DO_TEST(signed_checked_remainder_zero_causes_and_recovery);
  DO_TEST(radix36_all_digits_match_a_literal_polynomial);
  DO_TEST(malformed_special_radix_and_exponent_prefixes_reject_then_recover);
END_MAIN
