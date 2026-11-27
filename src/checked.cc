/* Helper functions for checked numbers.
   Copyright (C) 2001-2010 Roberto Bagnara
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

#include "ppl-config.h"
#include "checked_defs.hh"
#include "C_Integer.hh"
#include <algorithm>
#include <array>
#include <bit>
#include <limits>
#include <vector>

namespace Parma_Polyhedra_Library {

PPL_TLS constinit Minus_Infinity MINUS_INFINITY;
PPL_TLS constinit Plus_Infinity PLUS_INFINITY;
PPL_TLS constinit Not_A_Number NOT_A_NUMBER;

namespace Checked {

//! Holds the precision parameter used for irrational calculations.
/*!
  @satisfies PPL-SPEC-000503 Stores the configured shared or per-thread
    rational precision parameter. */
PPL_TLS constinit unsigned irrational_precision;

/*!
  \brief Stores parsed mantissa/exponent state and the
    decimal/hexadecimal/radix constants needed by exact numeric-token input.
  @satisfies PPL-SPEC-000525
  @satisfies PPL-SPEC-000526
*/
struct number_struct {
  unsigned int base{};
  bool neg_mantissa = false;
  bool neg_exponent = false;
  std::string mantissa;
  unsigned long written_mantissa_digits = 0;
  unsigned int base_for_exponent{};
  unsigned long exponent{};
};

namespace {

// Text accepts decimal digits and the 26 case-insensitive Latin letters.
//! Radix of decimal text.
/* @satisfies PPL-SPEC-000525
   @satisfies PPL-SPEC-000526 */
constexpr unsigned int decimal_radix = 10;
//! Radix of hexadecimal text.
/* @satisfies PPL-SPEC-000525
   @satisfies PPL-SPEC-000526 */
constexpr unsigned int hexadecimal_radix = 16;
//! Radix supported by decimal digits and 26 Latin letters.
/* @satisfies PPL-SPEC-000525
   @satisfies PPL-SPEC-000526 */
constexpr unsigned int maximum_text_radix = 36;
// One hexadecimal digit encodes four binary digits.
//! Binary digits encoded by one hexadecimal digit.
/* @satisfies PPL-SPEC-000525
   @satisfies PPL-SPEC-000526 */
constexpr unsigned int bits_per_hex_digit = 4;

/*! \brief
  Decodes a case-insensitive digit admitted by base.

  Return -1 for a nondigit or a digit outside the selected radix; digits
  above nine use letters a through z.

  @satisfies PPL-SPEC-000525
*/
inline int
get_digit(char c, unsigned int base = decimal_radix) {
  unsigned int n{};
  switch (c) {
  // -E> deliberate B.NOMAGICC :RADIX_DIGITS These cases give each character its digit value.
  case '0': n = 0; break;
  case '1': n = 1; break;
  case '2': n = 2; break;
  case '3': n = 3; break;
  case '4': n = 4; break;
  case '5': n = 5; break;
  case '6': n = 6; break;
  case '7': n = 7; break;
  case '8': n = 8; break;
  case '9': n = 9; break;
  case 'a': case 'A': n = 10; break;
  case 'b': case 'B': n = 11; break;
  case 'c': case 'C': n = 12; break;
  case 'd': case 'D': n = 13; break;
  case 'e': case 'E': n = 14; break;
  case 'f': case 'F': n = 15; break;
  case 'g': case 'G': n = 16; break;
  case 'h': case 'H': n = 17; break;
  case 'i': case 'I': n = 18; break;
  case 'j': case 'J': n = 19; break;
  case 'k': case 'K': n = 20; break;
  case 'l': case 'L': n = 21; break;
  case 'm': case 'M': n = 22; break;
  case 'n': case 'N': n = 23; break;
  case 'o': case 'O': n = 24; break;
  case 'p': case 'P': n = 25; break;
  case 'q': case 'Q': n = 26; break;
  case 'r': case 'R': n = 27; break;
  case 's': case 'S': n = 28; break;
  case 't': case 'T': n = 29; break;
  case 'u': case 'U': n = 30; break;
  case 'v': case 'V': n = 31; break;
  case 'w': case 'W': n = 32; break;
  case 'x': case 'X': n = 33; break;
  case 'y': case 'Y': n = 34; break;
  case 'z': case 'Z': n = 35; break; // -E> L:RADIX_DIGITS
  default:
    return -1;
  }
  if (n >= base) {
    return -1;
  }
  return static_cast<int>(n);
}

/*! \brief
  Adds two signed magnitudes without overflowing the selected bound.

  Require both magnitudes at most Magnitude_Max. Equal signs add after a
  range check; opposite signs subtract smaller from larger and retain the
  larger's sign. False preserves the first signed magnitude. A zero
  magnitude need not have a unique sign.

  @satisfies PPL-SPEC-000525
*/
template <unsigned long Magnitude_Max = C_Integer<unsigned long>::max>
inline bool
sum_sign(bool& a_neg, unsigned long& a_mod,
         bool b_neg, unsigned long b_mod) {
  if (a_neg == b_neg) {
    if (a_mod > (Magnitude_Max - b_mod)) {
      return false;
    }
    a_mod += b_mod;
  }
  else if (a_mod >= b_mod) {
    a_mod -= b_mod;
  }
  else {
    a_neg = !a_neg;
    a_mod = b_mod - a_mod;
  }
  return true;
}

} // namespace

/*! \if Include_Implementation_Details
  \brief
  Parses a signed mantissa and exponent into a normalized token part.

  The state machine separates radix selection, integer/fractional digits and
  decimal exponent digits. Track the radix-point displacement separately,
  strip insignificant zero digits, then combine exponent adjustments as
  signed magnitudes. Hexadecimal p exponents scale fractional offsets by
  four. No native floating approximation is formed. A delimiter is put back;
  a rejected prefix is not rolled back.

  @satisfies PPL-SPEC-000525
  @satisfies PPL-SPEC-000526

  \endif
*/
template <long Encoded_Max = C_Integer<long>::max,
          unsigned long Magnitude_Max = C_Integer<unsigned long>::max>
static Result
parse_number_part(std::istream& is, number_struct& numer) {
  // Recognize optional sign and radix, then mantissa and exponent fields.
  // Keep exponent sign separate from its magnitude so parsing can reject
  // overflow without overflowing a signed intermediate.
  enum anonymous_enum { BASE, INTEGER, FRACTIONAL, EXPONENT } state = BASE;
  PPL_UNINITIALIZED(unsigned long, max_exp_div);
  PPL_UNINITIALIZED(int, max_exp_rem);
  bool empty_exponent = true;
  bool empty_mantissa = true;
  long exponent_offset = 0;
  unsigned exponent_offset_scale = 1;
  numer.base = decimal_radix;
  numer.base_for_exponent = decimal_radix;
  numer.neg_mantissa = false;
  numer.neg_exponent = false;
  (void) numer.mantissa.erase();
  numer.exponent = 0;
  numer.written_mantissa_digits = 0;
  const auto append_mantissa_digit = [&](char digit) {
    if (numer.written_mantissa_digits
        < std::numeric_limits<unsigned long>::max()) {
      ++numer.written_mantissa_digits;
    }
    if (digit != '0' || !numer.mantissa.empty()) {
      numer.mantissa += digit;
    }
    empty_mantissa = false;
  };
  char c{};
  do {
    if (!is.get(c)) {
      return V_CVT_STR_UNK;
    }
  } while (is_space(c));
  switch (c) {
  default:
    // The mantissa parser below handles digits and rejects other characters.
    break;
  case '-':
    numer.neg_mantissa = true;
    FALLTHROUGH;
    // Fall through.
  case '+':
    if (!is.get(c)) {
      return V_CVT_STR_UNK;
    }
    if ((c == 'i') || (c == 'I')) {
      goto infinity;
    }
    if (c != '.') {
      break;
    }
    FALLTHROUGH;
    // Fall through.
  case '.':
    state = FRACTIONAL;
    if (!is.get(c)) {
      return V_CVT_STR_UNK;
    }
    break;
  case 'n':
  case 'N':
    if (!is.get(c)) {
      return V_CVT_STR_UNK;
    }
    if ((c != 'a') && (c != 'A')) {
      goto unexpected_char;
    }
    if (!is.get(c)) {
      return V_CVT_STR_UNK;
    }
    if ((c != 'n') && (c != 'N')) {
      goto unexpected_char;
    }
    return V_NAN;
  infinity:
  case 'i':
  case 'I':
    if (!is.get(c)) {
      return V_CVT_STR_UNK;
    }
    if ((c != 'n') && (c != 'N')) {
      goto unexpected_char;
    }
    if (!is.get(c)) {
      return V_CVT_STR_UNK;
    }
    if ((c != 'f') && (c != 'F')) {
      goto unexpected_char;
    }
    return numer.neg_mantissa ? V_EQ_MINUS_INFINITY : V_EQ_PLUS_INFINITY;
  }
  if (state != FRACTIONAL) {
    if (get_digit(c, decimal_radix) < 0) {
      goto unexpected_char;
    }
    char d{};
    if ((c == '0') && !is.get(d).fail()) {
      if ((d == 'x') || (d == 'X')) {
        numer.base = hexadecimal_radix;
        numer.base_for_exponent = hexadecimal_radix;
        state = INTEGER;
        if (!is.get(c)) {
          return V_CVT_STR_UNK;
        }
      }
      else {
        (void) is.unget();
      }
    }
  }
  // Mantissa digits take precedence over exponent markers whenever the
  // selected radix admits those letters as digits.
  do {
    switch (state) {
    case BASE:
      // Initial decimal digits may name a radix before "^^"; otherwise
      // they are already the leading digits of the decimal mantissa.
      if (get_digit(c, decimal_radix) >= 0) {
        append_mantissa_digit(c);
        break;
      }
      if (c == '^') {
        if (!is.get(c)) {
          return V_CVT_STR_UNK;
        }
        if (c != '^') {
          goto unexpected_char;
        }
        numer.base = 0;
        for (const char digit : numer.mantissa) {
          numer.base = (numer.base * decimal_radix) + static_cast<unsigned>(get_digit(digit, decimal_radix));
          if (numer.base > maximum_text_radix) {
            goto unexpected_char;
          }
        }
        if (numer.base < 2) {
          goto unexpected_char;
        }
        numer.base_for_exponent = numer.base;
        (void) numer.mantissa.erase();
        numer.written_mantissa_digits = 0;
        empty_mantissa = true;
        state = INTEGER;
        break;
      }
      goto integer;
    case INTEGER:
      if (get_digit(c, numer.base) >= 0) {
        append_mantissa_digit(c);
        break;
      }
    integer:
      if (c == '.') {
        state = FRACTIONAL;
        break;
      }
      goto fractional;
    case FRACTIONAL:
      if (get_digit(c, numer.base) >= 0) {
        // Omitting the radix point adds one radix factor per fractional
        // digit to the stored integer mantissa; compensate in the exponent.
        if (exponent_offset == std::numeric_limits<long>::min()) {
          return V_CVT_STR_UNK;
        }
        --exponent_offset;
        append_mantissa_digit(c);
        break;
      }
    fractional:
      if (empty_mantissa) {
        goto unexpected_char;
      }
      // An e or *^ exponent uses the mantissa radix. Hexadecimal p uses
      // base two, so a displaced hex digit accounts for four exponent bits.
      if ((c == 'e') || (c == 'E')) {
        goto exponent;
      }
      if ((c == 'p') || (c == 'P')) {
        if (numer.base == hexadecimal_radix) {
          numer.base_for_exponent = 2;
          exponent_offset_scale = bits_per_hex_digit;
          goto exponent;
        }
        else {
          goto unexpected_char;
        }
      }
      if (c == '*') {
        if (!is.get(c)) {
          return V_CVT_STR_UNK;
        }
        if (c != '^') {
          goto unexpected_char;
        }
      exponent:
        state = EXPONENT;
        PPL_ASSERT(numer.base >= 2);
        const long l_max = Encoded_Max;
        max_exp_div = static_cast<unsigned long>(l_max) / decimal_radix;
        max_exp_rem = static_cast<int>(l_max % decimal_radix);
        if (!is.get(c)) {
          return V_CVT_STR_UNK;
        }
        if (c == '-') {
          numer.neg_exponent = true;
          break;
        }
        if (c == '+') {
          break;
        }
        continue;
      }
      (void) is.unget();
      goto ok;
    case EXPONENT:
      const int d = get_digit(c, decimal_radix);
      if (d >= 0) {
        empty_exponent = false;
        // Test the next decimal digit before forming its contribution, so
        // excessive exponent magnitudes are rejected without overflow.
        if ((numer.exponent > max_exp_div)
            || ((numer.exponent == max_exp_div) && (d > max_exp_rem))) {
          return V_CVT_STR_UNK;
        }
        numer.exponent = (decimal_radix * numer.exponent) + static_cast<unsigned long>(d);
        break;
      }
      if (empty_exponent) {
        goto unexpected_char;
      }
      (void) is.unget();
      goto ok;
    }
    (void) is.get(c);
  } while (!is.fail());

  if (empty_mantissa || ((state == EXPONENT) && empty_exponent) || is.bad()) {
    return V_CVT_STR_UNK;
  }

 ok:
  {
    // Strip trailing zeros without changing the value, then combine that
    // adjustment and the fractional-digit offset with the explicit exponent.
    std::string::size_type n = numer.mantissa.size();
    while ((n > 0) && (numer.mantissa[n - 1] == '0')) {
      --n;
      if (exponent_offset == std::numeric_limits<long>::max()) {
        return V_CVT_STR_UNK;
      }
      ++exponent_offset;
    }
    (void) numer.mantissa.erase(n);
    const bool negative_offset = exponent_offset < 0;
    const unsigned long raw_offset = static_cast<unsigned long>(exponent_offset);
    const unsigned long offset = negative_offset ? 0UL - raw_offset : raw_offset;
    // Hexadecimal p exponents use four bits per fractional hex digit.
    if (offset > Magnitude_Max / exponent_offset_scale
        || !sum_sign<Magnitude_Max>(numer.neg_exponent, numer.exponent,
                                   negative_offset, offset * exponent_offset_scale)) {
      return V_CVT_STR_UNK;
    }
    return V_EQ;
  }

 unexpected_char:
  (void) is.unget();
  return V_CVT_STR_UNK;
}

/*! \if Include_Implementation_Details
  \brief
  Parses one numerator with an optional immediately following denominator.

  A slash requires a finite denominator part; otherwise base == 0 marks its
  absence. The two exponent scales are normalized after parsing.
  A special numerator propagates its outcome directly.

  @satisfies PPL-SPEC-000525
  @satisfies PPL-SPEC-000526

  \endif
*/
static Result
parse_number(std::istream& is, number_struct& numer, number_struct& denom) {
  // Read the numerator.
  Result r = parse_number_part(is, numer);
  if (r != V_EQ) {
    return r;
  }
  char c{};
  (void) is.get(c);
  if (is.bad()) {
    return V_CVT_STR_UNK;
  }
  if (!is) {
    denom.base = 0;
    return r;
  }
  if (c != '/') {
    (void) is.unget();
    denom.base = 0;
    return r;
  }
  // Read the denominator.
  r = parse_number_part(is, denom);
  if (r != V_EQ) {
    return V_CVT_STR_UNK;
  }
  return V_EQ;
}


namespace {

// The primes that can divide a text radix. Fractional binary logarithm
// bounds use floor(log2(p) * log2_unit) = floor(log2(p^log2_unit)).
// The integer for each odd prime strictly underestimates the logarithm by
// less than one unit. Prime 2 has an exact logarithm.
constexpr unsigned long log2_unit = 65536;
struct Radix_Prime {
  unsigned int prime;
  unsigned long log2_lower;
};
constexpr std::array radix_primes{
  Radix_Prime{2, 65536}, Radix_Prime{3, 103872}, Radix_Prime{5, 152169},
  Radix_Prime{7, 183982}, Radix_Prime{11, 226717}, Radix_Prime{13, 242512},
  Radix_Prime{17, 267875}, Radix_Prime{19, 278392}, Radix_Prime{23, 296456},
  Radix_Prime{29, 318372}, Radix_Prime{31, 324678}
};

// Signed exponents stay small even when the corresponding powers cannot
// fit in a GMP integer. They can require more than one machine word.
using Radix_Scale = std::array<mpz_class, radix_primes.size()>;

/*! @satisfies PPL-SPEC-000525 */
void add_radix_scale(Radix_Scale& scale, const number_struct& part,
                     bool denominator) {
  if (part.exponent == 0) {
    return;
  }
  unsigned int base = part.base_for_exponent;
  const bool negative = part.neg_exponent != denominator;
  for (std::size_t i = 0; base != 1; ++i) {
    const unsigned int prime = radix_primes[i].prime;
    while (base % prime == 0) {
      base /= prime;
      if (negative) {
        scale[i] -= part.exponent;
      }
      else {
        scale[i] += part.exponent;
      }
    }
  }
}

/*! @satisfies PPL-SPEC-000525 */
void cancel_mantissa_scale(mpz_class& mantissa, mpz_class& scale,
                           unsigned int factor) {
  const mpz_class prime(factor);
  mpz_class reduced;
  const unsigned long removed
    = mpz_remove(reduced.get_mpz_t(), mantissa.get_mpz_t(), prime.get_mpz_t());
  if (removed == 0) {
    return;
  }
  if (scale >= removed) {
    scale -= removed;
    mantissa.swap(reduced);
  }
  else {
    // The restored power divides the original mantissa.
    mpz_class power;
    mpz_ui_pow_ui(power.get_mpz_t(), factor, removed - scale.get_ui());
    mantissa = reduced * power;
    scale = 0;
  }
}

/*! @satisfies PPL-SPEC-000527
    @satisfies PPL-SPEC-000528 */
Result classify_input_magnitude(mpq_class& value, const Radix_Scale& scale,
                                int min_exp, int max_exp) {
  // For an n-bit nonzero integer, 2^(n-1) <= |x| < 2^n.
  const auto numer_bits
    = static_cast<unsigned long>(mpz_sizeinbase(value.get_num().get_mpz_t(), 2));
  const auto denom_bits
    = static_cast<unsigned long>(mpz_sizeinbase(value.get_den().get_mpz_t(), 2));
  mpz_class lower(numer_bits - 1);
  mpz_class upper(numer_bits);
  lower -= denom_bits;
  upper -= denom_bits - 1;
  lower *= log2_unit;
  upper *= log2_unit;
  for (std::size_t i = 0; i != scale.size(); ++i) {
    const auto& prime = radix_primes[i];
    const unsigned long lo = prime.log2_lower;
    const unsigned long hi = lo + (prime.prime != 2);
    const bool negative = scale[i] < 0;
    lower += scale[i] * (negative ? hi : lo);
    upper += scale[i] * (negative ? lo : hi);
  }
  const bool negative = value.get_num() < 0;
  if (lower >= mpz_class(max_exp) * log2_unit) {
    return negative ? V_LT_INF : V_GT_SUP;
  }
  if (upper <= mpz_class(min_exp) * log2_unit) {
    // Both the actual value and this signed representative are below the
    // smallest rounding boundary. Delegate the relation and stored bound
    // to the ordinary rational conversion.
    value.get_num() = negative ? -1 : 1;
    value.get_den() = 1;
    mpz_mul_2exp(value.get_den().get_mpz_t(), value.get_den().get_mpz_t(),
                 static_cast<unsigned long>(1 - min_exp));
    return V_EQ;
  }
  return V_LGE; // A range boundary remains possible.
}

// GMP's integer allocation and used-limb counters are signed ints. Keep
// room for extra limbs used by multiplication and temporary GMP arithmetic.
// The bit count itself must also be representable as an unsigned long.
constexpr unsigned long gmp_input_limb_limit = std::min(
  static_cast<unsigned long>(std::numeric_limits<int>::max() - 2),
  std::numeric_limits<unsigned long>::max() / GMP_NUMB_BITS);
constexpr unsigned long gmp_input_bit_limit
  = gmp_input_limb_limit * GMP_NUMB_BITS;

/*! @satisfies PPL-SPEC-000526 */
bool input_scale_fits(const mpq_class& value, const Radix_Scale& scale,
                      unsigned long bit_limit) {
  mpz_class numer_bits
    = static_cast<unsigned long>(mpz_sizeinbase(value.get_num().get_mpz_t(), 2));
  mpz_class denom_bits
    = static_cast<unsigned long>(mpz_sizeinbase(value.get_den().get_mpz_t(), 2));
  for (std::size_t i = 0; i != scale.size(); ++i) {
    const unsigned int bits = std::bit_width(radix_primes[i].prime - 1);
    if (scale[i] >= 0) {
      numer_bits += bits * scale[i];
    }
    else {
      denom_bits -= bits * scale[i];
    }
  }
  return numer_bits <= bit_limit && denom_bits <= bit_limit;
}

/*! Bound extra exact expansion beyond the amount of numeric data in
  the input token. The expanded result of compact exponent syntax must
  fit this allowance before any remaining radix power is constructed.

  @satisfies PPL-SPEC-000526 */
constexpr unsigned long input_exponent_bit_allowance = 1UL << 26;

/*! @satisfies PPL-SPEC-000526 */
bool input_expansion_fits(const Radix_Scale& scale,
                          const number_struct& numer,
                          const number_struct& denom) {
  mpz_class numer_bits = 0;
  mpz_class denom_bits = 0;
  for (std::size_t i = 0; i != scale.size(); ++i) {
    const unsigned int bits = std::bit_width(radix_primes[i].prime - 1);
    if (scale[i] >= 0) {
      numer_bits += bits * scale[i];
    }
    else {
      denom_bits -= bits * scale[i];
    }
  }
  // Count the literal digits before normalization. Digit runs already
  // present in the input can contribute to the scale without amplifying
  // the written data.
  mpz_class allowance = numer.written_mantissa_digits;
  allowance *= std::bit_width(numer.base - 1);
  if (denom.base != 0) {
    mpz_class written = denom.written_mantissa_digits;
    written *= std::bit_width(denom.base - 1);
    allowance += written;
  }
  allowance *= 2;
  allowance += input_exponent_bit_allowance;
  return numer_bits <= allowance && denom_bits <= allowance;
}

} // namespace

/*!
  @satisfies PPL-SPEC-000525 Builds the exact token value when needed.
  @satisfies PPL-SPEC-000526 Canonicalizes finite input and reports stream outcomes.
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
Result input_mpq(mpq_class& to, std::istream& is, int min_exp, int max_exp) {
  number_struct numer;
  number_struct denom;
  const Result r = parse_number(is, numer, denom);
  if (r == V_CVT_STR_UNK || is.bad() || (is.fail() && !is.eof())) {
    is.setstate(is.failbit);
    return V_CVT_STR_UNK;
  }
  is.clear(is.rdstate() & ~is.failbit);
  if (r != V_EQ) {
    return r;
  }
  if (denom.base != 0 && denom.mantissa.empty()) {
    return V_NAN;
  }
  if (numer.mantissa.empty()) {
    to = 0;
    return V_EQ;
  }
  if (numer.mantissa.size() > gmp_input_bit_limit / std::bit_width(numer.base - 1)
      || (denom.base != 0
          && denom.mantissa.size() > gmp_input_bit_limit / std::bit_width(denom.base - 1))) {
    is.setstate(is.failbit);
    return V_CVT_STR_UNK;
  }
  mpz_class& n = to.get_num();
  mpz_class& d = to.get_den();
  (void) mpz_set_str(n.get_mpz_t(), numer.mantissa.c_str(),
                     static_cast<int>(numer.base));
  if (numer.neg_mantissa != denom.neg_mantissa) {
    n = -n;
  }
  if (denom.base == 0) {
    d = 1;
  }
  else {
    (void) mpz_set_str(d.get_mpz_t(), denom.mantissa.c_str(),
                       static_cast<int>(denom.base));
    to.canonicalize();
  }
  if (numer.exponent == 0 && denom.exponent == 0) {
    return V_EQ;
  }

  // Merge prime factors before constructing any powers. This also handles
  // scales whose radices differ and scales canceled by the other mantissa.
  Radix_Scale scale;
  add_radix_scale(scale, numer, false);
  add_radix_scale(scale, denom, true);
  for (std::size_t i = 0; i != scale.size(); ++i) {
    const unsigned int prime = radix_primes[i].prime;
    if (scale[i] > 0) {
      cancel_mantissa_scale(d, scale[i], prime);
    }
    else if (scale[i] < 0) {
      scale[i] = -scale[i];
      cancel_mantissa_scale(n, scale[i], prime);
      scale[i] = -scale[i];
    }
  }
  if (max_exp != 0) {
    const Result magnitude = classify_input_magnitude(to, scale, min_exp, max_exp);
    if (magnitude != V_LGE) {
      return magnitude;
    }
  }
  if (!input_expansion_fits(scale, numer, denom)
      || !input_scale_fits(to, scale, gmp_input_bit_limit)) {
    is.setstate(is.failbit);
    return V_CVT_STR_UNK;
  }

  // The factors still to be applied appear on only one side and have no
  // counterpart in the opposing mantissa. The rational remains canonical.
  mpz_class power;
  for (std::size_t i = 0; i != scale.size(); ++i) {
    const int sign = ::sgn(scale[i]);
    if (sign == 0) {
      continue;
    }
    mpz_class& side = sign > 0 ? n : d;
    mpz_ui_pow_ui(power.get_mpz_t(), radix_primes[i].prime, scale[i].get_ui());
    side *= power;
  }
  return V_EQ;
}

/*! @satisfies PPL-SPEC-000525
    @satisfies PPL-SPEC-000526 */
Result input_mpq(mpq_class& to, std::istream& is) {
  return input_mpq(to, is, 0, 0);
}

/*!
  @satisfies PPL-SPEC-000529 Builds exact finite decimal text.
    The temporary rational q is overwritten. */
std::string float_mpq_to_string(mpq_class& q) {
  const mpz_ptr n = q.get_num().get_mpz_t();
  const mpz_ptr d = q.get_den().get_mpz_t();
  const unsigned long decimals = mpz_sizeinbase(d, 2) - 1;
  // For denominator 2^decimals, n/2^decimals = (n*5^decimals)/10^decimals.
  // Reuse d for the multiplier; q is temporary workspace.
  if (decimals != 0) {
    mpz_ui_pow_ui(d, decimal_radix / 2UL, decimals);
    mpz_mul(n, n, d);
  }
  // Decimal radix passed to GMP's text conversion functions.
  constexpr int output_radix = 10;
  size_t bufsize = mpz_sizeinbase(n, output_radix);
  if (bufsize <= decimals) {
    // Allow a sign, leading zero, decimal point and terminator.
    bufsize = decimals + 1 + 1 + 1 + 1;
  }
  else {
    // Allow a sign, decimal point and terminator.
    bufsize += 1 + 1 + 1;
  }
  std::vector<char> buffer(bufsize);
  char* const buf = &buffer[0];
  (void) mpz_get_str(buf, output_radix, n);
  if (decimals != 0) {
    // Keep the optional sign outside the magnitude's decimal placement.
    char* const digits = &buffer[(buf[0] == '-') ? size_t{1} : size_t{0}];
    const size_t len = strlen(digits);
    if (decimals < len) {
      memmove(&digits[len - decimals + 1], &digits[len - decimals], decimals + 1);
      digits[len - decimals] = '.';
    }
    else {
      const size_t zeroes = decimals - len;
      memmove(&digits[2 + zeroes], &digits[0], len + 1);
      digits[0] = '0';
      digits[1] = '.';
      memset(&digits[2], '0', zeroes);
    }
  }
  return buf;
}

} // namespace Checked

} // namespace Parma_Polyhedra_Library
