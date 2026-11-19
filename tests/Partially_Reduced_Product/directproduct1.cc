/* Test Direct_Product<NNC_Polyhedron, Grid>.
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

#include "ppl_test.hh"

using namespace Parma_Polyhedra_Library::IO_Operators;
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/* @verifies PPL-SPEC-001433 */
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Direct_Product Product;

namespace {

// Universe product in 0 dimensions
/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001435
 * @verifies PPL-SPEC-001465
 */
bool
default_direct_product_is_zero_dimensional_universe() {
  Product dp1;

  Product dp2(0, UNIVERSE);

  bool ok = (dp1 == dp2);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok && dp1.OK() && dp2.OK();
}

// Empty product(dims, type)
/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001435
 * @verifies PPL-SPEC-001465
 */
bool
construct_empty_direct_product() {
  Product dp(3, EMPTY);

  bool ok = (dp.is_empty());

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok && dp.OK();
}

// Check equalities are not propagated between components
/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001435
 * @verifies PPL-SPEC-001442
 * @verifies PPL-SPEC-001465
 */
bool
direct_product_does_not_propagate_component_equalities() {
  Variable A(0);

  Product dp(3);

  dp.refine_with_constraint(A >= 7);
  dp.refine_with_constraint(A <= 7);

  DOMAIN1 known_result_d1(1);
  known_result_d1.add_constraint(A == 7);
  DOMAIN2 known_result_d2(1);

  bool ok = ((!dp.domain1().is_universe() && dp.domain2().is_universe())
             || (!dp.domain2().is_universe() && dp.domain1().is_universe()));

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok && dp.OK();
}

// Check emptiness is not propagated between components
/*!
 * @verifies PPL-SPEC-001379
 * @verifies PPL-SPEC-001435
 * @verifies PPL-SPEC-001442
 * @verifies PPL-SPEC-001465
 */
bool
direct_product_does_not_propagate_component_emptiness() {
  Variable A(0);

  Product dp(3);

  dp.refine_with_constraint(A >= 7);
  dp.refine_with_constraint(A <= 5);

  DOMAIN1 known_result_d1(1, EMPTY);
  DOMAIN2 known_result_d2(1);

  bool ok = ((dp.domain1().is_empty() && dp.domain2().is_universe())
             || (dp.domain2().is_empty() && dp.domain1().is_universe()));

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok && dp.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(default_direct_product_is_zero_dimensional_universe);
  DO_TEST(construct_empty_direct_product);
  DO_TEST(direct_product_does_not_propagate_component_equalities);
  DO_TEST(direct_product_does_not_propagate_component_emptiness);
END_MAIN
