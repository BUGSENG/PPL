/* C99 Floating point unit related functions.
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

#ifndef PPL_FPU_C99_INLINES_HH
#define PPL_FPU_C99_INLINES_HH 1

#ifdef PPL_HAVE_FENV_H
#include <fenv.h>
#include <stdexcept>

#ifdef FE_TONEAREST
#define PPL_FPU_TONEAREST FE_TONEAREST
#endif
#ifdef FE_UPWARD
#define PPL_FPU_UPWARD FE_UPWARD
#endif
#ifdef FE_DOWNWARD
#define PPL_FPU_DOWNWARD FE_DOWNWARD
#endif
#ifdef FE_TOWARDZERO
#define PPL_FPU_TOWARDZERO FE_TOWARDZERO
#endif

namespace Parma_Polyhedra_Library {

/*!
    @satisfies PPL-SPEC-001638
*/
inline void
fpu_initialize_control_functions() {
  const int old = fegetround();
  if ((fesetround(PPL_FPU_DOWNWARD) != 0)
      || (fesetround(PPL_FPU_UPWARD) != 0)
      || (fesetround(old) != 0)) {
    throw std::logic_error("PPL configuration error:"
                           " PPL_CAN_CONTROL_FPU evaluates to true,"
                           " but fesetround() returns nonzero.");
  }
}

/*!
    @satisfies PPL-SPEC-001638
*/
inline fpu_rounding_direction_type
fpu_get_rounding_direction() {
  return static_cast<fpu_rounding_direction_type>(fegetround());
}

/*!
    @satisfies PPL-SPEC-001638
*/
inline void
fpu_set_rounding_direction(fpu_rounding_direction_type dir) {
  fesetround(static_cast<int>(dir));
}

/*!
    @satisfies PPL-SPEC-001638
*/
inline fpu_rounding_control_word_type
fpu_save_rounding_direction(fpu_rounding_direction_type dir) {
  const fpu_rounding_control_word_type old
    = static_cast<fpu_rounding_control_word_type>(fegetround());
  fesetround(static_cast<int>(dir));
  return old;
}

/*!
    @satisfies PPL-SPEC-001638
*/
inline void
fpu_reset_inexact() {
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
  feclearexcept(FE_INEXACT);
#endif
}

/*!
    @satisfies PPL-SPEC-001638
*/
inline void
fpu_restore_rounding_direction(fpu_rounding_control_word_type w) {
  fesetround(static_cast<int>(w));
}

/*!
    @satisfies PPL-SPEC-001638
*/
inline int
fpu_check_inexact() {
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
  return (fetestexcept(FE_INEXACT) != 0) ? 1 : 0;
#else
  return -1;
#endif
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_HAVE_FENV_H)

#endif // !defined(PPL_FPU_C99_INLINES_HH)
