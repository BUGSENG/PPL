/* Test refine_with_congruence() and refine_with_congruences()..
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
#define REVERSED_TEST
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001448
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// Refine with an equality congruence.
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_zero_modulus_coordinate_equality() {
  Variable A(0);

  Product prp(1);
  prp.refine_with_congruence((A == 0) / 0);

  DOMAIN2 gr(1);
  gr.refine_with_congruence((A == 0) / 0);
  Product known_result(gr);

  bool ok = (prp == known_result);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok && prp.OK();
}

// Refine with a proper congruence.
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_proper_coordinate_period() {
  Variable A(0);

  Product prp(1);
  prp.refine_with_congruence((A %= 0) / 4);

  DOMAIN2 gr(1);
  gr.refine_with_congruence((A %= 0) / 4);
  Product known_result(gr);

  bool ok = (prp == known_result);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok && prp.OK();
}

// Refine with congruences.
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_rational_period_and_sum_equality() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((2*A %= 1) / 4);
  cgs.insert((A + B %= 1) / 0);

  Product prp(2);
  prp.refine_with_congruences(cgs);

  DOMAIN2 gr(2);
  gr.refine_with_congruences(cgs);
  Product known_result(gr);

  bool ok = (prp == known_result);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok && prp.OK();
}

// Universe product with 0 dimensions.
/*!
 * @verifies PPL-SPEC-001448
 */
bool
false_constant_congruence_empties_zero_dimensional_product() {

  Product prp(0);
  prp.refine_with_congruence((Linear_Expression(0) == 1) / 2);

  Product known_result(0, EMPTY);

  bool ok = (prp == known_result);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok && prp.OK();
}

// Empty product with 0 dimensions.
/*!
 * @verifies PPL-SPEC-001448
 */
bool
true_congruence_preserves_zero_dimensional_empty_product() {

  Product prp(0, EMPTY);
  prp.refine_with_congruence((Linear_Expression(0) == 0) / 0);

  Product known_result(0, EMPTY);

  bool ok = (prp == known_result);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok && prp.OK();
}

// refine_with_congruences
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_independent_even_coordinate_congruences() {

  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert((B == 0) / 2);

  Product dp(2);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  dp.refine_with_congruences(cgs);

  Product known_dp(2);
  known_dp.refine_with_congruence((A %= 0) / 2);
  known_dp.refine_with_congruence((B == 0) / 2);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// refine_with_congruences
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_even_period_and_sum_equality() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert(A + B == 0);

  Product prp(2);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  prp.refine_with_congruences(cgs);
  bool ok = !prp.is_empty();

  Product known_prp(2);
  known_prp.refine_with_congruence((A %= 0) / 2);
  known_prp.refine_with_constraint(A + B == 0);

  ok = ok && (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// refine_with_congruences
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_coupled_even_period() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A + B %= 0) / 2);

  Product prp(2);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  prp.refine_with_congruences(cgs);

  Product known_prp(2);
  known_prp.refine_with_congruence((A + B %= 0) / 2);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// refine_with_congruences
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_even_period_and_difference_equality() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((B %= 0) / 2);
  cgs.insert(A - B == 0);

  Product prp(2);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  prp.refine_with_congruences(cgs);
  bool ok = !prp.is_empty();

  Product known_prp(2);
  known_prp.refine_with_congruence((B %= 0) / 2);
  known_prp.refine_with_constraint(A - B == 0);

  ok = ok &&(prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(refine_product_with_zero_modulus_coordinate_equality);
  DO_TEST(refine_product_with_proper_coordinate_period);
  DO_TEST(refine_product_with_rational_period_and_sum_equality);
  DO_TEST(false_constant_congruence_empties_zero_dimensional_product);
  DO_TEST(true_congruence_preserves_zero_dimensional_empty_product);
  DO_TEST(refine_product_with_independent_even_coordinate_congruences);
  DO_TEST(refine_product_with_even_period_and_sum_equality);
  DO_TEST(refine_product_with_coupled_even_period);
  DO_TEST(refine_product_with_even_period_and_difference_equality);
END_MAIN
