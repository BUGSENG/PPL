/* EList class declaration.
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

#ifndef PPL_ELIST_DEFS_HH
#define PPL_ELIST_DEFS_HH 1

#include "EList_types.hh"
#include "Doubly_Linked_Object_defs.hh"
#include "EList_Iterator_defs.hh"

/*! \if Include_Implementation_Details
  \brief
  Owns a doubly linked ring with links embedded in its nodes.

  Linked node addresses must remain stable and nodes must be eligible for
  scalar delete through T*. Insertion takes ownership of an unlinked node;
  erasure returns ownership without deleting it. Destruction deletes all
  nodes that remain in the list. Copying link fields does not copy a ring.

  @satisfies PPL-SPEC-000642 Owns heap nodes in an embedded ring with a distinct stable sentinel.


  \endif
*/
template <typename T>
class Parma_Polyhedra_Library::Implementation::EList
  : private Doubly_Linked_Object {
public:
  /*! \brief
    A const iterator to traverse the list.

    @satisfies PPL-SPEC-000649 Provides a const element range over the same embedded nodes.
  */
  typedef EList_Iterator<const T> const_iterator;

  /*! \brief
    A non-const iterator to traverse the list.

    @satisfies PPL-SPEC-000649 Provides a mutable element range over the embedded nodes.
  */
  typedef EList_Iterator<T> iterator;

  /*! \brief
    Constructs an empty list.

    @satisfies PPL-SPEC-000646 Constructs an empty owner and self-linked sentinel.
  */
  EList();

  /*! \brief
    Destructs the list and all the elements in it.

    @satisfies PPL-SPEC-000646 Removes and deletes every node still owned by this list.
  */
  ~EList();

  /*! \brief
    Pushes \p obj to the front of the list.

    @satisfies PPL-SPEC-000647 Takes ownership of an unlinked donor at the front.

    \param obj
    The object inserted into the sequence.
  */
  void push_front(T& obj);

  /*! \brief
    Pushes \p obj to the back of the list.

    @satisfies PPL-SPEC-000647 Takes ownership of an unlinked donor at the back.

    \param obj
    The object inserted into the sequence.
  */
  void push_back(T& obj);

  /*! \brief
    Inserts \p obj just before \p position and returns an iterator
    that points to the inserted object.

  @satisfies PPL-SPEC-000647 Takes ownership of an unlinked donor immediately before the current position.

    \param position
    The position at which the operation is performed.
    \param obj
    The object inserted into the sequence.
    \return
    The iterator identifying the resulting position in the sequence.
  */
  iterator insert(iterator position, T& obj);

  /*! \brief
    Detaches the element pointed to by \p position, returning
    an iterator pointing to the next element, if any, or end(), otherwise.

    position must be an occupied position in this list. The detached node
    is not deleted and becomes caller-owned, independently destructible or
    eligible for reinsertion. Other node positions and end() remain valid.

  @satisfies PPL-SPEC-000648 Removes membership without deleting the node and returns its following position.

    \param position
    The position at which the operation is performed.
    \return
    The iterator identifying the resulting position in the sequence.
  */
  iterator erase(iterator position);

  /*! \brief
    Returns <CODE>true</CODE> if and only if the list is empty.

    @satisfies PPL-SPEC-000649 Reports whether the sentinel range has no nodes.

    \return
    <CODE>true</CODE> if and only if the list is empty.
  */
  bool empty() const;

  /*! \brief
    Returns an iterator pointing to the beginning of the list.

    @satisfies PPL-SPEC-000649 Returns the first mutable node or this owner sentinel.

    \return
    An iterator pointing to the beginning of the list.
  */
  iterator begin();

  /*! \brief
    Returns an iterator pointing one past the last element in the list.

    @satisfies PPL-SPEC-000649 Returns this owner sentinel position.

    \return
    An iterator pointing one past the last element in the list.
  */
  iterator end();

  /*! \brief
    Returns a const iterator pointing to the beginning of the list.

    @satisfies PPL-SPEC-000649 Returns the first const node or this owner sentinel.

    \return
    A const iterator pointing to the beginning of the list.
  */
  const_iterator begin() const;

  /*! \brief
    Returns a const iterator pointing one past the last element in the list.

    @satisfies PPL-SPEC-000649 Returns this owner sentinel as a const element position.

    \return
    A const iterator pointing one past the last element in the list.
  */
  const_iterator end() const;

  /*! \brief
    Tests node OK() hooks in list order, stopping on the first failure.

    The ring must already be structurally valid. True certifies the node
    hook results, including vacuous success for an empty list; it does not
    establish ownership, link reciprocity or safe traversal.

    @satisfies PPL-SPEC-000650 Checks node hooks in order until the first false result or the end.

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;
};

#include "EList_inlines.hh"

#endif // !defined(PPL_ELIST_DEFS_HH)
