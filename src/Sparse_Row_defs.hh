/* Sparse_Row class declaration.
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

#ifndef PPL_SPARSE_ROW_DEFS_HH
#define PPL_SPARSE_ROW_DEFS_HH 1

#include "Sparse_Row_types.hh"
#include <vector>

#include "CO_Tree_defs.hh"
#include "MIP_Problem_types.hh"
#include "Coefficient_defs.hh"
#include "Dense_Row_types.hh"

#include <ranges>
#include <type_traits>

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  A finite sparse sequence of coefficients.

  \ingroup PPL_CXX_interface
  This class is implemented using a CO_Tree. See the documentation of CO_Tree
  for details on the implementation and the performance.

  This class is a drop-in replacement of Dense_Row, meaning that code
  using Dense_Row can be ported to Sparse_Row changing only the type.
  The resulting code will work, but probably needs more CPU and memory (it
  does not exploit the sparse representation yet).

  To take advantage of the sparse representation, the client code must then be
  modified to use methods which can have a faster implementation on sparse
  data structures.

  The main changes are the replacement of calls to operator[] with calls to
  find(), lower_bound() or insert(), using hint iterators when possible.
  Sequential scanning of rows should probably be implemented using iterators
  rather than indexes, to improve performance.
  reset() should be called to zero elements.

  \see Sparse_Matrix
  \see CO_Tree
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000281
    @satisfies PPL-SPEC-000284
    @satisfies PPL-SPEC-000285
*/
class Parma_Polyhedra_Library::Sparse_Row {

public:

  /*! \brief
    An %iterator on the row elements

    This %iterator skips non-stored zeroes.
    \see CO_Tree::iterator
  */
  typedef CO_Tree::iterator iterator;

  /*! \brief
    A const %iterator on the row elements

    This %iterator skips non-stored zeroes.
    \see CO_Tree::const_iterator
  */
  typedef CO_Tree::const_iterator const_iterator;

  /*! \brief A borrowed range of stored coefficients, including stored zeroes.

    Copying this view retains the row binding without owning its storage.
    Queries observe the current row; obtained iterators retain the row's
    invalidation rules. The row must outlive the view and its iterators.
    Constness of the view does not change that of its bound row.

    @satisfies PPL-SPEC-000290
  */
  template <bool Const>
  class Stored_Entries_View
    : public std::ranges::view_interface<Stored_Entries_View<Const>> {
    using Owner = std::conditional_t<Const, const Sparse_Row, Sparse_Row>;
    Owner* owner_;

    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Provides the ordered read-only stored-entry view and
        owner-stable end positions without owning the borrowed coefficients.
      \param owner Row owner whose coefficient storage is borrowed by this
        view.
      @satisfies PPL-SPEC-000290
    */
    #endif
    /* @satisfies PPL-SPEC-000290 */
    explicit Stored_Entries_View(Owner& owner) noexcept : owner_(&owner) {}
    friend class Sparse_Row;

  public:
    using iterator = std::conditional_t<Const, Sparse_Row::const_iterator,
                                        Sparse_Row::iterator>;

    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Provides the ordered read-only stored-entry view and
        owner-stable end positions without owning the borrowed coefficients.
      \return Value of the specified query or construction.
      @satisfies PPL-SPEC-000290
    */
    #endif
    /* @satisfies PPL-SPEC-000290 */
    iterator begin() const { return owner_->begin(); }
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Provides the ordered read-only stored-entry view and
        owner-stable end positions without owning the borrowed coefficients.
      \return Value of the specified query or construction.
      @satisfies PPL-SPEC-000290
    */
    #endif
    /* @satisfies PPL-SPEC-000290 */
    iterator end() const { return owner_->end(); }
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Provides the ordered read-only stored-entry view and
        owner-stable end positions without owning the borrowed coefficients.
      \return Value of the specified query or construction.
      @satisfies PPL-SPEC-000290
    */
    #endif
    /* @satisfies PPL-SPEC-000290 */
    dimension_type size() const { return owner_->num_stored_elements(); }
    #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
    /*!
      \brief Provides the ordered read-only stored-entry view and
        owner-stable end positions without owning the borrowed coefficients.
      \return True exactly when the specified predicate holds.
      @satisfies PPL-SPEC-000290
    */
    #endif
    /* @satisfies PPL-SPEC-000290 */
    bool empty() const { return size() == 0; }
  };

  /*! \brief Borrows the stored entries with their constant-time storage count.

    The view's size counts stored positions, independently of logical width.
    @satisfies PPL-SPEC-000290
  */
  Stored_Entries_View<false> stored_entries() &;
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Provides the ordered read-only stored-entry view and owner-stable
      end positions without owning the borrowed coefficients.
    \return Value of the specified query or construction.
    @satisfies PPL-SPEC-000290
  */
  #endif
  /* @satisfies PPL-SPEC-000290 */
  Stored_Entries_View<true> stored_entries() const &;

  //! Prevent borrowing from a temporary row.
  /* @satisfies PPL-SPEC-000290 */
  Stored_Entries_View<true> stored_entries() const && = delete;

  /*! \brief
    Constructs a row with the specified size.

    \param n
      The size for the new row.

      The row will contain only non-stored zeroes.

      This constructor takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000283
  */
  explicit Sparse_Row(dimension_type n = dimension_type{0});

  /*! \brief Copies stored coefficients and logical extent independently.

    Declaring the copy operations keeps rvalue row copies source preserving,
    independently of the storage-transfer operations of the backing tree.
    @satisfies PPL-SPEC-000284
  */
  Sparse_Row(const Sparse_Row&) = default;

  /*! \brief Preserves source values, including for rvalue assignments.
    @satisfies PPL-SPEC-000285
  */
  Sparse_Row& operator=(const Sparse_Row&) = default;


  /*! \brief
    Constructs a row with the specified size.

    \param n
      The size for the new row.

      \param capacity
      It is ignored. This parameter is needed for compatibility with Dense_Row.

      The row will contain only non-stored zeroes.

      This constructor takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000283
  */
  Sparse_Row(dimension_type n, dimension_type capacity);

  /*! \brief
    Copy constructor with specified capacity.

    It is assumed that \p capacity is greater than or equal to
      the size of \p y.

    @satisfies PPL-SPEC-000284
  */
  Sparse_Row(const Sparse_Row& y, dimension_type capacity);

  /*! \brief
    Copy constructor with specified size and capacity.

    It is assumed that \p sz is less than or equal to \p capacity.

    @satisfies PPL-SPEC-000284
  */
  Sparse_Row(const Sparse_Row& y, dimension_type sz, dimension_type capacity);

  /*! \brief
    Constructor from a Dense_Row.

    \param row
      The row that will be copied into *this.

      This constructor takes \f$O(n)\f$ time. Note that constructing of a row of
      zeroes and then inserting n elements costs \f$O(n*\log^2 n)\f$ time.

    @satisfies PPL-SPEC-000284
  */
  explicit Sparse_Row(const Dense_Row& row);

  /*! \brief
    Copy constructor from a Dense_Row with specified size and capacity.

    It is assumed that \p sz is less than or equal to \p capacity.

    @satisfies PPL-SPEC-000284
  */
  Sparse_Row(const Dense_Row& row, dimension_type sz, dimension_type capacity);

  /*! \brief Replaces this vector with an independent sparse copy of row.

    @satisfies PPL-SPEC-000285
  */
  Sparse_Row& operator=(const Dense_Row& row) &;

  /*! \brief
    Swaps *this and x.

    \param x
      The row that will be swapped with *this.

      This method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000285
  */
  void m_swap(Sparse_Row& x) noexcept;

  /*! \brief
    Returns the size of the row.

    This method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000283
  */
  dimension_type size() const;

  /*! \brief
    Returns the number of elements explicitly stored in the row.

    This is equivalent to std::distance(begin(), end()), but it's much faster.

      This method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000283
  */
  dimension_type num_stored_elements() const;

  /*! \brief
    Resizes the row to the specified size.

    \param n
      The new size for the row.

      This method takes \f$O(k*\log^2 n)\f$ amortized time when shrinking the
      row and removing the trailing k elements.
      It takes \f$O(1)\f$ time when enlarging the row.

    @satisfies PPL-SPEC-000287
  */
  void resize(dimension_type n);

  /*! \brief
    Resizes the row to size \p n.

    \param n
      The new size for the row.

      This method, with this signature, is needed for compatibility with
      Dense_Row.

      This method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000287
  */
  void expand_within_capacity(dimension_type n);

  /*! \brief
    Resizes the row to size \p n.

    \param n
      The new size for the row.

      This method, with this signature, is needed for compatibility with
      Dense_Row.

      This method takes \f$O(k*\log^2 n)\f$ amortized time where k is the number
      of removed elements.

    @satisfies PPL-SPEC-000287
  */
  void shrink(dimension_type n);

  /*!
    \brief Deletes the i-th element from the row, shifting the next elements
           to the left.

    \param i
    The index of the element that will be deleted.

    The size of the row is decreased by 1.

    This operation invalidates existing iterators.

    This method takes \f$O(k+\log^2 n)\f$ amortized time, where k is the
    number of elements with index greater than i.

  @satisfies PPL-SPEC-000294
  */
  void delete_element_and_shift(dimension_type i);

  /*! \brief
    Stably removes and reindexes selected coordinates.

    The map must have size() entries. Entries marked not_a_dimension()
    are removed; the others must enumerate [0, new_size) in order.
    Retain surviving explicitly stored zeroes. On allocation failure,
    preserve a valid row with its old size and keys, possibly with some
    selected stored entries already removed.

    @satisfies PPL-SPEC-000294
  */
  void erase_and_reindex(const std::vector<dimension_type>& index_map,
                         dimension_type new_size);

  /*! \brief
    Adds \p n zeroes before index \p i.

    \param n
      The number of non-stored zeroes that will be added to the row.

      \param i
      The index of the element before which the zeroes will be added.

      Existing elements with index greater than or equal to \p i are shifted to
      the right by \p n positions. The size is increased by \p n.

      Existing iterators are not invalidated, but are shifted to the right
      by \p n if they pointed at or after index \p i (i.e., they point to
      the same, possibly shifted, values as before).

      This method takes \f$O(k + \log m)\f$ expected time, where \f$k\f$ is
      the number of elements with index greater than or equal to \p i and
      \f$m\f$ the number of stored elements.

    @satisfies PPL-SPEC-000294
  */
  void add_zeroes_and_shift(dimension_type n, dimension_type i);

  /*! \brief
    Returns an %iterator that points at the first stored element.

    This method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000290
  */
  iterator begin() &;

  /*! @satisfies PPL-SPEC-000290 Requires a live lvalue owner for the borrowed result. */
  iterator begin() && = delete;

  /*! \brief
    Returns an %iterator that points after the last stored element.

    This method always returns a reference to the same internal %iterator,
    that is kept valid.
    Client code can keep a const reference to that %iterator instead of
    keep updating a local %iterator.

    This method takes \f$O(1)\f$ time.
  @satisfies PPL-SPEC-000290
  */
  const iterator& end() &;

  //! Cached sentinel references require a live lvalue owner.
  /* @satisfies PPL-SPEC-000290 */
  const iterator& end() && = delete;

  /*! \brief
    Equivalent to <CODE>cbegin()</CODE>.

    @satisfies PPL-SPEC-000290
  */
  const_iterator begin() const &;

  /*! @satisfies PPL-SPEC-000290 Requires a live lvalue owner for the borrowed result. */
  const_iterator begin() const && = delete;

  //! Equivalent to <CODE>cend()</CODE>.
  /* @satisfies PPL-SPEC-000290 */
  const const_iterator& end() const &;

  //! Cached sentinel references require a live lvalue owner.
  /* @satisfies PPL-SPEC-000290 */
  const const_iterator& end() const && = delete;

  /*! \brief
    Returns an %iterator that points at the first element.

    This method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000290
  */
  const_iterator cbegin() const &;

  /*! @satisfies PPL-SPEC-000290 Requires a live lvalue owner for the borrowed result. */
  const_iterator cbegin() const && = delete;

  /*! \brief
    Returns an %iterator that points after the last element.

    This method always returns a reference to the same internal %iterator,
    that is updated at each operation that modifies the structure.
    Client code can keep a const reference to that %iterator instead of
    keep updating a local %iterator.

    This method takes \f$O(1)\f$ time.
  @satisfies PPL-SPEC-000290
  */
  const const_iterator& cend() const &;

  //! Cached sentinel references require a live lvalue owner.
  /* @satisfies PPL-SPEC-000290 */
  const const_iterator& cend() const && = delete;

  /*! \brief
    Returns the size() of the largest possible Sparse_Row.

    @satisfies PPL-SPEC-000283
  */
  static dimension_type max_size();

  /*! \brief
    Resets all the elements of this row.

    This method takes \f$O(n)\f$ time.

    @satisfies PPL-SPEC-000293
  */
  void clear();

  /*! \brief
    Gets a reference to the i-th element.

    \param i
      The index of the desired element.

      For read-only access it's better to use get(), that avoids allocating
      space for zeroes.

      If possible, use the insert(), find() or lower_bound() methods with
      a hint instead of this, to improve performance.

      This operation invalidates existing iterators.

      This method takes \f$O(\log n)\f$ amortized time when there is already an
      element with index \p i, and \f$O(\log^2 n)\f$ otherwise.

    @satisfies PPL-SPEC-000288
  */
  Coefficient& operator[](dimension_type i) &;

  /*! @satisfies PPL-SPEC-000288 Requires a live lvalue owner for the borrowed result. */
  Coefficient& operator[](dimension_type i) && = delete;

  /*! \brief
    Equivalent to <CODE>get(i)</CODE>, provided for convenience.

    This method takes \f$O(\log n)\f$ time.

    @satisfies PPL-SPEC-000288
  */
  Coefficient_traits::const_reference operator[](dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000288 Requires a live lvalue owner for the borrowed result. */
  template <typename = void>
    requires std::is_reference_v<Coefficient_traits::const_reference>
  Coefficient_traits::const_reference operator[](dimension_type i) const && = delete;

  /*! \brief
    Gets the i-th element in the sequence.

    \param i
      The index of the desired element.

      If possible, use the insert(), find() or lower_bound() methods with
      a hint instead of this, to improve performance.

      This method takes \f$O(\log n)\f$ time.

    @satisfies PPL-SPEC-000288
  */
  Coefficient_traits::const_reference get(dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000288 Requires a live lvalue owner for the borrowed result. */
  template <typename = void>
    requires std::is_reference_v<Coefficient_traits::const_reference>
  Coefficient_traits::const_reference get(dimension_type i) const && = delete;

  /*! \brief
    Looks for an element with index i.

    \param i
      The index of the desired element.

      If possible, use the find() method that takes a hint %iterator, to improve
      performance.

      This method takes \f$O(\log n)\f$ time.

    @satisfies PPL-SPEC-000291
  */
  iterator find(dimension_type i) &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  iterator find(dimension_type i) && = delete;

  /*! \brief
    Looks for an element with index i.

    \param i
      The index of the desired element.

      \param hint
      It is used as a hint. This method will be faster if the searched element
      is near to \p hint.

      The value of \p hint does not affect the result of this method, as long it
      is a valid %iterator for this row. \p hint may even be end().

      This method takes \f$O(\log n)\f$ time.
      If the distance between \p hint and the searched position is \f$O(1)\f$,
      this method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000291
  */
  iterator find(iterator hint, dimension_type i) &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  iterator find(iterator hint, dimension_type i) && = delete;

  /*! \brief
    Looks for an element with index i.

    \param i
      The index of the desired element.

      If possible, use the find() method that takes a hint %iterator, to improve
      performance.

      This method takes \f$O(\log n)\f$ time.

    @satisfies PPL-SPEC-000291
  */
  const_iterator find(dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  const_iterator find(dimension_type i) const && = delete;

  /*! \brief
    Looks for an element with index i.

    \param i
      The index of the desired element.

      \param hint
      It is used as a hint. This method will be faster if the searched element
      is near to \p hint.

      The value of \p hint does not affect the result of this method, as long it
      is a valid %iterator for this row. \p hint may even be end().

      This method takes \f$O(\log n)\f$ time.
      If the distance between \p hint and the searched position is \f$O(1)\f$,
      this method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000291
  */
  const_iterator find(const_iterator hint, dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  const_iterator find(const_iterator hint, dimension_type i) const && = delete;

  /*! \brief
    Finds the first stored entry at or above index \p i.

    This method takes \f$O(\log n)\f$ time. Use a hinted overload when a nearby position is available.

    \return
    An %iterator to the first stored element with index at least \p i,
    or end() if no such element exists.

    \param i
    The index whose lower bound is requested; it must be at most size().

    @satisfies PPL-SPEC-000291
  */
  iterator lower_bound(dimension_type i) &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  iterator lower_bound(dimension_type i) && = delete;

  /*! \brief
    Finds the first stored entry at or above index \p i.

    This method takes \f$O(\log n)\f$ time. With a hint at constant
    distance from the result, the search takes \f$O(1)\f$ time.
    The hint must belong to this row, but may be end().

    \return
    An %iterator to the first stored element with index at least \p i,
    or end() if no such element exists.

    \param hint
    A valid %iterator for this row, used to accelerate the search.

    \param i
    The index whose lower bound is requested; it must be at most size().

    @satisfies PPL-SPEC-000291
  */
  iterator lower_bound(iterator hint, dimension_type i) &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  iterator lower_bound(iterator hint, dimension_type i) && = delete;

  /*! \brief
    Finds the first stored entry at or above index \p i.

    This method takes \f$O(\log n)\f$ time. Use a hinted overload when a nearby position is available.

    \return
    An %iterator to the first stored element with index at least \p i,
    or end() if no such element exists.

    \param i
    The index whose lower bound is requested; it must be at most size().

    @satisfies PPL-SPEC-000291
  */
  const_iterator lower_bound(dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  const_iterator lower_bound(dimension_type i) const && = delete;

  /*! \brief
    Finds the first stored entry at or above index \p i.

    This method takes \f$O(\log n)\f$ time. With a hint at constant
    distance from the result, the search takes \f$O(1)\f$ time.
    The hint must belong to this row, but may be end().

    \return
    An %iterator to the first stored element with index at least \p i,
    or end() if no such element exists.

    \param hint
    A valid %iterator for this row, used to accelerate the search.

    \param i
    The index whose lower bound is requested; it must be at most size().

    @satisfies PPL-SPEC-000291
  */
  const_iterator lower_bound(const_iterator hint, dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  const_iterator lower_bound(const_iterator hint, dimension_type i) const && = delete;

  /*! \brief
    Equivalent to <CODE>(*this)[i] = x; find(i)</CODE>, but faster.

    \param i
      The index of the desired element.

      \param x
      The value that will be associated to the element.

      If possible, use versions of this method that take a hint, to improve
      performance.

      This operation invalidates existing iterators.

      This method takes \f$O(\log^2 n)\f$ amortized time.

    @satisfies PPL-SPEC-000292
  */
  iterator insert(dimension_type i, Coefficient_traits::const_reference x) &;

  /*! @satisfies PPL-SPEC-000292 Requires a live lvalue owner for the borrowed result. */
  iterator insert(dimension_type i, Coefficient_traits::const_reference x) && = delete;

  /*! \brief
    Equivalent to <CODE>(*this)[i] = x; find(i)</CODE>, but faster.

    \param i
      The index of the desired element.

      \param x
      The value that will be associated to the element.

      \param itr
      It is used as a hint. This method will be faster if the searched element
      is near to \p itr, even faster than <CODE>(*this)[i] = x</CODE>.

      The value of \p itr does not affect the result of this method, as long it
      is a valid %iterator for this row. \p itr may even be end().

      This operation invalidates existing iterators.

      This method takes \f$O(\log^2 n)\f$ amortized time. If the distance
      between \p itr and the searched position is \f$O(1)\f$ and the row already
      contains an element with this index, this method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000292
  */
  iterator insert(iterator itr, dimension_type i,
                  Coefficient_traits::const_reference x) &;

  /*! @satisfies PPL-SPEC-000292 Requires a live lvalue owner for the borrowed result. */
  iterator insert(iterator itr, dimension_type i,
                  Coefficient_traits::const_reference x) && = delete;

  /*! \brief
    Equivalent to <CODE>(*this)[i]; find(i)</CODE>, but faster.

    \param i
      The index of the desired element.

      If possible, use versions of this method that take a hint, to improve
      performance.

      This operation invalidates existing iterators.

      This method takes \f$O(\log^2 n)\f$ amortized time.

    @satisfies PPL-SPEC-000292
  */
  iterator insert(dimension_type i) &;

  /*! @satisfies PPL-SPEC-000292 Requires a live lvalue owner for the borrowed result. */
  iterator insert(dimension_type i) && = delete;

  /*! \brief
    Equivalent to <CODE>(*this)[i]; find(i)</CODE>, but faster.

    \param i
      The index of the desired element.

      \param itr
      It is used as a hint. This method will be faster if the searched element
      is near to \p itr, even faster than <CODE>(*this)[i]</CODE>.

      The value of \p itr does not affect the result of this method, as long it
      is a valid %iterator for this row. \p itr may even be end().

      This operation invalidates existing iterators.

      This method takes \f$O(\log^2 n)\f$ amortized time. If the distance
      between \p itr and the searched position is \f$O(1)\f$ and the row already
      contains an element with this index, this method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000292
  */
  iterator insert(iterator itr, dimension_type i) &;

  /*! @satisfies PPL-SPEC-000292 Requires a live lvalue owner for the borrowed result. */
  iterator insert(iterator itr, dimension_type i) && = delete;

  /*! \brief
    Swaps the i-th element with the j-th element.

    \param i
      The index of an element.

      \param j
      The index of another element.

      This operation invalidates existing iterators.

      This method takes \f$O(\log^2 n)\f$ amortized time.

    @satisfies PPL-SPEC-000295
  */
  void swap_coefficients(dimension_type i, dimension_type j);

  /*! \brief
    Equivalent to swap(i,itr.index()), but it assumes that
    lower_bound(i)==itr.

    Iterators that pointed to the itr.index()-th element remain valid
      but now point to the i-th element. Other iterators are unaffected.

      This method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000295
  */
  void fast_swap(dimension_type i, iterator itr);

  /*! \brief
    Swaps the element pointed to by i with the element pointed to by j.

    \param i
      An %iterator pointing to an element.

      \param j
      An %iterator pointing to another element.

      This method takes \f$O(1)\f$ time.

    @satisfies PPL-SPEC-000295
  */
  void swap_coefficients(iterator i, iterator j);

  /*! \brief
    Resets to zero the value pointed to by i.

    \param i
      An %iterator pointing to the element that will be reset (not stored
      anymore).

      By calling this method instead of getting a reference to the value and
      setting it to zero, the element will no longer be stored.

      This operation invalidates existing iterators.

      This method takes \f$O(\log^2 n)\f$ amortized time.

    @satisfies PPL-SPEC-000293
  */
  iterator reset(iterator i) &;

  /*! @satisfies PPL-SPEC-000293 Requires a live lvalue owner for the borrowed result. */
  iterator reset(iterator i) && = delete;

  /*! \brief
    Resets to zero the values in the range [first,last).

    \param first
      An %iterator pointing to the first element to reset.

      \param last
      An %iterator pointing after the last element to reset.

      By calling this method instead of getting a reference to the values and
      setting them to zero, the elements will no longer be stored.

      This operation invalidates existing iterators.

      This method takes \f$O(k*\log^2 n)\f$ amortized time, where k is the
      number of elements in [first,last).

    @satisfies PPL-SPEC-000293
  */
  iterator reset(iterator first, iterator last) &;

  /*! @satisfies PPL-SPEC-000293 Requires a live lvalue owner for the borrowed result. */
  iterator reset(iterator first, iterator last) && = delete;

  /*! \brief
    Resets to zero the i-th element.

    \param i
      The index of the element to reset.

      By calling this method instead of getting a reference to the value and
      setting it to zero, the element will no longer be stored.

      This operation invalidates existing iterators.

      This method takes \f$O(\log^2 n)\f$ amortized time.

    @satisfies PPL-SPEC-000293
  */
  void reset(dimension_type i);

  /*! \brief
    Resets to zero the elements with index greater than or equal to i.

    \param i
      The index of the first element to reset.

      By calling this method instead of getting a reference to the values and
      setting them to zero, the elements will no longer be stored.

      This operation invalidates existing iterators.

      This method takes \f$O(k*\log^2 n)\f$ amortized time, where k is the
      number of elements with index greater than or equal to i.

    @satisfies PPL-SPEC-000293
  */
  void reset_after(dimension_type i);

  /*! \brief
    Normalizes the modulo of coefficients so that they are mutually prime.

    Computes the Greatest Common Divisor (GCD) among the elements of the row
      and normalizes them by the GCD itself.

      This method takes \f$O(n)\f$ time.

    @satisfies PPL-SPEC-000296
  */
  void normalize();

  /*! \brief
    Calls g(x[i],y[i]), for each i.

    \param y
      The row that will be combined with *this.

      \param f
      A functor that should take a Coefficient&.
      f(c1) must be equivalent to g(c1, 0).

      \param g
      A functor that should take a Coefficient& and a
      Coefficient_traits::const_reference.
      g(c1, c2) must do nothing when c1 is zero.

      This method takes \f$O(n*\log^2 n)\f$ time.

      \note
      The functors will only be called when necessary, assuming the requested
      properties hold.

      \see combine_needs_second
      \see combine

    @satisfies PPL-SPEC-000297
  */
  template <typename Func1, typename Func2>
  void combine_needs_first(const Sparse_Row& y,
                           const Func1& f, const Func2& g);

  /*! \brief
    Calls g(x[i],y[i]), for each i.

    \param y
      The row that will be combined with *this.

      \param g
      A functor that should take a Coefficient& and a
      Coefficient_traits::const_reference.
      g(c1, 0) must do nothing, for every c1.

      \param h
      A functor that should take a Coefficient& and a
      Coefficient_traits::const_reference.
      h(c1, c2) must be equivalent to g(c1, c2) when c1 is zero.

      This method takes \f$O(n*\log^2 n)\f$ time.

      \note
      The functors will only be called when necessary, assuming the requested
      properties hold.

      \see combine_needs_first
      \see combine

    @satisfies PPL-SPEC-000297
  */
  template <typename Func1, typename Func2>
  void combine_needs_second(const Sparse_Row& y,
                            const Func1& g, const Func2& h);

  /*! \brief
    Calls g(x[i],y[i]), for each i.

    \param y
      The row that will be combined with *this.

      \param f
      A functor that should take a Coefficient&.
      f(c1) must be equivalent to g(c1, 0).

      \param g
      A functor that should take a Coefficient& and a
      Coefficient_traits::const_reference.
      g(c1, c2) must do nothing when both c1 and c2 are zero.

      \param h
      A functor that should take a Coefficient& and a
      Coefficient_traits::const_reference.
      h(c1, c2) must be equivalent to g(c1, c2) when c1 is zero.

      This method takes \f$O(n*\log^2 n)\f$ time.

      \note
      The functors will only be called when necessary, assuming the requested
      properties hold.

      \see combine_needs_first
      \see combine_needs_second

    @satisfies PPL-SPEC-000297
  */
  template <typename Func1, typename Func2, typename Func3>
  void combine(const Sparse_Row& y,
               const Func1& f, const Func2& g, const Func3& h);

  /*! \brief
    Executes <CODE>(*this)[i] = (*this)[i]*coeff1 + y[i]*coeff2</CODE>, for
    each i.

    \param y
      The row that will be combined with *this.

      \param coeff1
      The coefficient used for elements of *this.
      This must not be 0.

      \param coeff2
      The coefficient used for elements of y.
      This must not be 0.

      This method takes \f$O(n*\log^2 n)\f$ time.

      \note
      The functors will only be called when necessary.
      This method can be implemented in user code, too. It is provided for
      convenience only.

      \see combine_needs_first
      \see combine_needs_second
      \see combine

    @satisfies PPL-SPEC-000298
  */
  void linear_combine(const Sparse_Row& y,
                      Coefficient_traits::const_reference coeff1,
                      Coefficient_traits::const_reference coeff2);

  /*! \brief
    Equivalent to <CODE>(*this)[i] = (*this)[i] * c1 + y[i] * c2</CODE>, for
    each i in [start, end).

    This method, unlike the other linear_combine() method, detects when
      coeff1==1 and/or coeff2==1 or coeff2==-1 in order to save some work.

    @satisfies PPL-SPEC-000299
  */
  void linear_combine(const Sparse_Row& y,
                      Coefficient_traits::const_reference c1,
                      Coefficient_traits::const_reference c2,
                      dimension_type start, dimension_type end);

  PPL_OUTPUT_DECLARATIONS

  /*! @fn void Sparse_Row::ascii_dump(std::ostream& s) const
      \brief Writes logical size and ascending stored entries, including zeroes.

      @satisfies PPL-SPEC-000302 Writes the reloadable coefficient row.
  */

  /*! @fn void Sparse_Row::ascii_dump() const
      \brief Writes the reloadable sparse record to the diagnostic stream.

      @satisfies PPL-SPEC-000302 Writes the reloadable row to standard error.
  */

  /*! @fn void Sparse_Row::print() const
      \brief Writes the sparse ASCII record to the diagnostic stream.

      @satisfies PPL-SPEC-000302 Writes the ASCII row representation.
  */

  /*! \brief
    Loads the row from an ASCII representation generated using ascii_dump().

    The record must use compatible coefficient formatting and valid indices.
    On success return true and consume one record. Rejection returns false
    and may leave a new extent and only a prefix of the stored entries;
    no rollback is promised.

    \param s
      The stream from which the ASCII representation will be loaded.

    @satisfies PPL-SPEC-000302
  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    This method takes \f$O(n)\f$ time.

    @satisfies PPL-SPEC-000303
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    This method is provided for compatibility with Dense_Row.

      This method takes \f$O(n)\f$ time.

      \param capacity
      This parameter is ignored.

    @satisfies PPL-SPEC-000303
  */
  memory_size_type external_memory_in_bytes(dimension_type capacity) const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    This method takes \f$O(n)\f$ time.

    @satisfies PPL-SPEC-000303
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this.

    This method is provided for compatibility with Dense_Row.

      This method takes \f$O(n)\f$ time.

      \param capacity
      This parameter is ignored.

    @satisfies PPL-SPEC-000303
  */
  memory_size_type total_memory_in_bytes(dimension_type capacity) const;

  /*! \brief
    Tests whether the largest stored index is below the logical size.

    Valid tree ordering, storage ownership and safe traversal are
    prerequisites; this query does not revalidate the tree structure.

    @satisfies PPL-SPEC-000303
  */
  bool OK() const;

  /*! \brief
    Tests whether the largest stored index is below the logical size.

    Valid tree ordering, storage ownership and safe traversal are
    prerequisites; this query does not revalidate the tree structure.

    This method is provided for compatibility with Dense_Row.

      \param capacity
      This parameter is ignored.

    @satisfies PPL-SPEC-000303
  */
  bool OK(dimension_type capacity) const;

private:

  friend class MIP_Problem;

  template <bool Proven>
  void linear_combine_impl(const Sparse_Row& y,
                             Coefficient_traits::const_reference coeff1,
                             Coefficient_traits::const_reference coeff2);

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // Require independent scalars and distinct rows. Every signed product
  // and intermediate sum must already be proved inside the native range.
  // Preserve the ordinary support-merging and zero-removal strategy.
  void linear_combine_representable(
      const Sparse_Row& y, Coefficient_traits::const_reference coeff1,
      Coefficient_traits::const_reference coeff2);
#endif
  //! The tree used to store the elements.
  CO_Tree tree;

  /*! \brief
    The size of the row.

    The elements contained in this row have indexes that are less than size_.
  */
  dimension_type size_;
};


namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relatesalso Sparse_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
void swap(Parma_Polyhedra_Library::Sparse_Row& x,
          Parma_Polyhedra_Library::Sparse_Row& y) noexcept;

/*! \if Include_Implementation_Details
  \brief Exchanges both complete vectors, retaining their respective row types.

  @satisfies PPL-SPEC-000285

  \endif

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
void swap(Parma_Polyhedra_Library::Sparse_Row& x,
          Parma_Polyhedra_Library::Dense_Row& y);

/*! \if Include_Implementation_Details
  \brief Exchanges both complete vectors, retaining their respective row types.

  @satisfies PPL-SPEC-000285

  \endif

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
void swap(Parma_Polyhedra_Library::Dense_Row& x,
          Parma_Polyhedra_Library::Sparse_Row& y);

/*! \if Include_Implementation_Details
  \brief Compares complete coefficient vectors, including logical size.

  @satisfies PPL-SPEC-000300
  \relatesalso Sparse_Row

  \endif

  \param x
  The sparse row operand.
  \param y
  The sparse row operand.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
bool operator==(const Sparse_Row& x, const Sparse_Row& y);

/*! \if Include_Implementation_Details
  \brief Tests inequality of complete vectors, including logical size.

  @satisfies PPL-SPEC-000300
  \relatesalso Sparse_Row

  \endif

  \param x
  The sparse row operand.
  \param y
  The sparse row operand.
  \return
  \c true if the operands compare unequal; \c false otherwise.
*/
bool operator!=(const Sparse_Row& x, const Sparse_Row& y);

/*! \if Include_Implementation_Details
  \brief Compares complete coefficient vectors, including logical size.

  @satisfies PPL-SPEC-000300

  \endif

  \param x
  The dense row operand.
  \param y
  The sparse row operand.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
bool operator==(const Dense_Row& x, const Sparse_Row& y);
/*! \if Include_Implementation_Details
  \brief Tests inequality of complete vectors, including logical size.

  @satisfies PPL-SPEC-000300

  \endif

  \param x
  The dense row operand.
  \param y
  The sparse row operand.
  \return
  \c true if the operands compare unequal; \c false otherwise.
*/
bool operator!=(const Dense_Row& x, const Sparse_Row& y);

/*! \if Include_Implementation_Details
  \brief Compares complete coefficient vectors, including logical size.

  @satisfies PPL-SPEC-000300

  \endif

  \param x
  The sparse row operand.
  \param y
  The dense row operand.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
bool operator==(const Sparse_Row& x, const Dense_Row& y);
/*! \if Include_Implementation_Details
  \brief Tests inequality of complete vectors, including logical size.

  @satisfies PPL-SPEC-000300

  \endif

  \param x
  The sparse row operand.
  \param y
  The dense row operand.
  \return
  \c true if the operands compare unequal; \c false otherwise.
*/
bool operator!=(const Sparse_Row& x, const Dense_Row& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Equivalent to <CODE>x[i] = x[i] * c1 + y[i] * c2</CODE>, for each i in
  [start, end).

  \relatesalso Sparse_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000298 */
void linear_combine(Sparse_Row& x, const Dense_Row& y,
                    Coefficient_traits::const_reference coeff1,
                    Coefficient_traits::const_reference coeff2);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Equivalent to <CODE>x[i] = x[i] * c1 + y[i] * c2</CODE>, for each i in
  [start, end).

  \relatesalso Sparse_Row
  This function detects when coeff1==1 and/or coeff2==1 or coeff2==-1 in
  order to save some work.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000299 */
void linear_combine(Sparse_Row& x, const Dense_Row& y,
                    Coefficient_traits::const_reference c1,
                    Coefficient_traits::const_reference c2,
                    dimension_type start, dimension_type end);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Combines dense and sparse rows of equal logical size.

  For each index i, assigns x[i] = coeff1*x[i] + coeff2*y[i]
  using the entry coefficients. Both scalars must be nonzero and independent
  of coefficients modified by the operation.

  \relatesalso Sparse_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000298 */
void linear_combine(Dense_Row& x, const Sparse_Row& y,
                    Coefficient_traits::const_reference coeff1,
                    Coefficient_traits::const_reference coeff2);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Equivalent to <CODE>x[i] = x[i] * c1 + y[i] * c2</CODE>, for each i in
  [start, end).

  \relatesalso Sparse_Row
  This function detects when coeff1==1 and/or coeff2==1 or coeff2==-1 in
  order to save some work.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000299 */
void linear_combine(Dense_Row& x, const Sparse_Row& y,
                    Coefficient_traits::const_reference c1,
                    Coefficient_traits::const_reference c2,
                    dimension_type start, dimension_type end);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Equivalent to <CODE>x[i] = x[i] * c1 + y[i] * c2</CODE>, for each i in
  [start, end).

  \relatesalso Sparse_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000298 */
void linear_combine(Sparse_Row& x, const Sparse_Row& y,
                    Coefficient_traits::const_reference coeff1,
                    Coefficient_traits::const_reference coeff2);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Equivalent to <CODE>x[i] = x[i] * c1 + y[i] * c2</CODE>, for each i in
  [start, end).

  \relatesalso Sparse_Row
  This function detects when coeff1==1 and/or coeff2==1 or coeff2==-1 in
  order to save some work.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000299 */
void linear_combine(Sparse_Row& x, const Sparse_Row& y,
                    Coefficient_traits::const_reference c1,
                    Coefficient_traits::const_reference c2,
                    dimension_type start, dimension_type end);

} // namespace Parma_Polyhedra_Library

// Logical width is independent of the number of entries visited by iterators.
namespace std::ranges {

template <>
inline constexpr bool
disable_sized_range<Parma_Polyhedra_Library::Sparse_Row> = true;

// Iterators depend on the row, rather than on the lifetime of its view.
template <bool Const>
inline constexpr bool enable_borrowed_range<
  Parma_Polyhedra_Library::Sparse_Row::Stored_Entries_View<Const>> = true;

} // namespace std::ranges

#include "Sparse_Row_inlines.hh"
#include "Sparse_Row_templates.hh"

#endif // !defined(PPL_SPARSE_ROW_DEFS_HH)
