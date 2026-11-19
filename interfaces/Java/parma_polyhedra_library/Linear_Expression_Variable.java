/* Linear_Expression_Variable class definition and implementation.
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

//! A linear expression built from a variable.
/*! \ingroup PPL_Java_interface */
public class Linear_Expression_Variable
extends Linear_Expression {

    protected Variable arg;

    //! Builds the object associated to the copy of \p v.
    /*!
      \param v
      The value to inspect or modify.
    */
    public Linear_Expression_Variable(Variable v) {
        arg = new Variable(v.id());
    }

    //! Returns the variable representing the linear expression.
    /*!
      \return
      The variable representing the linear expression.
    */
    public Variable argument() {
        return arg;
    }

    //! Builds a copy of this.
    /*!
      \return
      A newly allocated copy of this node and its owned subtree; ownership
      passes to the caller.
    */
    public Linear_Expression_Variable clone() {
        return new Linear_Expression_Variable(arg);
    }

    private long var_id() {
        return arg.id();
    }

    private static native void initIDs();
    static {
        initIDs();
    }
}

