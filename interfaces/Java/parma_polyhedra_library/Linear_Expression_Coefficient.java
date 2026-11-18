/* Linear_Expression_Coefficient class definition and implementation.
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

//! A linear expression built from a coefficient.
/*! \ingroup PPL_Java_interface */
public class Linear_Expression_Coefficient
    extends Linear_Expression {

    //! The coefficient representing the linear expression.
    protected Coefficient coeff;

    //! Builds the object corresponding to a copy of the coefficient \p c.
    /*!
      \param c
      The source coefficient used to construct the object.
    */
    public Linear_Expression_Coefficient(Coefficient c) {
        coeff = new Coefficient(c);
    }

    //! Returns coefficient representing the linear expression.
    /*!
      \return
      Coefficient representing the linear expression.
    */
    public Coefficient argument() {
        return coeff;
    }

    //! Builds a copy of this.
    /*!
      \return
      A newly allocated copy of this node and its owned subtree; ownership
      passes to the caller.
    */
    public Linear_Expression_Coefficient clone() {
        return new Linear_Expression_Coefficient(coeff);
    }

    private static native void initIDs();
    static {
        initIDs();
    }
}

