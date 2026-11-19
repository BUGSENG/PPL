/* Coefficient class declaration.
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

#ifndef PPL_COEFFICIENT_DEFS_HH
#define PPL_COEFFICIENT_DEFS_HH 1

#include "Coefficient_types.hh"

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
#include "Checked_Number_defs.hh"
#include "checked_int_inlines.hh"
#endif

#ifdef PPL_GMP_INTEGERS
#include "GMP_Integer_defs.hh"
#endif

#include <iosfwd>

namespace Parma_Polyhedra_Library {

//! Initializes the Coefficient constants.
/*! @satisfies PPL-SPEC-000047 Establishes the thread's coefficient constants. */
void Coefficient_constants_initialize();

//! Finalizes the Coefficient constants.
/*! @satisfies PPL-SPEC-000047 Releases the thread's coefficient constants. */
void Coefficient_constants_finalize();

//! Returns the coefficient zero through the configured return trait.
/*! @satisfies PPL-SPEC-000046 Provides the coefficient zero and its configured lifetime.

  \return
  The coefficient zero through the configured return trait.
*/
Coefficient_traits::const_reference Coefficient_zero();

//! Returns the coefficient one through the configured return trait.
/*! @satisfies PPL-SPEC-000046 Provides the coefficient one and its configured lifetime.

  \return
  The coefficient one through the configured return trait.
*/
Coefficient_traits::const_reference Coefficient_one();

} // namespace Parma_Polyhedra_Library

#include "Coefficient_inlines.hh"

#endif // !defined(PPL_COEFFICIENT_DEFS_HH)
