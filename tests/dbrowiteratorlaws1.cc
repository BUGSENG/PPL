/* Test public random-access coefficient ranges of DB rows.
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
#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000655
*/
using Literal_Row = std::array<int, 5>;
/*!
  @verifies PPL-SPEC-000655
*/
const Literal_Row initial = {{7, -5, 11, 0, -13}};

/*!
  @verifies PPL-SPEC-000655
*/
template <typename Number>
void
fill(DB_Row<Number>& row) {
  for (dimension_type i = 0; i < initial.size(); ++i) {
    assign_r(row[i], initial[i], ROUND_NOT_NEEDED);
  }
}

/*!
  @verifies PPL-SPEC-000655
*/
template <typename Number>
bool
matches(const DB_Row<Number>& row, const Literal_Row& expected) {
  if (row.size() != expected.size()) {
    return false;
  }
  typename DB_Row<Number>::const_iterator cursor = row.begin();
  for (dimension_type i = 0; i < expected.size(); ++i) {
    if (cursor == row.end() || &*cursor != &row[i] ||
        *cursor != expected[i]) {
      return false;
    }
    ++cursor;
  }
  return cursor == row.end();
}

/*!
  @verifies PPL-SPEC-000655
*/
template <typename T>
bool
forward_history() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  DB_Matrix<Number> matrix(5);
  DB_Row<Number>& row = matrix[2];
  fill(row);
  typename DB_Row<Number>::iterator cursor = row.begin();
  for (dimension_type i = 0; i < initial.size(); ++i) {
    const typename DB_Row<Number>::iterator saved = cursor++;
    if (saved.operator->() != &row[i] || *saved != initial[i]) {
      return false;
    }
  }
  if (cursor != row.end()) {
    return false;
  }
  const DB_Row<Number>& constant = row;
  // Obtain this const range directly; no mutable-to-const conversion is used.
  const typename DB_Row<Number>::const_iterator borrowed = constant.begin();
  cursor = row.begin();
  for (dimension_type i = 0; i < initial.size(); ++i) {
    assign_r(*cursor, -2 * initial[i], ROUND_NOT_NEEDED);
    if (&(++cursor) != &cursor) {
      return false;
    }
  }
  const Literal_Row changed = {{-14, 10, -22, 0, 26}};
  return cursor == row.end() && *borrowed == -14 &&
         matches(constant, changed);
}

/*! @verifies PPL-SPEC-000655 Checks exact random-access element identities
 * and live const views.
 */
bool
forward_ranges_write_exact_values_and_keep_live_const_views() {
  return forward_history<int>() && forward_history<mpz_class>() &&
         forward_history<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000655
*/
template <typename T>
bool
arithmetic_history() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  DB_Matrix<Number> matrix(5);
  DB_Row<Number>& row = matrix[2];
  fill(row);
  const DB_Row<Number>& constant = row;
  using Difference = typename DB_Row<Number>::iterator::difference_type;
  const Difference count = static_cast<Difference>(initial.size());
  for (Difference i = 0; i <= count; ++i) {
    const typename DB_Row<Number>::iterator writable = row.begin() + i;
    const typename DB_Row<Number>::const_iterator readable =
      constant.begin() + i;
    if (writable != readable || writable - readable != 0 ||
        readable - writable != 0 || writable - row.begin() != i ||
        readable - constant.begin() != i ||
        i + constant.begin() != readable ||
        constant.end() - (count - i) != readable) {
      return false;
    }
    if (i < count && writable[0] != initial[static_cast<std::size_t>(i)]) {
      return false;
    }
    // At i==count, this indexes backward from end to the valid first cell.
    if (writable[-i] != 7) {
      return false;
    }
    for (Difference j = 0; j <= count; ++j) {
      const typename DB_Row<Number>::iterator other = row.begin() + j;
      const typename DB_Row<Number>::const_iterator other_const =
        constant.begin() + j;
      if ((writable == other_const) != (i == j) ||
          (writable != other_const) != (i != j) ||
          (writable < other_const) != (i < j) ||
          (writable <= other_const) != (i <= j) ||
          (writable > other_const) != (i > j) ||
          (writable >= other_const) != (i >= j) ||
          (readable < other) != (i < j) || writable - other_const != i - j ||
          readable - other != i - j) {
        return false;
      }
      typename DB_Row<Number>::iterator advanced(writable);
      typename DB_Row<Number>::const_iterator retreated(readable);
      if (&(advanced += j - i) != &advanced || advanced != other ||
          &(retreated -= i - j) != &retreated || retreated != other_const) {
        return false;
      }
    }
  }
  return matches(constant, initial);
}

/*! @verifies PPL-SPEC-000655 Checks every valid row offset and mixed
 * mutable/const comparison and distance.
 */
bool
in_array_offsets_order_and_mixed_view_differences() {
  return arithmetic_history<int>() && arithmetic_history<mpz_class>() &&
         arithmetic_history<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000655
*/
template <typename T>
bool
backward_history() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  DB_Matrix<Number> matrix(5);
  DB_Row<Number>& row = matrix[2];
  fill(row);
  typename DB_Row<Number>::iterator cursor = row.end();
  for (dimension_type i = initial.size(); i > 0; --i) {
    const typename DB_Row<Number>::iterator saved = cursor--;
    if (saved - row.begin() != static_cast<std::ptrdiff_t>(i) ||
        *cursor != initial[i - 1]) {
      return false;
    }
  }
  if (cursor != row.begin()) {
    return false;
  }
  const DB_Row<Number>& constant = row;
  typename DB_Row<Number>::const_iterator readable = constant.end();
  for (dimension_type i = initial.size(); i > 0; --i) {
    if (&(--readable) != &readable || *readable != initial[i - 1]) {
      return false;
    }
  }
  if (readable != constant.begin()) {
    return false;
  }
  const Literal_Row reversed = {{-13, 0, 11, -5, 7}};
  using Reverse =
    std::reverse_iterator<typename DB_Row<Number>::const_iterator>;
  Reverse reverse(constant.end());
  const Reverse reverse_end(constant.begin());
  for (dimension_type i = 0; i < reversed.size(); ++i) {
    if (reverse == reverse_end || *reverse != reversed[i]) {
      return false;
    }
    ++reverse;
  }
  return reverse == reverse_end && matches(constant, initial);
}

/*! @verifies PPL-SPEC-000655 Checks backward and reverse ranges against
 * independently supplied values.
 */
bool
backward_and_reverse_ranges_match_literal_order() {
  return backward_history<int>() && backward_history<mpz_class>() &&
         backward_history<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000655
*/
template <typename T>
bool
algorithm_history() {
  using Number = Checked_Number<T, Extended_Number_Policy>;
  DB_Matrix<Number> matrix(5);
  DB_Row<Number>& row = matrix[2];
  fill(row);
  std::reverse(row.begin(), row.end());
  if (!matches(row, {{-13, 0, 11, -5, 7}})) {
    return false;
  }
  std::rotate(row.begin(), row.begin() + 2, row.end());
  if (!matches(row, {{11, -5, 7, -13, 0}})) {
    return false;
  }
  std::sort(row.begin(), row.end());
  const Literal_Row sorted = {{-13, -5, 0, 7, 11}};
  if (!matches(row, sorted)) {
    return false;
  }
  const DB_Row<Number>& constant = row;
  const std::vector<Number> snapshot(constant.begin(), constant.end());
  assign_r(row[3], -99, ROUND_NOT_NEEDED);
  if (!matches(row, {{-13, -5, 0, -99, 11}}) ||
      snapshot.size() != sorted.size()) {
    return false;
  }
  for (dimension_type i = 0; i < sorted.size(); ++i) {
    if (snapshot[i] != sorted[i]) {
      return false;
    }
  }
  std::copy(snapshot.begin(), snapshot.end(), row.begin());
  return matches(row, sorted) && matrix.OK();
}

/*! @verifies PPL-SPEC-000655 Checks standard range permutations and
 * independent copied snapshots.
 */
bool
standard_algorithms_preserve_literal_permutations_and_owned_snapshots() {
  return algorithm_history<int>() && algorithm_history<mpz_class>() &&
         algorithm_history<mpq_class>();
}

} // namespace

BEGIN_MAIN
DO_TEST(forward_ranges_write_exact_values_and_keep_live_const_views);
DO_TEST(in_array_offsets_order_and_mixed_view_differences);
DO_TEST(backward_and_reverse_ranges_match_literal_order);
DO_TEST(
  standard_algorithms_preserve_literal_permutations_and_owned_snapshots);
END_MAIN
