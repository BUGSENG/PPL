/* Test Product<NNC_Polyhedron, Grid>::generalized_affine_image() and
   Product<NNC_Polyhedron, Grid>::generalized_affine_preimage().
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
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/* @verifies PPL-SPEC-001433 */
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// generalized_affine_image(v, EQUAL, e)
/*!
 * @verifies PPL-SPEC-001454
 * @verifies PPL-SPEC-001458
 */
bool
generalized_coordinate_image_preserves_product_difference_bound() {
  Variable A(0);
  Variable B(1);

  Product prp(3);
  prp.refine_with_congruence(A %= 0);
  prp.refine_with_congruence((A + B %= 0) / 2);
  prp.refine_with_constraint(B >= 0);
  prp.refine_with_constraint(A - B >= 0);

  Linear_Expression le(A+2);

  prp.generalized_affine_image(A, EQUAL, le);

  Product known_prp(3);
  known_prp.refine_with_congruence(A %= 0);
  known_prp.refine_with_congruence((A + B %= 0) / 2);
  known_prp.refine_with_constraint(B >= 0);
  known_prp.refine_with_constraint(A - B >= 2);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// generalized_affine_image(v, EQUAL, e, d)
/*!
 * @verifies PPL-SPEC-001454
 * @verifies PPL-SPEC-001458
 */
bool
rational_generalized_coordinate_image_preserves_product_lower_bound() {
  Variable A(0);
  Variable B(1);

  Product prp(3);
  prp.refine_with_congruence(A %= 0);
  prp.refine_with_congruence((A + B %= 0) / 2);
  prp.refine_with_constraint(A >= 3);

  prp.generalized_affine_image(B, EQUAL, A + 1, 2);

  Product known_prp(3);
  known_prp.refine_with_constraint(A - 2*B == -1);
  known_prp.refine_with_congruence(A %= 0);
  known_prp.refine_with_constraint(A >= 3);
  known_prp.refine_with_constraint(B >= 2);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// generalized_affine_preimage(v, GREATER_OR_EQUAL, e)
/*!
 * @verifies PPL-SPEC-001455
 * @verifies PPL-SPEC-001458
 */
bool
inequality_coordinate_preimage_tightens_product_upper_bound() {
  Variable A(0);
  Variable B(1);

  Product prp(3);
  prp.refine_with_constraint(A >= 0);
  prp.refine_with_constraint(A <= 4);
  prp.refine_with_constraint(B <= 5);
  prp.refine_with_constraint(A <= B);
  prp.refine_with_congruence(A %= B);

  prp.generalized_affine_preimage(B, GREATER_OR_EQUAL, A+2);

  Product known_prp(3);
  known_prp.refine_with_constraint(0 <= A);
  known_prp.refine_with_constraint(A <= 3);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// generalized_affine_preimage(v, EQUAL, e, d),
/*!
 * @verifies PPL-SPEC-001455
 * @verifies PPL-SPEC-001458
 */
bool
rational_coordinate_preimage_preserves_product_integrality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_congruence(A %= 0);
  prp.refine_with_congruence((B %= 0) / 2);

  prp.generalized_affine_preimage(B, EQUAL, A + B, 1);

  Product known_prp(3);
  known_prp.refine_with_congruence((A + B %= 0) / 2);
  known_prp.refine_with_congruence(A %= 0);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// generalized_affine_image(lhs, relsym, rhs)
/*!
 * @verifies PPL-SPEC-001454
 * @verifies PPL-SPEC-001458
 */
bool
inequality_expression_image_preserves_product_sum_bound() {
  Variable A(0);
  Variable B(1);

  Product prp(3);
  prp.refine_with_congruence(A %= 0);
  prp.refine_with_constraint(B >= 0);
  prp.refine_with_constraint(A - B >= 1);

  prp.generalized_affine_image(Linear_Expression(2), LESS_OR_EQUAL, A + B);

  Product known_prp(3);
  known_prp.refine_with_congruence(A %= 0);
  known_prp.refine_with_constraint(B >= 0);
  known_prp.refine_with_constraint(A - B >= 1);
  known_prp.refine_with_constraint(2 <= A + B);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// generalized_affine_image(lhs, EQUAL, rhs),
/*!
 * @verifies PPL-SPEC-001454
 * @verifies PPL-SPEC-001458
 */
bool
equality_expression_image_preserves_product_coupled_congruence() {
  Variable A(0);
  Variable B(1);

  Congruence_System cs;
  cs.insert((A %= 0) / 1);
  cs.insert((B %= 0) / 2);

  Product prp(2);
  prp.refine_with_congruences(cs);
  prp.refine_with_constraint(A <= 3);

  prp.generalized_affine_image(A + 2*B, EQUAL, A - B);

  Product known_prp(2);
  known_prp.refine_with_congruence((A + 2*B %= 0) / 1);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// generalized_affine_preimage(lhs, relsym, rhs).
/*!
 * @verifies PPL-SPEC-001455
 * @verifies PPL-SPEC-001458
 */
bool
inequality_expression_preimage_updates_product_relations() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 4);
  cs.insert(B <= 5);
  cs.insert(A <= B);

  Product prp(3);
  prp.refine_with_constraints(cs);
  prp.refine_with_congruence(A %= B);

  prp.generalized_affine_preimage(1*B, GREATER_OR_EQUAL, A+2);

  Product known_prp(3);
  known_prp.refine_with_constraint(0 <= A);
  known_prp.refine_with_constraint(A <= 3);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// generalized_affine_preimage(lhs, EQUAL, rhs)
/*!
 * @verifies PPL-SPEC-001455
 * @verifies PPL-SPEC-001458
 */
bool
equality_expression_preimage_shares_scaled_difference_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_constraint(A - B == 1);

  prp.generalized_affine_preimage(A - B, EQUAL, 2*A - 2*B);

  Product known_prp(3);
  known_prp.refine_with_congruence((2*A - 2*B %= 1) / 0);

  bool ok = (prp == known_prp);


  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(generalized_coordinate_image_preserves_product_difference_bound);
  DO_TEST(rational_generalized_coordinate_image_preserves_product_lower_bound);
  DO_TEST(inequality_coordinate_preimage_tightens_product_upper_bound);
  DO_TEST(rational_coordinate_preimage_preserves_product_integrality);
  DO_TEST(inequality_expression_image_preserves_product_sum_bound);
  DO_TEST(equality_expression_image_preserves_product_coupled_congruence);
  DO_TEST(inequality_expression_preimage_updates_product_relations);
  DO_TEST(equality_expression_preimage_shares_scaled_difference_equality);
END_MAIN
