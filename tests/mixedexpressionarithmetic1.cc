/* Test mixed dense/sparse expression arithmetic against literal vectors.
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
#include "Linear_Expression_Impl_defs.hh"
#include <initializer_list>
#include <limits>
#include <vector>

namespace {

/*!
  \brief Build independent literal affine vectors for mixed arithmetic
    controls.
  @verifies PPL-SPEC-000077
*/
using Values = std::vector<Coefficient>;

/*!
  \brief Build independent literal affine vectors for mixed arithmetic
    controls.
  \param input Source value or stream supplying the controlled record.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000077
*/
Values
small_values(std::initializer_list<int> input) {
  Values result;
  for (int value : input) {
    result.push_back(Coefficient(value));
  }
  return result;
}

/*!
  \brief Build independent literal affine vectors for mixed arithmetic
    controls.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param values Independent ordered collection of reference values.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000077
*/
template <typename Row>
Linear_Expression_Impl<Row>
literal(const Values& values) {
  Linear_Expression_Impl<Row> result;
  result.set_space_dimension(values.size() - 1);
  dimension_type slot = 0;
  for (const Coefficient& value : values) {
    result.set(slot++, value);
  }
  return result;
}

/*!
  \brief Build independent literal affine vectors for mixed arithmetic
    controls.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param expression Affine expression supplied to the operation or model.
  \param values Independent ordered collection of reference values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
template <typename Row>
bool
matches(const Linear_Expression_Impl<Row>& expression, const Values& values) {
  if (!expression.OK() || expression.space_dimension() + 1 != values.size()) {
    return false;
  }
  dimension_type slot = 0;
  for (const Coefficient& value : values) {
    if (expression.get(slot++) != value) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \tparam Destination_Row Coefficient-row type used by the exact vector
    control.
  \tparam Source_Row Coefficient-row type used by the exact vector control.
  \param left Left source or independent reference value.
  \param right Right source or independent reference value.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
template <typename Destination_Row, typename Source_Row>
bool
addition_case(const Values& left, const Values& right,
              const Values& expected) {
  auto destination = literal<Destination_Row>(left);
  const auto source = literal<Source_Row>(right);
  const bool same_receiver = &(destination += source) == &destination;
  return same_receiver && matches(destination, expected) &&
         matches(source, right);
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \tparam Destination_Row Coefficient-row type used by the exact vector
    control.
  \tparam Source_Row Coefficient-row type used by the exact vector control.
  \param left Left source or independent reference value.
  \param right Right source or independent reference value.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
template <typename Destination_Row, typename Source_Row>
bool
subtraction_case(const Values& left, const Values& right,
                 const Values& expected) {
  auto destination = literal<Destination_Row>(left);
  const auto source = literal<Source_Row>(right);
  const bool same_receiver = &(destination -= source) == &destination;
  return same_receiver && matches(destination, expected) &&
         matches(source, right);
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
bool
sparse_addition_merges_dense_holes_signs_and_cancellation() {
  return addition_case<Sparse_Row, Dense_Row>(
    small_values({4, 2, -3, 0, 5}), small_values({-1, -2, 0, 7, -5}),
    small_values({3, 0, -3, 7, 0}));
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
bool
dense_subtraction_merges_sparse_holes_signs_and_cancellation() {
  return subtraction_case<Dense_Row, Sparse_Row>(
    small_values({4, 2, -3, 0, 5}), small_values({-1, -2, 0, 7, -5}),
    small_values({5, 4, -3, -7, 10}));
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
bool
longer_sources_extend_the_result_without_losing_zero_columns() {
  const Values left = small_values({3, 2});
  const Values right = small_values({-4, -2, 0, 7, 0, -11, 0});
  return addition_case<Sparse_Row, Dense_Row>(
           left, right, small_values({-1, 0, 0, 7, 0, -11, 0})) &&
         subtraction_case<Dense_Row, Sparse_Row>(
           left, right, small_values({7, 4, 0, -7, 0, 11, 0}));
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
bool
shorter_sources_preserve_all_destination_tail_coefficients() {
  const Values left = small_values({8, -5, 0, 13, 0, -17, 0});
  const Values right = small_values({-3, 5, 0});
  return addition_case<Sparse_Row, Dense_Row>(
           left, right, small_values({5, 0, 0, 13, 0, -17, 0})) &&
         subtraction_case<Dense_Row, Sparse_Row>(
           left, right, small_values({11, -10, 0, 13, 0, -17, 0}));
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
bool
scalar_and_zero_operands_keep_the_maximum_ambient_dimension() {
  return addition_case<Sparse_Row, Dense_Row>(
           small_values({-7}), small_values({12}), small_values({5})) &&
         subtraction_case<Dense_Row, Sparse_Row>(
           small_values({-7}), small_values({12}), small_values({-19})) &&
         addition_case<Sparse_Row, Dense_Row>(
           small_values({0}), small_values({0, 0, 0, 0, 0}),
           small_values({0, 0, 0, 0, 0})) &&
         subtraction_case<Dense_Row, Sparse_Row>(
           small_values({23, 0, 0, 0, 0}), small_values({0}),
           small_values({23, 0, 0, 0, 0}));
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
bool
complete_cancellation_retains_the_requested_ambient_dimension() {
  const Values values = small_values({17, -2, 0, 5, 0, -7, 0});
  const Values opposite = small_values({-17, 2, 0, -5, 0, 7, 0});
  const Values zero = small_values({0, 0, 0, 0, 0, 0, 0});
  return addition_case<Sparse_Row, Dense_Row>(values, opposite, zero) &&
         subtraction_case<Dense_Row, Sparse_Row>(values, values, zero);
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \tparam Destination_Row Coefficient-row type used by the exact vector
    control.
  \tparam Source_Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
template <typename Destination_Row, typename Source_Row>
bool
alternating_history() {
  const Values initial = small_values({19, -3, 0, 5, 0, -7});
  const Values first_values = small_values({-2, 3, 11});
  const Values second_values = small_values({7, 0, -11, -5, 13, 0});
  auto destination = literal<Destination_Row>(initial);
  const auto first = literal<Source_Row>(first_values);
  const auto second = literal<Source_Row>(second_values);
  destination += first;
  if (!matches(destination, small_values({17, 0, 11, 5, 0, -7}))) {
    return false;
  }
  destination += second;
  if (!matches(destination, small_values({24, 0, 0, 0, 13, -7}))) {
    return false;
  }
  destination -= first;
  if (!matches(destination, small_values({26, -3, -11, 0, 13, -7}))) {
    return false;
  }
  destination -= second;
  return matches(destination, initial) && matches(first, first_values) &&
         matches(second, second_values);
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
bool
alternating_updates_restore_values_and_leave_both_sources_unchanged() {
  return alternating_history<Sparse_Row, Dense_Row>() &&
         alternating_history<Dense_Row, Sparse_Row>();
}

/*!
  \brief Check mixed affine sums and differences against exact literal
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000077
*/
bool
large_coefficients_are_exact_and_owned_after_sources_are_replaced() {
  Coefficient large(1);
  const unsigned exponent =
    std::numeric_limits<Coefficient>::is_bounded
      ? static_cast<unsigned>(std::numeric_limits<Coefficient>::digits / 2)
      : 257U;
  mul_2exp_assign(large, large, exponent);
  large += 37;
  const Values left = {-large, large, 0, large + 5, 0};
  const Values right = {large, 0, -large, -large, 7};
  const Values sum = {0, large, -large, 5, 7};
  const Values difference = {-2 * large, large, large, 2 * large + 5, -7};
  auto sparse = literal<Sparse_Row>(left);
  auto dense_source = literal<Dense_Row>(right);
  sparse += dense_source;
  auto dense = literal<Dense_Row>(left);
  auto sparse_source = literal<Sparse_Row>(right);
  dense -= sparse_source;
  if (!matches(sparse, sum) || !matches(dense, difference) ||
      !matches(dense_source, right) || !matches(sparse_source, right)) {
    return false;
  }
  dense_source.set_space_dimension(0);
  dense_source.set_inhomogeneous_term(Coefficient(0));
  sparse_source.set_space_dimension(0);
  sparse_source.set_inhomogeneous_term(Coefficient(0));
  return matches(sparse, sum) && matches(dense, difference) &&
         matches(dense_source, small_values({0})) &&
         matches(sparse_source, small_values({0}));
}

} // namespace

namespace {

/*!
  \brief Check weighted affine ranges preserve exact selected and outside
    coefficients.
  \tparam Destination_Row Coefficient-row type used by the exact vector
    control.
  \tparam Source_Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-001625
*/
template <typename Destination_Row, typename Source_Row>
bool
zero_weighted_subranges_match_literal_coefficients() {
  const Values left = small_values({3, -2, 0, 5, -7, 1});
  const Values right = small_values({8, 0, 2, -1, 0, 4});
  const Coefficient zero(0);
  const auto source = literal<Source_Row>(right);
  for (dimension_type start = 0; start <= left.size(); ++start) {
    for (dimension_type end = start; end <= left.size(); ++end) {
      auto actual = literal<Destination_Row>(left);
      Values expected(left);
      for (dimension_type slot = start; slot < end; ++slot) {
        expected[slot] = 0;
      }
      // An empty range changes no coefficient. A proper prefix must not
      // erase any later coefficient, even when it is stored sparsely.
      actual.linear_combine_lax(source, zero, zero, start, end);
      if (!matches(actual, expected) || !matches(source, right)) {
        nout << "zero-weighted subrange [" << start << ',' << end << ")\n";
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check weighted affine ranges preserve exact selected and outside
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-001625
*/
bool
zero_weighted_ranges_clear_only_the_selected_literal_slots() {
  return zero_weighted_subranges_match_literal_coefficients<Dense_Row,
                                                            Dense_Row>() &&
         zero_weighted_subranges_match_literal_coefficients<Dense_Row,
                                                            Sparse_Row>() &&
         zero_weighted_subranges_match_literal_coefficients<Sparse_Row,
                                                            Dense_Row>() &&
         zero_weighted_subranges_match_literal_coefficients<Sparse_Row,
                                                            Sparse_Row>();
}

/*!
  \brief Check weighted affine ranges preserve exact selected and outside
    coefficients.
  \tparam Destination_Row Coefficient-row type used by the exact vector
    control.
  \tparam Source_Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-001625
*/
template <typename Destination_Row, typename Source_Row>
bool
unit_weighted_short_sources_preserve_literal_tails() {
  const Values left = small_values({3, -2, 0, 5, -7, 1});
  const Values complete_right = small_values({8, 0, 2, -1, 0});
  const Coefficient one(1);
  for (dimension_type length : {1U, 2U, 3U, 5U}) {
    const Values right(complete_right.begin(),
                       complete_right.begin() + length);
    const auto source = literal<Source_Row>(right);
    for (int weight : {-2, 0, 3}) {
      auto actual = literal<Destination_Row>(left);
      const Coefficient other_weight(weight);
      Values expected(left);
      for (dimension_type slot = 0; slot < length; ++slot) {
        expected[slot] += other_weight * right[slot];
      }
      actual.linear_combine_lax(source, one, other_weight);
      if (!matches(actual, expected) || !matches(source, right)) {
        nout << "short source length=" << length << ", weight=" << weight
             << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check weighted affine ranges preserve exact selected and outside
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000079
  @verifies PPL-SPEC-001625
*/
bool
unit_left_weight_preserves_every_unmatched_destination_coefficient() {
  return unit_weighted_short_sources_preserve_literal_tails<Dense_Row,
                                                            Dense_Row>() &&
         unit_weighted_short_sources_preserve_literal_tails<Dense_Row,
                                                            Sparse_Row>() &&
         unit_weighted_short_sources_preserve_literal_tails<Sparse_Row,
                                                            Dense_Row>() &&
         unit_weighted_short_sources_preserve_literal_tails<Sparse_Row,
                                                            Sparse_Row>();
}

/*!
  \brief Check empty affine coordinate deletion preserves the complete
    expression.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000082
*/
template <typename Row>
bool
empty_dimension_removal_preserves_literal_expression() {
  for (const Values& values :
       {small_values({0}), small_values({-3}), small_values({0, 0, 0, 0}),
        small_values({3, -2, 0, 5, 0})}) {
    auto actual = literal<Row>(values);
    actual.remove_space_dimensions(Variables_Set());
    if (!matches(actual, values)) {
      return false;
    }
    // Repeat after the first no-op so no pending bookkeeping can hide a
    // later change of dimension or of the constant coefficient.
    actual.remove_space_dimensions(Variables_Set());
    if (!matches(actual, values)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check empty affine coordinate deletion preserves the complete
    expression.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000082
*/
bool
removing_no_variables_preserves_scalar_zero_and_nonscalar_expressions() {
  return empty_dimension_removal_preserves_literal_expression<Dense_Row>() &&
         empty_dimension_removal_preserves_literal_expression<Sparse_Row>();
}

} // namespace

BEGIN_MAIN
DO_TEST(sparse_addition_merges_dense_holes_signs_and_cancellation);
DO_TEST(dense_subtraction_merges_sparse_holes_signs_and_cancellation);
DO_TEST(longer_sources_extend_the_result_without_losing_zero_columns);
DO_TEST(shorter_sources_preserve_all_destination_tail_coefficients);
DO_TEST(scalar_and_zero_operands_keep_the_maximum_ambient_dimension);
DO_TEST(complete_cancellation_retains_the_requested_ambient_dimension);
DO_TEST(alternating_updates_restore_values_and_leave_both_sources_unchanged);
DO_TEST(large_coefficients_are_exact_and_owned_after_sources_are_replaced);
DO_TEST(zero_weighted_ranges_clear_only_the_selected_literal_slots);
DO_TEST(unit_left_weight_preserves_every_unmatched_destination_coefficient);
DO_TEST(
  removing_no_variables_preserves_scalar_zero_and_nonscalar_expressions);
END_MAIN
