/* Internal declarations shared by library initialization units.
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

#ifndef PPL_Init_internal_hh
#define PPL_Init_internal_hh 1

#include "ppl-config.h"

/*! @satisfies PPL-SPEC-000031 Compatibility hook retaining the current GMP allocators. */
extern "C" void
ppl_set_GMP_memory_allocation_functions(void);

#if PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK
namespace Parma_Polyhedra_Library {
namespace Implementation {

/*! @satisfies PPL-SPEC-000888 Restores only the acquired signal action during pre-event initialization rollback. */
void rollback_watchdog_initialization() noexcept;

} // namespace Implementation
} // namespace Parma_Polyhedra_Library
#endif // PPL_HAVE_DECL_SETITIMER && PPL_HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK

#endif // !defined(PPL_Init_internal_hh)
