/* Exercise initialization rollback after native FPU setup has begun.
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

#include "ppl-config.h"
#include "fpu_defs.hh"
#include "Rounding_Dir_defs.hh"
#include "thread_safe.hh"
#include "initialization_rounding_failure.hh"
#include <stdexcept>

// Compile the optional startup verifier inside this Init replacement when
// its C99 backend is available. Respect an explicit user setting.
#if PPL_CAN_CONTROL_FPU && defined(PPL_FPU_C99_INLINES_HH) &&                \
  defined(PPL_HAVE_FENV_H) && !defined(PPL_ARM_CAN_CONTROL_FPU)
#include <fenv.h>
#if defined(FE_DOWNWARD) && defined(FE_UPWARD)
#define PPL_ARM_CAN_CONTROL_FPU 1
#endif // defined(FE_DOWNWARD) && defined(FE_UPWARD)
#endif // PPL_CAN_CONTROL_FPU && defined(PPL_FPU_C99_INLINES_HH)
       // && defined(PPL_HAVE_FENV_H) && !defined(PPL_ARM_CAN_CONTROL_FPU)

#if PPL_CAN_CONTROL_FPU
namespace Parma_Polyhedra_Library {

namespace Initialization_Test {

namespace {

/* @verifies PPL-SPEC-000031
   @verifies PPL-SPEC-000032
   @verifies PPL-SPEC-000033
   @verifies PPL-SPEC-000034 */
PPL_TLS bool failure_armed;
/* @verifies PPL-SPEC-000031
   @verifies PPL-SPEC-000032
   @verifies PPL-SPEC-000033
   @verifies PPL-SPEC-000034 */
PPL_TLS bool failure_injected;
/* @verifies PPL-SPEC-000031
   @verifies PPL-SPEC-000032
   @verifies PPL-SPEC-000033
   @verifies PPL-SPEC-000034 */
PPL_TLS fpu_rounding_direction_type preceding_direction;
} // namespace

/*!
  \brief Check arm rounding failure.
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
void
arm_rounding_failure() {
  preceding_direction = fpu_get_rounding_direction();
  failure_injected = false;
  failure_armed = true;
}

/*!
  \brief Check rounding failure was injected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
bool
rounding_failure_was_injected() {
  return failure_injected && !failure_armed;
}

/*!
  \brief Check initialize rounding.
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
  @verifies PPL-SPEC-000033
  @verifies PPL-SPEC-000034
*/
void
initialize_rounding() {
  const bool fail = failure_armed;
  failure_armed = false;
  // Use the configured backend, including its real initialization checks.
  fpu_initialize_control_functions();
  if (fail) {
    const auto changed_direction = round_fpu_dir(
      preceding_direction == round_fpu_dir(ROUND_UP) ? ROUND_DOWN : ROUND_UP);
    fpu_set_rounding_direction(changed_direction);
    failure_injected = fpu_get_rounding_direction() != preceding_direction;
    throw std::logic_error("injected failure after native FPU setup");
  }
}

} // namespace Initialization_Test
} // namespace Parma_Polyhedra_Library

// The native FPU header has already been parsed: redirect only Init.cc's
// call site, leaving every native inline definition unchanged.
#define fpu_initialize_control_functions                                     \
  Initialization_Test::initialize_rounding
#include "../src/Init.cc"
#undef fpu_initialize_control_functions
#else
#include "../src/Init.cc"
#endif // PPL_CAN_CONTROL_FPU
