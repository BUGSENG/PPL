/* PIP_Tree_Node Java class declaration and implementation.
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

//! A node of the PIP solution tree.
/*!
  This is the base class for the nodes of the binary trees representing
  the solutions of PIP problems. From this one, two classes are derived:
    - PIP_Decision_Node, for the internal nodes of the tree;
    - PIP_Solution_Node, for the leaves of the tree.

  Each returned handle retains its owning PIP_Problem. Child handles and the
  additional wrappers returned by as_solution() and as_decision() independently
  retain the same owner and validity token; they do not retain parent wrappers.
  They never delete native tree nodes. Updating or explicitly freeing the
  problem invalidates every existing handle, and all subsequent tree operations
  throw Invalid_Argument_Exception before accessing native storage.
  An unbound, explicitly constructed wrapper is not a usable tree handle.
  On an infeasible solution handle, as_solution() and as_decision() return null;
  other operations throw Invalid_Argument_Exception.
*/
public class PIP_Tree_Node extends PPL_Object {

    private PIP_Problem owner;
    private Object owner_token;

    private static native void initIDs();
    static {
        initIDs();
    }


    /*! \brief
      Returns the solution node if \p this is a solution node,
      and null otherwise.

      \return
      The solution node if \p this is a solution node, and null otherwise.
    */
    public native PIP_Solution_Node as_solution();

    /*! \brief
      Returns the decision node if \p this is a decision node,
      and null otherwise.

      \return
      The decision node if \p this is a decision node, and null otherwise.
    */
    public native PIP_Decision_Node as_decision();

    /*! \brief
      Returns true if the pip tree is well formed, i.e., if it
      satisfies all its implementation invariants; returns false and perhaps
      makes some noise if broken.  Useful for debugging purposes.

      \return
      True if the pip tree is well formed, i.e., if it satisfies all its
      implementation invariants; returns false and perhaps makes some noise
      if broken. Useful for debugging purposes.
    */
    public native boolean OK();

    /*! \brief
       Returns the number of artificial parameters in the PIP_Tree_Node.

      \return
      The number of artificial parameters in the PIP_Tree_Node.
    */
    public native long number_of_artificials();

    /*! \brief
       Returns the sequence of (Java) artificial parameters
       in the PIP_Tree_Node.

      \return
      The sequence of (Java) artificial parameters in the PIP_Tree_Node.
    */
    public native Artificial_Parameter_Sequence artificials();

    /*! \brief
       Returns the system of parameter constraints controlling the
       PIP_Tree_Node.

       The indices in the constraints are the same as the original
       variables and parameters. Coefficients in indices corresponding
       to variables always are zero.

      \return
      The system of parameter constraints controlling the PIP_Tree_Node.
    */
    public native Constraint_System constraints();

    //! Returns a string representation of \p this.
    /*!
      \return
      A string representation of \p this.
    */
    public native String toString();

}
