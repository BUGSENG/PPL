/* Test the timeout facility of the PPL C interface library.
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
#include <string.h>
#include <time.h>

#if defined(PPL_TEST_Polyhedron) \
  && HAVE_DECL_SETITIMER && HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK && !defined(PPL_THREAD_SAFE)

#include <sys/time.h>

/* @verifies PPL-SPEC-001552 */
static const char* program_name = 0;
/* @verifies PPL-SPEC-001552 */
static int last_error_code = 0;
/* @verifies PPL-SPEC-001552 */
static int error_mentions_long_max = 0;

/* @verifies PPL-SPEC-001552 */
static void
my_exit(int status) {
  (void) ppl_finalize();
  exit(status);
}

#if defined(__GNUC__)
/* @verifies PPL-SPEC-001552 */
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

/* @verifies PPL-SPEC-001552 */
static void
error_handler(enum ppl_enum_error_code code,
              const char* description) {
  last_error_code = code;
  error_mentions_long_max = strstr(description, "LONG_MAX") != 0;
  if (check_noisy() || check_very_noisy())
    fprintf(stderr, "PPL error code %d: %s\n", code, description);
}

/*! @verifies PPL-SPEC-001552
*/
static void
check_timer(int expected_armed) {
  struct itimerval timer;
  int armed;
#if defined(__CYGWIN__) || defined(__gnu_hurd__) || defined(PPL_PROFILING)
  const int which = ITIMER_REAL;
#else
  const int which = ITIMER_PROF;
#endif /* defined(__CYGWIN__) || defined(__gnu_hurd__) || defined(PPL_PROFILING) */
  if (getitimer(which, &timer) != 0)
    fatal("cannot inspect the timeout timer");
  armed = timer.it_value.tv_sec != 0 || timer.it_value.tv_usec != 0;
  if (armed != expected_armed)
    fatal("timeout timer is %s; expected %s",
          armed ? "armed" : "disarmed",
          expected_armed ? "armed" : "disarmed");
}

/* @verifies PPL-SPEC-001552 */
static void
valid_timeout(unsigned csecs) {
  int status = ppl_set_timeout(csecs);
  if (status != 0)
    fatal("cannot set timeout %u: error %d", csecs, status);
  check_timer(1);
  status = ppl_reset_timeout();
  if (status != 0)
    fatal("cannot reset timeout %u: error %d", csecs, status);
  check_timer(0);
}

/* @verifies PPL-SPEC-001552 */
static void
invalid_timeout(unsigned csecs, int expect_long_max) {
  int status;
  last_error_code = 0;
  error_mentions_long_max = 0;
  status = ppl_set_timeout(csecs);
  if (status != PPL_ERROR_INVALID_ARGUMENT
      || last_error_code != PPL_ERROR_INVALID_ARGUMENT)
    fatal("timeout %u: error %d (handler %d) instead of %d",
          csecs, status, last_error_code, PPL_ERROR_INVALID_ARGUMENT);
  if (expect_long_max && !error_mentions_long_max)
    fatal("timeout %u: error description does not identify LONG_MAX", csecs);
  /* Failed replacement must have cancelled the previously installed timeout. */
  check_timer(0);
  if (ppl_reset_timeout() != 0)
    fatal("cannot reset timeout after invalid input");
}

/* @verifies PPL-SPEC-001552 */
static void
timeout_boundaries(void) {
#if UINT_MAX > LONG_MAX
  const unsigned maximum = (unsigned) LONG_MAX;
#else
  const unsigned maximum = UINT_MAX;
#endif /* UINT_MAX > LONG_MAX */
  valid_timeout(maximum);
  if (ppl_set_timeout(maximum) != 0)
    fatal("cannot set timeout before testing failed replacement");
  check_timer(1);
  invalid_timeout(0, 0);
#if UINT_MAX > LONG_MAX
  if (ppl_set_timeout(maximum) != 0)
    fatal("cannot set timeout before testing the LONG_MAX bound");
  check_timer(1);
  invalid_timeout(maximum + 1U, 1);
  if (ppl_set_timeout(maximum) != 0)
    fatal("cannot set timeout before testing UINT_MAX");
  check_timer(1);
  invalid_timeout(UINT_MAX, 1);
#else
  valid_timeout(UINT_MAX);
#endif /* UINT_MAX > LONG_MAX */
  valid_timeout(maximum);
}

/* @verifies PPL-SPEC-001552 */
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

/*! @verifies PPL-SPEC-001552
*/
static void
timeout_interrupts_generator_conversion(void) {
  const unsigned csecs = 1;
  const double maximum_cpu_seconds = 5.0;
  clock_t start;
  int result;
  ppl_const_Generator_System_t gs;
  ppl_Polyhedron_t source;
  ppl_Polyhedron_t ph;

  if (ppl_new_NNC_Polyhedron_from_space_dimension(&source, 3, 0) != 0)
    fatal("cannot create the source polyhedron");
  open_hypercube(3, source);

  /* Keep one timer across repeated, fixed-size conversions.  A faster CPU
     performs more iterations, without ever needing a larger polyhedron. */
  start = clock();
  if (start == (clock_t) -1)
    fatal("cannot read the process CPU clock");
  last_error_code = 0;
  if (ppl_set_timeout(csecs) != 0)
    fatal("cannot set the conversion timeout");
  for (;;) {
    clock_t now;
    ph = 0;
    result = ppl_new_NNC_Polyhedron_from_NNC_Polyhedron(&ph, source);
    if (result == 0) {
      result = ppl_Polyhedron_get_generators(ph, &gs);
      if (ppl_delete_Polyhedron(ph) != 0)
        fatal("cannot delete the conversion polyhedron");
    }
    if (result == PPL_TIMEOUT_EXCEPTION)
      break;
    if (result != 0)
      fatal("unexpected conversion error %d", result);
    now = clock();
    if (now == (clock_t) -1)
      fatal("cannot read the process CPU clock");
    if ((double) (now - start) / CLOCKS_PER_SEC >= maximum_cpu_seconds)
      fatal("no timeout after %.0f seconds of process CPU time",
            maximum_cpu_seconds);
  }
  if (last_error_code != PPL_TIMEOUT_EXCEPTION)
    fatal("timeout was not reported to the error handler: %d", last_error_code);
  /* Catching the timeout must cancel the physical timer.  Explicit reset
     must remain harmless, and the next conversion must succeed. */
  check_timer(0);
  if (ppl_reset_timeout() != 0)
    fatal("cannot reset the expired timeout");
  check_timer(0);
  if (ppl_Polyhedron_get_generators(source, &gs) != 0
      || ppl_Generator_System_empty(gs) != 0)
    fatal("cannot obtain generators after resetting the timeout");
  if (ppl_delete_Polyhedron(source) != 0)
    fatal("cannot delete the source polyhedron");
}

/* @verifies PPL-SPEC-001552 */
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

  timeout_boundaries();
  timeout_interrupts_generator_conversion();

  ppl_finalize();
  return 0;
}

#else

int
main(void) {
  return 77;
}

#endif /* defined(PPL_TEST_Polyhedron) && HAVE_DECL_SETITIMER && HAVE_DECL_SIGACTION && PPL_HAVE_PTHREAD_SIGMASK && !defined(PPL_THREAD_SAFE) */
