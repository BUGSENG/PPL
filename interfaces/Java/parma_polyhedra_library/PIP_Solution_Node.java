/* PIP_Solution_Node Java class declaration and implementation.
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

//! A leaf node of the PIP solution tree.
public class PIP_Solution_Node extends PIP_Tree_Node {

    /*! \brief
      Returns the parametric expression of the values of variable
      \p var in solution node \p this.

      The returned parametric expression will only refer to
      (problem or artificial) parameters.

      \param var
      The variable being queried.

      \return
      The parametric expression of the values of variable \p var in solution
      node \p this.
    */
    public native Linear_Expression parametric_values(Variable var);
}
