/* Test certified powerset-box widening in the C interface.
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

#include "ppl_c_test.h"
#include <stdio.h>
#include <stdlib.h>

#if defined(PPL_TEST_Pointset_Powerset_Rational_Box)
static void
check(int actual, int expected, int line) {
  if (actual != expected) {
    fprintf(stderr, "box widening line %d: %d != %d\n", line, actual, expected);
    exit(1);
  }
}
#define OK(call) check((call), 0, __LINE__)
#define TRUE(call) check((call), 1, __LINE__)

static void
bound(ppl_Pointset_Powerset_Rational_Box_t box, long a, long b) {
  mpz_t integer;
  ppl_Coefficient_t coefficient;
  ppl_Linear_Expression_t expression;
  ppl_Constraint_t constraint;
  mpz_init_set_si(integer, a);
  OK(ppl_new_Coefficient_from_mpz_t(&coefficient, integer));
  OK(ppl_new_Linear_Expression_with_dimension(&expression, 1));
  OK(ppl_Linear_Expression_add_to_coefficient(expression, 0, coefficient));
  mpz_set_si(integer, b);
  OK(ppl_assign_Coefficient_from_mpz_t(coefficient, integer));
  OK(ppl_Linear_Expression_add_to_inhomogeneous(expression, coefficient));
  OK(ppl_new_Constraint(&constraint, expression, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL));
  OK(ppl_Pointset_Powerset_Rational_Box_refine_with_constraint(box, constraint));
  OK(ppl_delete_Constraint(constraint));
  OK(ppl_delete_Linear_Expression(expression));
  OK(ppl_delete_Coefficient(coefficient));
  mpz_clear(integer);
}

static ppl_Pointset_Powerset_Rational_Box_t
universe(void) {
  ppl_Pointset_Powerset_Rational_Box_t result;
  OK(ppl_new_Pointset_Powerset_Rational_Box_from_space_dimension(&result, 1, 0));
  return result;
}

/*! @verifies PPL-SPEC-001560 */
static void
ascending_history(void) {
  ppl_Pointset_Powerset_Rational_Box_t previous = universe();
  ppl_Pointset_Powerset_Rational_Box_t fixed = universe();
  ppl_Pointset_Powerset_Rational_Box_t expected = universe();
  unsigned step;
  int stable = 0;
  bound(previous, 1, 0);
  bound(previous, -1, 0);
  bound(fixed, -1, -4);
  bound(expected, 1, 0);
  OK(ppl_Pointset_Powerset_Rational_Box_upper_bound_assign(expected, fixed));
  OK(ppl_Pointset_Powerset_Rational_Box_upper_bound_assign(previous, fixed));
  for (step = 1; step <= 12; ++step) {
    ppl_Pointset_Powerset_Rational_Box_t current, before, saved, input = universe();
    OK(ppl_new_Pointset_Powerset_Rational_Box_from_Pointset_Powerset_Rational_Box(&current, previous));
    bound(input, 1, 0);
    bound(input, -1, (long) step);
    OK(ppl_Pointset_Powerset_Rational_Box_upper_bound_assign(current, input));
    OK(ppl_new_Pointset_Powerset_Rational_Box_from_Pointset_Powerset_Rational_Box(&before, current));
    OK(ppl_new_Pointset_Powerset_Rational_Box_from_Pointset_Powerset_Rational_Box(&saved, previous));
    OK(ppl_Pointset_Powerset_Rational_Box_BHZ03_CC76_CC76_widening_assign(current, previous));
    TRUE(ppl_Pointset_Powerset_Rational_Box_contains_Pointset_Powerset_Rational_Box(current, before));
    TRUE(ppl_Pointset_Powerset_Rational_Box_equals_Pointset_Powerset_Rational_Box(previous, saved));
    TRUE(ppl_Pointset_Powerset_Rational_Box_OK(current));
    stable = ppl_Pointset_Powerset_Rational_Box_geometrically_equals_Pointset_Powerset_Rational_Box(current, previous);
    OK(ppl_delete_Pointset_Powerset_Rational_Box(input));
    OK(ppl_delete_Pointset_Powerset_Rational_Box(before));
    OK(ppl_delete_Pointset_Powerset_Rational_Box(saved));
    OK(ppl_delete_Pointset_Powerset_Rational_Box(previous));
    previous = current;
    if (stable) break;
  }
  TRUE(stable);
  /* BHZ03 may merge disjuncts; every later input must still be covered. */
  TRUE(ppl_Pointset_Powerset_Rational_Box_geometrically_covers_Pointset_Powerset_Rational_Box(previous, expected));
  OK(ppl_delete_Pointset_Powerset_Rational_Box(previous));
  OK(ppl_delete_Pointset_Powerset_Rational_Box(expected));
  OK(ppl_delete_Pointset_Powerset_Rational_Box(fixed));
}
#endif

/* @verifies PPL-SPEC-001560 */
int
main(void) {
#if defined(PPL_TEST_Pointset_Powerset_Rational_Box)
  OK(ppl_initialize());
  ascending_history();
  OK(ppl_finalize());
  return 0;
#else
  printf("SKIP: Pointset_Powerset_Rational_Box is not among the configured "
         "instantiations (see --enable-instantiations).\n");
  return 77;
#endif
}
