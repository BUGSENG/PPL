/* Linear_Expression_Unary_Minus class definition and implementation.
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

//! The negation of a linear expression.
/*! \ingroup PPL_Java_interface */
public class Linear_Expression_Unary_Minus
    extends Linear_Expression {

    //! The value that \p this negates.
    protected Linear_Expression arg;

    //! Builds an object that represents the negation of the copy \p x.
    /*!
      \param x
      The source value used to initialize this object.
    */
    public Linear_Expression_Unary_Minus(Linear_Expression x) {
        arg = copy_subtree(x);
    }

    //! Returns the value that \p this negates.
    /*!
      \return
      The value that \p this negates.
    */
    public Linear_Expression argument() {
        return arg;
    }

    //! Builds a copy of this.
    /*!
      \return
      A newly allocated copy of this node and its owned subtree; ownership
      passes to the caller.
    */
    public Linear_Expression_Unary_Minus clone() {
        return new Linear_Expression_Unary_Minus(arg);
    }

    private static native void initIDs();
    static {
        initIDs();
    }
}

