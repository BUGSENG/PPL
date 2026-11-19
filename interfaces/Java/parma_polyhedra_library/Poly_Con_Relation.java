/* Poly_Con_Relation Java class declaration and implementation.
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

//! The relation between a polyhedron and a constraint.
/*! \ingroup PPL_Java_interface
  This class implements conjunctions of assertions on the relation
  between a polyhedron and a constraint.
*/
public class Poly_Con_Relation {

    public static final int NOTHING = 0;
    public static final int IS_DISJOINT = 1;
    public static final int STRICTLY_INTERSECTS = 2;
    public static final int IS_INCLUDED = 4;
    public static final int SATURATES = 8;

    //! Holds the value of the possible relations.
    private int mask_value;

    //! Constructs from a integer value.
    /*!
      \param val
      The bit mask encoding the relation.
    */
    public Poly_Con_Relation(int val) {
        mask_value = val;
    }

    //! The assertion that says nothing.
    /*!
      \return
      The relation containing no established properties.
    */
    public static Poly_Con_Relation nothing() {
        return new Poly_Con_Relation(Poly_Con_Relation.NOTHING);
    }

    /*! \brief
      The polyhedron and the set of points satisfying
      the constraint are disjoint.

      \return
      The relation flag asserting disjointness from the constraint's
      satisfying set.
    */
    public static Poly_Con_Relation is_disjoint() {
        return new  Poly_Con_Relation(Poly_Con_Relation.IS_DISJOINT);
    }

    /*! \brief
      The polyhedron intersects the set of points satisfying
      the constraint, but it is not included in it.

      \return
      The relation flag asserting intersection without inclusion.
    */
    public static Poly_Con_Relation strictly_intersects() {
        return new Poly_Con_Relation(Poly_Con_Relation.STRICTLY_INTERSECTS);
    }

    /*! \brief
      The polyhedron is included in the set of points satisfying
      the constraint.

      \return
      The relation flag asserting inclusion in the constraint's satisfying
      set.
    */
    public static Poly_Con_Relation is_included() {
        return new Poly_Con_Relation(Poly_Con_Relation.IS_INCLUDED);
    }

    /*! \brief
      The polyhedron is included in the set of points saturating
      the constraint.

      \return
      The relation flag asserting that the constraint is saturated.
    */
    public static Poly_Con_Relation saturates() {
        return new Poly_Con_Relation(Poly_Con_Relation.SATURATES);
    }

    //! True if and only if \p this implies \p y.
    /*!
      \param y
      The other input value.
      \return
      \c true if this relation implies the supplied relation; \c false
      otherwise.
    */
    public boolean implies(Poly_Con_Relation y) {
        return (this.mask_value & y.mask_value) ==  y.mask_value;
    }

    private static native void initIDs();
    static {
        initIDs();
    }
}
