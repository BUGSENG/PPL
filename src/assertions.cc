/* Definitions of assert-like functions.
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
#include "assertions.hh"
#include <cstdlib>
#include <iostream>

namespace PPL = Parma_Polyhedra_Library;

/*! @satisfies PPL-SPEC-001590 */
PPL_WEAK_NORETURN void
PPL::ppl_unreachable() {
  abort();
}

/*! @satisfies PPL-SPEC-001590 */
PPL_WEAK_NORETURN void
PPL::ppl_unreachable_msg(const char* msg,
                         const char* file, unsigned int line,
                         const char* function) {
  std::cerr << file << ":" << line << ": " << function
            << ": Latent fault detected: " << msg << ".\n";
  abort();
}

/*! @satisfies PPL-SPEC-001590 */
PPL_WEAK_NORETURN void
PPL::ppl_assertion_failed(const char* assertion_text,
                          const char* file, unsigned int line,
                          const char* function) {
  std::cerr << file << ":" << line << ": " << function
            << ": Assertion `" << assertion_text << "' failed.\n";
  abort();
}
