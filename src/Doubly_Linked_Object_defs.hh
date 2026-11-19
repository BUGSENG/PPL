/* Doubly_Linked_Object class declaration.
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

#ifndef PPL_DOUBLY_LINKED_OBJECT_DEFS_HH
#define PPL_DOUBLY_LINKED_OBJECT_DEFS_HH 1

#include "Doubly_Linked_Object_types.hh"
#include "EList_types.hh"
#include "EList_Iterator_types.hh"

/*! \if Include_Implementation_Details
  \brief
  A (base) class for doubly linked objects.

  @satisfies PPL-SPEC-000642 Maintains embedded reciprocal chain links at stable node addresses.

  \endif
*/
class Parma_Polyhedra_Library::Implementation::Doubly_Linked_Object {
public:
  /*! \brief
    Leaves the link storage unbound.

    Bind it by insertion or initialize a reciprocal link pair before linked
    use or destruction. No chain or independently destructible node has
    been established merely by this construction.

    @satisfies PPL-SPEC-000643 Creates unbound link storage for binding before linked use or destruction.
  */
  Doubly_Linked_Object();

  /*! \brief
    Creates a chain element with forward link \p f and backward link \p b.

    @satisfies PPL-SPEC-000643 Stores the supplied forward/backward links without updating neighboring objects.

    \param f
    The next object in the linked sequence.
    \param b
    The previous object in the linked sequence.
  */
  Doubly_Linked_Object(Doubly_Linked_Object* f, Doubly_Linked_Object* b);

  /*! \brief
    Inserts \p y before \p *this.

    @satisfies PPL-SPEC-000644 Links an unlinked donor immediately before this live chain position.

    \param y
    The other input value.
  */
  void insert_before(Doubly_Linked_Object& y);

  /*! \brief
    Inserts \p y after \p *this.

    @satisfies PPL-SPEC-000644 Links an unlinked donor immediately after this live chain position.

    \param y
    The other input value.
  */
  void insert_after(Doubly_Linked_Object& y);

  /*! \brief
    Erases \p *this from the chain and returns a pointer to the next
    element.

    @satisfies PPL-SPEC-000645 Unlinks this node and returns its former successor.
    @satisfies PPL-SPEC-000648

    \return
    A borrowed pointer to the following node after this node is unlinked.
  */
  Doubly_Linked_Object* erase();

  /*! \brief
    Erases \p *this from the chain.

    @satisfies PPL-SPEC-000645 Removes this node without destroying neighboring payloads.
  */
  ~Doubly_Linked_Object();

private:
  //! Forward link.
  Doubly_Linked_Object* next;

  //! Backward link.
  Doubly_Linked_Object* prev;

  template <typename T> friend class EList;
  template <typename T> friend class EList_Iterator;
};

#include "Doubly_Linked_Object_inlines.hh"

#endif // !defined(PPL_DOUBLY_LINKED_OBJECT_DEFS_HH)
