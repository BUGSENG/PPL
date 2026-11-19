/* Test finite checked arithmetic and exact rational interval operations.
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
#include <limits>

namespace {

/*!
  \brief Check inactive boundary descriptors preserve their literal interval
    meaning.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param upper_open Whether the upper endpoint is excluded.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001079
*/
Rational_Interval
bounded(const mpq_class& lower, const mpq_class& upper,
        bool upper_open = false) {
  const I_Constraint<mpq_class, By_Value> low(GREATER_OR_EQUAL, lower);
  const I_Constraint<mpq_class, By_Value> high(
    upper_open ? LESS_THAN : LESS_OR_EQUAL, upper);
  Rational_Interval result(EMPTY);
  result.build(low, high);
  return result;
}

/*!
  \brief Check inactive boundary descriptors preserve their literal interval
    meaning.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001079
*/
bool
empty_lower_descriptor_preserves_a_literal_interval() {
  const mpq_class low(-2, 3), high(7, 5), unused(11, 13);
  const I_Constraint<mpq_class, By_Value> empty_bound(V_NAN, unused);
  Rational_Interval descriptor_set(UNIVERSE);
  descriptor_set.build(empty_bound);
  if (!descriptor_set.OK() || !descriptor_set.is_empty()) {
    return false;
  }
  const Rational_Interval expected(bounded(low, high));
  Rational_Interval actual(expected);
  const I_Result status = actual.lower_extend(empty_bound);
  if (!actual.OK() || actual != expected || (status & I_UNCHANGED) == 0 ||
      (status & I_EXACT) == 0) {
    return false;
  }
  // A later real extension proves the receiver remains independently usable.
  actual.lower_extend(i_constraint(GREATER_OR_EQUAL, -1));
  return actual.OK() && actual == bounded(-1, high) &&
         expected == bounded(low, high) && empty_bound.rel() == V_NAN &&
         empty_bound.value() == unused;
}

/*!
  \brief Check inactive boundary descriptors preserve their literal interval
    meaning.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001079
*/
bool
empty_upper_descriptor_preserves_open_endpoint_history() {
  const mpq_class low(-2, 3), high(7, 5), unused(-11, 13);
  const I_Constraint<mpq_class, By_Value> empty_bound(V_NAN, unused);
  Rational_Interval descriptor_set(UNIVERSE);
  descriptor_set.build(empty_bound);
  if (!descriptor_set.OK() || !descriptor_set.is_empty()) {
    return false;
  }
  const Rational_Interval expected(bounded(low, high, true));
  Rational_Interval actual(expected);
  const I_Result status = actual.upper_extend(empty_bound);
  if (!actual.OK() || actual != expected || (status & I_UNCHANGED) == 0 ||
      (status & I_EXACT) == 0) {
    return false;
  }
  actual.upper_extend(i_constraint(LESS_THAN, 2));
  return actual.OK() && actual == bounded(low, 2, true) &&
         expected == bounded(low, high, true) && empty_bound.rel() == V_NAN &&
         empty_bound.value() == unused;
}

/*!
  \brief Check delegated native overflow signs and finite destination
    recovery.
  \tparam Native Scalar or control type selected for this verification
    family.
  \param positive Select the positive rather than negative reference case.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000205
*/
template <typename Native>
bool
ignored_overflow_for_type(bool positive) {
  typedef Checked_Number<Native, Check_Overflow_Policy<Native>> Number;
  // Every tested signed native limit fits in long; all arithmetic that can
  // exceed that limit is then performed in unbounded integers/rationals.
  const long limit =
    positive ? static_cast<long>(std::numeric_limits<Native>::max())
             : static_cast<long>(std::numeric_limits<Native>::min());
  mpz_class numerator(limit);
  numerator *= 3;
  numerator += positive ? 4 : -4;
  mpq_class input(numerator, mpz_class(3));
  input.canonicalize();
  const mpq_class saved(input);
  Number output;
  if (assign_r(output, Native(7), ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  const Result status = assign_r(output, input, ROUND_IGNORE);
  // Truncation is max+1 or min-1. Only the independently required overflow
  // sign is asserted; no failed destination payload or optional flag is read.
  if (result_overflow(status) != (positive ? 1 : -1) || input != saved) {
    nout << "Ignored rational conversion: input=" << input
         << ", status=" << static_cast<unsigned>(status) << '\n';
    return false;
  }
  // Observe the destination only after a fresh successful exact assignment.
  return assign_r(output, Native(7), ROUND_NOT_NEEDED) == V_EQ &&
         raw_value(output) == Native(7) && input == saved;
}

/*!
  \brief Check delegated native overflow signs and finite destination
    recovery.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000205
*/
bool
ignored_positive_overflow_reports_its_sign_and_recovers() {
  return ignored_overflow_for_type<signed char>(true) &&
         ignored_overflow_for_type<short>(true) &&
         ignored_overflow_for_type<int>(true);
}

/*!
  \brief Check delegated native overflow signs and finite destination
    recovery.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000205
*/
bool
ignored_negative_overflow_reports_its_sign_and_recovers() {
  return ignored_overflow_for_type<signed char>(false) &&
         ignored_overflow_for_type<short>(false) &&
         ignored_overflow_for_type<int>(false);
}

} // namespace

BEGIN_MAIN
DO_TEST(empty_lower_descriptor_preserves_a_literal_interval);
DO_TEST(empty_upper_descriptor_preserves_open_endpoint_history);
DO_TEST(ignored_positive_overflow_reports_its_sign_and_recovers);
DO_TEST(ignored_negative_overflow_reports_its_sign_and_recovers);
END_MAIN
