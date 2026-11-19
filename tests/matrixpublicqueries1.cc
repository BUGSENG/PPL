/* Test public matrix column, row-range and ownership queries.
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
#include <utility>
#include "Matrix_defs.hh"
#include <initializer_list>

namespace {

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param matrix Matrix compared with independently specified rows.
  \param columns Number of columns in the reference rectangle.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000371
  @verifies PPL-SPEC-000369
  @verifies PPL-SPEC-000364
  @verifies PPL-SPEC-000375
*/
template <typename Row>
bool
matches(const Matrix<Row>& matrix, dimension_type columns,
        std::initializer_list<std::initializer_list<int>> expected) {
  if (!matrix.OK() || matrix.num_rows() != expected.size() ||
      matrix.num_columns() != columns) {
    return false;
  }
  dimension_type i = 0;
  for (const auto& values : expected) {
    const Row& row = matrix[i++];
    if (!row.OK() || row.size() != columns || values.size() != columns) {
      return false;
    }
    dimension_type j = 0;
    for (int value : values) {
      if (row[j++] != value) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param matrix Matrix compared with independently specified rows.
  \param values Independent ordered collection of reference values.
  @verifies PPL-SPEC-000371
  @verifies PPL-SPEC-000369
  @verifies PPL-SPEC-000364
  @verifies PPL-SPEC-000375
*/
template <typename Row>
void
fill(Matrix<Row>& matrix,
     std::initializer_list<std::initializer_list<int>> values) {
  dimension_type i = 0;
  for (const auto& row : values) {
    dimension_type j = 0;
    for (int value : row) {
      // Construction already supplies zeroes; do not force sparse zero
      // entries.
      if (value != 0) {
        matrix[i][j] = value;
      }
      ++j;
    }
    ++i;
  }
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000371
*/
template <typename Row>
bool
column_history() {
  Matrix<Row> matrix(3, 5);
  fill(matrix,
       {{0, -3, 5, 0, 11}, {13, 0, -17, 19, 0}, {-23, 29, 0, -31, 37}});
  matrix.swap_columns(0, 4);
  if (!matches(
        matrix, 5,
        {{11, -3, 5, 0, 0}, {0, 0, -17, 19, 13}, {37, 29, 0, -31, -23}})) {
    return false;
  }
  matrix.swap_columns(1, 3);
  if (!matches(
        matrix, 5,
        {{11, 0, 5, -3, 0}, {0, 19, -17, 0, 13}, {37, -31, 0, 29, -23}})) {
    return false;
  }
  matrix.swap_columns(2, 2);
  if (!matches(
        matrix, 5,
        {{11, 0, 5, -3, 0}, {0, 19, -17, 0, 13}, {37, -31, 0, 29, -23}})) {
    return false;
  }
  matrix.swap_columns(3, 1);
  matrix.swap_columns(4, 0);
  return matches(
    matrix, 5,
    {{0, -3, 5, 0, 11}, {13, 0, -17, 19, 0}, {-23, 29, 0, -31, 37}});
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000371
*/
bool
column_swaps_move_signed_values_and_zeroes_in_rectangular_rows() {
  return column_history<Dense_Row>() && column_history<Sparse_Row>();
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000369
*/
template <typename Row>
bool
range_history() {
  Matrix<Row> matrix(5, 3);
  fill(matrix,
       {{2, 0, -3}, {5, -7, 0}, {0, 11, -13}, {17, 0, -19}, {0, -23, 29}});
  matrix.remove_rows(matrix.begin() + 1, matrix.begin() + 3);
  if (!matches(matrix, 3, {{2, 0, -3}, {17, 0, -19}, {0, -23, 29}})) {
    return false;
  }
  matrix.remove_rows(matrix.begin(), matrix.begin() + 1);
  if (!matches(matrix, 3, {{17, 0, -19}, {0, -23, 29}})) {
    return false;
  }
  matrix.remove_rows(matrix.begin() + 1, matrix.begin() + 1);
  if (!matches(matrix, 3, {{17, 0, -19}, {0, -23, 29}})) {
    return false;
  }
  matrix.remove_rows(matrix.begin() + 1, matrix.end());
  if (!matches(matrix, 3, {{17, 0, -19}})) {
    return false;
  }
  matrix.remove_rows(matrix.begin(), matrix.end());
  if (!matrix.has_no_rows() || !matches(matrix, 3, {})) {
    return false;
  }

  Row external(3);
  external[0] = -31;
  external[2] = 37;
  matrix.add_row(external);
  external[0] = 41;
  return matches(matrix, 3, {{-31, 0, 37}}) && external.OK() &&
         external[0] == 41 && external[1] == 0 && external[2] == 37;
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000369
*/
bool
iterator_range_removal_preserves_columns_order_and_refill_independence() {
  return range_history<Dense_Row>() && range_history<Sparse_Row>();
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000364
*/
template <typename Row>
bool
row_count_history() {
  Matrix<Row> matrix(0, 5);
  if (!matrix.has_no_rows() || !matches(matrix, 5, {})) {
    return false;
  }
  matrix.resize(2, 5);
  if (matrix.has_no_rows() ||
      !matches(matrix, 5, {{0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}})) {
    return false;
  }
  matrix.resize(2, 0);
  if (matrix.has_no_rows() || !matches(matrix, 0, {{}, {}})) {
    return false;
  }
  // Limit queries must accommodate these small successfully constructed
  // sizes; no enormous allocation or exact platform-specific capacity is
  // assumed.
  if (Matrix<Row>::max_num_rows() < 2 || Matrix<Row>::max_num_columns() < 5) {
    return false;
  }
  matrix.resize(0, 7);
  if (!matrix.has_no_rows() || !matches(matrix, 7, {})) {
    return false;
  }
  matrix.clear();
  return matrix.has_no_rows() && matches(matrix, 0, {});
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000364
*/
bool
no_rows_is_distinct_from_zero_width_across_resize_and_clear() {
  return row_count_history<Dense_Row>() && row_count_history<Sparse_Row>();
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param matrix Matrix compared with independently specified rows.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000375
*/
template <typename Row>
bool
memory_partition(const Matrix<Row>& matrix) {
  // The matrix owns one reserved array of Row objects and each live row's
  // external allocation. Do not compare capacities of independent copies.
  memory_size_type owned =
    static_cast<memory_size_type>(matrix.capacity()) * sizeof(Row);
  for (const auto& element : std::as_const(matrix)) {
    owned += element.external_memory_in_bytes();
  }
  return matrix.external_memory_in_bytes() == owned &&
         matrix.total_memory_in_bytes() == sizeof(matrix) + owned;
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000375
*/
template <typename Row>
bool
memory_history() {
  Matrix<Row> matrix(2, 3);
  fill(matrix, {{-43, 0, 47}, {0, 53, -59}});
  if (!matches(matrix, 3, {{-43, 0, 47}, {0, 53, -59}}) ||
      !memory_partition(matrix)) {
    return false;
  }
  Matrix<Row> saved(matrix);
  matrix.resize(4, 5);
  if (!matches(matrix, 5,
               {{-43, 0, 47, 0, 0},
                {0, 53, -59, 0, 0},
                {0, 0, 0, 0, 0},
                {0, 0, 0, 0, 0}}) ||
      !memory_partition(matrix) ||
      !matches(saved, 3, {{-43, 0, 47}, {0, 53, -59}}) ||
      !memory_partition(saved)) {
    return false;
  }
  matrix[2][4] = 61;
  matrix.resize(3, 2);
  if (!matches(matrix, 2, {{-43, 0}, {0, 53}, {0, 0}}) ||
      !memory_partition(matrix)) {
    return false;
  }
  Matrix<Row> no_rows(0, 7);
  matrix.m_swap(no_rows);
  if (!matches(matrix, 7, {}) || !matrix.has_no_rows() ||
      !matches(no_rows, 2, {{-43, 0}, {0, 53}, {0, 0}}) ||
      !memory_partition(matrix) || !memory_partition(no_rows)) {
    return false;
  }
  matrix.clear();
  return matches(matrix, 0, {}) && memory_partition(matrix) &&
         matches(saved, 3, {{-43, 0, 47}, {0, 53, -59}}) &&
         memory_partition(saved);
}

/*!
  \brief Check public matrix queries and transformations against literal
    rectangular arrays.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000375
*/
bool
memory_queries_partition_owned_rows_without_changing_literal_values() {
  return memory_history<Dense_Row>() && memory_history<Sparse_Row>();
}

} // namespace

BEGIN_MAIN
DO_TEST(column_swaps_move_signed_values_and_zeroes_in_rectangular_rows);
DO_TEST(
  iterator_range_removal_preserves_columns_order_and_refill_independence);
DO_TEST(no_rows_is_distinct_from_zero_width_across_resize_and_clear);
DO_TEST(memory_queries_partition_owned_rows_without_changing_literal_values);
END_MAIN
