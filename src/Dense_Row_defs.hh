/* Dense_Row class declaration.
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

#ifndef PPL_DENSE_ROW_DEFS_HH
#define PPL_DENSE_ROW_DEFS_HH 1

#include "Dense_Row_types.hh"
#include <vector>

#include "globals_defs.hh"

#include "Sparse_Row_types.hh"
#include "Coefficient_defs.hh"
#include <memory>
#include <concepts>
#include <type_traits>
#include <vector>
#include <limits>
#include <cstddef>

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  A finite sequence of coefficients.

  \ingroup PPL_CXX_interface
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000281 */
class Parma_Polyhedra_Library::Dense_Row {
public:
  class iterator;
  class const_iterator;

  /*! \brief
    Constructs an empty row.

    @satisfies PPL-SPEC-000282
  */
  Dense_Row();

  /*! \brief Copies every sparse coefficient, materializing implicit zeroes.

    @satisfies PPL-SPEC-000284
  */
  explicit Dense_Row(const Sparse_Row& row);

  /*! \brief
    Tight constructor: resizing may require reallocation.

    Constructs a row with size and capacity \p sz.

    @satisfies PPL-SPEC-000282
  */
  Dense_Row(dimension_type sz);

  /*! \brief
    Sizing constructor with capacity.

    \param sz
      The size of the row that will be constructed;

      \param capacity
      The capacity of the row that will be constructed;

      The row that is constructed has storage for \p capacity elements,
      \p sz of which are default-constructed now.

    @satisfies PPL-SPEC-000282
  */
  Dense_Row(dimension_type sz, dimension_type capacity);

  /*! \brief
    Ordinary copy constructor.

    @satisfies PPL-SPEC-000284
  */
  Dense_Row(const Dense_Row& y);

  /*! \brief Copies a row while keeping construction progress local.

    Used by container fill construction; copies the source independently
    and preserves its capacity, like the ordinary copy constructor.
    @satisfies PPL-SPEC-000284
  */
  template <typename C = Coefficient>
  requires (std::same_as<C, Coefficient>
            && std::is_trivially_destructible_v<C>)
  Dense_Row(const Dense_Row& y, const Container_Copy_Tag&);


  /*! \brief Transfers the complete storage and leaves y empty.

    Available for trivially destructible coefficients. Does not allocate or
    throw. Element iterators are invalidated; references
    to transferred elements follow their storage to the new owner.
    @satisfies PPL-SPEC-000285
  */
  template <typename C = Coefficient>
  requires (std::same_as<C, Coefficient>
            && std::is_trivially_destructible_v<C>)
  Dense_Row(Dense_Row&& y) noexcept;

  /*! \brief
    Copy constructor with specified capacity.

    It is assumed that \p capacity is greater than or equal to
      the size of \p y.

    @satisfies PPL-SPEC-000284
  */
  Dense_Row(const Dense_Row& y, dimension_type capacity);

  /*! \brief
    Copy constructor with specified size and capacity.

    It is assumed that \p sz is less than or equal to \p capacity.

    @satisfies PPL-SPEC-000284
  */
  Dense_Row(const Dense_Row& y, dimension_type sz, dimension_type capacity);

  /*! \brief
    Copy constructor with specified size and capacity from a Sparse_Row.

    It is assumed that \p sz is less than or equal to \p capacity.

    @satisfies PPL-SPEC-000284
  */
  Dense_Row(const Sparse_Row& y, dimension_type sz, dimension_type capacity);

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000285
  */
  ~Dense_Row();

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000285
  */
  Dense_Row& operator=(const Dense_Row& y) &;

  /*! \brief
    Assignment operator.

    @satisfies PPL-SPEC-000285
  */
  Dense_Row& operator=(const Sparse_Row& row) &;

  /*! \brief
    Swaps \p *this with \p y.

    @satisfies PPL-SPEC-000285
  */
  void m_swap(Dense_Row& y) noexcept;

  /*! \brief
    Resizes the row to \p new_size, growing backing storage geometrically
    when necessary. The explicit-capacity overload requests exact storage.

    @satisfies PPL-SPEC-000286
  */
  void resize(dimension_type new_size);

  /*! \brief
    Resizes the row to \p new_size, with capacity \p new_capacity.

    @satisfies PPL-SPEC-000286
  */
  void resize(dimension_type new_size, dimension_type new_capacity);

  /*! \brief
    Resets all the elements of this row.

    @satisfies PPL-SPEC-000293
  */
  void clear();

  /*! \brief
    Adds \p n zeroes before index \p i.

    \param n
      The number of zeroes that will be added to the row.

      \param i
      The index of the element before which the zeroes will be added.

      Existing elements with index greater than or equal to \p i are shifted
      to the right by \p n positions. The size is increased by \p n.

      Existing iterators are invalidated.

    @satisfies PPL-SPEC-000294
  */
  void add_zeroes_and_shift(dimension_type n, dimension_type i);

  /*! \brief
    Removes the element at index \p i and shifts later elements to the left.

    It is assumed that \p i is less than size().
      The size decreases by one; the capacity is unchanged.
      The existing coefficient storage is reused.
      Existing iterators are invalidated.

    @satisfies PPL-SPEC-000294
  */
  void delete_element_and_shift(dimension_type i);

  /*! \brief
    Stably removes and reindexes selected coordinates.

    The map must have size() entries. Entries marked not_a_dimension()
    are removed; the others must enumerate [0, new_size) in order.
    Retain capacity and invalidate existing iterators.

    @satisfies PPL-SPEC-000294
  */
  void erase_and_reindex(const std::vector<dimension_type>& index_map,
                         dimension_type new_size);

  /*! \brief
    Expands the row to size \p new_size.

    Adds new positions to the implementation of the row
      obtaining a new row with size \p new_size.
      It is assumed that \p new_size is between the current size
      and capacity of the row.

    @satisfies PPL-SPEC-000286
  */
  void expand_within_capacity(dimension_type new_size);

  /*! \brief
    Shrinks the row by erasing elements at the end.

    Destroys elements of the row implementation
      from position \p new_size to the end.
      It is assumed that \p new_size is not greater than the current size.

    @satisfies PPL-SPEC-000286
  */
  void shrink(dimension_type new_size);

  /*! \brief
    Returns the size() of the largest possible Dense_Row.

    @satisfies PPL-SPEC-000282
  */
  static dimension_type max_size();

  /*! \brief
    Gives the number of coefficients currently in use.

    @satisfies PPL-SPEC-000282
  */
  dimension_type size() const;

  //! \name Subscript operators
  //@{
  /*! \brief
    Returns a reference to the element of the row indexed by \p k.

    @satisfies PPL-SPEC-000288
  */
  Coefficient& operator[](dimension_type k) &;

  /*! @satisfies PPL-SPEC-000288 Requires a live lvalue owner for the borrowed result. */
  Coefficient& operator[](dimension_type k) && = delete;

  /*! \brief
    Returns a constant reference to the element of the row indexed by \p k.

    @satisfies PPL-SPEC-000288
  */
  Coefficient_traits::const_reference operator[](dimension_type k) const &;

  /*! @satisfies PPL-SPEC-000288 Requires a live lvalue owner for the borrowed result. */
  template <typename = void>
    requires std::is_reference_v<Coefficient_traits::const_reference>
  Coefficient_traits::const_reference operator[](dimension_type k) const && = delete;
  //@} // Subscript operators

  /*! \brief
    Normalizes the modulo of coefficients so that they are mutually prime.

    Computes the Greatest Common Divisor (GCD) among the elements of
      the row and normalizes them by the GCD itself.

    @satisfies PPL-SPEC-000296
  */
  void normalize();

  /*! \brief
    Swaps the i-th element with the j-th element.

    Provided for compatibility with Sparse_Row

    @satisfies PPL-SPEC-000295
  */
  void swap_coefficients(dimension_type i, dimension_type j);

  /*! \brief
    Swaps the element pointed to by i with the element pointed to by j.

    Provided for compatibility with Sparse_Row

    @satisfies PPL-SPEC-000295
  */
  void swap_coefficients(iterator i, iterator j);

  /*! \brief Returns index zero, including a zero-valued first coefficient.

    @satisfies PPL-SPEC-000289
  */
  iterator begin() &;

  /*! @satisfies PPL-SPEC-000289 Requires a live lvalue owner for the borrowed result. */
  iterator begin() && = delete;
  /*! \brief Returns index zero, including a zero-valued first coefficient.

    @satisfies PPL-SPEC-000289
  */
  const_iterator begin() const &;

  /*! @satisfies PPL-SPEC-000289 Requires a live lvalue owner for the borrowed result. */
  const_iterator begin() const && = delete;

  /*! \brief Returns the one-past logical position at index size().

    @satisfies PPL-SPEC-000289
  */
  iterator end() &;

  /*! @satisfies PPL-SPEC-000289 Requires a live lvalue owner for the borrowed result. */
  iterator end() && = delete;
  /*! \brief Returns the one-past logical position at index size().

    @satisfies PPL-SPEC-000289
  */
  const_iterator end() const &;

  /*! @satisfies PPL-SPEC-000289 Requires a live lvalue owner for the borrowed result. */
  const_iterator end() const && = delete;

  /*! \brief
    Resets the i-th element to 0.

    Provided for compatibility with Sparse_Row

    @satisfies PPL-SPEC-000293
  */
  void reset(dimension_type i);

  /*! \brief
    Resets the elements [first,last) to 0.

    Provided for compatibility with Sparse_Row

    @satisfies PPL-SPEC-000293
  */
  void reset(dimension_type first, dimension_type last);

  /*! \brief
    Zeroes the occupied slot at itr and returns its following position.

    Provided for compatibility with Sparse_Row.

    @satisfies PPL-SPEC-000293
  */
  iterator reset(iterator itr) &;

  /*! @satisfies PPL-SPEC-000293 Requires a live lvalue owner for the borrowed result. */
  iterator reset(iterator itr) && = delete;

  /*! \brief
    Gets the i-th element.

    Provided for compatibility with Sparse_Row.

    @satisfies PPL-SPEC-000288
  */
  Coefficient_traits::const_reference get(dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000288 Requires a live lvalue owner for the borrowed result. */
  template <typename = void>
    requires std::is_reference_v<Coefficient_traits::const_reference>
  Coefficient_traits::const_reference get(dimension_type i) const && = delete;

  /*! \brief
    Returns the logical position at i, including a zero-valued slot.

    i must be below size().

    @satisfies PPL-SPEC-000291
  */
  iterator find(dimension_type i) &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  iterator find(dimension_type i) && = delete;

  /*! \brief
    Returns the logical position at i, including a zero-valued slot.

    i must be below size().

    @satisfies PPL-SPEC-000291
  */
  const_iterator find(dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  const_iterator find(dimension_type i) const && = delete;

  /*! \brief
    Returns the logical position at i, including a zero-valued slot.

    i must be below size(). The same-row hint is ignored.

    @satisfies PPL-SPEC-000291
  */
  iterator find(iterator itr, dimension_type i) &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  iterator find(iterator itr, dimension_type i) && = delete;

  /*! \brief
    Returns the logical position at i, including a zero-valued slot.

    i must be below size(). The same-row hint is ignored.

    @satisfies PPL-SPEC-000291
  */
  const_iterator find(const_iterator itr, dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  const_iterator find(const_iterator itr, dimension_type i) const && = delete;

  /*! \brief
    Returns the logical position at i, including a zero-valued slot.

    i may equal size(), selecting end().

    @satisfies PPL-SPEC-000291
  */
  iterator lower_bound(dimension_type i) &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  iterator lower_bound(dimension_type i) && = delete;

  /*! \brief
    Returns the logical position at i, including a zero-valued slot.

    i may equal size(), selecting end().

    @satisfies PPL-SPEC-000291
  */
  const_iterator lower_bound(dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  const_iterator lower_bound(dimension_type i) const && = delete;

  /*! \brief
    Returns the logical position at i, including a zero-valued slot.

    i may equal size(), selecting end(). The same-row hint is ignored.

    @satisfies PPL-SPEC-000291
  */
  iterator lower_bound(iterator itr, dimension_type i) &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  iterator lower_bound(iterator itr, dimension_type i) && = delete;

  /*! \brief
    Returns the logical position at i, including a zero-valued slot.

    i may equal size(), selecting end(). The same-row hint is ignored.

    @satisfies PPL-SPEC-000291
  */
  const_iterator lower_bound(const_iterator itr, dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000291 Requires a live lvalue owner for the borrowed result. */
  const_iterator lower_bound(const_iterator itr, dimension_type i) const && = delete;

  /*! \brief
    Assigns x to the existing slot i and returns its position.

    i must be below size(); size and capacity are unchanged.

    @satisfies PPL-SPEC-000292
  */
  iterator insert(dimension_type i, Coefficient_traits::const_reference x) &;

  /*! @satisfies PPL-SPEC-000292 Requires a live lvalue owner for the borrowed result. */
  iterator insert(dimension_type i, Coefficient_traits::const_reference x) && = delete;

  /*! \brief
    Returns the existing slot i without changing its value.

    i must be below size(); size and capacity are unchanged.

    @satisfies PPL-SPEC-000292
  */
  iterator insert(dimension_type i) &;

  /*! @satisfies PPL-SPEC-000292 Requires a live lvalue owner for the borrowed result. */
  iterator insert(dimension_type i) && = delete;

  /*! \brief
    Assigns x to the existing slot i and returns its position.

    i must be below size(); size and capacity are unchanged. The same-row hint is ignored.

    @satisfies PPL-SPEC-000292
  */
  iterator insert(iterator itr, dimension_type i,
                       Coefficient_traits::const_reference x) &;

  /*! @satisfies PPL-SPEC-000292 Requires a live lvalue owner for the borrowed result. */
  iterator insert(iterator itr, dimension_type i,
                       Coefficient_traits::const_reference x) && = delete;

  /*! \brief
    Returns the existing slot i without changing its value.

    i must be below size(); size and capacity are unchanged. The same-row hint is ignored.

    @satisfies PPL-SPEC-000292
  */
  iterator insert(iterator itr, dimension_type i) &;

  /*! @satisfies PPL-SPEC-000292 Requires a live lvalue owner for the borrowed result. */
  iterator insert(iterator itr, dimension_type i) && = delete;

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

      This method takes \f$O(n)\f$ time.

      \note
      The functors will only be called when necessary, assuming the requested
      properties hold.

      \see combine_needs_second
      \see combine

    @satisfies PPL-SPEC-000297
  */
  template <typename Func1, typename Func2>
  void combine_needs_first(const Dense_Row& y,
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

      This method takes \f$O(n)\f$ time.

      \note
      The functors will only be called when necessary, assuming the requested
      properties hold.

      \see combine_needs_first
      \see combine

    @satisfies PPL-SPEC-000297
  */
  template <typename Func1, typename Func2>
  void combine_needs_second(const Dense_Row& y,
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

      This method takes \f$O(n)\f$ time.

      \note
      The functors will only be called when necessary, assuming the requested
      properties hold.

      \see combine_needs_first
      \see combine_needs_second

    @satisfies PPL-SPEC-000297
  */
  template <typename Func1, typename Func2, typename Func3>
  void combine(const Dense_Row& y,
               const Func1& f, const Func2& g, const Func3& h);

  /*! \brief
    Executes <CODE>(*this)[i] = (*this)[i]*coeff1 + y[i]*coeff2</CODE>, for
    each i.

    \param y
      The row that will be combined with *this.

      \param coeff1
      The coefficient used for elements of *this.
      It must not be 0.

      \param coeff2
      The coefficient used for elements of y.
      It must not be 0.

      This method takes \f$O(n)\f$ time.

      \see combine_needs_first
      \see combine_needs_second
      \see combine

    @satisfies PPL-SPEC-000298
  */
  void linear_combine(const Dense_Row& y,
                      Coefficient_traits::const_reference coeff1,
                      Coefficient_traits::const_reference coeff2);

  /*! \brief
    Equivalent to <CODE>(*this)[i] = (*this)[i] * c1 + y[i] * c2</CODE>, for
    each i in [start, end).

    This method detects when coeff1==1 and/or coeff2==1 or coeff2==-1 in
      order to save some work.

      coeff1 and coeff2 must not be 0.

    @satisfies PPL-SPEC-000299
    @satisfies PPL-SPEC-000298
  */
  void linear_combine(const Dense_Row& y,
                      Coefficient_traits::const_reference c1,
                      Coefficient_traits::const_reference c2,
                      dimension_type start, dimension_type end);

  PPL_OUTPUT_DECLARATIONS

  /*! @fn void Dense_Row::ascii_dump(std::ostream& s) const
      \brief Writes size and all coefficients in increasing index order.

      @satisfies PPL-SPEC-000301 Writes the reloadable coefficient row.
  */

  /*! @fn void Dense_Row::ascii_dump() const
      \brief Writes the reloadable row to the diagnostic stream.

      @satisfies PPL-SPEC-000301 Writes the reloadable row to standard error.
  */

  /*! @fn void Dense_Row::print() const
      \brief Writes the ASCII row representation to the diagnostic stream.

      @satisfies PPL-SPEC-000301 Writes the ASCII row representation.
  */

  /*! \brief
    Loads from \p s an ASCII representation (as produced by
    ascii_dump(std::ostream&) const) and sets \p *this accordingly.
    Returns <CODE>true</CODE> if successful, <CODE>false</CODE> otherwise.

  @satisfies PPL-SPEC-000301
    Failed parsing may leave the row resized and a coefficient prefix
    replaced. A successful load consumes one record, leaving trailing input.

  */
  bool ascii_load(std::istream& s);

  /*! \brief
    Returns a lower bound to the total size in bytes of the memory
    occupied by \p *this.

  @satisfies PPL-SPEC-000303
  */
  memory_size_type total_memory_in_bytes() const;

  /*! \brief
    Returns a lower bound to the size in bytes of the memory
    managed by \p *this.

  @satisfies PPL-SPEC-000303
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
    Returns the total size in bytes of the memory occupied by \p *this,
    with the compatibility capacity argument ignored.

  @satisfies PPL-SPEC-000303
  */
  memory_size_type total_memory_in_bytes(dimension_type capacity) const;

  /*! \brief
    Returns the size in bytes of the memory managed by \p *this,
    with the compatibility capacity argument ignored.

  @satisfies PPL-SPEC-000303
  */
  memory_size_type external_memory_in_bytes(dimension_type capacity) const;

  /*! \brief
    Checks if all the invariants are satisfied.

    @satisfies PPL-SPEC-000303
  */
  bool OK() const;

  /*! \brief
    Checks if all the invariants are satisfied and that the actual
    size matches the value provided as argument.

  @satisfies PPL-SPEC-000303
  */
  bool OK(dimension_type row_size) const;

private:
  /*! \brief Initializes empty implementation storage from a sparse vector.

    Copy stored entries and materialize zero for missing positions. impl
    must initially have no live coefficients and no allocation. Its live
    count tracks construction progress for cleanup if coefficient copying
    throws.
  */
  void init(const Sparse_Row& row);

  //! Destroys live coefficients and releases their backing allocation.
  /* @satisfies PPL-SPEC-000285 */
  void destroy();

  /*!
    @satisfies PPL-SPEC-000281
    @satisfies PPL-SPEC-000282
    @satisfies PPL-SPEC-000285
  */
  struct Impl {

    //! Initializes zero live coefficients, zero capacity and null storage.
    Impl();

    //! Destroys constructed coefficients and releases owned storage.
    ~Impl();

    //! The number of coefficients in the row.
    dimension_type size;

    //! The capacity of the row.
    dimension_type capacity;

    //! The allocator used to allocate/deallocate vec.
    std::allocator<Coefficient> coeff_allocator;

    /*! \brief
      The vector of coefficients.

      An empty vector may be stored as nullptr instead of using a valid
      pointer.
    */
    Coefficient* vec;
  };

  Impl impl;

  //! Returns the capacity of the row.
  /* @satisfies PPL-SPEC-000282 */
  dimension_type capacity() const;
};

/*! \brief Mutable row position that visits every logical coefficient.

  end() has index size(); zero coefficients are not skipped. The row must
  outlive the iterator. Dereference requires an occupied position, and each
  movement must remain within the row range. Equality compares owner and
  index. Prefix movement returns this iterator; postfix returns its old
  position. Row mutations retain their documented invalidation rules.

  @satisfies PPL-SPEC-000289
*/
class Parma_Polyhedra_Library::Dense_Row::iterator {
public:

  typedef std::bidirectional_iterator_tag iterator_category;
  typedef Coefficient value_type;
  typedef std::ptrdiff_t difference_type;
  typedef value_type* pointer;
  typedef value_type& reference;

  /*! \brief Creates a null position to be bound before access or traversal.

    @satisfies PPL-SPEC-000289
  */
  iterator();
  /*! \brief Binds row r at index i, admitting its one-past position.

    @satisfies PPL-SPEC-000289
  */
  iterator(Dense_Row& r, dimension_type i);

  /*! \brief Borrows the coefficient at the current occupied position.

    @satisfies PPL-SPEC-000289
  */
  Coefficient& operator*();
  /*! \brief Borrows the coefficient at the current occupied position.

    @satisfies PPL-SPEC-000289
  */
  Coefficient_traits::const_reference operator*() const;

  /*! \brief
    Returns the index of the element pointed to by \c *this.

    If itr is a valid iterator for row, <CODE>row[itr.index()]</CODE> is
      equivalent to *itr.

      \return
      the index of the element pointed to by \c *this.

    @satisfies PPL-SPEC-000289
  */
  dimension_type index() const;

  /*! \brief Advances one slot and returns this iterator.

    @satisfies PPL-SPEC-000289
  */
  iterator& operator++() &;
  /*! \brief Advances one slot and returns the preceding position.

    @satisfies PPL-SPEC-000289
  */
  iterator operator++(int);

  /*! \brief Retreats one slot and returns this iterator.

    @satisfies PPL-SPEC-000289
  */
  iterator& operator--() &;
  /*! \brief Retreats one slot and returns the preceding position.

    @satisfies PPL-SPEC-000289
  */
  iterator operator--(int);

  /*! \brief Tests whether owner and coefficient index both match x.

    @satisfies PPL-SPEC-000289

    Inequality expressions negate this comparison through C++20 rewriting.
  */
  bool operator==(const iterator& x) const;
  /*! \brief Tests whether owner or coefficient index differs from x.

    @satisfies PPL-SPEC-000289
  */
  bool operator!=(const iterator& x) const;

  /*! \brief Converts to a read-only position with the same owner and index.

    @satisfies PPL-SPEC-000289
  */
  operator const_iterator() const;

  /*! \brief Tests the null default state or a live in-range owner/index pair.

    @satisfies PPL-SPEC-000289
  */
  bool OK() const;

private:
  Dense_Row* row;
  dimension_type idx;
};

/*! \brief Read-only row position that visits every logical coefficient.

  end() has index size(); zero coefficients are not skipped. The row must
  outlive the iterator. Dereference requires an occupied position, and each
  movement must remain within the row range. Equality compares owner and
  index. Prefix movement returns this iterator; postfix returns its old
  position. Row mutations retain their documented invalidation rules.

  @satisfies PPL-SPEC-000289
*/
class Parma_Polyhedra_Library::Dense_Row::const_iterator {
public:

  typedef std::bidirectional_iterator_tag iterator_category;
  typedef const Coefficient value_type;
  typedef std::ptrdiff_t difference_type;
  typedef value_type* pointer;
  typedef Coefficient_traits::const_reference reference;

  /*! \brief Creates a null position to be bound before access or traversal.

    @satisfies PPL-SPEC-000289
  */
  const_iterator();
  /*! \brief Binds row r at index i, admitting its one-past position.

    @satisfies PPL-SPEC-000289
  */
  const_iterator(const Dense_Row& r, dimension_type i);

  //! Prevent binding an iterator to a temporary owner.
  /*! @satisfies PPL-SPEC-000289 Rejects a temporary backing owner. */
  const_iterator(const Dense_Row&&, dimension_type) = delete;

  /*! \brief Borrows the coefficient at the current occupied position.

    @satisfies PPL-SPEC-000289
  */
  Coefficient_traits::const_reference operator*() const;

  /*! \brief
    Returns the index of the element pointed to by \c *this.

    If itr is a valid iterator for row, <CODE>row[itr.index()]</CODE> is
      equivalent to *itr.

      \return
      the index of the element pointed to by \c *this.

    @satisfies PPL-SPEC-000289
  */
  dimension_type index() const;

  /*! \brief Advances one slot and returns this iterator.

    @satisfies PPL-SPEC-000289
  */
  const_iterator& operator++() &;
  /*! \brief Advances one slot and returns the preceding position.

    @satisfies PPL-SPEC-000289
  */
  const_iterator operator++(int);

  /*! \brief Retreats one slot and returns this iterator.

    @satisfies PPL-SPEC-000289
  */
  const_iterator& operator--() &;
  /*! \brief Retreats one slot and returns the preceding position.

    @satisfies PPL-SPEC-000289
  */
  const_iterator operator--(int);

  /*! \brief Tests whether owner and coefficient index both match x.

    @satisfies PPL-SPEC-000289

    Inequality expressions negate this comparison through C++20 rewriting.
  */
  bool operator==(const const_iterator& x) const;
  /*! \brief Tests whether owner or coefficient index differs from x.

    @satisfies PPL-SPEC-000289
  */
  bool operator!=(const const_iterator& x) const;

  /*! \brief Tests the null default state or a live in-range owner/index pair.

    @satisfies PPL-SPEC-000289
  */
  bool OK() const;

private:
  const Dense_Row* row;
  dimension_type idx;
};


namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps \p x with \p y.

  \relates Dense_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000285 */
void swap(Dense_Row& x, Dense_Row& y) noexcept;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Swaps objects referred by \p x and \p y.

  \relates Dense_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000285 */
void iter_swap(std::vector<Dense_Row>::iterator x,
               std::vector<Dense_Row>::iterator y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are equal.

  \relates Dense_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000300
  Inequality expressions negate this comparison through C++20 rewriting.

  \param x
  The dense row operand.
  \param y
  The dense row operand.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
bool operator==(const Dense_Row& x, const Dense_Row& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \relates Dense_Row */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000298 */
void linear_combine(Dense_Row& x, const Dense_Row& y,
                    Coefficient_traits::const_reference coeff1,
                    Coefficient_traits::const_reference coeff2);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Equivalent to <CODE>x[i] = x[i] * c1 + y[i] * c2</CODE>, for each i in
  [start, end).

  \relates Dense_Row
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000299 */
void linear_combine(Dense_Row& x, const Dense_Row& y,
                    Coefficient_traits::const_reference c1,
                    Coefficient_traits::const_reference c2,
                    dimension_type start, dimension_type end);

} // namespace Parma_Polyhedra_Library

#include "Dense_Row_inlines.hh"
#include "Dense_Row_templates.hh"

#endif // !defined(PPL_DENSE_ROW_DEFS_HH)
