/* Pending_List class declaration.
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

#ifndef PPL_PENDING_LIST_DEFS_HH
#define PPL_PENDING_LIST_DEFS_HH 1

#include "Pending_List_types.hh"
#include "Pending_Element_defs.hh"
#include "EList_defs.hh"
#include "Handler_types.hh"

/*! \brief
  An ordered list for recording pending watchdog events.

  @satisfies PPL-SPEC-000801 Owns the ordered active event sequence and recycled inactive nodes.
*/
template <typename Traits>
class Parma_Polyhedra_Library::Implementation::Watchdog::Pending_List {
public:
  //! A non-const iterator to traverse the list.
  typedef typename EList<Pending_Element<typename Traits::Threshold> >::iterator iterator;

  //! A const iterator to traverse the list.
  typedef typename EList<Pending_Element<typename Traits::Threshold> >::const_iterator const_iterator;

  /*! \brief
    Constructs an empty list.

    @satisfies PPL-SPEC-000806 Constructs independent empty active and free lists.
  */
  Pending_List();

  /*! \brief
    Destructor.

    @satisfies PPL-SPEC-000806 Releases active and inactive nodes without notifying borrowed handlers.
  */
  ~Pending_List();

  /*! \brief
    Inserts a distinct active event in nondecreasing threshold order.

    Copy the threshold and borrow the handler and flag without notifying or
    resetting them. Existing active threshold storage may supply deadline.
    Equivalent deadlines remain distinct with unspecified relative order.
    Reuse a pooled node before allocating; admitted threshold operations and
    comparison must not throw. Borrowed bindings must outlive active use.

    @satisfies PPL-SPEC-000807
    @satisfies PPL-SPEC-000808
    @satisfies PPL-SPEC-000810
    @satisfies PPL-SPEC-000814

    \param deadline
    The time limit associated with the operation.
    \param handler
    The callback invoked when the limit is reached.
    \param expired_flag
    The flag recording whether the associated limit has expired.
    \return
    The iterator identifying the resulting position in the sequence.
  */
  iterator insert(const typename Traits::Threshold& deadline,
                  const Handler& handler,
                  bool& expired_flag);

  /*! \brief
    Removes one active event, retains its node for reuse and returns its
    successor.

    Require a live active position in this list. It becomes invalid as an
    active-event position even while the node remains pooled. Do not notify
    the handler, modify the flag or allocate a node. Other active positions
    retain their node identities.

    @satisfies PPL-SPEC-000814
    @satisfies PPL-SPEC-000809

    \param position
    The position at which the operation is performed.
    \return
    The iterator identifying the resulting position in the sequence.
  */
  iterator erase(iterator position);

  /*! \brief
    Returns <CODE>true</CODE> if and only if the list is empty.

    @satisfies PPL-SPEC-000812 Reports active-event emptiness independently of retained pool storage.

    \return
    <CODE>true</CODE> if and only if the list is empty.
  */
  bool empty() const;

  /*! \brief
    Returns an iterator pointing to the beginning of the list.

    @satisfies PPL-SPEC-000811 Starts the active event range.

    \return
    An iterator pointing to the beginning of the list.
  */
  iterator begin();

  /*! \brief
    Returns an iterator pointing one past the last element in the list.

    @satisfies PPL-SPEC-000811 Ends the active event range.

    \return
    An iterator pointing one past the last element in the list.
  */
  iterator end();

  /*! \brief
    Checks inspectable node hooks and nondecreasing active deadlines.

    Free nodes need not be sorted, and their old external bindings need not
    be live. Do not dereference handlers or flags. This is not memory-safe
    validation of arbitrarily corrupted ring links.

    @satisfies PPL-SPEC-000813

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

private:
  EList<Pending_Element<typename Traits::Threshold> > active_list;
  EList<Pending_Element<typename Traits::Threshold> > free_list;
};

#include "Pending_List_inlines.hh"
#include "Pending_List_templates.hh"

#endif // !defined(PPL_PENDING_LIST_DEFS_HH)
