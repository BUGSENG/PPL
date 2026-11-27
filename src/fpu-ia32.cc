/* IA-32 floating point unit non-inline related functions.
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

#include "ppl-config.h"

#if PPL_CAN_CONTROL_FPU && defined(PPL_FPMATH_MAY_USE_SSE) \
  && defined(__i386__) && defined(__GNUC__)

#include "fpu_defs.hh"
#if defined(_WIN32)
#include <windows.h>
#else
#include <cpuid.h>
#endif

namespace Parma_Polyhedra_Library {

PPL_TLS bool have_sse_unit = true;

void
detect_sse_unit() {
#if defined(_WIN32)
  have_sse_unit = IsProcessorFeaturePresent(PF_XMMI_INSTRUCTIONS_AVAILABLE) != 0;
#else
  // CPUID is safe on processors without SSE and touches no signal state.
  unsigned int eax, ebx, ecx, edx;
  have_sse_unit = __get_cpuid(1, &eax, &ebx, &ecx, &edx)
    && (edx & bit_SSE) != 0;
#endif
}

} // namespace Parma_Polyhedra_Library

#endif // PPL_CAN_CONTROL_FPU && defined(PPL_FPMATH_MAY_USE_SSE)
       // && defined(__i386__) && defined(__GNUC__)
