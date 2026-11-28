/* Test the exponent expansion limit of numeric text input.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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

// Compact exponent syntax has a separate exact expansion budget.
// Read exact values with ROUND_CHECK to verify the conversion relation.
#include "ppl.hh"
#include <iostream>
#include <sstream>
#include <string>

namespace PPL = Parma_Polyhedra_Library;

namespace {

typedef PPL::Checked_Number<mpq_class, PPL::Extended_Number_Policy> Q;
typedef PPL::Checked_Number<mpz_class, PPL::Extended_Number_Policy> Z;
typedef PPL::Checked_Number<double, PPL::Extended_Number_Policy> D;
typedef PPL::Checked_Number<signed char, PPL::Extended_Number_Policy> I8;

unsigned failures = 0;

template <typename N>
bool
rejected(const std::string& token) {
  N x;
  std::istringstream is(token);
  return input(x, is, PPL::ROUND_UP) == PPL::V_CVT_STR_UNK
    && is.fail();
}

void
check(bool ok, const char* what) {
  if (!ok) {
    std::cerr << "FAILED: " << what << '\n';
    ++failures;
  }
}

} // namespace

/*!
  \brief Run the numericexponentlimit1 controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure.
  @verifies PPL-SPEC-000526
  @verifies PPL-SPEC-000527
  @verifies PPL-SPEC-000528
*/
int main() {
  // Arbitrary-precision destinations: numerator and denominator expansion.
  check(rejected<Q>("1e17000000"), "mpq 1e17000000");
  check(rejected<Q>("1e-17000000"), "mpq 1e-17000000");
  check(rejected<Q>("3/1e17000000"), "mpq 3/1e17000000");
  check(rejected<Q>("0x1p68000000"), "mpq 0x1p68000000");
  check(rejected<Q>("7^^1e30000000"), "mpq 7^^1e30000000");
  check(rejected<Z>("-1e17000000"), "mpz -1e17000000");

  // Moderate exponents still give the exact value.
  {
    Q x;
    std::istringstream is("12e100000");
    check(input(x, is, PPL::ROUND_CHECK) == PPL::V_EQ && !is.fail(),
          "mpq 12e100000 accepted");
    mpz_class p;
    mpz_ui_pow_ui(p.get_mpz_t(), 10, 100000);
    check(raw_value(x) == mpq_class(12 * p), "mpq 12e100000 exact");
  }
  {
    Z x;
    std::istringstream is("0x1p1000000 next");
    check(input(x, is, PPL::ROUND_CHECK) == PPL::V_EQ,
          "mpz 0x1p1000000 accepted");
    std::string rest;
    is >> rest;
    check(rest == "next", "delimiter retained");
    mpz_class p(1);
    p <<= 1000000;
    check(raw_value(x) == p, "mpz 0x1p1000000 exact");
  }
  {
    // A cancelled scale is not an expansion.
    Q x;
    std::istringstream is("1e40000000/1e40000000");
    check(input(x, is, PPL::ROUND_CHECK) == PPL::V_EQ
          && raw_value(x) == 1, "mpq cancelled exponents");
  }

  {
    // The decimal zeros are part of the written mantissa.
    Q x;
    std::istringstream is(std::string("1") + std::string(8192, '0'));
    mpz_class expected;
    mpz_ui_pow_ui(expected.get_mpz_t(), 10, 8192);
    check(input(x, is, PPL::ROUND_CHECK) == PPL::V_EQ
          && !is.fail() && raw_value(x) == expected,
          "explicit trailing zeros remain valid");
  }

  {
    // Written zero digits count even when they are not significant: the
    // single significant digit is displaced by 17000001 places, which needs
    // more than the 2^26-bit allowance alone.
    Q x;
    std::istringstream is("0." + std::string(17000000, '0') + "1 next");
    mpz_class denominator;
    mpz_ui_pow_ui(denominator.get_mpz_t(), 10, 17000001);
    check(input(x, is, PPL::ROUND_CHECK) == PPL::V_EQ && !is.fail()
          && raw_value(x) == mpq_class(mpz_class(1), denominator),
          "long written fraction remains valid");
    std::string rest;
    is >> rest;
    check(rest == "next", "long written fraction delimiter retained");
  }

  // Native range classification can finish before any exact expansion.
  {
    D x;
    std::istringstream is("1e17000000");
    const PPL::Result r = input(x, is, PPL::ROUND_UP);
    check(!is.fail() && PPL::is_plus_infinity(x)
          && PPL::result_class(r) == PPL::VC_PLUS_INFINITY,
          "double overflow classified");
  }
  {
    D x;
    std::istringstream is("1e-17000000");
    check(input(x, is, PPL::ROUND_DOWN) != PPL::V_CVT_STR_UNK
          && !is.fail() && raw_value(x) == 0.0, "double underflow classified");
  }
  {
    I8 x;
    std::istringstream is("-1e17000000");
    check(input(x, is, PPL::ROUND_DOWN) != PPL::V_CVT_STR_UNK
          && !is.fail() && PPL::is_minus_infinity(x), "int8 overflow classified");
  }
  return failures == 0 ? 0 : 1;
}
