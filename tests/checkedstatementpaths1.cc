/* Test reachable checked arithmetic sign and fault boundaries.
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

#include "ppl_test.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <limits>
#include <string>
#include <vector>

namespace {

// Use exact native extrema and subnormal spacing at format boundaries:
// some nextafter implementations mishandle them. Interior finite adjacency
// is checked independently with nextafter. Every input meets the primitives'
// documented non-NaN/infinity conditions.
#if (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||                          \
     PPL_SUPPORTED_LONG_DOUBLE) ||                                           \
  (PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && defined(FE_INEXACT))
/*!
  \brief Preserve caller floating state while checking native numerical
    controls.
  @verifies PPL-SPEC-001637
  @verifies PPL-SPEC-001638
*/
class Environment_Guard {
  std::fenv_t saved;
  bool held;

public:
  /*!
    \brief Preserve caller floating state while checking native numerical
      controls.
    @verifies PPL-SPEC-001637
    @verifies PPL-SPEC-001638
  */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /*!
    \brief Preserve caller floating state while checking native numerical
      controls.
    @verifies PPL-SPEC-001637
    @verifies PPL-SPEC-001638
  */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*!
    \brief Preserve caller floating state while checking native numerical
      controls.
    \return Whether the required floating environment was established.
    @verifies PPL-SPEC-001637
    @verifies PPL-SPEC-001638
  */
  bool
  valid() const {
    return held;
  }
};
#endif // (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE) || (PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG &&
       // defined(FE_INEXACT))

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check native floating neighbors and both zero signs against exact
    limits.
  \tparam T Scalar or control type selected for this verification family.
  \param left Left source or independent reference value.
  \param right Right source or independent reference value.
  \return Whether the native values and any zero signs agree.
  @verifies PPL-SPEC-001637
*/
template <typename T>
bool
same_number_and_zero_sign(T left, T right) {
  return left == right &&
         (left != 0 || std::signbit(left) == std::signbit(right));
}

/*!
  \brief Check native floating neighbors and both zero signs against exact
    limits.
  \tparam T Scalar or control type selected for this verification family.
  \param scenario Selected independent boundary or diagnostic case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001637
*/
template <typename T>
bool
neighbor_cells(unsigned scenario) {
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
  const T inf = std::numeric_limits<T>::infinity();
  const T tiny = std::numeric_limits<T>::denorm_min();
  const T least_normal = std::numeric_limits<T>::min();
  const T greatest = std::numeric_limits<T>::max();
  if (scenario < 4) {
    const bool successor = scenario >= 2;
    const bool negative = (scenario % 2) != 0;
    // Separate scalar calls avoid a miscompiled extreme-value initializer
    // table in GCC 12 on aarch64; every value and native type is still
    // tested.
    const auto test_value = [=](T value) {
      if (negative) {
        value = -value;
      }
      T expected;
      if ((successor && value == greatest) ||
          (!successor && value == -greatest)) {
        expected = successor ? inf : -inf;
      } else if (tiny != 0 &&
                 (value == least_normal || value == -least_normal)) {
        expected = successor ? value + tiny : value - tiny;
      } else {
        expected = std::nextafter(value, successor ? inf : -inf);
      }
      T actual = value;
      if (successor) {
        Checked::succ_float(actual);
      } else {
        Checked::pred_float(actual);
      }
      if (!same_number_and_zero_sign(actual, expected) ||
          (successor ? actual <= value : actual >= value)) {
        nout << "neighbor scenario=" << scenario << " source=" << value
             << " expected=" << expected << " computed=" << actual << '\n';
        return false;
      }
      return true;
    };
    return test_value(tiny) && test_value(least_normal) &&
           test_value(T(0.5)) && test_value(T(1)) && test_value(T(2)) &&
           test_value(greatest);
  }
  if (scenario == 4) {
    for (T zero : {T(0), std::copysign(T(0), T(-1))}) {
      T before = zero, after = zero;
      Checked::pred_float(before);
      Checked::succ_float(after);
      if (!same_number_and_zero_sign(before, std::nextafter(zero, -inf)) ||
          !same_number_and_zero_sign(after, std::nextafter(zero, inf)) ||
          before != -tiny || after != tiny) {
        return false;
      }
    }
    return true;
  }
  T before_positive_infinity = inf;
  T after_negative_infinity = -inf;
  Checked::pred_float(before_positive_infinity);
  Checked::succ_float(after_negative_infinity);
  return before_positive_infinity == greatest &&
         after_negative_infinity == -greatest;
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \param scenario Selected independent boundary or diagnostic case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001637
*/
bool
supported_neighbor_cells(unsigned scenario) {
#if !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||                         \
      PPL_SUPPORTED_LONG_DOUBLE)
  PPL_USED(scenario);
#endif // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = neighbor_cells<float>(scenario) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = neighbor_cells<double>(scenario) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = neighbor_cells<long double>(scenario) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check native floating neighbors and both zero signs against exact
    limits.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001637
*/
bool
positive_finite_predecessors_match_native_neighbors() {
  return supported_neighbor_cells(0);
}

/*!
  \brief Check native floating neighbors and both zero signs against exact
    limits.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001637
*/
bool
negative_finite_predecessors_match_native_neighbors() {
  return supported_neighbor_cells(1);
}

/*!
  \brief Check native floating neighbors and both zero signs against exact
    limits.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001637
*/
bool
positive_finite_successors_match_native_neighbors() {
  return supported_neighbor_cells(2);
}

/*!
  \brief Check native floating neighbors and both zero signs against exact
    limits.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001637
*/
bool
negative_finite_successors_match_native_neighbors() {
  return supported_neighbor_cells(3);
}

/*!
  \brief Check native floating neighbors and both zero signs against exact
    limits.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001637
*/
bool
both_zero_signs_have_strict_adjacent_values() {
  return supported_neighbor_cells(4);
}

/*!
  \brief Check native floating neighbors and both zero signs against exact
    limits.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001637
*/
bool
inward_infinity_neighbors_are_extreme_finite_values() {
  return supported_neighbor_cells(5);
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check native NaN comparisons produce an empty ordered relation.
  \tparam T Scalar or control type selected for this verification family.
  \param compare Select comparison rather than sign classification.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
template <typename T>
bool
unordered_native_relations(bool compare) {
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
  const T nan = std::numeric_limits<T>::quiet_NaN();
  if (!compare) {
    return Checked::sgn_float<Extended_Number_Policy>(nan) == VR_EMPTY;
  }
  for (T other : {T(-1), T(0), T(1), nan, std::numeric_limits<T>::infinity(),
                  -std::numeric_limits<T>::infinity()}) {
    if (Checked::cmp_float<Extended_Number_Policy, Extended_Number_Policy>(
          nan, other) != VR_EMPTY ||
        Checked::cmp_float<Extended_Number_Policy, Extended_Number_Policy>(
          other, nan) != VR_EMPTY) {
      return false;
    }
  }
  return true;
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \param compare Select comparison rather than sign classification.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
supported_unordered_relations(bool compare) {
#if !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||                         \
      PPL_SUPPORTED_LONG_DOUBLE)
  PPL_USED(compare);
#endif // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE)
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = unordered_native_relations<float>(compare) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = unordered_native_relations<double>(compare) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = unordered_native_relations<long double>(compare) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check native NaN comparisons produce an empty ordered relation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
native_nan_sign_relation_is_empty() {
  return supported_unordered_relations(false);
}

/*!
  \brief Check native NaN comparisons produce an empty ordered relation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000920
*/
bool
native_nan_comparisons_are_unordered_in_both_positions() {
  return supported_unordered_relations(true);
}

/*!
  \brief Check diagnosed signed remainder faults and destination recovery.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-001713
*/
template <typename T>
struct Zero_Checked_Policy : Check_Overflow_Policy<T> {
  static constexpr bool check_div_zero = true;
};

/*!
  \brief Check diagnosed signed remainder faults and destination recovery.
  \tparam T Scalar or control type selected for this verification family.
  \param recover Also verify reuse after the diagnosed failure.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
template <typename T>
bool
signed_remainder_zero_cells(bool recover) {
  using Number = Checked_Number<T, Zero_Checked_Policy<T>>;
  for (int value : {-17, -1, 0, 1, 17}) {
    Number numerator, denominator, output;
    if (assign_r(numerator, T(value), ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(denominator, T(0), ROUND_NOT_NEEDED) != V_EQ ||
        assign_r(output, T(23), ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    const Result fault =
      rem_assign_r(output, numerator, denominator, ROUND_IGNORE);
    if ((fault != V_MOD_ZERO && fault != (V_MOD_ZERO | V_UNREPRESENTABLE)) ||
        numerator.raw_value() != T(value) ||
        denominator.raw_value() != T(0)) {
      return false;
    }
    // A failed payload has no specified finite value. Reuse it only as the
    // destination of a subsequent valid operation, not as an input.
    if (recover) {
      if (assign_r(denominator, T(5), ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      const Result status =
        rem_assign_r(output, numerator, denominator, ROUND_UP);
      mpz_class exact(std::to_string(value));
      mpz_tdiv_r_ui(exact.get_mpz_t(), exact.get_mpz_t(), 5);
      if (status != V_EQ ||
          mpz_class(std::to_string(output.raw_value())) != exact ||
          numerator.raw_value() != T(value) ||
          denominator.raw_value() != T(5)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check diagnosed signed remainder faults and destination recovery.
  \param recover Also verify reuse after the diagnosed failure.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
signed_remainder_faults(bool recover) {
  return signed_remainder_zero_cells<signed char>(recover) &&
         signed_remainder_zero_cells<short>(recover) &&
         signed_remainder_zero_cells<int>(recover) &&
         signed_remainder_zero_cells<long>(recover) &&
         signed_remainder_zero_cells<long long>(recover);
}

/*!
  \brief Check diagnosed signed remainder faults and destination recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
signed_zero_remainders_report_the_modulus_cause() {
  return signed_remainder_faults(false);
}

/*!
  \brief Check diagnosed signed remainder faults and destination recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
signed_remainders_recover_after_zero_denominator() {
  return signed_remainder_faults(true);
}

/*!
  \brief Check nonfloating arithmetic leaves native inexact state unchanged.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000917
*/
bool
nonfloating_inexact_helpers_leave_native_flags_untouched() {
  if (maybe_check_fpu_inexact<int>() != 0 ||
      maybe_check_fpu_inexact<mpz_class>() != 0 ||
      maybe_check_fpu_inexact<mpq_class>() != 0) {
    return false;
  }
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && defined(FE_INEXACT)
  Environment_Guard environment;
  if (!environment.valid() || std::feraiseexcept(FE_INEXACT) != 0) {
    return false;
  }
  const int expected = std::fetestexcept(FE_ALL_EXCEPT);
  maybe_reset_fpu_inexact<int>();
  maybe_reset_fpu_inexact<mpz_class>();
  maybe_reset_fpu_inexact<mpq_class>();
  return std::fetestexcept(FE_ALL_EXCEPT) == expected &&
         maybe_check_fpu_inexact<int>() == 0 &&
         maybe_check_fpu_inexact<mpz_class>() == 0 &&
         maybe_check_fpu_inexact<mpq_class>() == 0;
#else  // !(PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && defined(FE_INEXACT))
  maybe_reset_fpu_inexact<int>();
  maybe_reset_fpu_inexact<mpz_class>();
  maybe_reset_fpu_inexact<mpq_class>();
  return true;
#endif // PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && defined(FE_INEXACT)
}

/*!
  \brief Exact small-value models keep every mathematical result within the
    native destination's range. The residue oracle uses floor division in
    GMP, rather than the bit masks or fmod implementation under test.
  \param numerator Exact source numerator or dividend.
  \param denominator Source divisor in the independent quotient comparison.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000096
  @verifies PPL-SPEC-000516
  @verifies PPL-SPEC-000839
*/
mpq_class
small_canonical_fraction(int numerator, int denominator) {
  mpq_class value(numerator, denominator);
  value.canonicalize();
  return value;
}

/*!
  \brief Compute exact dyadic residue oracles from canonical rational values.
  \param value Input value inspected or supplied by this control.
  \param exponent Exponent of the exact power of two.
  \param centered Select the centered rather than nonnegative residue
    convention.
  \return Exact reference value computed without the operation under test.
  @verifies PPL-SPEC-000096
  @verifies PPL-SPEC-000516
  @verifies PPL-SPEC-000839
*/
mpq_class
residue_model(const mpq_class& value, unsigned exponent, bool centered) {
  mpz_class modulus(1);
  modulus <<= exponent;
  const mpq_class scaled = value / modulus;
  mpz_class quotient;
  mpz_fdiv_q(quotient.get_mpz_t(), scaled.get_num_mpz_t(),
             scaled.get_den_mpz_t());
  mpq_class result = value - quotient * modulus;
  if (centered && 2 * result >= modulus) {
    result -= modulus;
  }
  return result;
}

/*!
  \brief Compare native integer residues with independent half-open period
    models.
  \tparam Raw Scalar or control type selected for this verification family.
  \param centered Select the centered rather than nonnegative residue
    convention.
  \param unsigned_source Select the unsigned source family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000839
*/
template <typename Raw>
bool
finite_integer_residues(bool centered, bool unsigned_source) {
  using Number = Checked_Number<Raw, Check_Overflow_Policy<Raw>>;
  for (int value = unsigned_source ? 0 : -19; value <= 19; ++value) {
    Number source;
    if (assign_r(source, Raw(value), ROUND_NOT_NEEDED) != V_EQ) {
      return false;
    }
    for (unsigned exponent : {0U, 1U, 2U, 3U, 5U}) {
      const mpq_class expected =
        residue_model(mpq_class(value), exponent, centered);
      Number output, alias(source);
      const Result status =
        centered ? smod_2exp_assign_r(output, source, exponent, ROUND_UP)
                 : umod_2exp_assign_r(output, source, exponent, ROUND_UP);
      const Result alias_status =
        centered ? smod_2exp_assign_r(alias, alias, exponent, ROUND_UP)
                 : umod_2exp_assign_r(alias, alias, exponent, ROUND_UP);
      const bool negative_unsigned = unsigned_source && expected < 0;
      const Result expected_status = negative_unsigned ? V_LT_INF : V_EQ;
      const Raw expected_value =
        negative_unsigned ? Raw(0) : Raw(expected.get_num().get_si());
      if (status != expected_status || alias_status != expected_status ||
          output.raw_value() != expected_value ||
          alias.raw_value() != expected_value ||
          source.raw_value() != Raw(value)) {
        nout << "integer residue: value=" << value
             << ", exponent=" << exponent << ", centered=" << centered
             << ", unsigned=" << unsigned_source << ", exact=" << expected
             << ", status=" << status << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Compare native integer residues with independent half-open period
    models.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000839
*/
bool
signed_native_unsigned_residues_match_literal_floor_remainders() {
  return finite_integer_residues<signed char>(false, false) &&
         finite_integer_residues<short>(false, false) &&
         finite_integer_residues<int>(false, false) &&
         finite_integer_residues<long>(false, false) &&
         finite_integer_residues<long long>(false, false);
}

/*!
  \brief Compare native integer residues with independent half-open period
    models.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000839
*/
bool
signed_native_centered_residues_match_half_open_periods() {
  return finite_integer_residues<signed char>(true, false) &&
         finite_integer_residues<short>(true, false) &&
         finite_integer_residues<int>(true, false) &&
         finite_integer_residues<long>(true, false) &&
         finite_integer_residues<long long>(true, false);
}

/*!
  \brief Compare native integer residues with independent half-open period
    models.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000839
*/
bool
unsigned_native_unsigned_residues_match_literal_floor_remainders() {
  return finite_integer_residues<unsigned char>(false, true) &&
         finite_integer_residues<unsigned short>(false, true) &&
         finite_integer_residues<unsigned int>(false, true) &&
         finite_integer_residues<unsigned long>(false, true) &&
         finite_integer_residues<unsigned long long>(false, true);
}

/*!
  \brief Compare native integer residues with independent half-open period
    models.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000839
*/
bool
unsigned_centered_residues_round_negative_values_up_to_zero() {
  return finite_integer_residues<unsigned char>(true, true) &&
         finite_integer_residues<unsigned short>(true, true) &&
         finite_integer_residues<unsigned int>(true, true) &&
         finite_integer_residues<unsigned long>(true, true) &&
         finite_integer_residues<unsigned long long>(true, true);
}

/*!
  \brief Compare GMP dyadic residues with exact period models and aliases.
  \param rational Exact rational reference value.
  \param centered Select the centered rather than nonnegative residue
    convention.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
  @verifies PPL-SPEC-000516
*/
bool
gmp_residue_matrix(bool rational, bool centered) {
  for (int numerator = -19; numerator <= 19; ++numerator) {
    for (int denominator : {1, 3, 4, 5}) {
      if (!rational && denominator != 1) {
        continue;
      }
      const mpq_class expected_source =
        small_canonical_fraction(numerator, denominator);
      // The rational matrix uses non-unit moduli. The unit-modulus contract
      // is independently exercised by the integer and native-dyadic lanes.
      for (unsigned exponent : {1U, 2U, 3U, 5U}) {
        const mpq_class expected =
          residue_model(expected_source, exponent, centered);
        if (rational) {
          mpq_class source(expected_source), output, alias(source);
          const Result status =
            centered
              ? smod_2exp_assign_r(output, source, exponent, ROUND_CHECK)
              : umod_2exp_assign_r(output, source, exponent, ROUND_CHECK);
          const Result alias_status =
            centered
              ? smod_2exp_assign_r(alias, alias, exponent, ROUND_CHECK)
              : umod_2exp_assign_r(alias, alias, exponent, ROUND_CHECK);
          if (status != V_EQ || alias_status != V_EQ || output != expected ||
              alias != expected || source != expected_source) {
            return false;
          }
        } else {
          mpz_class source(numerator), output, alias(source);
          const Result status =
            centered
              ? smod_2exp_assign_r(output, source, exponent, ROUND_CHECK)
              : umod_2exp_assign_r(output, source, exponent, ROUND_CHECK);
          const Result alias_status =
            centered
              ? smod_2exp_assign_r(alias, alias, exponent, ROUND_CHECK)
              : umod_2exp_assign_r(alias, alias, exponent, ROUND_CHECK);
          if (status != V_EQ || alias_status != V_EQ ||
              output != expected.get_num() || alias != expected.get_num() ||
              source != numerator) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check exact unbounded integer residue aliases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000516
*/
bool
gmp_integer_unsigned_residues_preserve_alias_and_source() {
  return gmp_residue_matrix(false, false);
}

/*!
  \brief Check exact unbounded integer residue aliases.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000516
*/
bool
gmp_integer_centered_residues_preserve_alias_and_source() {
  return gmp_residue_matrix(false, true);
}

/*!
  \brief Check exact fractional residues in rational power-of-two cells.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
*/
bool
rational_unsigned_residues_match_exact_fractional_periods() {
  return gmp_residue_matrix(true, false);
}

/*!
  \brief Check exact fractional residues in rational power-of-two cells.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
*/
bool
rational_centered_residues_match_exact_fractional_periods() {
  return gmp_residue_matrix(true, true);
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Compare native floating residues with exact rational period values.
  \tparam Raw Scalar or control type selected for this verification family.
  \param centered Select the centered rather than nonnegative residue
    convention.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename Raw>
bool
native_dyadic_residue_matrix(bool centered) {
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
  for (int numerator = -19; numerator <= 19; ++numerator) {
    const Raw literal = Raw(numerator) / Raw(4);
    for (unsigned exponent : {0U, 1U, 2U, 3U, 5U}) {
      const mpq_class expected = residue_model(
        small_canonical_fraction(numerator, 4), exponent, centered);
      const Raw expected_value =
        Raw(expected.get_num().get_si()) / Raw(expected.get_den().get_si());
      Raw output(17), alias(literal);
      const Result status =
        centered ? smod_2exp_assign_r(output, literal, exponent, ROUND_CHECK)
                 : umod_2exp_assign_r(output, literal, exponent, ROUND_CHECK);
      const Result alias_status =
        centered ? smod_2exp_assign_r(alias, alias, exponent, ROUND_CHECK)
                 : umod_2exp_assign_r(alias, alias, exponent, ROUND_CHECK);
      if (status != V_EQ || alias_status != V_EQ ||
          output != expected_value || alias != expected_value) {
        return false;
      }
    }
  }
  return true;
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \param centered Select the centered rather than nonnegative residue
    convention.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
supported_dyadic_residues(bool centered) {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = native_dyadic_residue_matrix<float>(centered) && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = native_dyadic_residue_matrix<double>(centered) && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = native_dyadic_residue_matrix<long double>(centered) && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Compare native floating residues with exact rational period values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
native_dyadic_unsigned_residues_match_exact_quarter_points() {
  return supported_dyadic_residues(false);
}

/*!
  \brief Compare native floating residues with exact rational period values.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
native_dyadic_centered_residues_match_exact_quarter_points() {
  return supported_dyadic_residues(true);
}

/*!
  \brief Check nonfinite dyadic modulus causes and source-policy
    interpretation.
  \tparam Raw Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
template <typename Raw>
bool
extended_modulus_causes() {
  using Number = Checked_Number<Raw, Debug_WRD_Extended_Number_Policy>;
  for (int kind : {-1, 0, 1}) {
    Number source;
    const Result initial =
      kind < 0   ? assign_r(source, MINUS_INFINITY, ROUND_IGNORE)
      : kind > 0 ? assign_r(source, PLUS_INFINITY, ROUND_IGNORE)
                 : assign_r(source, NOT_A_NUMBER, ROUND_IGNORE);
    if (!result_representable(initial)) {
      return false;
    }
    for (unsigned exponent : {0U, 1U, 5U}) {
      for (bool centered : {false, true}) {
        Number output;
        const Result status =
          centered
            ? smod_2exp_assign_r(output, source, exponent, ROUND_CHECK)
            : umod_2exp_assign_r(output, source, exponent, ROUND_CHECK);
        // Only the status is read after an undefined modulus. Rational NaN
        // status semantics are a separate held question and are excluded.
        if (status != (kind == 0 ? V_NAN : V_INF_MOD) ||
            (kind == 0 ? !is_not_a_number(source)
                       : infinity_sign(source) != kind)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check nonfinite dyadic modulus causes and source-policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
checked_integer_dyadic_moduli_report_nonfinite_causes() {
  return extended_modulus_causes<int>() &&
         extended_modulus_causes<mpz_class>();
}

/*!
  \brief Check nonfinite dyadic modulus causes and source-policy
    interpretation.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001713
*/
bool
checked_native_dyadic_moduli_report_nonfinite_causes() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE
#if PPL_SUPPORTED_FLOAT
  good = extended_modulus_causes<float>() && good;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  good = extended_modulus_causes<double>() && good;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  good = extended_modulus_causes<long double>() && good;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return good;
}

/*!
  \brief Check exact rational binary scaling and power offsets.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
*/
bool
rational_binary_scaling_matches_literal_affine_operations() {
  for (int numerator = -19; numerator <= 19; ++numerator) {
    const mpq_class source = small_canonical_fraction(numerator, 3);
    for (unsigned exponent : {0U, 1U, 3U, 5U}) {
      mpz_class power(1);
      power <<= exponent;
      for (unsigned operation = 0; operation != 4; ++operation) {
        const mpq_class expected =
          operation == 0   ? mpq_class(source + power)
          : operation == 1 ? mpq_class(source - power)
          : operation == 2 ? mpq_class(source * power)
                           : mpq_class(source / power);
        mpq_class output, alias(source);
        Result status, alias_status;
        switch (operation) {
        case 0:
          status = add_2exp_assign_r(output, source, exponent, ROUND_CHECK);
          alias_status =
            add_2exp_assign_r(alias, alias, exponent, ROUND_CHECK);
          break;
        case 1:
          status = sub_2exp_assign_r(output, source, exponent, ROUND_CHECK);
          alias_status =
            sub_2exp_assign_r(alias, alias, exponent, ROUND_CHECK);
          break;
        case 2:
          status = mul_2exp_assign_r(output, source, exponent, ROUND_CHECK);
          alias_status =
            mul_2exp_assign_r(alias, alias, exponent, ROUND_CHECK);
          break;
        default:
          status = div_2exp_assign_r(output, source, exponent, ROUND_CHECK);
          alias_status =
            div_2exp_assign_r(alias, alias, exponent, ROUND_CHECK);
        }
        if (status != V_EQ || alias_status != V_EQ || output != expected ||
            alias != expected ||
            source != small_canonical_fraction(numerator, 3)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check native dyadic quotients against literal directed unit bounds.
  \tparam Raw Scalar or control type selected for this verification family.
  \param unsigned_source Select the unsigned source family.
  \param wide_exponent Select an exponent beyond the ordinary native-width
    case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000838
*/
template <typename Raw>
bool
integer_dyadic_division_matrix(bool unsigned_source, bool wide_exponent) {
  using Number = Checked_Number<Raw, Check_Overflow_Policy<Raw>>;
  const unsigned width = std::numeric_limits<Raw>::digits +
                         (std::numeric_limits<Raw>::is_signed ? 1U : 0U);
  for (int value = unsigned_source ? 0 : -19; value <= 19; ++value) {
    for (unsigned exponent :
         {wide_exponent ? width : 0U, wide_exponent ? width + 1 : 1U,
          wide_exponent ? width + 7 : 5U}) {
      mpz_class power(1);
      power <<= exponent;
      const mpq_class exact(mpq_class(value) / power);
      for (bool upward : {false, true}) {
        mpz_class rounded;
        if (upward) {
          mpz_cdiv_q(rounded.get_mpz_t(), exact.get_num_mpz_t(),
                     exact.get_den_mpz_t());
        } else {
          mpz_fdiv_q(rounded.get_mpz_t(), exact.get_num_mpz_t(),
                     exact.get_den_mpz_t());
        }
        const Rounding_Dir direction = upward ? ROUND_UP : ROUND_DOWN;
        const Result expected_status = exact == rounded ? V_EQ
                                       : upward         ? V_LT
                                                        : V_GT;
        Number source, output;
        if (assign_r(source, Raw(value), ROUND_NOT_NEEDED) != V_EQ) {
          return false;
        }
        Number alias(source);
        const Result status =
          div_2exp_assign_r(output, source, exponent, direction);
        const Result alias_status =
          div_2exp_assign_r(alias, alias, exponent, direction);
        if (status != expected_status || alias_status != expected_status ||
            output.raw_value() != Raw(rounded.get_si()) ||
            alias.raw_value() != Raw(rounded.get_si()) ||
            source.raw_value() != Raw(value)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check native dyadic quotients against literal directed unit bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000838
*/
bool
signed_native_dyadic_division_matches_floor_and_ceiling() {
  return integer_dyadic_division_matrix<signed char>(false, false) &&
         integer_dyadic_division_matrix<short>(false, false) &&
         integer_dyadic_division_matrix<int>(false, false) &&
         integer_dyadic_division_matrix<long>(false, false) &&
         integer_dyadic_division_matrix<long long>(false, false);
}

/*!
  \brief Check native dyadic quotients against literal directed unit bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000838
*/
bool
signed_native_wide_dyadic_division_preserves_directed_unit_bounds() {
  return integer_dyadic_division_matrix<signed char>(false, true) &&
         integer_dyadic_division_matrix<short>(false, true) &&
         integer_dyadic_division_matrix<int>(false, true) &&
         integer_dyadic_division_matrix<long>(false, true) &&
         integer_dyadic_division_matrix<long long>(false, true);
}

/*!
  \brief Check native dyadic quotients against literal directed unit bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000838
*/
bool
unsigned_native_dyadic_division_matches_floor_and_ceiling() {
  return integer_dyadic_division_matrix<unsigned char>(true, false) &&
         integer_dyadic_division_matrix<unsigned short>(true, false) &&
         integer_dyadic_division_matrix<unsigned int>(true, false) &&
         integer_dyadic_division_matrix<unsigned long>(true, false) &&
         integer_dyadic_division_matrix<unsigned long long>(true, false);
}

/*!
  \brief Check native dyadic quotients against literal directed unit bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000838
*/
bool
unsigned_native_wide_dyadic_division_preserves_directed_unit_bounds() {
  return integer_dyadic_division_matrix<unsigned char>(true, true) &&
         integer_dyadic_division_matrix<unsigned short>(true, true) &&
         integer_dyadic_division_matrix<unsigned int>(true, true) &&
         integer_dyadic_division_matrix<unsigned long>(true, true) &&
         integer_dyadic_division_matrix<unsigned long long>(true, true);
}

/*!
  \brief Check exact rational unit centering at fractional tie boundaries.
  \param odd_denominator Select exact reference fractions with odd
    denominators.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
*/
bool
rational_unit_centering_matrix(bool odd_denominator) {
  for (int denominator : {1, 2, 3, 4, 5, 7, 8, 9, 17}) {
    if ((denominator > 1 && denominator % 2 != 0) != odd_denominator) {
      continue;
    }
    for (int numerator = -2 * denominator; numerator <= 2 * denominator;
         ++numerator) {
      const mpq_class input =
        small_canonical_fraction(numerator, denominator);
      const mpq_class expected = residue_model(input, 0, true);
      mpq_class source(input), output(17), alias(input);
      if (smod_2exp_assign_r(output, source, 0, ROUND_CHECK) != V_EQ ||
          smod_2exp_assign_r(alias, alias, 0, ROUND_CHECK) != V_EQ ||
          source != input || output != expected || alias != expected) {
        return false;
      }
      // The unit period is half-open: -1/2 belongs, +1/2 wraps to -1/2.
      if (output < mpq_class(-1, 2) || output >= mpq_class(1, 2)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check exact rational unit centering at fractional tie boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
*/
bool
rational_unit_centering_preserves_exact_odd_denominator_periods() {
  return rational_unit_centering_matrix(true);
}

/*!
  \brief Check exact rational unit centering at fractional tie boundaries.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000096
*/
bool
rational_unit_centering_handles_integral_and_even_denominator_points() {
  return rational_unit_centering_matrix(false);
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Check transparent native quotient NaN propagation and finite
    recovery.
  \tparam T Scalar or control type selected for this verification family.
  \param scenario Selected independent boundary or diagnostic case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000506
*/
template <typename T>
bool
transparent_native_quotient_cells(unsigned scenario) {
  if (!std::numeric_limits<T>::is_iec559 ||
      !std::numeric_limits<T>::has_quiet_NaN ||
      !std::numeric_limits<T>::has_infinity) {
    return true;
  }
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
  set_rounding_for_PPL();
  const T nan = std::numeric_limits<T>::quiet_NaN();
  const T infinity = std::numeric_limits<T>::infinity();
  for (bool negative_left : {false, true}) {
    for (bool negative_right : {false, true}) {
      for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE}) {
        const T left = scenario == 0   ? nan
                       : scenario == 1 ? T(3)
                       : scenario == 2 ? infinity
                                       : T(0);
        const T right = scenario == 0   ? T(3)
                        : scenario == 1 ? nan
                        : scenario == 2 ? infinity
                                        : T(0);
        const T x = std::copysign(left, negative_left ? T(-1) : T(1));
        const T y = std::copysign(right, negative_right ? T(-1) : T(1));
        T output = T(13);
        // Raw native destinations select the transparent native policy:
        // IEEE NaN propagation is requested, not checked fault diagnosis.
        // No ordered relation is asserted for the unordered result.
        (void)idiv_assign_r(output, x, y, direction);
        if (!std::isnan(output)) {
          return false;
        }
        // Reuse the same destination after NaN. This finite integral
        // quotient also supplies the ordinary comparison outcome.
        if (idiv_assign_r(output, T(-6), T(2), direction) != V_EQ ||
            output != T(-3)) {
          return false;
        }
      }
    }
  }
  return true;
}
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  \param scenario Selected independent boundary or diagnostic case.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000506
*/
bool
transparent_quotient_supported_types([[maybe_unused]] unsigned scenario) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = transparent_native_quotient_cells<float>(scenario) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = transparent_native_quotient_cells<double>(scenario) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = transparent_native_quotient_cells<long double>(scenario) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
  \brief Check transparent native quotient NaN propagation and finite
    recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000506
*/
bool
transparent_native_integral_quotients_propagate_each_nan_operand() {
  return transparent_quotient_supported_types(0) &&
         transparent_quotient_supported_types(1);
}

/*!
  \brief Check transparent native quotient NaN propagation and finite
    recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000506
*/
bool
transparent_native_integral_quotients_propagate_infinity_over_infinity() {
  return transparent_quotient_supported_types(2);
}

/*!
  \brief Check transparent native quotient NaN propagation and finite
    recovery.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001712
  @verifies PPL-SPEC-000506
*/
bool
transparent_native_integral_quotients_propagate_zero_over_zero() {
  return transparent_quotient_supported_types(3);
}

} // namespace

BEGIN_MAIN
DO_TEST(positive_finite_predecessors_match_native_neighbors);
DO_TEST(negative_finite_predecessors_match_native_neighbors);
DO_TEST(positive_finite_successors_match_native_neighbors);
DO_TEST(negative_finite_successors_match_native_neighbors);
DO_TEST(both_zero_signs_have_strict_adjacent_values);
DO_TEST(inward_infinity_neighbors_are_extreme_finite_values);
DO_TEST(native_nan_sign_relation_is_empty);
DO_TEST(native_nan_comparisons_are_unordered_in_both_positions);
DO_TEST(signed_zero_remainders_report_the_modulus_cause);
DO_TEST(signed_remainders_recover_after_zero_denominator);
DO_TEST(nonfloating_inexact_helpers_leave_native_flags_untouched);
DO_TEST(signed_native_unsigned_residues_match_literal_floor_remainders);
DO_TEST(signed_native_centered_residues_match_half_open_periods);
DO_TEST(unsigned_native_unsigned_residues_match_literal_floor_remainders);
DO_TEST(unsigned_centered_residues_round_negative_values_up_to_zero);
DO_TEST(gmp_integer_unsigned_residues_preserve_alias_and_source);
DO_TEST(gmp_integer_centered_residues_preserve_alias_and_source);
DO_TEST(rational_unsigned_residues_match_exact_fractional_periods);
DO_TEST(rational_centered_residues_match_exact_fractional_periods);
DO_TEST(native_dyadic_unsigned_residues_match_exact_quarter_points);
DO_TEST(native_dyadic_centered_residues_match_exact_quarter_points);
DO_TEST(checked_integer_dyadic_moduli_report_nonfinite_causes);
DO_TEST(checked_native_dyadic_moduli_report_nonfinite_causes);
DO_TEST(rational_binary_scaling_matches_literal_affine_operations);
DO_TEST(signed_native_dyadic_division_matches_floor_and_ceiling);
DO_TEST(signed_native_wide_dyadic_division_preserves_directed_unit_bounds);
DO_TEST(unsigned_native_dyadic_division_matches_floor_and_ceiling);
DO_TEST(unsigned_native_wide_dyadic_division_preserves_directed_unit_bounds);
DO_TEST(rational_unit_centering_preserves_exact_odd_denominator_periods);
DO_TEST(rational_unit_centering_handles_integral_and_even_denominator_points);
DO_TEST(transparent_native_integral_quotients_propagate_each_nan_operand);
DO_TEST(
  transparent_native_integral_quotients_propagate_infinity_over_infinity);
DO_TEST(transparent_native_integral_quotients_propagate_zero_over_zero);
END_MAIN
