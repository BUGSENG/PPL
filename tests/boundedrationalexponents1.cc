/* Test bounded rational parser exponent histories.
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
#include <initializer_list>
#include <limits>
#include <sstream>
#include <string>

namespace {

/* @verifies PPL-SPEC-000525
   @verifies PPL-SPEC-000526 */
using Rational = Checked_Number<mpq_class, Extended_Number_Policy>;

/* @verifies PPL-SPEC-000525
   @verifies PPL-SPEC-000526 */
bool
parse_exact_with_suffix(const std::string& text, const mpq_class& expected) {
  const mpq_class initial(17, 19);
  Rational actual(initial, ROUND_NOT_NEEDED);
  const Rational saved(actual);
  std::istringstream stream(text + ";tail");
  const Result status = input(actual, stream, ROUND_UP);
  if (status != V_EQ || stream.fail() || stream.bad() ||
      actual.raw_value() != expected || saved.raw_value() != initial ||
      stream.peek() != ';') {
    return false;
  }
  std::string remaining;
  std::getline(stream, remaining);
  return remaining == ";tail";
}

/*!
  \brief Check zero numerators do not expand uncombined enormous exponents.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
bool
zero_numerators_do_not_expand_uncombined_enormous_exponents() {
  const std::string limit = std::to_string(std::numeric_limits<long>::max());
  for (const char* numerator_sign : {"", "-"}) {
    for (const char* denominator_sign : {"", "-"}) {
      // On the configured native widths, combining these normalized signed
      // exponents exceeds ULONG_MAX. The nonzero denominator remains positive
      // or negative, and every quotient is exactly zero. input_mpq returns at
      // its empty-numerator branch before any mpz_ui_pow_ui call.
      const std::string positive = std::string(numerator_sign) + "0e" +
                                   limit + "/" + denominator_sign + "0.01e-" +
                                   limit;
      const std::string negative = std::string(numerator_sign) + "0e-" +
                                   limit + "/" + denominator_sign + "100e" +
                                   limit;
      if (!parse_exact_with_suffix(positive, mpq_class(0)) ||
          !parse_exact_with_suffix(negative, mpq_class(0))) {
        return false;
      }
    }
  }
  // An ordinary fresh parse checks continued public API use, independently
  // of all destinations and stream states above.
  return parse_exact_with_suffix("7/9", mpq_class(7, 9));
}

/*!
  \brief Check nonzero equal exponents cancel before rational
  materialization.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000525
  @verifies PPL-SPEC-000526
*/
bool
nonzero_equal_exponents_cancel_before_rational_materialization() {
  const std::string limit = std::to_string(std::numeric_limits<long>::max());
  // Both normalized exponents cancel exactly. No remaining exponent reaches
  // the GMP power calls, even when a fractional mantissa moves the normalized
  // magnitude two beyond the permitted explicit exponent magnitude.
  return parse_exact_with_suffix("21e" + limit + "/14e" + limit,
                                 mpq_class(3, 2)) &&
         parse_exact_with_suffix("-21e-" + limit + "/14e-" + limit,
                                 mpq_class(-3, 2)) &&
         parse_exact_with_suffix("21e" + limit + "/-14e" + limit,
                                 mpq_class(-3, 2)) &&
         parse_exact_with_suffix("21.00e" + limit + "/14e" + limit,
                                 mpq_class(3, 2)) &&
         parse_exact_with_suffix("0.21e-" + limit + "/0.14e-" + limit,
                                 mpq_class(3, 2)) &&
         parse_exact_with_suffix("-0.21e-" + limit + "/-0.14e-" + limit,
                                 mpq_class(3, 2));
}

} // namespace

BEGIN_MAIN
DO_TEST(zero_numerators_do_not_expand_uncombined_enormous_exponents);
DO_TEST(nonzero_equal_exponents_cancel_before_rational_materialization);
END_MAIN
