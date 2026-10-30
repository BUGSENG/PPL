/* Definitions of global objects.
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

#include "ppl-config.h"
#include "globals_defs.hh"
#include "Constraint_defs.hh"
#include "Generator_defs.hh"

namespace Parma_Polyhedra_Library {

Throwable::~Throwable() {
}

PPL_TLS abandon_type abandon_expensive_computations(nullptr);

// Initialize Weightwatch_Traits static data members.
PPL_TLS constinit Weightwatch_Traits::Threshold Weightwatch_Traits::weight = 0;
// Ordinary hook writes require external serialization with other threads'
// checkpoints, including when the dispatcher uses atomic publication.
#ifdef PPL_THREAD_SAFE
constinit Implementation::Watchdog::Checkpoint_Hook Weightwatch_Traits::check_function;
#else // !defined(PPL_THREAD_SAFE)
void (*Weightwatch_Traits::check_function)(void) = nullptr;
#endif // !defined(PPL_THREAD_SAFE)

#ifndef NDEBUG

PPL_TLS constinit unsigned int In_Assert::count = 0;

#endif


/*! @satisfies PPL-SPEC-001644 */
dimension_type
check_space_dimension_overflow(const dimension_type dim,
                               const dimension_type max,
                               const char* domain,
                               const char* method,
                               const char* reason) {
  if (dim > max) {
    std::ostringstream s;
    s << domain << method << ":" << std::endl
      << reason << ".";
    throw std::length_error(s.str());
  }
  return dim;
}

} // namespace Parma_Polyhedra_Library
