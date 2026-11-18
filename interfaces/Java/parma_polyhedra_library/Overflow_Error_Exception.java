/* Overflow_Error_Exception Java class declaration and implementation.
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

//! Exceptions due to overflow errors.
/*! \ingroup PPL_Java_interface
  These exceptions can be obtained when the library has been configured
  to use integer coefficients having bounded size.
*/
public class Overflow_Error_Exception extends RuntimeException {
    //! Constructor.
    /*!
      \param s
      The diagnostic message.
    */
    public Overflow_Error_Exception(String s) {
        super(s);
    }
}
