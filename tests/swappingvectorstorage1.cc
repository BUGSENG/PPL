/* Test owned row-vector fill, resizing and range-erasure histories.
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
#include "Swapping_Vector_defs.hh"
#include <initializer_list>

namespace {

/* @verifies PPL-SPEC-000583
   @verifies PPL-SPEC-000584
   @verifies PPL-SPEC-000586
   @verifies PPL-SPEC-000589
   @verifies PPL-SPEC-000590 */
using Rows = Swapping_Vector<Dense_Row>;

/* @verifies PPL-SPEC-000583
   @verifies PPL-SPEC-000584
   @verifies PPL-SPEC-000586
   @verifies PPL-SPEC-000589
   @verifies PPL-SPEC-000590 */
Dense_Row
make_row(std::initializer_list<int> values) {
  Dense_Row result(values.size());
  dimension_type i = 0;
  for (int value : values) {
    result[i++] = value;
  }
  return result;
}

/* @verifies PPL-SPEC-000583
   @verifies PPL-SPEC-000584
   @verifies PPL-SPEC-000586
   @verifies PPL-SPEC-000589
   @verifies PPL-SPEC-000590 */
bool
matches(const Dense_Row& row, std::initializer_list<int> expected) {
  if (!row.OK() || row.size() != expected.size()) {
    return false;
  }
  dimension_type i = 0;
  for (int value : expected) {
    if (row[i++] != value) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000583
   @verifies PPL-SPEC-000584
   @verifies PPL-SPEC-000586
   @verifies PPL-SPEC-000589
   @verifies PPL-SPEC-000590 */
bool
matches(const Rows& rows,
        std::initializer_list<std::initializer_list<int>> expected) {
  if (rows.size() != expected.size()) {
    return false;
  }
  Rows::const_iterator cursor = rows.begin();
  for (const auto& row : expected) {
    if (cursor == rows.end() || !matches(*cursor, row)) {
      return false;
    }
    ++cursor;
  }
  return cursor == rows.end();
}

/*!
  \brief Check fill construction and const back keep independent rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
*/
bool
fill_construction_and_const_back_keep_independent_rows() {
  Dense_Row donor = make_row({-7, 0, 11});
  Rows empty(0, donor);
  Rows rows(3, donor);
  if (!empty.empty() ||
      !matches(rows, {{-7, 0, 11}, {-7, 0, 11}, {-7, 0, 11}})) {
    return false;
  }

  // The fill donor is a live object external to this vector throughout.
  donor[0] = 19;
  if (!matches(donor, {19, 0, 11}) ||
      !matches(rows, {{-7, 0, 11}, {-7, 0, 11}, {-7, 0, 11}})) {
    return false;
  }
  {
    const Rows& readable = rows;
    const Dense_Row& borrowed = readable.back();
    if (&borrowed != &readable[2] || &rows.back() != &rows[2]) {
      return false;
    }
    rows.back()[1] = -23;
    if (!matches(borrowed, {-7, -23, 11})) {
      return false;
    }
  }
  return matches(rows, {{-7, 0, 11}, {-7, 0, 11}, {-7, -23, 11}}) &&
         matches(donor, {19, 0, 11});
}

/*!
  \brief Check external fill resize preserves prefix and fills only new rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
*/
bool
external_fill_resize_preserves_prefix_and_fills_only_new_rows() {
  Dense_Row initial = make_row({3, 5});
  Dense_Row grown = make_row({-4, 6, 9});
  Dense_Row regrown = make_row({8, -3, 1});
  Rows rows(2, initial);
  rows[0][0] = -2;
  rows[0][1] = 7;
  rows.resize(7, grown);
  if (!matches(rows, {{-2, 7},
                      {3, 5},
                      {-4, 6, 9},
                      {-4, 6, 9},
                      {-4, 6, 9},
                      {-4, 6, 9},
                      {-4, 6, 9}})) {
    return false;
  }

  grown[1] = 41;
  rows.resize(3, regrown);
  if (!matches(rows, {{-2, 7}, {3, 5}, {-4, 6, 9}})) {
    return false;
  }
  rows.resize(6, regrown);
  if (!matches(
        rows,
        {{-2, 7}, {3, 5}, {-4, 6, 9}, {8, -3, 1}, {8, -3, 1}, {8, -3, 1}})) {
    return false;
  }
  regrown[0] = 29;
  rows.resize(6, regrown);
  if (!matches(
        rows,
        {{-2, 7}, {3, 5}, {-4, 6, 9}, {8, -3, 1}, {8, -3, 1}, {8, -3, 1}})) {
    return false;
  }

  rows.resize(0, regrown);
  if (!rows.empty()) {
    return false;
  }
  rows.resize(2, regrown);
  return matches(rows, {{29, -3, 1}, {29, -3, 1}}) &&
         matches(initial, {3, 5}) && matches(grown, {-4, 41, 9}) &&
         matches(regrown, {29, -3, 1});
}

/*!
  \brief Check owned copies assignment and swaps preserve distinct snapshots.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
*/
bool
owned_copies_assignment_and_swaps_preserve_distinct_snapshots() {
  Dense_Row donor = make_row({2, -5});
  Rows original(3, donor);
  original[1][0] = 13;
  original[2][1] = -17;
  Rows copied(original);
  Rows assigned;
  assigned = original;
  if (!matches(copied, {{2, -5}, {13, -5}, {2, -17}}) ||
      !matches(assigned, {{2, -5}, {13, -5}, {2, -17}})) {
    return false;
  }

  original[0][0] = 31;
  copied.back()[1] = 47;
  assigned[1][1] = -53;
  if (!matches(original, {{31, -5}, {13, -5}, {2, -17}}) ||
      !matches(copied, {{2, -5}, {13, -5}, {2, 47}}) ||
      !matches(assigned, {{2, -5}, {13, -53}, {2, -17}})) {
    return false;
  }

  Rows other;
  other.m_swap(copied);
  if (!copied.empty() || !matches(other, {{2, -5}, {13, -5}, {2, 47}})) {
    return false;
  }
  using std::swap;
  swap(other, assigned);
  return matches(other, {{2, -5}, {13, -53}, {2, -17}}) &&
         matches(assigned, {{2, -5}, {13, -5}, {2, 47}}) &&
         matches(original, {{31, -5}, {13, -5}, {2, -17}}) &&
         matches(donor, {2, -5});
}

/*!
  \brief Check range erase keeps literal order across prefix middle and tail.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
*/
bool
range_erase_keeps_literal_order_across_prefix_middle_and_tail() {
  Rows rows;
  for (int value : {10, 20, 30, 40, 50, 60, 70}) {
    Dense_Row external = make_row({value, -value});
    rows.push_back(external);
  }
  {
    const Rows::iterator result = rows.erase(rows.begin(), rows.begin() + 2);
    if (result != rows.begin() || !matches(*result, {30, -30}) ||
        !matches(rows,
                 {{30, -30}, {40, -40}, {50, -50}, {60, -60}, {70, -70}})) {
      return false;
    }
  }
  {
    const Rows::iterator result =
      rows.erase(rows.begin() + 1, rows.begin() + 3);
    if (result != rows.begin() + 1 || !matches(*result, {60, -60}) ||
        !matches(rows, {{30, -30}, {60, -60}, {70, -70}})) {
      return false;
    }
  }
  rows.erase(rows.begin() + 2, rows.end());
  if (!matches(rows, {{30, -30}, {60, -60}})) {
    return false;
  }
  {
    const Rows::iterator result =
      rows.erase(rows.begin() + 1, rows.begin() + 1);
    if (result != rows.begin() + 1 || !matches(*result, {60, -60}) ||
        !matches(rows, {{30, -30}, {60, -60}})) {
      return false;
    }
  }
  rows.erase(rows.begin(), rows.end());
  if (!rows.empty()) {
    return false;
  }

  Dense_Row refill = make_row({-11, 13, -17});
  rows.resize(2, refill);
  return matches(rows, {{-11, 13, -17}, {-11, 13, -17}}) &&
         matches(refill, {-11, 13, -17});
}

} // namespace

BEGIN_MAIN
DO_TEST(fill_construction_and_const_back_keep_independent_rows);
DO_TEST(external_fill_resize_preserves_prefix_and_fills_only_new_rows);
DO_TEST(owned_copies_assignment_and_swaps_preserve_distinct_snapshots);
DO_TEST(range_erase_keeps_literal_order_across_prefix_middle_and_tail);
END_MAIN
