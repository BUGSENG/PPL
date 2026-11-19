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
#include "Rational_Interval.hh"
#include "Integer_Interval.hh"
#include <algorithm>
#include <array>
#include <vector>
#include <iomanip>
#include <initializer_list>
#include <limits>
#include <sstream>
#include <string>

namespace {

/*!
  \brief Check finite interval quotients against exact rational endpoint
    sets.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param lower_open Whether the lower endpoint is excluded.
  \param upper_open Whether the upper endpoint is excluded.
  \return Independently constructed expected interval or endpoint
    description.
  @verifies PPL-SPEC-000732
*/
Rational_Interval
bounded(const mpq_class& lower, const mpq_class& upper,
        bool lower_open = false, bool upper_open = false) {
  Rational_Interval result(EMPTY);
  // Both bounds outlive the borrowed constraints used by this build call.
  result.build(
    i_constraint(lower_open ? GREATER_THAN : GREATER_OR_EQUAL, lower, true),
    i_constraint(upper_open ? LESS_THAN : LESS_OR_EQUAL, upper, true));
  return result;
}

/*!
  \brief Check finite interval quotients against exact rational endpoint
    sets.
  \param numerator Exact source numerator or dividend.
  \param denominator Source divisor in the independent quotient comparison.
  \param expected Independent expected value or diagnostic result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000732
*/
bool
quotient_case(const Rational_Interval& numerator,
              const Rational_Interval& denominator,
              const Rational_Interval& expected) {
  const Rational_Interval original_numerator(numerator);
  const Rational_Interval original_denominator(denominator);
  Rational_Interval actual(UNIVERSE);
  actual.div_assign(numerator, denominator);
  return actual.OK() && actual == expected &&
         numerator == original_numerator &&
         denominator == original_denominator;
}

/*!
  \brief Check finite interval quotients against exact rational endpoint
    sets.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000732
*/
bool
rational_interval_quotients_cover_both_denominator_and_numerator_signs() {
  return quotient_case(bounded(2, 6), bounded(2, 3),
                       bounded(mpq_class(2, 3), 3)) &&
         quotient_case(bounded(-6, -2), bounded(2, 3),
                       bounded(-3, mpq_class(-2, 3))) &&
         quotient_case(bounded(2, 6), bounded(-3, -2),
                       bounded(-3, mpq_class(-2, 3))) &&
         quotient_case(bounded(-6, -2), bounded(-3, -2),
                       bounded(mpq_class(2, 3), 3)) &&
         quotient_case(bounded(-6, 2), bounded(2, 3), bounded(-3, 1)) &&
         quotient_case(bounded(-6, 2), bounded(-3, -2), bounded(-1, 3));
}

/*!
  \brief Check finite interval quotients against exact rational endpoint
    sets.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000732
*/
bool
open_quotient_extrema_are_attained_only_when_their_endpoints_are() {
  return quotient_case(bounded(2, 6), bounded(2, 3, false, true),
                       bounded(mpq_class(2, 3), 3, true, false)) &&
         quotient_case(bounded(2, 6, false, true), bounded(2, 3),
                       bounded(mpq_class(2, 3), 3, false, true)) &&
         quotient_case(bounded(-6, -2), bounded(2, 3, true, false),
                       bounded(-3, mpq_class(-2, 3), true, false)) &&
         quotient_case(Rational_Interval(mpq_class(0)),
                       bounded(2, 3, true, true),
                       Rational_Interval(mpq_class(0)));
}

/*!
  \brief Check scalar intersection against exact interval point membership.
  \param source Numerical input whose value and preservation are checked.
  \param scalar Literal scalar operand of the interval operation.
  \param expected_nonempty Whether the literal expected set is nonempty.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000714
*/
bool
intersection_case(const Rational_Interval& source, int scalar,
                  bool expected_nonempty) {
  Rational_Interval actual(source);
  const I_Result status = actual.intersect_assign(scalar);
  return source.OK() && actual.OK() &&
         (expected_nonempty ? status == I_NOT_EMPTY &&
                                actual == Rational_Interval(mpq_class(scalar))
                            : status == I_EMPTY && actual.is_empty());
}

/*!
  \brief Check scalar intersection against exact interval point membership.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000714
*/
bool
scalar_intersection_recognizes_closed_endpoint_and_interior_membership() {
  return intersection_case(bounded(-2, 3), 1, true) &&
         intersection_case(bounded(-2, 1), 1, true) &&
         intersection_case(bounded(1, 3), 1, true) &&
         intersection_case(bounded(-3, -2), 1, false) &&
         intersection_case(bounded(-3, -2), -2, true);
}

/*!
  \brief Check scalar intersection against exact interval point membership.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000714
*/
bool
scalar_intersection_respects_open_endpoints_empty_and_unbounded_sets() {
  return intersection_case(bounded(1, 3, true, false), 1, false) &&
         intersection_case(bounded(1, 3, false, true), 3, false) &&
         intersection_case(bounded(1, 3, true, true), 2, true) &&
         intersection_case(Rational_Interval(EMPTY), 0, false) &&
         intersection_case(Rational_Interval(UNIVERSE), -2, true);
}

/*!
  \brief Check rational-to-integer conversion against literal integral
    bounds.
  @verifies PPL-SPEC-000262
*/
using Rational = Checked_Number<mpq_class, Debug_WRD_Extended_Number_Policy>;
/*!
  \brief Check rational-to-integer conversion against literal integral
    bounds.
  @verifies PPL-SPEC-000262
*/
using Integer = Checked_Number<mpz_class, Check_Overflow_Policy<mpz_class>>;

/*!
  \brief Check rational-to-integer conversion against literal integral
    bounds.
  \param exact Exact rational or integer reference value.
  \param floor Independent lower integral bound.
  \param ceiling Independent upper integral bound.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000262
*/
bool
rational_integer_case(const mpq_class& exact, const mpz_class& floor,
                      const mpz_class& ceiling) {
  const Rational source(exact, ROUND_NOT_NEEDED);
  Integer down;
  Integer up;
  if (assign_r(down, mpz_class(0), ROUND_NOT_NEEDED) != V_EQ ||
      assign_r(up, mpz_class(0), ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  const Result low =
    assign_r(down, source, ROUND_DOWN | ROUND_STRICT_RELATION);
  const Result high = assign_r(up, source, ROUND_UP | ROUND_STRICT_RELATION);
  return low == (floor == ceiling ? V_EQ : V_GT) &&
         high == (floor == ceiling ? V_EQ : V_LT) &&
         down.raw_value() == floor && up.raw_value() == ceiling &&
         source.raw_value() == exact;
}

/*!
  \brief Check rational-to-integer conversion against literal integral
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000262
*/
bool
finite_checked_rationals_round_to_literal_integer_floor_and_ceiling() {
  return rational_integer_case(mpq_class(7, 3), mpz_class(2), mpz_class(3)) &&
         rational_integer_case(mpq_class(-7, 3), mpz_class(-3),
                               mpz_class(-2)) &&
         rational_integer_case(mpq_class(2), mpz_class(2), mpz_class(2)) &&
         rational_integer_case(mpq_class(-2), mpz_class(-2), mpz_class(-2)) &&
         rational_integer_case(mpq_class(0), mpz_class(0), mpz_class(0));
}

/*!
  \brief Check rational-to-integer conversion against literal integral
    bounds.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000262
*/
bool
large_finite_rationals_keep_their_integer_part_and_strict_relation() {
  mpz_class magnitude = 1;
  magnitude <<= 257;
  magnitude += 19;
  mpq_class positive(3 * magnitude + 1, 3);
  positive.canonicalize();
  const mpq_class negative = -positive;
  return rational_integer_case(positive, magnitude,
                               mpz_class(magnitude + 1)) &&
         rational_integer_case(negative, mpz_class(-magnitude - 1),
                               -magnitude) &&
         rational_integer_case(mpq_class(magnitude), magnitude, magnitude);
}

/*!
  \brief Check bounded integer roots against literal square neighbors.
  @verifies PPL-SPEC-000840
*/
using Small = Checked_Number<unsigned char, Debug_WRD_Extended_Number_Policy>;

/*!
  \brief Check bounded integer roots against literal square neighbors.
  \param value Input value inspected or supplied by this control.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000840
*/
bool
square_root_case(unsigned value) {
  // The independent integer loop uses at most16*16, safely inside unsigned.
  unsigned floor = 0;
  while ((floor + 1) * (floor + 1) <= value) {
    ++floor;
  }
  const bool exact = floor * floor == value;
  const Small source(static_cast<unsigned char>(value), ROUND_NOT_NEEDED);
  Small down(static_cast<unsigned char>(0), ROUND_NOT_NEEDED);
  Small up(static_cast<unsigned char>(0), ROUND_NOT_NEEDED);
  const Result low =
    sqrt_assign_r(down, source, ROUND_DOWN | ROUND_STRICT_RELATION);
  const Result high =
    sqrt_assign_r(up, source, ROUND_UP | ROUND_STRICT_RELATION);
  return low == (exact ? V_EQ : V_GT) && high == (exact ? V_EQ : V_LT) &&
         static_cast<unsigned>(down.raw_value()) == floor &&
         static_cast<unsigned>(up.raw_value()) == floor + (exact ? 0U : 1U) &&
         static_cast<unsigned>(source.raw_value()) == value;
}

/*!
  \brief Check bounded integer roots against literal square neighbors.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000840
*/
bool
unsigned_char_square_roots_are_exact_at_literal_perfect_squares() {
  for (unsigned value : {0U, 1U, 4U, 9U, 16U, 49U, 100U, 196U}) {
    if (!square_root_case(value)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check bounded integer roots against literal square neighbors.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000840
*/
bool
unsigned_char_square_roots_bound_nonsquares_and_neighboring_values() {
  for (unsigned value :
       {2U, 3U, 15U, 17U, 48U, 50U, 99U, 101U, 195U, 197U, 200U}) {
    if (!square_root_case(value)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check signed subtraction bounds and finite recovery after overflow.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
using Signed = Checked_Number<int, Check_Overflow_Policy<int>>;

/*!
  \brief Check signed subtraction bounds and finite recovery after overflow.
  \param left Left source or independent reference value.
  \param right Right source or independent reference value.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
bool
subtraction_cell(int left, int right) {
  Signed x;
  Signed y;
  if (assign_r(x, left, ROUND_NOT_NEEDED) != V_EQ ||
      assign_r(y, right, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  mpz_class expected(left);
  expected -= right;
  Signed actual;
  const Result status =
    sub_assign_r(actual, x, y, ROUND_DOWN | ROUND_STRICT_RELATION);
  return status == V_EQ && mpz_class(actual.raw_value()) == expected &&
         x.raw_value() == left && y.raw_value() == right;
}

/*!
  \brief Check signed subtraction bounds and finite recovery after overflow.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
bool
checked_signed_subtraction_preserves_exact_values_at_finite_limits() {
  const int high = std::numeric_limits<int>::max();
  const int low = std::numeric_limits<int>::min();
  return subtraction_cell(-23, 17) && subtraction_cell(-5, -7) &&
         subtraction_cell(19, -13) && subtraction_cell(high, 1) &&
         subtraction_cell(low, -1) && subtraction_cell(low, low) &&
         subtraction_cell(high, high);
}

/*!
  \brief Check signed subtraction bounds and finite recovery after overflow.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
*/
bool
checked_signed_overflow_has_directed_bounds_and_safe_finite_recovery() {
  const int high = std::numeric_limits<int>::max();
  const int low = std::numeric_limits<int>::min();
  Signed high_input;
  Signed minus_one;
  Signed low_input;
  Signed one;
  if (assign_r(high_input, high, ROUND_NOT_NEEDED) != V_EQ ||
      assign_r(minus_one, -1, ROUND_NOT_NEEDED) != V_EQ ||
      assign_r(low_input, low, ROUND_NOT_NEEDED) != V_EQ ||
      assign_r(one, 1, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  Signed actual;
  if (sub_assign_r(actual, high_input, minus_one, ROUND_DOWN) != V_GT_SUP ||
      actual.raw_value() != high) {
    return false;
  }
  // The opposite-direction infinite result is unrepresentable under this
  // policy. Inspect only its status, then overwrite successfully before use.
  if (sub_assign_r(actual, high_input, minus_one, ROUND_UP) !=
        (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE) ||
      assign_r(actual, 7, ROUND_NOT_NEEDED) != V_EQ ||
      actual.raw_value() != 7) {
    return false;
  }
  if (sub_assign_r(actual, low_input, one, ROUND_UP) != V_LT_INF ||
      actual.raw_value() != low) {
    return false;
  }
  return sub_assign_r(actual, low_input, one, ROUND_DOWN) ==
           (V_GT_MINUS_INFINITY | V_UNREPRESENTABLE) &&
         assign_r(actual, -9, ROUND_NOT_NEEDED) == V_EQ &&
         actual.raw_value() == -9 && high_input.raw_value() == high &&
         minus_one.raw_value() == -1 && low_input.raw_value() == low &&
         one.raw_value() == 1;
}

/*!
  \brief Check interval emptiness claims agree with their represented sets.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000681
  @verifies PPL-SPEC-000708
*/
bool
interval_empty_checks_use_the_same_operation_status_and_geometry() {
  Rational_Interval empty(EMPTY);
  const I_Result empty_result = empty.intersect_assign(0);
  if (empty_result != I_EMPTY || !empty.check_empty(empty_result) ||
      !empty.is_empty() || !empty.OK()) {
    return false;
  }
  Rational_Interval singleton(bounded(-2, 3));
  const I_Result singleton_result = singleton.intersect_assign(1);
  if (singleton_result != I_NOT_EMPTY ||
      singleton.check_empty(singleton_result) ||
      singleton != Rational_Interval(mpq_class(1)) || !singleton.OK()) {
    return false;
  }
  Rational_Interval refined(bounded(-2, 3));
  const mpq_class four(4);
  const I_Result refined_result =
    refined.refine_existential(GREATER_THAN, four);
  // The lower cut becomes A>4 while A<=3 remains: the set is empty.
  if (refined_result != I_ANY || !refined.check_empty(refined_result) ||
      !refined.is_empty() || !refined.OK()) {
    return false;
  }
  // An extend operation reports I_ANY. Its own resulting geometry supplies
  // the answer; no decisive status from a different interval is fabricated.
  const I_Result extended_result = singleton.lower_extend();
  return extended_result == I_ANY &&
         !singleton.check_empty(extended_result) && singleton.upper() == 1 &&
         singleton.lower_is_domain_inf() && !singleton.is_empty() &&
         singleton.OK();
}

/*!
  \brief Check null interval metadata leaves unsupported properties absent.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000663
  @verifies PPL-SPEC-000668
*/
bool
scalar_interval_null_policy_retains_no_unsupported_properties_or_records() {
  Scalar_As_Interval_Info first, second;
  first.set_boundary_property(LOWER, Boundary_NS::OPEN, true);
  first.set_boundary_property(UPPER, Boundary_NS::SPECIAL, true);
  first.set_interval_property(Interval_NS::CARDINALITY_0, true);
  first.set_interval_property(Interval_NS::CARDINALITY_1, true);
  first.clear_boundary_properties(LOWER);
  first.clear();
  Parma_Polyhedra_Library::swap(first, second);
  if (first.get_boundary_property(LOWER, Boundary_NS::OPEN) ||
      first.get_boundary_property(UPPER, Boundary_NS::SPECIAL) ||
      first.get_interval_property(Interval_NS::CARDINALITY_0) ||
      first.get_interval_property(Interval_NS::CARDINALITY_1) ||
      second.get_interval_property(Interval_NS::CARDINALITY_IS)) {
    return false;
  }
  std::ostringstream output;
  output << "prefix ";
  first.ascii_dump(output);
  if (output.str() != "prefix ") {
    return false;
  }
  std::istringstream input("tail");
  std::string tail;
  if (!first.ascii_load(input)) {
    return false;
  }
  input >> tail;
  return tail == "tail";
}

/*!
  \brief Check open interval metadata and its literal reload records.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000664
  @verifies PPL-SPEC-000668
*/
bool
scalar_interval_open_policy_roundtrips_its_literal_open_and_closed_records() {
  for (bool is_open : {false, true}) {
    Scalar_As_Interval_Info_Open original(is_open), restored(!is_open);
    std::ostringstream output;
    original.ascii_dump(output);
    if (output.str() != (is_open ? "open" : "closed")) {
      return false;
    }
    std::istringstream input(output.str() + " tail");
    if (!restored.ascii_load(input) ||
        restored.get_boundary_property(LOWER, Boundary_NS::OPEN) != is_open ||
        restored.get_boundary_property(UPPER, Boundary_NS::OPEN) != is_open ||
        restored.get_boundary_property(LOWER, Boundary_NS::SPECIAL)) {
      return false;
    }
    std::string tail;
    input >> tail;
    if (tail != "tail") {
      return false;
    }
  }
  Scalar_As_Interval_Info_Open invalid(false), truncated(true);
  std::istringstream bad("neither"), absent;
  return !invalid.ascii_load(bad) && !truncated.ascii_load(absent);
}

/*!
  \brief Check independent interval metadata claims under their selected
    policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000665
  @verifies PPL-SPEC-000666
*/
bool
rational_info_empty_and_singleton_cache_histories_remain_distinct() {
  Rational_Interval_Info empty, singleton;
  empty.set_interval_property(Interval_NS::CARDINALITY_IS);
  empty.set_interval_property(Interval_NS::CARDINALITY_0);
  singleton.set_interval_property(Interval_NS::CARDINALITY_IS);
  singleton.set_interval_property(Interval_NS::CARDINALITY_1);
  if (!empty.get_interval_property(Interval_NS::CARDINALITY_IS) ||
      !empty.get_interval_property(Interval_NS::CARDINALITY_0) ||
      empty.get_interval_property(Interval_NS::CARDINALITY_1)) {
    return false;
  }
  Parma_Polyhedra_Library::swap(empty, singleton);
  if (!empty.get_interval_property(Interval_NS::CARDINALITY_1) ||
      empty.get_interval_property(Interval_NS::CARDINALITY_0) ||
      !singleton.get_interval_property(Interval_NS::CARDINALITY_0) ||
      singleton.get_interval_property(Interval_NS::CARDINALITY_1)) {
    return false;
  }
  singleton.set_interval_property(Interval_NS::CARDINALITY_0, false);
  singleton.set_interval_property(Interval_NS::CARDINALITY_IS, false);
  empty.clear();
  return !empty.get_interval_property(Interval_NS::CARDINALITY_IS) &&
         !empty.get_interval_property(Interval_NS::CARDINALITY_1) &&
         !singleton.get_interval_property(Interval_NS::CARDINALITY_IS) &&
         !singleton.get_interval_property(Interval_NS::CARDINALITY_0);
}

/*!
  \brief Check independent interval metadata claims under their selected
    policy.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000665
  @verifies PPL-SPEC-000666
*/
bool
integer_info_empty_cache_does_not_enable_unsupported_open_boundaries() {
  Integer_Interval_Info info;
  info.set_interval_property(Interval_NS::CARDINALITY_IS);
  info.set_interval_property(Interval_NS::CARDINALITY_0);
  info.set_boundary_property(LOWER, Boundary_NS::OPEN);
  info.set_boundary_property(UPPER, Boundary_NS::OPEN);
  if (!info.get_interval_property(Interval_NS::CARDINALITY_0) ||
      !info.get_interval_property(Interval_NS::CARDINALITY_IS) ||
      info.get_interval_property(Interval_NS::CARDINALITY_1) ||
      info.get_boundary_property(LOWER, Boundary_NS::OPEN) ||
      info.get_boundary_property(UPPER, Boundary_NS::OPEN)) {
    return false;
  }
  info.set_interval_property(Interval_NS::CARDINALITY_0, false);
  info.set_interval_property(Interval_NS::CARDINALITY_1);
  if (info.get_interval_property(Interval_NS::CARDINALITY_0) ||
      !info.get_interval_property(Interval_NS::CARDINALITY_1)) {
    return false;
  }
  info.clear();
  return !info.get_interval_property(Interval_NS::CARDINALITY_IS) &&
         !info.get_interval_property(Interval_NS::CARDINALITY_0) &&
         !info.get_interval_property(Interval_NS::CARDINALITY_1);
}

/*!
  \brief Check metadata cardinality records and stream framing.
  \tparam Info Scalar or control type selected for this verification family.
  \param empty_record Literal empty-state metadata record expected by the
    model.
  \param singleton_record Literal singleton-state metadata record expected by
    the model.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000668
*/
template <typename Info>
bool
cardinality_record(const char* empty_record, const char* singleton_record) {
  // These records are the independent literal masks of the existing machine
  // format: Rational uses IS=0x10, EMPTY=0x20, SINGLETON=0x40;
  // Integer uses IS=0x4, EMPTY=0x8, SINGLETON=0x10.
  for (bool is_empty : {false, true}) {
    Info original, restored;
    original.set_interval_property(Interval_NS::CARDINALITY_IS);
    original.set_interval_property(is_empty ? Interval_NS::CARDINALITY_0
                                            : Interval_NS::CARDINALITY_1);
    const char* const record = is_empty ? empty_record : singleton_record;
    std::ostringstream output;
    output << std::oct;
    const auto output_flags = output.flags();
    original.ascii_dump(output);
    if (output.flags() != output_flags) {
      return false;
    }
    output << ' ' << 16;
    if (output.str() != std::string(record) + " 20") {
      return false;
    }
    std::istringstream input(std::string(record) + " 20 tail");
    input >> std::oct;
    const auto input_flags = input.flags();
    if (!restored.ascii_load(input) || input.flags() != input_flags ||
        !restored.get_interval_property(Interval_NS::CARDINALITY_IS) ||
        restored.get_interval_property(Interval_NS::CARDINALITY_0) !=
          is_empty ||
        restored.get_interval_property(Interval_NS::CARDINALITY_1) ==
          is_empty) {
      return false;
    }
    unsigned remainder = 0;
    std::string tail;
    input >> remainder >> tail;
    if (remainder != 16 || tail != "tail") {
      return false;
    }
  }
  Info invalid;
  std::istringstream missing, malformed("nothex");
  missing >> std::oct;
  malformed >> std::dec;
  const auto missing_flags = missing.flags();
  const auto malformed_flags = malformed.flags();
  return !invalid.ascii_load(missing) && missing.flags() == missing_flags &&
         !invalid.ascii_load(malformed) &&
         malformed.flags() == malformed_flags;
}

/*!
  \brief Check metadata cardinality records and stream framing.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000668
*/
bool
rational_info_cardinality_records_preserve_stream_base_and_trailing_tokens() {
  return cardinality_record<Rational_Interval_Info>("30", "50");
}

/*!
  \brief Check metadata cardinality records and stream framing.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000668
*/
bool
integer_info_cardinality_records_preserve_stream_base_and_trailing_tokens() {
  return cardinality_record<Integer_Interval_Info>("c", "14");
}

/*!
  \brief Check owned GMP rational swap including zero and self exchange.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001633
*/
bool
gmp_rational_swap_exchanges_large_owned_numerators_and_denominators() {
  mpz_class first_numerator = 1;
  first_numerator <<= 257;
  first_numerator += 17;
  mpz_class second_numerator = 1;
  second_numerator <<= 193;
  second_numerator += 7;
  mpq_class first(first_numerator, mpz_class(3));
  mpq_class second(-second_numerator, mpz_class(11));
  first.canonicalize();
  second.canonicalize();
  const mpq_class expected_first(first), expected_second(second);
  // Exercise the library's exact mpq adapter, also used when generic owned
  // arithmetic dispatch selects a swap instead of a potentially costly copy.
  ::swap(first, second);
  if (first != expected_second || second != expected_first) {
    return false;
  }
  first += mpq_class(1, 13);
  second -= mpq_class(2, 17);
  return first == expected_second + mpq_class(1, 13) &&
         second == expected_first - mpq_class(2, 17) &&
         expected_first == mpq_class(first_numerator, mpz_class(3));
}

/*!
  \brief Check owned GMP rational swap including zero and self exchange.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001633
*/
bool
gmp_rational_swap_handles_zero_and_self_without_losing_canonical_values() {
  mpq_class nonzero(-7, 11), zero(0);
  ::swap(nonzero, zero);
  if (nonzero != 0 || zero != mpq_class(-7, 11) || nonzero.get_den() != 1) {
    return false;
  }
  ::swap(nonzero, nonzero);
  ::swap(zero, zero);
  if (nonzero != 0 || nonzero.get_den() != 1 || zero != mpq_class(-7, 11)) {
    return false;
  }
  ::swap(nonzero, zero);
  return nonzero == mpq_class(-7, 11) && zero == 0 && zero.get_den() == 1;
}

/*!
  \brief These are direct tests of the production boundary helpers with their
    actual scalar information object, not a new Interval policy or a claim
    about a public Rational_Interval call path.
  \tparam T Scalar or control type selected for this verification family.
  \param value Input value inspected or supplied by this control.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001077
*/
template <typename T>
bool
exact_scalar_has_finite_neighbors_but_no_domain_extreme(const T& value) {
  const T saved(value);
  const T below = value - 1;
  const T above = value + 1;
  return below < value && value < above &&
         !Boundary_NS::is_domain_inf(LOWER, value, SCALAR_INFO) &&
         !Boundary_NS::is_domain_sup(UPPER, value, SCALAR_INFO) &&
         value == saved;
}

/*!
  \brief Check scalar-domain extrema against native limits and exact
    carriers.
  \tparam T Scalar or control type selected for this verification family.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001077
*/
template <typename T>
bool
signed_scalar_extremes_match_native_limits() {
  const T least = std::numeric_limits<T>::min();
  const T greatest = std::numeric_limits<T>::max();
  for (T value : {least, T(0), greatest}) {
    if (Boundary_NS::is_domain_inf(LOWER, value, SCALAR_INFO) !=
          (value == least) ||
        Boundary_NS::is_domain_sup(UPPER, value, SCALAR_INFO) !=
          (value == greatest)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check scalar-domain extrema against native limits and exact
    carriers.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-001077
*/
bool
scalar_domain_extremes_distinguish_unbounded_exact_and_bounded_native_types() {
  // Z and Q have no least or greatest member: x-1 and x+1 witness both
  // strict neighbors for every finite x, including magnitudes beyond long.
  mpz_class magnitude = 1;
  magnitude <<= 257;
  magnitude += 19;
  const mpz_class integers[] = {-magnitude, -1, 0, 1, magnitude};
  for (const mpz_class& value : integers) {
    if (!exact_scalar_has_finite_neighbors_but_no_domain_extreme(value)) {
      return false;
    }
  }
  mpq_class rationals[] = {mpq_class(-magnitude, 7), mpq_class(-3, 2),
                           mpq_class(0), mpq_class(5, 3),
                           mpq_class(magnitude, 11)};
  for (mpq_class& value : rationals) {
    value.canonicalize();
    if (!exact_scalar_has_finite_neighbors_but_no_domain_extreme(value)) {
      return false;
    }
  }
  // Conversely, native bounded integer domains really include their two
  // extremal values. Zero is an independent interior control.
  return signed_scalar_extremes_match_native_limits<signed char>() &&
         signed_scalar_extremes_match_native_limits<short>() &&
         signed_scalar_extremes_match_native_limits<long long>();
}

/*!
  \brief Disjoint subtraction preserves every source point in either
    ordering.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000715
*/
bool
rational_interval_difference_preserves_both_strictly_disjoint_orders() {
  const Rational_Interval left = bounded(-3, -1);
  const Rational_Interval right = bounded(2, 5);
  Rational_Interval from_left(left), from_right(right);
  from_left.difference_assign(right);
  from_right.difference_assign(left);
  return from_left.OK() && from_right.OK() && from_left == left &&
         from_right == right;
}

/*!
  \brief Check closure includes finite boundary points exactly when required.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000705
*/
bool
rational_interval_topological_closure_observes_each_finite_open_boundary() {
  const Rational_Interval closed = bounded(-2, 3);
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      const Rational_Interval original =
        bounded(-2, 3, lower_open, upper_open);
      if (original.is_topologically_closed() !=
          (!lower_open && !upper_open)) {
        return false;
      }
      Rational_Interval closure(original);
      closure.topological_closure_assign();
      if (!closure.OK() || closure != closed ||
          !closure.is_topologically_closed()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief These models use only exact rational points and open segments. Their
    union is the complete arrangement of the four input endpoints, so testing
    one midpoint per segment determines every component of A minus B.
  @verifies PPL-SPEC-000715
*/
struct Exact_Interval_Atom {
  mpq_class lower;
  mpq_class upper;
  bool lower_open;
  bool upper_open;
};

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \param x First source entry value in the independent comparison.
  \param point Exact scalar point whose membership is checked.
  \return Whether the independent interval atom contains the selected point.
  @verifies PPL-SPEC-000715
*/
bool
atom_contains(const Exact_Interval_Atom& x, const mpq_class& point) {
  return (point > x.lower || (point == x.lower && !x.lower_open)) &&
         (point < x.upper || (point == x.upper && !x.upper_open));
}

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \param a First exact input of the independent arithmetic model.
  \param b Second exact input of the independent arithmetic model.
  \return Independently constructed expected interval or endpoint
    description.
  @verifies PPL-SPEC-000715
*/
Rational_Interval
exact_difference_hull(const Exact_Interval_Atom& a,
                      const Exact_Interval_Atom& b) {
  std::vector<mpq_class> cuts = {a.lower, a.upper, b.lower, b.upper};
  std::sort(cuts.begin(), cuts.end());
  cuts.erase(std::unique(cuts.begin(), cuts.end()), cuts.end());
  bool nonempty = false, lower_open = false, upper_open = false;
  mpq_class lower(0), upper(0);
  for (std::size_t i = 0; i < cuts.size(); ++i) {
    if (atom_contains(a, cuts[i]) && !atom_contains(b, cuts[i])) {
      if (!nonempty) {
        lower = cuts[i];
        lower_open = false;
      }
      upper = cuts[i];
      upper_open = false;
      nonempty = true;
    }
    if (i + 1 < cuts.size()) {
      const mpq_class midpoint = (cuts[i] + cuts[i + 1]) / 2;
      if (atom_contains(a, midpoint) && !atom_contains(b, midpoint)) {
        if (!nonempty) {
          lower = cuts[i];
          lower_open = true;
        }
        upper = cuts[i + 1];
        upper_open = true;
        nonempty = true;
      }
    }
  }
  return nonempty ? bounded(lower, upper, lower_open, upper_open)
                  : Rational_Interval(EMPTY);
}

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \param a First exact input of the independent arithmetic model.
  \param b Second exact input of the independent arithmetic model.
  \return Independent sign, classification or size selected by this reference
    model.
  @verifies PPL-SPEC-000715
*/
unsigned
difference_geometry(const Exact_Interval_Atom& a,
                    const Exact_Interval_Atom& b) {
  if (a.lower == a.upper || b.lower == b.upper) {
    return 5;
  }
  if (b.upper <= a.lower || b.lower >= a.upper) {
    return 0;
  }
  if (b.lower <= a.lower && b.upper >= a.upper) {
    return 1;
  }
  if (b.lower <= a.lower) {
    return 2;
  }
  if (b.upper >= a.upper) {
    return 3;
  }
  return 4;
}

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \param geometry Expected literal interval geometry.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000715
*/
bool
rational_interval_difference_atom_matrix(unsigned geometry) {
  const std::array<mpq_class, 5> cuts = {{mpq_class(-3, 2), mpq_class(-1, 2),
                                          mpq_class(0), mpq_class(1),
                                          mpq_class(2)}};
  std::vector<Exact_Interval_Atom> atoms;
  for (unsigned i = 0; i < cuts.size(); ++i) {
    for (unsigned j = i; j < cuts.size(); ++j) {
      for (bool lower_open : {false, true}) {
        for (bool upper_open : {false, true}) {
          if (i == j && (lower_open || upper_open)) {
            continue;
          }
          atoms.push_back({cuts[i], cuts[j], lower_open, upper_open});
        }
      }
    }
  }
  unsigned cases = 0;
  for (const Exact_Interval_Atom& a : atoms) {
    for (const Exact_Interval_Atom& b : atoms) {
      if (difference_geometry(a, b) != geometry) {
        continue;
      }
      ++cases;
      const Rational_Interval source =
        bounded(a.lower, a.upper, a.lower_open, a.upper_open);
      const Rational_Interval removed =
        bounded(b.lower, b.upper, b.lower_open, b.upper_open);
      const Rational_Interval saved_removed(removed);
      const Rational_Interval expected = exact_difference_hull(a, b);
      Rational_Interval actual(source);
      actual.difference_assign(removed);
      if (!actual.OK() || actual != expected || removed != saved_removed) {
        nout << "difference geometry=" << geometry << ", A=" << source
             << ", B=" << removed << ", expected hull=" << expected
             << ", actual=" << actual << '\n';
        return false;
      }
      Rational_Interval self(source);
      self.difference_assign(self);
      if (!self.OK() || !self.is_empty()) {
        return false;
      }
    }
  }
  return cases != 0;
}

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000715
*/
bool
rational_difference_separated_and_touching_endpoints_match_exact_atoms() {
  return rational_interval_difference_atom_matrix(0);
}

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000715
*/
bool
rational_difference_covering_intervals_preserve_excluded_endpoint_points() {
  return rational_interval_difference_atom_matrix(1);
}

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000715
*/
bool
rational_difference_left_cuts_complement_each_endpoint_openness() {
  return rational_interval_difference_atom_matrix(2);
}

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000715
*/
bool
rational_difference_right_cuts_complement_each_endpoint_openness() {
  return rational_interval_difference_atom_matrix(3);
}

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000715
*/
bool
rational_difference_interior_holes_have_the_original_convex_hull() {
  return rational_interval_difference_atom_matrix(4);
}

/*!
  \brief Compute and check exact interval difference hulls using endpoint
    atoms.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000715
*/
bool
rational_difference_singleton_operands_match_exact_point_membership() {
  return rational_interval_difference_atom_matrix(5);
}

/*!
  \brief Check unbounded interval closure preserves excluded infinite limits.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000705
*/
bool
rational_unbounded_interval_closure_ignores_only_infinite_open_endpoints() {
  for (bool finite_open : {false, true}) {
    Rational_Interval below(EMPTY), above(EMPTY);
    below.build(i_constraint(finite_open ? LESS_THAN : LESS_OR_EQUAL,
                             mpq_class(3), true));
    above.build(i_constraint(finite_open ? GREATER_THAN : GREATER_OR_EQUAL,
                             mpq_class(-2), true));
    if (below.is_topologically_closed() != !finite_open ||
        above.is_topologically_closed() != !finite_open) {
      return false;
    }
    Rational_Interval closed_below(EMPTY), closed_above(EMPTY);
    closed_below.build(i_constraint(LESS_OR_EQUAL, mpq_class(3), true));
    closed_above.build(i_constraint(GREATER_OR_EQUAL, mpq_class(-2), true));
    below.topological_closure_assign();
    above.topological_closure_assign();
    if (!below.OK() || !above.OK() || below != closed_below ||
        above != closed_above || !below.is_topologically_closed() ||
        !above.is_topologically_closed()) {
      return false;
    }
  }
  return Rational_Interval(UNIVERSE).is_topologically_closed() &&
         Rational_Interval(EMPTY).is_topologically_closed();
}

/*!
  \brief Check interval difference identities for empty and universe
    operands.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000715
*/
bool
rational_interval_difference_respects_empty_and_universe_identities() {
  for (bool lower_open : {false, true}) {
    for (bool upper_open : {false, true}) {
      const Rational_Interval finite = bounded(-2, 3, lower_open, upper_open);
      Rational_Interval subtract_empty(finite), subtract_universe(finite);
      Rational_Interval from_empty(EMPTY);
      subtract_empty.difference_assign(Rational_Interval(EMPTY));
      subtract_universe.difference_assign(Rational_Interval(UNIVERSE));
      from_empty.difference_assign(finite);
      if (!subtract_empty.OK() || subtract_empty != finite ||
          !subtract_universe.OK() || !subtract_universe.is_empty() ||
          !from_empty.OK() || !from_empty.is_empty()) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(
  rational_interval_quotients_cover_both_denominator_and_numerator_signs);
DO_TEST(open_quotient_extrema_are_attained_only_when_their_endpoints_are);
DO_TEST(
  scalar_intersection_recognizes_closed_endpoint_and_interior_membership);
DO_TEST(scalar_intersection_respects_open_endpoints_empty_and_unbounded_sets);
DO_TEST(finite_checked_rationals_round_to_literal_integer_floor_and_ceiling);
DO_TEST(large_finite_rationals_keep_their_integer_part_and_strict_relation);
DO_TEST(unsigned_char_square_roots_are_exact_at_literal_perfect_squares);
DO_TEST(unsigned_char_square_roots_bound_nonsquares_and_neighboring_values);
DO_TEST(checked_signed_subtraction_preserves_exact_values_at_finite_limits);
DO_TEST(checked_signed_overflow_has_directed_bounds_and_safe_finite_recovery);
DO_TEST(interval_empty_checks_use_the_same_operation_status_and_geometry);
DO_TEST(
  scalar_interval_null_policy_retains_no_unsupported_properties_or_records);
DO_TEST(
  scalar_interval_open_policy_roundtrips_its_literal_open_and_closed_records);
DO_TEST(rational_info_empty_and_singleton_cache_histories_remain_distinct);
DO_TEST(integer_info_empty_cache_does_not_enable_unsupported_open_boundaries);
DO_TEST(
  rational_info_cardinality_records_preserve_stream_base_and_trailing_tokens);
DO_TEST(
  integer_info_cardinality_records_preserve_stream_base_and_trailing_tokens);
DO_TEST(gmp_rational_swap_exchanges_large_owned_numerators_and_denominators);
DO_TEST(
  gmp_rational_swap_handles_zero_and_self_without_losing_canonical_values);
DO_TEST(
  scalar_domain_extremes_distinguish_unbounded_exact_and_bounded_native_types);
DO_TEST(rational_interval_difference_preserves_both_strictly_disjoint_orders);
DO_TEST(
  rational_interval_topological_closure_observes_each_finite_open_boundary);
DO_TEST(
  rational_difference_separated_and_touching_endpoints_match_exact_atoms);
DO_TEST(
  rational_difference_covering_intervals_preserve_excluded_endpoint_points);
DO_TEST(rational_difference_left_cuts_complement_each_endpoint_openness);
DO_TEST(rational_difference_right_cuts_complement_each_endpoint_openness);
DO_TEST(rational_difference_interior_holes_have_the_original_convex_hull);
DO_TEST(rational_difference_singleton_operands_match_exact_point_membership);
DO_TEST(
  rational_unbounded_interval_closure_ignores_only_infinite_open_endpoints);
DO_TEST(rational_interval_difference_respects_empty_and_universe_identities);
END_MAIN
