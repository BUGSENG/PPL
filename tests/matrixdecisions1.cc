/* Test matrix replacement, equality and bit-row sorting histories.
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
#include "Matrix_defs.hh"
#include "Bit_Matrix_defs.hh"
#include <initializer_list>
#include <sstream>

namespace {

template <typename Row>
bool matches(const Matrix<Row>& matrix, dimension_type columns,
             std::initializer_list<std::initializer_list<int>> values) {
  if (!matrix.OK() || matrix.num_rows() != values.size()
      || matrix.num_columns() != columns)
    return false;
  dimension_type i = 0;
  for (const auto& expected : values) {
    if (expected.size() != columns || !matrix[i].OK()
        || matrix[i].size() != columns)
      return false;
    dimension_type j = 0;
    for (int value : expected)
      if (matrix[i][j++] != value)
        return false;
    ++i;
  }
  return true;
}

template <typename Row>
void fill(Matrix<Row>& matrix,
          std::initializer_list<std::initializer_list<int>> values) {
  dimension_type i = 0;
  for (const auto& row : values) {
    dimension_type j = 0;
    for (int value : row) {
      if (value != 0)
        matrix[i][j] = value;
      ++j;
    }
    ++i;
  }
}

template <typename Row>
bool square_history() {
  // The one-argument constructor makes a square matrix of zero coefficients.
  Matrix<Row> matrix(3);
  if (!matches(matrix, 3, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}))
    return false;
  fill(matrix, {{-2, 0, 3}, {5, -7, 0}, {0, 11, -13}});
  const Matrix<Row> saved(matrix);
  matrix.swap_columns(0, 2);
  if (!matches(matrix, 3, {{3, 0, -2}, {0, -7, 5}, {-13, 11, 0}}))
    return false;
  matrix.resize(2, 2);
  return matches(matrix, 2, {{3, 0}, {0, -7}})
    && matches(saved, 3, {{-2, 0, 3}, {5, -7, 0}, {0, 11, -13}});
}

bool square_constructor_supplies_zeroes_and_owned_permuted_rows() {
  return square_history<Dense_Row>() && square_history<Sparse_Row>();
}

template <typename Row>
bool load_history() {
  Matrix<Row> source(1, 3);
  fill(source, {{-2, 0, 7}});
  Matrix<Row> receiver(3, 2);
  fill(receiver, {{11, -13}, {17, -19}, {23, -29}});
  std::stringstream stream;
  source.ascii_dump(stream);
  if (!receiver.ascii_load(stream)
      || !matches(receiver, 3, {{-2, 0, 7}}))
    return false;
  source[0][0] = 31;
  receiver[0][2] = -37;
  return matches(source, 3, {{31, 0, 7}})
    && matches(receiver, 3, {{-2, 0, -37}});
}

bool successful_load_replaces_existing_rows_with_independent_values() {
  return load_history<Dense_Row>() && load_history<Sparse_Row>();
}

template <typename Row>
bool empty_shapes() {
  Matrix<Row> no_rows3(0, 3), no_rows4(0, 4);
  Matrix<Row> one_empty_row(1, 0), two_empty_rows(2, 0);
  if (!matches(no_rows3, 3, {}) || !matches(no_rows4, 4, {})
      || !matches(one_empty_row, 0, {{}})
      || !matches(two_empty_rows, 0, {{}, {}}))
    return false;
  if (no_rows3 == no_rows4 || no_rows4 == no_rows3
      || one_empty_row == two_empty_rows || two_empty_rows == one_empty_row)
    return false;
  Matrix<Row> saved(no_rows3);
  no_rows3.resize(1, 3);
  return matches(saved, 3, {}) && matches(no_rows3, 3, {{0, 0, 0}})
    && !(saved == no_rows3);
}

bool equality_distinguishes_column_counts_and_zero_width_row_counts() {
  return empty_shapes<Dense_Row>() && empty_shapes<Sparse_Row>();
}

template <typename Row>
bool differing_cell() {
  Matrix<Row> left(3, 4);
  fill(left, {{2, 0, -3, 0}, {0, 5, 0, -7}, {-11, 0, 13, 0}});
  Matrix<Row> right(left);
  right[2][3] = 17;
  if (left == right || right == left
      || !matches(left, 4, {{2, 0, -3, 0}, {0, 5, 0, -7}, {-11, 0, 13, 0}})
      || !matches(right, 4, {{2, 0, -3, 0}, {0, 5, 0, -7}, {-11, 0, 13, 17}}))
    return false;
  right[2][3] = 0;
  return left == right && right == left
    && matches(right, 4, {{2, 0, -3, 0}, {0, 5, 0, -7}, {-11, 0, 13, 0}});
}

bool equality_rejects_a_different_trailing_coefficient_and_accepts_restore() {
  return differing_cell<Dense_Row>() && differing_cell<Sparse_Row>();
}

bool bit_matches(const Bit_Matrix& matrix, dimension_type columns,
                 std::initializer_list<std::initializer_list<unsigned>> values) {
  if (!matrix.OK() || matrix.num_rows() != values.size()
      || matrix.num_columns() != columns)
    return false;
  dimension_type i = 0;
  for (const auto& row : values) {
    if (row.size() != columns)
      return false;
    dimension_type j = 0;
    for (unsigned value : row)
      if (matrix[i][j++] != (value != 0))
        return false;
    ++i;
  }
  return true;
}

bool bit_equality_distinguishes_dimensions_cells_and_owned_copies() {
  Bit_Matrix source(3, 5);
  source[0].set(0); source[0].set(3);
  source[1].set(1); source[1].set(4);
  source[2].set(2);
  Bit_Matrix changed(source);
  changed[2].set(4);
  Bit_Matrix different_width(3, 6), different_rows(2, 5);
  if (source == changed || changed == source
      || source == different_width || source == different_rows
      || !bit_matches(source, 5, {{1,0,0,1,0}, {0,1,0,0,1}, {0,0,1,0,0}})
      || !bit_matches(changed, 5, {{1,0,0,1,0}, {0,1,0,0,1}, {0,0,1,0,1}}))
    return false;
  changed[2].clear(4);
  return changed == source
    && bit_matches(changed, 5, {{1,0,0,1,0}, {0,1,0,0,1}, {0,0,1,0,0}});
}

bool bit_sort_deduplicates_unordered_rows_before_literal_transpose() {
  Bit_Matrix matrix(4, 5);
  matrix[0].set(0); matrix[0].set(4);
  matrix[1].set(1);
  matrix[2].set(0); matrix[2].set(4);
  if (!bit_matches(matrix, 5,
                   {{1,0,0,0,1}, {0,1,0,0,0}, {1,0,0,0,1}, {0,0,0,0,0}}))
    return false;
#ifndef PPL_NDEBUG
  if (matrix.check_sorted())
    return false;
#endif // !defined(PPL_NDEBUG)
  matrix.sort_rows();
  if (!bit_matches(matrix, 5, {{0,0,0,0,0}, {0,1,0,0,0}, {1,0,0,0,1}}))
    return false;
#ifndef PPL_NDEBUG
  if (!matrix.check_sorted())
    return false;
#endif // !defined(PPL_NDEBUG)
  matrix.transpose();
  if (!bit_matches(matrix, 3, {{0,0,1}, {0,1,0}, {0,0,0}, {0,0,0}, {0,0,1}}))
    return false;
  matrix.transpose();
  return bit_matches(matrix, 5, {{0,0,0,0,0}, {0,1,0,0,0}, {1,0,0,0,1}});
}

} // namespace

BEGIN_MAIN
  DO_TEST(square_constructor_supplies_zeroes_and_owned_permuted_rows);
  DO_TEST(successful_load_replaces_existing_rows_with_independent_values);
  DO_TEST(equality_distinguishes_column_counts_and_zero_width_row_counts);
  DO_TEST(equality_rejects_a_different_trailing_coefficient_and_accepts_restore);
  DO_TEST(bit_equality_distinguishes_dimensions_cells_and_owned_copies);
  DO_TEST(bit_sort_deduplicates_unordered_rows_before_literal_transpose);
END_MAIN
