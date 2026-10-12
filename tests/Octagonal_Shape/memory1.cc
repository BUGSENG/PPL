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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "throw_on_allocation.hh"
#include "OR_Matrix_defs.hh"

namespace {

bool
test01() {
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


typedef Checked_Number<int, Extended_Number_Policy> Iterator_Number;
typedef OR_Matrix<Iterator_Number> Iterator_Matrix;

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
} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(forward_reached_end_bidirectional_history);
END_MAIN
