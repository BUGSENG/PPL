/* Test the deterministic timeout facility of the PPL C interface library.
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

#include "config.h"
#include "ppl_c_test.h"
#include <limits.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>

#if defined(PPL_TEST_Polyhedron)

/* @verifies PPL-SPEC-001553 */
static const char* program_name = 0;

/* @verifies PPL-SPEC-001553 */
static void
my_exit(int status) {
  (void) ppl_finalize();
  exit(status);
}

#if defined(__GNUC__)
/* @verifies PPL-SPEC-001553 */
static void fatal(const char* format, ...)
  __attribute__((__format__(__printf__, 1, 2)));
#endif

static void
fatal(const char* format, ...) {
  va_list ap;
  fprintf(stderr, "%s: ", program_name);
  va_start(ap, format);
  vfprintf(stderr, format, ap);
  va_end(ap);
  fprintf(stderr, "\n");
  my_exit(1);
}

/* @verifies PPL-SPEC-001553 */
static void
error_handler(enum ppl_enum_error_code code,
              const char* description) {
  if (check_noisy() || check_very_noisy())
    fprintf(stderr, "PPL error code %d: %s\n", code, description);
}

/* @verifies PPL-SPEC-001553 */
static void
open_hypercube(int dimension, ppl_Polyhedron_t ph) {
  int i;
  mpz_t z_one;
  mpz_t z_minus_one;
  ppl_Coefficient_t coeff_one;
  ppl_Coefficient_t coeff_minus_one;
  ppl_Linear_Expression_t le;
  ppl_Constraint_t c;
  ppl_Constraint_System_t cs;

  mpz_init_set_si(z_one, 1);
  mpz_init_set_si(z_minus_one, -1);
  ppl_new_Coefficient(&coeff_one);
  ppl_assign_Coefficient_from_mpz_t(coeff_one, z_one);
  ppl_new_Coefficient(&coeff_minus_one);
  ppl_assign_Coefficient_from_mpz_t(coeff_minus_one, z_minus_one);
  ppl_new_Linear_Expression_with_dimension(&le, dimension);
  ppl_new_Constraint_System(&cs);
  for (i = 0; i < dimension; ++i) {
    ppl_Linear_Expression_add_to_coefficient(le, i, coeff_one);
    /* Variable(i) > 0 */
    ppl_new_Constraint(&c, le, PPL_CONSTRAINT_TYPE_GREATER_THAN);
    ppl_Constraint_System_insert_Constraint(cs, c);
    ppl_delete_Constraint(c);
    /* Variable(i) < 1 */
    ppl_Linear_Expression_add_to_inhomogeneous(le, coeff_minus_one);
    ppl_new_Constraint(&c, le, PPL_CONSTRAINT_TYPE_LESS_THAN);
    ppl_Constraint_System_insert_Constraint(cs, c);
    ppl_delete_Constraint(c);
    /* Zero `le' */
    ppl_Linear_Expression_add_to_coefficient(le, i, coeff_minus_one);
    ppl_Linear_Expression_add_to_inhomogeneous(le, coeff_one);
  }
  ppl_Polyhedron_add_constraints(ph, cs);
  ppl_delete_Constraint_System(cs);
  ppl_delete_Linear_Expression(le);
  ppl_delete_Coefficient(coeff_minus_one);
  ppl_delete_Coefficient(coeff_one);
  mpz_clear(z_minus_one);
  mpz_clear(z_one);
}

/*! @verifies PPL-SPEC-001553
*/
static void
weighted_compute_open_hypercube_generators(unsigned long weight,
                                           int max_dimension) {
  int i;
  int result;
  int status;
  ppl_const_Generator_System_t gs;
  ppl_Polyhedron_t ph;

  for (i = 0; i <= max_dimension; ++i) {
    ppl_new_NNC_Polyhedron_from_space_dimension(&ph, i, 0);
    open_hypercube(i, ph);
    status = ppl_set_deterministic_timeout(weight, 0);
    if (status != 0)
      fatal("cannot set deterministic timeout at dimension %d: error %d",
            i, status);
    result = ppl_Polyhedron_get_generators(ph, &gs);
    status = ppl_reset_deterministic_timeout();
    if (status != 0)
      fatal("cannot reset deterministic timeout at dimension %d: error %d",
            i, status);
    status = ppl_delete_Polyhedron(ph);
    if (status != 0)
      fatal("cannot delete polyhedron at dimension %d: error %d", i, status);
    if (result == PPL_TIMEOUT_EXCEPTION)
      /* Deterministic timeout expired */
      return;
    else if (result != 0)
      /* Unexpected error */
      fatal("cannot obtain generators at dimension %d: error %d", i, result);
  }
  /* Should not reach this point */
  fatal("no deterministic timeout while computing generators through dimension %d",
        max_dimension);
}

/* @verifies PPL-SPEC-001553 */
static void
invalid_deterministic_timeout(unsigned long weight, unsigned scale) {
  int status = ppl_set_deterministic_timeout(weight, scale);
  if (status != PPL_ERROR_INVALID_ARGUMENT)
    fatal("deterministic timeout (%lu, %u): error %d instead of %d",
          weight, scale, status, PPL_ERROR_INVALID_ARGUMENT);
  status = ppl_reset_deterministic_timeout();
  if (status != 0)
    fatal("cannot reset deterministic timeout after invalid input: error %d",
          status);
}

/* @verifies PPL-SPEC-001553 */
int
main(int argc, char **argv) {
  program_name = argv[0];

  if (argc != 1) {
    fprintf(stderr, "usage: %s\n", program_name);
    exit(1);
  }

  if (ppl_initialize() < 0)
    fatal("cannot initialize the Parma Polyhedra Library");

  if (ppl_set_error_handler(error_handler) < 0)
    fatal("cannot install the custom error handler");

  invalid_deterministic_timeout(0, 0);
  invalid_deterministic_timeout(0, UINT_MAX);
  invalid_deterministic_timeout(1, UINT_MAX);

  weighted_compute_open_hypercube_generators(1000, 20);

  ppl_finalize();
  return 0;
}

#else

int
main(void) {
  return 77;
}

#endif /* defined(PPL_TEST_Polyhedron) */
