/* Swapping_Vector class declaration.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#ifndef PPL_SWAPPING_VECTOR_DEFS_HH
#define PPL_SWAPPING_VECTOR_DEFS_HH 1

#include "Swapping_Vector_types.hh"
#include "globals_defs.hh"
#include <vector>

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A wrapper for std::vector that calls a swap() method instead of copying
//! elements, when possible.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000581 Owns an ordered element sequence independently of spare capacity.
    @satisfies PPL-SPEC-000583 Uses the implicit vector copy/move and destruction operations for element ownership.
    @satisfies PPL-SPEC-000592 Retains element-dependent failure and partial-owner cleanup guarantees.
*/
template <typename T>
class Swapping_Vector {

public:
  typedef typename std::vector<T>::const_iterator const_iterator;
  typedef typename std::vector<T>::iterator iterator;
  typedef typename std::vector<T>::size_type size_type;

  /*! @satisfies PPL-SPEC-000582 Constructs an empty sequence.
  */
  Swapping_Vector();
  /*! @satisfies PPL-SPEC-000582 Constructs the specified number of value-initialized elements.
      @satisfies PPL-SPEC-000592 Destroys partial element storage if construction fails.
  */
  explicit Swapping_Vector(dimension_type new_size);
  /*! @satisfies PPL-SPEC-000582 Constructs element copies of the fill argument.
      @satisfies PPL-SPEC-000592 Destroys partial fill construction on failure.
  */
  Swapping_Vector(dimension_type new_size, const T& x);

  /*! @satisfies PPL-SPEC-000590 Destroys live elements while retaining vector capacity.
  */
  void clear();
  /*! @satisfies PPL-SPEC-000585 Prepares replacement storage and transfers existing elements by swaps.
      @satisfies PPL-SPEC-000592 Cleans incomplete replacement preparation without altering the old sequence.
  */
  void reserve(dimension_type new_capacity);
  /*! @satisfies PPL-SPEC-000586 Retains the common prefix and value-initializes introduced elements.
      @satisfies PPL-SPEC-000592 Propagates element-construction failure while retaining owned storage.
  */
  void resize(dimension_type new_size);
  /*! @satisfies PPL-SPEC-000586 Retains the common prefix and copies the fill value into introduced elements.
      @satisfies PPL-SPEC-000592 Propagates fill-construction failure while retaining owned storage.
  */
  void resize(dimension_type new_size, const T& x);

  /*! @satisfies PPL-SPEC-000584 Reports the live element count.
  */
  dimension_type size() const;
  /*! @satisfies PPL-SPEC-000584 Reports allocated element slots.
  */
  dimension_type capacity() const;
  /*! @satisfies PPL-SPEC-000584 Reports whether the live sequence is empty.
  */
  bool empty() const;

  /*! @satisfies PPL-SPEC-000590 Exchanges complete sequences and capacities.
  */
  void m_swap(Swapping_Vector& v) noexcept;

  /*! @satisfies PPL-SPEC-000584 Borrows a mutable indexed element.
  */
  T& operator[](dimension_type i);
  /*! @satisfies PPL-SPEC-000584 Borrows a const indexed element.
  */
  const T& operator[](dimension_type i) const;

  /*! @satisfies PPL-SPEC-000584 Borrows the final live element.
  */
  T& back();
  /*! @satisfies PPL-SPEC-000584 Borrows the final live element through a const owner.
  */
  const T& back() const;

  /*! @satisfies PPL-SPEC-000587 Appends an element copy after any needed reservation.
      @satisfies PPL-SPEC-000592 Retains owned storage when append copying reports failure.
  */
  void push_back(const T& x);
  /*! @satisfies PPL-SPEC-000587 Destroys exactly the final element.
  */
  void pop_back();

  /*! @satisfies PPL-SPEC-000584 Begins mutable ordered traversal.
  */
  iterator begin();
  /*! @satisfies PPL-SPEC-000584 Ends mutable ordered traversal.
  */
  iterator end();
  /*! @satisfies PPL-SPEC-000584 Begins const ordered traversal.
  */
  const_iterator begin() const;
  /*! @satisfies PPL-SPEC-000584 Ends const ordered traversal.
  */
  const_iterator end() const;

  /*! @satisfies PPL-SPEC-000588 Removes one element by survivor swaps and returns its successor position.
  */
  iterator erase(iterator itr);
  /*! @satisfies PPL-SPEC-000589 Removes a half-open range while retaining ordered survivor values.
  */
  iterator erase(iterator first, iterator last);

  // This is defined only if T has an external_memory_in_bytes() method.
  /*! @satisfies PPL-SPEC-000591 Accounts for allocated element slots and every live element payload.
  */
  memory_size_type external_memory_in_bytes() const;

  /*! @satisfies PPL-SPEC-000584 Reports the underlying vector element limit.
  */
  dimension_type max_num_rows();

private:
  std::vector<T> impl;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \relates Swapping_Vector */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000590 Exchanges complete swapping-vector owners. */
template <typename T>
void swap(Swapping_Vector<T>& x, Swapping_Vector<T>& y) noexcept;

} // namespace Parma_Polyhedra_Library

#include "Swapping_Vector_inlines.hh"

#endif // !defined(PPL_SWAPPING_VECTOR_DEFS_HH)
