/* Internal rectangular Boolean matrix contracts.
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

#include "ppl-config.h"
#include "Bit_Matrix_defs.hh"
#include "throw_on_allocation.hh"
#include <algorithm>
#include <array>
#include <climits>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000467
  @verifies PPL-SPEC-000470
  @verifies PPL-SPEC-000472
*/
struct Array {
  dimension_type columns;
  std::vector<std::vector<bool>> rows;

  /*!
    @verifies PPL-SPEC-000467
    @verifies PPL-SPEC-000470
    @verifies PPL-SPEC-000472
  */
  Array(dimension_type r = 0, dimension_type c = 0)
    : columns(c), rows(r, std::vector<bool>(c, false)) {
  }
};

/*!
  @verifies PPL-SPEC-000461
  @verifies PPL-SPEC-000462
  @verifies PPL-SPEC-000463
  @verifies PPL-SPEC-000465
  @verifies PPL-SPEC-000466
  @verifies PPL-SPEC-000467
  @verifies PPL-SPEC-000471
  @verifies PPL-SPEC-000472
  @verifies PPL-SPEC-000473
*/
Array
pattern(dimension_type r, dimension_type c, unsigned salt = 0) {
  Array result(r, c);
  for (dimension_type i = 0; i < r; ++i) {
    for (dimension_type j = 0; j < c; ++j) {
      result.rows[i][j] = ((i * 11 + j * 7 + salt) % 13 < 5);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000461
  @verifies PPL-SPEC-000462
  @verifies PPL-SPEC-000463
  @verifies PPL-SPEC-000465
  @verifies PPL-SPEC-000466
  @verifies PPL-SPEC-000467
  @verifies PPL-SPEC-000468
  @verifies PPL-SPEC-000469
  @verifies PPL-SPEC-000471
  @verifies PPL-SPEC-000472
  @verifies PPL-SPEC-000473
*/
Bit_Matrix
matrix_from(const Array& expected) {
  Bit_Matrix result(expected.rows.size(), expected.columns);
  for (dimension_type i = 0; i < expected.rows.size(); ++i) {
    for (dimension_type j = 0; j < expected.columns; ++j) {
      if (expected.rows[i][j]) {
        result[i].set(j);
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000467
  @verifies PPL-SPEC-000470
  @verifies PPL-SPEC-000472
*/
bool
matches(const Bit_Matrix& actual, const Array& expected) {
  if (!actual.OK() || actual.num_rows() != expected.rows.size() ||
      actual.num_columns() != expected.columns ||
      actual.total_memory_in_bytes() !=
        sizeof(Bit_Matrix) + actual.external_memory_in_bytes()) {
    return false;
  }
  memory_size_type row_bytes = 0;
  for (dimension_type i = 0; i < expected.rows.size(); ++i) {
    if (!actual[i].OK()) {
      return false;
    }
    row_bytes += actual[i].external_memory_in_bytes();
    for (dimension_type j = 0; j < expected.columns; ++j) {
      if (actual[i][j] != expected.rows[i][j]) {
        return false;
      }
    }
    if (actual[i].next(expected.columns) == ULONG_MAX) {
      if (actual[i][expected.columns]) {
        return false;
      }
    } else {
      return false;
    }
  }
  if (actual.external_memory_in_bytes() < row_bytes) {
    return false;
  }
  const memory_size_type vector_bytes =
    actual.external_memory_in_bytes() - row_bytes;
  return vector_bytes >= expected.rows.size() * sizeof(Bit_Row) &&
         vector_bytes % sizeof(Bit_Row) == 0;
}

/*!
  @verifies PPL-SPEC-000465
  @verifies PPL-SPEC-000466
*/
void
resize(Array& value, dimension_type r, dimension_type c) {
  value.rows.resize(r);
  for (auto& row : value.rows) {
    row.resize(c, false);
  }
  value.columns = c;
}

/*!
  @verifies PPL-SPEC-000467
*/
Array
transpose(const Array& value) {
  Array result(value.columns, value.rows.size());
  for (dimension_type i = 0; i < value.rows.size(); ++i) {
    for (dimension_type j = 0; j < value.columns; ++j) {
      result.rows[j][i] = value.rows[i][j];
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000472
*/
std::string
ascii(const Array& value) {
  std::ostringstream output;
  output << value.rows.size() << " x " << value.columns << '\n';
  for (const auto& row : value.rows) {
    for (bool bit : row) {
      output << int(bit) << ' ';
    }
    output << '\n';
  }
  return output.str();
}

/*! @verifies PPL-SPEC-000461 Checks exact rectangular values without PPL
   initialization.
    @verifies PPL-SPEC-000462 Checks independent extents and zero
   initialization.
    @verifies PPL-SPEC-000463 Checks independent copy/assignment lifetimes,
   rvalue copies and swaps.
    @verifies PPL-SPEC-000471 Checks shape-sensitive equality across
   allocation histories.
*/
bool
construction_ownership_and_equality() {
  const std::array<dimension_type, 4> heights{{0, 1, 3, 19}};
  const std::array<dimension_type, 5> widths{
    {0, 1, 2, GMP_NUMB_BITS - 1, GMP_NUMB_BITS + 3}};
  Bit_Matrix empty;
  if (!matches(empty, Array()) ||
      Bit_Matrix::max_num_rows() < heights.back()) {
    return false;
  }
  for (dimension_type r : heights) {
    for (dimension_type c : widths) {
      Bit_Matrix zeros(r, c);
      if (!matches(zeros, Array(r, c))) {
        return false;
      }
      const Array expected = pattern(r, c);
      Bit_Matrix original = matrix_from(expected), copy(original),
                 assigned(2, 7);
      Bit_Matrix& same = assigned;
      if (&(assigned = original) != &assigned ||
          &(assigned = same) != &assigned) {
        return false;
      }
      Bit_Matrix rvalue_copy(std::move(original));
      if (!matches(original, expected) || !matches(copy, expected) ||
          !matches(assigned, expected) || !matches(rvalue_copy, expected) ||
          original != copy || assigned != copy || !(copy == copy) ||
          copy != copy) {
        return false;
      }
      original.clear();
      if (!matches(copy, expected) || !matches(assigned, expected) ||
          !matches(rvalue_copy, expected)) {
        return false;
      }
      Bit_Matrix survivor;
      {
        Bit_Matrix source(copy);
        survivor = source;
      }
      if (!matches(survivor, expected)) {
        return false;
      }
      Bit_Matrix other = matrix_from(pattern(4, 5, 2));
      const Array other_expected = pattern(4, 5, 2);
      copy.m_swap(other);
      if (!matches(copy, other_expected) || !matches(other, expected)) {
        return false;
      }
      swap(copy, other);
      copy.m_swap(copy);
      swap(other, other);
      if (!matches(copy, expected) || !matches(other, other_expected)) {
        return false;
      }
      Bit_Matrix differently_allocated(r + 27, c + 31);
      differently_allocated.resize(r, c);
      differently_allocated = copy;
      if (differently_allocated != copy || !(copy == differently_allocated)) {
        return false;
      }
      if (c && r) {
        differently_allocated[0][0] ? differently_allocated[0].clear(0)
                                    : differently_allocated[0].set(0);
        if (differently_allocated == copy ||
            !(differently_allocated != copy)) {
          return false;
        }
      }
      Bit_Matrix more_rows(r + 1, c), more_columns(r, c + 1);
      if (copy == more_rows || copy == more_columns) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000464 Checks mutable and const borrowed rows within
   the matrix width.
    @verifies PPL-SPEC-000473 Checks explicit width-invalid rows and
   restoration before matrix reuse.
*/
bool
borrowed_rows_and_width_invariant() {
  const dimension_type width = 3 * GMP_NUMB_BITS + 9;
  Array expected(3, width);
  Bit_Matrix matrix(3, width);
  Bit_Row& borrowed = matrix[1];
  for (unsigned long bit :
       {0UL, 1UL, static_cast<unsigned long>(GMP_NUMB_BITS) - 1,
        static_cast<unsigned long>(GMP_NUMB_BITS) + 1, static_cast<unsigned long>(width) - 1}) {
    borrowed.set(bit);
    expected.rows[1][bit] = true;
  }
  const Bit_Matrix& view = matrix;
  if (&view[1] != &borrowed || !matches(view, expected)) {
    return false;
  }
  borrowed.set(width);
  if (matrix.OK()) {
    return false;
  }
  borrowed.clear(width);
  return matches(matrix, expected);
}

/*! @verifies PPL-SPEC-000465 Checks every retained coordinate through growth
   and truncation histories.
    @verifies PPL-SPEC-000466 Checks zero suffix removals, row removals and
   clear/rebuild behavior.
*/
bool
resizing_and_suffix_removal() {
  const std::array<dimension_type, 4> heights{{0, 1, 3, 17}};
  const std::array<dimension_type, 5> widths{
    {0, 1, 5, GMP_NUMB_BITS - 1, 2 * GMP_NUMB_BITS + 3}};
  for (dimension_type r : heights) {
    for (dimension_type c : widths) {
      for (dimension_type nr : heights) {
        for (dimension_type nc : widths) {
          Array expected = pattern(r, c, 3);
          Bit_Matrix matrix = matrix_from(expected);
          matrix.resize(nr, nc);
          resize(expected, nr, nc);
          if (!matches(matrix, expected)) {
            return false;
          }
          matrix.resize(r, c);
          resize(expected, r, c);
          if (!matches(matrix, expected)) {
            return false;
          }
        }
      }
    }
  }
  Array expected = pattern(5, GMP_NUMB_BITS + 11, 4);
  Bit_Matrix matrix = matrix_from(expected);
  matrix.resize(5, expected.columns + 12);
  resize(expected, 5, expected.columns + 12);
  matrix.remove_trailing_columns(0);
  matrix.remove_trailing_rows(0);
  matrix.remove_trailing_columns(12);
  resize(expected, 5, expected.columns - 12);
  matrix.remove_trailing_rows(3);
  resize(expected, 2, expected.columns);
  if (!matches(matrix, expected)) {
    return false;
  }
  for (dimension_type i = 0; i < matrix.num_rows(); ++i) {
    matrix[i].clear();
  }
  for (auto& row : expected.rows) {
    std::fill(row.begin(), row.end(), false);
  }
  matrix.remove_trailing_columns(matrix.num_columns());
  resize(expected, 2, 0);
  matrix.remove_trailing_rows(2);
  resize(expected, 0, 0);
  if (!matches(matrix, expected)) {
    return false;
  }
  matrix.resize(19, 37);
  matrix[18].set(36);
  matrix.clear();
  if (!matches(matrix, Array()) || matrix.external_memory_in_bytes() != 0) {
    return false;
  }
  matrix.resize(3, 2);
  return matches(matrix, Array(3, 2));
}

/*! @verifies PPL-SPEC-000467 Checks full transposed coordinate arrays, double
 * transpose and self-assignment.
 */
bool
transposition_and_aliases() {
  for (dimension_type r :
       {dimension_type(0), dimension_type(1), dimension_type(3),
        dimension_type(GMP_NUMB_BITS + 3)}) {
    for (dimension_type c :
         {dimension_type(0), dimension_type(1), dimension_type(5),
          dimension_type(2 * GMP_NUMB_BITS + 1)}) {
      const Array expected = pattern(r, c, 2),
                  transposed = transpose(expected);
      Bit_Matrix original = matrix_from(expected), result(2, 8);
      result.transpose_assign(original);
      if (!matches(result, transposed) || !matches(original, expected)) {
        return false;
      }
      original.transpose();
      if (!matches(original, transposed)) {
        return false;
      }
      original.transpose();
      if (!matches(original, expected)) {
        return false;
      }
      result.transpose_assign(result);
      if (!matches(result, expected)) {
        return false;
      }
    }
  }
  return true;
}

// Compare Boolean sequences from coordinate zero upward, independently of
// the bit-row comparison implementation or an integer encoding of the set.
/*!
  @verifies PPL-SPEC-000468
  @verifies PPL-SPEC-000469
  @verifies PPL-SPEC-000473
*/
bool
row_less(const std::vector<bool>& x, const std::vector<bool>& y) {
  return std::lexicographical_compare(x.begin(), x.end(), y.begin(), y.end());
}

/*!
  @verifies PPL-SPEC-000468
  @verifies PPL-SPEC-000469
  @verifies PPL-SPEC-000470
  @verifies PPL-SPEC-000473
*/
const std::array<unsigned long, 5> positions{
  {0, 1, GMP_NUMB_BITS - 1, GMP_NUMB_BITS + 2, 2 * GMP_NUMB_BITS + 5}};

/*!
  @verifies PPL-SPEC-000468
  @verifies PPL-SPEC-000469
  @verifies PPL-SPEC-000470
  @verifies PPL-SPEC-000473
*/
std::vector<bool>
mask_row(unsigned mask, dimension_type width) {
  std::vector<bool> result(width, false);
  for (unsigned i = 0; i < positions.size(); ++i) {
    if (mask & (1U << i)) {
      result[positions[i]] = true;
    }
  }
  return result;
}

/*! @verifies PPL-SPEC-000468 Checks least-differing-bit order, duplicate
   removal and idempotence.
    @verifies PPL-SPEC-000469 Checks exact binary-search answers, borrowed
   rows and high absent queries.
    @verifies PPL-SPEC-000473 Checks actual sortedness with and without
   duplicates.
*/
bool
sorting_and_membership() {
  const dimension_type width = positions.back() + 1;
  for (unsigned seed = 0; seed != 8; ++seed) {
    Array expected(0, width);
    for (unsigned i = 0; i != 43; ++i) {
      const unsigned mask = (i * 13 + seed * 7) % 32;
      if ((mask + seed) % 3 != 0) {
        expected.rows.push_back(mask_row(mask, width));
      }
    }
    Bit_Matrix matrix = matrix_from(expected);
    std::sort(expected.rows.begin(), expected.rows.end(), row_less);
    expected.rows.erase(
      std::unique(expected.rows.begin(), expected.rows.end()),
      expected.rows.end());
    matrix.sort_rows();
    if (!matches(matrix, expected)) {
      return false;
    }
#ifndef NDEBUG
    if (!matrix.check_sorted()) {
      return false;
    }
#endif
    matrix.sort_rows();
    if (!matches(matrix, expected)) {
      return false;
    }
    for (unsigned mask = 0; mask != 32; ++mask) {
      const auto candidate = mask_row(mask, width);
      Bit_Row query;
      for (dimension_type j = 0; j < width; ++j) {
        if (candidate[j]) {
          query.set(j);
        }
      }
      const bool present =
        std::find(expected.rows.begin(), expected.rows.end(), candidate) !=
        expected.rows.end();
      if (matrix.sorted_contains(query) != present) {
        return false;
      }
    }
    if (!matrix.sorted_contains(matrix[0])) {
      return false;
    }
    Bit_Row high;
    high.set(width + GMP_NUMB_BITS);
    if (matrix.sorted_contains(high)) {
      return false;
    }
  }
  for (dimension_type r :
       {dimension_type(0), dimension_type(1), dimension_type(7)}) {
    for (dimension_type c : {dimension_type(0), width}) {
      Bit_Matrix zeros(r, c);
      zeros.sort_rows();
      const Array expected(r ? 1 : 0, c);
      Bit_Row query;
      if (!matches(zeros, expected) ||
          zeros.sorted_contains(query) != (r != 0)) {
        return false;
      }
    }
  }
  Bit_Matrix duplicates(3, width);
  for (dimension_type i = 0; i < 3; ++i) {
    duplicates[i].set(1);
  }
  Bit_Row duplicate_query;
  duplicate_query.set(1);
  if (!duplicates.sorted_contains(duplicate_query)) {
    return false;
  }
#ifndef NDEBUG
  if (!duplicates.check_sorted()) {
    return false;
  }
  Bit_Matrix descending(2, 2);
  descending[0].set(0);
  descending[1].set(1);
  if (descending.check_sorted()) {
    return false;
  }
  descending[0].clear();
  descending[1].clear();
  if (!descending.check_sorted()) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000470 Checks external donor transfer across capacity
 * growth and donor destruction.
 */
bool
recycled_row_ownership() {
  const dimension_type width = positions.back() + 1;
  Bit_Matrix matrix(0, width);
  Array expected(0, width);
  for (unsigned i = 0; i != 67; ++i) {
    const auto bits = mask_row((i * 11) % 32, width);
    {
      Bit_Row donor;
      for (dimension_type j = 0; j < width; ++j) {
        if (bits[j]) {
          donor.set(j);
        }
      }
      matrix.add_recycled_row(donor);
    }
    expected.rows.push_back(bits);
    if (!matches(matrix, expected)) {
      return false;
    }
    if (i == 31) {
      matrix.remove_trailing_rows(19);
      expected.rows.resize(expected.rows.size() - 19);
      if (!matches(matrix, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000472 Checks full ASCII shape/entries, replacement,
 * integer truth values and malformed input.
 */
bool
ascii_round_trips_and_rejections() {
  for (dimension_type r :
       {dimension_type(0), dimension_type(1), dimension_type(3)}) {
    for (dimension_type c :
         {dimension_type(0), dimension_type(1), dimension_type(5),
          dimension_type(GMP_NUMB_BITS + 3)}) {
      const Array expected = pattern(r, c, 1);
      Bit_Matrix matrix = matrix_from(expected),
                 loaded = matrix_from(pattern(7, GMP_NUMB_BITS + 9, 2));
      std::ostringstream dump;
      matrix.ascii_dump(dump);
      if (dump.str() != ascii(expected)) {
        return false;
      }
      std::istringstream input(dump.str() + " next");
      if (!loaded.ascii_load(input) || !matches(loaded, expected)) {
        return false;
      }
      std::string next;
      if (!(input >> next) || next != "next") {
        return false;
      }
      std::ostringstream diagnostic;
      std::streambuf* saved = std::cerr.rdbuf(diagnostic.rdbuf());
      matrix.ascii_dump();
      std::cerr.rdbuf(saved);
      if (diagnostic.str() != dump.str()) {
        return false;
      }
      diagnostic.str("");
      saved = std::cerr.rdbuf(diagnostic.rdbuf());
      matrix.print();
      std::cerr.rdbuf(saved);
      if (diagnostic.str().find("Bit_Matrix") == std::string::npos ||
          diagnostic.str().find("No user level output operator defined") ==
            std::string::npos) {
        return false;
      }
    }
  }
  Bit_Matrix matrix;
  std::istringstream permissive("2 x 3 -2 0 7 0 1 -1");
  Array expected(2, 3);
  expected.rows = {{true, false, true}, {false, true, true}};
  if (!matrix.ascii_load(permissive) || !matches(matrix, expected)) {
    return false;
  }
  const std::string text = ascii(pattern(3, 4, 2));
  std::istringstream tokens(text);
  std::vector<std::string> words;
  std::string word;
  while (tokens >> word) {
    words.push_back(word);
  }
  for (std::size_t length = 0; length < words.size(); ++length) {
    std::string prefix;
    for (std::size_t i = 0; i < length; ++i) {
      prefix += words[i] + " ";
    }
    std::istringstream input(prefix);
    if (matrix.ascii_load(input) || !matrix.OK()) {
      return false;
    }
    matrix.clear();
  }
  for (const char* invalid_record :
       {"bad x 1", "2 times 3", "1 times 1 1", "0 times 0", "2 x bad",
        "-0 x 1", "1 x -0", "1 x 1 bad",
        "1 x 1 999999999999999999999999"}) {
    matrix = matrix_from(pattern(3, 4));
    std::istringstream input(invalid_record);
    if (matrix.ascii_load(input) || !matrix.OK()) {
      return false;
    }
    matrix.clear();
    matrix.resize(2, 3);
    if (!matches(matrix, Array(2, 3))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000472 Checks that the rows of a matrix without
 * columns are allocated only as the lines written for them are read.
 */
bool
zero_column_rows_need_their_lines() {
  Bit_Matrix matrix;
  // A declared row count with no row lines used to allocate every row.
  for (const char* invalid_record :
       {"3 x 0\n", "2 x 0\n\n", "2 x 0 1\n\n\n"}) {
    std::istringstream input(invalid_record);
    if (matrix.ascii_load(input) || !matrix.OK()) {
      return false;
    }
  }
  std::istringstream input("2 x 0 \n \n\t\n next");
  if (!matrix.ascii_load(input) || !matches(matrix, Array(2, 0))) {
    return false;
  }
  std::string next;
  return (input >> next) && next == "next";
}

/*! @verifies PPL-SPEC-000461 Checks recoverable incomplete-owner cleanup
   through observable C++ allocations.
    @verifies PPL-SPEC-000463 Checks copy-construction failure preserves its
   source.
    @verifies PPL-SPEC-000467 Checks transposition replacement is not
   installed on allocation failure.
    @verifies PPL-SPEC-000473 Checks retained-capacity accounting and
   failed-operation ownership.
*/
bool
allocation_failure_and_memory_queries() {
  const Array expected = pattern(5, 2 * GMP_NUMB_BITS + 9, 2),
              target_expected = pattern(3, 8, 1);
  const Bit_Matrix source = matrix_from(expected);
  Bit_Matrix target = matrix_from(target_expected);
  const long baseline = Test_Allocation::observed_outstanding();
  for (unsigned operation = 0; operation != 4; ++operation) {
    bool caught = false;
    Test_Allocation::countdown = 0;
    try {
      if (operation == 0) {
        Bit_Matrix incomplete(17, 23);
      } else if (operation == 1) {
        Bit_Matrix incomplete(source);
      } else if (operation == 2) {
        target.transpose_assign(source);
      } else {
        target.transpose();
      }
    } catch (const std::bad_alloc&) {
      caught = true;
    } catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
    const long remaining = Test_Allocation::observed_countdown();
    Test_Allocation::countdown = -1;
    // Out-of-line library calls can have private allocation binding. An
    // unconsumed trigger carries no evidence of allocation-failure recovery.
    if (remaining == 0) {
      if (caught) {
        return false;
      }
      target = matrix_from(target_expected);
    } else if (!caught || remaining != -1 ||
               Test_Allocation::observed_outstanding() != baseline ||
               !matches(source, expected) ||
               !matches(target, target_expected)) {
      return false;
    }
  }
  Bit_Matrix retained = matrix_from(expected);
  const auto allocated = retained.external_memory_in_bytes();
  retained.remove_trailing_rows(3);
  if (retained.external_memory_in_bytes() > allocated) {
    return false;
  }
  Array reduced = expected;
  reduced.rows.resize(2);
  if (!matches(retained, reduced)) {
    return false;
  }
  retained.clear();
  return retained.external_memory_in_bytes() == 0 &&
         matches(retained, Array());
}
} // namespace

/*!
  \brief Run the bitmatrixspec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000461
  @verifies PPL-SPEC-000462
  @verifies PPL-SPEC-000463
  @verifies PPL-SPEC-000464
  @verifies PPL-SPEC-000465
  @verifies PPL-SPEC-000466
  @verifies PPL-SPEC-000467
  @verifies PPL-SPEC-000468
  @verifies PPL-SPEC-000469
  @verifies PPL-SPEC-000470
  @verifies PPL-SPEC-000471
  @verifies PPL-SPEC-000472
  @verifies PPL-SPEC-000473
*/
int
main() {
  struct Case {
    const char* name;
    bool (*run)();
  };

  const Case cases[] = {
    {"construction/ownership/equality", construction_ownership_and_equality},
    {"borrowed rows/width", borrowed_rows_and_width_invariant},
    {"resize/suffix removal", resizing_and_suffix_removal},
    {"transposition/aliases", transposition_and_aliases},
    {"sorting/membership", sorting_and_membership},
    {"recycled ownership", recycled_row_ownership},
    {"ASCII representation", ascii_round_trips_and_rejections},
    {"ASCII rows without columns", zero_column_rows_need_their_lines},
    {"allocation/memory", allocation_failure_and_memory_queries}};
  for (const Case& test : cases) {
    if (!test.run()) {
      std::cerr << test.name << " failed.\n";
      return 1;
    }
  }
  return 0;
}
