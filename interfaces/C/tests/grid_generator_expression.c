/* Test the C grid-generator to linear-expression conversion.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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

#define CHECK(condition)                                                \
  do {                                                                  \
    if (!(condition)) {                                                 \
      fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition);      \
      exit(1);                                                          \
    }                                                                   \
  } while (0)
#define OK(call) CHECK((call) == 0)

/* @verifies PPL-SPEC-001532 */
static void
check_conversion(enum ppl_enum_Grid_Generator_Type type) {
  ppl_Linear_Expression_t input, output;
  ppl_Grid_Generator_t generator;
  ppl_Coefficient_t coefficient;
  ppl_dimension_type dimension;
  mpz_t value;
  unsigned i;
  const long expected[3] = {6, -9, 0};

  mpz_init(value);
  OK(ppl_new_Coefficient(&coefficient));
  OK(ppl_new_Linear_Expression_with_dimension(&input, 3));
  for (i = 0; i != 3; ++i) {
    mpz_set_si(value, expected[i]);
    OK(ppl_assign_Coefficient_from_mpz_t(coefficient, value));
    OK(ppl_Linear_Expression_add_to_coefficient(input, i, coefficient));
  }
  mpz_set_si(value, 5);
  OK(ppl_assign_Coefficient_from_mpz_t(coefficient, value));
  OK(ppl_new_Grid_Generator(&generator, input, type, coefficient));
  OK(ppl_new_Linear_Expression_from_Grid_Generator(&output, generator));
  CHECK(ppl_Linear_Expression_OK(output) > 0);
  OK(ppl_Linear_Expression_space_dimension(output, &dimension));
  CHECK(dimension == 3);
  if (type != PPL_GRID_GENERATOR_TYPE_LINE) {
    OK(ppl_Grid_Generator_divisor(generator, coefficient));
    OK(ppl_Coefficient_to_mpz_t(coefficient, value));
    CHECK(mpz_cmp_ui(value, 5) == 0);
  }
  for (i = 0; i != 3; ++i) {
    /* Lines normalize their direction independently of the divisor.
       Points and parameters retain the numerator rather than dividing it. */
    const long normalized = type == PPL_GRID_GENERATOR_TYPE_LINE
      ? expected[i] / 3 : expected[i];
    OK(ppl_Grid_Generator_coefficient(generator, i, coefficient));
    OK(ppl_Coefficient_to_mpz_t(coefficient, value));
    CHECK(mpz_cmp_si(value, normalized) == 0);
    OK(ppl_Linear_Expression_coefficient(output, i, coefficient));
    OK(ppl_Coefficient_to_mpz_t(coefficient, value));
    CHECK(mpz_cmp_si(value, normalized) == 0);
  }
  OK(ppl_Linear_Expression_inhomogeneous_term(output, coefficient));
  OK(ppl_Coefficient_to_mpz_t(coefficient, value));
  CHECK(mpz_sgn(value) == 0);

  /* The converted expression owns its storage and survives both sources. */
  OK(ppl_delete_Grid_Generator(generator));
  OK(ppl_delete_Linear_Expression(input));
  OK(ppl_Linear_Expression_coefficient(output, 1, coefficient));
  OK(ppl_Coefficient_to_mpz_t(coefficient, value));
  CHECK(mpz_cmp_si(value, type == PPL_GRID_GENERATOR_TYPE_LINE ? -3 : -9)
        == 0);
  OK(ppl_delete_Linear_Expression(output));
  OK(ppl_delete_Coefficient(coefficient));
  mpz_clear(value);
}

/* @verifies PPL-SPEC-001532 */
static void
check_zero_dim_point(void) {
  ppl_Grid_Generator_t generator;
  ppl_Linear_Expression_t output;
  ppl_dimension_type dimension;
  OK(ppl_new_Grid_Generator_zero_dim_point(&generator));
  OK(ppl_new_Linear_Expression_from_Grid_Generator(&output, generator));
  OK(ppl_delete_Grid_Generator(generator));
  CHECK(ppl_Linear_Expression_OK(output) > 0);
  OK(ppl_Linear_Expression_space_dimension(output, &dimension));
  CHECK(dimension == 0);
  CHECK(ppl_Linear_Expression_is_zero(output) > 0);
  OK(ppl_delete_Linear_Expression(output));
}

/* @verifies PPL-SPEC-001532 */
int
main(void) {
  OK(ppl_initialize());
  check_conversion(PPL_GRID_GENERATOR_TYPE_POINT);
  check_conversion(PPL_GRID_GENERATOR_TYPE_PARAMETER);
  check_conversion(PPL_GRID_GENERATOR_TYPE_LINE);
  check_zero_dim_point();
  OK(ppl_finalize());
  return 0;
}
