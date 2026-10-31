/* Temp_* classes implementation: non-inline template members.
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

#ifndef PPL_TEMP_TEMPLATES_HH
#define PPL_TEMP_TEMPLATES_HH 1

namespace Parma_Polyhedra_Library {

/*! @satisfies PPL-SPEC-000902 Destroys every returned item retained by this pool. */
template <typename T>
Temp_Item<T>::Free_List::~Free_List() {
  while (head_ptr != nullptr) {
    Temp_Item* const p = head_ptr;
    head_ptr = head_ptr->next;
    delete p;
  }
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_TEMP_TEMPLATES_HH)
