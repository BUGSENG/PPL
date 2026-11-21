/* SWI-Prolog extended foreign language interface: definitions.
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

#include "swi_efli.hh"

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace Prolog {

namespace SWI {

/*!
  @satisfies PPL-SPEC-001695
*/
bool Prolog_has_unbounded_integers;

/*!
  @satisfies PPL-SPEC-001695
*/
long Prolog_min_integer;

/*!
  @satisfies PPL-SPEC-001695
*/
long Prolog_max_integer;

/*!
  @satisfies PPL-SPEC-001700
*/
void
ppl_Prolog_sysdep_init() {
  Prolog_has_unbounded_integers = true;
  Prolog_min_integer = 0;
  Prolog_max_integer = 0;
}

/*!
  @satisfies PPL-SPEC-001700
*/
void
ppl_Prolog_sysdep_deinit() {
}

/*!
  @satisfies PPL-SPEC-001695
*/
int
Prolog_get_Coefficient(Prolog_term_ref t, Coefficient& n) {
  assert(Prolog_is_integer(t));
#ifdef PPL_GMP_INTEGERS
  // PL_get_mpz writes initialized GMP storage directly and leaves it
  // untouched on failure.  Other coefficient policies still need conversion.
# if PLVERSION >= 50800
  return PL_get_mpz(t, n.get_mpz_t());
# else
  PL_get_mpz(t, n.get_mpz_t());
  return 1;
# endif
#else
  PPL_DIRTY_TEMP(mpz_class, tmp);
  int r;
#if PLVERSION >= 50800
  r = PL_get_mpz(t, tmp.get_mpz_t());
#else
  PL_get_mpz(t, tmp.get_mpz_t());
  r = 1;
#endif
  if (r) {
    n = tmp;
  }
  return r;
#endif
}

/*!
  @satisfies PPL-SPEC-001695
*/
int
Prolog_unify_Coefficient(Prolog_term_ref t, const Coefficient& n) {
  PPL_DIRTY_TEMP(mpz_class, tmp);
  assign_r(tmp, n, ROUND_NOT_NEEDED);
  return PL_unify_mpz(t, tmp.get_mpz_t());
}

/*!
  @satisfies PPL-SPEC-001695
*/
int
Prolog_put_Coefficient(Prolog_term_ref t, const Coefficient& n) {
  PL_put_variable(t);
  return Prolog_unify_Coefficient(t, n);
}

} // namespace SWI

} // namespace Prolog

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library
