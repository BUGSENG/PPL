/* Internal rectangular coefficient-matrix contracts.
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
#include "throw_on_allocation.hh"
#include <algorithm>
#include <array>
#include <iterator>
#include <sstream>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000369
  @verifies PPL-SPEC-000374
*/
struct Array {
  dimension_type columns;
  std::vector<std::vector<long>> rows;

  /*!
    @verifies PPL-SPEC-000374
  */
  Array(dimension_type r, dimension_type c)
    : columns(c), rows(r, std::vector<long>(c)) {
  }

  /*!
    @verifies PPL-SPEC-000369
  */
  void
  resize(dimension_type r, dimension_type c) {
    rows.resize(r);
    for (auto& row : rows) {
      row.resize(c, 0);
    }
    columns = c;
  }
};

/*!
  @verifies PPL-SPEC-000361
  @verifies PPL-SPEC-000362
  @verifies PPL-SPEC-000363
  @verifies PPL-SPEC-000364
  @verifies PPL-SPEC-000365
  @verifies PPL-SPEC-000369
  @verifies PPL-SPEC-000370
  @verifies PPL-SPEC-000371
  @verifies PPL-SPEC-000372
  @verifies PPL-SPEC-000373
  @verifies PPL-SPEC-000374
  @verifies PPL-SPEC-000375
*/
Array
literal_array(dimension_type rows, dimension_type columns) {
  Array result(rows, columns);
  for (dimension_type i = 0; i != rows; ++i) {
    for (dimension_type j = 0; j != columns; ++j) {
      result.rows[i][j] =
        (i + 2 * j) % 3 == 0 ? 0 : static_cast<long>((3 * i + j) % 7) - 3;
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000361
  @verifies PPL-SPEC-000362
  @verifies PPL-SPEC-000363
  @verifies PPL-SPEC-000364
  @verifies PPL-SPEC-000365
  @verifies PPL-SPEC-000369
  @verifies PPL-SPEC-000370
  @verifies PPL-SPEC-000371
  @verifies PPL-SPEC-000372
  @verifies PPL-SPEC-000373
  @verifies PPL-SPEC-000374
  @verifies PPL-SPEC-000375
*/
template <typename Row>
Matrix<Row>
matrix_from(const Array& values) {
  Matrix<Row> result(values.rows.size(), values.columns);
  for (dimension_type i = 0; i != values.rows.size(); ++i) {
    for (dimension_type j = 0; j != values.columns; ++j) {
      if (values.rows[i][j] != 0) {
        result[i].insert(j, Coefficient(values.rows[i][j]));
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000369
  @verifies PPL-SPEC-000374
*/
template <typename Row>
bool
matches(const Matrix<Row>& matrix, const Array& values) {
  if (!matrix.OK() || matrix.num_rows() != values.rows.size() ||
      matrix.num_columns() != values.columns) {
    return false;
  }
  for (dimension_type i = 0; i != matrix.num_rows(); ++i) {
    if (!matrix[i].OK() || matrix[i].size() != values.columns) {
      return false;
    }
    for (dimension_type j = 0; j != values.columns; ++j) {
      if (matrix[i].get(j) != values.rows[i][j]) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000361
  @verifies PPL-SPEC-000362
  @verifies PPL-SPEC-000363
*/
template <typename Row>
bool
construction_and_copy_vectors() {
  for (dimension_type rows = 0; rows != 5; ++rows) {
    for (dimension_type columns = 0; columns != 5; ++columns) {
      Matrix<Row> zero(rows, columns);
      if (!matches(zero, Array(rows, columns)) ||
          zero.has_no_rows() != (rows == 0)) {
        return false;
      }
      Array values = literal_array(rows, columns);
      Matrix<Row> source = matrix_from<Row>(values);
      Matrix<Row> copied(source), assigned;
      if (&(assigned = source) != &assigned || !matches(assigned, values) ||
          !(copied == source) || copied != assigned) {
        return false;
      }
      assigned = assigned;
      if (rows && columns) {
        if (&source[0] == &copied[0]) {
          return false;
        }
        source[0][0] = 7;
        if (!matches(copied, values) || !matches(assigned, values)) {
          return false;
        }
      }
      Matrix<Row> moved(std::move(copied));
      if (!matches(moved, values)) {
        return false;
      }
      copied.clear();
      copied = assigned;
      Matrix<Row> move_assigned;
      move_assigned = std::move(copied);
      copied.clear();
      if (!matches(move_assigned, values) || !matches(copied, Array(0, 0))) {
        return false;
      }
      Matrix<Row> other(1, 2);
      moved.m_swap(other);
      if (!matches(moved, Array(1, 2)) || !matches(other, values)) {
        return false;
      }
      swap(moved, other);
      moved.m_swap(moved);
      if (!matches(moved, values)) {
        return false;
      }
    }
  }
  Matrix<Row> defaulted;
  for (dimension_type n = 0; n != 5; ++n) {
    Matrix<Row> square(n);
    if (!matches(square, Array(n, n))) {
      return false;
    }
  }
  return matches(defaulted, Array(0, 0));
}

/*! Checks matrix shape and owner lifetimes.
    @verifies PPL-SPEC-000361 Checks rectangular values and both zero extents.
    @verifies PPL-SPEC-000362 Checks default/square/rectangular zero
   construction.
    @verifies PPL-SPEC-000363 Checks independent copies, assignment, moves and
   swaps.
*/
bool
construction_copies_and_lifetimes() {
  return construction_and_copy_vectors<Dense_Row>() &&
         construction_and_copy_vectors<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000364
  @verifies PPL-SPEC-000365
*/
template <typename Row>
bool
resize_and_reservation_vectors() {
  const Array original = literal_array(3, 4);
  for (dimension_type rows = 0; rows != 6; ++rows) {
    for (dimension_type columns = 0; columns != 6; ++columns) {
      Matrix<Row> matrix = matrix_from<Row>(original);
      const dimension_type old_capacity = matrix.capacity();
      matrix.reserve_rows(old_capacity);
      if (matrix.capacity() != old_capacity || !matches(matrix, original)) {
        return false;
      }
      matrix.reserve_rows(old_capacity + 3);
      if (matrix.capacity() < old_capacity + 3 ||
          !matches(matrix, original)) {
        return false;
      }
      Array expected = original;
      matrix.resize(rows, columns);
      expected.resize(rows, columns);
      if (!matches(matrix, expected)) {
        return false;
      }
      matrix.resize(6, 7);
      expected.resize(6, 7);
      if (!matches(matrix, expected)) {
        return false;
      }
      matrix.resize(2);
      expected.resize(2, 2);
      if (!matches(matrix, expected)) {
        return false;
      }
      matrix.clear();
      if (!matches(matrix, Array(0, 0))) {
        return false;
      }
    }
  }
  return Matrix<Row>::max_num_rows() == std::vector<Row>().max_size() &&
         Matrix<Row>::max_num_columns() == Row::max_size();
}

/*! Checks resizing against independent rectangular slicing and extension.
    @verifies PPL-SPEC-000364 Checks logical dimensions and reservation
   semantics.
    @verifies PPL-SPEC-000365 Checks preserved rectangle and zero regrowth.
*/
bool
resize_capacity_and_common_rectangles() {
  return resize_and_reservation_vectors<Dense_Row>() &&
         resize_and_reservation_vectors<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000366
  @verifies PPL-SPEC-000367
  @verifies PPL-SPEC-000368
*/
template <typename Row>
bool
append_vectors() {
  for (dimension_type columns :
       {dimension_type(0), dimension_type(1), dimension_type(4)}) {
    Matrix<Row> matrix(0, columns);
    Array expected(0, columns);
    matrix.add_zero_rows(2);
    expected.resize(2, columns);
    matrix.add_zero_columns(2);
    expected.resize(2, columns + 2);
    matrix.add_zero_rows_and_columns(1, 1);
    expected.resize(3, columns + 3);
    if (!matches(matrix, expected)) {
      return false;
    }
    for (dimension_type j = 0; j != matrix.num_columns(); ++j) {
      matrix[0][j] = expected.rows[0][j] = static_cast<long>(j % 5) - 2;
    }
    while (matrix.num_rows() < matrix.capacity()) {
      matrix.add_zero_rows(1);
      expected.resize(expected.rows.size() + 1, expected.columns);
    }
    const std::vector<long> first = expected.rows[0];
    matrix.add_row(matrix[0]);
    expected.rows.push_back(first);
    if (!matches(matrix, expected)) {
      return false;
    }
    matrix[matrix.num_rows() - 1][0] = 7;
    expected.rows.back()[0] = 7;
    if (!matches(matrix, expected) || matrix[0].get(0) != first[0]) {
      return false;
    }
    matrix.reserve_rows(matrix.num_rows() + 3);
    Row donor(matrix.num_columns(), matrix.num_columns() + 4);
    std::vector<long> donated(matrix.num_columns());
    for (dimension_type j = 0; j != donor.size(); ++j) {
      if (j % 2 == 0) {
        donor.insert(j,
                     Coefficient(donated[j] = static_cast<long>(j % 5) + 1));
      }
    }
    matrix.add_recycled_row(donor);
    expected.rows.push_back(donated);
    if (!matches(matrix, expected) || donor.size() != matrix.num_columns() ||
        !donor.OK()) {
      return false;
    }
    for (dimension_type j = 0; j != donor.size(); ++j) {
      if (donor.get(j) != 0) {
        return false;
      }
    }
    donor.insert(0, Coefficient(-7));
    if (!matches(matrix, expected)) {
      return false;
    }
  }
  Matrix<Row> zero_width(2, 0);
  Row empty_row;
  zero_width.add_row(empty_row);
  zero_width.add_recycled_row(empty_row);
  return matches(zero_width, Array(4, 0)) && empty_row.size() == 0;
}

/*! Checks copied and recycled append sources.
    @verifies PPL-SPEC-000366 Checks appended zero blocks with independent
   dimensions.
    @verifies PPL-SPEC-000367 Checks target-owned input capture before row
   growth.
    @verifies PPL-SPEC-000368 Checks matching independent donor transfer and
   zero source.
*/
bool
zero_blocks_copied_rows_and_recycled_rows() {
  return append_vectors<Dense_Row>() && append_vectors<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000369
*/
template <typename Row>
bool
row_removal_vectors() {
  for (dimension_type columns : {dimension_type(0), dimension_type(4)}) {
    const Array input = literal_array(5, columns);
    for (dimension_type first = 0; first <= input.rows.size(); ++first) {
      for (dimension_type last = first; last <= input.rows.size(); ++last) {
        Matrix<Row> matrix = matrix_from<Row>(input);
        Array expected = input;
        matrix.remove_rows(matrix.begin() + first, matrix.begin() + last);
        expected.rows.erase(expected.rows.begin() + first,
                            expected.rows.begin() + last);
        if (!matches(matrix, expected)) {
          return false;
        }
        matrix.add_zero_rows(1);
        expected.resize(expected.rows.size() + 1, columns);
        if (!matches(matrix, expected)) {
          return false;
        }
      }
    }
    for (dimension_type n = 0; n <= input.rows.size(); ++n) {
      Matrix<Row> matrix = matrix_from<Row>(input);
      Array expected = input;
      matrix.remove_trailing_rows(n);
      expected.resize(input.rows.size() - n, columns);
      if (!matches(matrix, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks every row-removal interval and surviving row order.
    @verifies PPL-SPEC-000369 Checks half-open and trailing removal including
   all rows.
*/
bool
row_removal_matches_sequence_erasure() {
  return row_removal_vectors<Dense_Row>() &&
         row_removal_vectors<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000370
  @verifies PPL-SPEC-000371
*/
template <typename Row>
bool
column_vectors() {
  for (dimension_type rows : {dimension_type(0), dimension_type(3)}) {
    const Array input = literal_array(rows, 5);
    for (dimension_type at = 0; at <= input.columns; ++at) {
      for (dimension_type n = 0; n != 4; ++n) {
        Matrix<Row> matrix = matrix_from<Row>(input);
        Array expected = input;
        matrix.add_zero_columns(n, at);
        expected.columns += n;
        for (auto& row : expected.rows) {
          row.insert(row.begin() + at, n, 0);
        }
        if (!matches(matrix, expected)) {
          return false;
        }
        for (dimension_type removed = 0; removed != expected.columns;
             ++removed) {
          Matrix<Row> copy(matrix);
          Array after = expected;
          copy.remove_column(removed);
          --after.columns;
          for (auto& row : after.rows) {
            row.erase(row.begin() + removed);
          }
          if (!matches(copy, after)) {
            return false;
          }
        }
      }
    }
    for (dimension_type n = 0; n <= input.columns; ++n) {
      Matrix<Row> matrix = matrix_from<Row>(input);
      Array expected = input;
      matrix.remove_trailing_columns(n);
      expected.resize(rows, input.columns - n);
      if (!matches(matrix, expected)) {
        return false;
      }
    }
    for (dimension_type i = 0; i != input.columns; ++i) {
      for (dimension_type j = 0; j != input.columns; ++j) {
        Matrix<Row> matrix = matrix_from<Row>(input);
        Array expected = input;
        matrix.swap_columns(i, j);
        for (auto& row : expected.rows) {
          std::swap(row[i], row[j]);
        }
        if (!matches(matrix, expected)) {
          return false;
        }
      }
    }
    const Array wide = literal_array(rows, 7);
    Matrix<Row> matrix = matrix_from<Row>(wide);
    Array expected = wide;
    const std::vector<dimension_type> cycles = {1, 3, 5, 0, 2, 4, 0};
    matrix.permute_columns(cycles);
    for (dimension_type i = 0; i < rows; ++i) {
      expected.rows[i][3] = wide.rows[i][1];
      expected.rows[i][5] = wide.rows[i][3];
      expected.rows[i][1] = wide.rows[i][5];
      expected.rows[i][4] = wide.rows[i][2];
      expected.rows[i][2] = wide.rows[i][4];
    }
    if (!matches(matrix, expected)) {
      return false;
    }
  }
  Matrix<Row> no_columns(3, 0);
  no_columns.add_zero_columns(2, 0);
  return matches(no_columns, Array(3, 2));
}

/*! Checks coefficient association under every column edit.
    @verifies PPL-SPEC-000370 Checks inserted/deleted/trailing columns against
   arrays.
    @verifies PPL-SPEC-000371 Checks cycle orientation, fixed column zero and
   swaps.
*/
bool
column_edits_and_encoded_permutations() {
  return column_vectors<Dense_Row>() && column_vectors<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000372
  @verifies PPL-SPEC-000375
*/
template <typename Row>
bool
borrowed_rows_and_memory() {
  const Array values = literal_array(4, 3);
  Matrix<Row> matrix = matrix_from<Row>(values);
  const Matrix<Row>& view = matrix;
  if (std::distance(view.begin(), view.end()) != 4 ||
      &*matrix.begin() != &matrix[0] || &*view.begin() != &view[0]) {
    return false;
  }
  auto i = matrix.begin();
  auto old = i++;
  if (&*old != &matrix[0] || &*i != &matrix[1] || &++i != &i ||
      &*i != &matrix[2]) {
    return false;
  }
  dimension_type row_index = matrix.num_rows();
  for (auto r = std::make_reverse_iterator(view.end());
       r != std::make_reverse_iterator(view.begin()); ++r) {
    --row_index;
    for (dimension_type j = 0; j < view.num_columns(); ++j) {
      if (r->get(j) != values.rows[row_index][j]) {
        return false;
      }
    }
  }
  matrix.reserve_rows(matrix.capacity() + 3);
  memory_size_type external = matrix.capacity() * sizeof(Row);
  for (const Row& row : view) {
    external += row.external_memory_in_bytes();
  }
  if (matrix.external_memory_in_bytes() != external ||
      matrix.total_memory_in_bytes() != sizeof(matrix) + external) {
    return false;
  }
  matrix[0].resize(1);
  if (matrix.OK()) {
    return false;
  }
  matrix[0].resize(3);
  if (!matrix.OK()) {
    return false;
  }
  Matrix<Row> no_rows(0, 7);
  return no_rows.OK() && no_rows.has_no_rows();
}

/*! Checks borrowed row iterators, rectangularity and accounting.
    @verifies PPL-SPEC-000372 Checks index, address and forward/reverse row
   positions.
    @verifies PPL-SPEC-000375 Checks common-width inspection and two-level
   storage sums.
*/
bool
row_views_invariants_and_memory() {
  return borrowed_rows_and_memory<Dense_Row>() &&
         borrowed_rows_and_memory<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000373
  @verifies PPL-SPEC-000374
*/
template <typename Row>
bool
ascii_and_equality_vectors() {
  for (dimension_type rows = 0; rows != 4; ++rows) {
    for (dimension_type columns = 0; columns != 4; ++columns) {
      const Array values = literal_array(rows, columns);
      Matrix<Row> matrix = matrix_from<Row>(values);
      Matrix<Row> reserved(matrix);
      reserved.reserve_rows(reserved.capacity() + 3);
      if (!(matrix == reserved) || matrix != reserved) {
        return false;
      }
      std::ostringstream output;
      matrix.ascii_dump(output);
      const std::string header =
        std::to_string(rows) + " x " + std::to_string(columns) + "\n";
      if (output.str().substr(0, header.size()) != header) {
        return false;
      }
      Matrix<Row> restored(4, 5);
      std::istringstream input(output.str() + "tail");
      if (!restored.ascii_load(input) || !matches(restored, values) ||
          restored != matrix) {
        return false;
      }
      std::string tail;
      if (!(input >> tail) || tail != "tail") {
        return false;
      }
      Matrix<Row> extra_rows(rows + 1, columns),
        extra_columns(rows, columns + 1);
      if (extra_rows == matrix || extra_columns == matrix) {
        return false;
      }
    }
  }
  for (const char* malformed :
       {"", "1 wrong 2", "1 x", "1 x 2\nwrong 2", "1 x 2\nsize"}) {
    Matrix<Row> matrix;
    std::istringstream input(malformed);
    if (matrix.ascii_load(input)) {
      return false;
    }
    matrix.clear();
    Matrix<Row> valid(1, 2);
    std::ostringstream output;
    valid.ascii_dump(output);
    std::istringstream retry(output.str());
    if (!matrix.ascii_load(retry) || !matches(matrix, Array(1, 2))) {
      return false;
    }
  }
  return true;
}

/*! Checks same-storage matrix equality and compatible ASCII reload.
    @verifies PPL-SPEC-000373 Checks both shape dimensions and coefficient
   equality.
    @verifies PPL-SPEC-000374 Checks complete row-ordered export, ordinary
   rejection and retry.
*/
bool
equality_ascii_replacement_and_retry() {
  return ascii_and_equality_vectors<Dense_Row>() &&
         ascii_and_equality_vectors<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000361
  @verifies PPL-SPEC-000363
  @verifies PPL-SPEC-000364
*/
template <typename Row>
bool
backing_allocation_failures() {
  const Array original = literal_array(2, 3);
  Matrix<Row> source = matrix_from<Row>(original);
  const long before = Test_Allocation::observed_outstanding();
  for (unsigned operation = 0; operation != 3; ++operation) {
    bool caught = false;
    Test_Allocation::countdown = 0;
    try {
      if (operation == 0) {
        Matrix<Row> incomplete(3, 4);
      } else if (operation == 1) {
        Matrix<Row> incomplete(source);
      } else {
        source.reserve_rows(source.capacity() + 3);
      }
    } catch (const std::bad_alloc&) {
      caught = true;
    } catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
    const long consumed = Test_Allocation::observed_countdown();
    Test_Allocation::countdown = -1;
    if (!caught || consumed != -1 ||
        Test_Allocation::observed_outstanding() != before ||
        !matches(source, original)) {
      return false;
    }
  }
  return true;
}

/*! Checks recoverable failure of the first executable-owned row-vector
   allocation.
    @verifies PPL-SPEC-000361 Checks incomplete-owner cleanup and surviving
   source state.
    @verifies PPL-SPEC-000363 Checks copy-construction allocation failure
   preserves its source.
    @verifies PPL-SPEC-000364 Checks failed row reservation preserves shape
   and entries.
*/
bool
backing_allocation_failure_preserves_source() {
  return backing_allocation_failures<Dense_Row>() &&
         backing_allocation_failures<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000374
*/
template <typename Row>
bool
matrix_reload_width_type() {
  std::vector<std::string> invalid;
  std::vector<std::string> valid;
  if constexpr (std::is_same_v<Row, Dense_Row>) {
    invalid = {"1 x 2 size 1 7",
               "1 x 2 size 3 7 0 0",
               "2 x 2 size 2 7 0 size 1 -3",
               "2 x 2 size 2 7 0 size 3 0 -3 0",
               "1 x 0 size 1 7",
               "1 x 2 size 2 7"};
    valid = {"0 x 2 trailing", "2 x 0 size 0 size 0 trailing",
             "2 x 2 size 2 7 0 size 2 0 -3 trailing"};
  } else {
    invalid = {"1 x 2 size 1 elements 1 [ 0 ]= 7",
               "1 x 2 size 3 elements 1 [ 0 ]= 7",
               "2 x 2 size 2 elements 1 [ 0 ]= 7 size 1 elements 1 [ 0 ]= -3",
               "2 x 2 size 2 elements 1 [ 0 ]= 7 size 3 elements 1 [ 1 ]= -3",
               "1 x 0 size 1 elements 1 [ 0 ]= 7",
               "1 x 2 size 2 elements 1 [ 1 ]="};
    valid = {"0 x 2 trailing",
             "2 x 0 size 0 elements 0 size 0 elements 0 trailing",
             "2 x 2 size 2 elements 1 [ 0 ]= 7 size 2 elements 1 [ 1 ]= -3 "
             "trailing"};
  }
  for (const std::string& record : invalid) {
    Matrix<Row> target(2, 3);
    std::istringstream input(record);
    if (target.ascii_load(input)) {
      return false;
    }
  }
  Matrix<Row> bounded_target(1, 1);
  std::istringstream beyond_parent_width("1 x 2 body");
  std::string body;
  if (bounded_target.ascii_load(beyond_parent_width, 1, 1)
      || !(beyond_parent_width >> body) || body != "body") {
    return false;
  }
  for (unsigned i = 0; i != valid.size(); ++i) {
    Matrix<Row> target(3, 1);
    std::istringstream input(valid[i]);
    Array expected(i == 0 ? 0 : 2, i == 1 ? 0 : 2);
    if (i == 2) {
      expected.rows[0][0] = 7;
      expected.rows[1][1] = -3;
    }
    std::string trailing;
    if (!target.ascii_load(input) || !matches(target, expected) ||
        !(input >> trailing) || trailing != "trailing") {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000374 Checks each row width agrees with the header,
    including later mismatches, zero extents and child-load failure. */
bool
matrix_reload_rejects_inconsistent_widths() {
  return matrix_reload_width_type<Dense_Row>() &&
         matrix_reload_width_type<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000367
*/
template <typename Row>
bool
copy_append_allocation_failure_vectors() {
  for (dimension_type width : {0U, 1U, 17U}) {
    for (bool spare : {false, true}) {
      for (bool borrowed : {false, true}) {
        bool succeeded = false;
        for (long budget = 0; budget != 32 && !succeeded; ++budget) {
          Matrix<Row> target(1, width);
          if (spare) {
            target.reserve_rows(target.capacity() + 2);
          } else {
            target.add_zero_rows(target.capacity() - target.num_rows());
          }
          if (width != 0) {
            target[0][width - 1] = 7;
          }
          const Matrix<Row> before(target);
          Row external(target[0]);
          const Row& source = borrowed ? target[0] : external;
          const long outstanding = Test_Allocation::observed_outstanding();
          bool caught = false;
          Test_Allocation::countdown = budget;
          try {
            target.add_row(source);
            succeeded = true;
          } catch (const std::bad_alloc&) {
            caught = true;
          } catch (...) {
            Test_Allocation::countdown = -1;
            throw;
          }
          Test_Allocation::countdown = -1;
          if (!target.OK() || external != before[0]) {
            return false;
          }
          if (caught) {
            if (target != before ||
                Test_Allocation::observed_outstanding() != outstanding) {
              return false;
            }
          } else {
            if (target.num_rows() != before.num_rows() + 1 ||
                target.num_columns() != width ||
                target[target.num_rows() - 1] != before[0]) {
              return false;
            }
            for (dimension_type i = 0; i != before.num_rows(); ++i) {
              if (target[i] != before[i]) {
                return false;
              }
            }
          }
        }
        if (!succeeded) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000367 Checks copy append preserves source and matrix
    values through each intercepted allocation failure, with external/borrowed
    rows, spare/full capacity and zero/nonzero widths. */
bool
copy_append_allocation_failures_preserve_values() {
  return copy_append_allocation_failure_vectors<Dense_Row>() &&
         copy_append_allocation_failure_vectors<Sparse_Row>();
}

} // namespace

BEGIN_MAIN
DO_TEST(copy_append_allocation_failures_preserve_values);
DO_TEST(construction_copies_and_lifetimes);
DO_TEST(resize_capacity_and_common_rectangles);
DO_TEST(zero_blocks_copied_rows_and_recycled_rows);
DO_TEST(row_removal_matches_sequence_erasure);
DO_TEST(column_edits_and_encoded_permutations);
DO_TEST(row_views_invariants_and_memory);
DO_TEST(equality_ascii_replacement_and_retry);
DO_TEST(backing_allocation_failure_preserves_source);
DO_TEST(matrix_reload_rejects_inconsistent_widths);
END_MAIN
