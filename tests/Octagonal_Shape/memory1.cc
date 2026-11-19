/* Test octagonal closure allocation failures and matrix row iterators.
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
#include "OR_Matrix_defs.hh"
#include <iterator>
#include <type_traits>

namespace {

/*!
  \brief Check failed strong closure allocations preserve the octagon for
  retry.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001146
*/
bool
failed_strong_closure_allocations_preserve_the_octagon_for_retry() {
  const Variable x(0);
  const Variable y(1);
  for (unsigned reduced = 0; reduced != 2; ++reduced) {
    for (long n = 0; n != 2; ++n) {
      TOctagonal_Shape shape(2);
      shape.add_constraint(x == 1);
      shape.add_constraint(y >= 0);
      if (reduced)
        (void) shape.minimized_constraints();
      const TOctagonal_Shape original(shape);
      bool caught = false;
      // Both a fresh shape and a reduced shape need closure.  The first
      // two allocations acquire its temporary vectors; neither failure
      // may leave zeros on the stored matrix diagonal.
      Test_Allocation::countdown = n;
      try {
        (void) shape.is_empty();
      }
      catch (const std::bad_alloc&) {
        caught = true;
      }
      Test_Allocation::countdown = -1;
      if (!caught || !shape.OK() || !original.OK())
        return false;
      // Retrying closure must succeed and preserve the represented set.
      if (shape.is_empty() || shape != original || !shape.OK())
        return false;
    }
  }
  return true;
}


/* @verifies PPL-SPEC-000778
   @verifies PPL-SPEC-000779
   @verifies PPL-SPEC-000780
   @verifies PPL-SPEC-000781
   @verifies PPL-SPEC-000782
   @verifies PPL-SPEC-000783 */
typedef Checked_Number<int, Extended_Number_Policy> Iterator_Number;
/* @verifies PPL-SPEC-000778
   @verifies PPL-SPEC-000779
   @verifies PPL-SPEC-000780
   @verifies PPL-SPEC-000781
   @verifies PPL-SPEC-000782
   @verifies PPL-SPEC-000783 */
typedef OR_Matrix<Iterator_Number> Iterator_Matrix;

static_assert(std::is_same<
                std::iterator_traits<Iterator_Matrix::row_iterator>
                  ::iterator_category,
                std::random_access_iterator_tag>::value,
              "OR matrix rows advertise random access");

/* @verifies PPL-SPEC-000778
   @verifies PPL-SPEC-000779
   @verifies PPL-SPEC-000780
   @verifies PPL-SPEC-000781
   @verifies PPL-SPEC-000782
   @verifies PPL-SPEC-000783 */
void
fill_literal_matrix(Iterator_Matrix& matrix) {
  for (dimension_type row = 0; row < matrix.num_rows(); ++row) {
    const dimension_type width = row + 2 - row % 2;
    for (dimension_type column = 0; column < width; ++column) {
      // For the tested dimensions 1..3, all markers are integers 1..506.
      const int marker = static_cast<int>(100*row + column + 1);
      matrix[row][column] = Iterator_Number(marker, ROUND_NOT_NEEDED);
    }
  }
}

/* @verifies PPL-SPEC-000778
   @verifies PPL-SPEC-000779
   @verifies PPL-SPEC-000780
   @verifies PPL-SPEC-000781
   @verifies PPL-SPEC-000782
   @verifies PPL-SPEC-000783 */
template <typename Iterator>
bool
has_literal_matrix_row(const Iterator_Matrix& matrix,
                       const Iterator& iterator, dimension_type row) {
  const dimension_type width = row + 2 - row % 2;
  if (iterator.index() != row || iterator.row_size() != width)
    return false;
  for (dimension_type column = 0; column < width; ++column) {
    const int marker = static_cast<int>(100*row + column + 1);
    // The direct row and the iterator must both equal the independent marker.
    if (matrix[row][column].raw_value() != marker
        || (*iterator)[column].raw_value() != marker)
      return false;
  }
  return true;
}

/*!
  \brief Check constructed mutable end predecessor.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000780
  @verifies PPL-SPEC-000782
*/
bool
constructed_mutable_end_predecessor() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    Iterator_Matrix::row_iterator iterator = matrix.row_end();
    if (iterator.index() != 2*dimensions)
      return false;
    nout << "mutable constructed end: before decrement" << std::endl;
    --iterator;
    if (!has_literal_matrix_row(matrix, iterator, 2*dimensions - 1))
      return false;
  }
  return true;
}

/*!
  \brief Check constructed const end and mutable conversion.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000780
  @verifies PPL-SPEC-000782
*/
bool
constructed_const_end_and_mutable_conversion() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    const Iterator_Matrix& constant = matrix;
    Iterator_Matrix::const_row_iterator direct = constant.row_end();
    nout << "const constructed end: before decrement" << std::endl;
    --direct;
    if (!has_literal_matrix_row(constant, direct, 2*dimensions - 1))
      return false;
    Iterator_Matrix::row_iterator mutable_end = matrix.row_end();
    Iterator_Matrix::const_row_iterator converted(mutable_end);
    // Both iterator views borrow the same live, unchanged matrix.
    --converted;
    if (!has_literal_matrix_row(constant, converted, 2*dimensions - 1))
      return false;
    converted = mutable_end;
    std::advance(converted, -1L);
    if (!has_literal_matrix_row(constant, converted, 2*dimensions - 1))
      return false;
  }
  return true;
}

/*!
  \brief Check constructed end minus valid offsets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
*/
bool
constructed_end_minus_valid_offsets() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    const Iterator_Matrix& constant = matrix;
    const dimension_type rows = 2*dimensions;
    const Iterator_Matrix::row_iterator mutable_end = matrix.row_end();
    const Iterator_Matrix::const_row_iterator const_end = constant.row_end();
    if (mutable_end - matrix.row_begin() != static_cast<long>(rows)
        || const_end - constant.row_begin() != static_cast<long>(rows))
      return false;
    for (dimension_type offset = 1; offset <= rows; ++offset) {
      const long distance = static_cast<long>(offset);
      const Iterator_Matrix::row_iterator mutable_row = mutable_end - distance;
      const Iterator_Matrix::const_row_iterator const_row = const_end - distance;
      if (!has_literal_matrix_row(matrix, mutable_row, rows - offset)
          || !has_literal_matrix_row(constant, const_row, rows - offset))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check forward reached end bidirectional history.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
*/
bool
forward_reached_end_bidirectional_history() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    const dimension_type rows = 2*dimensions;
    Iterator_Matrix::row_iterator iterator = matrix.row_begin();
    for (dimension_type row = 0; row < rows; ++row) {
      if (!has_literal_matrix_row(matrix, iterator, row))
        return false;
      ++iterator;
    }
    if (iterator != matrix.row_end())
      return false;
    // This end was reached through valid forward increments, separating
    // reverse step arithmetic from construction of the end sentinel.
    for (dimension_type row = rows; row != 0; ) {
      --row;
      --iterator;
      if (!has_literal_matrix_row(matrix, iterator, row))
        return false;
    }
    if (iterator != matrix.row_begin())
      return false;
  }
  return true;
}

/* @verifies PPL-SPEC-000777
   @verifies PPL-SPEC-000779 */
const dimension_type literal_row_widths[] = {2, 2, 4, 4, 6, 6};

/* @verifies PPL-SPEC-000777
   @verifies PPL-SPEC-000779 */
template <typename Row>
bool
has_expected_live_row(const Row& row, dimension_type row_number) {
  for (dimension_type column = 0;
       column != literal_row_widths[row_number]; ++column) {
    const int marker = static_cast<int>(100*row_number + column + 1);
    if (row[column].raw_value() != marker)
      return false;
  }
  return true;
}

/*!
  \brief Check mutable row subscripts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000777
  @verifies PPL-SPEC-000779
*/
bool
mutable_row_subscripts() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    const dimension_type rows = 2*dimensions;
    for (dimension_type origin = 0; origin <= rows; ++origin) {
      Iterator_Matrix::row_iterator iterator = matrix.row_begin() + origin;
      for (dimension_type target = 0; target != rows; ++target) {
        const long displacement = static_cast<long>(target)
                                  - static_cast<long>(origin);
        // Indexing may start at end when the displacement reaches a live row.
        if (!has_expected_live_row(iterator[displacement], target)
            || iterator.index() != origin)
          return false;
      }
    }
    Iterator_Matrix::row_iterator iterator = matrix.row_begin();
    const auto& saved = iterator[0L];
    ++iterator;
    // Binding the row proxy to a const reference must keep the proxy alive;
    // the row still borrows the unchanged matrix, independently of iterator.
    if (!has_expected_live_row(saved, 0))
      return false;
    const auto first = matrix.row_begin()[0L];
    first[0] = Iterator_Number(777, ROUND_NOT_NEEDED);
    if (matrix[0][0].raw_value() != 777)
      return false;
  }
  return true;
}

/*!
  \brief Check const row subscripts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000777
  @verifies PPL-SPEC-000779
*/
bool
const_row_subscripts() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    const Iterator_Matrix& constant = matrix;
    const dimension_type rows = 2*dimensions;
    for (dimension_type origin = 0; origin <= rows; ++origin) {
      Iterator_Matrix::const_row_iterator iterator = constant.row_begin()
                                                    + origin;
      for (dimension_type target = 0; target != rows; ++target) {
        const long displacement = static_cast<long>(target)
                                  - static_cast<long>(origin);
        if (!has_expected_live_row(iterator[displacement], target)
            || iterator.index() != origin)
          return false;
      }
    }
    Iterator_Matrix::const_row_iterator iterator = constant.row_end();
    const auto& saved = iterator[-1L];
    --iterator;
    --iterator;
    if (!has_expected_live_row(saved, rows - 1))
      return false;
  }
  return true;
}

/*!
  \brief Check signed offsets preserve full live rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000783
*/
bool
signed_offsets_preserve_full_live_rows() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    const Iterator_Matrix& constant = matrix;
    const dimension_type rows = 2*dimensions;
    for (dimension_type origin = 0; origin <= rows; ++origin) {
      for (dimension_type target = 0; target != rows; ++target) {
        const long displacement = static_cast<long>(target)
                                  - static_cast<long>(origin);
        Iterator_Matrix::row_iterator iterator = matrix.row_begin() + origin;
        Iterator_Matrix::const_row_iterator const_iterator
          = constant.row_begin() + origin;
        iterator += displacement;
        std::advance(const_iterator, displacement);
        // Inspect every live column, including columns appearing when the
        // target row crosses from one width pair to the next.
        if (iterator.index() != target || const_iterator.index() != target
            || !has_expected_live_row(*iterator, target)
            || !has_expected_live_row(*const_iterator, target))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check unsigned offsets preserve full live rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000783
*/
bool
unsigned_offsets_preserve_full_live_rows() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    const Iterator_Matrix& constant = matrix;
    const dimension_type rows = 2*dimensions;
    for (dimension_type origin = 0; origin != rows; ++origin) {
      for (dimension_type target = origin; target != rows; ++target) {
        const dimension_type displacement = target - origin;
        Iterator_Matrix::row_iterator iterator = matrix.row_begin() + origin;
        Iterator_Matrix::const_row_iterator const_iterator
          = constant.row_begin() + origin;
        iterator += displacement;
        const_iterator += displacement;
        if (iterator.index() != target || const_iterator.index() != target
            || !has_expected_live_row(*iterator, target)
            || !has_expected_live_row(*const_iterator, target))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check mutable cached views and independent copies.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000781
*/
bool
mutable_cached_views_and_independent_copies() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    Iterator_Matrix::row_reference_type saved;
    {
      Iterator_Matrix::row_iterator iterator = matrix.row_begin();
      {
        const auto& borrowed = *iterator;
        const auto* pointer = iterator.operator->();
        if (&borrowed != pointer || !has_expected_live_row(borrowed, 0)
            || !has_expected_live_row(*pointer, 0))
          return false;
        saved = borrowed;
      }
      // Only the copied view is used after changing the cursor.
      ++iterator;
      if (!has_expected_live_row(*iterator, 1)
          || !has_expected_live_row(saved, 0))
        return false;
    }
    // The producing cursor has died, but the matrix storage is still live.
    if (!has_expected_live_row(saved, 0))
      return false;
    saved[0] = Iterator_Number(777, ROUND_NOT_NEEDED);
    if (matrix[0][0].raw_value() != 777)
      return false;
  }
  return true;
}

/*!
  \brief Check const cached views and independent copies.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000781
*/
bool
const_cached_views_and_independent_copies() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    const Iterator_Matrix& constant = matrix;
    Iterator_Matrix::const_row_reference_type saved;
    {
      Iterator_Matrix::const_row_iterator iterator = constant.row_end();
      --iterator;
      {
        const auto& borrowed = *iterator;
        const auto* pointer = iterator.operator->();
        if (&borrowed != pointer
            || !has_expected_live_row(borrowed, matrix.num_rows() - 1)
            || !has_expected_live_row(*pointer, matrix.num_rows() - 1))
          return false;
        saved = borrowed;
      }
      iterator = constant.row_begin();
      if (!has_expected_live_row(*iterator, 0)
          || !has_expected_live_row(saved, matrix.num_rows() - 1))
        return false;
    }
    if (!has_expected_live_row(saved, matrix.num_rows() - 1))
      return false;
    // A const view still borrows coefficients rather than copying them.
    matrix[matrix.num_rows() - 1][0] = Iterator_Number(888, ROUND_NOT_NEEDED);
    if (saved[0].raw_value() != 888)
      return false;
  }
  return true;
}

/*!
  \brief Check value views from temporary cursors.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000781
*/
bool
value_views_from_temporary_cursors() {
  for (dimension_type dimensions : {1U, 2U, 3U}) {
    Iterator_Matrix matrix(dimensions);
    fill_literal_matrix(matrix);
    const Iterator_Matrix& constant = matrix;
    const dimension_type last = matrix.num_rows() - 1;
    // Each view is copied before its temporary cursor is destroyed.
    const auto mutable_last = *(matrix.row_begin() + last);
    const auto const_last = *(constant.row_end() - 1L);
    Iterator_Matrix::row_iterator iterator = matrix.row_begin();
    const auto first = *iterator++;
    if (!has_expected_live_row(mutable_last, last)
        || !has_expected_live_row(const_last, last)
        || !has_expected_live_row(first, 0)
        || !has_expected_live_row(*iterator, 1))
      return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(failed_strong_closure_allocations_preserve_the_octagon_for_retry);
  DO_TEST(constructed_mutable_end_predecessor);
  DO_TEST(constructed_const_end_and_mutable_conversion);
  DO_TEST(constructed_end_minus_valid_offsets);
  DO_TEST(forward_reached_end_bidirectional_history);
  DO_TEST(mutable_row_subscripts);
  DO_TEST(const_row_subscripts);
  DO_TEST(signed_offsets_preserve_full_live_rows);
  DO_TEST(unsigned_offsets_preserve_full_live_rows);
  DO_TEST(mutable_cached_views_and_independent_copies);
  DO_TEST(const_cached_views_and_independent_copies);
  DO_TEST(value_views_from_temporary_cursors);
END_MAIN
