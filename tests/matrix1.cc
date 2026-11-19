/* Test some functionality of class Matrix.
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
#include "files.hh"
#include "throw_on_allocation.hh"

#include <fstream>
#include <vector>
#include <algorithm>
#include <array>

#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
#include <cerrno>
#include <csignal>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#endif // !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))

namespace {

/*! Checks dense rectangular ASCII round trips across zero extents.
    @verifies PPL-SPEC-000374 Checks dense rectangular ASCII round trips across zero extents.
*/
bool
randomized_dense_matrix_serialization_roundtrip() {
  Variable A(0);
  Variable B(1);
  Random_Number_Generator r;
  const char* data_file = "densematrix1.dat";

  for (dimension_type num_rows = 0; num_rows <= 3; ++num_rows)
    for (dimension_type num_cols = 0; num_cols <= 3; ++num_cols) {
      Matrix<Dense_Row> m1(num_rows, num_cols);
      for (dimension_type row = 0; row < num_rows; ++row)
        for (dimension_type col = 0; col < num_cols; ++col)
          r.get(m1[row][col], 0);

      std::fstream f;
      open(f, data_file, std::ios_base::out);
      m1.ascii_dump(f);
      close(f);

      open(f, data_file, std::ios_base::in);
      Matrix<Dense_Row> m2;
      m2.ascii_load(f);
      close(f);

      if (m1 != m2) {

        nout << "Matrix<Dense_Row>::ascii_dump/load test failed." << endl
             << "m1.ascii_dump() gives" << endl;
        m1.ascii_dump(nout);
        nout << "m2.ascii_dump() gives" << endl;
        m2.ascii_dump(nout);

        return false;
      }
    }
  return true;
}

/*! Checks sparse shape resize.
    @verifies PPL-SPEC-000365 Checks sparse shape resize.
    @verifies PPL-SPEC-000366 Checks appended zero row and column counts.
*/
bool
sparse_matrix_resize_adds_zero_rows_and_columns() {

  Matrix<Sparse_Row> matrix(3, 4);

  if (matrix.num_rows() != 3)
    return false;

  if (matrix.num_columns() != 4)
    return false;

  matrix.resize(5);

  if (matrix.num_rows() != 5)
    return false;

  if (matrix.num_columns() != 5)
    return false;

  matrix.add_zero_rows_and_columns(2, 3);

  if (matrix.num_rows() != 7)
    return false;

  if (matrix.num_columns() != 8)
    return false;

  return true;
}

/*! Checks nonzero-index disjoint cycle orientation and column zero.
    @verifies PPL-SPEC-000371 Checks nonzero-index disjoint cycle orientation and column zero.
*/
bool
sparse_matrix_permutation_cycles() {

  Matrix<Sparse_Row> matrix(3, 6);

  // ( 0  1  2  3  4  0 )
  // ( 0  6  7  8  9 10 )
  // ( 0 11 12 13 14 15 )

  matrix[0][0] = 0;
  matrix[0][1] = 1;
  matrix[0][2] = 2;
  matrix[0][3] = 3;
  matrix[0][4] = 4;
  matrix[0][5] = 0;
  matrix[1][0] = 0;
  matrix[1][1] = 6;
  matrix[1][2] = 7;
  matrix[1][3] = 8;
  matrix[1][4] = 9;
  matrix[1][5] = 10;
  matrix[2][0] = 0;
  matrix[2][1] = 11;
  matrix[2][2] = 12;
  matrix[2][3] = 13;
  matrix[2][4] = 14;
  matrix[2][5] = 15;

  std::vector<dimension_type> cycles;

  // Swap the second and the fourth column
  cycles.push_back(1);
  cycles.push_back(3);
  cycles.push_back(0);

  // Cycle the third, fifth and sixth column
  cycles.push_back(2);
  cycles.push_back(4);
  cycles.push_back(5);
  cycles.push_back(0);

  matrix.permute_columns(cycles);


  // Expected result:
  //
  // ( 0  3  0  1  2  4 )
  // ( 0  8 10  6  7  9 )
  // ( 0 13 15 11 12 14 )

  if (matrix[0][0] != 0) return false;
  if (matrix[0][1] != 3) return false;
  if (matrix[0][2] != 0) return false;
  if (matrix[0][3] != 1) return false;
  if (matrix[0][4] != 2) return false;
  if (matrix[0][5] != 4) return false;
  if (matrix[1][0] != 0) return false;
  if (matrix[1][1] != 8) return false;
  if (matrix[1][2] != 10) return false;
  if (matrix[1][3] != 6) return false;
  if (matrix[1][4] != 7) return false;
  if (matrix[1][5] != 9) return false;
  if (matrix[2][0] != 0) return false;
  if (matrix[2][1] != 13) return false;
  if (matrix[2][2] != 15) return false;
  if (matrix[2][3] != 11) return false;
  if (matrix[2][4] != 12) return false;
  if (matrix[2][5] != 14) return false;

  return true;
}

/*! Checks exchanged owning shapes and values.
    @verifies PPL-SPEC-000363 Checks exchanged owning shapes and values.
*/
bool
sparse_matrix_swap_exchanges_dimensions_and_storage() {
  Matrix<Sparse_Row> large(2,5);
  Matrix<Sparse_Row> tall(6,3);

  large[0][4] = 10;
  tall[4][0] = 20;

  using std::swap;
  swap(large, tall);

  if (large.num_columns() != 3)
    return false;

  if (large.num_rows() != 6)
    return false;

  if (tall.num_columns() != 5)
    return false;

  if (tall.num_rows() != 2)
    return false;

  if (tall[0][4] != 10)
    return false;

  if (large[4][0] != 20)
    return false;

  return true;
}

/*! Checks forward/reverse row positions and borrowed values.
    @verifies PPL-SPEC-000372 Checks forward/reverse row positions and borrowed values.
*/
bool
sparse_matrix_iterators_visit_rows_in_order() {

  Matrix<Sparse_Row> x(2, 3);

  // ( 1 2 3 )
  // ( 4 5 6 )

  x[0][0] = 1;
  x[0][1] = 2;
  x[0][2] = 3;
  x[1][0] = 4;
  x[1][1] = 5;
  x[1][2] = 6;

  Matrix<Sparse_Row>::iterator itr = x.begin();

  // First row

  if (itr == x.end())
    return false;

  if ((*itr)[0] != 1)
    return false;
  if ((*itr)[1] != 2)
    return false;
  if ((*itr)[2] != 3)
    return false;

  ++itr;

  // Second row

  if (itr == x.end())
    return false;

  if ((*itr)[0] != 4)
    return false;
  if ((*itr)[1] != 5)
    return false;
  if ((*itr)[2] != 6)
    return false;

  ++itr;

  if (itr != x.end())
    return false;

  return true;
}

/*! Checks copying an external row without value dependence.
    @verifies PPL-SPEC-000367 Checks copying an external row without value dependence.
*/
bool
append_sparse_matrix_row_copy() {

  Matrix<Sparse_Row> matrix(3, 5);

  // (  1  2  3  4  5 )
  // (  6  7  8  9 10 )
  // ( 11 12 13 14 15 )

  matrix[0][0] = 1;
  matrix[0][1] = 2;
  matrix[0][2] = 3;
  matrix[0][3] = 4;
  matrix[0][4] = 5;
  matrix[1][0] = 6;
  matrix[1][1] = 7;
  matrix[1][2] = 8;
  matrix[1][3] = 9;
  matrix[1][4] = 10;
  matrix[2][0] = 11;
  matrix[2][1] = 12;
  matrix[2][2] = 13;
  matrix[2][3] = 14;
  matrix[2][4] = 15;

  matrix.add_row(matrix[1]);

  // (  1  2  3  4  5 )
  // (  6  7  8  9 10 )
  // ( 11 12 13 14 15 )
  // (  6  7  8  9 10 )

  if (matrix[0][0] != 1) return false;
  if (matrix[0][1] != 2) return false;
  if (matrix[0][2] != 3) return false;
  if (matrix[0][3] != 4) return false;
  if (matrix[0][4] != 5) return false;
  if (matrix[1][0] != 6) return false;
  if (matrix[1][1] != 7) return false;
  if (matrix[1][2] != 8) return false;
  if (matrix[1][3] != 9) return false;
  if (matrix[1][4] != 10) return false;
  if (matrix[2][0] != 11) return false;
  if (matrix[2][1] != 12) return false;
  if (matrix[2][2] != 13) return false;
  if (matrix[2][3] != 14) return false;
  if (matrix[2][4] != 15) return false;
  if (matrix[3][0] != 6) return false;
  if (matrix[3][1] != 7) return false;
  if (matrix[3][2] != 8) return false;
  if (matrix[3][3] != 9) return false;
  if (matrix[3][4] != 10) return false;

  return true;
}


/*!
  @verifies PPL-SPEC-000370
*/
Coefficient
relocation_value(const unsigned k) {
  Coefficient value = 0;
  if (k % 5 != 0) {
    value = k % 61 + 1;
#if PPL_COEFFICIENT_BITS == 0
    mpz_mul_2exp(value.get_mpz_t(), value.get_mpz_t(), 1024 + 17*k);
#endif
    if (k % 2 != 0)
      neg_assign(value);
  }
  return value;
}

/*!
  @verifies PPL-SPEC-000370
*/
const void*
coefficient_limbs(const Coefficient& value) {
#if PPL_COEFFICIENT_BITS == 0
  return value == 0 ? nullptr : mpz_limbs_read(value.get_mpz_t());
#else
  (void) value;
  return nullptr;
#endif
}

/*!
  @verifies PPL-SPEC-000370
*/
bool
dense_row_matches(const Dense_Row& row,
                  const std::vector<Coefficient>& values,
                  const std::vector<const void*>& limbs) {
  if (row.size() != values.size() || !row.OK()) {
    nout << "Invalid relocated row size or invariants." << endl;
    return false;
  }
  for (dimension_type k = 0; k != row.size(); ++k) {
    if (row[k] != values[k]
        || (limbs[k] != nullptr && coefficient_limbs(row[k]) != limbs[k])) {
      nout << "Relocation changed coefficient " << k
           << " or copied its limb allocation." << endl;
      return false;
    }
  }
  return true;
}

/*!
  \brief Check dense row zero insertion preserves values and limbs.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000294
*/
bool
dense_row_zero_insertion_preserves_values_and_limbs() {
  // Exercise insertion both with reallocation and within spare capacity.
  // Cover overlapping, adjacent and separated source/destination ranges,
  // insertion at either end, and zero-position shifts that leave objects alone.
  const dimension_type capacities[] = { 8, 32 };
  const dimension_type counts[] = { 0, 1, 3, 8, 13 };
  const dimension_type positions[] = { 0, 1, 3, 7, 8 };
  for (const dimension_type capacity : capacities) {
    for (const dimension_type n : counts) {
      for (const dimension_type i : positions) {
        Dense_Row row(8, capacity);
        std::vector<Coefficient> values;
        std::vector<const void*> limbs;
        for (unsigned k = 0; k != 8; ++k) {
          row[k] = relocation_value(k);
          values.push_back(row[k]);
          limbs.push_back(coefficient_limbs(row[k]));
        }
        values.insert(values.begin() + i, n, Coefficient_zero());
        limbs.insert(limbs.begin() + i, n, nullptr);
        row.add_zeroes_and_shift(n, i);
        if (!dense_row_matches(row, values, limbs))
          return false;
      }
    }
  }

  // Empty rows can have either no allocation or reserved storage.
  const dimension_type empty_capacities[] = { 0, 16 };
  for (const dimension_type capacity : empty_capacities) {
    Dense_Row empty(0, capacity);
    empty.add_zeroes_and_shift(0, 0);
    empty.add_zeroes_and_shift(3, 0);
    if (!dense_row_matches(empty, std::vector<Coefficient>(3),
                           std::vector<const void*>(3, nullptr)))
      return false;
  }
  return true;
}

/*!
  \brief Check dense row resize reuses and relocates live coefficients.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000286
*/
bool
dense_row_resize_reuses_and_relocates_live_coefficients() {
  Dense_Row row(8);
  std::vector<Coefficient> values;
  std::vector<const void*> limbs;
  for (unsigned k = 0; k != 8; ++k) {
    row[k] = relocation_value(k);
    values.push_back(row[k]);
    limbs.push_back(coefficient_limbs(row[k]));
  }

  // Reallocate through each resize overload, discard live coefficients,
  // and then reuse storage that held destroyed coefficients.
  row.resize(16);
  values.resize(16);
  limbs.resize(16, nullptr);
  if (!dense_row_matches(row, values, limbs))
    return false;

  row.resize(10, 12);
  values.resize(10);
  limbs.resize(10);
  if (!dense_row_matches(row, values, limbs))
    return false;

  row.resize(8, 24);
  values.resize(8);
  limbs.resize(8);
  if (!dense_row_matches(row, values, limbs))
    return false;

  row.resize(18, 32);
  values.resize(18);
  limbs.resize(18, nullptr);
  if (!dense_row_matches(row, values, limbs))
    return false;

  row.resize(5);
  values.resize(5);
  limbs.resize(5);
  row.expand_within_capacity(12);
  values.resize(12);
  limbs.resize(12, nullptr);
  if (!dense_row_matches(row, values, limbs))
    return false;

  row.resize(0, 0);
  if (row.size() != 0 || !row.OK())
    return false;
  row.resize(4);
  return dense_row_matches(row, std::vector<Coefficient>(4),
                           std::vector<const void*>(4, nullptr));
}

/*!
  \brief Check dense row copies own independent limbs.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000284
*/
bool
dense_row_copies_own_independent_limbs() {
  Dense_Row original(80);
  for (unsigned k = 0; k != 80; ++k)
    original[k] = relocation_value(k);
  Dense_Row copy(original);
  Dense_Row truncated(original, 41, 43);

  // Copies own independent limbs.  Relocation, mutation and destruction of
  // the original must not change them.
  original.add_zeroes_and_shift(3, 0);
  copy.add_zeroes_and_shift(1, 50);
  truncated.resize(50);
  original.resize(0, 0);
  for (unsigned k = 0; k != 80; ++k) {
    const dimension_type copy_index = k < 50 ? k : k + 1;
    if (copy[copy_index] != relocation_value(k)
        || (k < 41 && truncated[k] != relocation_value(k)))
      return false;
  }
  if (copy[50] != 0)
    return false;
  for (dimension_type k = 41; k != truncated.size(); ++k)
    if (truncated[k] != 0)
      return false;
  truncated[1] = 9;
  return copy[1] == relocation_value(1);
}

/*!
  \brief Check dense row allocation failures preserve owned prefix.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000281
  @verifies PPL-SPEC-000286
  @verifies PPL-SPEC-000294
*/
bool
dense_row_allocation_failures_preserve_owned_prefix() {
  // Failure of the backing allocation must leave existing coefficients owned
  // by the row, including when resize has already discarded a suffix.
  for (unsigned operation = 0; operation != 4; ++operation) {
    Dense_Row row(8);
    std::vector<Coefficient> values;
    std::vector<const void*> limbs;
    for (unsigned k = 0; k != 8; ++k) {
      row[k] = relocation_value(k);
      values.push_back(row[k]);
      limbs.push_back(coefficient_limbs(row[k]));
    }
    if (operation == 2) {
      values.resize(5);
      limbs.resize(5);
    }
    bool caught = false;
    Test_Allocation::countdown = 0;
    try {
      switch (operation) {
      case 0: row.resize(16); break;
      case 1: row.resize(8, 16); break;
      case 2: row.resize(5, 6); break;
      case 3: row.add_zeroes_and_shift(3, 3); break;
      }
    }
    catch (const std::bad_alloc&) {
      caught = true;
    }
    Test_Allocation::countdown = -1;
    if (!caught || !dense_row_matches(row, values, limbs)) {
      nout << "Dense row allocation failure recovery failed for operation "
           << operation << endl;
      return false;
    }
    // Retry a relocation and reuse the surviving coefficients.
    row.add_zeroes_and_shift(3, 1);
    values.insert(values.begin() + 1, 3, Coefficient_zero());
    limbs.insert(limbs.begin() + 1, 3, nullptr);
    if (!dense_row_matches(row, values, limbs))
      return false;
  }
  return true;
}

/*! Checks column erasure preserves coefficient ownership.
    @verifies PPL-SPEC-000370 Checks column erasure preserves coefficient ownership.
*/
bool
dense_matrix_column_removal_reuses_owned_coefficients() {
  Matrix<Dense_Row> dense(3, 5);
  Matrix<Sparse_Row> sparse(3, 5);
  std::vector<std::vector<Coefficient> > values(3);
  std::vector<std::vector<const void*> > limbs(3);
  std::vector<const Coefficient*> storage;
  for (dimension_type row = 0; row != 3; ++row) {
    storage.push_back(&dense[row][0]);
    for (dimension_type column = 0; column != 5; ++column) {
      dense[row][column]
        = relocation_value(static_cast<unsigned>(5 * row + column));
      sparse[row][column] = dense[row][column];
      values[row].push_back(dense[row][column]);
      limbs[row].push_back(coefficient_limbs(dense[row][column]));
    }
  }

  // Remove middle, first, last and sole remaining columns.  Vector erasure
  // supplies an independent value oracle; the sparse matrix is an additional
  // check that both row representations implement the same operation.
  for (const dimension_type column : { 2, 0, 2, 1, 0 }) {
    Test_Allocation::countdown = 0;
    try {
      dense.remove_column(column);
    }
    catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
    Test_Allocation::countdown = -1;
    sparse.remove_column(column);
    for (dimension_type row = 0; row != 3; ++row) {
      values[row].erase(values[row].begin() + column);
      limbs[row].erase(limbs[row].begin() + column);
      if (!dense_row_matches(dense[row], values[row], limbs[row])
          || (dense.num_columns() != 0
              && &dense[row][0] != storage[row]))
        return false;
      for (dimension_type k = 0; k != dense.num_columns(); ++k) {
        if (sparse[row][k] != values[row][k])
          return false;
      }
    }
    if (!dense.OK() || !sparse.OK()
        || dense.num_columns() != values[0].size()
        || sparse.num_columns() != dense.num_columns())
      return false;
  }

  // Removing every coefficient must preserve capacity and leave storage
  // reusable, including for rows whose removed coefficients owned GMP limbs.
  Test_Allocation::countdown = 0;
  try {
    dense.add_zero_columns(5, 0);
  }
  catch (...) {
    Test_Allocation::countdown = -1;
    throw;
  }
  Test_Allocation::countdown = -1;
  for (dimension_type row = 0; row != 3; ++row) {
    if (&dense[row][0] != storage[row]
        || !dense_row_matches(dense[row], std::vector<Coefficient>(5),
                              std::vector<const void*>(5, nullptr)))
      return false;
  }

  Matrix<Dense_Row> no_rows(0, 1);
  no_rows.remove_column(0);
  return no_rows.num_rows() == 0 && no_rows.num_columns() == 0 && no_rows.OK();
}

/*!
  @verifies PPL-SPEC-000462
  @verifies PPL-SPEC-000463
  @verifies PPL-SPEC-000465
  @verifies PPL-SPEC-000466
  @verifies PPL-SPEC-000468
  @verifies PPL-SPEC-000470
  @verifies PPL-SPEC-000471
  @verifies PPL-SPEC-000472
*/
const std::array<unsigned long, 4> matrix_bit_positions
  = {{0, GMP_NUMB_BITS - 1, GMP_NUMB_BITS, 2 * GMP_NUMB_BITS + 7}};

/*!
  @verifies PPL-SPEC-000465
  @verifies PPL-SPEC-000466
  @verifies PPL-SPEC-000470
*/
Bit_Row matrix_bit_mask(unsigned mask) {
  Bit_Row row;
  for (unsigned i = 0; i != matrix_bit_positions.size(); ++i)
    if ((mask & (1U << i)) != 0)
      row.set(matrix_bit_positions[i]);
  return row;
}

/*! @verifies PPL-SPEC-000467 Checks complete rectangular coordinates, both zero extents and transposed self-assignment.
*/
bool bit_matrix_rectangular_transposition_preserves_literals() {
  for (dimension_type nrows : {0U, 1U, 5U}) {
    for (dimension_type ncols : std::array<dimension_type, 4>{{0, 1, 2,
                                  2 * GMP_NUMB_BITS + 9}}) {
      Bit_Matrix matrix(nrows, ncols);
      for (dimension_type i = 0; i != nrows; ++i)
        for (dimension_type j = 0; j != ncols; ++j)
          if ((3 * i + j) % 7 == 2)
            matrix[i].set(j);
      const Bit_Matrix saved(matrix);
      matrix.transpose();
      if (!matrix.OK() || matrix.num_rows() != ncols || matrix.num_columns() != nrows)
        return false;
      for (dimension_type i = 0; i != ncols; ++i)
        for (dimension_type j = 0; j != nrows; ++j)
          if (matrix[i][j] != ((3 * j + i) % 7 == 2))
            return false;
      matrix.transpose();
      if (matrix != saved)
        return false;
      Bit_Matrix result(3, 5);
      result.transpose_assign(saved);
      result.transpose_assign(result);
      if (result != saved)
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000465 Checks truncation, false introduced coordinates and retained limb-boundary values.
    @verifies PPL-SPEC-000466 Checks permitted trailing row and zero-column removals.
*/
bool bit_matrix_resize_and_trailing_zero_columns() {
  Bit_Matrix matrix(3, 2 * GMP_NUMB_BITS + 4);
  matrix[0].set(0);
  matrix[0].set(GMP_NUMB_BITS);
  matrix[1].set(GMP_NUMB_BITS - 1);
  matrix[2].set(2 * GMP_NUMB_BITS + 3);
  matrix.resize(7, GMP_NUMB_BITS);
  if (!matrix.OK() || matrix[0] != matrix_bit_mask(1) || !matrix[2].empty())
    return false;
  Bit_Row second;
  second.set(GMP_NUMB_BITS - 1);
  if (matrix[1] != second)
    return false;
  for (dimension_type i = 3; i != 7; ++i)
    if (!matrix[i].empty())
      return false;
  matrix.resize(2, 2 * GMP_NUMB_BITS + 4);
  matrix.remove_trailing_columns(GMP_NUMB_BITS + 4);
  matrix.remove_trailing_rows(1);
  if (!matrix.OK() || matrix.num_rows() != 1 || matrix.num_columns() != GMP_NUMB_BITS
      || matrix[0] != matrix_bit_mask(1))
    return false;
  matrix.resize(1, 0);
  matrix.remove_trailing_columns(0);
  matrix.remove_trailing_rows(1);
  return matrix.OK() && matrix.num_rows() == 0 && matrix.num_columns() == 0;
}

/*! @verifies PPL-SPEC-000470 Checks transferred row ownership and every earlier value through repeated growth.
*/
bool bit_matrix_recycles_rows_through_repeated_growth() {
  Bit_Matrix matrix(0, 2 * GMP_NUMB_BITS + 8);
  for (dimension_type i = 0; i != 33; ++i) {
    Bit_Row row = matrix_bit_mask(static_cast<unsigned>(i % 16));
    matrix.add_recycled_row(row);
    // The recycled row is subsequently destroyed; no use is made of
    // its unspecified state. Earlier literal rows must remain intact.
    if (!matrix.OK() || matrix.num_rows() != i + 1)
      return false;
    for (dimension_type j = 0; j <= i; ++j)
      if (matrix[j] != matrix_bit_mask(static_cast<unsigned>(j % 16)))
        return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000468 Checks explicit least-differing-bit row order, duplicates and repeated sorting.
    @verifies PPL-SPEC-000469 Checks stored values and an absent high-position query.
*/
bool bit_matrix_sort_unique_and_lookup_follow_literal_order() {
  Bit_Matrix matrix(0, 3);
  for (unsigned mask : {7U, 0U, 3U, 5U, 2U, 4U, 1U, 6U, 3U, 7U, 0U}) {
    Bit_Row row;
    for (unsigned bit = 0; bit != 3; ++bit)
      if ((mask & (1U << bit)) != 0)
        row.set(bit);
    matrix.add_recycled_row(row);
  }
  matrix.sort_rows();
  const std::array<unsigned, 8> expected = {{0, 4, 2, 6, 1, 5, 3, 7}};
  if (!matrix.OK() || matrix.num_rows() != expected.size())
    return false;
  for (dimension_type i = 0; i != expected.size(); ++i) {
    Bit_Row row;
    for (unsigned bit = 0; bit != 3; ++bit)
      if ((expected[i] & (1U << bit)) != 0)
        row.set(bit);
    if (matrix[i] != row || !matrix.sorted_contains(row))
      return false;
  }
  Bit_Row absent;
  absent.set(3);
  if (matrix.sorted_contains(absent))
    return false;
  matrix.sort_rows();
  Bit_Matrix empty;
  empty.sort_rows();
  Bit_Matrix singleton(1, 3);
  singleton.sort_rows();
  return empty.OK() && singleton.OK() && singleton.num_rows() == 1;
}

/*! @verifies PPL-SPEC-000472 Checks replacement of prior true entries, exact output tokens and retained trailing input.
*/
bool bit_matrix_ascii_round_trip_replaces_old_bits() {
  Bit_Matrix matrix(3, 3);
  matrix[0].set_until(3);
  matrix[1].set_until(3);
  matrix[2].set_until(3);
  std::istringstream input("2 x 3\n0 1 0\n1 0 1\n Z");
  if (!matrix.ascii_load(input) || !matrix.OK()
      || matrix.num_rows() != 2 || matrix.num_columns() != 3
      || matrix[0][0] || !matrix[0][1] || matrix[0][2]
      || !matrix[1][0] || matrix[1][1] || !matrix[1][2])
    return false;
  char suffix = 0;
  input >> suffix;
  if (suffix != 'Z')
    return false;
  std::ostringstream output;
  matrix.ascii_dump(output);
  if (output.str() != "2 x 3\n0 1 0 \n1 0 1 \n")
    return false;
  Bit_Matrix copy;
  std::istringstream round_trip(output.str());
  return copy.ascii_load(round_trip) && copy == matrix && copy.OK();
}


/*!
  @verifies PPL-SPEC-000462
  @verifies PPL-SPEC-000463
  @verifies PPL-SPEC-000466
  @verifies PPL-SPEC-000468
  @verifies PPL-SPEC-000471
*/
bool
bit_matrix_has_pattern(const Bit_Matrix& matrix, dimension_type nrows,
                       dimension_type ncols) {
  if (!matrix.OK() || matrix.num_rows() != nrows
      || matrix.num_columns() != ncols)
    return false;
  for (dimension_type i = 0; i != nrows; ++i) {
    const unsigned mask = static_cast<unsigned>((3 * i + 7) % 16);
    for (dimension_type j = 0; j != ncols; ++j) {
      bool expected = false;
      for (unsigned k = 0; k != matrix_bit_positions.size(); ++k)
        expected = expected || (j == matrix_bit_positions[k]
                               && (mask & (1U << k)) != 0);
      if (matrix[i][j] != expected)
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000462
  @verifies PPL-SPEC-000463
  @verifies PPL-SPEC-000466
  @verifies PPL-SPEC-000468
  @verifies PPL-SPEC-000471
  @verifies PPL-SPEC-000472
*/
void
fill_bit_matrix_pattern(Bit_Matrix& matrix) {
  for (dimension_type i = 0; i != matrix.num_rows(); ++i) {
    const unsigned mask = static_cast<unsigned>((3 * i + 7) % 16);
    for (unsigned k = 0; k != matrix_bit_positions.size(); ++k)
      if (matrix_bit_positions[k] < matrix.num_columns()
          && (mask & (1U << k)) != 0)
        matrix[i].set(matrix_bit_positions[k]);
  }
}

/*! @verifies PPL-SPEC-000463 Checks independent copy/assignment and complete ownership swaps.
    @verifies PPL-SPEC-000471 Checks preserved values after copying and swapping.
*/
bool
bit_matrix_copy_assignment_and_swap_keep_independent_storage() {
  const dimension_type ncols = 2 * GMP_NUMB_BITS + 8;
  Bit_Matrix original(37, ncols);
  fill_bit_matrix_pattern(original);
  Bit_Matrix copied(original);
  Bit_Matrix assigned(1, 1);
  assigned[0].set(0);
  if (&(assigned = original) != &assigned)
    return false;
  const Bit_Matrix& alias = assigned;
  if (&(assigned = alias) != &assigned)
    return false;
  original.clear();
  copied[1].clear();
  if (!bit_matrix_has_pattern(assigned, 37, ncols) || !original.OK()
      || original.num_rows() != 0 || original.num_columns() != 0)
    return false;
  // Copy mutation and source destruction must not alter the assigned value.
  copied.clear();
  swap(original, assigned);
  if (!bit_matrix_has_pattern(original, 37, ncols)
      || !bit_matrix_has_pattern(assigned, 0, 0))
    return false;
  original.m_swap(original);
  return bit_matrix_has_pattern(original, 37, ncols);
}

/*! @verifies PPL-SPEC-000462 Checks zero extents independently.
    @verifies PPL-SPEC-000463 Checks replacement assignment for empty and populated shapes.
*/
bool
bit_matrix_assignment_replaces_empty_and_nonempty_shapes() {
  const std::array<std::array<dimension_type, 2>, 5> dimensions
    = {{{{0, 0}}, {{0, 9}}, {{7, 0}}, {{1, 1}},
        {{9, 2 * GMP_NUMB_BITS + 8}}}};
  Bit_Matrix result(31, 2 * GMP_NUMB_BITS + 8);
  fill_bit_matrix_pattern(result);
  for (const auto& shape : dimensions) {
    Bit_Matrix source(shape[0], shape[1]);
    fill_bit_matrix_pattern(source);
    result = source;
    source.clear();
    if (!bit_matrix_has_pattern(result, shape[0], shape[1]))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000472 Checks malformed/truncated loads and live clear/reuse after rejection.
*/
bool
bit_matrix_ascii_rejection_allows_clear_and_reuse() {
  const std::array<const char*, 8> invalid
    = {{"", "rows x 2", "2 : 3", "2 x columns", "2 x",
        "2 x 2 0", "2 x 2 0 X 1 0", "1 x 2 1 X"}};
  for (const char* text : invalid) {
    Bit_Matrix matrix(7, 2 * GMP_NUMB_BITS + 8);
    fill_bit_matrix_pattern(matrix);
    std::istringstream bad(text);
    if (matrix.ascii_load(bad))
      return false;
    // Failed input need not preserve the previous contents. Explicitly
    // clear before retrying, rather than imposing a rollback contract.
    matrix.clear();
    std::istringstream good("2 x 3\n0 1 0\n1 0 1\nTAIL");
    if (!matrix.ascii_load(good) || !matrix.OK()
        || matrix.num_rows() != 2 || matrix.num_columns() != 3)
      return false;
    for (dimension_type i = 0; i != 2; ++i)
      for (dimension_type j = 0; j != 3; ++j)
        if (matrix[i][j] != (i == 0 ? j == 1 : j != 1))
          return false;
    std::string trailing;
    if (!(good >> trailing) || trailing != "TAIL")
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000466 Checks clear and rebuilding after zero-column storage histories.
    @verifies PPL-SPEC-000468 Checks sorting and duplicate collapse at zero width.
*/
bool
bit_matrix_zero_column_sort_and_rebuild() {
  for (dimension_type nrows : {0U, 1U, 17U, 33U}) {
    Bit_Matrix matrix(nrows, 0);
    matrix.sort_rows();
    const dimension_type unique = nrows == 0 ? 0 : 1;
    if (!matrix.OK() || matrix.num_rows() != unique
        || matrix.num_columns() != 0)
      return false;
    Bit_Row empty;
    Bit_Row missing;
    missing.set(0);
    if (matrix.sorted_contains(empty) != (unique != 0)
        || matrix.sorted_contains(missing))
      return false;
    matrix.resize(37, 2 * GMP_NUMB_BITS + 8);
    fill_bit_matrix_pattern(matrix);
    if (!bit_matrix_has_pattern(matrix, 37, 2 * GMP_NUMB_BITS + 8))
      return false;
  }
  return true;
}


/*!
  @verifies PPL-SPEC-000368
*/
dimension_type
independent_capacity(const Dense_Row& row) {
  return static_cast<dimension_type>
    (row.external_memory_in_bytes() / sizeof(Coefficient)) + 11;
}

/*!
  @verifies PPL-SPEC-000368
*/
dimension_type
independent_capacity(const Sparse_Row& row) {
  // Sparse_Row ignores the capacity argument and owns its own tree storage.
  return row.size() + 11;
}

/*!
  @verifies PPL-SPEC-000367
  @verifies PPL-SPEC-000368
*/
template <typename Row>
void
prepare_append(Matrix<Row>& matrix, bool spare) {
  if (spare) {
    matrix.reserve_rows(64);
  }
  else {
    while (matrix.num_rows() < matrix.capacity()) {
      matrix.add_zero_rows(1);
    }
  }
}

/*!
  @verifies PPL-SPEC-000368
*/
template <typename Row>
bool
external_recycled_rows() {
  for (dimension_type width : {0U, 1U, 3U, 17U}) {
    for (bool spare : {false, true}) {
      Matrix<Row> matrix(1, width);
      if (width != 0) {
        matrix[0][0] = 19;
      }
      prepare_append(matrix, spare);
      const dimension_type old_rows = matrix.num_rows();
      const dimension_type old_capacity = matrix.capacity();
      Row donor(width, independent_capacity(matrix[0]));
      const Coefficient* storage = nullptr;
      if (width != 0) {
        donor[0] = 7;
        if (width > 1) {
          donor[width - 1] = -5;
        }
        storage = &donor[0];
      }
      matrix.add_recycled_row(donor);
      if (!matrix.OK() || !donor.OK() || donor.size() != width
          || matrix.num_rows() != old_rows + 1
          || matrix.num_columns() != width
          || (spare && matrix.capacity() != old_capacity)
          || (!spare && matrix.capacity() <= old_capacity)) {
        return false;
      }
      if (width != 0 && &matrix[old_rows][0] != storage) {
        return false;
      }
      const Row& zero = donor;
      for (dimension_type j = 0; j != width; ++j) {
        if (zero[j] != 0) {
          return false;
        }
      }
      donor.resize(width + 3);
      donor[width + 2] = 42;
      const Matrix<Row>& result = matrix;
      for (dimension_type i = 0; i != result.num_rows(); ++i) {
        for (dimension_type j = 0; j != width; ++j) {
          const int expected
            = i == old_rows ? (j == 0 ? 7 : (j == width - 1 ? -5 : 0))
                            : (i == 0 && j == 0 ? 19 : 0);
          if (result[i][j] != expected) {
            return false;
          }
        }
      }
      if (!matrix.OK() || !donor.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! Checks independent dense donors, transferred storage and zero source.
    @verifies PPL-SPEC-000368 Checks independent dense donors, transferred storage and zero source.
*/
bool
matrix_recycles_external_dense_rows() {
  return external_recycled_rows<Dense_Row>();
}

/*! Checks independent sparse donors, transferred storage and zero source.
    @verifies PPL-SPEC-000368 Checks independent sparse donors, transferred storage and zero source.
*/
bool
matrix_recycles_external_sparse_rows() {
  return external_recycled_rows<Sparse_Row>();
}

/*!
  @verifies PPL-SPEC-000367
*/
template <typename Row>
bool
copied_self_rows() {
  for (dimension_type width : {0U, 1U, 3U, 17U}) {
    for (bool spare : {false, true}) {
      Matrix<Row> matrix(1, width);
      if (width != 0) {
        matrix[0][0] = 7;
        if (width > 1) {
          matrix[0][width - 1] = -5;
        }
      }
      prepare_append(matrix, spare);
      const dimension_type old_rows = matrix.num_rows();
      const dimension_type old_capacity = matrix.capacity();
      matrix.add_row(matrix[0]);
      if (!matrix.OK() || matrix.num_rows() != old_rows + 1
          || matrix.num_columns() != width
          || (spare && matrix.capacity() != old_capacity)
          || (!spare && matrix.capacity() <= old_capacity)) {
        return false;
      }
      const Matrix<Row>& result = matrix;
      for (dimension_type i = 0; i != result.num_rows(); ++i) {
        for (dimension_type j = 0; j != width; ++j) {
          const int expected
            = i == 0 || i == old_rows
              ? (j == 0 ? 7 : (j == width - 1 ? -5 : 0)) : 0;
          if (result[i][j] != expected) {
            return false;
          }
        }
      }
      if (width != 0) {
        if (&matrix[0][0] == &matrix[old_rows][0]) {
          return false;
        }
        matrix[old_rows][0] = 31;
        if (result[0][0] != 7 || !matrix.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! Checks target-borrowed source capture before storage growth.
    @verifies PPL-SPEC-000367 Checks target-borrowed source capture before storage growth.
*/
bool
matrix_copies_its_own_rows_before_growth() {
  return copied_self_rows<Dense_Row>() && copied_self_rows<Sparse_Row>();
}

#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))

void
recycling_assertion_abort(int) {
  // Avoid core files and desktop crash reports from deliberate failures.
  _exit(78);
}

template <typename Row>
void
violate_recycling_contract(unsigned which) {
  Matrix<Row> matrix(1, 3);
  if (which < 2) {
    prepare_append(matrix, which == 1);
    matrix[0][0] = 7;
    matrix.add_recycled_row(matrix[0]);
  }
  else {
    Row donor(which == 2 ? 2 : 4);
    matrix.add_recycled_row(donor);
  }
}

template <typename Row>
bool
recycling_contract_assertions() {
  for (unsigned which = 0; which != 4; ++which) {
    std::array<int, 2> descriptors;
    if (pipe(descriptors.data()) != 0) {
      return false;
    }
    std::cout.flush();
    std::cerr.flush();
    const pid_t child = fork();
    if (child == -1) {
      close(descriptors[0]);
      close(descriptors[1]);
      return false;
    }
    if (child == 0) {
      close(descriptors[0]);
      if (dup2(descriptors[1], STDERR_FILENO) == -1
          || std::signal(SIGABRT, recycling_assertion_abort) == SIG_ERR) {
        _exit(91);
      }
      close(descriptors[1]);
      alarm(5);
      try {
        violate_recycling_contract<Row>(which);
      }
      catch (...) {
        _exit(92);
      }
      _exit(93);
    }
    close(descriptors[1]);
    std::string diagnostic;
    std::array<char, 512> buffer;
    bool read_ok = true;
    for (;;) {
      const ssize_t count = read(descriptors[0], buffer.data(), buffer.size());
      if (count > 0) {
        diagnostic.append(buffer.data(), static_cast<size_t>(count));
      }
      else if (count == 0) {
        break;
      }
      else if (errno != EINTR) {
        read_ok = false;
        break;
      }
    }
    close(descriptors[0]);
    int status;
    pid_t waited;
    do {
      waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);
    const char* expected = which < 2 ? "&y != &row"
                                     : "y.size() == num_columns()";
    const bool ok = read_ok && waited == child && WIFEXITED(status)
      && WEXITSTATUS(status) == 78
      && diagnostic.find(expected) != std::string::npos;
    nout << "recycled-row assertion: case=" << which << "; checked=" << ok
         << '\n';
    if (!ok) {
      nout << diagnostic;
      return false;
    }
  }
  return true;
}

#endif // !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))

/*! Checks assertion-enabled rejected donor aliases and mismatched widths.
    @verifies PPL-SPEC-000368 Checks assertion-enabled rejected donor aliases and mismatched widths.
*/
bool
matrix_checks_recycled_row_preconditions() {
#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
  return recycling_contract_assertions<Dense_Row>()
    && recycling_contract_assertions<Sparse_Row>();
#else
  nout << "recycled-row assertion subprocesses require assertions and POSIX.\n";
  return true;
#endif // !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
}

// These are direct checker tests, not numerical operations on a malformed
// domain. Each row remains a valid nonnegative GMP bit set. Only the
// matrix's declared-width condition is temporarily false, and OK() is the
// only matrix operation used until the offending bits have been removed.
/*! @verifies PPL-SPEC-000464 Checks restoration of borrowed rows before further matrix operations.
    @verifies PPL-SPEC-000473 Checks every subset of out-of-width rows and valid restored states.
*/
bool
bit_matrix_checker_matches_declared_width_after_public_row_mutations() {
  for (dimension_type width : {dimension_type(0), dimension_type(1),
       dimension_type(GMP_NUMB_BITS - 1), dimension_type(GMP_NUMB_BITS),
       dimension_type(GMP_NUMB_BITS + 1), dimension_type(2*GMP_NUMB_BITS + 3)}) {
    Bit_Matrix matrix(3, width);
    for (dimension_type i = 0; i != 3; ++i) {
      if (width != 0)
        matrix[i].set((i*7) % width);
    }
    const Bit_Matrix original(matrix);
    // The subset mask independently specifies which rows have a set bit
    // outside [0,width). The checker must accept exactly the empty subset.
    for (unsigned subset = 0; subset != 8; ++subset) {
      for (dimension_type i = 0; i != 3; ++i) {
        if ((subset & (1U << i)) != 0)
          matrix[i].set(width + i*GMP_NUMB_BITS);
      }
      std::ostringstream diagnostic;
      bool accepted;
      {
        struct Restore_Stream {
          std::streambuf* previous;
          ~Restore_Stream() { std::cerr.rdbuf(previous); }
        } restore = {std::cerr.rdbuf(diagnostic.rdbuf())};
        accepted = matrix.OK();
      }
      const bool expected = subset == 0;
      bool diagnostic_matches = diagnostic.str().empty();
#ifndef PPL_NDEBUG
      diagnostic_matches = expected ? diagnostic_matches
        : diagnostic.str().find("is a row with too many bits!")
            != std::string::npos;
#endif // !defined(PPL_NDEBUG)
      for (dimension_type i = 0; i != 3; ++i) {
        if ((subset & (1U << i)) != 0)
          matrix[i].clear(width + i*GMP_NUMB_BITS);
      }
      if (accepted != expected || !diagnostic_matches
          || !matrix.OK() || matrix != original) {
        nout << "bit-width checker: width=" << width
             << "; out-of-width rows=" << subset
             << "; accepted=" << accepted
             << "; diagnostic=" << diagnostic.str() << '\n';
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(randomized_dense_matrix_serialization_roundtrip);
  DO_TEST(sparse_matrix_resize_adds_zero_rows_and_columns);
  DO_TEST(sparse_matrix_permutation_cycles);
  DO_TEST(sparse_matrix_swap_exchanges_dimensions_and_storage);
  DO_TEST(sparse_matrix_iterators_visit_rows_in_order);
  DO_TEST(append_sparse_matrix_row_copy);
  DO_TEST(dense_row_zero_insertion_preserves_values_and_limbs);
  DO_TEST(dense_row_resize_reuses_and_relocates_live_coefficients);
  DO_TEST(dense_row_copies_own_independent_limbs);
  DO_TEST(dense_row_allocation_failures_preserve_owned_prefix);
  DO_TEST(dense_matrix_column_removal_reuses_owned_coefficients);
  DO_TEST(bit_matrix_rectangular_transposition_preserves_literals);
  DO_TEST(bit_matrix_resize_and_trailing_zero_columns);
  DO_TEST(bit_matrix_recycles_rows_through_repeated_growth);
  DO_TEST(bit_matrix_sort_unique_and_lookup_follow_literal_order);
  DO_TEST(bit_matrix_ascii_round_trip_replaces_old_bits);
  DO_TEST(bit_matrix_copy_assignment_and_swap_keep_independent_storage);
  DO_TEST(bit_matrix_assignment_replaces_empty_and_nonempty_shapes);
  DO_TEST(bit_matrix_ascii_rejection_allows_clear_and_reuse);
  DO_TEST(bit_matrix_zero_column_sort_and_rebuild);
  DO_TEST(matrix_recycles_external_dense_rows);
  DO_TEST(matrix_recycles_external_sparse_rows);
  DO_TEST(matrix_copies_its_own_rows_before_growth);
  DO_TEST(matrix_checks_recycled_row_preconditions);
  DO_TEST(bit_matrix_checker_matches_declared_width_after_public_row_mutations);
END_MAIN
