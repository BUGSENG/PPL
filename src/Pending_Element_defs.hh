/* Pending_Element class declaration.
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

#ifndef PPL_PENDING_ELEMENT_DEFS_HH
#define PPL_PENDING_ELEMENT_DEFS_HH 1

#include "Pending_Element_types.hh"
#include "Doubly_Linked_Object_defs.hh"
#include "Handler_types.hh"

/*! \brief
  A class for pending watchdog events with embedded links.

  Each pending watchdog event is characterized by a threshold value,
  an associated handler that will be invoked upon event
  expiration, and a Boolean flag that indicates whether the event has already
  expired or not.
*/
/*!
  @satisfies PPL-SPEC-000801 Owns a threshold and borrows the notification bindings of one event.
*/
template <typename Threshold>
class Parma_Polyhedra_Library::Implementation::Watchdog::Pending_Element
  : public Doubly_Linked_Object {
public:
  /*! \brief
    Constructs an element with the given attributes.

    @satisfies PPL-SPEC-000802 Copies the threshold and binds external handler and flag objects.

    \param deadline
    The time limit associated with the operation.
    \param handler
    The callback invoked when the limit is reached.
    \param expired_flag
    The flag recording whether the associated limit has expired.
  */
  Pending_Element(const Threshold& deadline,
                  const Handler& handler,
                  bool& expired_flag);

  /*! \brief
    Replaces the owned threshold and borrowed notification bindings.

    Preserve the current link position; do not invoke handlers, reset flags
    or allocate an event node. The threshold may alias the existing value.
    Reassigning an active element requires restoring queue order before
    ordinary queue operations.

    @satisfies PPL-SPEC-000803

    \param deadline
    The time limit associated with the operation.
    \param handler
    The callback invoked when the limit is reached.
    \param expired_flag
    The flag recording whether the associated limit has expired.
  */
  void assign(const Threshold& deadline,
              const Handler& handler,
              bool& expired_flag);

  /*! \brief
    Returns the deadline of the event.

    @satisfies PPL-SPEC-000804 Borrows the node-owned threshold value.

    \return
    The deadline of the event.
  */
  const Threshold& deadline() const &;

  //! Prevent borrowing from a temporary object.
  /* @satisfies PPL-SPEC-000804 */
  const Threshold& deadline() const && = delete;

  /*! \brief
    Returns the handler associated to the event.

    @satisfies PPL-SPEC-000804 Borrows the selected external action object.

    \return
    The handler associated to the event.
  */
  const Handler& handler() const;

  /*! \brief
    Returns a reference to the "event-expired" flag.

    @satisfies PPL-SPEC-000804 Borrows the mutable external expired flag.

    \return
    A reference to the "event-expired" flag.
  */
  bool& expired_flag() const;

  /*! \brief
    Checks if all the invariants are satisfied.

    @satisfies PPL-SPEC-000805 Supplies the admitted event-attribute hook without accessing external bindings.

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

private:
  //! The deadline of the event.
  Threshold d;

  //! A pointer to the handler associated to the event.
  const Handler* p_h;

  //! A pointer to a flag saying whether the event has already expired or not.
  bool* p_f;
};

#include "Pending_Element_inlines.hh"

#endif // !defined(PPL_PENDING_ELEMENT_DEFS_HH)
