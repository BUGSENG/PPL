/* Doubly_Linked_Object class implementation: inline functions.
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

#ifndef PPL_DOUBLY_LINKED_OBJECT_INLINES_HH
#define PPL_DOUBLY_LINKED_OBJECT_INLINES_HH 1

namespace Parma_Polyhedra_Library {

namespace Implementation {

inline
Doubly_Linked_Object::Doubly_Linked_Object() {
}

inline
Doubly_Linked_Object::Doubly_Linked_Object(Doubly_Linked_Object* const f,
                                           Doubly_Linked_Object* const b)
  : next(f),
    prev(b) {
}

inline void
Doubly_Linked_Object::insert_before(Doubly_Linked_Object& y) {
  y.next = this;
  y.prev = prev;
  prev->next = &y;
  prev = &y;
}

inline void
Doubly_Linked_Object::insert_after(Doubly_Linked_Object& y) {
  y.next = next;
  y.prev = this;
  next->prev = &y;
  next = &y;
}

/*! \brief Returns the former successor and leaves this node self-linked,
    independently destructible and eligible for reinsertion.
    @satisfies PPL-SPEC-000645
    @satisfies PPL-SPEC-000648
*/
inline Doubly_Linked_Object*
Doubly_Linked_Object::erase() {
  Doubly_Linked_Object* const following = next;
  next->prev = prev;
  prev->next = next;
  next = this;
  prev = this;
  return following;
}

inline
Doubly_Linked_Object::~Doubly_Linked_Object() {
  (void) erase();
}

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_DOUBLY_LINKED_OBJECT_INLINES_HH)
