/* Test supported octagonal row-cursor ordering and clear histories.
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
#include "OR_Matrix_defs.hh"
#include <array>
#include <cstdint>

namespace {

/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000779
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
  @verifies PPL-SPEC-000789
*/
using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000779
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
  @verifies PPL-SPEC-000789
*/
using Matrix = OR_Matrix<Number>;
template <typename Offset>
concept Has_Unsigned_Row_Displacement = requires(Matrix::row_iterator i,
                                                 Offset offset) {
  i.template operator+=<Offset>(offset);
  i.template operator+<Offset>(offset);
};

static_assert(Has_Unsigned_Row_Displacement<unsigned>);
static_assert(Has_Unsigned_Row_Displacement<unsigned long long>);
// bool is admitted by the historical unsigned-offset predicate.
static_assert(Has_Unsigned_Row_Displacement<bool>);
static_assert(!Has_Unsigned_Row_Displacement<int>);
static_assert(!Has_Unsigned_Row_Displacement<double>);
static_assert(!Has_Unsigned_Row_Displacement<void*>);

/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000779
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
*/
using Table = std::array<std::array<int, 6>, 6>;
/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000779
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
*/
const std::array<dimension_type, 6> widths = {{2, 2, 4, 4, 6, 6}};
/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000779
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
*/
const Table initial = {{{{2, -3, 0, 0, 0, 0}},
                        {{5, -7, 0, 0, 0, 0}},
                        {{11, -13, 17, -19, 0, 0}},
                        {{23, -29, 31, -37, 0, 0}},
                        {{41, -43, 47, -53, 59, -61}},
                        {{67, -71, 73, -79, 83, -89}}}};

/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000779
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
*/
void
fill(Matrix& matrix, const Table& expected) {
  for (dimension_type row = 0; row < matrix.num_rows(); ++row) {
    const auto view = matrix[row];
    for (dimension_type column = 0; column < widths[row]; ++column) {
      assign_r(view[column], expected[row][column], ROUND_NOT_NEEDED);
    }
  }
}

/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000779
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
*/
bool
matches(const Matrix& matrix, const Table& expected) {
  if (!matrix.OK() || matrix.space_dimension() != 3 ||
      matrix.num_rows() != 6) {
    return false;
  }
  for (dimension_type row = 0; row < 6; ++row) {
    const auto view = matrix[row];
    for (dimension_type column = 0; column < widths[row]; ++column) {
      if (view[column] != expected[row][column]) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000778
  @verifies PPL-SPEC-000779
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
*/
template <typename Cursor>
bool
matches_cursor(const Cursor& cursor, dimension_type row_number,
               const Table& expected) {
  if (cursor.index() != row_number ||
      cursor.row_size() != widths[row_number]) {
    return false;
  }
  // The cache owner remains alive and unchanged throughout these borrows.
  const auto& borrowed = *cursor;
  const auto* pointer = cursor.operator->();
  if (&borrowed != pointer) {
    return false;
  }
  for (dimension_type column = 0; column < widths[row_number]; ++column) {
    if (borrowed[column] != expected[row_number][column] ||
        &(*pointer)[column] != &borrowed[column]) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000781
  @verifies PPL-SPEC-000783
  @verifies PPL-SPEC-000784
  @verifies PPL-SPEC-000785
*/
template <typename Cursor>
bool
order_laws(const Cursor& begin) {
  for (long i = 0; i <= 6; ++i) {
    const Cursor first = begin + i;
    if (first.index() != static_cast<dimension_type>(i)) {
      return false;
    }
    for (long j = 0; j <= 6; ++j) {
      const Cursor second = begin + j;
      if ((first == second) != (i == j) || (first != second) != (i != j) ||
          (first < second) != (i < j) || (first <= second) != (i <= j) ||
          (first > second) != (i > j) || (first >= second) != (i >= j)) {
        return false;
      }
    }
    // Position six is the same matrix's end and is never dereferenced.
    if (i < 6 &&
        !matches_cursor(first, static_cast<dimension_type>(i), initial)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000781 Checks all row-position orderings and physical
   widths for mutable and const cursors.
    @verifies PPL-SPEC-000783
    @verifies PPL-SPEC-000784
    @verifies PPL-SPEC-000785
*/
bool
mutable_and_const_orders_match_all_live_row_and_endpoint_indices() {
  Matrix matrix(3);
  fill(matrix, initial);
  const Matrix& constant = matrix;
  return order_laws(matrix.row_begin()) && order_laws(constant.row_begin()) &&
         matches(matrix, initial);
}

/*!
  @verifies PPL-SPEC-000782
  @verifies PPL-SPEC-000785
*/
template <typename Cursor>
bool
backward_history(const Cursor& begin, const Cursor& end) {
  Cursor cursor = end;
  for (dimension_type row = 6; row != 0;) {
    const Cursor previous = cursor--;
    --row;
    if (previous.index() != row + 1 ||
        !matches_cursor(cursor, row, initial)) {
      return false;
    }
    // The first returned value is end: inspect only its index. Later returned
    // cursors own independent caches for live rows and may be read safely.
    if (row + 1 < 6 && !matches_cursor(previous, row + 1, initial)) {
      return false;
    }
  }
  return cursor == begin;
}

/*! @verifies PPL-SPEC-000782 Checks backward endpoint traversal and
   independent old postfix row views.
    @verifies PPL-SPEC-000785
*/
bool
postfix_decrement_returns_the_old_cursor_across_every_row_width_pair() {
  Matrix matrix(3);
  fill(matrix, initial);
  const Matrix& constant = matrix;
  return backward_history(matrix.row_begin(), matrix.row_end()) &&
         backward_history(constant.row_begin(), constant.row_end()) &&
         matches(matrix, initial);
}

/*! @verifies PPL-SPEC-000778 Checks actual writable old-row bindings and
   independent cursor caches.
    @verifies PPL-SPEC-000779
    @verifies PPL-SPEC-000781
    @verifies PPL-SPEC-000782
*/
bool
returned_mutable_cursor_writes_its_old_row_without_retargeting_other_caches() {
  Matrix matrix(3);
  fill(matrix, initial);
  const std::array<int, 6> changed_last = {{-97, 101, -103, 107, -109, 113}};
  Table expected(initial);
  expected[5] = changed_last;
  expected[3][0] = -127;
  {
    Matrix::row_iterator cursor = matrix.row_end() - 1L;
    const Matrix::row_iterator previous = cursor--;
    if (!matches_cursor(previous, 5, initial) ||
        !matches_cursor(cursor, 4, initial)) {
      return false;
    }
    {
      const auto& old_row = *previous;
      for (dimension_type column = 0; column < 6; ++column) {
        assign_r(old_row[column], changed_last[column], ROUND_NOT_NEEDED);
      }
    }
    // No reference to cursor's cache survives this change. The previous
    // cursor is a separate owner of its own cached view and remains
    // unchanged.
    --cursor;
    if (!matches_cursor(cursor, 3, initial) ||
        !matches_cursor(previous, 5, expected)) {
      return false;
    }
    {
      const auto& current_row = *cursor;
      assign_r(current_row[0], -127, ROUND_NOT_NEEDED);
    }
    if (!matches_cursor(cursor, 3, expected) ||
        !matches_cursor(previous, 5, expected)) {
      return false;
    }
  }
  return matches(matrix, expected);
}

/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
*/
bool
has_no_rows(const Matrix& matrix) {
  return matrix.OK() && matrix.space_dimension() == 0 &&
         matrix.num_rows() == 0 && matrix.row_begin() == matrix.row_end();
}

/*!
  @verifies PPL-SPEC-000773
  @verifies PPL-SPEC-000785
  @verifies PPL-SPEC-000787
  @verifies PPL-SPEC-000788
*/
bool
new_rows_are_infinite(const Matrix& matrix, dimension_type first_row) {
  for (dimension_type row = first_row; row < matrix.num_rows(); ++row) {
    const auto view = matrix[row];
    for (dimension_type column = 0; column < widths[row]; ++column) {
      if (!is_plus_infinity(view[column])) {
        return false;
      }
    }
  }
  return matrix.OK();
}

/*! @verifies PPL-SPEC-000773 Checks reusable empty ranges, new infinities and
   surviving independent source copies.
    @verifies PPL-SPEC-000785
    @verifies PPL-SPEC-000787
    @verifies PPL-SPEC-000788
*/
bool
clear_and_regrowth_release_old_views_and_preserve_independent_values() {
  Matrix matrix(3);
  fill(matrix, initial);
  const Matrix saved(matrix);
  // No cursor or row proxy from the old matrix remains alive here.
  matrix.clear();
  if (!has_no_rows(matrix) || !matches(saved, initial)) {
    return false;
  }
  matrix.clear();
  if (!has_no_rows(matrix)) {
    return false;
  }
  matrix.grow(2);
  if (matrix.space_dimension() != 2 || matrix.num_rows() != 4 ||
      !new_rows_are_infinite(matrix, 0)) {
    return false;
  }
  fill(matrix, initial);
  matrix.grow(3);
  if (matrix.space_dimension() != 3 || matrix.num_rows() != 6 ||
      !new_rows_are_infinite(matrix, 4)) {
    return false;
  }
  {
    const Matrix& constant = matrix;
    Matrix::const_row_iterator cursor = constant.row_begin();
    for (dimension_type row = 0; row < 4; ++row) {
      if (!matches_cursor(cursor, row, initial)) {
        return false;
      }
      ++cursor;
    }
  }
  fill(matrix, initial);
  if (!matches(matrix, initial) || !matches(saved, initial)) {
    return false;
  }
  matrix.clear();
  return has_no_rows(matrix) && matches(saved, initial);
}

} // namespace

namespace {

// The capacity helper consumes a bounded 32-bit radicand. Verify its floor
// characterization using division, so neither square can overflow.
/*!
  @verifies PPL-SPEC-000800
*/
bool
capacity_root_matches_integer_floor(dimension_type value) {
  const dimension_type root = Parma_Polyhedra_Library::isqrt(value);
  return (root == 0 ? value == 0 : root <= value / root) &&
         root + 1 > value / (root + 1);
}

/*! @verifies PPL-SPEC-000800 Checks independent exact integer-root
 * inequalities across bounded-word neighbors.
 */
bool
capacity_integer_roots_cover_zero_and_every_small_radicand() {
  for (dimension_type value = 0; value != 4096; ++value) {
    if (!capacity_root_matches_integer_floor(value)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000800 Checks independent exact integer-root
 * inequalities across bounded-word neighbors.
 */
bool
capacity_integer_roots_bracket_every_bounded_perfect_square() {
  for (dimension_type root = 1; root <= 65535; ++root) {
    const dimension_type square = root * root;
    if (Parma_Polyhedra_Library::isqrt(square) != root ||
        Parma_Polyhedra_Library::isqrt(square - 1) != root - 1 ||
        !capacity_root_matches_integer_floor(square + 1)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000800 Checks independent exact integer-root
 * inequalities across bounded-word neighbors.
 */
bool
capacity_integer_roots_cross_every_binary_digit_boundary() {
  dimension_type power = 1;
  for (unsigned bit = 0; bit != 32; ++bit) {
    if (!capacity_root_matches_integer_floor(power) ||
        !capacity_root_matches_integer_floor(power - 1) ||
        !capacity_root_matches_integer_floor(power + 1)) {
      return false;
    }
    if (bit != 31) {
      power *= 2;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000800 Checks independent exact integer-root
 * inequalities across bounded-word neighbors.
 */
bool
capacity_integer_roots_preserve_the_upper_bounded_word_neighbors() {
  const dimension_type largest = static_cast<dimension_type>(UINT32_MAX);
  for (dimension_type distance = 0; distance != 1024; ++distance) {
    if (!capacity_root_matches_integer_floor(largest - distance)) {
      return false;
    }
  }
  return Parma_Polyhedra_Library::isqrt(largest) == 65535;
}

/*! @verifies PPL-SPEC-000787 Checks no-op dimensions and every preserved/new
   physical coordinate.
    @verifies PPL-SPEC-000789
*/
bool
equal_dimension_growth_preserves_every_live_triangular_cell() {
  for (dimension_type dimension = 0; dimension != 9; ++dimension) {
    Matrix actual(dimension);
    int next = -23;
    for (auto i = actual.element_begin(), end = actual.element_end();
         i != end; ++i) {
      if (assign_r(*i, mpq_class(next), ROUND_NOT_NEEDED) != V_EQ) {
        return false;
      }
      next = next == 23 ? -23 : next + 1;
    }
    const Matrix expected(actual);
    for (unsigned repeat = 0; repeat != 3; ++repeat) {
      actual.grow(dimension);
      if (!actual.OK() || actual != expected) {
        return false;
      }
      actual.resize_no_copy(dimension);
      if (!actual.OK() || actual != expected) {
        return false;
      }
    }
    actual.grow(dimension + 1);
    if (!actual.OK() || actual.space_dimension() != dimension + 1) {
      return false;
    }
    auto old = expected.element_begin(), old_end = expected.element_end();
    auto now = actual.element_begin();
    for (; old != old_end; ++old, ++now) {
      if (*old != *now) {
        return false;
      }
    }
    for (auto end = actual.element_end(); now != end; ++now) {
      if (!is_plus_infinity(*now)) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(mutable_and_const_orders_match_all_live_row_and_endpoint_indices);
DO_TEST(postfix_decrement_returns_the_old_cursor_across_every_row_width_pair);
DO_TEST(
  returned_mutable_cursor_writes_its_old_row_without_retargeting_other_caches);
DO_TEST(clear_and_regrowth_release_old_views_and_preserve_independent_values);
DO_TEST(capacity_integer_roots_cover_zero_and_every_small_radicand);
DO_TEST(capacity_integer_roots_bracket_every_bounded_perfect_square);
DO_TEST(capacity_integer_roots_cross_every_binary_digit_boundary);
DO_TEST(capacity_integer_roots_preserve_the_upper_bounded_word_neighbors);
DO_TEST(equal_dimension_growth_preserves_every_live_triangular_cell);
END_MAIN
