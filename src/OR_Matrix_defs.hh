/* OR_Matrix class declaration.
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

#ifndef PPL_OR_MATRIX_DEFS_HH
#define PPL_OR_MATRIX_DEFS_HH 1

#include "OR_Matrix_types.hh"
#include "globals_defs.hh"
#include "DB_Row_defs.hh"
#include "Checked_Number_defs.hh"
#include <cstddef>
#include <iosfwd>
#include <type_traits>

#ifndef PPL_OR_MATRIX_EXTRA_DEBUG
#ifdef PPL_ABI_BREAKING_EXTRA_DEBUG
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  When PPL_OR_MATRIX_EXTRA_DEBUG evaluates to <CODE>true</CODE>, each
  instance of the class OR_Matrix::Pseudo_Row carries its own size;
  this enables extra consistency checks to be performed.
  \ingroup PPL_CXX_interface
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
#define PPL_OR_MATRIX_EXTRA_DEBUG 1
#else // !defined(PPL_ABI_BREAKING_EXTRA_DEBUG)
#define PPL_OR_MATRIX_EXTRA_DEBUG 0
#endif // !defined(PPL_ABI_BREAKING_EXTRA_DEBUG)
#endif // !defined(PPL_OR_MATRIX_EXTRA_DEBUG)

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are identical.

  \relates OR_Matrix
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000777 Compares space dimension and every stored coordinate exactly.
*/
template <typename T>
bool operator==(const OR_Matrix<T>& x, const OR_Matrix<T>& y);

namespace IO_Operators {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Output operator.

  \relates Parma_Polyhedra_Library::OR_Matrix
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000793 Writes physical rows without the reloadable space-dimension header.
*/
template <typename T>
std::ostream&
operator<<(std::ostream& s, const OR_Matrix<T>& m);

} // namespace IO_Operators

} // namespace Parma_Polyhedra_Library


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  A matrix representing octagonal constraints.

  An OR_Matrix object is a DB_Row object that allows
    the representation of a \em pseudo-triangular matrix,
    like the following:

  <PRE>
           _ _
     0    |_|_|
     1    |_|_|_ _
     2    |_|_|_|_|
     3    |_|_|_|_|_ _
     4    |_|_|_|_|_|_|
     5    |_|_|_|_|_|_|
           . . .
           _ _ _ _ _ _       _
   2n-2   |_|_|_|_|_|_| ... |_|
   2n-1   |_|_|_|_|_|_| ... |_|
           0 1 2 3 4 5  ... 2n-1

  </PRE>

    It is characterized by parameter n that defines the structure,
    and such that there are 2*n rows (and 2*n columns).
    It provides row_iterators for the access to the rows
    and element_iterators for the access to the elements.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)

/*!
  @satisfies PPL-SPEC-000771 Owns the pseudo-triangular coordinate array and its coefficient lifetime.
*/
template <typename T>
class Parma_Polyhedra_Library::OR_Matrix {
private:
  /*! \brief
    An object that behaves like a matrix's row with respect to
    the subscript operators.

    This is a borrowing view of the coefficients. Copying it copies only
    the row pointer and, in extra-debug builds, the row width. The view
    neither owns nor copies coefficients. Its subscripts require live,
    unmoved coefficients and a column within the physical row width.
    Constness of the view object preserves the coefficient type: only
    a const coefficient type makes its subscripts read-only.
    @satisfies PPL-SPEC-000778 @satisfies PPL-SPEC-000779
  */
  template <typename U>
  class Pseudo_Row {
  public:
    /*! \brief
      Copy constructor allowing the construction of a const pseudo-row
      from a non-const pseudo-row.
      Ordinary copy constructor.

      @satisfies PPL-SPEC-000778 Copies compatible coefficient borrowing bindings.
    */
    template <typename V>

    Pseudo_Row(const Pseudo_Row<V>& y);

    /*! \brief
      Destructor.

      @satisfies PPL-SPEC-000778 Releases a row-view wrapper without owning coefficients.
    */
    ~Pseudo_Row();

    /*! \brief
      Subscript operator.

      @satisfies PPL-SPEC-000779 Borrows the actual coefficient within the physical row width.
    */
    U& operator[](dimension_type k) const;

    /*! \brief
      Default constructor: creates an invalid object that has to be
      assigned.

      @satisfies PPL-SPEC-000778 Creates an unbound view requiring binding before access.
    */
    Pseudo_Row();

    /*! \brief
      Copy constructor.

      @satisfies PPL-SPEC-000778 Copies the nonowning row binding.
    */
    Pseudo_Row(const Pseudo_Row& y) = default;

    /*! \brief
      Assignment operator.

      @satisfies PPL-SPEC-000778 Rebinds the nonowning row value.
    */
    Pseudo_Row& operator=(const Pseudo_Row& y);

  private:

#if PPL_OR_MATRIX_EXTRA_DEBUG

    //! Private constructor for a Pseudo_Row with size \p s beginning at \p y.
    Pseudo_Row(U& y, dimension_type s);

#else // !PPL_OR_MATRIX_EXTRA_DEBUG

    //! Private constructor for a Pseudo_Row beginning at \p y.
    explicit Pseudo_Row(U& y);

#endif // !PPL_OR_MATRIX_EXTRA_DEBUG

    //! Holds a reference to the beginning of this row.
    U* first;

#if PPL_OR_MATRIX_EXTRA_DEBUG

    //! The size of the row.
    dimension_type size_;

    //! Returns the size of the row.
    dimension_type size() const;

#endif // PPL_OR_MATRIX_EXTRA_DEBUG

    template <typename V> friend class Pseudo_Row;
    template <typename V> friend class any_row_iterator;

    friend class OR_Matrix;
  }; // class Pseudo_Row

public:
  //! A borrowing value view of a mutable matrix row.
  typedef Pseudo_Row<T> row_reference_type;

  //! A borrowing value view of a const matrix row.
  typedef Pseudo_Row<const T> const_row_reference_type;

private:
  /*! \brief
    A row cursor shared by OR_Matrix::row_iterator and const_row_iterator.

    The supported member operations navigate and inspect rows of one matrix.
    Comparisons and differences require positions in that same matrix;
    navigation must stay between its beginning and past-the-end position.
    Dereferencing or selecting a row requires a live row, never past-the-end.
    The referenced matrix coefficients must remain alive and unmoved while
    any cursor or copied row view is used. Retaining the allocation after
    shrinking the matrix does not keep removed coefficients alive.

    Dereference and member selection borrow the row view cached inside this
    cursor. A reference or pointer to that cache may be used only while this
    cursor remains alive and unchanged. Advancing or assigning the cursor
    retargets its cache. To retain a row independently of the cursor, copy
    the view by value before changing or destroying the cursor. This copies
    no coefficients and performs no allocation. For example:
    \code
    row_iterator i = matrix.row_begin();
    row_reference_type first = *i;
    ++i;
    // first still views the original row, while its coefficients are valid.
    \endcode

    A view can also be copied from a temporary cursor within the same full
    expression. Retaining a reference or pointer to that temporary's cache
    beyond the expression is unsupported. The value returned by operator[]
    has its own view lifetime and borrows only the matrix coefficients.

    This class does not meet the complete standard-library iterator
    requirements. Its iterator_category supports existing constant-time
    dispatch, but generic algorithms and adaptors require a separate contract
    assessment. In particular, std::reverse_iterator is unsupported: its
    dereference returns a reference to the cache in a local cursor that has
    already been destroyed, so even immediate copying by the caller is unsafe.
    @satisfies PPL-SPEC-000780 @satisfies PPL-SPEC-000781
  */
  template <typename U>
  class any_row_iterator {
  public:
    typedef std::random_access_iterator_tag iterator_category;
    typedef Pseudo_Row<U> value_type;
    typedef long difference_type;
    typedef const Pseudo_Row<U>* pointer;
    typedef const Pseudo_Row<U>& reference;

    /*! \brief
      Builds a count-only endpoint for comparisons and index queries.

      This endpoint has no matrix storage and must not be navigated or
      dereferenced. For a nonempty matrix, obtain storage-backed cursors
      from row_begin() or row_end().
      When used as a matrix's endpoint, \p n_rows must equal its num_rows().

  @satisfies PPL-SPEC-000780 Creates a count-only endpoint with no coefficient storage.
  */
    any_row_iterator(dimension_type n_rows);

    /*! \brief
      Builds an iterator pointing at the beginning of an OR_Matrix whose
      first element is \p base;

      \p base must be the first coefficient of a live, nonempty matrix.

  @satisfies PPL-SPEC-000780 Binds row zero to the first live coefficient of a nonempty matrix.
  */
    explicit any_row_iterator(U& base);

    //! The first coefficient must belong to live backing storage.
    /*! @satisfies PPL-SPEC-000780 Rejects a temporary backing owner. */
    any_row_iterator(const std::remove_const_t<U>&&) = delete;

    /*! \brief
      Copy constructor allowing the construction of a const_iterator
      from a non-const iterator.

      @satisfies PPL-SPEC-000780 Copies a compatible position and independently cached row view.
    */
    template <typename V>

    any_row_iterator(const any_row_iterator<V>& y);

    /*! \brief
      Assignment operator allowing the assignment of a non-const iterator
      to a const_iterator.

      @satisfies PPL-SPEC-000780 Assigns compatible position and cached-view bindings.
    */
    template <typename V>

    any_row_iterator& operator=(const any_row_iterator<V>& y);

    /*! \brief
      Borrows this cursor's cached view of its current live row.

      The returned reference requires this cursor to remain alive and
      unchanged. Copy the view by value to retain it independently.

  @satisfies PPL-SPEC-000781 Borrows the current cursor cache while it remains alive and unchanged.
  */
    reference operator*() const;

    /*! \brief
      Returns a pointer to this cursor's cached view of its current live row.

      The returned pointer requires this cursor to remain alive and unchanged.

  @satisfies PPL-SPEC-000781 Borrows the current cursor cache while it remains alive and unchanged.
  */
    pointer operator->() const;

    /*! \brief
      Prefix increment operator.

      @satisfies PPL-SPEC-000782 Advances by one physical row and returns this cursor.
    */
    any_row_iterator& operator++();

    /*! \brief
      Postfix increment operator.

      @satisfies PPL-SPEC-000782 Advances while returning an independent old cursor.
    */
    any_row_iterator operator++(int);

    /*! \brief
      Prefix decrement operator.

      @satisfies PPL-SPEC-000782 Retreats by one physical row and returns this cursor.
    */
    any_row_iterator& operator--();

    /*! \brief
      Postfix decrement operator.

      @satisfies PPL-SPEC-000782 Retreats while returning an independent old cursor.
    */
    any_row_iterator operator--(int);

    /*! \brief
      Returns a row proxy at offset \p m without changing this iterator.

      The iterator at that offset must denote a live row of the same matrix.
      The proxy borrows the matrix coefficients. It remains usable while
      those coefficients remain alive and unmoved, independently of this
      iterator.

  @satisfies PPL-SPEC-000783 Returns the selected live row as an independent borrowing value.
  */
    value_type operator[](difference_type m) const;

    /*! \brief
      Assignment-increment operator.

      @satisfies PPL-SPEC-000783 Changes the row position by the admitted signed displacement.
    */
    any_row_iterator& operator+=(difference_type m);

    /*! \brief
      Assignment-increment operator for \p m of unsigned type.

      @satisfies PPL-SPEC-000783 Changes the row position by the admitted unsigned displacement.
    */
    template <typename Unsigned>
    any_row_iterator&
    operator+=(Unsigned m)
      requires (static_cast<Unsigned>(-1) > 0);

    /*! \brief
      Assignment-decrement operator.

      @satisfies PPL-SPEC-000783 Subtracts the admitted signed row displacement.
    */
    any_row_iterator& operator-=(difference_type m);

    /*! \brief
      Returns the difference between \p *this and \p y.

      @satisfies PPL-SPEC-000784 Returns the signed row-index difference for one matrix.
    */
    difference_type operator-(const any_row_iterator& y) const;

    /*! \brief
      Returns the sum of \p *this and \p m.

      @satisfies PPL-SPEC-000783 Returns a displaced cursor without changing this cursor.
    */
    any_row_iterator operator+(difference_type m) const;

    /*! \brief
      Returns the sum of \p *this and \p m, for \p m of unsigned type.

      @satisfies PPL-SPEC-000783 Returns an unsigned-offset cursor without changing this cursor.
    */
    template <typename Unsigned>
    any_row_iterator
    operator+(Unsigned m) const
      requires (static_cast<Unsigned>(-1) > 0);

    /*! \brief
      Returns the difference of \p *this and \p m.

      @satisfies PPL-SPEC-000783 Returns a signed-offset cursor without changing this cursor.
    */
    any_row_iterator operator-(difference_type m) const;

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this is equal to \p y.

      @satisfies PPL-SPEC-000784 Compares row indices within the same matrix.
    */
    bool operator==(const any_row_iterator& y) const;

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this
      is different from \p y.

  @satisfies PPL-SPEC-000784 Compares row indices within the same matrix.
  */
    bool operator!=(const any_row_iterator& y) const;

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this is less than \p y.

      @satisfies PPL-SPEC-000784 Compares row indices within the same matrix.
    */
    bool operator<(const any_row_iterator& y) const;

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this is less than
      or equal to \p y.

  @satisfies PPL-SPEC-000784 Compares row indices within the same matrix.
  */
    bool operator<=(const any_row_iterator& y) const;

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this is greater than \p
      y.

      @satisfies PPL-SPEC-000784 Compares row indices within the same matrix.
    */
    bool operator>(const any_row_iterator& y) const;

    /*! \brief
      Returns <CODE>true</CODE> if and only if \p *this is greater than
      or equal to \p y.

  @satisfies PPL-SPEC-000784 Compares row indices within the same matrix.
  */
    bool operator>=(const any_row_iterator& y) const;

    /*! \brief
      Returns the physical width at this cursor's row index.

      The formula also applies to a count-only endpoint without accessing
      coefficients.

      @satisfies PPL-SPEC-000781
    */
    dimension_type row_size() const;

    /*! \brief
      Returns this cursor's physical row index.

      This query does not require a storage binding and admits count-only
      endpoints.

      @satisfies PPL-SPEC-000781
    */
    dimension_type index() const;

  private:
    //! Represents the beginning of a row.
    Pseudo_Row<U> value;

    //! External index.
    dimension_type e;

    //! Internal index: <CODE>i = (e+1)*(e+1)/2</CODE>.
    dimension_type i;

    template <typename V> friend class any_row_iterator;
  }; // class any_row_iterator

public:
  //! A mutable row cursor with the any_row_iterator borrowing contract.
  typedef any_row_iterator<T> row_iterator;

  //! A const row cursor with the any_row_iterator borrowing contract.
  typedef any_row_iterator<const T> const_row_iterator;

  //! A (non const) element iterator.
  typedef typename DB_Row<T>::iterator element_iterator;

  //! A const element iterator.
  typedef typename DB_Row<T>::const_iterator const_element_iterator;

public:
  /*! \brief
    Returns the maximum number of rows of a OR_Matrix.

    @satisfies PPL-SPEC-000772 Reports the supported even physical row bound.
  */
  static dimension_type max_num_rows();

  /*! \brief
    Builds a matrix with specified dimensions.

    \param num_dimensions
    The space dimension of the matrix that will be created.

    This constructor creates a matrix with \p 2*num_dimensions rows.
    Each element is initialized to plus infinity.

  @satisfies PPL-SPEC-000772 Constructs the sized positive-infinite array with incomplete-owner cleanup.
      @satisfies PPL-SPEC-000790
  */
  OR_Matrix(dimension_type num_dimensions);

  /*! \brief
    Copy constructor.

    @satisfies PPL-SPEC-000773 Copies the exact array into independent ownership.
    @satisfies PPL-SPEC-000790
  */
  OR_Matrix(const OR_Matrix& y);

  /*! \brief
    Constructs a conservative approximation of \p y.

    @satisfies PPL-SPEC-000774 Converts each physical coordinate upward into independent ownership.
    @satisfies PPL-SPEC-000790
  */
  template <typename U>
  explicit OR_Matrix(const OR_Matrix<U>& y);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000772 Destroys the completed coefficient lifetimes and releases owned storage.
    @satisfies PPL-SPEC-000790
  */
  ~OR_Matrix();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000775 Prepares an independent row replacement before committing shape metadata.
  */
  OR_Matrix& operator=(const OR_Matrix& y);

private:
  template <typename U> friend class OR_Matrix;

  /*! \brief
    Contains the rows of the matrix.

    A DB_Row which contains the rows of the OR_Matrix
    inserting each successive row to the end of the vec.
    To contain all the elements of OR_Matrix the size of the DB_Row
    is 2*n*(n+1), where the n is the characteristic parameter of
    OR_Matrix.
  */
  DB_Row<T> vec;

  //! Contains the dimension of the space of the matrix.
  dimension_type space_dim;

  //! Contains the capacity of \p vec.
  dimension_type vec_capacity;

  //! Default construction is not allowed.
  /* @satisfies PPL-SPEC-000771 */
  OR_Matrix() = delete;

  /*! \brief
    Returns the index into <CODE>vec</CODE> of the first element
    of the row of index \p k.
  @satisfies PPL-SPEC-000771
  */
  static dimension_type row_first_element_index(dimension_type k);

public:
  /*! \brief
    Returns the size of the row of index \p k.

    @satisfies PPL-SPEC-000777 Reports the physical row width formula.
  */
  static dimension_type row_size(dimension_type k);

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000776 Transfers complete row ownership and shape metadata without coefficient copying.
  */
  void m_swap(OR_Matrix& y);

  /*! \brief
    Makes the matrix grow by adding more space dimensions.

    \param new_dim
    The new dimension of the resized matrix.

    Adds new rows of right dimension to the end if
    there is enough capacity; otherwise, creates a new matrix,
    with the specified dimension, copying the old elements
    in the upper part of the new matrix, which is
    then assigned to \p *this.
    Each new element is initialized to plus infinity.

  @satisfies PPL-SPEC-000787 Preserves old coordinates and initializes new coordinates to positive infinity on success.
      @satisfies PPL-SPEC-000790
  */
  void grow(dimension_type new_dim);

  /*! \brief
    Makes the matrix shrink by removing the last space dimensions.

    \param new_dim
    The new dimension of the resized matrix.

    Erases from matrix to the end the rows with index
    greater than 2*new_dim-1.

  @satisfies PPL-SPEC-000788 Retains the new shape prefix and destroys removed logical coefficients.
  */
  void shrink(dimension_type new_dim);

  /*! \brief
    Resizes the matrix without worrying about the old contents.

    \param new_dim
    The new dimension of the resized matrix.

    If the new dimension is greater than the old one, it adds new rows
    of right dimension to the end if there is enough capacity; otherwise,
    it creates a new matrix, with the specified dimension, which is
    then assigned to \p *this.
    If the new dimension is less than the old one, it erase from the matrix
    the rows having index greater than 2*new_dim-1

  @satisfies PPL-SPEC-000789 Establishes the new shape without promising old-prefix values on growth.
      @satisfies PPL-SPEC-000790
  */
  void resize_no_copy(dimension_type new_dim);

  /*! \brief
    Returns the space-dimension of the matrix.

    @satisfies PPL-SPEC-000777 Reports the characteristic space dimension.
  */
  dimension_type space_dimension() const;

  /*! \brief
    Returns the number of rows in the matrix.

    @satisfies PPL-SPEC-000777 Reports twice the characteristic dimension.
  */
  dimension_type num_rows() const;

  //! \name Subscript operators.
  //@{
  /*! \brief
    Returns a borrowing value view of the \p k-th mutable row.

    Requires \p k < num_rows(); the viewed coefficients must remain alive
    and unmoved while the view is used.

  @satisfies PPL-SPEC-000779 Returns the mutable borrowing row value at the selected physical index.
  */
  row_reference_type operator[](dimension_type k) &;

  /*! @satisfies PPL-SPEC-000779 Requires a live lvalue owner for the borrowed result. */
  row_reference_type operator[](dimension_type k) && = delete;

  /*! \brief
    Returns a borrowing value view of the \p k-th const row.

    Requires \p k < num_rows(); the viewed coefficients must remain alive
    and unmoved while the view is used.

  @satisfies PPL-SPEC-000779 Returns the const borrowing row value at the selected physical index.
  */
  const_row_reference_type operator[](dimension_type k) const &;

  /*! @satisfies PPL-SPEC-000779 Requires a live lvalue owner for the borrowed result. */
  const_row_reference_type operator[](dimension_type k) const && = delete;
  //@}


  /*! \brief
    Returns a mutable row cursor pointing to the first row if the matrix
    is nonempty, otherwise its count-only past-the-end cursor.

  @satisfies PPL-SPEC-000785 Returns the first live row or an empty count-only endpoint.
  */
  row_iterator row_begin() &;

  /*! @satisfies PPL-SPEC-000785 Requires a live lvalue owner for the borrowed result. */
  row_iterator row_begin() && = delete;

  /*! \brief
    Returns the mutable past-the-end row cursor.

    For a nonempty matrix this cursor supports navigation to live rows.
    For an empty matrix it is count-only and must not be navigated or
    dereferenced.

  @satisfies PPL-SPEC-000785 Returns the physical-row endpoint for the current shape.
  */
  row_iterator row_end() &;

  /*! @satisfies PPL-SPEC-000785 Requires a live lvalue owner for the borrowed result. */
  row_iterator row_end() && = delete;

  /*! \brief
    Returns a const row cursor pointing to the first row if the matrix
    is nonempty, otherwise its count-only past-the-end cursor.

  @satisfies PPL-SPEC-000785 Returns the const first live row or an empty count-only endpoint.
  */
  const_row_iterator row_begin() const &;

  /*! @satisfies PPL-SPEC-000785 Requires a live lvalue owner for the borrowed result. */
  const_row_iterator row_begin() const && = delete;

  /*! \brief
    Returns the const past-the-end row cursor.

    For a nonempty matrix this cursor supports navigation to live rows.
    For an empty matrix it is count-only and must not be navigated or
    dereferenced.

  @satisfies PPL-SPEC-000785 Returns the const physical-row endpoint for the current shape.
  */
  const_row_iterator row_end() const &;

  /*! @satisfies PPL-SPEC-000785 Requires a live lvalue owner for the borrowed result. */
  const_row_iterator row_end() const && = delete;

  /*! \brief
    Returns an iterator pointing to the first element,
    if \p *this is not empty;
    otherwise, returns the past-the-end element_iterator.

  @satisfies PPL-SPEC-000786 Starts the mutable physical row-major coefficient range.
  */
  element_iterator element_begin() &;

  /*! @satisfies PPL-SPEC-000786 Requires a live lvalue owner for the borrowed result. */
  element_iterator element_begin() && = delete;

  /*! \brief
    Returns the past-the-end element_iterator.

    @satisfies PPL-SPEC-000786 Ends the mutable physical row-major coefficient range.
  */
  element_iterator element_end() &;

  /*! @satisfies PPL-SPEC-000786 Requires a live lvalue owner for the borrowed result. */
  element_iterator element_end() && = delete;

  /*! \brief
    Returns a const element iterator pointing to the first element,
    if \p *this is not empty;
    otherwise, returns the past-the-end const_iterator.

  @satisfies PPL-SPEC-000786 Starts the const physical row-major coefficient range.
  */
  const_element_iterator element_begin() const &;

  /*! @satisfies PPL-SPEC-000786 Requires a live lvalue owner for the borrowed result. */
  const_element_iterator element_begin() const && = delete;

  /*! \brief
    Returns the past-the-end const element iterator.

    @satisfies PPL-SPEC-000786 Ends the const physical row-major coefficient range.
  */
  const_element_iterator element_end() const &;

  /*! @satisfies PPL-SPEC-000786 Requires a live lvalue owner for the borrowed result. */
  const_element_iterator element_end() const && = delete;

  /*! \brief
    Clears the matrix deallocating all its rows.

    @satisfies PPL-SPEC-000788 Replaces the old allocation with a valid owning empty matrix.
  */
  void clear();

  PPL_OUTPUT_DECLARATIONS

  /*! @fn void ascii_dump(std::ostream& s) const
      \brief Writes the dimension and exact physical row-major coefficient frame.

      @satisfies PPL-SPEC-000791 Emits the dimensioned exact mathematical-value frame.
  */
  /*! @fn void ascii_dump() const
      \brief Writes the reloadable coefficient frame to the diagnostic stream.

      @satisfies PPL-SPEC-000791 Emits the same frame to std::cerr.
  */
  /*! @fn void print() const
      \brief Writes physical rows without a dimension header to the diagnostic stream.

      @satisfies PPL-SPEC-000793 Displays physical rows on std::cerr.
  */

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.

  @satisfies PPL-SPEC-000792 Accepts an exact complete dimensioned physical-entry record.
    Accept one complete physical row-major frame of exactly converted finite
    or positive-infinite coefficients. Following input is left available.
    Failed loading may leave a partial replacement without a useful old/new
    dimension or value guarantee. Destroy or completely replace it before
    ordinary value use; no rollback is promised.
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this.

    @satisfies PPL-SPEC-000794 Reports owned external storage together with the wrapper size.
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    @satisfies PPL-SPEC-000794 Reports the storage managed by the matrix owner.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! Inequality expressions negate this comparison through C++20 rewriting.
      @satisfies PPL-SPEC-000777

    \param x
    The matrix operand.
    \param y
    The matrix operand.
    \return
    \c true if the operands compare equal; \c false otherwise.
  */
  friend bool operator==<T>(const OR_Matrix<T>& x, const OR_Matrix<T>& y);

  /*! \brief
    Tests the physical coefficient count and underlying row validity.

    The expected count is 2*n*(n+1) for space dimension n. This does not
    establish strong closure, consistency, mirrored coherence or semantic
    diagonal conventions. Safely inspectable owned storage is required.

    @satisfies PPL-SPEC-000795 Checks the physical coefficient count and selected underlying row invariants.
  */
  bool OK() const;
};

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relates OR_Matrix
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000776 Swaps complete matrix ownership and shape.
*/
template <typename T>
void swap(OR_Matrix<T>& x, OR_Matrix<T>& y);

/*! \if Include_Implementation_Details
  \brief Computes a directed rectilinear distance.

  Use exactly the physically stored coefficient pairs, without completing
  the coherent matrix. Equal positive infinities contribute zero; a single
  positive infinity in a pair gives positive-infinite distance. Other
  entries must be finite. The selected arithmetic profiles must support
  the requested direction and all intermediate operations.

  Return false for different space dimensions before changing r or any
  workspace. Otherwise return true and store the rectilinear (sum of absolute differences)
  bound in r. An empty pair of matrices has distance zero.

  tmp0, tmp1 and tmp2 must be pairwise distinct and independent of matrix
  entries. r may overlap one workspace or one input entry when types
  permit. All input occurrences use their entry values. Numerical and
  resource failures propagate without a general rollback guarantee.

  \relates OR_Matrix
  @satisfies PPL-SPEC-000796
  @satisfies PPL-SPEC-000799

  \endif
*/
template <typename Temp, typename To, typename T>
bool rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const OR_Matrix<T>& x,
                                 const OR_Matrix<T>& y,
                                 Rounding_Dir dir,
                                 Temp& tmp0,
                                 Temp& tmp1,
                                 Temp& tmp2);

/*! \if Include_Implementation_Details
  \brief Computes a directed Euclidean distance.

  Use exactly the physically stored coefficient pairs, without completing
  the coherent matrix. Equal positive infinities contribute zero; a single
  positive infinity in a pair gives positive-infinite distance. Other
  entries must be finite. The selected arithmetic profiles must support
  the requested direction and all intermediate operations.

  Return false for different space dimensions before changing r or any
  workspace. Otherwise return true and store the Euclidean (square root of summed squared differences)
  bound in r. An empty pair of matrices has distance zero.

  tmp0, tmp1 and tmp2 must be pairwise distinct and independent of matrix
  entries. r may overlap one workspace or one input entry when types
  permit. All input occurrences use their entry values. Numerical and
  resource failures propagate without a general rollback guarantee.

  \relates OR_Matrix
  @satisfies PPL-SPEC-000797
  @satisfies PPL-SPEC-000799

  \endif
*/
template <typename Temp, typename To, typename T>
bool euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                               const OR_Matrix<T>& x,
                               const OR_Matrix<T>& y,
                               Rounding_Dir dir,
                               Temp& tmp0,
                               Temp& tmp1,
                               Temp& tmp2);

/*! \if Include_Implementation_Details
  \brief Computes a directed maximum-coordinate distance.

  Use exactly the physically stored coefficient pairs, without completing
  the coherent matrix. Equal positive infinities contribute zero; a single
  positive infinity in a pair gives positive-infinite distance. Other
  entries must be finite. The selected arithmetic profiles must support
  the requested direction and all intermediate operations.

  Return false for different space dimensions before changing r or any
  workspace. Otherwise return true and store the maximum-coordinate
  bound in r. An empty pair of matrices has distance zero.

  tmp0, tmp1 and tmp2 must be pairwise distinct and independent of matrix
  entries. r may overlap one workspace or one input entry when types
  permit. All input occurrences use their entry values. Numerical and
  resource failures propagate without a general rollback guarantee.

  \relates OR_Matrix
  @satisfies PPL-SPEC-000798
  @satisfies PPL-SPEC-000799

  \endif
*/
template <typename Temp, typename To, typename T>
bool l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                                 const OR_Matrix<T>& x,
                                 const OR_Matrix<T>& y,
                                 Rounding_Dir dir,
                                 Temp& tmp0,
                                 Temp& tmp1,
                                 Temp& tmp2);

} // namespace Parma_Polyhedra_Library

#include "OR_Matrix_inlines.hh"
#include "OR_Matrix_templates.hh"

#endif // !defined(PPL_OR_MATRIX_DEFS_HH)
