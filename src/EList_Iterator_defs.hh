/* EList_Iterator class declaration.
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

#ifndef PPL_ELIST_ITERATOR_DEFS_HH
#define PPL_ELIST_ITERATOR_DEFS_HH 1

#include "EList_Iterator_types.hh"
#include "EList_types.hh"
#include "Doubly_Linked_Object_types.hh"
#include <type_traits>

namespace Parma_Polyhedra_Library {

namespace Implementation {

//! Returns <CODE>true</CODE> if and only if \p x and \p y are equal.
/*! @satisfies PPL-SPEC-000641 Compares embedded-node pointer identity. */
template <typename T>
bool operator==(const EList_Iterator<T>& x, const EList_Iterator<T>& y);

//! Returns <CODE>true</CODE> if and only if \p x and \p y are different.
/*! @satisfies PPL-SPEC-000641 Compares embedded-node pointer inequality. */
template <typename T>
bool operator!=(const EList_Iterator<T>& x, const EList_Iterator<T>& y);

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

//! A class providing iterators for embedded lists.
/*! @satisfies PPL-SPEC-000637 Borrows a typed embedded-node position and its live links.
    @satisfies PPL-SPEC-000638 Retains bound node identity through implicit copying, assignment and destruction.
*/
template <typename T>
class Parma_Polyhedra_Library::Implementation::EList_Iterator {
  using node_type = std::conditional_t<std::is_const_v<T>,
                                       const Doubly_Linked_Object,
                                       Doubly_Linked_Object>;
public:
  //! Constructs an unbound iterator; bind it before observing its position.
  /*! @satisfies PPL-SPEC-000638 Creates unbound position storage for later pointer assignment. */
  EList_Iterator();

  //! Constructs an iterator pointing to \p p.
  /*! @satisfies PPL-SPEC-000638 Binds the supplied embedded-node pointer. */
  explicit EList_Iterator(node_type* p);

  //! Changes \p *this so that it points to \p p.
  /*! @satisfies PPL-SPEC-000638 Binds the supplied node pointer and returns this wrapper. */
  EList_Iterator& operator=(node_type* p) &;

  //! Indirect member selector.
  /*! @satisfies PPL-SPEC-000639 Returns the live typed node pointer. */
  T* operator->();

  //! Dereference operator.
  /*! @satisfies PPL-SPEC-000639 Returns the exact live typed node reference. */
  T& operator*();

  //! Preincrement operator.
  /*! @satisfies PPL-SPEC-000640 Follows the forward embedded link and returns this wrapper. */
  EList_Iterator& operator++() &;

  //! Postincrement operator.
  /*! @satisfies PPL-SPEC-000640 Follows the forward link while returning the preceding position. */
  EList_Iterator operator++(int);

  //! Predecrement operator.
  /*! @satisfies PPL-SPEC-000640 Follows the backward embedded link and returns this wrapper. */
  EList_Iterator& operator--() &;

  //! Postdecrement operator.
  /*! @satisfies PPL-SPEC-000640 Follows the backward link while returning the preceding position. */
  EList_Iterator operator--(int);

private:
  template <typename>
  friend class Parma_Polyhedra_Library::Implementation::EList;

  //! Embedded pointer.
  node_type* ptr;

  friend bool operator==<T>(const EList_Iterator& x, const EList_Iterator& y);

  friend bool operator!=<T>(const EList_Iterator& x, const EList_Iterator& y);
};

#include "EList_Iterator_inlines.hh"

#endif // !defined(PPL_ELIST_ITERATOR_DEFS_HH)
