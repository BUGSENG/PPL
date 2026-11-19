/* EList_Iterator class declaration.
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

#ifndef PPL_ELIST_ITERATOR_DEFS_HH
#define PPL_ELIST_ITERATOR_DEFS_HH 1

#include "EList_Iterator_types.hh"
#include "EList_types.hh"
#include "Doubly_Linked_Object_types.hh"
#include <type_traits>

namespace Parma_Polyhedra_Library {

namespace Implementation {

/*! \if Include_Implementation_Details
  \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are equal.

  @satisfies PPL-SPEC-000641 Compares embedded-node pointer identity.

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are equal.
*/
template <typename T>
bool operator==(const EList_Iterator<T>& x, const EList_Iterator<T>& y);

/*! \if Include_Implementation_Details
  \brief
  Returns <CODE>true</CODE> if and only if \p x and \p y are different.

  @satisfies PPL-SPEC-000641 Compares embedded-node pointer inequality.

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  <CODE>true</CODE> if and only if \p x and \p y are different.
*/
template <typename T>
bool operator!=(const EList_Iterator<T>& x, const EList_Iterator<T>& y);

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

/*! \if Include_Implementation_Details
  \brief
  A class providing iterators for embedded lists.

  @satisfies PPL-SPEC-000637 Borrows a typed embedded-node position and its live links.
  @satisfies PPL-SPEC-000638 Retains bound node identity through implicit copying, assignment and destruction.

  \endif
*/
template <typename T>
class Parma_Polyhedra_Library::Implementation::EList_Iterator {
  using node_type = std::conditional_t<std::is_const_v<T>,
                                       const Doubly_Linked_Object,
                                       Doubly_Linked_Object>;
public:
  /*! \brief
    Constructs an unbound iterator; bind it before observing its position.

    @satisfies PPL-SPEC-000638 Creates unbound position storage for later pointer assignment.
  */
  EList_Iterator();

  /*! \brief
    Constructs an iterator pointing to \p p.

    @satisfies PPL-SPEC-000638 Binds the supplied embedded-node pointer.

    \param p
    The linked node designated by this iterator.
  */
  explicit EList_Iterator(node_type* p);

  /*! \brief
    Changes \p *this so that it points to \p p.

    @satisfies PPL-SPEC-000638 Binds the supplied node pointer and returns this wrapper.

    \param p
    The linked node designated by this iterator.
    \return
    A reference to \p *this after the update.
  */
  EList_Iterator& operator=(node_type* p) &;

  /*! \brief
    Indirect member selector.

    @satisfies PPL-SPEC-000639 Returns the live typed node pointer.

    \return
    A pointer to the element designated by the iterator.
  */
  T* operator->();

  /*! \brief
    Dereference operator.

    @satisfies PPL-SPEC-000639 Returns the exact live typed node reference.

    \return
    The element designated by the iterator.
  */
  T& operator*();

  /*! \brief
    Preincrement operator.

    @satisfies PPL-SPEC-000640 Follows the forward embedded link and returns this wrapper.

    \return
    A reference to the updated iterator.
  */
  EList_Iterator& operator++() &;

  /*! \brief
    Postincrement operator.

    @satisfies PPL-SPEC-000640 Follows the forward link while returning the preceding position.

    \return
    The iterator value before the update.
  */
  EList_Iterator operator++(int);

  /*! \brief
    Predecrement operator.

    @satisfies PPL-SPEC-000640 Follows the backward embedded link and returns this wrapper.

    \return
    A reference to the updated iterator.
  */
  EList_Iterator& operator--() &;

  /*! \brief
    Postdecrement operator.

    @satisfies PPL-SPEC-000640 Follows the backward link while returning the preceding position.

    \return
    The iterator value before the update.
  */
  EList_Iterator operator--(int);

private:
  template <typename>
  friend class Parma_Polyhedra_Library::Implementation::EList;

  //! Embedded pointer.
  node_type* ptr;

  /* @satisfies PPL-SPEC-000811 */
  friend bool operator==<T>(const EList_Iterator& x, const EList_Iterator& y);

  /* @satisfies PPL-SPEC-000811 */
  friend bool operator!=<T>(const EList_Iterator& x, const EList_Iterator& y);
};

#include "EList_Iterator_inlines.hh"

#endif // !defined(PPL_ELIST_ITERATOR_DEFS_HH)
