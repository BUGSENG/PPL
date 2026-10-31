/* Artificial_Parameter_Sequence Java class declaration and implementation.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

package parma_polyhedra_library;

//! A sequence of artificial parameters.
/*! \ingroup PPL_Java_interface
    An object of the class Artificial_Parameter_Sequence is a
    sequence of artificial parameters.
*/
public class Artificial_Parameter_Sequence
  extends java.util.ArrayList<Artificial_Parameter> {

    //! Default constructor: builds an empty sequence of artificial parameters.
    public Artificial_Parameter_Sequence() {
    }

    private static native void initIDs();
    static {
        initIDs();
    }
}
