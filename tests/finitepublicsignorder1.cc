/* Test public finite signs and order with built-in checked policies.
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
#include <cstddef>
#include <limits>

namespace {

/* @verifies PPL-SPEC-000575 */
template <typename Raw>
using Number = Checked_Number<Raw, Check_Overflow_Policy<Raw>>;

/* @verifies PPL-SPEC-000575 */
bool
has_expected_order(int result, std::size_t left, std::size_t right) {
  return left < right ? result < 0
                      : (left == right ? result == 0 : result > 0);
}

/* @verifies PPL-SPEC-000575 */
template <typename Raw, std::size_t N>
bool
finite_ordered_cases(const std::array<Raw, N>& values,
                     const std::array<int, N>& signs) {
  static_assert(N >= 4,
                "The ordered table must have distinct first/last entries.");
  std::array<Number<Raw>, N> checked;
  for (std::size_t i = 0; i != N; ++i) {
    if (assign_r(checked[i], values[i], ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
  }
  const std::array<Number<Raw>, N> snapshots(checked);
  for (std::size_t i = 0; i != N; ++i) {
    // Qualifying the public wrapper avoids accidentally selecting GMP's
    // global sign overload when the raw type is mpz_class or mpq_class.
    if (Parma_Polyhedra_Library::sgn(checked[i]) != signs[i] ||
        Parma_Polyhedra_Library::sgn(values[i]) != signs[i]) {
      return false;
    }
    for (std::size_t j = 0; j != N; ++j) {
      // The literal input tables are strictly increasing. The oracle uses
      // their ordinal positions, never a checked comparison or sorting call.
      if (!has_expected_order(
            Parma_Polyhedra_Library::cmp(checked[i], checked[j]), i, j) ||
          !has_expected_order(
            Parma_Polyhedra_Library::cmp(values[i], values[j]), i, j) ||
          !has_expected_order(
            Parma_Polyhedra_Library::cmp(checked[i], values[j]), i, j) ||
          !has_expected_order(
            Parma_Polyhedra_Library::cmp(values[i], checked[j]), i, j)) {
        return false;
      }
    }
    if (checked[i].raw_value() != values[i] ||
        snapshots[i].raw_value() != values[i]) {
      return false;
    }
  }
  // Mutating a checked owner must not change its raw source or saved copy.
  // Every actual table has at least four strictly increasing entries.
  const Raw original_first(values[0]);
  if (assign_r(checked[0], values[N - 1], ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  return checked[0].raw_value() == values[N - 1] &&
         values[0] == original_first &&
         snapshots[0].raw_value() == original_first &&
         Parma_Polyhedra_Library::sgn(checked[0]) == signs[N - 1] &&
         Parma_Polyhedra_Library::sgn(snapshots[0]) == signs[0];
}

/* @verifies PPL-SPEC-000575 */
template <typename Raw>
bool
native_cases() {
  static_assert(std::numeric_limits<Raw>::is_integer,
                "The finite native table requires an integer type.");
  // Check_Overflow_Policy uses the underlying native numeric limits.
  // Native integers have no reserved NaN/infinity values under this policy,
  // so their actual signed/unsigned minimum and maximum remain finite.
  if constexpr (std::numeric_limits<Raw>::is_signed) {
    const std::array<Raw, 5> values = {
      {std::numeric_limits<Raw>::min(), static_cast<Raw>(-1),
       static_cast<Raw>(0), static_cast<Raw>(1),
       std::numeric_limits<Raw>::max()}};
    const std::array<int, 5> signs = {{-1, -1, 0, 1, 1}};
    return finite_ordered_cases(values, signs);
  } else {
    const std::array<Raw, 4> values = {
      {static_cast<Raw>(0), static_cast<Raw>(1), static_cast<Raw>(2),
       std::numeric_limits<Raw>::max()}};
    const std::array<int, 4> signs = {{0, 1, 1, 1}};
    return finite_ordered_cases(values, signs);
  }
}

/*!
  \brief Check signed narrow and plain char queries respect finite limits.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000575
*/
bool
signed_narrow_and_plain_char_queries_respect_finite_limits() {
  return native_cases<char>() && native_cases<signed char>() &&
         native_cases<short>();
}

/*!
  \brief Check signed wide queries do not negate the minimum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000575
*/
bool
signed_wide_queries_do_not_negate_the_minimum() {
  return native_cases<int>() && native_cases<long>() &&
         native_cases<long long>();
}

/*!
  \brief Check unsigned narrow queries include the full finite maximum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000575
*/
bool
unsigned_narrow_queries_include_the_full_finite_maximum() {
  return native_cases<unsigned char>() && native_cases<unsigned short>();
}

/*!
  \brief Check unsigned wide queries distinguish zero from every positive
  entry.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000575
*/
bool
unsigned_wide_queries_distinguish_zero_from_every_positive_entry() {
  return native_cases<unsigned int>() && native_cases<unsigned long>() &&
         native_cases<unsigned long long>();
}

/*!
  \brief Check unbounded integer queries keep exact huge signed owners.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000575
*/
bool
unbounded_integer_queries_keep_exact_huge_signed_owners() {
  const std::array<mpz_class, 5> values = {
    {mpz_class(
       "-231584178474632390847141970017375815706539969331281128078915168015826259279909",
       10),
     mpz_class(-1), mpz_class(0), mpz_class(1),
     mpz_class(
       "231584178474632390847141970017375815706539969331281128078915168015826259279909",
       10)}};
  const std::array<int, 5> signs = {{-1, -1, 0, 1, 1}};
  return finite_ordered_cases(values, signs);
}

/* @verifies PPL-SPEC-000575 */
mpq_class
fraction(const char* numerator, const char* denominator) {
  mpq_class value;
  value.get_num() = mpz_class(numerator, 10);
  value.get_den() = mpz_class(denominator, 10);
  value.canonicalize();
  return value;
}

/*!
  \brief Check rational queries order tiny and huge canonical fractions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000575
*/
bool
rational_queries_order_tiny_and_huge_canonical_fractions() {
  // H=2^257+37 >13: -H/13 < -1/2 < -1/H <0<1/H<1/2<H/13.
  // All values are exact rationals. No floating conversion supplies an
  // oracle.
  const char* const huge =
    "231584178474632390847141970017375815706539969331281128078915168015826259279909";
  const std::array<mpq_class, 7> values = {
    {fraction(
       "-231584178474632390847141970017375815706539969331281128078915168015826259279909",
       "13"),
     fraction("-1", "2"), fraction("-1", huge), fraction("0", "6"),
     fraction("1", huge), fraction("1", "2"), fraction(huge, "13")}};
  const std::array<int, 7> signs = {{-1, -1, -1, 0, 1, 1, 1}};
  return finite_ordered_cases(values, signs);
}

} // namespace

BEGIN_MAIN
DO_TEST(signed_narrow_and_plain_char_queries_respect_finite_limits);
DO_TEST(signed_wide_queries_do_not_negate_the_minimum);
DO_TEST(unsigned_narrow_queries_include_the_full_finite_maximum);
DO_TEST(unsigned_wide_queries_distinguish_zero_from_every_positive_entry);
DO_TEST(unbounded_integer_queries_keep_exact_huge_signed_owners);
DO_TEST(rational_queries_order_tiny_and_huge_canonical_fractions);
END_MAIN
