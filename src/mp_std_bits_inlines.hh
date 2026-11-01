/* Definitions of specializations of std:: functions and methods for
   multi-precision types.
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

#ifndef PPL_MP_STD_BITS_INLINES_HH
#define PPL_MP_STD_BITS_INLINES_HH 1

/*!
    @satisfies PPL-SPEC-001633
*/
inline void
swap(mpz_class& x, mpz_class& y) noexcept {
  mpz_swap(x.get_mpz_t(), y.get_mpz_t());
}

/*!
    @satisfies PPL-SPEC-001633
*/
inline void
swap(mpq_class& x, mpq_class& y) noexcept {
  mpq_swap(x.get_mpq_t(), y.get_mpq_t());
}

#endif // !defined(PPL_MP_STD_BITS_INLINES_HH)
