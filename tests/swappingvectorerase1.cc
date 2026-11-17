/* Test single-element erase of owned swapping-vector rows.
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
#include "Swapping_Vector_inlines.hh"
#include <array>

namespace {

/*!
  @verifies PPL-SPEC-000588
*/
using Literal_Row = std::array<int, 2>;
/*!
  @verifies PPL-SPEC-000588
*/
using Rows = Swapping_Vector<Dense_Row>;

/*!
  @verifies PPL-SPEC-000588
*/
void
append(Rows& rows, const Literal_Row& values) {
  Dense_Row row(2);
  row[0] = values[0];
  row[1] = values[1];
  rows.push_back(row);
}

/*!
  @verifies PPL-SPEC-000588
*/
void
fill(Rows& rows) {
  append(rows, {{10, -1}});
  append(rows, {{20, 3}});
  append(rows, {{30, -5}});
}

/*!
  @verifies PPL-SPEC-000588
*/
bool
matches(const Dense_Row& row, const Literal_Row& values) {
  return row.OK() && row.size() == values.size() && row[0] == values[0] &&
         row[1] == values[1];
}

/*! @verifies PPL-SPEC-000588 Checks prefix removal and its exact shifted
 * successor.
 */
bool
first_erase_returns_the_new_first_row() {
  Rows rows;
  fill(rows);
  const Rows::iterator result = rows.erase(rows.begin());
  return rows.size() == 2 && result == rows.begin() &&
         matches(*result, {{20, 3}}) && matches(rows[1], {{30, -5}});
}

/*! @verifies PPL-SPEC-000588 Checks ordered surviving rows and the middle
 * continuation position.
 */
bool
middle_erase_returns_the_shifted_successor() {
  Rows rows;
  fill(rows);
  const Rows::iterator result = rows.erase(rows.begin() + 1);
  return rows.size() == 2 && result == rows.begin() + 1 &&
         matches(rows[0], {{10, -1}}) && matches(*result, {{30, -5}});
}

/*! @verifies PPL-SPEC-000588 Checks suffix removal and returned end.
 */
bool
last_erase_returns_end_and_preserves_the_prefix() {
  Rows rows;
  fill(rows);
  const Rows::iterator result = rows.erase(rows.begin() + 2);
  return rows.size() == 2 && result == rows.end() &&
         matches(rows[0], {{10, -1}}) && matches(rows[1], {{20, 3}});
}

/*! @verifies PPL-SPEC-000588 Checks complete singleton removal and owner
 * reuse.
 */
bool
singleton_erase_returns_empty_end_and_allows_reuse() {
  Rows rows;
  append(rows, {{-7, 11}});
  {
    const Rows::iterator result = rows.erase(rows.begin());
    if (!rows.empty() || rows.size() != 0 || result != rows.end()) {
      return false;
    }
  }
  // No erased iterator or borrowed row survives this append.
  append(rows, {{41, -17}});
  return rows.size() == 1 && matches(rows[0], {{41, -17}});
}

} // namespace

BEGIN_MAIN
DO_TEST(first_erase_returns_the_new_first_row);
DO_TEST(middle_erase_returns_the_shifted_successor);
DO_TEST(last_erase_returns_end_and_preserves_the_prefix);
DO_TEST(singleton_erase_returns_empty_end_and_allows_reuse);
END_MAIN
