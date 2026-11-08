/* The assign_or_swap() utility functions.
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

#ifndef PPL_ASSIGN_OR_SWAP_HH
#define PPL_ASSIGN_OR_SWAP_HH 1

#include "Has_Assign_Or_Swap.hh"
#include "Slow_Copy.hh"
#include <type_traits>

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief Delegates value transfer to the detected member assign_or_swap().

  Invoke to.assign_or_swap(from) once. The member determines source mutation,
  admitted aliases and exception guarantees; no unconditional preservation of
  from is implied. The other overloads use ordinary assignment for cheap-copy
  types and an unqualified swap for slow-copy types without this member.

  \ingroup PPL_CXX_interface
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
    @satisfies PPL-SPEC-001633
*/
template <typename T>
inline std::enable_if_t<Has_Assign_Or_Swap<T>::value, void>
assign_or_swap(T& to, T& from) {
  to.assign_or_swap(from);
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface
  If there is no assign_or_swap() method but copies are not slow, copy.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
    @satisfies PPL-SPEC-001633
*/
template <typename T>
inline std::enable_if_t<!Has_Assign_Or_Swap<T>::value && !Slow_Copy<T>::value,
                        void>
assign_or_swap(T& to, const T& from) {
  to = from;
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface
  If there is no assign_or_swap() and copies are slow, delegate to swap().
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T>
inline std::enable_if_t<!Has_Assign_Or_Swap<T>::value && Slow_Copy<T>::value,
                        void>
assign_or_swap(T& to, T& from) {
  using std::swap;
  swap(to, from);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_ASSIGN_OR_SWAP_HH)
