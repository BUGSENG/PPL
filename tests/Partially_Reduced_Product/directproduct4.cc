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
#include "partially_reduced_product_test.hh"

using namespace Parma_Polyhedra_Library::IO_Operators;

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron Poly;
/* @verifies PPL-SPEC-001433 */
typedef Poly DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001452
  @verifies PPL-SPEC-001453
  @verifies PPL-SPEC-001454
  @verifies PPL-SPEC-001458
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Direct_Product Product;

namespace {

// affine_image()
/*!
  @verifies PPL-SPEC-001452
*/
bool
affine_image_updates_direct_product_bounds_and_periods() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_congruence((B %= 2) / 14);
  dp.refine_with_constraint(A <= 5);
  dp.refine_with_constraint(B <= 10);

  dp.affine_image(A, B + C);

  Product known_dp(3);
  known_dp.refine_with_congruence((B %= 2) / 14);
  known_dp.refine_with_constraint(A - B - C == 0);
  known_dp.refine_with_constraint(A - C <= 10);
  known_dp.refine_with_constraint(B <= 10);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// affine_preimage()
/*!
  @verifies PPL-SPEC-001453
*/
bool
affine_preimage_updates_direct_product_coupling() {
  Variable A(0);
  Variable B(1);

  Product dp(3);
  dp.refine_with_constraint(A - B == 0);
  dp.refine_with_congruence((A %= 0) / 3);

  dp.affine_preimage(A, B);

  Product known_dp(3);
  known_dp.refine_with_congruence((B %= 0) / 3);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// generalized_affine_image(v, EQUAL, e)
/*!
  @verifies PPL-SPEC-001454
*/
bool
generalized_coordinate_image_preserves_difference_lower_bound() {
  Variable A(0);
  Variable B(1);

  Product dp(3);
  dp.refine_with_congruence(A %= 0);
  dp.refine_with_congruence((A + B %= 0) / 2);
  dp.refine_with_constraint(B >= 0);
  dp.refine_with_constraint(A - B >= 0);

  Linear_Expression le(A+2);

  dp.generalized_affine_image(A, EQUAL, le);

  Product known_dp(3);
  known_dp.refine_with_congruence(A %= 0);
  known_dp.refine_with_congruence((A + B %= 0) / 2);
  known_dp.refine_with_constraint(B >= 0);
  known_dp.refine_with_constraint(A - B >= 2);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// generalized_affine_image(v, EQUAL, e, d)
/*!
  @verifies PPL-SPEC-001454
*/
bool
rational_generalized_coordinate_image_preserves_lower_bound() {
  Variable A(0);
  Variable B(1);

  Product dp(3);
  dp.refine_with_congruence(A %= 0);
  dp.refine_with_congruence((A + B %= 0) / 2);
  dp.refine_with_constraint(A >= 3);

  dp.generalized_affine_image(B, EQUAL, A + 1, 2);

  Product known_dp(3);
  known_dp.refine_with_constraint(A - 2*B == -1);
  known_dp.refine_with_congruence(A %= 0);
  known_dp.refine_with_constraint(A >= 3);
  known_dp.refine_with_constraint(B >= 2);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// generalized_affine_preimage(v, GREATER_OR_EQUAL, e)
/*!
  @verifies PPL-SPEC-001453
*/
bool
inequality_coordinate_preimage_tightens_upper_bound() {
  Variable A(0);
  Variable B(1);

  Product dp(3);
  dp.refine_with_constraint(A >= 0);
  dp.refine_with_constraint(A <= 4);
  dp.refine_with_constraint(B <= 5);
  dp.refine_with_constraint(A <= B);
  dp.refine_with_congruence(A %= B);

  dp.generalized_affine_preimage(B, GREATER_OR_EQUAL, A+2);

  Product known_dp(3);
  known_dp.refine_with_constraint(0 <= A);
  known_dp.refine_with_constraint(A <= 3);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// generalized_affine_preimage(v, EQUAL, e, d),
/*!
  @verifies PPL-SPEC-001453
*/
bool
rational_equality_coordinate_preimage_preserves_integrality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_congruence(A %= 0);
  dp.refine_with_congruence((B %= 0) / 2);

  dp.generalized_affine_preimage(B, EQUAL, A + B, 1);

  Product known_dp(3);
  known_dp.refine_with_congruence((A + B %= 0) / 2);
  known_dp.refine_with_congruence(A %= 0);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// generalized_affine_image(lhs, relsym, rhs)
/*!
  @verifies PPL-SPEC-001458
*/
bool
inequality_expression_image_preserves_sum_lower_bound() {
  Variable A(0);
  Variable B(1);

  Product dp(3);
  dp.refine_with_congruence(A %= 0);
  dp.refine_with_constraint(B >= 0);
  dp.refine_with_constraint(A - B >= 1);

  dp.generalized_affine_image(Linear_Expression(2), LESS_OR_EQUAL, A + B);

  Product known_dp(3);
  known_dp.refine_with_congruence(A %= 0);
  known_dp.refine_with_constraint(B >= 0);
  known_dp.refine_with_constraint(A - B >= 1);
  known_dp.refine_with_constraint(2 <= A + B);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// generalized_affine_image(lhs, EQUAL, rhs),
// refine_with_congruences(cgs)
/*!
  @verifies PPL-SPEC-001458
*/
bool
equality_expression_image_preserves_coupled_congruence() {
  Variable A(0);
  Variable B(1);

  Congruence_System cs;
  cs.insert((A %= 0) / 1);
  cs.insert((B %= 0) / 2);

  Product dp(2);
  dp.refine_with_congruences(cs);
  dp.refine_with_constraint(A <= 3);

  dp.generalized_affine_image(A + 2*B, EQUAL, A - B);

  Product known_dp(2);
  known_dp.refine_with_congruence((A + 2*B %= 0) / 1);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// generalized_affine_preimage(lhs, relsym, rhs), refine_with_constraints(cs)
/*!
  @verifies PPL-SPEC-001458
*/
bool
inequality_expression_preimage_updates_relational_bounds() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 4);
  cs.insert(B <= 5);
  cs.insert(A <= B);

  Product dp(3);
  dp.refine_with_constraints(cs);
  dp.refine_with_congruence(A %= B);

  dp.generalized_affine_preimage(1*B, GREATER_OR_EQUAL, A+2);

  Product known_dp(3);
  known_dp.refine_with_constraint(0 <= A);
  known_dp.refine_with_constraint(A <= 3);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

// generalized_affine_preimage(lhs, EQUAL, rhs)
/*!
  @verifies PPL-SPEC-001458
*/
bool
equality_expression_preimage_preserves_componentwise_contract() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(A - B == 1);

  dp.generalized_affine_preimage(A - B, EQUAL, 2*A - 2*B);

  Product known_dp(3);
  known_dp.refine_with_congruence((2*A - 2*B %= 1) / 0);

  bool ok = (dp == known_dp);

  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp, "*** dp congruences ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(affine_image_updates_direct_product_bounds_and_periods);
  DO_TEST(affine_preimage_updates_direct_product_coupling);
  DO_TEST(generalized_coordinate_image_preserves_difference_lower_bound);
  DO_TEST(rational_generalized_coordinate_image_preserves_lower_bound);
  DO_TEST(inequality_coordinate_preimage_tightens_upper_bound);
  DO_TEST(rational_equality_coordinate_preimage_preserves_integrality);
  DO_TEST(inequality_expression_image_preserves_sum_lower_bound);
  DO_TEST(equality_expression_image_preserves_coupled_congruence);
  DO_TEST(inequality_expression_preimage_updates_relational_bounds);
  DO_TEST(equality_expression_preimage_preserves_componentwise_contract);
END_MAIN
