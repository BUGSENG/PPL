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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "Linear_Expression_Impl_defs.hh"
#include <initializer_list>
#include <limits>
#include <vector>

namespace {

using Values = std::vector<Coefficient>;

Values
small_values(std::initializer_list<int> input) {
  Values result;
  for (int value : input)
    result.push_back(Coefficient(value));
  return result;
}

template <typename Row>
Linear_Expression_Impl<Row>
literal(const Values& values) {
  Linear_Expression_Impl<Row> result;
  result.set_space_dimension(values.size() - 1);
  dimension_type slot = 0;
  for (const Coefficient& value : values)
    result.set(slot++, value);
  return result;
}

template <typename Row>
bool
matches(const Linear_Expression_Impl<Row>& expression, const Values& values) {
  if (!expression.OK() || expression.space_dimension() + 1 != values.size())
    return false;
  dimension_type slot = 0;
  for (const Coefficient& value : values) {
    if (expression.get(slot++) != value)
      return false;
  }
  return true;
}

template <typename Destination_Row, typename Source_Row>
bool
addition_case(const Values& left, const Values& right, const Values& expected) {
  auto destination = literal<Destination_Row>(left);
  const auto source = literal<Source_Row>(right);
  const bool same_receiver = &(destination += source) == &destination;
  return same_receiver && matches(destination, expected) && matches(source, right);
}

template <typename Destination_Row, typename Source_Row>
bool
subtraction_case(const Values& left, const Values& right,
                 const Values& expected) {
  auto destination = literal<Destination_Row>(left);
  const auto source = literal<Source_Row>(right);
  const bool same_receiver = &(destination -= source) == &destination;
  return same_receiver && matches(destination, expected) && matches(source, right);
}

bool
sparse_addition_merges_dense_holes_signs_and_cancellation() {
  return addition_case<Sparse_Row, Dense_Row>(
    small_values({4, 2, -3, 0, 5}),
    small_values({-1, -2, 0, 7, -5}),
    small_values({3, 0, -3, 7, 0}));
}

bool
dense_subtraction_merges_sparse_holes_signs_and_cancellation() {
  return subtraction_case<Dense_Row, Sparse_Row>(
    small_values({4, 2, -3, 0, 5}),
    small_values({-1, -2, 0, 7, -5}),
    small_values({5, 4, -3, -7, 10}));
}

bool
longer_sources_extend_the_result_without_losing_zero_columns() {
  const Values left = small_values({3, 2});
  const Values right = small_values({-4, -2, 0, 7, 0, -11, 0});
  return addition_case<Sparse_Row, Dense_Row>(
      left, right, small_values({-1, 0, 0, 7, 0, -11, 0}))
    && subtraction_case<Dense_Row, Sparse_Row>(
      left, right, small_values({7, 4, 0, -7, 0, 11, 0}));
}

bool
shorter_sources_preserve_all_destination_tail_coefficients() {
  const Values left = small_values({8, -5, 0, 13, 0, -17, 0});
  const Values right = small_values({-3, 5, 0});
  return addition_case<Sparse_Row, Dense_Row>(
      left, right, small_values({5, 0, 0, 13, 0, -17, 0}))
    && subtraction_case<Dense_Row, Sparse_Row>(
      left, right, small_values({11, -10, 0, 13, 0, -17, 0}));
}

bool
scalar_and_zero_operands_keep_the_maximum_ambient_dimension() {
  return addition_case<Sparse_Row, Dense_Row>(
      small_values({-7}), small_values({12}), small_values({5}))
    && subtraction_case<Dense_Row, Sparse_Row>(
      small_values({-7}), small_values({12}), small_values({-19}))
    && addition_case<Sparse_Row, Dense_Row>(
      small_values({0}), small_values({0, 0, 0, 0, 0}),
      small_values({0, 0, 0, 0, 0}))
    && subtraction_case<Dense_Row, Sparse_Row>(
      small_values({23, 0, 0, 0, 0}), small_values({0}),
      small_values({23, 0, 0, 0, 0}));
}

bool
complete_cancellation_retains_the_requested_ambient_dimension() {
  const Values values = small_values({17, -2, 0, 5, 0, -7, 0});
  const Values opposite = small_values({-17, 2, 0, -5, 0, 7, 0});
  const Values zero = small_values({0, 0, 0, 0, 0, 0, 0});
  return addition_case<Sparse_Row, Dense_Row>(values, opposite, zero)
    && subtraction_case<Dense_Row, Sparse_Row>(values, values, zero);
}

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
  if (!matches(destination, small_values({17, 0, 11, 5, 0, -7})))
    return false;
  destination += second;
  if (!matches(destination, small_values({24, 0, 0, 0, 13, -7})))
    return false;
  destination -= first;
  if (!matches(destination, small_values({26, -3, -11, 0, 13, -7})))
    return false;
  destination -= second;
  return matches(destination, initial) && matches(first, first_values)
    && matches(second, second_values);
}

bool
alternating_updates_restore_values_and_leave_both_sources_unchanged() {
  return alternating_history<Sparse_Row, Dense_Row>()
    && alternating_history<Dense_Row, Sparse_Row>();
}

bool
large_coefficients_are_exact_and_owned_after_sources_are_replaced() {
  Coefficient large(1);
  const unsigned exponent = std::numeric_limits<Coefficient>::is_bounded
    ? static_cast<unsigned>(std::numeric_limits<Coefficient>::digits / 2)
    : 257U;
  large <<= exponent;
  large += 37;
  const Values left = {-large, large, 0, large + 5, 0};
  const Values right = {large, 0, -large, -large, 7};
  const Values sum = {0, large, -large, 5, 7};
  const Values difference = {-2*large, large, large, 2*large + 5, -7};
  auto sparse = literal<Sparse_Row>(left);
  auto dense_source = literal<Dense_Row>(right);
  sparse += dense_source;
  auto dense = literal<Dense_Row>(left);
  auto sparse_source = literal<Sparse_Row>(right);
  dense -= sparse_source;
  if (!matches(sparse, sum) || !matches(dense, difference)
      || !matches(dense_source, right) || !matches(sparse_source, right))
    return false;
  dense_source.set_space_dimension(0);
  dense_source.set_inhomogeneous_term(Coefficient(0));
  sparse_source.set_space_dimension(0);
  sparse_source.set_inhomogeneous_term(Coefficient(0));
  return matches(sparse, sum) && matches(dense, difference)
    && matches(dense_source, small_values({0}))
    && matches(sparse_source, small_values({0}));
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
END_MAIN
