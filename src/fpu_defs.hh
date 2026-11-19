/* Floating point unit related functions.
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

#ifndef PPL_FPU_DEFS_HH
#define PPL_FPU_DEFS_HH 1

#include "fpu_types.hh"
#include "compiler.hh"

namespace Parma_Polyhedra_Library {

//! \name Functions Controlling Floating Point Unit
//@{

//! Initializes the FPU control functions.
/*! @satisfies PPL-SPEC-001638 */
void
fpu_initialize_control_functions();

//! Returns the current FPU rounding direction.
/*! @satisfies PPL-SPEC-001638

  \return
  The current FPU rounding direction.
*/
fpu_rounding_direction_type
fpu_get_rounding_direction();

//! Sets the FPU rounding direction to \p dir.
/*! @satisfies PPL-SPEC-001638

  \param dir
  The rounding direction and associated checking flags.
*/
void
fpu_set_rounding_direction(fpu_rounding_direction_type dir);

/*! \brief
  Sets the FPU rounding direction to \p dir and returns a restoration token.
  The IA32 backend requires default upward entry state and restores that
  default; C99 and SPARC backends retain the actual preceding direction.

  \param dir
  The rounding direction and associated checking flags.
  \return
  The restoration token for the previous FPU rounding direction.
*/
/*! @satisfies PPL-SPEC-001638 */
fpu_rounding_control_word_type
fpu_save_rounding_direction(fpu_rounding_direction_type dir);

/*! \brief
  Sets the FPU rounding direction to \p dir, clears the <EM>inexact
  computation</EM> status, and returns the rounding control word
  previously in use.

  \param dir
  The rounding direction and associated checking flags.
  \return
  The restoration token for the previous FPU rounding direction.
@satisfies PPL-SPEC-001638
*/
fpu_rounding_control_word_type
fpu_save_rounding_direction_reset_inexact(fpu_rounding_direction_type dir);

//! Restores rounding using the selected backend's save/restore protocol.
/*! @satisfies PPL-SPEC-001638

  \param w
  The saved FPU rounding-control token to restore.
*/
void
fpu_restore_rounding_direction(fpu_rounding_control_word_type w);

//! Clears the <EM>inexact computation</EM> status.
/*! @satisfies PPL-SPEC-001638 */
void
fpu_reset_inexact();

/*! \brief
  Queries the <EM>inexact computation</EM> status.

  Returns 0 if the computation was definitely exact, 1 if it was
  definitely inexact, -1 if definite exactness information is unavailable.
*/
/*! @satisfies PPL-SPEC-001638

  \return
  A nonzero value if the inexact-computation status is set; zero otherwise.
*/
int
fpu_check_inexact();

//@} // Functions Controlling Floating Point Unit

} // namespace Parma_Polyhedra_Library

#if PPL_CAN_CONTROL_FPU

#if defined(__i386__) && defined(__GNUC__)
#include "fpu-ia32_inlines.hh"
#elif defined(PPL_HAVE_IEEEFP_H)                                        \
  && (defined(__sparc)                                                  \
      || defined(sparc)                                                 \
      || defined(__sparc__))
#include "fpu-sparc_inlines.hh"
#elif defined(PPL_HAVE_FENV_H)
#include "fpu-c99_inlines.hh"
#else
#error "PPL_CAN_CONTROL_FPU evaluates to true: why?"
#endif

#else // !PPL_CAN_CONTROL_FPU

#include "fpu-none_inlines.hh"

#endif // !PPL_CAN_CONTROL_FPU

#endif // !defined(PPL_FPU_DEFS_HH)
