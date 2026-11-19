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
        if ((c != '0') || !numer.mantissa.empty()) {
          numer.mantissa += c;
        }
        empty_mantissa = false;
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
        empty_mantissa = true;
        state = INTEGER;
        break;
      }
      goto integer;
    case INTEGER:
      if (get_digit(c, numer.base) >= 0) {
        if ((c != '0') || !numer.mantissa.empty()) {
          numer.mantissa += c;
        }
        empty_mantissa = false;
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
        --exponent_offset;
        if ((c != '0') || !numer.mantissa.empty()) {
          numer.mantissa += c;
        }
        empty_mantissa = false;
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
      ++exponent_offset;
    }
    (void) numer.mantissa.erase(n);
    bool neg{};
    if (exponent_offset < 0) {
      neg = true;
      exponent_offset = -exponent_offset;
    }
    else {
      neg = false;
    }
    // Convert the mantissa displacement to exponent units before combining
    // the signed magnitudes; hexadecimal p exponents need a factor of four.
    if (!sum_sign<Magnitude_Max>(
          numer.neg_exponent, numer.exponent, neg,
          static_cast<unsigned long>(exponent_offset) * exponent_offset_scale)) {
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
  absence. When both parts use the same mantissa and exponent radices,
  cancel signed exponent magnitudes before constructing powers, reducing
  later exact-arithmetic work. A special numerator propagates its outcome
  directly.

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
  if ((numer.base == denom.base)
      && (numer.base_for_exponent == denom.base_for_exponent)) {
    if (sum_sign(numer.neg_exponent, numer.exponent,
                 !denom.neg_exponent, denom.exponent)) {
      if (numer.neg_exponent) {
        denom.neg_exponent = false;
        denom.exponent = numer.exponent;
        numer.exponent = 0;
      }
      else {
        denom.exponent = 0;
      }
    }
  }
  return V_EQ;
}


/*!
  @satisfies PPL-SPEC-000525 Builds the exact token value.
    @satisfies PPL-SPEC-000526 Canonicalizes finite input and reports stream outcomes. */
Result
input_mpq(mpq_class& to, std::istream& is) {
  number_struct numer_struct;
  number_struct denom_struct;
  const Result r = parse_number(is, numer_struct, denom_struct);
  if (r == V_CVT_STR_UNK) {
    is.setstate(is.failbit);
    return r;
  }
  is.clear(is.rdstate() & ~is.failbit);
  if (r != V_EQ) {
    return r;
  }
  if ((denom_struct.base != 0) && denom_struct.mantissa.empty()) {
      return V_NAN;
  }
  if (numer_struct.mantissa.empty()) {
    to = 0;
    return V_EQ;
  }
  const mpz_ptr numer = to.get_num().get_mpz_t();
  const mpz_ptr denom = to.get_den().get_mpz_t();
  (void) mpz_set_str(numer, numer_struct.mantissa.c_str(),
              static_cast<int>(numer_struct.base));
  if (denom_struct.base != 0) {
    if (numer_struct.neg_mantissa != denom_struct.neg_mantissa) {
      mpz_neg(numer, numer);
    }
    (void) mpz_set_str(denom, denom_struct.mantissa.c_str(),
                static_cast<int>(denom_struct.base));
    if ((numer_struct.exponent != 0) || (denom_struct.exponent != 0)) {
      // Multiply the exponents into the numerator and denominator.
      mpz_t z{};
      mpz_init(z);
      if (numer_struct.exponent != 0) {
        mpz_ui_pow_ui(z,
                      static_cast<unsigned long>(numer_struct.base_for_exponent),
                      numer_struct.exponent);
        if (numer_struct.neg_exponent) {
          mpz_mul(denom, denom, z);
        }
        else {
          mpz_mul(numer, numer, z);
        }
      }
      if (denom_struct.exponent != 0) {
        mpz_ui_pow_ui(z,
                      static_cast<unsigned long>(denom_struct.base_for_exponent),
                      denom_struct.exponent);
        if (denom_struct.neg_exponent) {
          mpz_mul(numer, numer, z);
        }
        else {
          mpz_mul(denom, denom, z);
        }
      }
      mpz_clear(z);
    }
  }
  else {
    if (numer_struct.neg_mantissa) {
      mpz_neg(numer, numer);
    }
    if (numer_struct.exponent != 0) {
      if (numer_struct.neg_exponent) {
        // Add the negative exponent as a denominator.
        mpz_ui_pow_ui(denom,
                      static_cast<unsigned long>(numer_struct.base_for_exponent),
                      numer_struct.exponent);
        goto end;
      }
      // Multiply the exponent into the numerator.
      mpz_t z{};
      mpz_init(z);
      mpz_ui_pow_ui(z,
                    static_cast<unsigned long>(numer_struct.base_for_exponent),
                      numer_struct.exponent);
      mpz_mul(numer, numer, z);
      mpz_clear(z);
    }
    mpz_set_ui(denom, 1UL);
    return V_EQ;
  }
 end:
  // GMP operators require rationals in canonical form.
  to.canonicalize();
  return V_EQ;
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
