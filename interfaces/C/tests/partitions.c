/* Test owned partition results in the C interface.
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

#if (defined(PPL_TEST_Polyhedron) \
     && defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)) \
  || (defined(PPL_TEST_Grid) && defined(PPL_TEST_Pointset_Powerset_Grid))

/* @verifies PPL-SPEC-001562 */
static const char* test_name;
/* @verifies PPL-SPEC-001562 */
static unsigned error_count;
/* @verifies PPL-SPEC-001562 */
static int error_code;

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
    error_count = 0;                                                     \
    error_code = 0;                                                      \
    CHECK((call) == PPL_ERROR_INVALID_ARGUMENT);                          \
    CHECK(error_count == 1 && error_code == PPL_ERROR_INVALID_ARGUMENT);  \
  } while (0)

/* @verifies PPL-SPEC-001562 */
static void
record_error(enum ppl_enum_error_code code, const char* description) {
  CHECK(description != 0 && description[0] != '\0');
  error_code = code;
  ++error_count;
}

/* @verifies PPL-SPEC-001523 */
static ppl_Coefficient_t
coefficient(long value) {
  ppl_Coefficient_t result;
  mpz_t integer;
  mpz_init_set_si(integer, value);
  OK(ppl_new_Coefficient_from_mpz_t(&result, integer));
  mpz_clear(integer);
  return result;
}

/* @verifies PPL-SPEC-001524 */
static ppl_Linear_Expression_t
expression(long a, long b) {
  ppl_Linear_Expression_t result;
  ppl_Coefficient_t c;
  OK(ppl_new_Linear_Expression_with_dimension(&result, 1));
  c = coefficient(a);
  OK(ppl_Linear_Expression_add_to_coefficient(result, 0, c));
  OK(ppl_delete_Coefficient(c));
  c = coefficient(b);
  OK(ppl_Linear_Expression_add_to_inhomogeneous(result, c));
  OK(ppl_delete_Coefficient(c));
  return result;
}

#if defined(PPL_TEST_Polyhedron) \
  && defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)

/* @verifies PPL-SPEC-001526 */
static ppl_Constraint_t
bound(long a, long b, int open) {
  ppl_Linear_Expression_t e;
  ppl_Constraint_t result;
  e = expression(a, b);
  OK(ppl_new_Constraint(&result, e,
                       open ? PPL_CONSTRAINT_TYPE_GREATER_THAN
                            : PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL));
  OK(ppl_delete_Linear_Expression(e));
  return result;
}

/* The accumulated union also checks that every returned disjunct is
   disjoint from the intersection and from all preceding disjuncts. */
/*! @verifies PPL-SPEC-001562
*/
static void
check_linear_partition(ppl_const_Polyhedron_t intersection,
                       ppl_const_Polyhedron_t original,
                       ppl_const_Pointset_Powerset_NNC_Polyhedron_t rest) {
  ppl_Pointset_Powerset_NNC_Polyhedron_t joined, expected, single;
  ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_t it, end;
  ppl_const_Polyhedron_t disjunct;
  OK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_NNC_Polyhedron
     (&joined, intersection));
  OK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_NNC_Polyhedron
     (&expected, original));
  OK(ppl_new_Pointset_Powerset_NNC_Polyhedron_const_iterator(&it));
  OK(ppl_new_Pointset_Powerset_NNC_Polyhedron_const_iterator(&end));
  OK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_begin(rest, it));
  OK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_end(rest, end));
  while (!ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_equal_test
         (it, end)) {
    OK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_dereference
       (it, &disjunct));
    OK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_NNC_Polyhedron
       (&single, disjunct));
    CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_is_disjoint_from_Pointset_Powerset_NNC_Polyhedron
          (joined, single) == 1);
    OK(ppl_Pointset_Powerset_NNC_Polyhedron_add_disjunct(joined, disjunct));
    OK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(single));
    OK(ppl_Pointset_Powerset_NNC_Polyhedron_const_iterator_increment(it));
  }
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_geometrically_equals_Pointset_Powerset_NNC_Polyhedron
        (joined, expected) == 1);
  OK(ppl_delete_Pointset_Powerset_NNC_Polyhedron_const_iterator(end));
  OK(ppl_delete_Pointset_Powerset_NNC_Polyhedron_const_iterator(it));
  OK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(expected));
  OK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(joined));
}

/* All generated linear-partition families exercise bounded intersections,
   disjoint inputs, empty inputs, unbounded complements, equal inputs, and
   zero-dimensional inputs.
   NNC polyhedra additionally exercise strict bounds. */
#define DEFINE_LINEAR_TEST(TYPE, CONSTRUCTOR, OPEN)                     \
static void                                                            \
test_##CONSTRUCTOR(void) {                                              \
  ppl_##TYPE##_t x, y, inters, expected, bad;                            \
  ppl_Polyhedron_t original, intersection;                              \
  ppl_Pointset_Powerset_NNC_Polyhedron_t rest, saved_rest;               \
  ppl_Constraint_t lower, upper;                                        \
  unsigned scenario;                                                   \
  test_name = #CONSTRUCTOR " linear partition";                        \
  for (scenario = 0; scenario != 12; ++scenario) {                       \
    OK(ppl_new_##CONSTRUCTOR##_from_space_dimension                     \
       (&x, scenario < 8 ? 1 : 0,                                      \
        scenario == 2 || (scenario >= 8 && (scenario & 1))));            \
    OK(ppl_new_##CONSTRUCTOR##_from_space_dimension                     \
       (&y, scenario < 8 ? 1 : 0,                                      \
        scenario == 3 || (scenario >= 8 && (scenario & 2))));            \
    if (scenario < 8 && scenario != 4) {                               \
      lower = bound(1, scenario == 1 ? -5 : -1, OPEN);                  \
      upper = bound(-1, scenario == 1 ? 6 : 3, OPEN);                   \
      OK(ppl_##TYPE##_add_constraint(x, lower));                        \
      OK(ppl_##TYPE##_add_constraint(x, upper));                        \
      OK(ppl_delete_Constraint(upper));                                \
      OK(ppl_delete_Constraint(lower));                                \
    }                                                                  \
    if (scenario < 8 && scenario != 5) {                               \
      lower = bound(1, scenario == 6 ? -1 : 0, OPEN);                   \
      upper = bound(-1, scenario == 6 ? 3 : 4, OPEN);                   \
      OK(ppl_##TYPE##_add_constraint(y, lower));                        \
      OK(ppl_##TYPE##_add_constraint(y, upper));                        \
      OK(ppl_delete_Constraint(upper));                                \
      OK(ppl_delete_Constraint(lower));                                \
    }                                                                  \
    OK(ppl_new_##CONSTRUCTOR##_from_##CONSTRUCTOR(&expected, x));       \
    OK(ppl_##TYPE##_intersection_assign(expected, y));                  \
    OK(ppl_new_NNC_Polyhedron_from_##CONSTRUCTOR(&original, y));         \
    if (scenario == 7) {                                               \
      OK(ppl_##TYPE##_linear_partition(x, x, &inters, &rest));           \
      OK(ppl_delete_##TYPE(expected));                                 \
      OK(ppl_new_##CONSTRUCTOR##_from_##CONSTRUCTOR(&expected, x));     \
      OK(ppl_delete_Polyhedron(original));                             \
      OK(ppl_new_NNC_Polyhedron_from_##CONSTRUCTOR(&original, x));       \
    }                                                                  \
    else                                                               \
      OK(ppl_##TYPE##_linear_partition(x, y, &inters, &rest));           \
    OK(ppl_delete_##TYPE(y));                                          \
    OK(ppl_delete_##TYPE(x));                                          \
    CHECK(ppl_##TYPE##_OK(inters) == 1);                                \
    CHECK(ppl_##TYPE##_equals_##TYPE(inters, expected) == 1);            \
    OK(ppl_new_NNC_Polyhedron_from_##CONSTRUCTOR(&intersection, inters));\
    OK(ppl_delete_##TYPE(inters));                                     \
    check_linear_partition(intersection, original, rest);              \
    OK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(rest));               \
    OK(ppl_delete_Polyhedron(intersection));                            \
    OK(ppl_delete_Polyhedron(original));                                \
    OK(ppl_delete_##TYPE(expected));                                   \
  }                                                                    \
  OK(ppl_new_##CONSTRUCTOR##_from_space_dimension(&x, 1, 0));            \
  OK(ppl_new_##CONSTRUCTOR##_from_space_dimension(&bad, 2, 0));          \
  OK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_space_dimension       \
     (&rest, 1, 1));                                                    \
  inters = x;                                                          \
  saved_rest = rest;                                                   \
  INVALID(ppl_##TYPE##_linear_partition(x, bad, &inters, &rest));        \
  CHECK(inters == x && rest == saved_rest);                             \
  INVALID(ppl_##TYPE##_linear_partition(bad, x, &inters, &rest));        \
  CHECK(inters == x && rest == saved_rest);                             \
  CHECK(ppl_##TYPE##_is_universe(x) == 1);                              \
  CHECK(ppl_Pointset_Powerset_NNC_Polyhedron_is_empty(rest) == 1);        \
  OK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(rest));                 \
  OK(ppl_delete_##TYPE(bad));                                          \
  OK(ppl_delete_##TYPE(x));                                            \
}

/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(Polyhedron, C_Polyhedron, 0)
/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(Polyhedron, NNC_Polyhedron, 1)
#ifdef PPL_TEST_Rational_Box
/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(Rational_Box, Rational_Box, 0)
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(BD_Shape_mpz_class, BD_Shape_mpz_class, 0)
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(BD_Shape_mpq_class, BD_Shape_mpq_class, 0)
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(Octagonal_Shape_mpz_class, Octagonal_Shape_mpz_class, 0)
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(Octagonal_Shape_mpq_class, Octagonal_Shape_mpq_class, 0)
#endif
#ifdef PPL_TEST_Double_Box
/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(Double_Box, Double_Box, 0)
#endif
#ifdef PPL_TEST_BD_Shape_double
/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(BD_Shape_double, BD_Shape_double, 0)
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
/* @verifies PPL-SPEC-001562 */
DEFINE_LINEAR_TEST(Octagonal_Shape_double, Octagonal_Shape_double, 0)
#endif

/*! @verifies PPL-SPEC-001516
    @verifies PPL-SPEC-001562
*/
static void
test_topology_mismatch(void) {
  ppl_Polyhedron_t closed, nnc, inters;
  ppl_Pointset_Powerset_NNC_Polyhedron_t rest, saved_rest;
  test_name = "Polyhedron topology mismatch";
  OK(ppl_new_C_Polyhedron_from_space_dimension(&closed, 1, 0));
  OK(ppl_new_NNC_Polyhedron_from_space_dimension(&nnc, 1, 0));
  OK(ppl_new_Pointset_Powerset_NNC_Polyhedron_from_space_dimension
     (&rest, 1, 1));
  inters = closed;
  saved_rest = rest;
  INVALID(ppl_Polyhedron_linear_partition(closed, nnc, &inters, &rest));
  CHECK(inters == closed && rest == saved_rest);
  INVALID(ppl_Polyhedron_linear_partition(nnc, closed, &inters, &rest));
  CHECK(inters == closed && rest == saved_rest);
  OK(ppl_delete_Pointset_Powerset_NNC_Polyhedron(rest));
  OK(ppl_delete_Polyhedron(nnc));
  OK(ppl_delete_Polyhedron(closed));
}

#endif

#if defined(PPL_TEST_Grid) && defined(PPL_TEST_Pointset_Powerset_Grid)

static ppl_Congruence_t
congruence(long modulus) {
  ppl_Linear_Expression_t e;
  ppl_Coefficient_t m;
  ppl_Congruence_t result;
  e = expression(1, 0);
  m = coefficient(modulus);
  OK(ppl_new_Congruence(&result, e, m));
  OK(ppl_delete_Coefficient(m));
  OK(ppl_delete_Linear_Expression(e));
  return result;
}

/*! @verifies PPL-SPEC-001562
*/
static void
test_approximate_partition(void) {
  ppl_Grid_t x, y, inters, expected, bad;
  ppl_Pointset_Powerset_Grid_t rest, saved_rest, joined, original, single;
  ppl_Pointset_Powerset_Grid_const_iterator_t it, end;
  ppl_const_Grid_t disjunct;
  ppl_Congruence_t even, integers;
  int finite;
  unsigned scenario;
  size_t size;
  test_name = "Grid approximate partition";
  even = congruence(2);
  integers = congruence(1);
  for (scenario = 0; scenario != 9; ++scenario) {
    OK(ppl_new_Grid_from_space_dimension
       (&x, scenario < 5 ? 1 : 0,
        scenario == 2 || (scenario >= 5 && ((scenario - 5) & 1))));
    OK(ppl_new_Grid_from_space_dimension
       (&y, scenario < 5 ? 1 : 0,
        scenario == 3 || (scenario >= 5 && ((scenario - 5) & 2))));
    if (scenario < 5)
      OK(ppl_Grid_add_congruence(x, even));
    if (scenario < 5 && scenario != 1)
      OK(ppl_Grid_add_congruence(y, integers));
    if (scenario == 4)
      OK(ppl_Grid_add_congruence(y, even));
    OK(ppl_new_Grid_from_Grid(&expected, x));
    OK(ppl_Grid_intersection_assign(expected, y));
    OK(ppl_new_Pointset_Powerset_Grid_from_Grid(&original, y));
    finite = -1;
    OK(ppl_Grid_approximate_partition(x, y, &inters, &rest, &finite));
    OK(ppl_delete_Grid(y));
    OK(ppl_delete_Grid(x));
    CHECK(finite == (scenario != 1));
    CHECK(ppl_Grid_OK(inters) == 1);
    CHECK(ppl_Grid_equals_Grid(inters, expected) == 1);
    OK(ppl_new_Pointset_Powerset_Grid_from_Grid(&joined, inters));
    OK(ppl_delete_Grid(inters));
    if (finite) {
      OK(ppl_new_Pointset_Powerset_Grid_const_iterator(&it));
      OK(ppl_new_Pointset_Powerset_Grid_const_iterator(&end));
      OK(ppl_Pointset_Powerset_Grid_const_iterator_begin(rest, it));
      OK(ppl_Pointset_Powerset_Grid_const_iterator_end(rest, end));
      while (!ppl_Pointset_Powerset_Grid_const_iterator_equal_test(it, end)) {
        OK(ppl_Pointset_Powerset_Grid_const_iterator_dereference
           (it, &disjunct));
        OK(ppl_new_Pointset_Powerset_Grid_from_Grid(&single, disjunct));
        CHECK(ppl_Pointset_Powerset_Grid_is_disjoint_from_Pointset_Powerset_Grid
              (joined, single) == 1);
        OK(ppl_Pointset_Powerset_Grid_add_disjunct(joined, disjunct));
        OK(ppl_delete_Pointset_Powerset_Grid(single));
        OK(ppl_Pointset_Powerset_Grid_const_iterator_increment(it));
      }
      OK(ppl_delete_Pointset_Powerset_Grid_const_iterator(end));
      OK(ppl_delete_Pointset_Powerset_Grid_const_iterator(it));
      CHECK(ppl_Pointset_Powerset_Grid_geometrically_equals_Pointset_Powerset_Grid
            (joined, original) == 1);
    }
    else {
      OK(ppl_Pointset_Powerset_Grid_size(rest, &size));
      CHECK(size == 1);
      CHECK(ppl_Pointset_Powerset_Grid_equals_Pointset_Powerset_Grid
            (rest, original) == 1);
    }
    OK(ppl_delete_Pointset_Powerset_Grid(joined));
    OK(ppl_delete_Pointset_Powerset_Grid(original));
    OK(ppl_delete_Pointset_Powerset_Grid(rest));
    OK(ppl_delete_Grid(expected));
  }
  OK(ppl_new_Grid_from_space_dimension(&x, 1, 0));
  OK(ppl_new_Grid_from_space_dimension(&bad, 2, 0));
  OK(ppl_new_Pointset_Powerset_Grid_from_space_dimension(&rest, 1, 1));
  inters = x;
  saved_rest = rest;
  finite = -1;
  INVALID(ppl_Grid_approximate_partition(x, bad, &inters, &rest, &finite));
  CHECK(inters == x && rest == saved_rest && finite == -1);
  INVALID(ppl_Grid_approximate_partition(bad, x, &inters, &rest, &finite));
  CHECK(inters == x && rest == saved_rest && finite == -1);
  OK(ppl_delete_Pointset_Powerset_Grid(rest));
  OK(ppl_delete_Grid(bad));
  OK(ppl_delete_Grid(x));
  OK(ppl_delete_Congruence(integers));
  OK(ppl_delete_Congruence(even));
}

/*! @verifies PPL-SPEC-001562
*/
static void
test_multiconstraint_approximate_partition(void) {
  ppl_Grid_t x, y, expected, inters, disjoint_inters;
  ppl_Pointset_Powerset_Grid_t rest, disjoint_rest, disjoint_expected;
  ppl_Linear_Expression_t e;
  ppl_Coefficient_t c;
  ppl_Constraint_t equality;
  ppl_dimension_type var;
  size_t size;
  int finite, disjoint_finite;
  test_name = "Grid multiconstraint approximate partition";
  OK(ppl_new_Grid_from_space_dimension(&x, 2, 0));
  OK(ppl_new_Grid_from_space_dimension(&y, 2, 0));
  for (var = 0; var != 2; ++var) {
    OK(ppl_new_Linear_Expression_with_dimension(&e, 2));
    c = coefficient(1);
    OK(ppl_Linear_Expression_add_to_coefficient(e, var, c));
    OK(ppl_delete_Coefficient(c));
    c = coefficient(-1 - (long) var);
    OK(ppl_Linear_Expression_add_to_inhomogeneous(e, c));
    OK(ppl_delete_Coefficient(c));
    OK(ppl_new_Constraint(&equality, e, PPL_CONSTRAINT_TYPE_EQUAL));
    OK(ppl_Grid_add_constraint(x, equality));
    OK(ppl_delete_Constraint(equality));
    OK(ppl_delete_Linear_Expression(e));
  }
  OK(ppl_new_Grid_from_Grid(&expected, x));
  OK(ppl_Grid_approximate_partition(x, y, &inters, &rest, &finite));
  /* Adding y == 3 makes the inputs disjoint.  The complete intersection
     must be empty and the partition finite, despite the first equality
     of x initially requiring a nonfinite partition. */
  OK(ppl_new_Linear_Expression_with_dimension(&e, 2));
  c = coefficient(1);
  OK(ppl_Linear_Expression_add_to_coefficient(e, 1, c));
  OK(ppl_delete_Coefficient(c));
  c = coefficient(-3);
  OK(ppl_Linear_Expression_add_to_inhomogeneous(e, c));
  OK(ppl_delete_Coefficient(c));
  OK(ppl_new_Constraint(&equality, e, PPL_CONSTRAINT_TYPE_EQUAL));
  OK(ppl_Grid_add_constraint(y, equality));
  OK(ppl_delete_Constraint(equality));
  OK(ppl_delete_Linear_Expression(e));
  OK(ppl_new_Pointset_Powerset_Grid_from_Grid(&disjoint_expected, y));
  OK(ppl_Grid_approximate_partition
     (x, y, &disjoint_inters, &disjoint_rest, &disjoint_finite));
  OK(ppl_delete_Grid(y));
  OK(ppl_delete_Grid(x));
  CHECK(finite == 0);
  CHECK(ppl_Grid_equals_Grid(inters, expected) == 1);
  OK(ppl_delete_Grid(inters));
  OK(ppl_delete_Grid(expected));
  OK(ppl_Pointset_Powerset_Grid_size(rest, &size));
  CHECK(size == 1);
  CHECK(ppl_Pointset_Powerset_Grid_is_universe(rest) == 1);
  OK(ppl_delete_Pointset_Powerset_Grid(rest));
  CHECK(disjoint_finite == 1);
  CHECK(ppl_Grid_is_empty(disjoint_inters) == 1);
  OK(ppl_delete_Grid(disjoint_inters));
  CHECK(ppl_Pointset_Powerset_Grid_equals_Pointset_Powerset_Grid
        (disjoint_rest, disjoint_expected) == 1);
  OK(ppl_delete_Pointset_Powerset_Grid(disjoint_rest));
  OK(ppl_delete_Pointset_Powerset_Grid(disjoint_expected));
}
#endif

/* @verifies PPL-SPEC-001516
   @verifies PPL-SPEC-001523
   @verifies PPL-SPEC-001524
   @verifies PPL-SPEC-001526
   @verifies PPL-SPEC-001562 */
int
main(void) {
  test_name = "initialization";
  OK(ppl_initialize());
  OK(ppl_set_error_handler(record_error));
#if defined(PPL_TEST_Polyhedron) \
  && defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)
  test_C_Polyhedron();
  test_NNC_Polyhedron();
  test_topology_mismatch();
#ifdef PPL_TEST_Rational_Box
  test_Rational_Box();
#endif
#ifdef PPL_TEST_BD_Shape_mpz_class
  test_BD_Shape_mpz_class();
#endif
#ifdef PPL_TEST_BD_Shape_mpq_class
  test_BD_Shape_mpq_class();
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpz_class
  test_Octagonal_Shape_mpz_class();
#endif
#ifdef PPL_TEST_Octagonal_Shape_mpq_class
  test_Octagonal_Shape_mpq_class();
#endif
#ifdef PPL_TEST_Double_Box
  test_Double_Box();
#endif
#ifdef PPL_TEST_BD_Shape_double
  test_BD_Shape_double();
#endif
#ifdef PPL_TEST_Octagonal_Shape_double
  test_Octagonal_Shape_double();
#endif
#endif
#if defined(PPL_TEST_Grid) && defined(PPL_TEST_Pointset_Powerset_Grid)
  test_approximate_partition();
  test_multiconstraint_approximate_partition();
#endif
  test_name = "finalization";
  OK(ppl_finalize());
  return 0;
}

#else

int
main(void) {
  return 77;
}

#endif
