/* Test conversions between composite C interfaces.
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

#if defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid) || \
    defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid) || \
    defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron) || \
    defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron) || \
    defined(PPL_TEST_Pointset_Powerset_C_Polyhedron) || \
    defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron) || \
    defined(PPL_TEST_Pointset_Powerset_Grid)

#define CHECK(condition) do { \
  if (!(condition)) { \
    fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
    exit(1); \
  } \
} while (0)
#define OK(call) CHECK((call) == 0)

/* Literal point (2,4), independent of every conversion being tested. */
/* @verifies PPL-SPEC-001534 */
static ppl_Constraint_System_t
point_constraints(void) {
  ppl_Constraint_System_t cs;
  ppl_Linear_Expression_t expression;
  ppl_Coefficient_t coefficient;
  ppl_Constraint_t constraint;
  mpz_t integer;
  unsigned coordinate;
  OK(ppl_new_Constraint_System(&cs));
  mpz_init(integer);
  OK(ppl_new_Coefficient(&coefficient));
  for (coordinate = 0; coordinate != 2; ++coordinate) {
    OK(ppl_new_Linear_Expression_with_dimension(&expression, 2));
    mpz_set_si(integer, 1);
    OK(ppl_assign_Coefficient_from_mpz_t(coefficient, integer));
    OK(ppl_Linear_Expression_add_to_coefficient(expression, coordinate,
                                              coefficient));
    mpz_set_si(integer, coordinate == 0 ? -2 : -4);
    OK(ppl_assign_Coefficient_from_mpz_t(coefficient, integer));
    OK(ppl_Linear_Expression_add_to_inhomogeneous(expression, coefficient));
    OK(ppl_new_Constraint(&constraint, expression, PPL_CONSTRAINT_TYPE_EQUAL));
    OK(ppl_Constraint_System_insert_Constraint(cs, constraint));
    OK(ppl_delete_Constraint(constraint));
    OK(ppl_delete_Linear_Expression(expression));
  }
  OK(ppl_delete_Coefficient(coefficient));
  mpz_clear(integer);
  return cs;
}

/* Exercise plain construction and all complexity selections, then mutate
   the result and verify that the independently owned source is preserved. */
#define CONVERSION(Target, Source) do { \
  int empty, hint; \
  for (empty = 0; empty != 2; ++empty) { \
    for (hint = -1; hint != 3; ++hint) { \
      ppl_##Source##_t source, saved; \
      ppl_##Target##_t result, expected; \
      ppl_dimension_type dimension; \
      OK(ppl_new_##Source##_from_space_dimension(&source, 2, empty)); \
      OK(ppl_new_##Source##_from_space_dimension(&saved, 2, empty)); \
      OK(ppl_##Source##_refine_with_constraints(source, cs)); \
      OK(ppl_##Source##_refine_with_constraints(saved, cs)); \
      OK(ppl_new_##Target##_from_space_dimension(&expected, 2, empty)); \
      OK(ppl_##Target##_refine_with_constraints(expected, cs)); \
      if (hint < 0) { \
        OK(ppl_new_##Target##_from_##Source(&result, source)); \
      } else { \
        OK(ppl_new_##Target##_from_##Source##_with_complexity( \
          &result, source, complexity[hint])); \
      } \
      CHECK(ppl_##Target##_equals_##Target(result, expected) > 0); \
      OK(ppl_##Target##_space_dimension(result, &dimension)); \
      CHECK(dimension == 2); \
      OK(ppl_##Target##_refine_with_constraint(result, contradiction)); \
      CHECK(ppl_##Target##_is_empty(result) > 0); \
      CHECK(ppl_##Source##_equals_##Source(source, saved) > 0); \
      OK(ppl_delete_##Target(result)); \
      OK(ppl_delete_##Target(expected)); \
      OK(ppl_delete_##Source(source)); \
      OK(ppl_delete_##Source(saved)); \
    } \
  } \
} while (0)

/* @verifies PPL-SPEC-001534
   @verifies PPL-SPEC-001554 */
int
main(void) {
  ppl_Constraint_System_t cs;
  ppl_Constraint_t contradiction;
  unsigned complexity[3];
  OK(ppl_initialize());
  complexity[0] = PPL_COMPLEXITY_CLASS_POLYNOMIAL;
  complexity[1] = PPL_COMPLEXITY_CLASS_SIMPLEX;
  complexity[2] = PPL_COMPLEXITY_CLASS_ANY;
  cs = point_constraints();
  OK(ppl_new_Constraint_zero_dim_false(&contradiction));
#if defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid) && \
    defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid)
  CONVERSION(Constraints_Product_C_Polyhedron_Grid,
             Constraints_Product_C_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid) && \
    defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid)
  CONVERSION(Constraints_Product_C_Polyhedron_Grid,
             Constraints_Product_NNC_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid) && \
    defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron)
  CONVERSION(Constraints_Product_C_Polyhedron_Grid,
             Constraints_Product_Grid_C_Polyhedron);
#endif
#if defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid) && \
    defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron)
  CONVERSION(Constraints_Product_C_Polyhedron_Grid,
             Constraints_Product_Grid_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid) && \
    defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid)
  CONVERSION(Constraints_Product_NNC_Polyhedron_Grid,
             Constraints_Product_C_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid) && \
    defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid)
  CONVERSION(Constraints_Product_NNC_Polyhedron_Grid,
             Constraints_Product_NNC_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid) && \
    defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron)
  CONVERSION(Constraints_Product_NNC_Polyhedron_Grid,
             Constraints_Product_Grid_C_Polyhedron);
#endif
#if defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid) && \
    defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron)
  CONVERSION(Constraints_Product_NNC_Polyhedron_Grid,
             Constraints_Product_Grid_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid)
  CONVERSION(Constraints_Product_Grid_C_Polyhedron,
             Constraints_Product_C_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid)
  CONVERSION(Constraints_Product_Grid_C_Polyhedron,
             Constraints_Product_NNC_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron)
  CONVERSION(Constraints_Product_Grid_C_Polyhedron,
             Constraints_Product_Grid_C_Polyhedron);
#endif
#if defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron)
  CONVERSION(Constraints_Product_Grid_C_Polyhedron,
             Constraints_Product_Grid_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid)
  CONVERSION(Constraints_Product_Grid_NNC_Polyhedron,
             Constraints_Product_C_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid)
  CONVERSION(Constraints_Product_Grid_NNC_Polyhedron,
             Constraints_Product_NNC_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron)
  CONVERSION(Constraints_Product_Grid_NNC_Polyhedron,
             Constraints_Product_Grid_C_Polyhedron);
#endif
#if defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron)
  CONVERSION(Constraints_Product_Grid_NNC_Polyhedron,
             Constraints_Product_Grid_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid)
  CONVERSION(Pointset_Powerset_C_Polyhedron,
             Constraints_Product_C_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid)
  CONVERSION(Pointset_Powerset_C_Polyhedron,
             Constraints_Product_NNC_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron)
  CONVERSION(Pointset_Powerset_C_Polyhedron,
             Constraints_Product_Grid_C_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron)
  CONVERSION(Pointset_Powerset_C_Polyhedron,
             Constraints_Product_Grid_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron) && \
    defined(PPL_TEST_Pointset_Powerset_C_Polyhedron)
  CONVERSION(Pointset_Powerset_C_Polyhedron,
             Pointset_Powerset_C_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron) && \
    defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)
  CONVERSION(Pointset_Powerset_C_Polyhedron,
             Pointset_Powerset_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_C_Polyhedron) && \
    defined(PPL_TEST_Pointset_Powerset_Grid)
  CONVERSION(Pointset_Powerset_C_Polyhedron,
             Pointset_Powerset_Grid);
#endif
#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid)
  CONVERSION(Pointset_Powerset_NNC_Polyhedron,
             Constraints_Product_C_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid)
  CONVERSION(Pointset_Powerset_NNC_Polyhedron,
             Constraints_Product_NNC_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron)
  CONVERSION(Pointset_Powerset_NNC_Polyhedron,
             Constraints_Product_Grid_C_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron) && \
    defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron)
  CONVERSION(Pointset_Powerset_NNC_Polyhedron,
             Constraints_Product_Grid_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron) && \
    defined(PPL_TEST_Pointset_Powerset_C_Polyhedron)
  CONVERSION(Pointset_Powerset_NNC_Polyhedron,
             Pointset_Powerset_C_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron) && \
    defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)
  CONVERSION(Pointset_Powerset_NNC_Polyhedron,
             Pointset_Powerset_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron) && \
    defined(PPL_TEST_Pointset_Powerset_Grid)
  CONVERSION(Pointset_Powerset_NNC_Polyhedron,
             Pointset_Powerset_Grid);
#endif
#if defined(PPL_TEST_Pointset_Powerset_Grid) && \
    defined(PPL_TEST_Constraints_Product_C_Polyhedron_Grid)
  CONVERSION(Pointset_Powerset_Grid,
             Constraints_Product_C_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Pointset_Powerset_Grid) && \
    defined(PPL_TEST_Constraints_Product_NNC_Polyhedron_Grid)
  CONVERSION(Pointset_Powerset_Grid,
             Constraints_Product_NNC_Polyhedron_Grid);
#endif
#if defined(PPL_TEST_Pointset_Powerset_Grid) && \
    defined(PPL_TEST_Constraints_Product_Grid_C_Polyhedron)
  CONVERSION(Pointset_Powerset_Grid,
             Constraints_Product_Grid_C_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_Grid) && \
    defined(PPL_TEST_Constraints_Product_Grid_NNC_Polyhedron)
  CONVERSION(Pointset_Powerset_Grid,
             Constraints_Product_Grid_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_Grid) && \
    defined(PPL_TEST_Pointset_Powerset_C_Polyhedron)
  CONVERSION(Pointset_Powerset_Grid,
             Pointset_Powerset_C_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_Grid) && \
    defined(PPL_TEST_Pointset_Powerset_NNC_Polyhedron)
  CONVERSION(Pointset_Powerset_Grid,
             Pointset_Powerset_NNC_Polyhedron);
#endif
#if defined(PPL_TEST_Pointset_Powerset_Grid) && \
    defined(PPL_TEST_Pointset_Powerset_Grid)
  CONVERSION(Pointset_Powerset_Grid,
             Pointset_Powerset_Grid);
#endif
  OK(ppl_delete_Constraint(contradiction));
  OK(ppl_delete_Constraint_System(cs));
  OK(ppl_finalize());
  return 0;
}

#else
int
main(void) {
  return 77;
}
#endif
