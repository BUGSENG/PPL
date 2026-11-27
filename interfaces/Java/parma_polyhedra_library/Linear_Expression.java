/* Linear_Expression Java declaration and implementation.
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

import java.util.ArrayDeque;

//! A linear expression.
/*! \ingroup PPL_Java_interface
  An object of the class Linear_Expression represents a linear expression
  that can be built from a Linear_Expression_Variable,
  Linear_Expression_Coefficient, Linear_Expression_Sum,
  Linear_Expression_Difference, Linear_Expression_Times and
  Linear_Expression_Unary_Minus. Built-in operators copy their operands
  and visit built-in subtrees without recursive calls.
*/
public abstract class Linear_Expression implements Cloneable {

    private Linear_Expression shallow_copy() {
        try {
            return (Linear_Expression) super.clone();
        }
        catch (CloneNotSupportedException e) {
            // Every Linear_Expression is Cloneable.
            throw new AssertionError(e);
        }
    }

    static Linear_Expression copy_subtree(Linear_Expression source) {
        if (source instanceof Linear_Expression_Coefficient
            || source instanceof Linear_Expression_Variable) {
            return source.clone();
        }
        ArrayDeque<Runnable> pending = new ArrayDeque<>();
        Linear_Expression copy = copy_node(source, pending);
        while (!pending.isEmpty()) {
            pending.pop().run();
        }
        return copy;
    }

    private static Linear_Expression copy_node(Linear_Expression source,
                                               ArrayDeque<Runnable> pending) {
        // Use the virtual clone for user subclasses and leaf nodes.
        Class<?> type = source.getClass();
        if (type == Linear_Expression_Sum.class) {
            Linear_Expression_Sum copy
                = (Linear_Expression_Sum) source.shallow_copy();
            // The stack visits the left operand first, as the constructor did.
            pending.push(() -> copy.rhs = copy_node(copy.rhs, pending));
            pending.push(() -> copy.lhs = copy_node(copy.lhs, pending));
            return copy;
        }
        if (type == Linear_Expression_Difference.class) {
            Linear_Expression_Difference copy
                = (Linear_Expression_Difference) source.shallow_copy();
            pending.push(() -> copy.rhs = copy_node(copy.rhs, pending));
            pending.push(() -> copy.lhs = copy_node(copy.lhs, pending));
            return copy;
        }
        if (type == Linear_Expression_Times.class) {
            Linear_Expression_Times copy
                = (Linear_Expression_Times) source.shallow_copy();
            copy.coeff = new Coefficient(copy.coeff);
            pending.push(() -> copy.lin_expr = copy_node(copy.lin_expr, pending));
            return copy;
        }
        if (type == Linear_Expression_Unary_Minus.class) {
            Linear_Expression_Unary_Minus copy
                = (Linear_Expression_Unary_Minus) source.shallow_copy();
            pending.push(() -> copy.arg = copy_node(copy.arg, pending));
            return copy;
        }
        return source.clone();
    }

    //! Returns the sum of \p this and \p y.
    /*!
      \param y
      The linear expression operand.
      \return
      The sum of \p this and \p y.
    */
    public Linear_Expression sum(Linear_Expression y) {
        return new Linear_Expression_Sum(this, y);
    }

    //! Returns the difference of \p this and \p y.
    /*!
      \param y
      The linear expression operand.
      \return
      The difference of \p this and \p y.
    */
    public Linear_Expression subtract(Linear_Expression y) {
        return new Linear_Expression_Difference(this, y);
    }

    //! Returns the product of \p this times \p c.
    /*!
      \param c
      The coefficient operand.
      \return
      The product of \p this times \p c.
    */
    public Linear_Expression times(Coefficient c) {
        return new Linear_Expression_Times(this, c);
    }

    //! Returns the negation of \p this.
    /*!
      \return
      The negation of \p this.
    */
    public Linear_Expression unary_minus() {
        return new Linear_Expression_Unary_Minus(this);
    }

    //! Returns a copy of the linear expression.
    /*!
      \return
      A copy of the linear expression.
    */
    public abstract Linear_Expression clone();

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

    //! Returns <CODE>true</CODE> if and only if \p this is \f$0\f$.
    /*!
      \return
      <CODE>true</CODE> if and only if \p this is \f$0\f$.
    */
    public native boolean is_zero();

    /*! \brief Returns <CODE>true</CODE> if and only if all the homogeneous
        terms of \p this are \f$0\f$.

      \return
      <CODE>true</CODE> if and only if all the homogeneous terms of \p this
      are \f$0\f$.
    */
    public native boolean all_homogeneous_terms_are_zero();

    private static native void initIDs();
    static {
        initIDs();
    }
}
