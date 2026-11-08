/* GMP interface compatibility checks and swap declarations.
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

#ifndef PPL_MP_STD_BITS_DEFS_HH
#define PPL_MP_STD_BITS_DEFS_HH 1

#include <gmpxx.h>
#include <limits>

// Keep the GMP class definition and public inline code consistent with the
// headers used to build PPL, including when bounded coefficients are selected.
#if PPL_GMPXX_MPZ_RELOCATION
#if !defined(__GMPXX_HAVE_MPZ_RELOCATION) || __GMPXX_HAVE_MPZ_RELOCATION != 2
#error "PPL requires the relocation-enabled GMP header used to build it; see README.gmp-relocation.md."
#endif
#else
#if defined(__GMPXX_HAVE_MPZ_RELOCATION) && (__GMPXX_HAVE_MPZ_RELOCATION != 0)
#error "PPL was built with stock GMP; use matching headers or rebuild PPL; see README.gmp-relocation.md."
#endif
#endif

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Swaps \p x with \p y.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-001633 */
void swap(mpz_class& x, mpz_class& y) noexcept;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Swaps \p x with \p y.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-001633 */
void swap(mpq_class& x, mpq_class& y) noexcept;

#include "mp_std_bits_inlines.hh"

#endif // !defined(PPL_MP_STD_BITS_DEFS_HH)
