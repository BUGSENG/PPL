/* Partial_Function Java interface declaration.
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

//! An incrementally built injective partial function on space dimension indices.
/*! \ingroup PPL_Java_interface
  This class is used in order to specify how space dimensions should
  be mapped by methods named \c map_space_dimensions.
  When passed to such a method, its source indices must be existing
  dimensions and its target indices must form a contiguous range starting
  at zero. Undefined source dimensions are removed.
  Explicit release and finalization clear the native handle and are idempotent.
  Subsequent native operations raise Invalid_Argument_Exception.
*/
public class Partial_Function extends PPL_Object {

    /*! \brief
      Builds the empty map.
    */
    public Partial_Function() {
        build_cpp_object();
    }

    /*! \brief
      Inserts mapping from \p i to \p j.

      \pre
      Both indices must be nonnegative valid space dimension indices.
      The index \p i must not already occur as a source, and \p j must
      not already occur as a target, even in an identical binding.

      Duplicate indices are diagnosed by assertions in debug builds.
      Negative or unrepresentable indices raise Invalid_Argument_Exception.
      Violating the remaining preconditions has undefined behavior.

      \param i
      The index of the selected element or space dimension.
      \param j
      The index of the selected element or space dimension.
    */
    public native void insert(long i, long j);

    /*! \brief
      Returns \c true if and only if the partial function has
      an empty codomain (i.e., it is always undefined).

      This method will always be called before the other methods
      of the interface. Moreover, if \c true is returned, then
      none of the other interface methods will be called.

      \return
      \c true if and only if the partial function has an empty codomain
      (i.e., it is always undefined).
    */
    public native boolean has_empty_codomain();

    /*! \brief
      Returns the maximum value that belongs to the codomain
      of the partial function.

      \return
      The greatest value in the nonempty codomain.
    */
    public native long max_in_codomain();

    /*! \brief
      If the partial function is defined on index \p i, returns its value.

      The function returns a negative value if the partial function
      is not defined on domain value \p i.
      Negative or unrepresentable indices raise Invalid_Argument_Exception.

      \param i
      The index of the selected element or space dimension.
      \return
      The mapped index, or a negative value when the partial function is
      undefined at the supplied index.
    */
    public native long maps(long i);

    /*! \brief
      Releases all resources managed by \p this,
      also resetting it to a null reference.
    */
    public native void free();

    //! Releases all resources managed by \p this.
    protected native void finalize();

    //! Builds the underlying C++ object.
    private native void build_cpp_object();
}
