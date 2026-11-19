/* Test the Sparse_Row class.
   Copyright (C) 2001-2010 Roberto Bagnara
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
#include <sstream>
#include <initializer_list>

#include <vector>
#include <array>
#include <algorithm>
#include <set>

namespace {

/*!
  \brief Check sparse row resizing preserves logical coordinate meaning.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000287
*/
bool
sparse_row_resize_changes_logical_dimension() {

  Sparse_Row row(5);

  if (row.size() != 5)
    return false;

  row.resize(4);

  if (row.size() != 4)
    return false;

  return true;
}

/*!
  \brief Check sparse row traversal visits the stored coefficients in key
    order.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000290
*/
bool
sparse_row_iterators_visit_stored_coefficients() {

  Sparse_Row row(5);

  row[1] = 5;
  row[3] = 6;

  Sparse_Row::iterator itr = row.begin();

  if (itr == row.end())
    return false;

  if (itr.index() != 1)
    return false;

  if (*itr != 5)
    return false;

  ++itr;

  if (itr == row.end())
    return false;

  if (itr.index() != 3)
    return false;

  if (*itr != 6)
    return false;

  ++itr;

  if (itr != row.end())
    return false;

  --itr;

  if (itr == row.end())
    return false;

  if (itr.index() != 3)
    return false;

  if (*itr != 6)
    return false;

  Sparse_Row::const_iterator citr = row.cbegin();

  if (citr == row.cend())
    return false;

  if (citr.index() != 1)
    return false;

  if (*citr != 5)
    return false;

  ++citr;

  if (citr == row.cend())
    return false;

  if (citr.index() != 3)
    return false;

  if (*citr != 6)
    return false;

  ++citr;

  if (citr != row.cend())
    return false;

  --citr;

  if (citr == row.cend())
    return false;

  if (citr.index() != 3)
    return false;

  if (*citr != 6)
    return false;

  return true;
}

/*!
  \brief Check sparse row reset changes only the selected coordinates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000293
*/
bool
sparse_row_reset_single_and_half_open_ranges() {

  Sparse_Row row(10);

  row[1] = 2;
  row[3] = 4;
  row[5] = 6;
  row[7] = 8;
  row[9] = 10;

  Sparse_Row::iterator itr = row.find(3);

  row.reset(itr);

  if (row.get(3) != 0)
    return false;

  row[3] = 4;

  itr = row.find(3);
  Sparse_Row::iterator itr2 = row.find(7);

  row.reset(itr, itr2);

  if (row.get(1) != 2)
    return false;

  if (row.get(3) != 0)
    return false;

  if (row.get(5) != 0)
    return false;

  if (row.get(7) != 8)
    return false;

  return true;
}

/*!
  \brief Check sparse coefficient swaps preserve stored positions and zero
    state.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000295
*/
bool
sparse_row_swap_coefficients_transfers_stored_zero_state() {

  Sparse_Row row(2);

  row[1] = 2;

  if (row.get(1) != 2)
    return false;

  if (row.find(0) != row.end())
    return false;

  row.swap_coefficients(0, 1);

  if (row.get(0) != 2)
    return false;

  if (row.find(1) != row.end())
    return false;

  row.swap_coefficients(0, 1);

  if (row.get(1) != 2)
    return false;

  if (row.find(0) != row.end())
    return false;

  row[0] = 3;

  if (row.get(1) != 2)
    return false;

  if (row.get(0) != 3)
    return false;

  row.swap_coefficients(0, 1);

  if (row.get(1) != 3)
    return false;

  if (row.get(0) != 2)
    return false;

  row.clear();

  if (row.find(1) != row.end())
    return false;

  if (row.find(0) != row.end())
    return false;

  row.swap_coefficients(0, 1);

  if (row.find(1) != row.end())
    return false;

  if (row.find(0) != row.end())
    return false;

  if (row.begin() != row.end())
    return false;

  if (row.cbegin() != row.cend())
    return false;

  return true;
}

/*!
  \brief Check support-aware sparse row combinations against literal values.
  @verifies PPL-SPEC-000297
*/
class combine_sparse_rows_over_first_support_functor {
public:

  /*!
    \brief Check support-aware sparse row combinations against literal
      values.
    \param x First source entry value in the independent comparison.
    \param y Second source entry value in the independent comparison.
    @verifies PPL-SPEC-000297
  */
  inline void
  operator()(Coefficient& x, const Coefficient& y) const {
    x *= 2 - y;
  }

  /*!
    \brief Check support-aware sparse row combinations against literal
      values.
    \param x First source entry value in the independent comparison.
    @verifies PPL-SPEC-000297
  */
  inline void
  operator()(Coefficient& x) const {
    x *= 2;
  }
};

/*!
  \brief Check support-aware sparse row combinations against literal values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
combine_sparse_rows_over_first_support() {

  Sparse_Row x(9);

  // x: ***000111
  // (`*' is an unstored zero)

  x[3] = 0;
  x[4] = 0;
  x[5] = 0;
  x[6] = 1;
  x[7] = 1;
  x[8] = 1;

  Sparse_Row y(9);

  // y: *01*01*01
  // (`*' is an unstored zero)

  y[1] = 0;
  y[2] = 1;
  y[4] = 0;
  y[5] = 1;
  y[7] = 0;
  y[8] = 1;

  // x *= 2 - y

  x.combine_needs_first(y, combine_sparse_rows_over_first_support_functor(), combine_sparse_rows_over_first_support_functor());

  // x: ******221
  // (`*' is an unstored zero)

  if (x.find(0) != x.end())
    return false;

  if (x.find(1) != x.end())
    return false;

  if (x.find(2) != x.end())
    return false;

  if (x.find(3) != x.end())
    return false;

  if (x.find(4) != x.end())
    return false;

  if (x.find(5) != x.end())
    return false;

  if (x.get(6) != 2)
    return false;

  if (x.get(7) != 2)
    return false;

  if (x.get(8) != 1)
    return false;

  return true;
}

/*!
  \brief Check support-aware sparse row combinations against literal values.
  @verifies PPL-SPEC-000297
*/
class combine_sparse_row_with_itself_functor {
public:

  /*!
    \brief Check support-aware sparse row combinations against literal
      values.
    \param x First source entry value in the independent comparison.
    \param y Second source entry value in the independent comparison.
    @verifies PPL-SPEC-000297
  */
  inline void
  operator()(Coefficient& x, const Coefficient& y) const {
    x += y;
  }

  /*!
    \brief Check support-aware sparse row combinations against literal
      values.
    @verifies PPL-SPEC-000297
  */
  inline void
  operator()(Coefficient& /* x */) const {
  }
};

/*!
  \brief Check support-aware sparse row combinations against literal values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
combine_sparse_row_with_itself() {

  Sparse_Row x(3);

  x[1] = 0;
  x[2] = 1;

  // x: *01

  x.combine(x, combine_sparse_row_with_itself_functor(), combine_sparse_row_with_itself_functor(), combine_sparse_row_with_itself_functor());

  // x: *02

  if (x.find(0) != x.end())
    return false;

  if (x.get(1) != 0)
    return false;

  if (x.get(2) != 2)
    return false;

  return true;
}

/*!
  \brief Check support-aware sparse row combinations against literal values.
  @verifies PPL-SPEC-000297
*/
class combine_sparse_rows_with_distinct_support_callbacks_functor_1 {
public:

  /*!
    \brief Check support-aware sparse row combinations against literal
      values.
    \param x First source entry value in the independent comparison.
    \param y Second source entry value in the independent comparison.
    @verifies PPL-SPEC-000297
  */
  inline void
  operator()(Coefficient& x, const Coefficient& y) const {
    x = (x % 2) - (y % 2);
  }

  /*!
    \brief Check support-aware sparse row combinations against literal
      values.
    \param x First source entry value in the independent comparison.
    @verifies PPL-SPEC-000297
  */
  inline void
  operator()(Coefficient& x) const {
    x %= 2;
  }
};

/*!
  \brief Check support-aware sparse row combinations against literal values.
  @verifies PPL-SPEC-000297
*/
class combine_sparse_rows_with_distinct_support_callbacks_functor_2 {
public:

  /*!
    \brief Check support-aware sparse row combinations against literal
      values.
    \param x First source entry value in the independent comparison.
    \param y Second source entry value in the independent comparison.
    @verifies PPL-SPEC-000297
  */
  inline void
  operator()(Coefficient& x, const Coefficient& y) const {
    PPL_ASSERT(x == 0);
    x = -(y % 2);
  }
};

/*!
  \brief Check support-aware sparse row combinations against literal values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
combine_sparse_rows_with_distinct_support_callbacks() {

  Sparse_Row x(16);

  //    0123456789ABCDEF
  // x: ****000011112222

  x[ 4] = 0;
  x[ 5] = 0;
  x[ 6] = 0;
  x[ 7] = 0;
  x[ 8] = 1;
  x[ 9] = 1;
  x[10] = 1;
  x[11] = 1;
  x[12] = 2;
  x[13] = 2;
  x[14] = 2;
  x[15] = 2;

  Sparse_Row y(16);

  //    0123456789ABCDEF
  // y: *012*012*012*012

  y[ 1] = 0;
  y[ 2] = 1;
  y[ 3] = 2;
  y[ 5] = 0;
  y[ 6] = 1;
  y[ 7] = 2;
  y[ 9] = 0;
  y[10] = 1;
  y[11] = 2;
  y[13] = 0;
  y[14] = 1;
  y[15] = 2;

  // x = (x % 2) - (y % 2)

  x.combine(y, combine_sparse_rows_with_distinct_support_callbacks_functor_1(), combine_sparse_rows_with_distinct_support_callbacks_functor_1(), combine_sparse_rows_with_distinct_support_callbacks_functor_2());

  //    0123456789ABCDEF
  // x: ******-**1*1**-*
  //
  // Legend:
  // *: unstored zero
  // -: -1

  if (x.find(0) != x.end()) return false;
  if (x.find(1) != x.end()) return false;
  if (x.get(2) != -1) return false;
  if (x.find(3) != x.end()) return false;
  if (x.find(4) != x.end()) return false;
  if (x.find(5) != x.end()) return false;
  if (x.get(6) != -1) return false;
  if (x.find(7) != x.end()) return false;
  if (x.get(8) != 1) return false;
  if (x.get(9) != 1) return false;
  if (x.find(10) != x.end()) return false;
  if (x.get(11) != 1) return false;
  if (x.find(12) != x.end()) return false;
  if (x.find(13) != x.end()) return false;
  if (x.get(14) != -1) return false;
  if (x.find(15) != x.end()) return false;

  return true;
}

/*!
  \brief Check sparse lower bounds retain their meaning across hints and
    const views.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000291
*/
bool
sparse_row_lower_bounds_with_hinted_and_const_iterators() {

  Sparse_Row row(4);

  if (row.lower_bound(2) != row.end())
    return false;

  const Sparse_Row& crow = row;

  if (crow.lower_bound(2) != crow.end())
    return false;

  row[2] = 3;

  if (row.lower_bound(1).index() != 2)
    return false;

  if (crow.lower_bound(1).index() != 2)
    return false;

  if (row.lower_bound(2).index() != 2)
    return false;

  if (crow.lower_bound(2).index() != 2)
    return false;

  if (row.lower_bound(3) != row.end())
    return false;

  if (crow.lower_bound(3) != crow.end())
    return false;

  // Now the same checks with a dummy hint.

  if (row.lower_bound(row.end(), 1).index() != 2)
    return false;

  if (crow.lower_bound(crow.end(), 1).index() != 2)
    return false;

  if (row.lower_bound(row.end(), 2).index() != 2)
    return false;

  if (crow.lower_bound(crow.end(), 2).index() != 2)
    return false;

  if (row.lower_bound(row.end(), 3) != row.end())
    return false;

  if (crow.lower_bound(crow.end(), 3) != crow.end())
    return false;

  return true;
}

/*!
  \brief Check dense/sparse row copying preserves the selected logical
    vector.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
construct_sparse_row_from_dense_zero_and_nonzero_entries() {
  // These test the construction of a Sparse_Row from a Dense_Row.
  {
    Dense_Row dense(3);
    Sparse_Row sparse(dense);
    if (sparse.size() != dense.size())
      return false;
    if (sparse.begin() != sparse.end())
      return false;
  }

  {
    Dense_Row dense(5);
    dense[1] = 2;
    dense[3] = 4;
    Sparse_Row sparse(dense);
    if (sparse.size() != dense.size())
      return false;
    Sparse_Row::iterator itr = sparse.begin();

    if (itr == sparse.end())
      return false;
    if (itr.index() != 1)
      return false;
    if (*itr != 2)
      return false;

    ++itr;

    if (itr == sparse.end())
      return false;
    if (itr.index() != 3)
      return false;
    if (*itr != 4)
      return false;

    ++itr;

    if (itr != sparse.end())
      return false;
  }

  {
    Dense_Row dense(5);
    dense[0] = 1;
    dense[2] = 3;
    dense[4] = 5;
    Sparse_Row sparse(dense);
    if (sparse.size() != dense.size())
      return false;
    Sparse_Row::iterator itr = sparse.begin();

    if (itr == sparse.end())
      return false;
    if (itr.index() != 0)
      return false;
    if (*itr != 1)
      return false;

    ++itr;

    if (itr == sparse.end())
      return false;
    if (itr.index() != 2)
      return false;
    if (*itr != 3)
      return false;

    ++itr;

    if (itr == sparse.end())
      return false;
    if (itr.index() != 4)
      return false;
    if (*itr != 5)
      return false;

    ++itr;

    if (itr != sparse.end())
      return false;
  }

  return true;
}

/*!
  \brief Check dense/sparse row copying preserves the selected logical
    vector.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
construct_larger_dense_row_from_sparse_source() {
  Sparse_Row sparse(2);
  Dense_Row dense(sparse, 8, 8);
  return true;
}

/*!
  @verifies PPL-SPEC-000290
  @verifies PPL-SPEC-000291
  @verifies PPL-SPEC-000294
  @verifies PPL-SPEC-000295
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000302
*/
template <typename Row>
bool
check_row_values(const Row& row, const std::vector<Coefficient>& expected) {
  if (row.size() != expected.size() || !row.OK())
    return false;
  for (dimension_type i = 0; i < row.size(); ++i) {
    if (row[i] != expected[i]) {
      nout << "coefficient " << i << ": expected " << expected[i]
           << ", obtained " << row[i] << endl;
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000295
*/
bool
check_sparse_values(const Sparse_Row& row,
                    const std::vector<Coefficient>& expected) {
  if (!check_row_values(row, expected))
    return false;
  // Cancellation must remove the stored element, not leave an explicit zero.
  dimension_type nonzero = 0;
  for (auto& element : expected) {
    if (element != 0)
      ++nonzero;
  }
  return row.num_stored_elements() == nonzero;
}

/*!
  \brief Check mixed row support combinations against exact coefficient
    vectors.
  \param x_values Literal first-source coefficient values.
  \param y_values Literal second-source coefficient values.
  \param c1 First exact descriptor or coefficient.
  \param c2 Second exact descriptor or coefficient.
  \param start Entry value or first position in the reference range.
  \param end Past-the-end position of the selected reference range.
  \param ranged Whether to apply the operation to a selected subrange.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
check_mixed_combination(const std::vector<Coefficient>& x_values,
                        const std::vector<Coefficient>& y_values,
                        Coefficient_traits::const_reference c1,
                        Coefficient_traits::const_reference c2,
                        dimension_type start, dimension_type end,
                        bool ranged) {
  const dimension_type size = x_values.size();
  Dense_Row dense_x(size);
  Dense_Row dense_y(size);
  Sparse_Row sparse_x(size);
  Sparse_Row sparse_y(size);
  for (dimension_type i = 0; i < size; ++i) {
    dense_x[i] = x_values[i];
    dense_y[i] = y_values[i];
    if (x_values[i] != 0)
      sparse_x[i] = x_values[i];
    if (y_values[i] != 0)
      sparse_y[i] = y_values[i];
  }

  // Compute the answer directly from saved coefficients, independently of
  // either row representation or any of the linear_combine overloads.
  std::vector<Coefficient> expected(x_values);
  for (dimension_type i = start; i < end; ++i)
    expected[i] = c1 * x_values[i] + c2 * y_values[i];

  if (ranged) {
    linear_combine(sparse_x, dense_y, c1, c2, start, end);
    linear_combine(dense_x, sparse_y, c1, c2, start, end);
  }
  else {
    linear_combine(sparse_x, dense_y, c1, c2);
    linear_combine(dense_x, sparse_y, c1, c2);
  }

  // Comparing every coefficient checks the unchanged prefix and suffix too.
  // Both source rows, including their sparse support, must be preserved.
  const bool ok = check_sparse_values(sparse_x, expected)
    && check_row_values(dense_x, expected)
    && check_row_values(dense_y, y_values)
    && check_sparse_values(sparse_y, y_values);
  if (!ok)
    nout << "mixed linear combination: c1=" << c1 << ", c2=" << c2
         << ", size=" << size << ", range=[" << start << ", " << end
         << "), ranged=" << ranged << endl;
  return ok;
}

/*!
  \brief Check mixed row support combinations against exact coefficient
    vectors.
  \param ranged Whether to apply the operation to a selected subrange.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
test_mixed_combinations(bool ranged) {
  const int scalars[] = {1, -1, 2, -3};
  const dimension_type sizes[] = {0, 1, 8};
  const std::array<std::array<int, 8>, 5> x_patterns = {{
    {0, 0, 0, 0, 0, 0, 0, 0},
    {-2, 1, 3, -1, 2, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, -2, 0, 3, 1},
    {1, -2, 3, 1, -2, 3, 1, -2}
  }};
  const std::array<std::array<int, 8>, 5> y_patterns = {{
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {-1, 2, 0, -3, 1, 0, 2, -1},
    {0, 0, 1, -1, 1, -2, 0, -1},
    {-1, 2, -3, -1, 2, -3, -1, 2}
  }};
  const dimension_type num_patterns = x_patterns.size();

  for (int c1_value : scalars) {
    const Coefficient c1 = c1_value;
    for (int c2_value : scalars) {
      const Coefficient c2 = c2_value;
      for (dimension_type p = 0; p < num_patterns; ++p) {
        for (dimension_type size : sizes) {
          std::vector<Coefficient> x_values(size);
          std::vector<Coefficient> y_values(size);
          for (dimension_type i = 0; i < size; ++i) {
            // Opposite pattern entries cancel for every scalar pair.
            // The patterns also exercise missing entries, insertions,
            // retained entries, and cancellation of the entire support.
            x_values[i] = c2 * x_patterns[p][i];
            y_values[i] = c1 * y_patterns[p][i];
          }
          if (!ranged) {
            if (!check_mixed_combination(x_values, y_values, c1, c2,
                                         0, size, false))
              return false;
            continue;
          }
          // Include every empty, singleton, prefix, suffix and interior
          // range, as well as the whole row.
          for (dimension_type start = 0; start <= size; ++start) {
            for (dimension_type end = start; end <= size; ++end) {
              if (!check_mixed_combination(x_values, y_values, c1, c2,
                                           start, end, true))
                return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check mixed row support combinations against exact coefficient
    vectors.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
mixed_dense_sparse_combination_without_common_first_entry() {
  return test_mixed_combinations(false);
}

/*!
  \brief Check mixed row support combinations against exact coefficient
    vectors.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
mixed_dense_sparse_combination_with_common_first_entry() {
  return test_mixed_combinations(true);
}


/*!
  @verifies PPL-SPEC-000290
  @verifies PPL-SPEC-000295
  @verifies PPL-SPEC-000297
  @verifies PPL-SPEC-000302
*/
Sparse_Row
literal_sparse_row(const std::vector<Coefficient>& values) {
  Sparse_Row row(values.size());
  dimension_type index = 0;
  for (const Coefficient& value : values) {
    if (value != 0)
      row.insert(index, value);
    ++index;
  }
  return row;
}

/*!
  \brief Check sparse reset and clear permit independent storage reuse.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000293
*/
bool
row_reset_windows_and_clear() {
  Sparse_Row row = literal_sparse_row({0, 2, 0, -3, 0, 5, 0, 7, 0, -11});
  auto next = row.reset(row.end(), row.end());
  if (next != row.end()
      || !check_row_values(row, {0, 2, 0, -3, 0, 5, 0, 7, 0, -11}))
    return false;
  next = row.reset(row.find(3), row.find(7));
  if (next == row.end() || next.index() != 7
      || !check_row_values(row, {0, 2, 0, 0, 0, 0, 0, 7, 0, -11}))
    return false;
  next = row.reset(row.find(1));
  if (next == row.end() || next.index() != 7)
    return false;
  row.reset_after(8);
  if (!check_row_values(row, {0, 0, 0, 0, 0, 0, 0, 7, 0, 0}))
    return false;
  row.clear();
  return check_row_values(row, std::vector<Coefficient>(10, Coefficient(0)))
    && row.begin() == row.end();
}

/*!
  \brief Check sparse coordinate insertion and deletion histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000294
*/
bool
row_insert_delete_shift_history() {
  Sparse_Row row = literal_sparse_row({0, 2, 0, 0, -5, 0, 7});
  auto before = row.find(1);
  auto after = row.find(4);
  // This operation explicitly preserves iterators to the same coefficients.
  row.add_zeroes_and_shift(2, 3);
  if (before.index() != 1 || *before != 2
      || after.index() != 6 || *after != -5
      || !check_row_values(row, {0, 2, 0, 0, 0, 0, -5, 0, 7}))
    return false;
  row.delete_element_and_shift(3);
  row.delete_element_and_shift(3);
  if (!check_row_values(row, {0, 2, 0, 0, -5, 0, 7}))
    return false;
  row.delete_element_and_shift(4);
  if (!check_row_values(row, {0, 2, 0, 0, 0, 7}))
    return false;
  row.add_zeroes_and_shift(2, row.size());
  return check_row_values(row, {0, 2, 0, 0, 0, 7, 0, 0});
}

/*!
  \brief Check sparse row searches distinguish stored positions from holes.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000291
*/
bool
row_const_and_hinted_hole_queries() {
  Sparse_Row row = literal_sparse_row({0, 3, 0, 0, -2, 0, 0, 5, 0});
  const Sparse_Row& view = row;
  for (dimension_type key = 0; key < row.size(); ++key) {
    const bool present = key == 1 || key == 4 || key == 7;
    const auto a = row.find(key);
    const auto b = view.find(key);
    const auto c = row.find(row.end(), key);
    const auto d = view.find(view.begin(), key);
    if ((a != row.end()) != present || (b != view.end()) != present
        || (c != row.end()) != present || (d != view.end()) != present)
      return false;
    if (present && (a.index() != key || b.index() != key
                    || c.index() != key || d.index() != key))
      return false;
  }
  for (dimension_type key = 0; key <= row.size(); ++key) {
    const dimension_type expected = key <= 1 ? 1 : key <= 4 ? 4 : 7;
    const auto a = row.lower_bound(row.begin(), key);
    const auto b = view.lower_bound(view.end(), key);
    if (key > 7) {
      if (a != row.end() || b != view.end())
        return false;
    }
    else if (a == row.end() || b == view.end()
             || a.index() != expected || b.index() != expected)
      return false;
  }
  return check_row_values(row, {0, 3, 0, 0, -2, 0, 0, 5, 0});
}

/*!
  \brief Check whole-row addition merges independent sparse supports.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000298
*/
bool
row_distinct_addition_merge() {
  const std::vector<std::vector<Coefficient>> lefts = {
    {3, 0, -2, 0, 5, 0, 0, 7}, {0, 0, 0, 0, 0, 0, 0, 0},
    {3, 0, -2, 0, 5, 0, 0, 7}};
  const std::vector<std::vector<Coefficient>> rights = {
    {-3, 4, 2, 0, 0, 6, 0, -7}, {0, 4, 0, 0, 0, 6, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0}};
  for (std::size_t k = 0; k < lefts.size(); ++k) {
    Sparse_Row x = literal_sparse_row(lefts[k]);
    const Sparse_Row y = literal_sparse_row(rights[k]);
    std::vector<Coefficient> expected(lefts[k]);
    for (std::size_t i = 0; i < expected.size(); ++i)
      expected[i] += rights[k][i];
    x.combine(y, combine_sparse_row_with_itself_functor(), combine_sparse_row_with_itself_functor(), combine_sparse_row_with_itself_functor());
    if (!check_row_values(x, expected) || !check_row_values(y, rights[k]))
      return false;
  }
  return true;
}

/*!
  \brief Check support-restricted sparse combinations retain the required
    tails.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
row_first_support_filter_and_tails() {
  Sparse_Row x = literal_sparse_row({3, 0, -2, 0, 5, 0, 0, 7});
  const Sparse_Row y = literal_sparse_row({2, 4, -1, 0, 0, 6, 0, 2});
  // Coordinatewise x*(2-y): absent x stays zero, absent y doubles x.
  x.combine_needs_first(y, combine_sparse_rows_over_first_support_functor(), combine_sparse_rows_over_first_support_functor());
  if (!check_row_values(x, {0, 0, -6, 0, 10, 0, 0, 0})
      || !check_row_values(y, {2, 4, -1, 0, 0, 6, 0, 2}))
    return false;
  const Sparse_Row empty(8);
  x.combine_needs_first(empty, combine_sparse_rows_over_first_support_functor(), combine_sparse_rows_over_first_support_functor());
  if (!check_row_values(x, {0, 0, -12, 0, 20, 0, 0, 0}))
    return false;
  Sparse_Row zero(8);
  zero.combine_needs_first(y, combine_sparse_rows_over_first_support_functor(), combine_sparse_rows_over_first_support_functor());
  return check_row_values(zero, std::vector<Coefficient>(8, Coefficient(0)));
}

/*!
  \brief Check support-restricted sparse combinations retain the required
    tails.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
row_second_support_addition_and_tails() {
  Sparse_Row x = literal_sparse_row({3, 0, -2, 0, 5, 0, 0, 7});
  const Sparse_Row y = literal_sparse_row({-3, 4, 2, 0, 0, 6, 0, -7});
  x.combine_needs_second(y, combine_sparse_row_with_itself_functor(), combine_sparse_row_with_itself_functor());
  if (!check_row_values(x, {0, 4, 0, 0, 5, 6, 0, 0})
      || !check_row_values(y, {-3, 4, 2, 0, 0, 6, 0, -7}))
    return false;
  Sparse_Row zero(8);
  zero.combine_needs_second(y, combine_sparse_row_with_itself_functor(), combine_sparse_row_with_itself_functor());
  if (!check_row_values(zero, {-3, 4, 2, 0, 0, 6, 0, -7}))
    return false;
  const Sparse_Row empty(8);
  x.combine_needs_second(empty, combine_sparse_row_with_itself_functor(), combine_sparse_row_with_itself_functor());
  return check_row_values(x, {0, 4, 0, 0, 5, 6, 0, 0});
}

/*!
  \brief Check row equality uses the complete logical coefficient vector.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000300
*/
bool
row_explicit_zero_equality_and_dimensions() {
  Sparse_Row plain = literal_sparse_row({0, 0, 0, 3, 0, 0, 0});
  Sparse_Row stored(plain);
  for (dimension_type key : {0, 2, 5, 6})
    stored.insert(key, Coefficient(0));
  Dense_Row dense(7);
  dense[3] = 3;
  if (!(plain == stored) || !(stored == plain)
      || !(dense == stored) || !(stored == dense)
      || !check_row_values(stored, {0, 0, 0, 3, 0, 0, 0}))
    return false;
  Sparse_Row longer(stored);
  longer.resize(8);
  if (longer == stored || stored == longer || dense == longer)
    return false;
  stored.insert(5, Coefficient(-2));
  if (plain == stored || stored == plain || dense == stored)
    return false;
  plain.insert(0, Coefficient(4));
  return plain != stored && stored != plain;
}

/*!
  \brief Check dense/sparse row swaps transfer independently owned
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000285
*/
bool
row_dense_sparse_swap_history() {
  Sparse_Row sparse = literal_sparse_row({0, 3, 0, -5, 0, 7});
  Dense_Row dense(3);
  dense[0] = -2;
  dense[2] = 4;
  swap(sparse, dense);
  if (!check_row_values(sparse, {-2, 0, 4})
      || !check_row_values(dense, {0, 3, 0, -5, 0, 7}))
    return false;
  swap(dense, sparse);
  if (!check_row_values(sparse, {0, 3, 0, -5, 0, 7})
      || !check_row_values(dense, {-2, 0, 4}))
    return false;
  Sparse_Row empty;
  swap(empty, dense);
  if (!check_row_values(empty, {-2, 0, 4})
      || !check_row_values(dense, {}))
    return false;
  return check_row_values(sparse, {0, 3, 0, -5, 0, 7});
}

/*!
  \brief Check sparse normalization and dimension reuse retain exact values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000296
  @verifies PPL-SPEC-000287
*/
bool
row_normalization_resize_and_reuse() {
  Sparse_Row row = literal_sparse_row({-6, 0, 9, 0, -15, 0});
  row.normalize();
  if (!check_row_values(row, {-2, 0, 3, 0, -5, 0}))
    return false;
  row.resize(3);
  row.resize(7);
  if (!check_row_values(row, {-2, 0, 3, 0, 0, 0, 0}))
    return false;
  row.clear();
  row.normalize();
  if (!check_row_values(row, std::vector<Coefficient>(7, Coefficient(0))))
    return false;
  row.insert(6, Coefficient(-12));
  row.normalize();
  return check_row_values(row, {0, 0, 0, 0, 0, 0, -1});
}


/*!
  \brief Check sized row copies preserve independent literal prefixes.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
sized_dense_sparse_prefixes_and_empty_copies() {
  const std::vector<Coefficient> values = {0, 3, 0, -2, 0, 5};
  Dense_Row source(values.size());
  for (dimension_type i = 0; i < source.size(); ++i)
    source[i] = values[i];
  for (dimension_type size : {0, 1, 4, 6, 7, 9}) {
    const Sparse_Row copied(source, size, size);
    std::vector<Coefficient> expected(size, Coefficient(0));
    for (dimension_type i = 0; i < size && i < values.size(); ++i)
      expected[i] = values[i];
    if (!check_row_values(copied, expected)
        || !check_row_values(source, values))
      return false;
  }
  source[0] = 7;
  std::vector<Coefficient> nonzero_first = values;
  nonzero_first[0] = 7;
  const Sparse_Row zero_length(source, 0, 0);
  if (!check_row_values(zero_length, {})
      || !check_row_values(source, nonzero_first))
    return false;
  const Dense_Row empty;
  const Sparse_Row empty_zero_length(empty, 0, 0);
  const Sparse_Row grown(empty, 3, 3);
  return check_row_values(grown, {0, 0, 0})
    && check_row_values(empty_zero_length, {})
    && check_row_values(empty, {});
}


/*!
  \brief Check sparse reset ranges at the logical end boundary.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000293
*/
bool
row_reset_singleton_range_to_end() {
  Sparse_Row row = literal_sparse_row({0, 0, 5, 0});
  auto next = row.reset(row.begin(), row.end());
  return next == row.end() && row.begin() == row.end()
    && check_row_values(row, {0, 0, 0, 0});
}

/*!
  \brief Check sparse reset ranges at the logical end boundary.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000293
*/
bool
row_reset_full_range_to_end() {
  Sparse_Row row = literal_sparse_row({0, 2, 0, -3, 0, 5, 0, 7, 0, -11});
  auto next = row.reset(row.begin(), row.end());
  return next == row.end() && row.begin() == row.end()
    && check_row_values(row, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0});
}

/*!
  \brief Check sparse reset ranges at the logical end boundary.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000293
*/
bool
row_reset_nonempty_suffix_to_end() {
  Sparse_Row row = literal_sparse_row({0, 2, 0, -3, 0, 5, 0, 7, 0, -11});
  auto next = row.reset(row.find(5), row.end());
  return next == row.end()
    && check_row_values(row, {0, 2, 0, -3, 0, 0, 0, 0, 0, 0});
}

/*!
  \brief Check whole-row combinations against independent exact support
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000298
*/
bool
row_whole_combination_disjoint_support_and_tails() {
  Sparse_Row x = literal_sparse_row({2, 0, 0, 0, -1, 0});
  const Sparse_Row y = literal_sparse_row({0, 3, 0, -2, 0, 0});
  const Coefficient c1(2);
  const Coefficient c2(3);
  x.linear_combine(y, c1, c2);
  return check_sparse_values(x, {4, 9, 0, -6, -2, 0})
    && check_sparse_values(y, {0, 3, 0, -2, 0, 0});
}

/*!
  \brief Check whole-row combinations against independent exact support
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000298
*/
bool
row_whole_combination_overlap_and_cancellation() {
  Sparse_Row x = literal_sparse_row({3, 0, 5, 0, -1, 0});
  const Sparse_Row y = literal_sparse_row({-2, 7, 0, 0, 1, 0});
  const Coefficient c1(2);
  const Coefficient c2(3);
  x.linear_combine(y, c1, c2);
  return check_sparse_values(x, {0, 21, 10, 0, 1, 0})
    && check_sparse_values(y, {-2, 7, 0, 0, 1, 0});
}

/*!
  \brief Check whole-row combinations against independent exact support
    models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000298
*/
bool
row_whole_combination_empty_destination() {
  Sparse_Row x = literal_sparse_row({0, 0, 0, 0});
  const Sparse_Row y = literal_sparse_row({-2, 0, 5, 0});
  const Coefficient c1(-2);
  const Coefficient c2(3);
  x.linear_combine(y, c1, c2);
  return check_sparse_values(x, {-6, 0, 15, 0})
    && check_sparse_values(y, {-2, 0, 5, 0});
}

/*! Checks valid constrained key relocation preserves its live iterator.
    @verifies PPL-SPEC-000295 Checks valid constrained key relocation preserves its live iterator.
*/
bool
row_fast_swap_preserves_live_coefficient_iterators() {
  Sparse_Row row = literal_sparse_row({0, 2, 0, 0, -5, 0, 0, 11, 0});
  auto first = row.find(1);
  auto moved = row.find(4);
  auto last = row.find(7);
  const Coefficient* const moved_coefficient = &*moved;
  // The destination is the hole immediately preceding the selected key.
  row.fast_swap(3, moved);
  if (moved.index() != 3 || *moved != -5
      || &*moved != moved_coefficient
      || first.index() != 1 || *first != 2
      || last.index() != 7 || *last != 11
      || !check_sparse_values(row, {0, 2, 0, -5, 0, 0, 0, 11, 0}))
    return false;
  row.swap_coefficients(first, last);
  if (!check_sparse_values(row, {0, 11, 0, -5, 0, 0, 0, 2, 0}))
    return false;
  // Self-position and movement to the first column satisfy the same contract.
  row.fast_swap(3, moved);
  row.fast_swap(0, first);
  return first.index() == 0 && *first == 11
    && moved.index() == 3 && *moved == -5
    && last.index() == 7 && *last == 2
    && &*moved == moved_coefficient
    && check_sparse_values(row, {11, 0, 0, -5, 0, 0, 0, 2, 0});
}

/*! Checks sparse stored zeroes survive ASCII replacement.
    @verifies PPL-SPEC-000302 Checks sparse stored zeroes survive ASCII replacement.
*/
bool
sparse_ascii_replacement_retains_explicit_zeroes() {
  Sparse_Row row = literal_sparse_row({7, 0, -3, 0, 0, 11});
  const std::vector<std::vector<Coefficient>> cases = {
    {}, {0}, {0, -3, 0, 7}, {5, 0, -11, 0, 0, 2}};
  for (const auto& values : cases) {
    Sparse_Row source = literal_sparse_row(values);
    // Stored zeroes must remain distinguishable from absent coefficients.
    for (dimension_type i = 0; i != source.size(); ++i)
      source.insert(i, values[i]);
    std::ostringstream dumped;
    source.ascii_dump(dumped);
    std::istringstream input(dumped.str() + " trailing");
    if (!row.ascii_load(input) || !check_row_values(row, values)
        || row.num_stored_elements() != values.size()
        || !check_row_values(source, values))
      return false;
    std::string trailing;
    if (!(input >> trailing) || trailing != "trailing")
      return false;
  }
  return true;
}

/*! Checks lookup/hint results through storage reorganization.
    @verifies PPL-SPEC-000291 Checks lookup/hint results through storage reorganization.
*/
bool
sparse_hinted_queries_through_growth_and_compaction() {
  // Deliberately cross several tree allocation/rebalancing sizes and then
  // compact again. The oracle is a plain sequence, independent of CO_Tree.
  const dimension_type size = 131;
  Sparse_Row row(size);
  std::vector<Coefficient> values(size);
  auto check_queries = [&]() {
    if (!check_row_values(row, values))
      return false;
    const Sparse_Row& view = row;
    for (dimension_type key = 0; key != size; ++key) {
      const bool stored = values[key] != 0;
      const auto mutable_found = row.find(row.end(), key);
      const auto const_found = view.find(view.begin(), key);
      if ((mutable_found != row.end()) != stored
          || (const_found != view.end()) != stored)
        return false;
      if (stored && (mutable_found.index() != key
                     || const_found.index() != key
                     || *mutable_found != values[key]
                     || *const_found != values[key]))
        return false;
      dimension_type next = key;
      while (next != size && values[next] == 0)
        ++next;
      const auto mutable_bound = row.lower_bound(row.begin(), key);
      const auto const_bound = view.lower_bound(view.end(), key);
      if ((mutable_bound != row.end()) != (next != size)
          || (const_bound != view.end()) != (next != size))
        return false;
      if (next != size && (mutable_bound.index() != next
                           || const_bound.index() != next))
        return false;
    }
    return row.lower_bound(size) == row.end()
      && view.lower_bound(view.end(), size) == view.end();
  };
  for (dimension_type key = size; key-- > 0; ) {
    if (key % 3 != 0) {
      values[key] = Coefficient(-static_cast<int>(key - key / 3));
      row.insert(row.begin(), key, values[key]);
    }
    if ((key % 8 == 0 || key == size - 1) && !check_queries())
      return false;
  }
  for (dimension_type key = 0; key != size; ++key) {
    row.reset(key);
    values[key] = 0;
    if ((key % 8 == 0 || key == size - 1) && !check_queries())
      return false;
  }
  for (dimension_type key = 0; key < size; key += 5) {
    values[key] = static_cast<int>(key / 5) + 1;
    row.insert(row.end(), key, values[key]);
  }
  return check_queries();
}

/*! Checks coordinate association across tree size changes.
    @verifies PPL-SPEC-000294 Checks coordinate association across tree size changes.
*/
bool
sparse_zero_shift_and_full_delete_at_tree_size_boundaries() {
  for (dimension_type size : {dimension_type(1), dimension_type(7),
                              dimension_type(15), dimension_type(31),
                              dimension_type(63), dimension_type(127)}) {
    Sparse_Row row(size);
    std::vector<Coefficient> values(size);
    for (dimension_type i = 0; i != size; ++i)
      row[i] = values[i] = static_cast<int>(i) + 1;
    row.add_zeroes_and_shift(0, 0);
    row.add_zeroes_and_shift(0, size);
    if (!check_row_values(row, values))
      return false;
    // Delete every interior point, not just an already absent coefficient.
    while (values.size() > 1) {
      const dimension_type position = values.size() / 2;
      row.delete_element_and_shift(position);
      values.erase(values.begin() + static_cast<std::ptrdiff_t>(position));
      if (!check_row_values(row, values))
        return false;
    }
    row.delete_element_and_shift(0);
    if (!check_row_values(row, {}) || row.begin() != row.end())
      return false;
    row.resize(3);
    row[2] = 17;
    if (!check_row_values(row, {0, 0, 17}))
      return false;
  }
  return true;
}


/*!
  \brief Capture row diagnostics without changing caller stream ownership.
  @verifies PPL-SPEC-001628
*/
class Scoped_Row_Diagnostic {
  std::streambuf* original;
public:
  /*!
    \brief Capture row diagnostics without changing caller stream ownership.
    \param output Stream receiving the controlled output.
    @verifies PPL-SPEC-001628
  */
  explicit Scoped_Row_Diagnostic(std::ostream& output)
    : original(std::cerr.rdbuf(output.rdbuf())) {
  }
  /*!
    \brief Capture row diagnostics without changing caller stream ownership.
    @verifies PPL-SPEC-001628
  */
  ~Scoped_Row_Diagnostic() {
    std::cerr.rdbuf(original);
  }
};

/*!
  \brief Check sparse row diagnostics preserve the logical vector.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001628
*/
bool
sparse_row_default_diagnostics_preserve_coefficients() {
  Sparse_Row row(6);
  row[0] = 7;
  row[2] = -3;
  row[5] = 0;
  std::ostringstream machine;
  {
    Scoped_Row_Diagnostic capture(machine);
    row.ascii_dump();
  }
  Sparse_Row restored(1);
  restored[0] = 99;
  std::istringstream input(machine.str());
  if (!restored.ascii_load(input) || restored.size() != 6 || !restored.OK()) {
    return false;
  }
  for (dimension_type i = 0; i != 6; ++i) {
    const Coefficient expected = i == 0 ? 7 : i == 2 ? -3 : 0;
    if (restored.get(i) != expected || row.get(i) != expected) {
      return false;
    }
  }
  std::ostringstream human;
  {
    Scoped_Row_Diagnostic capture(human);
    row.print();
  }
  return human.str().find("No user level output operator defined")
           != std::string::npos
    && human.str().find("Sparse_Row") != std::string::npos && row.OK();
}


/*!
  \brief Check sized sparse copies retain independent coefficient ownership.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
sparse_capacity_copy_coefficients_remain_independently_owned() {
  const std::vector<Coefficient> values = {0, 11, 0, -7, 0, 13, 0};
  Sparse_Row donor = literal_sparse_row(values);
  donor.insert(0, Coefficient(0));
  donor.insert(4, Coefficient(0));
  for (dimension_type capacity : {dimension_type(7), dimension_type(12),
                                  dimension_type(31)}) {
    Sparse_Row copied(donor, capacity);
    if (!check_row_values(copied, values))
      return false;
    copied[1] = -101;
    copied.reset(3);
    if (!check_row_values(copied, {0, -101, 0, 0, 0, 13, 0})
        || !check_row_values(donor, values))
      return false;
  }
  return check_row_values(donor, values);
}

/*!
  \brief Check sized sparse copies retain independent coefficient ownership.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
sparse_sized_copies_truncate_at_each_literal_prefix() {
  const std::vector<Coefficient> values = {0, 11, 0, -7, 0, 13, 0};
  Sparse_Row donor = literal_sparse_row(values);
  donor.insert(0, Coefficient(0));
  donor.insert(4, Coefficient(0));
  for (dimension_type size : {dimension_type(0), dimension_type(1),
                              dimension_type(3), dimension_type(5),
                              dimension_type(7)}) {
    Sparse_Row copied(donor, size, size + 3);
    std::vector<Coefficient> expected(values.begin(), values.begin() + size);
    if (!check_row_values(copied, expected))
      return false;
    copied.resize(9);
    expected.resize(9);
    if (!check_row_values(copied, expected)
        || !check_row_values(donor, values))
      return false;
  }
  return true;
}

/*!
  \brief Check sized sparse copies retain independent coefficient ownership.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
sparse_sized_copies_extend_with_independent_zero_coordinates() {
  const std::vector<Coefficient> values = {5, 0, -11, 0, 0, 17};
  Sparse_Row donor = literal_sparse_row(values);
  donor.insert(1, Coefficient(0));
  for (dimension_type size : {dimension_type(7), dimension_type(10),
                              dimension_type(17)}) {
    Sparse_Row copied(donor, size, size + 2);
    std::vector<Coefficient> expected(values);
    expected.resize(size);
    if (!check_row_values(copied, expected))
      return false;
    copied[size - 1] = -19;
    expected.back() = -19;
    donor[0] = 23;
    if (!check_row_values(copied, expected)
        || !check_row_values(donor, {23, 0, -11, 0, 0, 17}))
      return false;
    donor[0] = 5;
  }
  return true;
}

/*!
  \brief Check sparse row copies and assignments remain independent through
    reuse.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000285
*/
bool
sparse_empty_copy_capacity_and_dimension_recovery() {
  const Sparse_Row donor;
  Sparse_Row empty_copy(donor, 0);
  Sparse_Row zero_copy(donor, 0, 0);
  Sparse_Row enlarged(donor, 8, 11);
  if (!check_row_values(empty_copy, {})
      || !check_row_values(zero_copy, {})
      || !check_row_values(enlarged, std::vector<Coefficient>(8)))
    return false;
  empty_copy.resize(5);
  zero_copy.resize(3);
  empty_copy[4] = 31;
  zero_copy[0] = -37;
  enlarged[6] = 41;
  return check_row_values(empty_copy, {0, 0, 0, 0, 31})
    && check_row_values(zero_copy, {-37, 0, 0})
    && check_row_values(enlarged, {0, 0, 0, 0, 0, 0, 41, 0})
    && check_row_values(donor, {});
}

/*!
  \brief Check sparse row copies and assignments remain independent through
    reuse.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000285
*/
bool
sparse_assignment_replaces_owned_values_and_reuses_empty_donors() {
  const Sparse_Row donor = literal_sparse_row({0, -7, 0, 11, 0, 13});
  Sparse_Row assigned = literal_sparse_row({19, 0, -23});
  assigned = donor;
  if (!check_row_values(assigned, {0, -7, 0, 11, 0, 13}))
    return false;
  assigned[1] = 29;
  assigned.reset(5);
  if (!check_row_values(donor, {0, -7, 0, 11, 0, 13}))
    return false;
  const Sparse_Row empty(9);
  assigned = empty;
  if (!check_row_values(assigned, std::vector<Coefficient>(9)))
    return false;
  assigned[8] = -31;
  return check_row_values(assigned, {0, 0, 0, 0, 0, 0, 0, 0, -31})
    && check_row_values(empty, std::vector<Coefficient>(9))
    && check_row_values(donor, {0, -7, 0, 11, 0, 13});
}

/*!
  \brief Check sparse cursor assignment establishes a live stored position.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000290
*/
bool
sparse_default_mutable_cursor_is_assigned_before_observation() {
  Sparse_Row row = literal_sparse_row({0, 5, 0, -7, 0, 0, 11});
  Sparse_Row::iterator cursor;
  // A default cursor is only assigned or destroyed, never observed.
  cursor = row.begin();
  if (cursor == row.end() || cursor.index() != 1 || *cursor != 5)
    return false;
  Sparse_Row::iterator other = row.find(6);
  cursor.m_swap(other);
  if (cursor.index() != 6 || *cursor != 11
      || other.index() != 1 || *other != 5)
    return false;
  *cursor = -13;
  cursor = row.end();
  if (cursor != row.end())
    return false;
  cursor = row.find(3);
  Sparse_Row::iterator snapshot(cursor);
  ++cursor;
  if (snapshot.index() != 3 || *snapshot != -7
      || cursor.index() != 6 || *cursor != -13)
    return false;
  const Sparse_Row::iterator stable(snapshot);
  return *stable == -7 && check_row_values(row, {0, 5, 0, -7, 0, 0, -13});
}

/*!
  \brief Check sparse cursor assignment establishes a live stored position.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000290
*/
bool
sparse_default_const_cursor_accepts_live_assignment_and_swap() {
  Sparse_Row row = literal_sparse_row({0, 5, 0, -7, 0, 0, 11});
  const Sparse_Row& view = row;
  Sparse_Row::const_iterator cursor;
  cursor = row.find(3);
  if (cursor == view.end() || cursor.index() != 3 || *cursor != -7)
    return false;
  Sparse_Row::const_iterator other;
  other = view.find(6);
  cursor.m_swap(other);
  if (cursor.index() != 6 || *cursor != 11
      || other.index() != 3 || *other != -7)
    return false;
  cursor = view.end();
  --cursor;
  const Sparse_Row::const_iterator snapshot(cursor);
  if (cursor.index() != 6 || *cursor != 11
      || snapshot.index() != 6 || *snapshot != 11)
    return false;
  cursor = view.begin();
  return cursor.index() == 1 && *cursor == 5
    && check_row_values(view, {0, 5, 0, -7, 0, 0, 11});
}

/*! Checks live owner identity of cached end references.
    @verifies PPL-SPEC-000290 Checks live owner identity of cached end references.
*/
bool
sparse_cached_end_references_follow_only_their_live_owner() {
  Sparse_Row donor = literal_sparse_row({0, 5, 0, -7, 0, 0, 11, 0});
  Sparse_Row copied(donor);
  const Sparse_Row& donor_view = donor;
  const Sparse_Row& copied_view = copied;
  const Sparse_Row::iterator& mutable_end = donor.end();
  const Sparse_Row::const_iterator& const_end = donor_view.end();
  const Sparse_Row::const_iterator& copied_end = copied_view.end();
  donor.insert(7, Coefficient(13));
  donor.reset(1);
  if (&mutable_end != &donor.end() || &const_end != &donor_view.end()
      || donor.find(1) != mutable_end
      || copied_view.find(7) != copied_end
      || !check_row_values(copied, {0, 5, 0, -7, 0, 0, 11, 0}))
    return false;
  donor.clear();
  if (donor.begin() != mutable_end || donor_view.begin() != const_end
      || copied_view.find(1) == copied_end)
    return false;
  donor.insert(2, Coefficient(-17));
  return donor_view.find(7) == const_end
    && donor.find(2) != mutable_end
    && copied_view.find(7) == copied_end
    && check_row_values(donor, {0, 0, -17, 0, 0, 0, 0, 0})
    && check_row_values(copied, {0, 5, 0, -7, 0, 0, 11, 0});
}

/*!
  @verifies PPL-SPEC-000297
*/
struct Sparse_Storage_Product {
  /*!
    @verifies PPL-SPEC-000297
  */
  void operator()(Coefficient& x,
                  Coefficient_traits::const_reference y) const {
    x *= y;
  }
};

/*!
  @verifies PPL-SPEC-000297
*/
struct Sparse_Storage_Zero {
  /*!
    @verifies PPL-SPEC-000297
  */
  void operator()(Coefficient& x) const {
    x = 0;
  }
  /*!
    @verifies PPL-SPEC-000297
  */
  void operator()(Coefficient& x,
                  Coefficient_traits::const_reference) const {
    x = 0;
  }
};

/*! Checks support-aware product cancellation and right suffixes.
    @verifies PPL-SPEC-000297 Checks support-aware product cancellation and right suffixes.
*/
bool
sparse_first_support_product_erases_zero_right_tail() {
  Sparse_Row left = literal_sparse_row({0, 2, 0, 0, -5, 0, 0, 7});
  const Sparse_Row right = literal_sparse_row({0, -3, 0, 0, 0, 0, 0, 0});
  left.combine_needs_first(right, Sparse_Storage_Zero(),
                           Sparse_Storage_Product());
  return check_row_values(left, {0, -6, 0, 0, 0, 0, 0, 0})
    && check_row_values(right, {0, -3, 0, 0, 0, 0, 0, 0});
}

/*! Checks callback algebra on unmatched left suffixes.
    @verifies PPL-SPEC-000297 Checks callback algebra on unmatched left suffixes.
*/
bool
sparse_general_product_erases_unmatched_left_suffix() {
  Sparse_Row left = literal_sparse_row({0, 2, 0, 0, -5, 0, 0, 7});
  const Sparse_Row right = literal_sparse_row({0, -3, 0, 0, 0, 0, 0, 0});
  left.combine(right, Sparse_Storage_Zero(), Sparse_Storage_Product(),
                Sparse_Storage_Zero());
  return check_row_values(left, {0, -6, 0, 0, 0, 0, 0, 0})
    && check_row_values(right, {0, -3, 0, 0, 0, 0, 0, 0});
}

/*! Checks callback algebra on unmatched right suffixes.
    @verifies PPL-SPEC-000297 Checks callback algebra on unmatched right suffixes.
*/
bool
sparse_general_product_erases_unmatched_right_suffix() {
  Sparse_Row left = literal_sparse_row({0, 2, 0, 0, 0, 0, 0, 0});
  const Sparse_Row right = literal_sparse_row({0, -3, 0, 0, -5, 0, 0, 7});
  left.combine(right, Sparse_Storage_Zero(), Sparse_Storage_Product(),
                Sparse_Storage_Zero());
  return check_row_values(left, {0, -6, 0, 0, 0, 0, 0, 0})
    && check_row_values(right, {0, -3, 0, 0, -5, 0, 0, 7});
}

/*!
  \brief Check disjoint sparse supports have an exact zero scalar product.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000567
*/
bool
sparse_general_product_of_disjoint_supports_is_zero() {
  Sparse_Row left = literal_sparse_row({0, 2, 0, 0, 0, -5, 0, 0});
  const Sparse_Row right = literal_sparse_row({0, 0, 0, -3, 0, 0, 0, 7});
  left.combine(right, Sparse_Storage_Zero(), Sparse_Storage_Product(),
                Sparse_Storage_Zero());
  return check_row_values(left, std::vector<Coefficient>(8))
    && check_row_values(right, {0, 0, 0, -3, 0, 0, 0, 7});
}

} // namespace

BEGIN_MAIN
  DO_TEST(sparse_row_resize_changes_logical_dimension);
  DO_TEST(sparse_row_iterators_visit_stored_coefficients);
  DO_TEST(sparse_row_reset_single_and_half_open_ranges);
  DO_TEST(sparse_row_swap_coefficients_transfers_stored_zero_state);
  DO_TEST(combine_sparse_rows_over_first_support);
  DO_TEST(combine_sparse_row_with_itself);
  DO_TEST(combine_sparse_rows_with_distinct_support_callbacks);
  DO_TEST(sparse_row_lower_bounds_with_hinted_and_const_iterators);
  DO_TEST(construct_sparse_row_from_dense_zero_and_nonzero_entries);
  DO_TEST(construct_larger_dense_row_from_sparse_source);
  DO_TEST(mixed_dense_sparse_combination_without_common_first_entry);
  DO_TEST(mixed_dense_sparse_combination_with_common_first_entry);
  DO_TEST(row_reset_windows_and_clear);
  DO_TEST(row_insert_delete_shift_history);
  DO_TEST(row_const_and_hinted_hole_queries);
  DO_TEST(row_distinct_addition_merge);
  DO_TEST(row_first_support_filter_and_tails);
  DO_TEST(row_second_support_addition_and_tails);
  DO_TEST(row_explicit_zero_equality_and_dimensions);
  DO_TEST(row_dense_sparse_swap_history);
  DO_TEST(row_normalization_resize_and_reuse);
  DO_TEST(sized_dense_sparse_prefixes_and_empty_copies);
  DO_TEST(row_reset_singleton_range_to_end);
  DO_TEST(row_reset_full_range_to_end);
  DO_TEST(row_reset_nonempty_suffix_to_end);
  DO_TEST(row_whole_combination_disjoint_support_and_tails);
  DO_TEST(row_whole_combination_overlap_and_cancellation);
  DO_TEST(row_whole_combination_empty_destination);
  DO_TEST(row_fast_swap_preserves_live_coefficient_iterators);
  DO_TEST(sparse_ascii_replacement_retains_explicit_zeroes);
  DO_TEST(sparse_hinted_queries_through_growth_and_compaction);
  DO_TEST(sparse_zero_shift_and_full_delete_at_tree_size_boundaries);
  DO_TEST(sparse_row_default_diagnostics_preserve_coefficients);
  DO_TEST(sparse_capacity_copy_coefficients_remain_independently_owned);
  DO_TEST(sparse_sized_copies_truncate_at_each_literal_prefix);
  DO_TEST(sparse_sized_copies_extend_with_independent_zero_coordinates);
  DO_TEST(sparse_empty_copy_capacity_and_dimension_recovery);
  DO_TEST(sparse_assignment_replaces_owned_values_and_reuses_empty_donors);
  DO_TEST(sparse_default_mutable_cursor_is_assigned_before_observation);
  DO_TEST(sparse_default_const_cursor_accepts_live_assignment_and_swap);
  DO_TEST(sparse_cached_end_references_follow_only_their_live_owner);
  DO_TEST(sparse_first_support_product_erases_zero_right_tail);
  DO_TEST(sparse_general_product_erases_unmatched_left_suffix);
  DO_TEST(sparse_general_product_erases_unmatched_right_suffix);
  DO_TEST(sparse_general_product_of_disjoint_supports_is_zero);
END_MAIN
