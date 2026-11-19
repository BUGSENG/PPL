/* Test polyhedron geometry and error reporting through the C interface.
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

#ifdef PPL_TEST_Polyhedron

#define CHECK(expression) \
  do { \
    if (!(expression)) { \
      fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #expression); \
      exit(1); \
    } \
  } while (0)

/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001559 */
static int error_count;
/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001559 */
static int error_code;
/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001559 */
static int error_has_description;

/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001559 */
static void
error_handler(enum ppl_enum_error_code code, const char* description) {
  ++error_count;
  error_code = code;
  error_has_description = description != 0 && description[0] != '\0';
}

/* Construct a*x + b without assuming anything about coefficient storage. */
/* @verifies PPL-SPEC-001524 */
static ppl_Linear_Expression_t
expression(long a, long b) {
  ppl_Linear_Expression_t result;
  ppl_Coefficient_t coefficient;
  mpz_t value;
  mpz_init_set_si(value, a);
  CHECK(ppl_new_Coefficient_from_mpz_t(&coefficient, value) == 0);
  CHECK(ppl_new_Linear_Expression_with_dimension(&result, 1) == 0);
  CHECK(ppl_Linear_Expression_add_to_coefficient(result, 0, coefficient) == 0);
  mpz_set_si(value, b);
  CHECK(ppl_assign_Coefficient_from_mpz_t(coefficient, value) == 0);
  CHECK(ppl_Linear_Expression_add_to_inhomogeneous(result, coefficient) == 0);
  CHECK(ppl_delete_Coefficient(coefficient) == 0);
  mpz_clear(value);
  return result;
}

/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t
constraint(long a, long b, enum ppl_enum_Constraint_Type relation) {
  ppl_Linear_Expression_t le = expression(a, b);
  ppl_Constraint_t result;
  CHECK(ppl_new_Constraint(&result, le, relation) == 0);
  CHECK(ppl_delete_Linear_Expression(le) == 0);
  return result;
}

/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001559 */
static void
add_constraint(ppl_Polyhedron_t ph, long a, long b,
               enum ppl_enum_Constraint_Type relation) {
  ppl_Constraint_t c = constraint(a, b, relation);
  CHECK(ppl_Polyhedron_add_constraint(ph, c) == 0);
  CHECK(ppl_delete_Constraint(c) == 0);
}

/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001559 */
static void
check_bound(ppl_const_Polyhedron_t ph, int upper, long numerator,
            unsigned long denominator, int attained) {
  ppl_Linear_Expression_t x = expression(1, 0);
  ppl_Coefficient_t n, d;
  mpz_t actual_n, actual_d;
  int optimum = -1;
  CHECK(ppl_new_Coefficient(&n) == 0);
  CHECK(ppl_new_Coefficient(&d) == 0);
  if (upper)
    CHECK(ppl_Polyhedron_maximize(ph, x, n, d, &optimum) > 0);
  else
    CHECK(ppl_Polyhedron_minimize(ph, x, n, d, &optimum) > 0);
  CHECK(optimum == attained);
  mpz_init(actual_n);
  mpz_init(actual_d);
  CHECK(ppl_Coefficient_to_mpz_t(n, actual_n) == 0);
  CHECK(ppl_Coefficient_to_mpz_t(d, actual_d) == 0);
  CHECK(mpz_sgn(actual_d) > 0);
  mpz_mul_ui(actual_n, actual_n, denominator);
  mpz_mul_si(actual_d, actual_d, numerator);
  CHECK(mpz_cmp(actual_n, actual_d) == 0);
  mpz_clear(actual_d);
  mpz_clear(actual_n);
  CHECK(ppl_delete_Coefficient(d) == 0);
  CHECK(ppl_delete_Coefficient(n) == 0);
  CHECK(ppl_delete_Linear_Expression(x) == 0);
}

/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001557
    @verifies PPL-SPEC-001558
*/
static void
closed_geometry(void) {
  ppl_Polyhedron_t ph, copy, rebuilt, empty;
  ppl_const_Constraint_System_t borrowed;
  ppl_Constraint_System_t owned;
  ppl_Linear_Expression_t shift;
  ppl_Coefficient_t one;
  ppl_dimension_type dimension, removed = 1;
  mpz_t value;

  CHECK(ppl_new_C_Polyhedron_from_space_dimension(&ph, 1, 0) == 0);
  CHECK(ppl_Polyhedron_is_universe(ph) > 0);
  CHECK(ppl_Polyhedron_is_empty(ph) == 0);
  CHECK(ppl_Polyhedron_is_bounded(ph) == 0);
  CHECK(ppl_new_C_Polyhedron_from_space_dimension(&empty, 1, 1) == 0);
  CHECK(ppl_Polyhedron_is_empty(empty) > 0);
  CHECK(ppl_Polyhedron_contains_Polyhedron(ph, empty) > 0);
  CHECK(ppl_Polyhedron_contains_Polyhedron(empty, ph) == 0);

  /* The closed rational interval [1/2, 3/2]. */
  add_constraint(ph, 2, -1, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  add_constraint(ph, -2, 3, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  CHECK(ppl_Polyhedron_is_bounded(ph) > 0);
  CHECK(ppl_Polyhedron_is_topologically_closed(ph) > 0);
  check_bound(ph, 0, 1, 2, 1);
  check_bound(ph, 1, 3, 2, 1);
  CHECK(ppl_new_C_Polyhedron_from_C_Polyhedron(&copy, ph) == 0);
  CHECK(ppl_Polyhedron_equals_Polyhedron(ph, copy) > 0);

  /* A borrowed constraint system can construct an independent owner. */
  CHECK(ppl_Polyhedron_get_minimized_constraints(ph, &borrowed) == 0);
  CHECK(ppl_new_Constraint_System_from_Constraint_System(&owned, borrowed) == 0);
  CHECK(ppl_new_C_Polyhedron_from_Constraint_System(&rebuilt, owned) == 0);
  CHECK(ppl_delete_Constraint_System(owned) == 0);
  CHECK(ppl_Polyhedron_equals_Polyhedron(ph, rebuilt) > 0);
  CHECK(ppl_delete_Polyhedron(rebuilt) == 0);

  shift = expression(1, 1);
  mpz_init_set_ui(value, 1);
  CHECK(ppl_new_Coefficient_from_mpz_t(&one, value) == 0);
  CHECK(ppl_Polyhedron_affine_image(copy, 0, shift, one) == 0);
  check_bound(copy, 0, 3, 2, 1);
  check_bound(copy, 1, 5, 2, 1);
  check_bound(ph, 0, 1, 2, 1);
  CHECK(ppl_Polyhedron_equals_Polyhedron(ph, copy) == 0);
  CHECK(ppl_Polyhedron_affine_preimage(copy, 0, shift, one) == 0);
  CHECK(ppl_Polyhedron_equals_Polyhedron(ph, copy) > 0);
  CHECK(ppl_delete_Coefficient(one) == 0);
  CHECK(ppl_delete_Linear_Expression(shift) == 0);
  mpz_clear(value);

  /* Embedding leaves the new coordinate free; projection sets it to zero. */
  CHECK(ppl_Polyhedron_add_space_dimensions_and_embed(copy, 1) == 0);
  CHECK(ppl_Polyhedron_space_dimension(copy, &dimension) == 0);
  CHECK(dimension == 2);
  CHECK(ppl_Polyhedron_affine_dimension(copy, &dimension) == 0);
  CHECK(dimension == 2);
  CHECK(ppl_Polyhedron_constrains(copy, 1) == 0);
  CHECK(ppl_Polyhedron_remove_space_dimensions(copy, &removed, 1) == 0);
  CHECK(ppl_Polyhedron_equals_Polyhedron(ph, copy) > 0);
  CHECK(ppl_Polyhedron_add_space_dimensions_and_project(copy, 1) == 0);
  CHECK(ppl_Polyhedron_affine_dimension(copy, &dimension) == 0);
  CHECK(dimension == 1);
  CHECK(ppl_Polyhedron_constrains(copy, 1) > 0);
  CHECK(ppl_Polyhedron_remove_higher_space_dimensions(copy, 1) == 0);
  CHECK(ppl_Polyhedron_equals_Polyhedron(ph, copy) > 0);

  add_constraint(copy, 1, -1, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  CHECK(ppl_Polyhedron_strictly_contains_Polyhedron(ph, copy) > 0);
  CHECK(ppl_Polyhedron_contains_Polyhedron(copy, ph) == 0);
  CHECK(ppl_Polyhedron_is_disjoint_from_Polyhedron(ph, copy) == 0);
  CHECK(ppl_Polyhedron_intersection_assign(ph, copy) == 0);
  CHECK(ppl_Polyhedron_equals_Polyhedron(ph, copy) > 0);
  add_constraint(copy, 1, -2, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  CHECK(ppl_Polyhedron_equals_Polyhedron(copy, empty) > 0);
  CHECK(ppl_Polyhedron_is_disjoint_from_Polyhedron(ph, copy) > 0);
  CHECK(ppl_Polyhedron_OK(ph) > 0);
  CHECK(ppl_delete_Polyhedron(empty) == 0);
  CHECK(ppl_delete_Polyhedron(copy) == 0);
  CHECK(ppl_delete_Polyhedron(ph) == 0);
}

/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001559 */
static void
check_mapping(ppl_const_Polyhedron_t original, ppl_dimension_type* map,
              size_t map_size, ppl_dimension_type dimension,
              long x, long y, long z) {
  ppl_Polyhedron_t mapped, expected;
  ppl_Linear_Expression_t le;
  ppl_Coefficient_t c;
  ppl_Generator_t point;
  ppl_dimension_type i, actual_dimension;
  mpz_t value;

  CHECK(dimension <= 3);
  CHECK(ppl_new_C_Polyhedron_from_C_Polyhedron(&mapped, original) == 0);
  CHECK(ppl_Polyhedron_map_space_dimensions(mapped, map, map_size) == 0);
  CHECK(ppl_Polyhedron_space_dimension(mapped, &actual_dimension) == 0);
  CHECK(actual_dimension == dimension);
  CHECK(ppl_new_C_Polyhedron_from_space_dimension(&expected, dimension, 1) == 0);
  CHECK(ppl_new_Linear_Expression_with_dimension(&le, dimension) == 0);
  CHECK(ppl_new_Coefficient(&c) == 0);
  mpz_init(value);
  for (i = 0; i < dimension; ++i) {
    mpz_set_si(value, i == 0 ? x : (i == 1 ? y : z));
    CHECK(ppl_assign_Coefficient_from_mpz_t(c, value) == 0);
    CHECK(ppl_Linear_Expression_add_to_coefficient(le, i, c) == 0);
  }
  mpz_set_ui(value, 1);
  CHECK(ppl_assign_Coefficient_from_mpz_t(c, value) == 0);
  CHECK(ppl_new_Generator(&point, le, PPL_GENERATOR_TYPE_POINT, c) == 0);
  CHECK(ppl_Polyhedron_add_generator(expected, point) == 0);
  CHECK(ppl_Polyhedron_equals_Polyhedron(mapped, expected) > 0);
  CHECK(ppl_delete_Generator(point) == 0);
  CHECK(ppl_delete_Coefficient(c) == 0);
  CHECK(ppl_delete_Linear_Expression(le) == 0);
  mpz_clear(value);
  CHECK(ppl_delete_Polyhedron(expected) == 0);
  CHECK(ppl_delete_Polyhedron(mapped) == 0);
}

/*! @verifies PPL-SPEC-001559
*/
static void
dimension_mappings(void) {
  ppl_Polyhedron_t original;
  ppl_Linear_Expression_t le;
  ppl_Constraint_t c;
  ppl_Coefficient_t coefficient;
  ppl_dimension_type i, undefined, map[3] = { 0, 1, 2 };
  mpz_t value;

  /* Start at the point (1, 2, 3), so each coordinate move is observable. */
  CHECK(ppl_new_C_Polyhedron_from_space_dimension(&original, 3, 0) == 0);
  CHECK(ppl_new_Coefficient(&coefficient) == 0);
  mpz_init(value);
  for (i = 0; i < 3; ++i) {
    CHECK(ppl_new_Linear_Expression_with_dimension(&le, 3) == 0);
    mpz_set_ui(value, 1);
    CHECK(ppl_assign_Coefficient_from_mpz_t(coefficient, value) == 0);
    CHECK(ppl_Linear_Expression_add_to_coefficient(le, i, coefficient) == 0);
    mpz_set_si(value, -(long) i - 1);
    CHECK(ppl_assign_Coefficient_from_mpz_t(coefficient, value) == 0);
    CHECK(ppl_Linear_Expression_add_to_inhomogeneous(le, coefficient) == 0);
    CHECK(ppl_new_Constraint(&c, le, PPL_CONSTRAINT_TYPE_EQUAL) == 0);
    CHECK(ppl_Polyhedron_add_constraint(original, c) == 0);
    CHECK(ppl_delete_Constraint(c) == 0);
    CHECK(ppl_delete_Linear_Expression(le) == 0);
  }
  CHECK(ppl_delete_Coefficient(coefficient) == 0);
  mpz_clear(value);

  check_mapping(original, map, 3, 3, 1, 2, 3);
  map[0] = 2;
  map[2] = 0;
  check_mapping(original, map, 3, 3, 3, 2, 1);
  CHECK(ppl_not_a_dimension(&undefined) == 0);
  map[0] = undefined;
  map[1] = 0;
  map[2] = 1;
  check_mapping(original, map, 3, 2, 2, 3, 0);
  map[0] = 0;
  check_mapping(original, map, 1, 1, 1, 0, 0);
  map[0] = map[1] = map[2] = undefined;
  check_mapping(original, map, 3, 0, 0, 0, 0);
  CHECK(ppl_delete_Polyhedron(original) == 0);
}

/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001559 */
static void
check_complexity(ppl_const_Polyhedron_t closed, ppl_const_Polyhedron_t open,
                 int complexity) {
  ppl_Polyhedron_t copy;
  CHECK(ppl_new_NNC_Polyhedron_from_C_Polyhedron_with_complexity
        (&copy, closed, complexity) == 0);
  CHECK(ppl_Polyhedron_strictly_contains_Polyhedron(copy, open) > 0);
  CHECK(ppl_delete_Polyhedron(copy) == 0);
}

/*! @verifies PPL-SPEC-001516
    @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
*/
static void
open_geometry_and_errors(void) {
  ppl_Polyhedron_t open, closed, copy;
  ppl_Constraint_t strict, too_large;
  ppl_Linear_Expression_t le;

  /* Strict bounds distinguish an infimum/supremum from an attained optimum. */
  CHECK(ppl_new_NNC_Polyhedron_from_space_dimension(&open, 1, 0) == 0);
  add_constraint(open, 1, 0, PPL_CONSTRAINT_TYPE_GREATER_THAN);
  add_constraint(open, -1, 2, PPL_CONSTRAINT_TYPE_GREATER_THAN);
  CHECK(ppl_Polyhedron_is_topologically_closed(open) == 0);
  check_bound(open, 0, 0, 1, 0);
  check_bound(open, 1, 2, 1, 0);
  CHECK(ppl_new_NNC_Polyhedron_from_NNC_Polyhedron(&copy, open) == 0);
  CHECK(ppl_Polyhedron_topological_closure_assign(copy) == 0);
  CHECK(ppl_Polyhedron_is_topologically_closed(copy) > 0);
  CHECK(ppl_Polyhedron_strictly_contains_Polyhedron(copy, open) > 0);
  check_bound(copy, 0, 0, 1, 1);
  check_bound(copy, 1, 2, 1, 1);
  CHECK(ppl_new_C_Polyhedron_from_NNC_Polyhedron(&closed, copy) == 0);
  CHECK(ppl_delete_Polyhedron(copy) == 0);

  check_complexity(closed, open, (int) PPL_COMPLEXITY_CLASS_POLYNOMIAL);
  check_complexity(closed, open, (int) PPL_COMPLEXITY_CLASS_SIMPLEX);
  check_complexity(closed, open, (int) PPL_COMPLEXITY_CLASS_ANY);

  /* The callback and return code must agree for a rejected strict constraint. */
  strict = constraint(1, 0, PPL_CONSTRAINT_TYPE_GREATER_THAN);
  error_count = 0;
  CHECK(ppl_Polyhedron_add_constraint(closed, strict)
        == PPL_ERROR_INVALID_ARGUMENT);
  CHECK(error_count == 1 && error_code == PPL_ERROR_INVALID_ARGUMENT);
  CHECK(error_has_description);
  CHECK(ppl_delete_Constraint(strict) == 0);
  CHECK(ppl_Polyhedron_OK(closed) > 0);

  CHECK(ppl_new_Linear_Expression_with_dimension(&le, 2) == 0);
  CHECK(ppl_new_Constraint(&too_large, le, PPL_CONSTRAINT_TYPE_EQUAL) == 0);
  error_count = 0;
  CHECK(ppl_Polyhedron_add_constraint(open, too_large)
        == PPL_ERROR_INVALID_ARGUMENT);
  CHECK(error_count == 1 && error_code == PPL_ERROR_INVALID_ARGUMENT);
  CHECK(error_has_description);
  CHECK(ppl_delete_Constraint(too_large) == 0);
  CHECK(ppl_delete_Linear_Expression(le) == 0);
  CHECK(ppl_Polyhedron_OK(open) > 0);
  check_bound(open, 0, 0, 1, 0);
  CHECK(ppl_delete_Polyhedron(closed) == 0);
  CHECK(ppl_delete_Polyhedron(open) == 0);
}

/* @verifies PPL-SPEC-001516
   @verifies PPL-SPEC-001524
   @verifies PPL-SPEC-001526
   @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001555
   @verifies PPL-SPEC-001557
   @verifies PPL-SPEC-001558
   @verifies PPL-SPEC-001559 */
int
main(void) {
  CHECK(ppl_initialize() == 0);
  CHECK(ppl_set_error_handler(error_handler) == 0);
  closed_geometry();
  dimension_mappings();
  open_geometry_and_errors();
  CHECK(ppl_finalize() == 0);
  return 0;
}

#else

int
main(void) {
  return 77;
}

#endif
