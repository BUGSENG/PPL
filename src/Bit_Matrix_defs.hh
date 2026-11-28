/* Bit_Matrix class declaration.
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

#ifndef PPL_BIT_MATRIX_DEFS_HH
#define PPL_BIT_MATRIX_DEFS_HH 1

#include "Bit_Matrix_types.hh"
#include "Linear_System_types.hh"
#include "Bit_Row_defs.hh"
#include <vector>
#include <iosfwd>

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relatesalso Bit_Matrix
  @satisfies PPL-SPEC-000463 Exchanges complete matrix owners.
*/
void swap(Bit_Matrix& x, Bit_Matrix& y);
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)

} // namespace Parma_Polyhedra_Library

/*! \if Include_Implementation_Details
  \brief
  A matrix of bits.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000461 Stores independent Boolean rows with an explicit rectangular width.

  \endif
*/
class Parma_Polyhedra_Library::Bit_Matrix {
public:
  /*! \brief
    Default constructor.

    @satisfies PPL-SPEC-000462 Constructs the empty rectangular value.
  */
  Bit_Matrix();

  /*! \brief
    Construct a bit matrix with \p n_rows rows and \p n_columns columns.

    @satisfies PPL-SPEC-000462 Constructs the specified shape with false entries.
  */
  Bit_Matrix(dimension_type n_rows, dimension_type n_columns);

  /*! \brief
    Copy constructor.

    @satisfies PPL-SPEC-000463 Copies both extents and independently owned rows.
  */
  Bit_Matrix(const Bit_Matrix& y);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000463 Releases row-vector and owned bit storage.
  */
  ~Bit_Matrix();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000463 Copies the complete rectangular value into its target.
  */
  Bit_Matrix& operator=(const Bit_Matrix& y) &;

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000463 Exchanges complete shapes and storage ownership.
  */
  void m_swap(Bit_Matrix& y) noexcept;

  /*! \brief
    Borrows the mutable row at index k, with k < num_rows().

    Retain no borrow across row relocation, erasure, reordering or owner
    destruction. Before ordinary matrix use, every set bit in the modified
    row must lie below num_columns().

    @satisfies PPL-SPEC-000464 Borrows a stored row whose set bits must respect the matrix width.
  */
  Bit_Row& operator[](dimension_type k) &;

  /*! @satisfies PPL-SPEC-000464 Requires a live lvalue owner for the borrowed result. */
  Bit_Row& operator[](dimension_type k) && = delete;

  /*! \brief
    Borrows the read-only row at index k, with k < num_rows().

    @satisfies PPL-SPEC-000464 Borrows a const stored row.
  */
  const Bit_Row& operator[](dimension_type k) const &;

  /*! @satisfies PPL-SPEC-000464 Requires a live lvalue owner for the borrowed result. */
  const Bit_Row& operator[](dimension_type k) const && = delete;

  /*! \brief
    Clears the matrix deallocating all its rows.

    @satisfies PPL-SPEC-000466 Releases row storage and establishes zero rows and columns.
  */
  void clear();

  /*! \brief
    Transposes the matrix.

    @satisfies PPL-SPEC-000467 Exchanges row and column coordinates using an independent temporary.
  */
  void transpose();

  /*! \brief
    Makes \p *this a transposed copy of \p y.

    @satisfies PPL-SPEC-000467 Installs a transposed copy, including self-aliasing.
  */
  void transpose_assign(const Bit_Matrix& y);

  /*! \brief
    Returns the maximum number of rows of a Bit_Matrix.

    @satisfies PPL-SPEC-000462 Reports the row-vector storage limit.
  */
  static dimension_type max_num_rows();

  /*! \brief
    Returns the number of columns of \p *this.

    @satisfies PPL-SPEC-000462 Reports the declared column extent.
  */
  dimension_type num_columns() const;

  /*! \brief
    Returns the number of rows of \p *this.

    @satisfies PPL-SPEC-000462 Reports the stored row extent.
  */
  dimension_type num_rows() const;

  /*! \brief
    Sorts the rows and removes duplicates.

    @satisfies PPL-SPEC-000468 Sorts by least-differing-bit order and removes equal row values.
  */
  void sort_rows();

  /*! \brief
    Looks for \p row in \p *this, which is assumed to be sorted.

    \return
      <CODE>true</CODE> if \p row belongs to \p *this, false otherwise.

      \param row
      The row that will be searched for in the matrix.

      Given a sorted bit matrix (this ensures better efficiency),
      tells whether it contains the given row.

    @satisfies PPL-SPEC-000469 Searches an actually sorted row sequence for an exact bit-set value.
  */
  bool sorted_contains(const Bit_Row& row) const;

  /*! \brief
    Adds \p row to \p *this.

    \param row
      The row whose implementation will be recycled.

      Require a live donor outside this matrix whose set bits all lie below
    num_columns(). Upon successful return row is empty and reusable; its
    prior storage belongs to the appended row.

    @satisfies PPL-SPEC-000470 Transfers an external width-compatible donor into the appended row.
  */
  void add_recycled_row(Bit_Row& row);

  /*! \brief
    Removes the last \p n rows.

    @satisfies PPL-SPEC-000466 Drops the specified trailing rows.
  */
  void remove_trailing_rows(dimension_type n);

  /*! \brief
    Removes the last \p n columns.

    The last \p n columns of the matrix are all made of zeros.
      If such an assumption is not met, the behavior is undefined.

    @satisfies PPL-SPEC-000466 Drops already-zero trailing columns.
  */
  void remove_trailing_columns(dimension_type n);

  /*! \brief
    Resizes the matrix copying the old contents.

    @satisfies PPL-SPEC-000465 Preserves the common rectangle and initializes introduced entries to false.
  */
  void resize(dimension_type new_n_rows, dimension_type new_n_columns);

  /*! \brief
    Tests bit-row validity and whether every set bit lies within width.

    Require live inspectable rows. Empty row sequences pass at any admitted
    width; this query does not change values or repair out-of-width bits.

    @satisfies PPL-SPEC-000473 Checks row validity and the declared-width invariant.
  */
  bool OK() const;

  /*! @fn void ascii_dump(std::ostream& s) const
      \brief Writes shape and row-major numeric Boolean tokens to s.

      @satisfies PPL-SPEC-000472 Emits the complete rectangular ASCII value.
  */
  /*! @fn void ascii_dump() const
      \brief Writes the reloadable bit matrix to the diagnostic stream.

      @satisfies PPL-SPEC-000472 Emits ASCII to the diagnostic stream.
  */
  /*! @fn void print() const
      \brief Reports that Bit_Matrix has no user-level output operator.

      @satisfies PPL-SPEC-000472 Reports the absence of a user-level output operator.
  */
  PPL_OUTPUT_DECLARATIONS

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.

  @satisfies PPL-SPEC-000472 Loads shape and row-major integer truth values.
    Integer zero denotes false; every nonzero integer denotes true. Consume
    exactly the shape's entry count and leave following input available.
    The matrix remains live and valid after parse failure. A matrix with
    rows but no columns must provide, after the shape line, the line that
    ascii_dump() writes for each row, so that the storage allocated is
    proportional to the input read.

  */
  bool ascii_load(std::istream& s);

  //! Load a current cache with its expected shape, or skip an obsolete cache.
  bool ascii_load_cache(std::istream& s, bool current,
                        dimension_type rows, dimension_type columns);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000473 Adds the matrix object to its allocated external storage.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000473 Accounts for vector capacity and each owned row allocation.
  */
  memory_size_type external_memory_in_bytes() const;

#ifndef NDEBUG
  /*! \brief
    Checks whether \p *this is sorted.

    It does NOT check for duplicates.

    @satisfies PPL-SPEC-000473 Checks nondecreasing row order while admitting duplicates.
  */
  bool check_sorted() const;
#endif

private:
  //! Contains the rows of the matrix.
  std::vector<Bit_Row> rows;

  //! Size of the initialized part of each row.
  dimension_type row_size;

  bool load_entries(std::istream& s, bool retain,
                    dimension_type expected_rows, dimension_type expected_columns);

  /*! \brief
    Ordering predicate (used when implementing the sort algorithm).

    \ingroup PPL_CXX_interface
    @satisfies PPL-SPEC-000468
    @satisfies PPL-SPEC-000469
  */
  struct Bit_Row_Less_Than {
    bool operator()(const Bit_Row& x, const Bit_Row& y) const;
  };

  template <typename Row>
  friend class Parma_Polyhedra_Library::Linear_System;
};

namespace Parma_Polyhedra_Library {

/*! \if Include_Implementation_Details
  \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are equal.

  \relatesalso Bit_Matrix
  @satisfies PPL-SPEC-000471 Compares both extents and every corresponding row value.

  \endif

  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The bit matrix operand.
  \param y
  The bit matrix operand.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are equal.
*/
bool operator==(const Bit_Matrix& x, const Bit_Matrix& y);

} // namespace Parma_Polyhedra_Library

#include "Bit_Matrix_inlines.hh"

#endif // !defined(PPL_BIT_MATRIX_DEFS_HH)
