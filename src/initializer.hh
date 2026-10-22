/* Nifty counter object for the initialization of the library.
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

#ifndef PPL_initializer_hh
#define PPL_initializer_hh 1

#include "Init_defs.hh"

#ifndef PPL_NO_AUTOMATIC_INITIALIZATION

/*! \brief Keeps this translation unit's automatic library owner alive.
  @satisfies PPL-SPEC-000031 Provides automatic public-header initialization.
*/
static Parma_Polyhedra_Library::Init Parma_Polyhedra_Library_initializer;

#else

namespace Parma_Polyhedra_Library {

namespace Implementation {

void initialize_aux();
void finalize_aux();

void thread_initialize_aux();
void thread_finalize_aux();

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif

namespace Parma_Polyhedra_Library {

/*! \brief Acquires the explicit library initialization owner.

  Repeated calls preserve an existing explicit owner and its thread state.
  This entry point is a no-op when the public header provides automatic
  initialization.

  @satisfies PPL-SPEC-000032 Implements the configured initialization protocol.
*/
inline void
initialize() {
#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
  Implementation::initialize_aux();
#endif
}

/*! \brief Releases the explicit library initialization owner.

  Manual mode requires an existing explicit owner and completed dependent cleanup.
  This entry point is a no-op when the public header provides automatic
  initialization.

  @satisfies PPL-SPEC-000032 Implements the configured initialization protocol.
*/
inline void
finalize() {
#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
  Implementation::finalize_aux();
#endif
}

/*! \brief Establishes the explicit thread initialization lifetime.

  Repeated calls preserve an existing protocol-owned active thread lifetime.
  This entry point is a no-op when the public header provides automatic
  initialization.

  @satisfies PPL-SPEC-000033 Implements the configured initialization protocol.
  @satisfies PPL-SPEC-000032 Provides a no-op in automatic initialization mode.
*/
inline void
thread_initialize() {
#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
  Implementation::thread_initialize_aux();
#endif
}

/*! \brief Ends the explicit thread initialization lifetime.

  Manual mode requires an active protocol-owned thread lifetime and completed dependent cleanup.
  This entry point is a no-op when the public header provides automatic
  initialization.

  @satisfies PPL-SPEC-000033 Implements the configured initialization protocol.
  @satisfies PPL-SPEC-000032 Provides a no-op in automatic initialization mode.
*/
inline void
thread_finalize() {
#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
  Implementation::thread_finalize_aux();
#endif
}

} //namespace Parma_Polyhedra_Library

#endif // !defined(PPL_initializer_hh)
