/* Test convex domain operations through the C interface.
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

#if defined(PPL_TEST_Grid) || defined(PPL_TEST_Rational_Box) \
  || defined(PPL_TEST_BD_Shape_mpz_class) \
  || defined(PPL_TEST_BD_Shape_mpq_class) \
  || defined(PPL_TEST_Octagonal_Shape_mpz_class) \
  || defined(PPL_TEST_Octagonal_Shape_mpq_class) \
  || defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid) \
  || defined(PPL_TEST_Double_Box) || defined(PPL_TEST_BD_Shape_double) \
  || defined(PPL_TEST_Octagonal_Shape_double)

/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001555
   @verifies PPL-SPEC-001557 */
static const char* test_name;
/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001555
   @verifies PPL-SPEC-001557 */
static int error_code;
/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001555
   @verifies PPL-SPEC-001557 */
static unsigned error_count;

#define CHECK(condition)                                                \
  do {                                                                  \
    if (!(condition)) {                                                 \
      fprintf(stderr, "%s:%d: %s: %s\n", __FILE__, __LINE__,             \
              test_name, #condition);                                   \
      exit(1);                                                          \
    }                                                                   \
  } while (0)

#define OK(call) CHECK((call) == 0)

#define INVALID(call)                                                   \
  do {                                                                  \
    error_code = 0;                                                      \
    error_count = 0;                                                     \
    CHECK((call) == PPL_ERROR_INVALID_ARGUMENT);                          \
    CHECK(error_code == PPL_ERROR_INVALID_ARGUMENT && error_count == 1); \
  } while (0)

/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001555
   @verifies PPL-SPEC-001557 */
static void
record_error(enum ppl_enum_error_code code, const char* description) {
  CHECK(description != 0 && description[0] != '\0');
  error_code = code;
  ++error_count;
}

/* All ordinary fixtures have two dimensions, even if y does not occur. */
/* @verifies PPL-SPEC-001524 */
static ppl_Linear_Expression_t
expression(long x, long y, long constant) {
  ppl_Linear_Expression_t result;
  ppl_Coefficient_t coefficient;
  mpz_t integer;
  OK(ppl_new_Linear_Expression_with_dimension(&result, 2));
  mpz_init_set_si(integer, x);
  OK(ppl_new_Coefficient_from_mpz_t(&coefficient, integer));
  OK(ppl_Linear_Expression_add_to_coefficient(result, 0, coefficient));
  mpz_set_si(integer, y);
  OK(ppl_assign_Coefficient_from_mpz_t(coefficient, integer));
  OK(ppl_Linear_Expression_add_to_coefficient(result, 1, coefficient));
  mpz_set_si(integer, constant);
  OK(ppl_assign_Coefficient_from_mpz_t(coefficient, integer));
  OK(ppl_Linear_Expression_add_to_inhomogeneous(result, coefficient));
  OK(ppl_delete_Coefficient(coefficient));
  mpz_clear(integer);
  return result;
}

/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t
constraint(long x, long y, long constant,
           enum ppl_enum_Constraint_Type relation) {
  ppl_Linear_Expression_t expr;
  ppl_Constraint_t result;
  expr = expression(x, y, constant);
  OK(ppl_new_Constraint(&result, expr, relation));
  OK(ppl_delete_Linear_Expression(expr));
  return result;
}

/* @verifies PPL-SPEC-001530 */
static ppl_Congruence_t
congruence(long constant) {
  ppl_Linear_Expression_t expr;
  ppl_Congruence_t result;
  ppl_Coefficient_t modulus;
  mpz_t integer;
  expr = expression(1, 0, constant);
  mpz_init_set_si(integer, 2);
  OK(ppl_new_Coefficient_from_mpz_t(&modulus, integer));
  OK(ppl_new_Congruence(&result, expr, modulus));
  OK(ppl_delete_Coefficient(modulus));
  OK(ppl_delete_Linear_Expression(expr));
  mpz_clear(integer);
  return result;
}

/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t x_ge_zero;
/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t x_le_four;
/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t x_ge_two;
/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t x_le_one;
/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t y_ge_zero;
/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t y_le_four;
/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t y_ge_x;
/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t sum_le_four;
/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t x_eq_zero;
/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t invalid_dimension;
/* @verifies PPL-SPEC-001530 */
static ppl_Congruence_t even_x;
/* @verifies PPL-SPEC-001530 */
static ppl_Congruence_t odd_x;

#ifdef PPL_TEST_Grid
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001556
*/
static void
test_grid(void) {
  ppl_Grid_t empty, even, point, odd, saved;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "Grid";
  OK(ppl_new_Grid_from_space_dimension(&empty, 2, 1));
  CHECK(ppl_Grid_is_empty(empty) > 0);
  CHECK(ppl_Grid_is_universe(empty) == 0);
  OK(ppl_new_Grid_from_space_dimension(&even, 2, 0));
  CHECK(ppl_Grid_is_universe(even) > 0);
  OK(ppl_Grid_add_congruence(even, even_x));
  OK(ppl_new_Grid_from_Grid(&point, even));
  CHECK(ppl_Grid_equals_Grid(even, point) > 0);
  OK(ppl_Grid_add_constraint(point, x_eq_zero));
  CHECK(ppl_Grid_is_empty(point) == 0);
  CHECK(ppl_Grid_contains_Grid(even, point) > 0);
  CHECK(ppl_Grid_strictly_contains_Grid(even, point) > 0);
  CHECK(ppl_Grid_contains_Grid(point, even) == 0);
  CHECK(ppl_Grid_equals_Grid(even, point) == 0);
  OK(ppl_new_Grid_from_space_dimension(&odd, 2, 0));
  OK(ppl_Grid_add_congruence(odd, odd_x));
  CHECK(ppl_Grid_is_disjoint_from_Grid(even, odd) > 0);
  CHECK(ppl_Grid_is_disjoint_from_Grid(even, point) == 0);
  OK(ppl_new_Grid_from_Grid(&saved, point));
  OK(ppl_Grid_add_space_dimensions_and_embed(point, 1));
  OK(ppl_Grid_space_dimension(point, &dimension));
  CHECK(dimension == 3);
  OK(ppl_Grid_remove_space_dimensions(point, &removed, 1));
  OK(ppl_Grid_space_dimension(point, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_Grid_contains_Grid(even, point) > 0);
  CHECK(ppl_Grid_equals_Grid(point, saved) > 0);
  INVALID(ppl_Grid_add_constraint(point, invalid_dimension));
  INVALID(ppl_Grid_remove_space_dimensions(point, &removed, 1));
  CHECK(ppl_Grid_equals_Grid(point, saved) > 0);
  CHECK(ppl_Grid_OK(point) > 0);
  OK(ppl_Grid_intersection_assign(even, odd));
  CHECK(ppl_Grid_equals_Grid(even, empty) > 0);
  CHECK(ppl_Grid_is_empty(point) == 0);
  OK(ppl_delete_Grid(saved));
  OK(ppl_delete_Grid(odd));
  OK(ppl_delete_Grid(point));
  OK(ppl_delete_Grid(even));
  OK(ppl_delete_Grid(empty));
}

/* @verifies PPL-SPEC-001532 */
static ppl_Grid_Generator_t
grid_generator(long x, long y, enum ppl_enum_Grid_Generator_Type type,
               long denominator) {
  ppl_Grid_Generator_t result;
  ppl_Linear_Expression_t expr = expression(x, y, 0);
  ppl_Coefficient_t divisor;
  mpz_t value;
  mpz_init_set_si(value, denominator);
  OK(ppl_new_Coefficient_from_mpz_t(&divisor, value));
  OK(ppl_new_Grid_Generator(&result, expr, type, divisor));
  OK(ppl_delete_Coefficient(divisor));
  OK(ppl_delete_Linear_Expression(expr));
  mpz_clear(value);
  return result;
}

/* @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001557 */
static void
warm_grid(ppl_Grid_t grid, unsigned cache) {
  if (cache == 1) {
    ppl_const_Congruence_System_t borrowed;
    OK(ppl_Grid_get_minimized_congruences(grid, &borrowed));
  }
  else if (cache == 2) {
    ppl_const_Grid_Generator_System_t borrowed;
    OK(ppl_Grid_get_minimized_grid_generators(grid, &borrowed));
  }
}

/*! @verifies PPL-SPEC-001557 */
static void
test_grid_recycled_batches(void) {
  unsigned empty, cache;
  ppl_Grid_Generator_t origin, third, half, sixth, vertical;
  ppl_Grid_Generator_System_t seed;
  test_name = "Grid recycled batches";
  origin = grid_generator(0, 0, PPL_GRID_GENERATOR_TYPE_POINT, 1);
  third = grid_generator(1, 0, PPL_GRID_GENERATOR_TYPE_PARAMETER, 3);
  half = grid_generator(1, 0, PPL_GRID_GENERATOR_TYPE_PARAMETER, 2);
  sixth = grid_generator(1, 0, PPL_GRID_GENERATOR_TYPE_PARAMETER, 6);
  vertical = grid_generator(0, 1, PPL_GRID_GENERATOR_TYPE_LINE, 1);
  OK(ppl_new_Grid_Generator_System_from_Grid_Generator(&seed, origin));
  OK(ppl_Grid_Generator_System_insert_Grid_Generator(seed, third));
  OK(ppl_Grid_Generator_System_insert_Grid_Generator(seed, vertical));
  for (empty = 0; empty != 2; ++empty) {
    for (cache = 0; cache != 3; ++cache) {
      ppl_Grid_t target, expected;
      ppl_Congruence_System_t cgs;
      ppl_Grid_Generator_System_t gs;
      OK(ppl_new_Grid_from_space_dimension(&target, 2, empty));
      OK(ppl_new_Grid_from_space_dimension(&expected, 2, empty));
      OK(ppl_Grid_add_congruence(expected, even_x));
      warm_grid(target, cache);
      OK(ppl_new_Congruence_System_from_Congruence(&cgs, even_x));
      OK(ppl_Grid_add_recycled_congruences(target, cgs));
      OK(ppl_delete_Congruence_System(cgs));
      CHECK(ppl_Grid_equals_Grid(target, expected) > 0);
      OK(ppl_new_Congruence_System(&cgs));
      OK(ppl_Grid_add_recycled_congruences(target, cgs));
      OK(ppl_delete_Congruence_System(cgs));
      CHECK(ppl_Grid_equals_Grid(target, expected) > 0);
      CHECK(ppl_Grid_OK(target) > 0);
      OK(ppl_delete_Grid(target));
      OK(ppl_delete_Grid(expected));

      if (empty)
        OK(ppl_new_Grid_from_space_dimension(&target, 2, 1));
      else
        OK(ppl_new_Grid_from_Grid_Generator_System(&target, seed));
      warm_grid(target, cache);
      OK(ppl_new_Grid_Generator_System_from_Grid_Generator(&gs, origin));
      OK(ppl_Grid_Generator_System_insert_Grid_Generator(gs,
                                                      empty ? half : sixth));
      OK(ppl_Grid_Generator_System_insert_Grid_Generator(gs, vertical));
      OK(ppl_new_Grid_from_Grid_Generator_System(&expected, gs));
      OK(ppl_delete_Grid_Generator_System(gs));
      OK(ppl_new_Grid_Generator_System_from_Grid_Generator(&gs, origin));
      OK(ppl_Grid_Generator_System_insert_Grid_Generator(gs, half));
      OK(ppl_Grid_Generator_System_insert_Grid_Generator(gs, vertical));
      OK(ppl_Grid_add_recycled_grid_generators(target, gs));
      OK(ppl_delete_Grid_Generator_System(gs));
      CHECK(ppl_Grid_equals_Grid(target, expected) > 0);
      OK(ppl_new_Grid_Generator_System(&gs));
      OK(ppl_Grid_add_recycled_grid_generators(target, gs));
      OK(ppl_delete_Grid_Generator_System(gs));
      CHECK(ppl_Grid_equals_Grid(target, expected) > 0);
      CHECK(ppl_Grid_OK(target) > 0);
      OK(ppl_delete_Grid(expected));
      OK(ppl_delete_Grid(target));
    }
  }
  {
    ppl_Grid_t target, saved;
    ppl_Congruence_System_t cgs;
    ppl_Grid_Generator_System_t gs;
    OK(ppl_new_Grid_from_space_dimension(&target, 1, 0));
    OK(ppl_new_Grid_from_Grid(&saved, target));
    OK(ppl_new_Congruence_System_from_Congruence(&cgs, even_x));
    INVALID(ppl_Grid_add_recycled_congruences(target, cgs));
    OK(ppl_delete_Congruence_System(cgs));
    OK(ppl_new_Grid_Generator_System_from_Grid_Generator(&gs, origin));
    INVALID(ppl_Grid_add_recycled_grid_generators(target, gs));
    OK(ppl_delete_Grid_Generator_System(gs));
    CHECK(ppl_Grid_equals_Grid(target, saved) > 0);
    OK(ppl_delete_Grid(target));
    OK(ppl_delete_Grid(saved));
    OK(ppl_new_Grid_from_space_dimension(&target, 2, 1));
    OK(ppl_new_Grid_Generator_System_from_Grid_Generator(&gs, vertical));
    INVALID(ppl_Grid_add_recycled_grid_generators(target, gs));
    OK(ppl_delete_Grid_Generator_System(gs));
    CHECK(ppl_Grid_is_empty(target) > 0);
    OK(ppl_delete_Grid(target));
  }
  OK(ppl_delete_Grid_Generator_System(seed));
  OK(ppl_delete_Grid_Generator(vertical));
  OK(ppl_delete_Grid_Generator(sixth));
  OK(ppl_delete_Grid_Generator(half));
  OK(ppl_delete_Grid_Generator(third));
  OK(ppl_delete_Grid_Generator(origin));
}

#endif

#ifdef PPL_TEST_Rational_Box
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001556
*/
static void
test_rational_box(void) {
  ppl_Rational_Box_t empty, whole, right, left;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "Rational_Box";
  OK(ppl_new_Rational_Box_from_space_dimension(&empty, 2, 1));
  CHECK(ppl_Rational_Box_is_empty(empty) > 0);
  CHECK(ppl_Rational_Box_is_universe(empty) == 0);
  OK(ppl_new_Rational_Box_from_space_dimension(&whole, 2, 0));
  CHECK(ppl_Rational_Box_is_universe(whole) > 0);
  OK(ppl_Rational_Box_add_constraint(whole, x_ge_zero));
  OK(ppl_Rational_Box_add_constraint(whole, x_le_four));
  OK(ppl_new_Rational_Box_from_Rational_Box(&right, whole));
  CHECK(ppl_Rational_Box_equals_Rational_Box(whole, right) > 0);
  OK(ppl_Rational_Box_add_constraint(right, x_ge_two));
  CHECK(ppl_Rational_Box_contains_Rational_Box(whole, right) > 0);
  CHECK(ppl_Rational_Box_strictly_contains_Rational_Box(whole, right) > 0);
  CHECK(ppl_Rational_Box_contains_Rational_Box(right, whole) == 0);
  CHECK(ppl_Rational_Box_equals_Rational_Box(whole, right) == 0);
  OK(ppl_new_Rational_Box_from_Rational_Box(&left, whole));
  OK(ppl_Rational_Box_add_constraint(left, x_le_one));
  CHECK(ppl_Rational_Box_is_disjoint_from_Rational_Box(left, right) > 0);
  CHECK(ppl_Rational_Box_is_disjoint_from_Rational_Box(whole, right) == 0);
  OK(ppl_Rational_Box_intersection_assign(whole, right));
  CHECK(ppl_Rational_Box_equals_Rational_Box(whole, right) > 0);
  OK(ppl_Rational_Box_add_space_dimensions_and_embed(whole, 1));
  OK(ppl_Rational_Box_space_dimension(whole, &dimension));
  CHECK(dimension == 3);
  OK(ppl_Rational_Box_remove_space_dimensions(whole, &removed, 1));
  OK(ppl_Rational_Box_space_dimension(whole, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_Rational_Box_equals_Rational_Box(whole, right) > 0);
  INVALID(ppl_Rational_Box_add_constraint(whole, invalid_dimension));
  INVALID(ppl_Rational_Box_remove_space_dimensions(whole, &removed, 1));
  CHECK(ppl_Rational_Box_equals_Rational_Box(whole, right) > 0);
  CHECK(ppl_Rational_Box_OK(whole) > 0);
  OK(ppl_Rational_Box_intersection_assign(whole, left));
  CHECK(ppl_Rational_Box_equals_Rational_Box(whole, empty) > 0);
  CHECK(ppl_Rational_Box_is_empty(right) == 0);
  OK(ppl_delete_Rational_Box(left));
  OK(ppl_delete_Rational_Box(right));
  OK(ppl_delete_Rational_Box(whole));
  OK(ppl_delete_Rational_Box(empty));
}
#endif

#ifdef PPL_TEST_BD_Shape_mpz_class
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001556
*/
static void
test_bd_mpz(void) {
  ppl_BD_Shape_mpz_class_t empty, whole, right, left;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "BD_Shape_mpz_class";
  OK(ppl_new_BD_Shape_mpz_class_from_space_dimension(&empty, 2, 1));
  CHECK(ppl_BD_Shape_mpz_class_is_empty(empty) > 0);
  CHECK(ppl_BD_Shape_mpz_class_is_universe(empty) == 0);
  OK(ppl_new_BD_Shape_mpz_class_from_space_dimension(&whole, 2, 0));
  CHECK(ppl_BD_Shape_mpz_class_is_universe(whole) > 0);
  OK(ppl_BD_Shape_mpz_class_add_constraint(whole, x_ge_zero));
  OK(ppl_BD_Shape_mpz_class_add_constraint(whole, x_le_four));
  OK(ppl_BD_Shape_mpz_class_add_constraint(whole, y_ge_x));
  OK(ppl_BD_Shape_mpz_class_add_constraint(whole, y_le_four));
  OK(ppl_new_BD_Shape_mpz_class_from_BD_Shape_mpz_class(&right, whole));
  CHECK(ppl_BD_Shape_mpz_class_equals_BD_Shape_mpz_class(whole, right) > 0);
  OK(ppl_BD_Shape_mpz_class_add_constraint(right, x_ge_two));
  CHECK(ppl_BD_Shape_mpz_class_contains_BD_Shape_mpz_class(whole, right) > 0);
  CHECK(ppl_BD_Shape_mpz_class_strictly_contains_BD_Shape_mpz_class(whole, right) > 0);
  CHECK(ppl_BD_Shape_mpz_class_contains_BD_Shape_mpz_class(right, whole) == 0);
  CHECK(ppl_BD_Shape_mpz_class_equals_BD_Shape_mpz_class(whole, right) == 0);
  OK(ppl_new_BD_Shape_mpz_class_from_BD_Shape_mpz_class(&left, whole));
  OK(ppl_BD_Shape_mpz_class_add_constraint(left, x_le_one));
  CHECK(ppl_BD_Shape_mpz_class_is_disjoint_from_BD_Shape_mpz_class(left, right) > 0);
  CHECK(ppl_BD_Shape_mpz_class_is_disjoint_from_BD_Shape_mpz_class(whole, right) == 0);
  OK(ppl_BD_Shape_mpz_class_intersection_assign(whole, right));
  CHECK(ppl_BD_Shape_mpz_class_equals_BD_Shape_mpz_class(whole, right) > 0);
  OK(ppl_BD_Shape_mpz_class_add_space_dimensions_and_embed(whole, 1));
  OK(ppl_BD_Shape_mpz_class_space_dimension(whole, &dimension));
  CHECK(dimension == 3);
  OK(ppl_BD_Shape_mpz_class_remove_space_dimensions(whole, &removed, 1));
  OK(ppl_BD_Shape_mpz_class_space_dimension(whole, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_BD_Shape_mpz_class_equals_BD_Shape_mpz_class(whole, right) > 0);
  INVALID(ppl_BD_Shape_mpz_class_add_constraint(whole, invalid_dimension));
  INVALID(ppl_BD_Shape_mpz_class_remove_space_dimensions(whole, &removed, 1));
  CHECK(ppl_BD_Shape_mpz_class_equals_BD_Shape_mpz_class(whole, right) > 0);
  CHECK(ppl_BD_Shape_mpz_class_OK(whole) > 0);
  OK(ppl_BD_Shape_mpz_class_intersection_assign(whole, left));
  CHECK(ppl_BD_Shape_mpz_class_equals_BD_Shape_mpz_class(whole, empty) > 0);
  CHECK(ppl_BD_Shape_mpz_class_is_empty(right) == 0);
  OK(ppl_delete_BD_Shape_mpz_class(left));
  OK(ppl_delete_BD_Shape_mpz_class(right));
  OK(ppl_delete_BD_Shape_mpz_class(whole));
  OK(ppl_delete_BD_Shape_mpz_class(empty));
}
#endif

#ifdef PPL_TEST_BD_Shape_mpq_class
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001556
*/
static void
test_bd_mpq(void) {
  ppl_BD_Shape_mpq_class_t empty, whole, right, left;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "BD_Shape_mpq_class";
  OK(ppl_new_BD_Shape_mpq_class_from_space_dimension(&empty, 2, 1));
  CHECK(ppl_BD_Shape_mpq_class_is_empty(empty) > 0);
  CHECK(ppl_BD_Shape_mpq_class_is_universe(empty) == 0);
  OK(ppl_new_BD_Shape_mpq_class_from_space_dimension(&whole, 2, 0));
  CHECK(ppl_BD_Shape_mpq_class_is_universe(whole) > 0);
  OK(ppl_BD_Shape_mpq_class_add_constraint(whole, x_ge_zero));
  OK(ppl_BD_Shape_mpq_class_add_constraint(whole, x_le_four));
  OK(ppl_BD_Shape_mpq_class_add_constraint(whole, y_ge_x));
  OK(ppl_BD_Shape_mpq_class_add_constraint(whole, y_le_four));
  OK(ppl_new_BD_Shape_mpq_class_from_BD_Shape_mpq_class(&right, whole));
  CHECK(ppl_BD_Shape_mpq_class_equals_BD_Shape_mpq_class(whole, right) > 0);
  OK(ppl_BD_Shape_mpq_class_add_constraint(right, x_ge_two));
  CHECK(ppl_BD_Shape_mpq_class_contains_BD_Shape_mpq_class(whole, right) > 0);
  CHECK(ppl_BD_Shape_mpq_class_strictly_contains_BD_Shape_mpq_class(whole, right) > 0);
  CHECK(ppl_BD_Shape_mpq_class_contains_BD_Shape_mpq_class(right, whole) == 0);
  CHECK(ppl_BD_Shape_mpq_class_equals_BD_Shape_mpq_class(whole, right) == 0);
  OK(ppl_new_BD_Shape_mpq_class_from_BD_Shape_mpq_class(&left, whole));
  OK(ppl_BD_Shape_mpq_class_add_constraint(left, x_le_one));
  CHECK(ppl_BD_Shape_mpq_class_is_disjoint_from_BD_Shape_mpq_class(left, right) > 0);
  CHECK(ppl_BD_Shape_mpq_class_is_disjoint_from_BD_Shape_mpq_class(whole, right) == 0);
  OK(ppl_BD_Shape_mpq_class_intersection_assign(whole, right));
  CHECK(ppl_BD_Shape_mpq_class_equals_BD_Shape_mpq_class(whole, right) > 0);
  OK(ppl_BD_Shape_mpq_class_add_space_dimensions_and_embed(whole, 1));
  OK(ppl_BD_Shape_mpq_class_space_dimension(whole, &dimension));
  CHECK(dimension == 3);
  OK(ppl_BD_Shape_mpq_class_remove_space_dimensions(whole, &removed, 1));
  OK(ppl_BD_Shape_mpq_class_space_dimension(whole, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_BD_Shape_mpq_class_equals_BD_Shape_mpq_class(whole, right) > 0);
  INVALID(ppl_BD_Shape_mpq_class_add_constraint(whole, invalid_dimension));
  INVALID(ppl_BD_Shape_mpq_class_remove_space_dimensions(whole, &removed, 1));
  CHECK(ppl_BD_Shape_mpq_class_equals_BD_Shape_mpq_class(whole, right) > 0);
  CHECK(ppl_BD_Shape_mpq_class_OK(whole) > 0);
  OK(ppl_BD_Shape_mpq_class_intersection_assign(whole, left));
  CHECK(ppl_BD_Shape_mpq_class_equals_BD_Shape_mpq_class(whole, empty) > 0);
  CHECK(ppl_BD_Shape_mpq_class_is_empty(right) == 0);
  OK(ppl_delete_BD_Shape_mpq_class(left));
  OK(ppl_delete_BD_Shape_mpq_class(right));
  OK(ppl_delete_BD_Shape_mpq_class(whole));
  OK(ppl_delete_BD_Shape_mpq_class(empty));
}
#endif

#ifdef PPL_TEST_Octagonal_Shape_mpz_class
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001556
*/
static void
test_octagonal_mpz(void) {
  ppl_Octagonal_Shape_mpz_class_t empty, whole, right, left;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "Octagonal_Shape_mpz_class";
  OK(ppl_new_Octagonal_Shape_mpz_class_from_space_dimension(&empty, 2, 1));
  CHECK(ppl_Octagonal_Shape_mpz_class_is_empty(empty) > 0);
  CHECK(ppl_Octagonal_Shape_mpz_class_is_universe(empty) == 0);
  OK(ppl_new_Octagonal_Shape_mpz_class_from_space_dimension(&whole, 2, 0));
  CHECK(ppl_Octagonal_Shape_mpz_class_is_universe(whole) > 0);
  OK(ppl_Octagonal_Shape_mpz_class_add_constraint(whole, x_ge_zero));
  OK(ppl_Octagonal_Shape_mpz_class_add_constraint(whole, x_le_four));
  OK(ppl_Octagonal_Shape_mpz_class_add_constraint(whole, y_ge_zero));
  OK(ppl_Octagonal_Shape_mpz_class_add_constraint(whole, sum_le_four));
  OK(ppl_new_Octagonal_Shape_mpz_class_from_Octagonal_Shape_mpz_class(&right, whole));
  CHECK(ppl_Octagonal_Shape_mpz_class_equals_Octagonal_Shape_mpz_class(whole, right) > 0);
  OK(ppl_Octagonal_Shape_mpz_class_add_constraint(right, x_ge_two));
  CHECK(ppl_Octagonal_Shape_mpz_class_contains_Octagonal_Shape_mpz_class(whole, right) > 0);
  CHECK(ppl_Octagonal_Shape_mpz_class_strictly_contains_Octagonal_Shape_mpz_class(whole, right) > 0);
  CHECK(ppl_Octagonal_Shape_mpz_class_contains_Octagonal_Shape_mpz_class(right, whole) == 0);
  CHECK(ppl_Octagonal_Shape_mpz_class_equals_Octagonal_Shape_mpz_class(whole, right) == 0);
  OK(ppl_new_Octagonal_Shape_mpz_class_from_Octagonal_Shape_mpz_class(&left, whole));
  OK(ppl_Octagonal_Shape_mpz_class_add_constraint(left, x_le_one));
  CHECK(ppl_Octagonal_Shape_mpz_class_is_disjoint_from_Octagonal_Shape_mpz_class(left, right) > 0);
  CHECK(ppl_Octagonal_Shape_mpz_class_is_disjoint_from_Octagonal_Shape_mpz_class(whole, right) == 0);
  OK(ppl_Octagonal_Shape_mpz_class_intersection_assign(whole, right));
  CHECK(ppl_Octagonal_Shape_mpz_class_equals_Octagonal_Shape_mpz_class(whole, right) > 0);
  OK(ppl_Octagonal_Shape_mpz_class_add_space_dimensions_and_embed(whole, 1));
  OK(ppl_Octagonal_Shape_mpz_class_space_dimension(whole, &dimension));
  CHECK(dimension == 3);
  OK(ppl_Octagonal_Shape_mpz_class_remove_space_dimensions(whole, &removed, 1));
  OK(ppl_Octagonal_Shape_mpz_class_space_dimension(whole, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_Octagonal_Shape_mpz_class_equals_Octagonal_Shape_mpz_class(whole, right) > 0);
  INVALID(ppl_Octagonal_Shape_mpz_class_add_constraint(whole, invalid_dimension));
  INVALID(ppl_Octagonal_Shape_mpz_class_remove_space_dimensions(whole, &removed, 1));
  CHECK(ppl_Octagonal_Shape_mpz_class_equals_Octagonal_Shape_mpz_class(whole, right) > 0);
  CHECK(ppl_Octagonal_Shape_mpz_class_OK(whole) > 0);
  OK(ppl_Octagonal_Shape_mpz_class_intersection_assign(whole, left));
  CHECK(ppl_Octagonal_Shape_mpz_class_equals_Octagonal_Shape_mpz_class(whole, empty) > 0);
  CHECK(ppl_Octagonal_Shape_mpz_class_is_empty(right) == 0);
  OK(ppl_delete_Octagonal_Shape_mpz_class(left));
  OK(ppl_delete_Octagonal_Shape_mpz_class(right));
  OK(ppl_delete_Octagonal_Shape_mpz_class(whole));
  OK(ppl_delete_Octagonal_Shape_mpz_class(empty));
}
#endif

#ifdef PPL_TEST_Octagonal_Shape_mpq_class
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001556
*/
static void
test_octagonal_mpq(void) {
  ppl_Octagonal_Shape_mpq_class_t empty, whole, right, left;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "Octagonal_Shape_mpq_class";
  OK(ppl_new_Octagonal_Shape_mpq_class_from_space_dimension(&empty, 2, 1));
  CHECK(ppl_Octagonal_Shape_mpq_class_is_empty(empty) > 0);
  CHECK(ppl_Octagonal_Shape_mpq_class_is_universe(empty) == 0);
  OK(ppl_new_Octagonal_Shape_mpq_class_from_space_dimension(&whole, 2, 0));
  CHECK(ppl_Octagonal_Shape_mpq_class_is_universe(whole) > 0);
  OK(ppl_Octagonal_Shape_mpq_class_add_constraint(whole, x_ge_zero));
  OK(ppl_Octagonal_Shape_mpq_class_add_constraint(whole, x_le_four));
  OK(ppl_Octagonal_Shape_mpq_class_add_constraint(whole, y_ge_zero));
  OK(ppl_Octagonal_Shape_mpq_class_add_constraint(whole, sum_le_four));
  OK(ppl_new_Octagonal_Shape_mpq_class_from_Octagonal_Shape_mpq_class(&right, whole));
  CHECK(ppl_Octagonal_Shape_mpq_class_equals_Octagonal_Shape_mpq_class(whole, right) > 0);
  OK(ppl_Octagonal_Shape_mpq_class_add_constraint(right, x_ge_two));
  CHECK(ppl_Octagonal_Shape_mpq_class_contains_Octagonal_Shape_mpq_class(whole, right) > 0);
  CHECK(ppl_Octagonal_Shape_mpq_class_strictly_contains_Octagonal_Shape_mpq_class(whole, right) > 0);
  CHECK(ppl_Octagonal_Shape_mpq_class_contains_Octagonal_Shape_mpq_class(right, whole) == 0);
  CHECK(ppl_Octagonal_Shape_mpq_class_equals_Octagonal_Shape_mpq_class(whole, right) == 0);
  OK(ppl_new_Octagonal_Shape_mpq_class_from_Octagonal_Shape_mpq_class(&left, whole));
  OK(ppl_Octagonal_Shape_mpq_class_add_constraint(left, x_le_one));
  CHECK(ppl_Octagonal_Shape_mpq_class_is_disjoint_from_Octagonal_Shape_mpq_class(left, right) > 0);
  CHECK(ppl_Octagonal_Shape_mpq_class_is_disjoint_from_Octagonal_Shape_mpq_class(whole, right) == 0);
  OK(ppl_Octagonal_Shape_mpq_class_intersection_assign(whole, right));
  CHECK(ppl_Octagonal_Shape_mpq_class_equals_Octagonal_Shape_mpq_class(whole, right) > 0);
  OK(ppl_Octagonal_Shape_mpq_class_add_space_dimensions_and_embed(whole, 1));
  OK(ppl_Octagonal_Shape_mpq_class_space_dimension(whole, &dimension));
  CHECK(dimension == 3);
  OK(ppl_Octagonal_Shape_mpq_class_remove_space_dimensions(whole, &removed, 1));
  OK(ppl_Octagonal_Shape_mpq_class_space_dimension(whole, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_Octagonal_Shape_mpq_class_equals_Octagonal_Shape_mpq_class(whole, right) > 0);
  INVALID(ppl_Octagonal_Shape_mpq_class_add_constraint(whole, invalid_dimension));
  INVALID(ppl_Octagonal_Shape_mpq_class_remove_space_dimensions(whole, &removed, 1));
  CHECK(ppl_Octagonal_Shape_mpq_class_equals_Octagonal_Shape_mpq_class(whole, right) > 0);
  CHECK(ppl_Octagonal_Shape_mpq_class_OK(whole) > 0);
  OK(ppl_Octagonal_Shape_mpq_class_intersection_assign(whole, left));
  CHECK(ppl_Octagonal_Shape_mpq_class_equals_Octagonal_Shape_mpq_class(whole, empty) > 0);
  CHECK(ppl_Octagonal_Shape_mpq_class_is_empty(right) == 0);
  OK(ppl_delete_Octagonal_Shape_mpq_class(left));
  OK(ppl_delete_Octagonal_Shape_mpq_class(right));
  OK(ppl_delete_Octagonal_Shape_mpq_class(whole));
  OK(ppl_delete_Octagonal_Shape_mpq_class(empty));
}
#endif

#ifdef PPL_TEST_Double_Box
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001556
*/
static void
test_double_box(void) {
  ppl_Double_Box_t empty, whole, right, left;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "Double_Box";
  OK(ppl_new_Double_Box_from_space_dimension(&empty, 2, 1));
  CHECK(ppl_Double_Box_is_empty(empty) > 0);
  CHECK(ppl_Double_Box_is_universe(empty) == 0);
  OK(ppl_new_Double_Box_from_space_dimension(&whole, 2, 0));
  CHECK(ppl_Double_Box_is_universe(whole) > 0);
  OK(ppl_Double_Box_add_constraint(whole, x_ge_zero));
  OK(ppl_Double_Box_add_constraint(whole, x_le_four));
  OK(ppl_new_Double_Box_from_Double_Box(&right, whole));
  CHECK(ppl_Double_Box_equals_Double_Box(whole, right) > 0);
  OK(ppl_Double_Box_add_constraint(right, x_ge_two));
  CHECK(ppl_Double_Box_contains_Double_Box(whole, right) > 0);
  CHECK(ppl_Double_Box_strictly_contains_Double_Box(whole, right) > 0);
  CHECK(ppl_Double_Box_contains_Double_Box(right, whole) == 0);
  CHECK(ppl_Double_Box_equals_Double_Box(whole, right) == 0);
  OK(ppl_new_Double_Box_from_Double_Box(&left, whole));
  OK(ppl_Double_Box_add_constraint(left, x_le_one));
  CHECK(ppl_Double_Box_is_disjoint_from_Double_Box(left, right) > 0);
  CHECK(ppl_Double_Box_is_disjoint_from_Double_Box(whole, right) == 0);
  OK(ppl_Double_Box_intersection_assign(whole, right));
  CHECK(ppl_Double_Box_equals_Double_Box(whole, right) > 0);
  OK(ppl_Double_Box_add_space_dimensions_and_embed(whole, 1));
  OK(ppl_Double_Box_space_dimension(whole, &dimension));
  CHECK(dimension == 3);
  OK(ppl_Double_Box_remove_space_dimensions(whole, &removed, 1));
  OK(ppl_Double_Box_space_dimension(whole, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_Double_Box_equals_Double_Box(whole, right) > 0);
  INVALID(ppl_Double_Box_add_constraint(whole, invalid_dimension));
  INVALID(ppl_Double_Box_remove_space_dimensions(whole, &removed, 1));
  CHECK(ppl_Double_Box_equals_Double_Box(whole, right) > 0);
  CHECK(ppl_Double_Box_OK(whole) > 0);
  OK(ppl_Double_Box_intersection_assign(whole, left));
  CHECK(ppl_Double_Box_equals_Double_Box(whole, empty) > 0);
  CHECK(ppl_Double_Box_is_empty(right) == 0);
  OK(ppl_delete_Double_Box(left));
  OK(ppl_delete_Double_Box(right));
  OK(ppl_delete_Double_Box(whole));
  OK(ppl_delete_Double_Box(empty));
}
#endif

#ifdef PPL_TEST_BD_Shape_double
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001556
*/
static void
test_bd_double(void) {
  ppl_BD_Shape_double_t empty, whole, right, left;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "BD_Shape_double";
  OK(ppl_new_BD_Shape_double_from_space_dimension(&empty, 2, 1));
  CHECK(ppl_BD_Shape_double_is_empty(empty) > 0);
  CHECK(ppl_BD_Shape_double_is_universe(empty) == 0);
  OK(ppl_new_BD_Shape_double_from_space_dimension(&whole, 2, 0));
  CHECK(ppl_BD_Shape_double_is_universe(whole) > 0);
  OK(ppl_BD_Shape_double_add_constraint(whole, x_ge_zero));
  OK(ppl_BD_Shape_double_add_constraint(whole, x_le_four));
  OK(ppl_BD_Shape_double_add_constraint(whole, y_ge_x));
  OK(ppl_BD_Shape_double_add_constraint(whole, y_le_four));
  OK(ppl_new_BD_Shape_double_from_BD_Shape_double(&right, whole));
  CHECK(ppl_BD_Shape_double_equals_BD_Shape_double(whole, right) > 0);
  OK(ppl_BD_Shape_double_add_constraint(right, x_ge_two));
  CHECK(ppl_BD_Shape_double_contains_BD_Shape_double(whole, right) > 0);
  CHECK(ppl_BD_Shape_double_strictly_contains_BD_Shape_double(whole, right) > 0);
  CHECK(ppl_BD_Shape_double_contains_BD_Shape_double(right, whole) == 0);
  CHECK(ppl_BD_Shape_double_equals_BD_Shape_double(whole, right) == 0);
  OK(ppl_new_BD_Shape_double_from_BD_Shape_double(&left, whole));
  OK(ppl_BD_Shape_double_add_constraint(left, x_le_one));
  CHECK(ppl_BD_Shape_double_is_disjoint_from_BD_Shape_double(left, right) > 0);
  CHECK(ppl_BD_Shape_double_is_disjoint_from_BD_Shape_double(whole, right) == 0);
  OK(ppl_BD_Shape_double_intersection_assign(whole, right));
  CHECK(ppl_BD_Shape_double_equals_BD_Shape_double(whole, right) > 0);
  OK(ppl_BD_Shape_double_add_space_dimensions_and_embed(whole, 1));
  OK(ppl_BD_Shape_double_space_dimension(whole, &dimension));
  CHECK(dimension == 3);
  OK(ppl_BD_Shape_double_remove_space_dimensions(whole, &removed, 1));
  OK(ppl_BD_Shape_double_space_dimension(whole, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_BD_Shape_double_equals_BD_Shape_double(whole, right) > 0);
  INVALID(ppl_BD_Shape_double_add_constraint(whole, invalid_dimension));
  INVALID(ppl_BD_Shape_double_remove_space_dimensions(whole, &removed, 1));
  CHECK(ppl_BD_Shape_double_equals_BD_Shape_double(whole, right) > 0);
  CHECK(ppl_BD_Shape_double_OK(whole) > 0);
  OK(ppl_BD_Shape_double_intersection_assign(whole, left));
  CHECK(ppl_BD_Shape_double_equals_BD_Shape_double(whole, empty) > 0);
  CHECK(ppl_BD_Shape_double_is_empty(right) == 0);
  OK(ppl_delete_BD_Shape_double(left));
  OK(ppl_delete_BD_Shape_double(right));
  OK(ppl_delete_BD_Shape_double(whole));
  OK(ppl_delete_BD_Shape_double(empty));
}
#endif

#ifdef PPL_TEST_Octagonal_Shape_double
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001556
*/
static void
test_octagonal_double(void) {
  ppl_Octagonal_Shape_double_t empty, whole, right, left;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "Octagonal_Shape_double";
  OK(ppl_new_Octagonal_Shape_double_from_space_dimension(&empty, 2, 1));
  CHECK(ppl_Octagonal_Shape_double_is_empty(empty) > 0);
  CHECK(ppl_Octagonal_Shape_double_is_universe(empty) == 0);
  OK(ppl_new_Octagonal_Shape_double_from_space_dimension(&whole, 2, 0));
  CHECK(ppl_Octagonal_Shape_double_is_universe(whole) > 0);
  OK(ppl_Octagonal_Shape_double_add_constraint(whole, x_ge_zero));
  OK(ppl_Octagonal_Shape_double_add_constraint(whole, x_le_four));
  OK(ppl_Octagonal_Shape_double_add_constraint(whole, y_ge_zero));
  OK(ppl_Octagonal_Shape_double_add_constraint(whole, sum_le_four));
  OK(ppl_new_Octagonal_Shape_double_from_Octagonal_Shape_double(&right, whole));
  CHECK(ppl_Octagonal_Shape_double_equals_Octagonal_Shape_double(whole, right) > 0);
  OK(ppl_Octagonal_Shape_double_add_constraint(right, x_ge_two));
  CHECK(ppl_Octagonal_Shape_double_contains_Octagonal_Shape_double(whole, right) > 0);
  CHECK(ppl_Octagonal_Shape_double_strictly_contains_Octagonal_Shape_double(whole, right) > 0);
  CHECK(ppl_Octagonal_Shape_double_contains_Octagonal_Shape_double(right, whole) == 0);
  CHECK(ppl_Octagonal_Shape_double_equals_Octagonal_Shape_double(whole, right) == 0);
  OK(ppl_new_Octagonal_Shape_double_from_Octagonal_Shape_double(&left, whole));
  OK(ppl_Octagonal_Shape_double_add_constraint(left, x_le_one));
  CHECK(ppl_Octagonal_Shape_double_is_disjoint_from_Octagonal_Shape_double(left, right) > 0);
  CHECK(ppl_Octagonal_Shape_double_is_disjoint_from_Octagonal_Shape_double(whole, right) == 0);
  OK(ppl_Octagonal_Shape_double_intersection_assign(whole, right));
  CHECK(ppl_Octagonal_Shape_double_equals_Octagonal_Shape_double(whole, right) > 0);
  OK(ppl_Octagonal_Shape_double_add_space_dimensions_and_embed(whole, 1));
  OK(ppl_Octagonal_Shape_double_space_dimension(whole, &dimension));
  CHECK(dimension == 3);
  OK(ppl_Octagonal_Shape_double_remove_space_dimensions(whole, &removed, 1));
  OK(ppl_Octagonal_Shape_double_space_dimension(whole, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_Octagonal_Shape_double_equals_Octagonal_Shape_double(whole, right) > 0);
  INVALID(ppl_Octagonal_Shape_double_add_constraint(whole, invalid_dimension));
  INVALID(ppl_Octagonal_Shape_double_remove_space_dimensions(whole, &removed, 1));
  CHECK(ppl_Octagonal_Shape_double_equals_Octagonal_Shape_double(whole, right) > 0);
  CHECK(ppl_Octagonal_Shape_double_OK(whole) > 0);
  OK(ppl_Octagonal_Shape_double_intersection_assign(whole, left));
  CHECK(ppl_Octagonal_Shape_double_equals_Octagonal_Shape_double(whole, empty) > 0);
  CHECK(ppl_Octagonal_Shape_double_is_empty(right) == 0);
  OK(ppl_delete_Octagonal_Shape_double(left));
  OK(ppl_delete_Octagonal_Shape_double(right));
  OK(ppl_delete_Octagonal_Shape_double(whole));
  OK(ppl_delete_Octagonal_Shape_double(empty));
}
#endif

#ifdef PPL_TEST_Constraints_Product_C_Polyhedron_Grid
/*! @verifies PPL-SPEC-001554
    @verifies PPL-SPEC-001555
    @verifies PPL-SPEC-001557
*/
static void
test_product(void) {
  ppl_Constraints_Product_C_Polyhedron_Grid_t empty, bounded, point, odd, saved;
  ppl_dimension_type dimension;
  ppl_dimension_type removed = 2;
  test_name = "Constraints_Product_C_Polyhedron_Grid";
  OK(ppl_new_Constraints_Product_C_Polyhedron_Grid_from_space_dimension
     (&empty, 2, 1));
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_is_empty(empty) > 0);
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_is_universe(empty) == 0);
  OK(ppl_new_Constraints_Product_C_Polyhedron_Grid_from_space_dimension
     (&bounded, 2, 0));
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_is_universe(bounded) > 0);
  /* x is one of 0, 2, 4; y remains unrestricted. */
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_refine_with_constraint
     (bounded, x_ge_zero));
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_refine_with_constraint
     (bounded, x_le_four));
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_refine_with_congruence(bounded, even_x));
  OK(ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Constraints_Product_C_Polyhedron_Grid
     (&point, bounded));
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_equals_Constraints_Product_C_Polyhedron_Grid
        (bounded, point) > 0);
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_add_constraint(point, x_eq_zero));
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_strictly_contains_Constraints_Product_C_Polyhedron_Grid
        (bounded, point) > 0);
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_contains_Constraints_Product_C_Polyhedron_Grid
        (point, bounded) == 0);
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_equals_Constraints_Product_C_Polyhedron_Grid
        (bounded, point) == 0);
  OK(ppl_new_Constraints_Product_C_Polyhedron_Grid_from_space_dimension
     (&odd, 2, 0));
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_refine_with_congruence(odd, odd_x));
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_is_disjoint_from_Constraints_Product_C_Polyhedron_Grid
        (bounded, odd) > 0);
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_is_disjoint_from_Constraints_Product_C_Polyhedron_Grid
        (bounded, point) == 0);
  OK(ppl_new_Constraints_Product_C_Polyhedron_Grid_from_Constraints_Product_C_Polyhedron_Grid
     (&saved, point));
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_add_space_dimensions_and_embed
     (point, 1));
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_space_dimension(point, &dimension));
  CHECK(dimension == 3);
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_remove_space_dimensions
     (point, &removed, 1));
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_space_dimension(point, &dimension));
  CHECK(dimension == 2);
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_contains_Constraints_Product_C_Polyhedron_Grid
        (bounded, point) > 0);
  INVALID(ppl_Constraints_Product_C_Polyhedron_Grid_add_constraint
          (point, invalid_dimension));
  INVALID(ppl_Constraints_Product_C_Polyhedron_Grid_remove_space_dimensions
          (point, &removed, 1));
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_equals_Constraints_Product_C_Polyhedron_Grid
        (point, saved) > 0);
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_OK(point) > 0);
  OK(ppl_Constraints_Product_C_Polyhedron_Grid_intersection_assign(bounded, odd));
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_equals_Constraints_Product_C_Polyhedron_Grid
        (bounded, empty) > 0);
  CHECK(ppl_Constraints_Product_C_Polyhedron_Grid_is_empty(point) == 0);
  OK(ppl_delete_Constraints_Product_C_Polyhedron_Grid(saved));
  OK(ppl_delete_Constraints_Product_C_Polyhedron_Grid(odd));
  OK(ppl_delete_Constraints_Product_C_Polyhedron_Grid(point));
  OK(ppl_delete_Constraints_Product_C_Polyhedron_Grid(bounded));
  OK(ppl_delete_Constraints_Product_C_Polyhedron_Grid(empty));
}
#endif

/* @verifies PPL-SPEC-001524
   @verifies PPL-SPEC-001526
   @verifies PPL-SPEC-001530
   @verifies PPL-SPEC-001532
   @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001555
   @verifies PPL-SPEC-001556
   @verifies PPL-SPEC-001557 */
int
main(void) {
  ppl_Linear_Expression_t expr;
  ppl_Coefficient_t coefficient;
  mpz_t integer;
  test_name = "initialization";
  OK(ppl_initialize());
  OK(ppl_set_error_handler(record_error));
  x_ge_zero = constraint(1, 0, 0, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  x_le_four = constraint(-1, 0, 4, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  x_ge_two = constraint(1, 0, -2, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  x_le_one = constraint(-1, 0, 1, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  y_ge_zero = constraint(0, 1, 0, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  y_le_four = constraint(0, -1, 4, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  y_ge_x = constraint(-1, 1, 0, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  sum_le_four = constraint(-1, -1, 4, PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  x_eq_zero = constraint(1, 0, 0, PPL_CONSTRAINT_TYPE_EQUAL);
  even_x = congruence(0);
  odd_x = congruence(-1);

  /* A nonzero coefficient on z makes this invalid for a 2D object. */
  OK(ppl_new_Linear_Expression_with_dimension(&expr, 3));
  mpz_init_set_si(integer, 1);
  OK(ppl_new_Coefficient_from_mpz_t(&coefficient, integer));
  OK(ppl_Linear_Expression_add_to_coefficient(expr, 2, coefficient));
  OK(ppl_new_Constraint(&invalid_dimension, expr,
                        PPL_CONSTRAINT_TYPE_EQUAL));
  OK(ppl_delete_Linear_Expression(expr));
  OK(ppl_delete_Coefficient(coefficient));
  mpz_clear(integer);

#ifdef PPL_TEST_Grid
  test_grid();
  test_grid_recycled_batches();
#endif
#ifdef PPL_TEST_Rational_Box
  test_rational_box();
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  test_bd_mpz();
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  test_bd_mpq();
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  test_octagonal_mpz();
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  test_octagonal_mpq();
#endif
#ifdef PPL_TEST_Double_Box
  test_double_box();
#endif
#ifdef PPL_TEST_BD_Shape_double
  test_bd_double();
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  test_octagonal_double();
#endif
#ifdef PPL_TEST_Constraints_Product_C_Polyhedron_Grid
  test_product();
#endif

  test_name = "finalization";
  OK(ppl_delete_Congruence(odd_x));
  OK(ppl_delete_Congruence(even_x));
  OK(ppl_delete_Constraint(invalid_dimension));
  OK(ppl_delete_Constraint(x_eq_zero));
  OK(ppl_delete_Constraint(sum_le_four));
  OK(ppl_delete_Constraint(y_ge_x));
  OK(ppl_delete_Constraint(y_le_four));
  OK(ppl_delete_Constraint(y_ge_zero));
  OK(ppl_delete_Constraint(x_le_one));
  OK(ppl_delete_Constraint(x_ge_two));
  OK(ppl_delete_Constraint(x_le_four));
  OK(ppl_delete_Constraint(x_ge_zero));
  OK(ppl_finalize());
  return 0;
}

#else

int
main(void) {
  return 77;
}

#endif
