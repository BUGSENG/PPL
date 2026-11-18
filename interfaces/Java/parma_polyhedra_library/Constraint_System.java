/* Constraint_System Java class declaration and implementation.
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

//! A system of constraints.
/*! \ingroup PPL_Java_interface
    An object of the class Constraint_System is a system of constraints,
    i.e., a multiset of objects of the class Constraint.
*/
public class Constraint_System extends java.util.ArrayList<Constraint> {

    //! Default constructor: builds an empty system of constraints.
    public Constraint_System() {
    }

    //! Returns an ascii formatted internal representation of \p this.
    /*!
      \return
      An ascii formatted internal representation of \p this.
    */
    public native String ascii_dump();

    //! Returns a string representation of \p this.
    /*!
      \return
      A string representation of \p this.
    */
    public native String toString();

    private static native void initIDs();
    static {
        initIDs();
    }
}
