/* Has_Assign_Or_Swap classes declarations.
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

#ifndef PPL_HAS_ASSIGN_OR_SWAP_HH
#define PPL_HAS_ASSIGN_OR_SWAP_HH 1

#include <type_traits>

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface
  The assign_or_swap() method is not present by default.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-001633 */
template <typename T, typename Enable = void>
struct Has_Assign_Or_Swap : public std::false_type {};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface
  Detects an assign_or_swap() method with the required signature.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-001633 */
template <typename T>
  requires requires {
    typename std::integral_constant<void (T::*)(T&), &T::assign_or_swap>;
  }
struct Has_Assign_Or_Swap<T> : public std::true_type {};

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_HAS_ASSIGN_OR_SWAP_HH)
