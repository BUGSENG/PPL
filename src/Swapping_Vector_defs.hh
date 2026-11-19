/* Swapping_Vector class declaration.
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

#ifndef PPL_SWAPPING_VECTOR_DEFS_HH
#define PPL_SWAPPING_VECTOR_DEFS_HH 1

#include "Swapping_Vector_types.hh"
#include "globals_defs.hh"
#include <vector>
#include <concepts>

namespace Parma_Polyhedra_Library {

/*! \if Include_Implementation_Details
  \brief Selects the local-progress copy used during container fill.
  @satisfies PPL-SPEC-000582
  \endif
*/
struct Container_Copy_Tag {};

// Only container implementation code creates this transfer token.
/*!
  @satisfies PPL-SPEC-000583
  @satisfies PPL-SPEC-000585
*/
class Container_Transfer_Tag {
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Selects the explicitly consuming container transfer used by
      reservation and append ownership operations.
    @satisfies PPL-SPEC-000585
    @satisfies PPL-SPEC-000587
  */
  #endif
  /* @satisfies PPL-SPEC-000585
     @satisfies PPL-SPEC-000587 */
  Container_Transfer_Tag() = default;
  template <typename> friend class Swapping_Vector;
};


/*! \if Include_Implementation_Details
  \brief Relocates owned vector elements without copying their resources.

  Own an ordered element sequence independently of spare capacity. Selected
  operations require the element construction, copy, destruction and swap
  operations they instantiate. Element swaps and destruction must not throw.
  Borrowed elements and iterators follow vector range and invalidation rules.

  @satisfies PPL-SPEC-000581
  @satisfies PPL-SPEC-000583
  @satisfies PPL-SPEC-000592

  \endif
*/
template <typename T>
class Swapping_Vector {

public:
  typedef typename std::vector<T>::const_iterator const_iterator;
  typedef typename std::vector<T>::iterator iterator;
  typedef typename std::vector<T>::size_type size_type;

  /*! \brief
  Constructs an empty sequence.

  @satisfies PPL-SPEC-000582
*/
  Swapping_Vector();
  /*! \brief
  Constructs the specified number of value-initialized elements.

  @satisfies PPL-SPEC-000582
      @satisfies PPL-SPEC-000592 Destroys partial element storage if construction fails.

    \param new_size
    The requested new number of elements.
  */
  explicit Swapping_Vector(dimension_type new_size);
  /*! \brief
  Constructs element copies of the fill argument.

  @satisfies PPL-SPEC-000582
      @satisfies PPL-SPEC-000592 Destroys partial fill construction on failure.

    \param new_size
    The requested new number of elements.
    \param x
    The source value used to initialize this object.
  */
  Swapping_Vector(dimension_type new_size, const T& x);

  /*! \brief
    Copies each element directly with an additional construction argument.

    \tparam Arg
    The type of the common additional construction argument.
    \param source
    The vector whose elements are copied.
    \param argument
    The additional argument supplied to each element constructor.

    @satisfies PPL-SPEC-000582
  */
  template <typename Arg>
    requires std::constructible_from<T, const T&, const Arg&>
  Swapping_Vector(const Swapping_Vector& source, const Arg& argument);


  /*! \brief
  Destroys live elements while retaining vector capacity.

  @satisfies PPL-SPEC-000590
*/
  void clear();
  /*! \brief
  Prepares replacement storage and transfers existing element owners.


  Requests within capacity preserve element locations. Larger requests
  use nonthrowing moves when available without nontrivial copy fallback;
  otherwise they swap each live value into a default-constructed slot.
  Failed replacement preparation leaves the original allocation intact.
  @satisfies PPL-SPEC-000585
      @satisfies PPL-SPEC-000592 Cleans incomplete replacement preparation without altering the old sequence.

    \param new_capacity
    The requested minimum storage capacity.
  */
  void reserve(dimension_type new_capacity);

  // Reserve by transferring internal owners that are immediately destroyed.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Transfers existing element owners to the requested vector
      reservation.
    \param new_capacity Requested capacity of the consuming vector.
    @satisfies PPL-SPEC-000585
  */
  #endif
  /* @satisfies PPL-SPEC-000585 */
  void reserve_consume(dimension_type new_capacity);
  /*! \brief
  Retains the common prefix and value-initializes introduced elements.


  Retain the common prefix and destroy a removed suffix. Growth value-
  initializes added elements and may relocate existing storage by moves or swaps.
  Recoverable construction failure preserves the preceding logical sequence,
  but a completed preliminary reservation may have invalidated borrows.
  @satisfies PPL-SPEC-000586
      @satisfies PPL-SPEC-000592 Propagates element-construction failure while retaining owned storage.

    \param new_size
    The requested new number of elements.
  */
  void resize(dimension_type new_size);
  /*! \brief
  Retains the common prefix and copies the fill value into introduced
  elements.


  Use x's entry value, admitting a borrow from a retained element even when
  growth reallocates. Capture it before relocation can invalidate the
  reference. Recoverable growth failure preserves the preceding logical
  sequence; a completed reservation may have changed element locations.
  @satisfies PPL-SPEC-000586
      @satisfies PPL-SPEC-000592 Propagates fill-construction failure while retaining owned storage.

    \param new_size
    The requested new number of elements.
    \param x
    The first input value.
  */
  void resize(dimension_type new_size, const T& x);

  /*! \brief
  Reports the live element count.

  @satisfies PPL-SPEC-000584

    \return
    The number of stored elements.
  */
  dimension_type size() const;
  /*! \brief
  Reports allocated element slots.

  @satisfies PPL-SPEC-000584

    \return
    The currently allocated element capacity.
  */
  dimension_type capacity() const;
  /*! \brief
  Reports whether the live sequence is empty.

  @satisfies PPL-SPEC-000584

    \return
    \c true if the represented sequence or set is empty; \c false otherwise.
  */
  bool empty() const;

  /*! \brief
  Exchanges complete sequences and capacities.

  @satisfies PPL-SPEC-000590

    \param v
    The object whose value is exchanged with the other operand.
  */
  void m_swap(Swapping_Vector& v) noexcept;

  /*! \brief
  Borrows a mutable indexed element.

  @satisfies PPL-SPEC-000584

    \param i
    The index of the selected element or space dimension.
    \return
    The element at the specified index.
  */
  T& operator[](dimension_type i) &;

  /*! @satisfies PPL-SPEC-000584 Requires a live lvalue owner for the borrowed result. */
  T& operator[](dimension_type i) && = delete;
  /*! \brief
  Borrows a const indexed element.

  @satisfies PPL-SPEC-000584

    \param i
    The index of the selected element or space dimension.
    \return
    The element at the specified index.
  */
  const T& operator[](dimension_type i) const &;

  /*! @satisfies PPL-SPEC-000584 Requires a live lvalue owner for the borrowed result. */
  const T& operator[](dimension_type i) const && = delete;

  /*! \brief
  Borrows the final live element.

  @satisfies PPL-SPEC-000584

    \return
    A reference to the last element.
  */
  T& back() &;

  /*! @satisfies PPL-SPEC-000584 Requires a live lvalue owner for the borrowed result. */
  T& back() && = delete;
  /*! \brief
  Borrows the final live element through a const owner.

  @satisfies PPL-SPEC-000584

    \return
    A reference to the last element.
  */
  const T& back() const &;

  /*! @satisfies PPL-SPEC-000584 Requires a live lvalue owner for the borrowed result. */
  const T& back() const && = delete;

  /*! \brief
  Appends an element copy after any needed reservation.


  x may borrow an existing element. Capture its entry value before a
  reservation can invalidate the borrow. Recoverable copy/allocation failure
  preserves the old sequence, although reservation may change locations.
  @satisfies PPL-SPEC-000587
      @satisfies PPL-SPEC-000592 Retains owned storage when append copying reports failure.

    \param x
    The first input value.
  */
  void push_back(const T& x);

  // Append an independent transient owner, then destroy or restore its value.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Appends the transferred element owner while preserving the
      retained sequence.
    \param x Mutable source value consumed by the transfer operation.
    @satisfies PPL-SPEC-000587
  */
  #endif
  /* @satisfies PPL-SPEC-000587 */
  void push_back_consume(T& x);

  /*! \brief
  Destroys exactly the final element.

  @satisfies PPL-SPEC-000587
*/
  void pop_back();

  /*! \brief
  Begins mutable ordered traversal.

  @satisfies PPL-SPEC-000584

    \return
    An iterator to the first element.
  */
  iterator begin() &;

  /*! @satisfies PPL-SPEC-000584 Requires a live lvalue owner for the borrowed result. */
  iterator begin() && = delete;
  /*! \brief
  Ends mutable ordered traversal.

  @satisfies PPL-SPEC-000584

    \return
    The past-the-end iterator.
  */
  iterator end() &;

  /*! @satisfies PPL-SPEC-000584 Requires a live lvalue owner for the borrowed result. */
  iterator end() && = delete;
  /*! \brief
  Begins const ordered traversal.

  @satisfies PPL-SPEC-000584

    \return
    An iterator to the first element.
  */
  const_iterator begin() const &;

  /*! @satisfies PPL-SPEC-000584 Requires a live lvalue owner for the borrowed result. */
  const_iterator begin() const && = delete;
  /*! \brief
  Ends const ordered traversal.

  @satisfies PPL-SPEC-000584

    \return
    The past-the-end iterator.
  */
  const_iterator end() const &;

  /*! @satisfies PPL-SPEC-000584 Requires a live lvalue owner for the borrowed result. */
  const_iterator end() const && = delete;

  /*! \brief
  Removes one element by survivor swaps and returns its successor position.


  itr must be an occupied same-vector position. Shift survivors by swaps,
  retain capacity and return the shifted successor or the new end().
  @satisfies PPL-SPEC-000588

    \param itr
    The iterator selecting the position in the sequence.
    \return
    The iterator identifying the resulting position in the sequence.
  */
  iterator erase(iterator itr) &;

  /*! @satisfies PPL-SPEC-000588 Requires a live lvalue owner for the borrowed result. */
  iterator erase(iterator itr) && = delete;
  /*! \brief
  Removes a half-open range while retaining ordered survivor values.


  Require an ordered same-vector half-open range, admitting empty and full
  ranges. Retain capacity and survivor order. Return the first position
  after the retained prefix, possibly the new end().
  @satisfies PPL-SPEC-000589

    \param first
    The iterator at the beginning of the input range.
    \param last
    The past-the-end iterator of the input range.
    \return
    The iterator identifying the resulting position in the sequence.
  */
  iterator erase(iterator first, iterator last) &;

  /*! @satisfies PPL-SPEC-000589 Requires a live lvalue owner for the borrowed result. */
  iterator erase(iterator first, iterator last) && = delete;

  // This is defined only if T has an external_memory_in_bytes() method.
  /*! \brief
  Accounts for allocated element slots and every live element payload.

  @satisfies PPL-SPEC-000591

    \return
    The number of bytes managed by the object.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! \brief
  Reports the underlying vector element limit.

  @satisfies PPL-SPEC-000584

    \return
    The supported maximum number of rows.
  */
  dimension_type max_num_rows();

private:
  std::vector<T> impl;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \relates Swapping_Vector */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! \if Include_Implementation_Details
  \brief
  Exchanges complete swapping-vector owners.

  @satisfies PPL-SPEC-000590

  \endif

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename T>
void swap(Swapping_Vector<T>& x, Swapping_Vector<T>& y) noexcept;

} // namespace Parma_Polyhedra_Library

#include "Swapping_Vector_inlines.hh"

#endif // !defined(PPL_SWAPPING_VECTOR_DEFS_HH)
