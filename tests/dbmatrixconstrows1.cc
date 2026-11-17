/* Test const row ranges of DB matrices across value histories.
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
#include <cstddef>
#include <iterator>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000758
  @verifies PPL-SPEC-000759
  @verifies PPL-SPEC-000760
*/
const int infinity_marker = 7777;
/*!
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000758
  @verifies PPL-SPEC-000759
  @verifies PPL-SPEC-000760
*/
using Literal_Matrix = std::vector<std::vector<int>>;

/*!
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000758
  @verifies PPL-SPEC-000759
  @verifies PPL-SPEC-000760
*/
template <typename Number>
void
fill(DB_Matrix<Number>& matrix, const Literal_Matrix& model) {
  for (dimension_type i = 0; i < model.size(); ++i) {
    for (dimension_type j = 0; j < model[i].size(); ++j) {
      if (model[i][j] == infinity_marker) {
        assign_r(matrix[i][j], PLUS_INFINITY, ROUND_NOT_NEEDED);
      } else {
        assign_r(matrix[i][j], model[i][j], ROUND_NOT_NEEDED);
      }
    }
  }
}

/*!
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000758
  @verifies PPL-SPEC-000759
  @verifies PPL-SPEC-000760
*/
template <typename Number>
bool
matches_const_rows(const DB_Matrix<Number>& matrix,
                   const Literal_Matrix& model) {
  if (!matrix.OK() || matrix.num_rows() != model.size() ||
      std::distance(matrix.begin(), matrix.end()) !=
        static_cast<std::ptrdiff_t>(model.size())) {
    return false;
  }
  typename DB_Matrix<Number>::const_iterator cursor = matrix.begin();
  for (dimension_type i = 0; i < model.size(); ++i) {
    if (cursor == matrix.end()) {
      return false;
    }
    const typename DB_Matrix<Number>::const_iterator saved(cursor);
    const typename DB_Matrix<Number>::const_iterator old = cursor++;
    if (old != saved || old == cursor) {
      return false;
    }
    typename DB_Matrix<Number>::const_iterator assigned;
    assigned = saved;
    if (assigned != saved || &(++assigned) != &assigned ||
        assigned != cursor) {
      return false;
    }
    const DB_Row<Number>& row = *saved;
    if (&row != &matrix[i] || saved.operator->() != &row ||
        row.size() != model[i].size()) {
      return false;
    }
    typename DB_Row<Number>::const_iterator element = row.begin();
    for (dimension_type j = 0; j < model[i].size(); ++j) {
      if (element == row.end() || &*element != &row[j]) {
        return false;
      }
      if (model[i][j] == infinity_marker) {
        if (!is_plus_infinity(*element)) {
          return false;
        }
      } else if (*element != model[i][j]) {
        return false;
      }
      ++element;
    }
    if (element != row.end()) {
      return false;
    }
  }
  return cursor == matrix.end();
}

/*!
  @verifies PPL-SPEC-000752
  @verifies PPL-SPEC-000758
*/
template <typename T>
bool
empty_and_singleton() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  const DB_Matrix<Number> empty;
  const DB_Matrix<Number> explicit_empty(0);
  if (!matches_const_rows(empty, {}) ||
      !matches_const_rows(explicit_empty, {})) {
    return false;
  }
  DB_Matrix<Number> singleton(1);
  if (!matches_const_rows(singleton, {{infinity_marker}})) {
    return false;
  }
  fill(singleton, {{-7}});
  return matches_const_rows(singleton, {{-7}});
}

/*! @verifies PPL-SPEC-000752 Checks literal row values, row/entry addresses
   and independent const traversal histories.
    @verifies PPL-SPEC-000758
*/
bool
empty_and_singleton_ranges() {
  return empty_and_singleton<int>() && empty_and_singleton<mpz_class>() &&
         empty_and_singleton<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000757
  @verifies PPL-SPEC-000758
*/
template <typename T>
bool
ordered_rows() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  const Literal_Matrix model = {{7, -5, 11}, {19, 0, -13}, {23, 29, -31}};
  DB_Matrix<Number> matrix(3);
  fill(matrix, model);
  return matches_const_rows(matrix, model);
}

/*! @verifies PPL-SPEC-000757 Checks literal row values, row/entry addresses
   and independent const traversal histories.
    @verifies PPL-SPEC-000758
*/
bool
const_rows_are_multipass_and_preserve_cell_order() {
  return ordered_rows<int>() && ordered_rows<mpz_class>() &&
         ordered_rows<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000758
  @verifies PPL-SPEC-000759
*/
template <typename T>
bool
grown_rows() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  const Literal_Matrix initial = {{3, -2}, {17, 5}};
  DB_Matrix<Number> matrix(2);
  fill(matrix, initial);
  if (!matches_const_rows(matrix, initial)) {
    return false;
  }
  // Every iterator in the preceding query is destroyed before growth.
  matrix.grow(5);
  Literal_Matrix grown(5, std::vector<int>(5, infinity_marker));
  grown[0][0] = 3;
  grown[0][1] = -2;
  grown[1][0] = 17;
  grown[1][1] = 5;
  if (!matches_const_rows(matrix, grown)) {
    return false;
  }
  matrix.grow(5);
  return matches_const_rows(matrix, grown);
}

/*! @verifies PPL-SPEC-000758 Checks literal row values, row/entry addresses
   and independent const traversal histories.
    @verifies PPL-SPEC-000759
*/
bool
growth_preserves_old_cells_and_initializes_new_cells() {
  return grown_rows<int>() && grown_rows<mpz_class>() &&
         grown_rows<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000753
  @verifies PPL-SPEC-000755
  @verifies PPL-SPEC-000756
  @verifies PPL-SPEC-000758
  @verifies PPL-SPEC-000760
*/
template <typename T>
bool
copied_swapped_and_refilled_rows() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  const Literal_Matrix initial = {{2, 7, -1}, {-5, 11, 3}, {19, -13, 23}};
  DB_Matrix<Number> original(3);
  fill(original, initial);
  const DB_Matrix<Number> copy(original);
  assign_r(original[1][2], -37, ROUND_NOT_NEEDED);
  Literal_Matrix changed(initial);
  changed[1][2] = -37;
  if (!matches_const_rows(original, changed) ||
      !matches_const_rows(copy, initial)) {
    return false;
  }
  DB_Matrix<Number> assigned(1);
  assigned = copy;
  const Literal_Matrix alternate = {{-3, 41}, {29, -17}};
  DB_Matrix<Number> other(2);
  fill(other, alternate);
  assigned.m_swap(other);
  if (!matches_const_rows(assigned, alternate) ||
      !matches_const_rows(other, initial) ||
      !matches_const_rows(copy, initial)) {
    return false;
  }
  // resize_no_copy promises no particular preservation of old cells.
  // Initialize every new logical cell before observing it through a fresh
  // range.
  other.resize_no_copy(1);
  fill(other, {{31}});
  if (!matches_const_rows(other, {{31}})) {
    return false;
  }
  const Literal_Matrix refilled = {
    {1, -2, 3, -4}, {5, -6, 7, -8}, {9, -10, 11, -12}, {13, -14, 15, -16}};
  other.resize_no_copy(4);
  fill(other, refilled);
  return matches_const_rows(other, refilled) &&
         matches_const_rows(assigned, alternate) &&
         matches_const_rows(copy, initial);
}

/*! @verifies PPL-SPEC-000753 Checks literal row values, row/entry addresses
   and independent const traversal histories.
    @verifies PPL-SPEC-000755
    @verifies PPL-SPEC-000756
    @verifies PPL-SPEC-000758
    @verifies PPL-SPEC-000760
*/
bool
copy_swap_and_discarding_resize_create_independent_ranges() {
  return copied_swapped_and_refilled_rows<int>() &&
         copied_swapped_and_refilled_rows<mpz_class>() &&
         copied_swapped_and_refilled_rows<mpq_class>();
}

} // namespace

BEGIN_MAIN
DO_TEST(empty_and_singleton_ranges);
DO_TEST(const_rows_are_multipass_and_preserve_cell_order);
DO_TEST(growth_preserves_old_cells_and_initializes_new_cells);
DO_TEST(copy_swap_and_discarding_resize_create_independent_ranges);
END_MAIN
