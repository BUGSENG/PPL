/* Inline functions operating on enum Rounding_Dir values.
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

#ifndef PPL_ROUNDING_DIR_INLINES_HH
#define PPL_ROUNDING_DIR_INLINES_HH 1

#include "assertions.hh"

namespace Parma_Polyhedra_Library {

/*! \ingroup PPL_CXX_interface

  \param x
  The rounding direction operand.
  \param y
  The rounding direction operand.
  \return
  The intersection of the operand flags.
*/
constexpr Rounding_Dir
operator&(Rounding_Dir x, Rounding_Dir y) {
  const unsigned res = static_cast<unsigned>(x) & static_cast<unsigned>(y);
  return static_cast<Rounding_Dir>(res);
}

/*! \ingroup PPL_CXX_interface

  \param x
  The rounding direction operand.
  \param y
  The rounding direction operand.
  \return
  The union of the operand flags.
*/
constexpr Rounding_Dir
operator|(Rounding_Dir x, Rounding_Dir y) {
  const unsigned res = static_cast<unsigned>(x) | static_cast<unsigned>(y);
  return static_cast<Rounding_Dir>(res);
}

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  The direction bits of the rounding request, without its checking flags.
*/
constexpr Rounding_Dir
round_dir(Rounding_Dir dir) {
  return dir & ROUND_DIR_MASK;
}

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  \c true if the requested direction is downward; \c false otherwise.
*/
constexpr bool
round_down(Rounding_Dir dir) {
  return round_dir(dir) == ROUND_DOWN;
}

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  \c true if the requested direction is upward; \c false otherwise.
*/
constexpr bool
round_up(Rounding_Dir dir) {
  return round_dir(dir) == ROUND_UP;
}

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  \c true if rounding is ignored; \c false otherwise.
*/
constexpr bool
round_ignore(Rounding_Dir dir) {
  return round_dir(dir) == ROUND_IGNORE;
}

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  \c true if the result is already exact; \c false otherwise.
*/
constexpr bool
round_not_needed(Rounding_Dir dir) {
  return round_dir(dir) == ROUND_NOT_NEEDED;
}

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  \c true if rounding is ignored or unnecessary; \c false otherwise.
*/
constexpr bool
round_not_requested(Rounding_Dir dir) {
  return (round_dir(dir) == ROUND_IGNORE) || (round_dir(dir) == ROUND_NOT_NEEDED);
}

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  \c true if the direction agrees with the native upward-rounding
  convention; \c false otherwise.
*/
constexpr bool
round_direct(Rounding_Dir dir) {
  return round_dir(dir) == ROUND_DIRECT;
}

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  \c true if the direction requires the inverse of native upward rounding;
  \c false otherwise.
*/
constexpr bool
round_inverse(Rounding_Dir dir) {
  return round_dir(dir) == ROUND_INVERSE;
}

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  \c true if strict-relation checking is requested; \c false otherwise.
*/
constexpr bool
round_strict_relation(Rounding_Dir dir) {
  return (dir & ROUND_STRICT_RELATION) == ROUND_STRICT_RELATION;
}

#if PPL_CAN_CONTROL_FPU

/*! \ingroup PPL_CXX_interface */
constexpr fpu_rounding_direction_type
round_fpu_dir(Rounding_Dir dir) {
  switch (round_dir(dir)) {
  case ROUND_UP:
    return static_cast<fpu_rounding_direction_type>(PPL_FPU_UPWARD);
  case ROUND_DOWN:
    return static_cast<fpu_rounding_direction_type>(PPL_FPU_DOWNWARD);
  case ROUND_IGNORE: // Fall through.
  default:
    PPL_UNREACHABLE;
  }
}

#undef PPL_FPU_DOWNWARD
#undef PPL_FPU_TONEAREST
#undef PPL_FPU_TOWARDZERO
#undef PPL_FPU_UPWARD

#endif

/*! \ingroup PPL_CXX_interface

  \param dir
  The rounding direction and associated checking flags.
  \return
  The rounding request with its upward and downward directions exchanged.
*/
constexpr Rounding_Dir
inverse(Rounding_Dir dir) {
  switch (round_dir(dir)) {
  case ROUND_UP:
    return ROUND_DOWN | (dir & ROUND_STRICT_RELATION);
  case ROUND_DOWN:
    return ROUND_UP | (dir & ROUND_STRICT_RELATION);
  case ROUND_IGNORE:
    return dir;
  default:
    PPL_UNREACHABLE;
  }
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_ROUNDING_DIR_INLINES_HH)
