/* Exact integral Bezout computation in floating storage.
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
#include <cfenv>
#include <cmath>
#include <limits>

namespace {

//! Converts a finite binary value exactly, without PPL conversion helpers.
/*!
  @verifies PPL-SPEC-001661
*/
template <typename F>
mpq_class
binary_value(const F value) {
  if (value == F(0)) {
    return mpq_class(0);
  }
  int exponent = 0;
  F fraction = std::frexp(std::fabs(value), &exponent);
  mpz_class significand(0);
  for (int bit = 0; bit < std::numeric_limits<F>::digits; ++bit) {
    fraction *= F(2);
    significand *= 2;
    if (fraction >= F(1)) {
      ++significand;
      fraction -= F(1);
    }
  }
  mpz_class denominator(1);
  exponent -= std::numeric_limits<F>::digits;
  if (exponent >= 0) {
    mpz_mul_2exp(significand.get_mpz_t(), significand.get_mpz_t(), exponent);
  }
  else {
    mpz_mul_2exp(denominator.get_mpz_t(), denominator.get_mpz_t(), -exponent);
  }
  if (std::signbit(value)) {
    significand = -significand;
  }
  mpq_class result(significand, denominator);
  result.canonicalize();
  return result;
}

//! Admits only integers whose selected floating representation is exact.
/*!
  @verifies PPL-SPEC-001661
*/
template <typename F>
bool
representable(const mpz_class& integer) {
  F value(0);
  const Result status = assign_r(value, integer, ROUND_IGNORE);
  return result_class(status) == VC_NORMAL && std::isfinite(value)
    && binary_value(value) == mpq_class(integer);
}

//! Checks every evaluated integer in an independent Euclidean recurrence.
/*!
  @verifies PPL-SPEC-001661
*/
template <typename F>
bool
admitted_recurrence(const mpz_class& first, const mpz_class& second) {
  mpz_class a = abs(first);
  mpz_class b = abs(second);
  if (!representable<F>(first) || !representable<F>(second)
      || !representable<F>(a) || !representable<F>(b)) {
    return false;
  }
  mpz_class s(1);
  mpz_class t(0);
  mpz_class u(0);
  mpz_class v(1);
  while (b != 0 && a != b) {
    const mpz_class q = a / b;
    const mpz_class qb = q * b;
    const mpz_class qu = q * u;
    const mpz_class qv = q * v;
    const mpz_class remainder = a - qb;
    const mpz_class next_s = s - qu;
    const mpz_class next_t = t - qv;
    for (const mpz_class& value : {q, qb, qu, qv, remainder, next_s, next_t}) {
      if (!representable<F>(value)) {
        return false;
      }
    }
    a = b;
    b = remainder;
    s = u;
    t = v;
    u = next_s;
    v = next_t;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001661
*/
const std::array<Rounding_Dir, 8> requests = {{
  ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
  ROUND_DOWN | ROUND_STRICT_RELATION,
  ROUND_UP | ROUND_STRICT_RELATION,
  ROUND_IGNORE | ROUND_STRICT_RELATION,
  ROUND_NOT_NEEDED, ROUND_NOT_NEEDED | ROUND_STRICT_RELATION
}};

//! Checks an exact gcd and identity, without selecting a unique coefficient pair.
/*!
  @verifies PPL-SPEC-001661
*/
template <typename F, typename Policy>
bool
check_pair(const mpz_class& first, const mpz_class& second) {
  if (!admitted_recurrence<F>(first, second)) {
    return false;
  }
  using Number = Checked_Number<F, Policy>;
  Number x;
  Number y;
  if (assign_r(x, first, ROUND_NOT_NEEDED) != V_EQ
      || assign_r(y, second, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  mpz_class expected;
  mpz_gcd(expected.get_mpz_t(), first.get_mpz_t(), second.get_mpz_t());
  for (const Rounding_Dir direction : requests) {
    Number g;
    Number s;
    Number t;
    const int hardware_direction = std::fegetround();
    const Result status = gcdext_assign_r(g, s, t, x, y, direction);
    if (std::fegetround() != hardware_direction || status != V_EQ
        || !std::isfinite(g.raw_value()) || !std::isfinite(s.raw_value())
        || !std::isfinite(t.raw_value())) {
      return false;
    }
    const mpq_class exact_s = binary_value(s.raw_value());
    const mpq_class exact_t = binary_value(t.raw_value());
    if (exact_s.get_den() != 1 || exact_t.get_den() != 1
        || binary_value(g.raw_value()) != mpq_class(expected)
        || first * exact_s + second * exact_t != mpq_class(expected)
        || binary_value(x.raw_value()) != mpq_class(first)
        || binary_value(y.raw_value()) != mpq_class(second)) {
      nout << "Floating Bezout: digits=" << std::numeric_limits<F>::digits
           << ", x=" << first << ", y=" << second
           << ", direction=" << direction << '\n';
      return false;
    }
  }
  return true;
}

//! Exercises small values and a quotient just below an integer boundary.
/*!
  @verifies PPL-SPEC-001661
*/
template <typename F, typename Policy>
bool
floating_matrix() {
  for (const int first : {-7, -2, -1, 0, 1, 2, 7}) {
    for (const int second : {-7, -2, -1, 0, 1, 2, 7}) {
      if (!check_pair<F, Policy>(mpz_class(first), mpz_class(second))) {
        return false;
      }
    }
  }

  // Choose an odd exponent: 2^k+1 is then divisible by three. The ratio
  // 2^k / ((2^k+1)/3) is below three but upward division can round to three.
  // The Euclidean quotients are 2, 1, b-1; all recurrence integers fit.
  const int digits = std::numeric_limits<F>::digits;
  const int exponent = digits + (digits % 2 == 0 ? 1 : 0);
  mpz_class a(1);
  mpz_mul_2exp(a.get_mpz_t(), a.get_mpz_t(), exponent);
  const mpz_class b = (a + 1) / 3;
  for (const int first_sign : {-1, 1}) {
    for (const int second_sign : {-1, 1}) {
      const mpz_class first = first_sign * a;
      const mpz_class second = second_sign * b;
      if (!check_pair<F, Policy>(first, second)
          || !check_pair<F, Policy>(second, first)) {
        return false;
      }
    }
  }
  return true;
}

//! Runs both checked-policy variants for each supported floating storage.
/*!
  @verifies PPL-SPEC-001661
*/
template <typename... F>
bool
all_floating_matrices() {
  return ((floating_matrix<F, Extended_Number_Policy>()
           && floating_matrix<F, Debug_WRD_Extended_Number_Policy>()) && ...);
}

/*! @verifies PPL-SPEC-001661 Checks exact floating Bezout recurrence.

  The rational oracle extracts every binary significand bit independently.
  The boundary family would reject an ordinary rounded quotient followed
  by truncation, even though its integer inputs and intermediates fit.
*/
bool
floating_bezout_integer_quotients() {
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = result && all_floating_matrices<float>();
#endif
#if PPL_SUPPORTED_DOUBLE
  result = result && all_floating_matrices<double>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = result && all_floating_matrices<long double>();
#endif
  return result;
}

} // namespace

BEGIN_MAIN
DO_TEST(floating_bezout_integer_quotients);
END_MAIN
