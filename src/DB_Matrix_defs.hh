/* DB_Matrix class declaration.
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

#ifndef PPL_DB_MATRIX_DEFS_HH
#define PPL_DB_MATRIX_DEFS_HH 1

#include "DB_Matrix_types.hh"
#include "globals_defs.hh"
#include "DB_Row_defs.hh"
#include "Checked_Number_types.hh"
#include "Rounding_Dir_defs.hh"
#include <vector>
#include <cstddef>
#include <iosfwd>

namespace Parma_Polyhedra_Library {

namespace IO_Operators {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::DB_Matrix
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000763 Writes unframed mathematical row presentation and returns the supplied stream. */
template <typename T>
std::ostream&
operator<<(std::ostream& s, const DB_Matrix<T>& c);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  The base class for the square matrices.

  \ingroup PPL_CXX_interface
  The template class DB_Matrix<T> allows for the representation of
  a square matrix of T objects.
  Each DB_Matrix<T> object can be viewed as a multiset of DB_Row<T>.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000751 Owns a square coordinate-indexed array of bound entries. */
template <typename T>
class Parma_Polyhedra_Library::DB_Matrix {
public:
  /*! \brief
    Returns the maximum number of rows a DB_Matrix can handle.

    @satisfies PPL-SPEC-000752 Reports the row-container count limit.
  */
  static dimension_type max_num_rows();

  /*! \brief
    Returns the maximum number of columns a DB_Matrix can handle.

    @satisfies PPL-SPEC-000752 Reports the coefficient-row count limit.
  */
  static dimension_type max_num_columns();

  /*! \brief
    Builds an empty matrix.

    DB_Rows' size and capacity are initialized to \f$0\f$.

    @satisfies PPL-SPEC-000752 Constructs an empty square owner.
  */
  DB_Matrix();

  /*! \brief
    Builds a square matrix having the specified dimension.

    @satisfies PPL-SPEC-000752 Constructs every square coordinate as positive infinity.
    @satisfies PPL-SPEC-000766 Releases incomplete matrix resources if construction fails.
  */
  explicit DB_Matrix(dimension_type n_rows);

  /*! \brief
    Copy constructor.

    @satisfies PPL-SPEC-000753 Copies all coordinate values into independently owned rows.
    @satisfies PPL-SPEC-000766 Cleans every completed row if copying fails.
  */
  DB_Matrix(const DB_Matrix& y);

  /*! \brief
    Constructs a conservative approximation of \p y.

    @satisfies PPL-SPEC-000754 Constructs independent coordinatewise upward-converted bounds.
    @satisfies PPL-SPEC-000766 Cleans every completed row if conversion construction fails.
  */
  template <typename U>
  explicit DB_Matrix(const DB_Matrix<U>& y);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000752 Destroys every remaining owned row and coefficient.
    @satisfies PPL-SPEC-000766 Releases every completed object in the permitted exceptional states.
  */
  ~DB_Matrix();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000755 Replaces the square value on success and preserves ownership for cleanup on failure.
  */
  DB_Matrix& operator=(const DB_Matrix& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*! \brief
    A read-only iterator over the rows of the matrix.

    \ingroup PPL_CXX_interface
  */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
  /*!
    @satisfies PPL-SPEC-000758 Borrows read-only forward positions on the actual row objects. */
  class const_iterator {
  private:
    typedef typename std::vector<DB_Row<T> >::const_iterator Iter;
    //! The const iterator on the rows' vector \p rows.
    Iter i;

  public:
    typedef std::forward_iterator_tag iterator_category;
    typedef typename std::iterator_traits<Iter>::value_type value_type;
    typedef typename std::iterator_traits<Iter>::difference_type
    difference_type;
    typedef typename std::iterator_traits<Iter>::pointer pointer;
    typedef typename std::iterator_traits<Iter>::reference reference;

    /*! \brief
      Default constructor.

      @satisfies PPL-SPEC-000758 Value-initializes the underlying singular row position.
    */
    const_iterator();

    /*! \brief
      Builds a const iterator on the matrix starting from
      an iterator \p b on the elements of the vector \p rows.

  @satisfies PPL-SPEC-000758 Copies the supplied compatible row-vector position.
  */
    explicit const_iterator(const Iter& b);

    /*! \brief
      Ordinary copy constructor.

      @satisfies PPL-SPEC-000758 Copies the borrowed row position.
    */
    const_iterator(const const_iterator& y);

    /*! \brief
      Assignment operator.

      @satisfies PPL-SPEC-000758 Assigns the borrowed row position.
    */
    const_iterator& operator=(const const_iterator& y);

    /*! \brief
      Dereference operator.

      @satisfies PPL-SPEC-000758 Borrows the exact occupied const row.
    */
    reference operator*() const;

    /*! \brief
      Indirect member selector.

      @satisfies PPL-SPEC-000758 Returns the exact occupied const row pointer.
    */
    pointer operator->() const;

    /*! \brief
      Prefix increment operator.

      @satisfies PPL-SPEC-000758 Advances to the following row and returns this wrapper.
    */
    const_iterator& operator++();

    /*! \brief
      Postfix increment operator.

      @satisfies PPL-SPEC-000758 Advances while returning the preceding row position.
    */
    const_iterator operator++(int);

    /*! \brief
      Returns <CODE>true</CODE> if and only if
      \p *this and \p y are identical.

  @satisfies PPL-SPEC-000758 Compares compatible row-position identity.
  */
    /*! Inequality expressions negate this comparison through C++20 rewriting.
    */
    bool operator==(const const_iterator& y) const;


  };

  /*! \brief
    Returns the const_iterator pointing to the first row,
    if \p *this is not empty;
    otherwise, returns the past-the-end const_iterator.

  @satisfies PPL-SPEC-000758 Returns the first read-only row position or empty end.
  */
  const_iterator begin() const &;

  /*! @satisfies PPL-SPEC-000757 Requires a live lvalue owner for the borrowed result. */
  const_iterator begin() const && = delete;

  /*! \brief
    Returns the past-the-end const_iterator.

    @satisfies PPL-SPEC-000758 Returns the one-past read-only row position.
  */
  const_iterator end() const &;

  /*! @satisfies PPL-SPEC-000757 Requires a live lvalue owner for the borrowed result. */
  const_iterator end() const && = delete;

private:
  template <typename U> friend class DB_Matrix;

  //! The rows of the matrix.
  std::vector<DB_Row<T> > rows;

  //! Size of the initialized part of each row.
  dimension_type row_size;

  /*! \brief
    Capacity allocated for each row, i.e., number of
    <CODE>long</CODE> objects that each row can contain.
  */
  dimension_type row_capacity;

public:
  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000756 Exchanges complete owners together with logical dimensions and capacities.
  */
  void m_swap(DB_Matrix& y);

  /*! \brief
    Makes the matrix grow by adding more rows and more columns.

    \param new_n_rows
      The number of rows and columns of the resized matrix.

      A new matrix, with the specified dimension, is created.
      The contents of the old matrix are copied in the upper, left-hand
      corner of the new matrix, which is then assigned to \p *this.

    @satisfies PPL-SPEC-000759 Preserves the old square and introduces positive-infinite new coordinates.
  */
  void grow(dimension_type new_n_rows);

  /*! \brief
    Resizes the matrix without worrying about the old contents.

    \param new_n_rows
      The number of rows and columns of the resized matrix.

      A new matrix, with the specified dimension, is created without copying
      the content of the old matrix and assigned to \p *this.

    @satisfies PPL-SPEC-000760 Establishes the requested square without promising old cell values.
  */
  void resize_no_copy(dimension_type new_n_rows);

  /*! \brief
    Returns the number of rows in the matrix.

    @satisfies PPL-SPEC-000757 Returns the square dimension.
  */
  dimension_type num_rows() const;

  //! \name Subscript operators.
  //@{
  /*! \brief
    Returns a reference to the \p k-th row of the matrix.

    @satisfies PPL-SPEC-000757 Borrows the actual indexed mutable row.
  */
  DB_Row<T>& operator[](dimension_type k) &;

  /*! @satisfies PPL-SPEC-000758 Requires a live lvalue owner for the borrowed result. */
  DB_Row<T>& operator[](dimension_type k) && = delete;

  /*! \brief
    Returns a constant reference to the \p k-th row of the matrix.

    @satisfies PPL-SPEC-000757 Borrows the actual indexed const row.
  */
  const DB_Row<T>& operator[](dimension_type k) const &;

  /*! @satisfies PPL-SPEC-000758 Requires a live lvalue owner for the borrowed result. */
  const DB_Row<T>& operator[](dimension_type k) const && = delete;
  //@}

  PPL_OUTPUT_DECLARATIONS

  /*! @fn void ascii_dump(std::ostream& s) const
      \brief Writes dimension and exact row-major bound tokens to s.

      @satisfies PPL-SPEC-000761 Writes the dimension and exact row-major bound tokens.
  */

  /*! @fn void ascii_dump() const
      \brief Writes the reloadable bound record to the diagnostic stream.

      @satisfies PPL-SPEC-000761 Writes the framed bound record to the configured diagnostic stream.
  */

  /*! @fn void print() const
      \brief Writes the rows without a dimension header to the diagnostic stream.

      @satisfies PPL-SPEC-000763 Displays the matrix using its user-level row presentation.
  */


  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.

  @satisfies PPL-SPEC-000762 Loads one complete exact finite/positive-infinite bound record.
    Accept exact finite or positive-infinite tokens in the selected profile.
    A rejected or exceptional load may leave a partial replacement; do not
    infer an old or new complete value. Completed storage remains owned for
    destruction or complete replacement. No rollback is promised.

  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000764 Accounts for the wrapper and complete owned row storage.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000764 Accounts for row-vector capacity and each known-capacity row allocation.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Tests square metadata and each row's size and non-NaN validity.

    This does not establish shortest-path closure, consistency or any
    higher-level diagonal convention. Storage must be safely inspectable;
    this query does not give a useful value guarantee after a failed load.

    @satisfies PPL-SPEC-000765 Checks square storage metadata and every row validity outcome.
  */
  bool OK() const;
};

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relates DB_Matrix
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000756 Exchanges complete matrix owners. */
template <typename T>
void swap(DB_Matrix<T>& x, DB_Matrix<T>& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are identical.

  \relates DB_Matrix
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000757 Compares dimensions and every coordinate value.
  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The matrix operand.
  \param y
  The matrix operand.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
template <typename T>
bool operator==(const DB_Matrix<T>& x, const DB_Matrix<T>& y);

/*! \if Include_Implementation_Details
  \brief
  Computes a directed rectilinear distance of stored bound arrays.

  For equal dimensions, store in r an approximation of the sum of absolute
  entry differences.

  Use all n*n stored coordinates, including the diagonal. Matching positive
  infinities contribute zero; one unmatched infinity makes the result
  positive infinity. Equal zero-size matrices have distance zero. NaN and
  negative infinity are outside the admitted domain. Unequal dimensions
  return false before changing r or scratch; true denotes successful
  numerical completion and need not mean an exact result.

  Request supported directed rounding and intermediate conversions and
  arithmetic. The three workspaces must be pairwise distinct and disjoint
  from matrix entries. r may overlap one workspace or one source entry when
  types permit; use source values on entry. Other numerical failures retain
  their selected policy's output guarantees, without general rollback.

  \relates DB_Matrix
  @satisfies PPL-SPEC-000767
  @satisfies PPL-SPEC-000770

  \endif
*/
template <typename Temp, typename To, typename T>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const DB_Matrix<T>& x,
                                 const DB_Matrix<T>& y,
                                 Rounding_Dir dir,
                                 Temp& tmp0,
                                 Temp& tmp1,
                                 Temp& tmp2);

/*! \if Include_Implementation_Details
  \brief
  Computes a directed Euclidean distance of stored bound arrays.

  For equal dimensions, store in r an approximation of the square root of
  the sum of squared entry differences.

  Use all n*n stored coordinates, including the diagonal. Matching positive
  infinities contribute zero; one unmatched infinity makes the result
  positive infinity. Equal zero-size matrices have distance zero. NaN and
  negative infinity are outside the admitted domain. Unequal dimensions
  return false before changing r or scratch; true denotes successful
  numerical completion and need not mean an exact result.

  Request supported directed rounding and intermediate conversions and
  arithmetic. The three workspaces must be pairwise distinct and disjoint
  from matrix entries. r may overlap one workspace or one source entry when
  types permit; use source values on entry. Other numerical failures retain
  their selected policy's output guarantees, without general rollback.

  \relates DB_Matrix
  @satisfies PPL-SPEC-000768
  @satisfies PPL-SPEC-000770

  \endif
*/
template <typename Temp, typename To, typename T>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const DB_Matrix<T>& x,
                               const DB_Matrix<T>& y,
                               Rounding_Dir dir,
                               Temp& tmp0,
                               Temp& tmp1,
                               Temp& tmp2);

/*! \if Include_Implementation_Details
  \brief
  Computes a directed maximum distance of stored bound arrays.

  For equal dimensions, store in r an approximation of the largest absolute
  entry difference.

  Use all n*n stored coordinates, including the diagonal. Matching positive
  infinities contribute zero; one unmatched infinity makes the result
  positive infinity. Equal zero-size matrices have distance zero. NaN and
  negative infinity are outside the admitted domain. Unequal dimensions
  return false before changing r or scratch; true denotes successful
  numerical completion and need not mean an exact result.

  Request supported directed rounding and intermediate conversions and
  arithmetic. The three workspaces must be pairwise distinct and disjoint
  from matrix entries. r may overlap one workspace or one source entry when
  types permit; use source values on entry. Other numerical failures retain
  their selected policy's output guarantees, without general rollback.

  \relates DB_Matrix
  @satisfies PPL-SPEC-000769
  @satisfies PPL-SPEC-000770

  \endif
*/
template <typename Temp, typename To, typename T>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                const DB_Matrix<T>& x,
                                const DB_Matrix<T>& y,
                                Rounding_Dir dir,
                                Temp& tmp0,
                                Temp& tmp1,
                                Temp& tmp2);

} // namespace Parma_Polyhedra_Library

#include "DB_Matrix_inlines.hh"
#include "DB_Matrix_templates.hh"

#endif // !defined(PPL_DB_MATRIX_DEFS_HH)
