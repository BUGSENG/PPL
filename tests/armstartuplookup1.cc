/* Compile the optional startup verifier and its namespace-qualified calls.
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

#include "ppl-config.h"
#include "fpu_defs.hh"

// Compile the optional startup verifier only when its C99 backend is
// available. Respect an explicit user setting and leave runtime tests alone.
#if PPL_CAN_CONTROL_FPU && defined(PPL_FPU_C99_INLINES_HH) &&                \
  defined(PPL_HAVE_FENV_H) && !defined(PPL_ARM_CAN_CONTROL_FPU)
#include <fenv.h>
#if defined(FE_DOWNWARD) && defined(FE_UPWARD)
#define PPL_ARM_CAN_CONTROL_FPU 1
#endif // defined(FE_DOWNWARD) && defined(FE_UPWARD)
#endif // PPL_CAN_CONTROL_FPU && defined(PPL_FPU_C99_INLINES_HH)
       // && defined(PPL_HAVE_FENV_H) && !defined(PPL_ARM_CAN_CONTROL_FPU)

// This translation unit is archived for make check and is never linked.
#include "../src/Init.cc"
