/* Test owned congruence dimension copies and exact GMP power additions.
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
#include <initializer_list>

namespace {

/* @verifies PPL-SPEC-000146 */
Linear_Expression
ambient(Linear_Expression expression, dimension_type dimension,
        Representation representation) {
  expression.set_space_dimension(dimension);
  expression.set_representation(representation);
  return expression;
}

/* @verifies PPL-SPEC-000146 */
template <std::size_t N>
bool
matches(const Congruence& actual, const std::array<int, N>& coefficients,
        int constant, int modulus, Representation representation) {
  if (!actual.OK() || actual.space_dimension() != N ||
      actual.representation() != representation ||
      actual.inhomogeneous_term() != constant ||
      actual.modulus() != modulus) {
    return false;
  }
  for (std::size_t i = 0; i != N; ++i) {
    if (actual.coefficient(Variable(static_cast<dimension_type>(i))) !=
        coefficients[i]) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check proper congruence extension preserves literal rows and
  representation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000146
*/
bool
proper_congruence_extension_preserves_literal_rows_and_representation() {
  const Variable A(0), B(1), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    const Congruence source =
      Congruence::create(ambient(2 * A - 3 * B + 5 * C, 3, representation),
                         Coefficient(7), representation) /
      11;
    const Congruence extended(source, dimension_type(5));
    if (!matches(source, std::array<int, 3>{{2, -3, 5}}, -7, 11,
                 representation) ||
        !matches(extended, std::array<int, 5>{{2, -3, 5, 0, 0}}, -7, 11,
                 representation)) {
      return false;
    }
    // The new coordinates are free: the extended row still says
    // 2*A - 3*B + 5*C == 7 (mod 11), with zero D and E coefficients.
  }
  return true;
}

/*!
  \brief Check shrinking congruences truncates coefficients without
  projecting.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000146
*/
bool
shrinking_congruences_truncates_coefficients_without_projecting() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  for (Representation representation : {DENSE, SPARSE}) {
    const Congruence source =
      Congruence::create(
        ambient(2 * A - 3 * B + 5 * C + 7 * D - E, 5, representation),
        Coefficient(4), representation) /
      13;
    const Congruence reduced(source, dimension_type(2));
    const Congruence extended_again(reduced, dimension_type(4));
    if (!matches(source, std::array<int, 5>{{2, -3, 5, 7, -1}}, -4, 13,
                 representation) ||
        !matches(reduced, std::array<int, 2>{{2, -3}}, -4, 13,
                 representation) ||
        !matches(extended_again, std::array<int, 4>{{2, -3, 0, 0}}, -4, 13,
                 representation)) {
      return false;
    }
    // Resizing copies a row prefix. This is substitution of zero for
    // discarded coefficients, and makes no existential-projection claim.
  }
  return true;
}

/*!
  \brief Check equality dimension copies retain the zero modulus and scalar
  constant.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000146
*/
bool
equality_dimension_copies_retain_the_zero_modulus_and_scalar_constant() {
  const Variable A(0), B(1);
  for (Representation representation : {DENSE, SPARSE}) {
    const Congruence source =
      Congruence::create(ambient(A - 2 * B, 2, representation),
                         Coefficient(3), representation) /
      0;
    const Congruence extended(source, dimension_type(4));
    const Congruence unary(source, dimension_type(1));
    const Congruence scalar(source, dimension_type(0));
    if (!matches(source, std::array<int, 2>{{1, -2}}, -3, 0,
                 representation) ||
        !matches(extended, std::array<int, 4>{{1, -2, 0, 0}}, -3, 0,
                 representation) ||
        !matches(unary, std::array<int, 1>{{1}}, -3, 0, representation) ||
        !matches(scalar, std::array<int, 0>{{}}, -3, 0, representation)) {
      return false;
    }
    if (!scalar.is_inconsistent() || scalar.is_tautological()) {
      return false;
    }
    const Congruence homogeneous =
      Congruence::create(ambient(A - 2 * B, 2, representation),
                         Coefficient(0), representation) /
      0;
    const Congruence scalar_true(homogeneous, dimension_type(0));
    if (!matches(scalar_true, std::array<int, 0>{{}}, 0, 0, representation) ||
        !scalar_true.is_tautological() || scalar_true.is_inconsistent()) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check same dimension copies own rows across source mutation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000145
*/
bool
same_dimension_copies_own_rows_across_source_mutation() {
  const Variable A(0), C(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Congruence source =
      Congruence::create(ambient(3 * A - 2 * C, 3, representation),
                         Coefficient(1), representation) /
      5;
    Congruence copy(source, dimension_type(3));
    source /= 2;
    source.set_space_dimension(4);
    const Representation other = representation == DENSE ? SPARSE : DENSE;
    copy.set_representation(other);
    const Congruence shorter(copy, dimension_type(2));
    if (!matches(source, std::array<int, 4>{{3, 0, -2, 0}}, -1, 10,
                 representation) ||
        !matches(copy, std::array<int, 3>{{3, 0, -2}}, -1, 5, other) ||
        !matches(shorter, std::array<int, 2>{{3, 0}}, -1, 5, other)) {
      return false;
    }
    copy.set_space_dimension(5);
    if (!matches(shorter, std::array<int, 2>{{3, 0}}, -1, 5, other) ||
        !matches(copy, std::array<int, 5>{{3, 0, -2, 0, 0}}, -1, 5, other)) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000515 */
using Integer = Checked_Number<mpz_class, Check_Overflow_Policy<mpz_class>>;

/*!
  \brief Check small power additions preserve signed inputs.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000515
*/
bool
small_power_additions_preserve_signed_inputs() {
  const std::array<int, 3> values = {{-2, 0, 5}};
  const std::array<int, 3> plus_one = {{-1, 1, 6}};
  const std::array<int, 3> plus_two = {{0, 2, 7}};
  for (std::size_t i = 0; i != values.size(); ++i) {
    Integer source;
    Integer output;
    if (assign_r(source, values[i], ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    if (add_2exp_assign_r(output, source, 0, ROUND_NOT_NEEDED) != V_EQ ||
        output.raw_value() != plus_one[i] ||
        source.raw_value() != values[i]) {
      return false;
    }
    if (add_2exp_assign_r(output, source, 1, ROUND_NOT_NEEDED) != V_EQ ||
        output.raw_value() != plus_two[i] ||
        source.raw_value() != values[i]) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check limb boundary powers match independent decimal literals.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000515
*/
bool
limb_boundary_powers_match_independent_decimal_literals() {
  const std::array<unsigned int, 7> exponents = {
    {31, 32, 63, 64, 65, 127, 128}};
  const std::array<const char*, 7> expected = {
    {"2147483648", "4294967296", "9223372036854775808",
     "18446744073709551616", "36893488147419103232",
     "170141183460469231731687303715884105728",
     "340282366920938463463374607431768211456"}};
  const Integer zero;
  Integer output;
  for (std::size_t i = 0; i != exponents.size(); ++i) {
    const mpz_class literal(expected[i], 10);
    if (add_2exp_assign_r(output, zero, exponents[i],
                          ROUND_UP | ROUND_STRICT_RELATION) != V_EQ ||
        output.raw_value() != literal || zero.raw_value() != 0) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check multi limb carry and signed cancellation have exact results.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000515
*/
bool
multi_limb_carry_and_signed_cancellation_have_exact_results() {
  const std::array<const char*, 5> values = {
    {"340282366920938463463374607431768211455",
     "-340282366920938463463374607431768211456",
     "-340282366920938463463374607431768211457",
     "340282366920938463463374607431768211455", "-1"}};
  const std::array<unsigned int, 5> exponents = {{0, 128, 128, 128, 64}};
  const std::array<const char*, 5> expected = {
    {"340282366920938463463374607431768211456", "0", "-1",
     "680564733841876926926749214863536422911", "18446744073709551615"}};
  const std::array<Rounding_Dir, 3> directions = {
    {ROUND_NOT_NEEDED, ROUND_DOWN | ROUND_STRICT_RELATION,
     ROUND_UP | ROUND_STRICT_RELATION}};
  for (std::size_t i = 0; i != values.size(); ++i) {
    const mpz_class value(values[i], 10);
    const mpz_class literal(expected[i], 10);
    Integer source;
    Integer output;
    if (assign_r(source, value, ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    for (Rounding_Dir direction : directions) {
      if (add_2exp_assign_r(output, source, exponents[i], direction) !=
            V_EQ ||
          output.raw_value() != literal || source.raw_value() != value) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check reused outputs and checked copies remain independent owners.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000515
*/
bool
reused_outputs_and_checked_copies_remain_independent_owners() {
  const mpz_class raw_source(7);
  const std::array<unsigned int, 4> exponents = {{0, 32, 64, 128}};
  const std::array<const char*, 4> expected = {
    {"8", "4294967303", "18446744073709551623",
     "340282366920938463463374607431768211463"}};
  Integer output;
  if (assign_r(output,
               mpz_class("-340282366920938463463374607431768211456", 10),
               ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  for (std::size_t i = 0; i != exponents.size(); ++i) {
    const Integer snapshot(output);
    const mpz_class saved(snapshot.raw_value());
    if (add_2exp_assign_r(output, raw_source, exponents[i],
                          ROUND_NOT_NEEDED) != V_EQ ||
        output.raw_value() != mpz_class(expected[i], 10) || raw_source != 7 ||
        snapshot.raw_value() != saved) {
      return false;
    }
  }
  Integer source;
  if (assign_r(source, raw_source, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  Integer copy(source);
  if (assign_r(copy, -7, ROUND_NOT_NEEDED) != V_EQ ||
      add_2exp_assign_r(output, copy, 1, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  return output.raw_value() == -5 && copy.raw_value() == -7 &&
         source.raw_value() == 7 && raw_source == 7;
}

} // namespace

BEGIN_MAIN
DO_TEST(
  proper_congruence_extension_preserves_literal_rows_and_representation);
DO_TEST(shrinking_congruences_truncates_coefficients_without_projecting);
DO_TEST(
  equality_dimension_copies_retain_the_zero_modulus_and_scalar_constant);
DO_TEST(same_dimension_copies_own_rows_across_source_mutation);
DO_TEST(small_power_additions_preserve_signed_inputs);
DO_TEST(limb_boundary_powers_match_independent_decimal_literals);
DO_TEST(multi_limb_carry_and_signed_cancellation_have_exact_results);
DO_TEST(reused_outputs_and_checked_copies_remain_independent_owners);
END_MAIN
