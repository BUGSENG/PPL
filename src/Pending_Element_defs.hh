/* Pending_Element class declaration.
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

#ifndef PPL_PENDING_ELEMENT_DEFS_HH
#define PPL_PENDING_ELEMENT_DEFS_HH 1

#include "Pending_Element_types.hh"
#include "Doubly_Linked_Object_defs.hh"
#include "Handler_types.hh"

//! A class for pending watchdog events with embedded links.
/*!
  Each pending watchdog event is characterized by a threshold value,
  an associated handler that will be invoked upon event
  expiration, and a Boolean flag that indicates whether the event has already
  expired or not.
*/
/*! @satisfies PPL-SPEC-000801 Owns a threshold and borrows the notification bindings of one event.
*/
template <typename Threshold>
class Parma_Polyhedra_Library::Implementation::Watchdog::Pending_Element
  : public Doubly_Linked_Object {
public:
  //! Constructs an element with the given attributes.
  /*! @satisfies PPL-SPEC-000802 Copies the threshold and binds external handler and flag objects.
  */
  Pending_Element(const Threshold& deadline,
                  const Handler& handler,
                  bool& expired_flag);

  //! Modifies \p *this so that it has the given attributes.
  /*! @satisfies PPL-SPEC-000803 Rebinds event attributes without altering the embedded link position.
  */
  void assign(const Threshold& deadline,
              const Handler& handler,
              bool& expired_flag);

  //! Returns the deadline of the event.
  /*! @satisfies PPL-SPEC-000804 Borrows the node-owned threshold value.
  */
  const Threshold& deadline() const &;

  //! Prevent borrowing from a temporary object.
  const Threshold& deadline() const && = delete;

  //! Returns the handler associated to the event.
  /*! @satisfies PPL-SPEC-000804 Borrows the selected external action object.
  */
  const Handler& handler() const;

  //! Returns a reference to the "event-expired" flag.
  /*! @satisfies PPL-SPEC-000804 Borrows the mutable external expired flag.
  */
  bool& expired_flag() const;

  //! Checks if all the invariants are satisfied.
  /*! @satisfies PPL-SPEC-000805 Supplies the admitted event-attribute hook without accessing external bindings.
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
