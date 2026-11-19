/* Poly_Gen_Relation Java class declaration and implementation.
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

//! The relation between a polyhedron and a generator
/*! \ingroup PPL_Java_interface
  This class implements conjunctions of assertions on the relation
  between a polyhedron and a generator.
*/
public class Poly_Gen_Relation {

    public static final int NOTHING = 0;
    public static final int SUBSUMES = 1;

    //! Holds the value of the possible relations.
    private int mask_value;

    //! Constructs from a integer value.
    /*!
      \param val
      The bit mask encoding the relation.
    */
    public Poly_Gen_Relation(int val) {
        mask_value = val;
    }

    //! The assertion that says nothing.
    /*!
      \return
      The relation containing no established properties.
    */
    public static Poly_Gen_Relation nothing() {
        return new Poly_Gen_Relation(Poly_Gen_Relation.NOTHING);
    }

    //! Adding the generator would not change the polyhedron.
    /*!
      \return
      The relation flag asserting that adding the generator preserves the
      represented set.
    */
    public static Poly_Gen_Relation subsumes() {
        return new  Poly_Gen_Relation(Poly_Gen_Relation.SUBSUMES);
    }

    //! True if and only if \p this implies \p y.
    /*!
      \param y
      The other input value.
      \return
      \c true if this relation implies the supplied relation; \c false
      otherwise.
    */
    public boolean implies(Poly_Gen_Relation y) {
        return (this.mask_value & y.mask_value) ==  y.mask_value;
    }

    private static native void initIDs();
    static {
        initIDs();
    }
}
