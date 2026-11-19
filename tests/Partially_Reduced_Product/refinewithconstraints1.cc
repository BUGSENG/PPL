/* Test refine_with_constraint() and refine_with_constraints()..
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

// Refine with an equality constraint.
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_coordinate_equality() {
  Variable A(0);

  Product prp(1);
  prp.refine_with_constraint(A == 0);

  DOMAIN2 gr(1);
  gr.refine_with_constraint(A == 0);
  Product known_result(gr);

  bool ok = (prp == known_result);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok && prp.OK();
}

// Refine with a proper constraint.
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_coordinate_lower_bound() {
  Variable A(0);

  Product prp(1);
  prp.refine_with_constraint(A >= 4);

  DOMAIN1 ph(1);
  ph.refine_with_constraint(A >= 4);
  Product known_result(ph);

  bool ok = (prp == known_result);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok && prp.OK();
}

// Refine with constraints.
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_coupled_constraint_system() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(2*A <= 1);
  cs.insert(A + B >= 1);

  Product prp(2);
  prp.refine_with_constraints(cs);

  DOMAIN1 ph(2);
  ph.refine_with_constraints(cs);
  Product known_result(ph);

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
false_constant_constraint_empties_zero_dimensional_product() {

  Product prp(0);
  prp.refine_with_constraint(Linear_Expression(0) >= 1);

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
true_constraint_preserves_zero_dimensional_empty_product() {

  Product prp(0, EMPTY);
  prp.refine_with_constraint(Linear_Expression(0) == 0);

  Product known_result(0, EMPTY);

  bool ok = (prp == known_result);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok && prp.OK();
}

// refine_with_constraints
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_coordinate_bound_and_equality() {

  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B == 0);

  Product prp(2);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  prp.refine_with_constraints(cs);

  Product known_prp(2);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_constraint(B == 0);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// refine_with_constraints
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_relational_upper_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A + B <= 0);

  Product prp(2);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  prp.refine_with_constraints(cs);

  Product known_prp(2);
  known_prp.refine_with_constraint(A + B <= 0);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// refine_with_constraints
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_sum_equality_and_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A + B == 0);

  Product prp(2);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  prp.refine_with_constraints(cs);
  bool ok = !prp.is_empty();

  Product known_prp(2);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_constraint(A + B == 0);

  ok = ok && (prp == known_prp);

  return ok;
}

// refine_with_constraints
/*!
 * @verifies PPL-SPEC-001448
 */
bool
refine_product_with_difference_equality_and_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(B >= 0);
  cs.insert(A - B == 0);

  Product prp(2);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  prp.refine_with_constraints(cs);
  bool ok = !prp.is_empty();

  Product known_prp(2);
  known_prp.refine_with_constraint(B >= 0);
  known_prp.refine_with_constraint(A - B == 0);

  ok = ok && (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// refine_with_constraints() and refine_with_congruences()
/*!
 * @verifies PPL-SPEC-001448
 */
bool
individual_constraint_and_congruence_refinement_match_product() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A <= 6);
  prp.refine_with_constraints(cs);

  Product known_prp(prp);

  Constraint_System cs1;
  cs1.insert(A > 2);
  cs1.insert(B >= 2);
  Congruence_System cgs1;
  cgs1.insert((B %= 2) / 4);
  cgs1.insert((A + B %= 6) / 0);
  prp.refine_with_constraint(A > 2);
  prp.refine_with_constraint(B >= 2);
  prp.refine_with_congruence((B %= 2) / 4);
  prp.refine_with_congruence((A + B %= 6) / 0);

  bool ok = prp.OK();

  known_prp.refine_with_constraint(A > 2);
  known_prp.refine_with_constraint(B >= 2);
  known_prp.refine_with_congruence((B %= 2) / 4);
  known_prp.refine_with_congruence((A + B %= 6) / 0);

  ok = ok && prp == known_prp;

  print_congruences(prp, "*** after ok check: prp congruences ***");
  print_constraints(prp, "*** after ok check: prp constraints ***");

  return ok;
}

// refine_with_constraints() and refine_with_congruences()
/*!
 * @verifies PPL-SPEC-001448
 */
bool
system_constraint_and_congruence_refinement_match_product() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(A <= 6);
  prp.refine_with_constraints(cs);

  Product known_prp(prp);

  Constraint_System cs1;
  cs1.insert(A > 2);
  cs1.insert(B >= 2);
  Congruence_System cgs1;
  cgs1.insert((B %= 2) / 4);
  cgs1.insert((A + B %= 6) / 0);
  prp.refine_with_constraints(cs1);
  prp.refine_with_congruences(cgs1);

  bool ok = prp.OK();

  known_prp.refine_with_constraint(A > 2);
  known_prp.refine_with_constraint(B >= 2);
  known_prp.refine_with_congruence((B %= 2) / 4);
  known_prp.refine_with_congruence((A + B %= 6) / 0);

  ok = ok && prp == known_prp;

  print_congruences(prp, "*** after ok check: prp congruences ***");
  print_constraints(prp, "*** after ok check: prp constraints ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(refine_product_with_coordinate_equality);
  DO_TEST(refine_product_with_coordinate_lower_bound);
  DO_TEST(refine_product_with_coupled_constraint_system);
  DO_TEST(false_constant_constraint_empties_zero_dimensional_product);
  DO_TEST(true_constraint_preserves_zero_dimensional_empty_product);
  DO_TEST(refine_product_with_coordinate_bound_and_equality);
  DO_TEST(refine_product_with_relational_upper_bound);
  DO_TEST(refine_product_with_sum_equality_and_lower_bound);
  DO_TEST(refine_product_with_difference_equality_and_lower_bound);
  DO_TEST(individual_constraint_and_congruence_refinement_match_product);
  DO_TEST(system_constraint_and_congruence_refinement_match_product);
END_MAIN
