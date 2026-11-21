/* Test SWI coefficient extraction using explicit ABI stubs.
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

#include "ppl_test.hh"

// SWI ABI stubs execute the owned implementation without an installed engine.
// PL_get_mpz's documented contract preserves its initialized output on
// failure.
#ifndef PLVERSION
#define PLVERSION 90000
#endif
/*! @satisfies PPL-SPEC-001723 */
typedef unsigned Prolog_term_ref;

namespace {

/*! @satisfies PPL-SPEC-001723 */
mpz_class term_value;
#if PLVERSION >= 50800
/*! @satisfies PPL-SPEC-001723 */
bool extraction_succeeds = true;
#endif
/*! @satisfies PPL-SPEC-001723 */
mpz_ptr extracted_into = nullptr;

/*!
  @satisfies PPL-SPEC-001723
*/
bool
Prolog_is_integer(Prolog_term_ref) {
  return true;
}
#if PLVERSION >= 50800
/*!
  @satisfies PPL-SPEC-001723
*/
int
PL_get_mpz(Prolog_term_ref, mpz_ptr out) {
  extracted_into = out;
  if (!extraction_succeeds) {
    return 0;
  }
  mpz_set(out, term_value.get_mpz_t());
  return 1;
}
#else
/*!
  @satisfies PPL-SPEC-001723
*/
void
PL_get_mpz(Prolog_term_ref, mpz_ptr out) {
  extracted_into = out;
  mpz_set(out, term_value.get_mpz_t());
}
#endif
/*!
  @satisfies PPL-SPEC-001723
*/
int
PL_unify_mpz(Prolog_term_ref, mpz_srcptr) {
  return 1;
}

/*!
  @satisfies PPL-SPEC-001723
*/
void
PL_put_variable(Prolog_term_ref) {
}
} // namespace

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace Prolog {

namespace SWI {

extern bool Prolog_has_unbounded_integers;
extern long Prolog_min_integer;
extern long Prolog_max_integer;
void
ppl_Prolog_sysdep_init();
void
ppl_Prolog_sysdep_deinit();
int
Prolog_get_Coefficient(Prolog_term_ref, Coefficient&);
int
Prolog_unify_Coefficient(Prolog_term_ref, const Coefficient&);
int
Prolog_put_Coefficient(Prolog_term_ref, const Coefficient&);
} // namespace SWI
} // namespace Prolog
} // namespace Interfaces
} // namespace Parma_Polyhedra_Library

// Skip only the engine-dependent declarations, providing the ABI above.
#define PPL_swi_efli_hh 1
#include "../interfaces/Prolog/SWI/swi_efli.cc"

namespace {

/*!
  @verifies PPL-SPEC-001695
*/
bool
conversions() {
  using namespace Parma_Polyhedra_Library::Interfaces::Prolog::SWI;
  Coefficient output(37);
  for (long n : {0L, 1L, -1L, 127L, -128L}) {
    term_value = n;
    if (!Prolog_get_Coefficient(1, output) || output != n) {
      return false;
    }
#ifdef PPL_GMP_INTEGERS
    if (extracted_into != output.get_mpz_t()) {
      return false;
    }
#endif
  }
#ifdef PPL_GMP_INTEGERS
  mpz_ui_pow_ui(term_value.get_mpz_t(), 2, 4096);
  term_value += 17;
  for (unsigned i = 0; i < 2; ++i) {
    if (!Prolog_get_Coefficient(1, output) || output != term_value ||
        extracted_into != output.get_mpz_t()) {
      return false;
    }
    term_value = -term_value;
  }
#endif
#if PLVERSION >= 50800
  output = 37;
  extraction_succeeds = false;
  if (Prolog_get_Coefficient(1, output) || output != 37) {
    return false;
  }
  extraction_succeeds = true;
#endif
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(conversions);
END_MAIN
