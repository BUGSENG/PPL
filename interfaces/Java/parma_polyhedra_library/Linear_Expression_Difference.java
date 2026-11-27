/* Linear_Expression_Difference class definition and implementation.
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

//! The difference of two linear expressions.
/*! \ingroup PPL_Java_interface */
public class Linear_Expression_Difference
    extends Linear_Expression {

    //! The value of the left hand side of \p this.
    protected Linear_Expression lhs;

    //! The value of the right hand side of \p this.
    protected Linear_Expression rhs;

    /*! \brief
      Builds an object that represents the difference of the copy \p x and
      \p y.

      \param x
      The source value used to initialize this object.
      \param y
      The source value used to initialize this object.
    */
    public Linear_Expression_Difference(Linear_Expression x,
                                        Linear_Expression y) {
        lhs = copy_subtree(x);
        rhs = copy_subtree(y);
    }

    //! Returns the left hand side of \p this.
    /*!
      \return
      The left hand side of \p this.
    */
    public Linear_Expression left_hand_side() {
        return lhs;
    }

    //! Returns the left hand side of \p this.
    /*!
      \return
      The left hand side of \p this.
    */
    public Linear_Expression right_hand_side() {
        return rhs;
    }

    //! Builds a copy of this.
    /*!
      \return
      A newly allocated copy of this node and its owned subtree; ownership
      passes to the caller.
    */
    public Linear_Expression_Difference clone() {
        return new Linear_Expression_Difference(lhs, rhs);
    }

    private static native void initIDs();
    static {
        initIDs();
    }
}
