/* Bit_Matrix class implementation (non-inline functions).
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

#include "ppl-config.h"
#include "Bit_Matrix_defs.hh"
#include "Dense_Row_defs.hh"
#include "globals_defs.hh"
#include "swapping_sort_templates.hh"
#include "C_Integer.hh"
#include <iostream>
#include <string>
#include <utility>

namespace PPL = Parma_Polyhedra_Library;

PPL::Bit_Matrix&
PPL::Bit_Matrix::operator=(const Bit_Matrix& y) & {
  rows = y.rows;
  row_size = y.row_size;
  PPL_ASSERT(OK());
  return *this;
}

void
PPL::Bit_Matrix::sort_rows() {
  // Sort rows in Bit_Row's least-differing-position order and remove repeated
  // values. Indirect swapping transfers GMP buffer owners instead of copying
  // their bit payloads; the distinct rows are compacted into the retained prefix.
  const dimension_type num_elems = rows.size();
  if (num_elems < 2) {
    return;
  }
  // Build the function objects implementing indirect sort comparison,
  // indirect unique comparison and indirect swap operation.
  using namespace Implementation;
  typedef std::vector<Bit_Row> Cont;
  typedef Indirect_Sort_Compare<Cont, Bit_Row_Less_Than> Sort_Compare;
  typedef Indirect_Unique_Compare<Cont> Unique_Compare;
  typedef Indirect_Swapper<Cont> Swapper;
  const dimension_type num_duplicates
    = indirect_sort_and_unique(num_elems,
                               Sort_Compare(rows),
                               Unique_Compare(rows),
                               Swapper(rows));

  // The sorter leaves all discarded duplicates in the trailing slots.
  // Erasing that suffix releases their storage without changing row width.
  if (num_duplicates > 0) {
    typedef Cont::iterator Iter;
    typedef std::iterator_traits<Iter>::difference_type diff_t;
    const Iter last = rows.end();
    const Iter first = last - static_cast<diff_t>(num_duplicates);
    (void) rows.erase(first, last);
  }

  PPL_ASSERT(OK());
}

void
PPL::Bit_Matrix::add_recycled_row(Bit_Row& row) {
  // Append by transferring the donor's GMP buffer, leaving the donor empty.
  // When the vector must grow, transfer existing row owners as well; ordinary
  // vector copying would duplicate their potentially large bit payloads.
  const dimension_type new_rows_size = rows.size() + 1;
  if (rows.capacity() < new_rows_size) {
    // Reallocation will take place.
    std::vector<Bit_Row> new_rows;
    new_rows.reserve(compute_capacity(new_rows_size, max_num_rows()));
    (void) new_rows.insert(new_rows.end(), new_rows_size, Bit_Row());
    // Put the new row in place.
    dimension_type i = new_rows_size-1;
    new_rows[i].m_swap(row);
    // Steal the old rows.
    while (i-- > 0) {
      new_rows[i].m_swap(rows[i]);
    }
    // Put the new rows into place.
    using std::swap;
    swap(rows, new_rows);
  }
  else {
    // Reallocation will NOT take place: append an empty row
    // and swap it with the new row.
    rows.insert(rows.end(), Bit_Row())->m_swap(row);
  }
  PPL_ASSERT(OK());
}

void
PPL::Bit_Matrix::transpose() {
  // Build the transpose in a separate owner, visiting only set bits in each
  // source row. The maximum unsigned index marks the end of backwards bit
  // traversal. Install the result only after construction, including self-aliasing.
  const Bit_Matrix& x = *this;
  const dimension_type nrows = num_rows();
  const dimension_type ncols = num_columns();
  Bit_Matrix tmp(ncols, nrows);
  for (dimension_type i = nrows; i-- > 0; ) {
    for (unsigned long j = x[i].last();
         j != C_Integer<unsigned long>::max; j = x[i].prev(j)) {
      tmp[j].set(i);
    }
  }
  m_swap(tmp);
  PPL_ASSERT(OK());
}

void
PPL::Bit_Matrix::transpose_assign(const Bit_Matrix& y) {
  // Build the transpose in a separate owner, visiting only set bits in each
  // source row. The maximum unsigned index marks the end of backwards bit
  // traversal. Install the result only after construction, including self-aliasing.
  const dimension_type y_num_rows = y.num_rows();
  const dimension_type y_num_columns = y.num_columns();
  Bit_Matrix tmp(y_num_columns, y_num_rows);
  for (dimension_type i = y_num_rows; i-- > 0; ) {
    for (unsigned long j = y[i].last();
         j != C_Integer<unsigned long>::max; j = y[i].prev(j)) {
      tmp[j].set(i);
    }
  }
  m_swap(tmp);
  PPL_ASSERT(OK());
}

void
PPL::Bit_Matrix::resize(const dimension_type new_n_rows,
                        const dimension_type new_n_columns) {
  // Preserve the common rectangle and make newly introduced entries false.
  // Column truncation must discard old set bits before the new width is
  // installed; merely changing the width would let those bits reappear on growth.
  PPL_ASSERT(OK());
  const dimension_type old_num_rows = num_rows();
  if (new_n_columns < row_size) {
    const dimension_type num_preserved_rows
      = std::min(old_num_rows, new_n_rows);
    Bit_Matrix& x = *this;
    for (dimension_type i = num_preserved_rows; i-- > 0; ) {
      x[i].clear_from(new_n_columns);
    }
  }
  row_size = new_n_columns;
  // Empty Bit_Row owners supply zeroes in new rows. Reuse the vector when
  // it fits; otherwise transfer existing GMP owners into a larger vector.
  if (new_n_rows > old_num_rows) {
    if (rows.capacity() < new_n_rows) {
      // Reallocation will take place.
      std::vector<Bit_Row> new_rows;
      new_rows.reserve(compute_capacity(new_n_rows, max_num_rows()));
      (void) new_rows.insert(new_rows.end(), new_n_rows, Bit_Row());
      // Steal the old rows.
      for (dimension_type i = old_num_rows; i-- > 0; ) {
        new_rows[i].m_swap(rows[i]);
      }
      // Put the new vector into place.
      using std::swap;
      swap(rows, new_rows);
    }
    else {
      // Reallocation will NOT take place.
      (void) rows.insert(rows.end(), new_n_rows - old_num_rows, Bit_Row());
    }
  }
  else if (new_n_rows < old_num_rows) {
    // Drop some rows.
    rows.resize(new_n_rows);
  }
  else {
    // The row count is unchanged, so no rows need insertion or removal.
  }

  PPL_ASSERT(OK());
}

void
PPL::Bit_Matrix::ascii_dump(std::ostream& s) const {
  // Write the shape followed by every entry in row-major order, including
  // zeroes implicit in Bit_Row storage. Each matrix row gets its own output
  // line; the caller selects decimal numeric and numeric Boolean formatting.
  const Bit_Matrix& x = *this;
  const char separator = ' ';
  s << num_rows() << separator << 'x' << separator
    << num_columns() << "\n";
  for (dimension_type i = 0; i < num_rows(); ++i) {
    for (dimension_type j = 0; j < num_columns(); ++j) {
      s << x[i][j] << separator;
    }
    s << "\n";
  }
}

PPL_OUTPUT_DEFINITIONS_ASCII_ONLY(Bit_Matrix)

bool
PPL::Bit_Matrix::ascii_load(std::istream& s) {
  return load_entries(s, true, not_a_dimension(), not_a_dimension());
}

bool
PPL::Bit_Matrix::ascii_load_cache(std::istream& s, bool current,
                                 dimension_type expected_rows,
                                 dimension_type expected_columns) {
  return current ? load_entries(s, true, expected_rows, expected_columns)
    : load_entries(s, false, not_a_dimension(), not_a_dimension());
}

namespace {

// Consumes blanks up to and including the next newline.
bool
skip_to_end_of_line(std::istream& s) {
  for (;;) {
    const int c = s.get();
    if (c == '\n') {
      return true;
    }
    if (c != ' ' && c != '\t' && c != '\r') {
      return false;
    }
  }
}

} // namespace

/*! @satisfies PPL-SPEC-000472 */
bool
PPL::Bit_Matrix::load_entries(std::istream& s, bool retain,
                             dimension_type expected_rows,
                             dimension_type expected_columns) {
  dimension_type nrows{};
  dimension_type ncols{};
  std::string str;
  if (!Implementation::ascii_load_unsigned(s, nrows)
      || nrows > max_num_rows()
      || (expected_rows != not_a_dimension() && nrows != expected_rows)) {
    return false;
  }
  if (!(s >> str) || (str != "x")) {
    return false;
  }
  if (!Implementation::ascii_load_unsigned(s, ncols)
      || !std::in_range<unsigned long>(ncols)
      || (expected_columns != not_a_dimension()
          && ncols != expected_columns)) {
    return false;
  }

  Bit_Matrix loaded;
  if (retain) {
    loaded.row_size = ncols;
  }
  if (ncols == 0) {
    if (retain && expected_rows == not_a_dimension() && nrows != 0) {
      // Without entries, only the line that ascii_dump() writes for each
      // row (after the header line) substantiates the declared row count.
      // Allocate rows as their lines are read, not on the header's word.
      if (!skip_to_end_of_line(s)) {
        return false;
      }
      for (dimension_type i = 0; i < nrows; ++i) {
        if (!skip_to_end_of_line(s)) {
          return false;
        }
        loaded.rows.emplace_back();
      }
    }
    else if (retain) {
      // An expected count is bounded by the enclosing object's data.
      loaded.rows.resize(nrows);
    }
  }
  else {
    for (dimension_type i = 0; i < nrows; ++i) {
      Bit_Row row;
      for (dimension_type j = 0; j < ncols; ++j) {
        int bit{};
        if (!(s >> bit)) {
          return false;
        }
        if (retain && bit != 0) {
          row.set(j);
        }
      }
      if (retain) {
        loaded.rows.emplace_back();
        loaded.rows.back().m_swap(row);
      }
    }
  }
  m_swap(loaded);
  return true;
}

PPL::memory_size_type
PPL::Bit_Matrix::external_memory_in_bytes() const {
  memory_size_type n = rows.capacity() * sizeof(Bit_Row);
  for (dimension_type i = num_rows(); i-- > 0; ) {
    n += rows[i].external_memory_in_bytes();
  }
  return n;
}

bool
PPL::Bit_Matrix::OK() const {
  // Check each row's own representation and the matrix-wide column bound.
  // An empty row's last-position sentinel is not an actual bit index, so it
  // must be excluded before comparing the highest set bit with the width.
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif

  const Bit_Matrix& x = *this;
  for (dimension_type i = num_rows(); i-- > 0; ) {
    const Bit_Row& row = x[i];
    if (!row.OK()) {
      return false;
    }
    else if ((row.last() != C_Integer<unsigned long>::max)
             && (row.last() >= row_size)) {
#ifndef NDEBUG
      cerr << "Bit_Matrix[" << i << "] is a row with too many bits!"
           << endl
           << "(row_size == " << row_size
           << ", row.last() == " << row.last() << ")"
           << endl;
#endif
      return false;
    }
    else {
      // All bits in this valid row lie within the declared column range.
    }
  }
  return true;
}

#ifndef NDEBUG
bool
PPL::Bit_Matrix::check_sorted() const {
  const Bit_Matrix& x = *this;
  for (dimension_type i = num_rows(); i-- > 1; ) {
    if (compare(x[i-1], x[i]) > 0) {
      return false;
    }
  }
  return true;
}
#endif

/*! \relates Parma_Polyhedra_Library::Bit_Matrix */
bool
PPL::operator==(const Bit_Matrix& x, const Bit_Matrix& y) {
  // Equality includes both extents, even for an all-zero matrix. After checking
  // the shape, compare complete row values; identical set bits alone cannot
  // distinguish matrices with different numbers of implicit zero columns.
  const dimension_type x_num_rows = x.num_rows();
  if ((x_num_rows != y.num_rows())
      || (x.num_columns() != y.num_columns())) {
    return false;
  }
  for (dimension_type i = x_num_rows; i-- > 0; ) {
    if (x[i] != y[i]) {
      return false;
    }
  }
  return true;
}
