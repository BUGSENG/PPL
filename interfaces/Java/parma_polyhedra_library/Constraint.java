/* Constraint Java class declaration and implementation.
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

//! A linear equality or inequality.
/*! \ingroup PPL_Java_interface
  An object of the class Constraint is either:
  - a linear equality;
  - a non-strict linear inequality;
  - a strict linear inequality.
*/
public class Constraint {

    //! The value of the left hand side of \p this.
    private Linear_Expression lhs;

    //! The value of the right hand side of \p this.
    private Linear_Expression rhs;

    //! The relation symbol of \p this.
    private Relation_Symbol kind;

    /*! \brief
      Builds a constraint from two linear expressions with a specified
      relation symbol.

      \param le1
      The left-hand linear expression.
      \param rel_sym
      The relation symbol comparing the two expressions.
      \param le2
      The right-hand linear expression.
    */
    public Constraint(Linear_Expression le1, Relation_Symbol rel_sym,
                      Linear_Expression le2) {
        if (rel_sym == Relation_Symbol.NOT_EQUAL)
            throw new Invalid_Argument_Exception("Invalid relation symbol");
        lhs = le1.clone();
        rhs = le2.clone();
        kind = rel_sym;
    }

    //! Returns the left hand side of \p this.
    /*!
      \return
      The left hand side of \p this.
    */
    public Linear_Expression left_hand_side() {
        return lhs;
    }

    //! Returns the right hand side of \p this.
    /*!
      \return
      The right hand side of \p this.
    */
    public Linear_Expression right_hand_side() {
        return rhs;
    }

    //! Returns the relation symbol of \p this.
    /*!
      \return
      The relation symbol of \p this.
    */
    public Relation_Symbol kind() {
        return kind;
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
