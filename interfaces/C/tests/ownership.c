/* Test ownership and lifetimes of extracted C interface systems.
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

#if defined(PPL_TEST_Polyhedron) || defined(PPL_TEST_Grid) \
  || defined(PPL_TEST_Rational_Box) || defined(PPL_TEST_Double_Box) \
  || defined(PPL_TEST_BD_Shape_mpz_class) \
  || defined(PPL_TEST_BD_Shape_mpq_class) \
  || defined(PPL_TEST_BD_Shape_double) \
  || defined(PPL_TEST_Octagonal_Shape_mpz_class) \
  || defined(PPL_TEST_Octagonal_Shape_mpq_class) \
  || defined(PPL_TEST_Octagonal_Shape_double)

/* @verifies PPL-SPEC-001556 */
static const char* test_name;
/* @verifies PPL-SPEC-001556 */
static unsigned cases;

#define CHECK(condition)                                                \
  do {                                                                  \
    if (!(condition)) {                                                 \
      fprintf(stderr, "%s:%d: %s: %s\n", __FILE__, __LINE__,             \
              test_name, #condition);                                   \
      exit(1);                                                          \
    }                                                                   \
  } while (0)

#define OK(call) CHECK((call) == 0)

/* x == 1 and y == -2, both in a two-dimensional space. */
/* @verifies PPL-SPEC-001534 */
static ppl_Constraint_t point_constraints[2];
/* @verifies PPL-SPEC-001556 */
static ppl_Constraint_t lower_bound;
/* @verifies PPL-SPEC-001556 */
static ppl_Constraint_t upper_bound;

/* @verifies PPL-SPEC-001534 */
static void
initialize_point(void) {
  ppl_Linear_Expression_t expression;
  ppl_Coefficient_t coefficient;
  mpz_t value;
  unsigned i;
  mpz_init(value);
  OK(ppl_new_Coefficient(&coefficient));
  for (i = 0; i != 2; ++i) {
    ppl_Constraint_t* constraint
      = i == 0 ? &point_constraints[0] : &point_constraints[1];
    OK(ppl_new_Linear_Expression_with_dimension(&expression, 2));
    mpz_set_si(value, 1);
    OK(ppl_assign_Coefficient_from_mpz_t(coefficient, value));
    OK(ppl_Linear_Expression_add_to_coefficient(expression, i, coefficient));
    mpz_set_si(value, i == 0 ? -1 : 2);
    OK(ppl_assign_Coefficient_from_mpz_t(coefficient, value));
    OK(ppl_Linear_Expression_add_to_inhomogeneous(expression, coefficient));
    OK(ppl_new_Constraint(constraint, expression,
                          PPL_CONSTRAINT_TYPE_EQUAL));
    OK(ppl_delete_Linear_Expression(expression));
  }
  /* 0 <= x <= 4.  Equalities alone cannot detect accidental preservation
     of inequalities in a congruence extraction. */
  OK(ppl_new_Linear_Expression_with_dimension(&expression, 2));
  mpz_set_si(value, 1);
  OK(ppl_assign_Coefficient_from_mpz_t(coefficient, value));
  OK(ppl_Linear_Expression_add_to_coefficient(expression, 0, coefficient));
  OK(ppl_new_Constraint(&lower_bound, expression,
                        PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL));
  mpz_set_si(value, -2);
  OK(ppl_assign_Coefficient_from_mpz_t(coefficient, value));
  OK(ppl_Linear_Expression_add_to_coefficient(expression, 0, coefficient));
  mpz_set_si(value, 4);
  OK(ppl_assign_Coefficient_from_mpz_t(coefficient, value));
  OK(ppl_Linear_Expression_add_to_inhomogeneous(expression, coefficient));
  OK(ppl_new_Constraint(&upper_bound, expression,
                        PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL));
  OK(ppl_delete_Linear_Expression(expression));
  OK(ppl_delete_Coefficient(coefficient));
  mpz_clear(value);
}

/* Exercise elements and iterators while their owning system remains alive.
   Rebuilding a domain below checks the mathematical meaning independently
   of the chosen (possibly redundant) representation. */
#define DEFINE_INSPECT(SYSTEM)                                           \
static void                                                             \
inspect_##SYSTEM(ppl_const_##SYSTEM##_System_t system,                   \
                  ppl_dimension_type expected_dimension) {             \
  ppl_##SYSTEM##_System_const_iterator_t i, end;                         \
  ppl_const_##SYSTEM##_t element;                                        \
  ppl_dimension_type dimension;                                         \
  unsigned count = 0;                                                   \
  CHECK(ppl_##SYSTEM##_System_OK(system) > 0);                           \
  OK(ppl_##SYSTEM##_System_space_dimension(system, &dimension));         \
  CHECK(dimension == expected_dimension);                                \
  OK(ppl_new_##SYSTEM##_System_const_iterator(&i));                      \
  OK(ppl_new_##SYSTEM##_System_const_iterator(&end));                    \
  OK(ppl_##SYSTEM##_System_begin(system, i));                            \
  OK(ppl_##SYSTEM##_System_end(system, end));                            \
  while (ppl_##SYSTEM##_System_const_iterator_equal_test(i, end) == 0) { \
    OK(ppl_##SYSTEM##_System_const_iterator_dereference(i, &element));   \
    CHECK(ppl_##SYSTEM##_OK(element) > 0);                              \
    OK(ppl_##SYSTEM##_space_dimension(element, &dimension));             \
    CHECK(dimension <= expected_dimension);                              \
    CHECK(++count < 32);                                                 \
    OK(ppl_##SYSTEM##_System_const_iterator_increment(i));              \
  }                                                                     \
  CHECK(ppl_##SYSTEM##_System_const_iterator_equal_test(i, end) > 0);    \
  OK(ppl_delete_##SYSTEM##_System_const_iterator(end));                 \
  OK(ppl_delete_##SYSTEM##_System_const_iterator(i));                   \
}

/* @verifies PPL-SPEC-001527 */
DEFINE_INSPECT(Constraint)
/* @verifies PPL-SPEC-001531 */
DEFINE_INSPECT(Congruence)
#ifdef PPL_TEST_Polyhedron
/* @verifies PPL-SPEC-001529 */
DEFINE_INSPECT(Generator)
#endif
#ifdef PPL_TEST_Grid
/* @verifies PPL-SPEC-001533 */
DEFINE_INSPECT(Grid_Generator)
#endif

/* SOURCE distinguishes C_Polyhedron and NNC_Polyhedron, which share CLASS.
   Test empty, universe, singleton and affine-line fixtures.  In dimension
   zero only empty and universe are distinct.  Each representation expresses
   these fixtures exactly, including Grid's constraint approximation. */
#define INITIALIZE_SOURCE(CLASS, SOURCE)                                 \
  OK(ppl_new_##SOURCE##_from_space_dimension(&source, dimension,         \
                                              kind == 0));              \
  if (kind == 2) {                                                      \
    OK(ppl_##CLASS##_add_constraint(source, point_constraints[0]));      \
    OK(ppl_##CLASS##_add_constraint(source, point_constraints[1]));      \
  }                                                                     \
  else if (kind == 3) {                                                 \
    OK(ppl_##CLASS##_add_constraint(source, point_constraints[1]));      \
  }                                                                     \
  OK(ppl_new_##SOURCE##_from_##SOURCE(&expected, source))

#define CHECK_RESULT(CLASS, SOURCE, SYSTEM, HANDLE)                      \
  inspect_##SYSTEM(HANDLE, dimension);                                   \
  OK(ppl_new_##SOURCE##_from_##SYSTEM##_System(&rebuilt, HANDLE));       \
  CHECK(ppl_##CLASS##_equals_##CLASS(rebuilt, expected) > 0);            \
  OK(ppl_delete_##CLASS(rebuilt))

#define DEFINE_OWNED_TEST(CLASS, SOURCE, SYSTEM)                          \
static void                                                             \
test_owned_##SOURCE##_##SYSTEM(void) {                                   \
  ppl_##CLASS##_t source, expected, rebuilt;                             \
  ppl_##SYSTEM##_System_t first, minimized, second;                      \
  ppl_dimension_type dimension;                                         \
  unsigned kind;                                                        \
  test_name = #SOURCE " owned " #SYSTEM;                                 \
  for (dimension = 0; dimension <= 2; dimension += 2) {                   \
    for (kind = 0; kind < (dimension == 0 ? 2U : 4U); ++kind) {          \
      INITIALIZE_SOURCE(CLASS, SOURCE);                                 \
      OK(ppl_new_##SYSTEM##_System_from_##CLASS(&first, source));       \
      OK(ppl_new_##SYSTEM##_System_from_##CLASS##_minimized             \
         (&minimized, source));                                         \
      OK(ppl_new_##SYSTEM##_System_from_##CLASS(&second, source));      \
      CHECK(first != minimized && first != second && minimized != second); \
      OK(ppl_##CLASS##_add_space_dimensions_and_embed(source, 1));      \
      OK(ppl_delete_##CLASS(source));                                   \
      CHECK_RESULT(CLASS, SOURCE, SYSTEM, first);                        \
      OK(ppl_##SYSTEM##_System_clear(first));                           \
      OK(ppl_delete_##SYSTEM##_System(first));                          \
      CHECK_RESULT(CLASS, SOURCE, SYSTEM, minimized);                    \
      OK(ppl_delete_##SYSTEM##_System(minimized));                      \
      CHECK_RESULT(CLASS, SOURCE, SYSTEM, second);                       \
      OK(ppl_delete_##SYSTEM##_System(second));                         \
      OK(ppl_delete_##CLASS(expected));                                 \
      ++cases;                                                          \
    }                                                                   \
  }                                                                     \
}

/* Traverse a borrowed result directly, then explicitly copy it before any
   further operation on its owner.  Only the copies survive owner mutation.
   The second getter is allowed to invalidate the first borrowed result. */
#define DEFINE_BORROWED_TEST(CLASS, SOURCE, SYSTEM, METHOD)               \
static void                                                             \
test_borrowed_##SOURCE##_##SYSTEM(void) {                                \
  ppl_##CLASS##_t source, expected, rebuilt;                             \
  ppl_const_##SYSTEM##_System_t borrowed;                               \
  ppl_##SYSTEM##_System_t first, minimized;                             \
  ppl_dimension_type dimension;                                         \
  unsigned kind;                                                        \
  test_name = #SOURCE " borrowed " #SYSTEM;                              \
  for (dimension = 0; dimension <= 2; dimension += 2) {                   \
    for (kind = 0; kind < (dimension == 0 ? 2U : 4U); ++kind) {          \
      INITIALIZE_SOURCE(CLASS, SOURCE);                                 \
      OK(ppl_##CLASS##_get_##METHOD(source, &borrowed));                 \
      CHECK_RESULT(CLASS, SOURCE, SYSTEM, borrowed);                     \
      OK(ppl_new_##SYSTEM##_System_from_##SYSTEM##_System               \
         (&first, borrowed));                                           \
      OK(ppl_##CLASS##_get_minimized_##METHOD(source, &borrowed));       \
      CHECK_RESULT(CLASS, SOURCE, SYSTEM, borrowed);                     \
      OK(ppl_new_##SYSTEM##_System_from_##SYSTEM##_System               \
         (&minimized, borrowed));                                       \
      CHECK(first != minimized);                                        \
      OK(ppl_##CLASS##_add_space_dimensions_and_embed(source, 1));      \
      OK(ppl_delete_##CLASS(source));                                   \
      CHECK_RESULT(CLASS, SOURCE, SYSTEM, first);                        \
      OK(ppl_##SYSTEM##_System_clear(first));                           \
      OK(ppl_delete_##SYSTEM##_System(first));                          \
      CHECK_RESULT(CLASS, SOURCE, SYSTEM, minimized);                    \
      OK(ppl_delete_##SYSTEM##_System(minimized));                      \
      OK(ppl_delete_##CLASS(expected));                                 \
      ++cases;                                                          \
    }                                                                   \
  }                                                                     \
}

/* Congruences of a bounded segment describe its affine hull, not the
   segment.  Check that the equality survives while the bounds do not. */
#define DEFINE_AFFINE_HULL_TEST(CLASS, SOURCE)                            \
static void                                                             \
test_affine_hull_##SOURCE(void) {                                       \
  ppl_##CLASS##_t source, expected, rebuilt;                             \
  ppl_Congruence_System_t ordinary, minimized;                           \
  ppl_dimension_type dimension = 2;                                     \
  unsigned kind = 3;                                                    \
  test_name = #SOURCE " congruence affine hull";                          \
  INITIALIZE_SOURCE(CLASS, SOURCE);                                     \
  OK(ppl_##CLASS##_add_constraint(source, lower_bound));                \
  OK(ppl_##CLASS##_add_constraint(source, upper_bound));                \
  CHECK(ppl_##CLASS##_equals_##CLASS(source, expected) == 0);            \
  OK(ppl_new_Congruence_System_from_##CLASS(&ordinary, source));         \
  OK(ppl_new_Congruence_System_from_##CLASS##_minimized                  \
     (&minimized, source));                                             \
  OK(ppl_delete_##CLASS(source));                                       \
  CHECK_RESULT(CLASS, SOURCE, Congruence, ordinary);                     \
  OK(ppl_delete_Congruence_System(ordinary));                            \
  CHECK_RESULT(CLASS, SOURCE, Congruence, minimized);                    \
  OK(ppl_delete_Congruence_System(minimized));                           \
  OK(ppl_delete_##CLASS(expected));                                     \
  ++cases;                                                              \
}

#ifdef PPL_TEST_Polyhedron
/* @verifies PPL-SPEC-001556 */
DEFINE_AFFINE_HULL_TEST(Polyhedron, C_Polyhedron)
/* @verifies PPL-SPEC-001556 */
DEFINE_AFFINE_HULL_TEST(Polyhedron, NNC_Polyhedron)
/* @verifies PPL-SPEC-001556 */
DEFINE_OWNED_TEST(Polyhedron, C_Polyhedron, Congruence)
/* @verifies PPL-SPEC-001556 */
DEFINE_OWNED_TEST(Polyhedron, NNC_Polyhedron, Congruence)
/* @verifies PPL-SPEC-001556 */
DEFINE_BORROWED_TEST(Polyhedron, C_Polyhedron, Constraint, constraints)
/* @verifies PPL-SPEC-001556 */
DEFINE_BORROWED_TEST(Polyhedron, NNC_Polyhedron, Constraint, constraints)
/* @verifies PPL-SPEC-001556 */
DEFINE_BORROWED_TEST(Polyhedron, C_Polyhedron, Generator, generators)
/* @verifies PPL-SPEC-001556 */
DEFINE_BORROWED_TEST(Polyhedron, NNC_Polyhedron, Generator, generators)

/* Strict inequalities and closure points are specific to NNC polyhedra. */
#define DEFINE_STRICT_TEST(SYSTEM, METHOD)                               \
static void                                                             \
test_strict_##SYSTEM(void) {                                            \
  ppl_Polyhedron_t source, expected, rebuilt;                            \
  ppl_const_##SYSTEM##_System_t borrowed;                               \
  ppl_##SYSTEM##_System_t ordinary, minimized;                          \
  ppl_Linear_Expression_t expression;                                    \
  ppl_Constraint_t strict;                                              \
  ppl_dimension_type dimension = 2;                                     \
  test_name = "NNC_Polyhedron strict " #SYSTEM;                          \
  OK(ppl_new_NNC_Polyhedron_from_space_dimension(&source, 2, 0));        \
  OK(ppl_Polyhedron_add_constraint(source, point_constraints[1]));      \
  OK(ppl_new_Linear_Expression_from_Constraint(&expression, lower_bound)); \
  OK(ppl_new_Constraint(&strict, expression, PPL_CONSTRAINT_TYPE_GREATER_THAN)); \
  OK(ppl_Polyhedron_add_constraint(source, strict));                    \
  OK(ppl_delete_Constraint(strict));                                    \
  OK(ppl_delete_Linear_Expression(expression));                          \
  OK(ppl_new_Linear_Expression_from_Constraint(&expression, upper_bound)); \
  OK(ppl_new_Constraint(&strict, expression, PPL_CONSTRAINT_TYPE_GREATER_THAN)); \
  OK(ppl_Polyhedron_add_constraint(source, strict));                    \
  OK(ppl_delete_Constraint(strict));                                    \
  OK(ppl_delete_Linear_Expression(expression));                          \
  OK(ppl_new_NNC_Polyhedron_from_NNC_Polyhedron(&expected, source));     \
  OK(ppl_Polyhedron_get_##METHOD(source, &borrowed));                    \
  CHECK_RESULT(Polyhedron, NNC_Polyhedron, SYSTEM, borrowed);            \
  OK(ppl_new_##SYSTEM##_System_from_##SYSTEM##_System                   \
     (&ordinary, borrowed));                                            \
  OK(ppl_Polyhedron_get_minimized_##METHOD(source, &borrowed));          \
  CHECK_RESULT(Polyhedron, NNC_Polyhedron, SYSTEM, borrowed);            \
  OK(ppl_new_##SYSTEM##_System_from_##SYSTEM##_System                   \
     (&minimized, borrowed));                                           \
  OK(ppl_delete_Polyhedron(source));                                    \
  CHECK_RESULT(Polyhedron, NNC_Polyhedron, SYSTEM, ordinary);            \
  OK(ppl_delete_##SYSTEM##_System(ordinary));                           \
  CHECK_RESULT(Polyhedron, NNC_Polyhedron, SYSTEM, minimized);           \
  OK(ppl_delete_##SYSTEM##_System(minimized));                          \
  OK(ppl_delete_Polyhedron(expected));                                  \
  ++cases;                                                              \
}

/* @verifies PPL-SPEC-001556 */
DEFINE_STRICT_TEST(Constraint, constraints)
/* @verifies PPL-SPEC-001556 */
DEFINE_STRICT_TEST(Generator, generators)
#endif

#ifdef PPL_TEST_Grid
/* @verifies PPL-SPEC-001556 */
DEFINE_OWNED_TEST(Grid, Grid, Constraint)
/* @verifies PPL-SPEC-001556 */
DEFINE_BORROWED_TEST(Grid, Grid, Congruence, congruences)
/* @verifies PPL-SPEC-001556 */
DEFINE_BORROWED_TEST(Grid, Grid, Grid_Generator, grid_generators)

/* The affine hull loses proper congruences, while borrowed Grid systems
   retain them.  Exercise both contracts on the same non-convex grid. */
/* @verifies PPL-SPEC-001556 */
static void
test_grid_proper_congruence(void) {
  ppl_Grid_t source, expected, exact, rebuilt;
  ppl_Constraint_System_t ordinary, minimized;
  ppl_const_Congruence_System_t borrowed_congruences;
  ppl_Congruence_System_t congruences;
  ppl_const_Grid_Generator_System_t borrowed_generators;
  ppl_Grid_Generator_System_t generators;
  ppl_Linear_Expression_t expression;
  ppl_Coefficient_t coefficient;
  ppl_Congruence_t congruence;
  mpz_t value;
  ppl_dimension_type dimension = 2;
  unsigned kind = 3;
  test_name = "Grid proper congruence";
  INITIALIZE_SOURCE(Grid, Grid);
  OK(ppl_new_Linear_Expression_with_dimension(&expression, 2));
  mpz_init_set_si(value, 1);
  OK(ppl_new_Coefficient_from_mpz_t(&coefficient, value));
  OK(ppl_Linear_Expression_add_to_coefficient(expression, 0, coefficient));
  mpz_set_si(value, -1);
  OK(ppl_assign_Coefficient_from_mpz_t(coefficient, value));
  OK(ppl_Linear_Expression_add_to_inhomogeneous(expression, coefficient));
  mpz_set_si(value, 2);
  OK(ppl_assign_Coefficient_from_mpz_t(coefficient, value));
  OK(ppl_new_Congruence(&congruence, expression, coefficient));
  OK(ppl_Grid_add_congruence(source, congruence));
  OK(ppl_delete_Congruence(congruence));
  OK(ppl_delete_Coefficient(coefficient));
  OK(ppl_delete_Linear_Expression(expression));
  mpz_clear(value);
  OK(ppl_new_Grid_from_Grid(&exact, source));
  CHECK(ppl_Grid_equals_Grid(exact, expected) == 0);
  OK(ppl_new_Constraint_System_from_Grid(&ordinary, source));
  OK(ppl_new_Constraint_System_from_Grid_minimized(&minimized, source));
  OK(ppl_Grid_get_congruences(source, &borrowed_congruences));
  inspect_Congruence(borrowed_congruences, dimension);
  OK(ppl_new_Congruence_System_from_Congruence_System
     (&congruences, borrowed_congruences));
  OK(ppl_Grid_get_grid_generators(source, &borrowed_generators));
  inspect_Grid_Generator(borrowed_generators, dimension);
  OK(ppl_new_Grid_Generator_System_from_Grid_Generator_System
     (&generators, borrowed_generators));
  OK(ppl_Grid_add_space_dimensions_and_embed(source, 1));
  OK(ppl_delete_Grid(source));
  CHECK_RESULT(Grid, Grid, Constraint, ordinary);
  CHECK_RESULT(Grid, Grid, Constraint, minimized);
  OK(ppl_delete_Constraint_System(ordinary));
  OK(ppl_delete_Constraint_System(minimized));
  OK(ppl_delete_Grid(expected));
  expected = exact;
  CHECK_RESULT(Grid, Grid, Congruence, congruences);
  CHECK_RESULT(Grid, Grid, Grid_Generator, generators);
  OK(ppl_delete_Congruence_System(congruences));
  OK(ppl_delete_Grid_Generator_System(generators));
  OK(ppl_delete_Grid(expected));
  ++cases;
}
#endif

#define DEFINE_SHAPE_TESTS(CLASS)                                        \
  DEFINE_OWNED_TEST(CLASS, CLASS, Constraint)                             \
  DEFINE_OWNED_TEST(CLASS, CLASS, Congruence)                             \
  DEFINE_AFFINE_HULL_TEST(CLASS, CLASS)

#ifdef PPL_TEST_Rational_Box
/* @verifies PPL-SPEC-001556 */
DEFINE_SHAPE_TESTS(Rational_Box)
#endif
#ifdef PPL_TEST_Double_Box
/* @verifies PPL-SPEC-001556 */
DEFINE_SHAPE_TESTS(Double_Box)
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
/* @verifies PPL-SPEC-001556 */
DEFINE_SHAPE_TESTS(BD_Shape_mpz_class)
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
/* @verifies PPL-SPEC-001556 */
DEFINE_SHAPE_TESTS(BD_Shape_mpq_class)
#endif
#ifdef PPL_TEST_BD_Shape_double
/* @verifies PPL-SPEC-001556 */
DEFINE_SHAPE_TESTS(BD_Shape_double)
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
/* @verifies PPL-SPEC-001556 */
DEFINE_SHAPE_TESTS(Octagonal_Shape_mpz_class)
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
/* @verifies PPL-SPEC-001556 */
DEFINE_SHAPE_TESTS(Octagonal_Shape_mpq_class)
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
/* @verifies PPL-SPEC-001556 */
DEFINE_SHAPE_TESTS(Octagonal_Shape_double)
#endif

#define TEST_SHAPE(CLASS)                                                \
  test_owned_##CLASS##_Constraint();                                    \
  test_owned_##CLASS##_Congruence();                                    \
  test_affine_hull_##CLASS()

/* @verifies PPL-SPEC-001527
   @verifies PPL-SPEC-001529
   @verifies PPL-SPEC-001531
   @verifies PPL-SPEC-001533
   @verifies PPL-SPEC-001534
   @verifies PPL-SPEC-001556 */
int
main(void) {
  test_name = "initialization";
  OK(ppl_initialize());
  initialize_point();
#ifdef PPL_TEST_Polyhedron
  test_owned_C_Polyhedron_Congruence();
  test_owned_NNC_Polyhedron_Congruence();
  test_affine_hull_C_Polyhedron();
  test_affine_hull_NNC_Polyhedron();
  test_borrowed_C_Polyhedron_Constraint();
  test_borrowed_NNC_Polyhedron_Constraint();
  test_borrowed_C_Polyhedron_Generator();
  test_borrowed_NNC_Polyhedron_Generator();
  test_strict_Constraint();
  test_strict_Generator();
#endif
#ifdef PPL_TEST_Grid
  test_owned_Grid_Constraint();
  test_borrowed_Grid_Congruence();
  test_borrowed_Grid_Grid_Generator();
  test_grid_proper_congruence();
#endif
#ifdef PPL_TEST_Rational_Box
  TEST_SHAPE(Rational_Box);
#endif
#ifdef PPL_TEST_Double_Box
  TEST_SHAPE(Double_Box);
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  TEST_SHAPE(BD_Shape_mpz_class);
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  TEST_SHAPE(BD_Shape_mpq_class);
#endif
#ifdef PPL_TEST_BD_Shape_double
  TEST_SHAPE(BD_Shape_double);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  TEST_SHAPE(Octagonal_Shape_mpz_class);
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  TEST_SHAPE(Octagonal_Shape_mpq_class);
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  TEST_SHAPE(Octagonal_Shape_double);
#endif
  test_name = "finalization";
  OK(ppl_delete_Constraint(upper_bound));
  OK(ppl_delete_Constraint(lower_bound));
  OK(ppl_delete_Constraint(point_constraints[1]));
  OK(ppl_delete_Constraint(point_constraints[0]));
  OK(ppl_finalize());
  printf("Passed %u system ownership cases.\n", cases);
  return 0;
}

#else

int
main(void) {
  return 0;
}

#endif
