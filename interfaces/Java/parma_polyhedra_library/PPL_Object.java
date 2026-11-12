/* PPL_Object Java class declaration and implementation.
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

package parma_polyhedra_library;

/*!
  \brief Common base class for wrappers of native PPL objects.
  @satisfies PPL-SPEC-001691 Stores owned/borrowed wrapper and generation state.

  \ingroup PPL_Java_interface
  Concrete interface classes provide the operations and resource-release methods.
*/
public class PPL_Object {

    //! Stores the value of the C++ pointer.
    long ptr;

    // Powerset views retain the container directly, not their parent cursor.
    private PPL_Object view_owner;
    private Object view_generation;
    private Object generation;
    private boolean view_container;

    final void enable_view_container() { view_container = true; }
    private void renew_generation() { generation = new Object(); }


    //! Builds an object that points to `null'.
    protected PPL_Object() {
        ptr = 0;
    }

    private static native void initIDs();
    static {
        initIDs();
    }
}
