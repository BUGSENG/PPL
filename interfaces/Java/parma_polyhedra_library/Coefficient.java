/* Coefficient Java class declaration and implementation.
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

import java.math.BigInteger;

//! A PPL coefficient.
/*! @satisfies PPL-SPEC-001688 Stores full integral values.
  \ingroup PPL_Java_interface
  Objects of type Coefficient are used to implement the integral valued
  coefficients occurring in linear expressions, constraints, generators
  and so on.
*/
public class Coefficient {

    //! Holds the value of \p this.
    private BigInteger value;

    //! Builds a coefficient valued \p i.
    /*!
      \param i
      The index of the selected element or space dimension.
    */
    public Coefficient(int i) {
        value = BigInteger.valueOf(i);
    }

    //! Builds a coefficient valued \p l.
    /*!
      \param l
      The source integer or linear expression to copy.
    */
    public Coefficient(long l) {
        value = BigInteger.valueOf(l);
    }

    //! Builds a coefficient valued \p bi.
    /*!
      \param bi
      The arbitrary-precision integer value to copy.
    */
    public Coefficient(BigInteger bi) {
        value = bi;
    }

    //! Builds a coefficient from the decimal representation in \p s.
    /*!
      \exception java.lang.NumberFormatException
      Thrown if \p s does not contain a valid decimal representation.

      \param s
      The textual integer value to parse.
    */
    public Coefficient(String s) {
        value = new BigInteger(s);
    }

    //! Builds a copy of \p c.
    /*!
      \param c
      The source coefficient used to construct the object.
    */
    public Coefficient(Coefficient c) {
        value = c.value;
    }

    //! Returns a String representation of \p this.
    /*!
      \return
      A String representation of \p this.
    */
    public String toString() {
        return value.toString();
    }

    //! Returns the value held by \p this.
    /*!
      \return
      The value held by \p this.
    */
    public BigInteger getBigInteger() {
        return value;
    }

    //! Returns the number of bits of PPL coefficients; 0 if unbounded.
    /*!
      \return
      The number of bits of PPL coefficients; 0 if unbounded.
    */
    public static native int bits();

    private static native void initIDs();
    static {
        initIDs();
    }
}
