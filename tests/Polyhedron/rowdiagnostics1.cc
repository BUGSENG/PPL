/* Test public row size diagnostics without invalidating row storage.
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
#include "DB_Row_defs.hh"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
class Diagnostic_Capture {
  std::streambuf* previous;

public:
  /* @verifies PPL-SPEC-000303
     @verifies PPL-SPEC-000659 */
  explicit Diagnostic_Capture(std::ostream& destination)
    : previous(std::cerr.rdbuf(destination.rdbuf())) {
  }

  /* @verifies PPL-SPEC-000303
     @verifies PPL-SPEC-000659 */
  ~Diagnostic_Capture() {
    std::cerr.rdbuf(previous);
  }
};

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
std::string
size_diagnostic(const char* name, dimension_type actual,
                dimension_type claimed) {
  std::ostringstream expected;
#ifndef NDEBUG
  if (actual != claimed) {
    expected << name << " size mismatch: is " << actual << ", should be "
             << claimed << ".\n";
  }
#else  // defined(NDEBUG)
  PPL_USED(name);
  PPL_USED(actual);
  PPL_USED(claimed);
#endif // !defined(NDEBUG)
  return expected.str();
}

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
bool
dense_values(const Dense_Row& row, dimension_type capacity,
             const std::vector<int>& literal) {
  if (row.size() != literal.size() || !row.OK()) {
    return false;
  }
  memory_size_type coefficient_bytes = 0;
  for (dimension_type i = 0; i != literal.size(); ++i) {
    if (row[i] != literal[i]) {
      return false;
    }
    coefficient_bytes += external_memory_in_bytes(row[i]);
  }
  return row.external_memory_in_bytes() ==
         capacity * sizeof(Coefficient) + coefficient_bytes;
}

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
bool
dense_query(Dense_Row& row, dimension_type capacity,
            const std::vector<int>& literal, dimension_type claimed) {
  if (!dense_values(row, capacity, literal)) {
    return false;
  }
  // Mutable subscript exposes storage; the const accessor may return a value.
  const Coefficient* const first = literal.empty() ? nullptr : &row[0];
  const memory_size_type bytes = row.external_memory_in_bytes();
  std::ostringstream diagnostic;
  bool accepted;
  {
    Diagnostic_Capture capture(diagnostic);
    accepted = row.OK(claimed);
  }
  const bool expected = claimed == literal.size();
  return accepted == expected &&
         diagnostic.str() ==
           size_diagnostic("Dense_Row", literal.size(), claimed) &&
         dense_values(row, capacity, literal) &&
         row.external_memory_in_bytes() == bytes &&
         (literal.empty() || &row[0] == first);
}

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
bool
dense_queries(Dense_Row& row, dimension_type capacity,
              const std::vector<int>& literal) {
  return dense_query(row, capacity, literal, literal.size()) &&
         dense_query(row, capacity, literal, literal.size() + 1) &&
         dense_query(row, capacity, literal, literal.empty() ? 9 : 0);
}

/*!
  \brief Check dense empty queries preserve unallocated and reserved storage.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000303
  @verifies PPL-SPEC-000659
*/
bool
dense_empty_queries_preserve_unallocated_and_reserved_storage() {
  Dense_Row unallocated;
  Dense_Row reserved(0, 6);
  return dense_queries(unallocated, 0, {}) && dense_queries(reserved, 6, {});
}

/*!
  \brief Check dense copy shrink and regrowth queries preserve literal
  values.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000303
  @verifies PPL-SPEC-000659
*/
bool
dense_copy_shrink_and_regrowth_queries_preserve_literal_values() {
  Dense_Row row(4, 6);
  const std::vector<int> initial = {7, -4, 0, 11};
  for (dimension_type i = 0; i != initial.size(); ++i) {
    row[i] = initial[i];
  }
  Dense_Row copy(row, 8);
  if (!dense_queries(row, 6, initial) || !dense_queries(copy, 8, initial)) {
    return false;
  }

  row.shrink(2);
  if (!dense_queries(row, 6, {7, -4})) {
    return false;
  }
  row.expand_within_capacity(4);
  if (!dense_queries(row, 6, {7, -4, 0, 0})) {
    return false;
  }

  copy.shrink(0);
  if (!dense_queries(copy, 8, {})) {
    return false;
  }
  copy.expand_within_capacity(3);
  if (!dense_queries(copy, 8, {0, 0, 0})) {
    return false;
  }
  copy[1] = -9;
  return dense_queries(copy, 8, {0, -9, 0}) &&
         dense_queries(row, 6, {7, -4, 0, 0});
}

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
typedef Checked_Number<int, Extended_Number_Policy> Number;
/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
typedef DB_Row<Number> Checked_Row;

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
struct Entry {
  bool infinite;
  int value;
};

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
bool
checked_values(const Checked_Row& row, dimension_type capacity,
               const std::vector<Entry>& literal) {
  if (row.size() != literal.size() || !row.OK(literal.size(), capacity)) {
    return false;
  }
  for (dimension_type i = 0; i != literal.size(); ++i) {
    if (literal[i].infinite ? !is_plus_infinity(row[i])
                            : row[i] != literal[i].value) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
bool
checked_query(const Checked_Row& row, dimension_type capacity,
              const std::vector<Entry>& literal, dimension_type claimed) {
  if (!checked_values(row, capacity, literal)) {
    return false;
  }
  const Number* const first = literal.empty() ? nullptr : &row[0];
  const memory_size_type bytes = row.external_memory_in_bytes(capacity);
  std::ostringstream diagnostic;
  bool accepted;
  {
    Diagnostic_Capture capture(diagnostic);
    // The actual positive allocation capacity is always supplied unchanged;
    // only the independently claimed element count may be wrong.
    accepted = row.OK(claimed, capacity);
  }
  const bool expected = claimed == literal.size();
  return accepted == expected &&
         diagnostic.str() ==
           size_diagnostic("DB_Row", literal.size(), claimed) &&
         checked_values(row, capacity, literal) &&
         row.external_memory_in_bytes(capacity) == bytes &&
         (literal.empty() || &row[0] == first);
}

/* @verifies PPL-SPEC-000303
   @verifies PPL-SPEC-000659 */
bool
checked_queries(const Checked_Row& row, dimension_type capacity,
                const std::vector<Entry>& literal) {
  return checked_query(row, capacity, literal, literal.size()) &&
         checked_query(row, capacity, literal, literal.size() + 1) &&
         checked_query(row, capacity, literal, literal.empty() ? 9 : 0);
}

/*!
  \brief Check checked empty queries distinguish claims with known actual
  capacity.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000303
  @verifies PPL-SPEC-000659
*/
bool
checked_empty_queries_distinguish_claims_with_known_actual_capacity() {
  // A preconstructed DB_Row cannot be queried. These rows are fully
  // constructed with positive capacities on every configured array layout.
  Checked_Row row(0, 6);
  Checked_Row copy(row, 8);
  return checked_queries(row, 6, {}) && checked_queries(copy, 8, {});
}

/*!
  \brief Check checked copy shrink and regrowth queries preserve literal
  values.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000303
  @verifies PPL-SPEC-000659
*/
bool
checked_copy_shrink_and_regrowth_queries_preserve_literal_values() {
  Checked_Row row(4, 6);
  assign_r(row[0], 7, ROUND_NOT_NEEDED);
  assign_r(row[1], -4, ROUND_NOT_NEEDED);
  assign_r(row[3], 11, ROUND_NOT_NEEDED);
  const std::vector<Entry> initial = {
    {false, 7}, {false, -4}, {true, 0}, {false, 11}};
  Checked_Row copy(row, 8);
  if (!checked_queries(row, 6, initial) ||
      !checked_queries(copy, 8, initial)) {
    return false;
  }

  row.shrink(2);
  if (!checked_queries(row, 6, {{false, 7}, {false, -4}})) {
    return false;
  }
  row.expand_within_capacity(4);
  const std::vector<Entry> regrown = {
    {false, 7}, {false, -4}, {true, 0}, {true, 0}};
  if (!checked_queries(row, 6, regrown)) {
    return false;
  }

  copy.shrink(0);
  if (!checked_queries(copy, 8, {})) {
    return false;
  }
  copy.expand_within_capacity(3);
  if (!checked_queries(copy, 8, {{true, 0}, {true, 0}, {true, 0}})) {
    return false;
  }
  assign_r(copy[1], -9, ROUND_NOT_NEEDED);
  return checked_queries(copy, 8, {{true, 0}, {false, -9}, {true, 0}}) &&
         checked_queries(row, 6, regrown);
}

} // namespace

BEGIN_MAIN
DO_TEST(dense_empty_queries_preserve_unallocated_and_reserved_storage);
DO_TEST(dense_copy_shrink_and_regrowth_queries_preserve_literal_values);
DO_TEST(checked_empty_queries_distinguish_claims_with_known_actual_capacity);
DO_TEST(checked_copy_shrink_and_regrowth_queries_preserve_literal_values);
END_MAIN
