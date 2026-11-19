/* Numerical result and rounding protocol tests.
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
#undef PPL_CAN_CONTROL_FPU
#define PPL_CAN_CONTROL_FPU 0
#include <cstdint>
#include "fpu_defs.hh"
#include <stdexcept>
#include <cstdio>
using namespace Parma_Polyhedra_Library;

/*! @verifies PPL-SPEC-001638 */
static bool
unsupported_backend_throws() {
  const auto direction = static_cast<fpu_rounding_direction_type>(0);
  const auto token = static_cast<fpu_rounding_control_word_type>(0);
  unsigned caught = 0;
  try {
    fpu_initialize_control_functions();
  } catch (const std::logic_error&) {
    ++caught;
  }
  try {
    fpu_get_rounding_direction();
  } catch (const std::logic_error&) {
    ++caught;
  }
  try {
    fpu_set_rounding_direction(direction);
  } catch (const std::logic_error&) {
    ++caught;
  }
  try {
    fpu_save_rounding_direction(direction);
  } catch (const std::logic_error&) {
    ++caught;
  }
  try {
    fpu_restore_rounding_direction(token);
  } catch (const std::logic_error&) {
    ++caught;
  }
  try {
    fpu_reset_inexact();
  } catch (const std::logic_error&) {
    ++caught;
  }
  try {
    fpu_check_inexact();
  } catch (const std::logic_error&) {
    ++caught;
  }
  return caught == 7;
}

/*!
  \brief Run the fpunonespec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001638
*/
int
main() {
  const bool ok = unsupported_backend_throws();
  std::puts(ok ? "unsupported FPU: PASS" : "unsupported FPU: FAIL");
  return ok ? 0 : 1;
}
