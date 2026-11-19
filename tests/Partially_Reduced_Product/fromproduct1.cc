/* Test construction of product from another product.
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
  @verifies PPL-SPEC-001435
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Direct_Product DProduct;
/*!
  @verifies PPL-SPEC-001435
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product CProduct;

namespace {

// Copy constructor.
/*!
 * @verifies PPL-SPEC-001435
 */
bool
copy_direct_product_preserves_relational_equality() {
  Variable A(0);
  Variable C(2);

  DProduct dp1(3);
  dp1.refine_with_constraint(A - C == 0);

  DProduct dp(dp1);

  bool ok = (dp == dp1);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok && dp.OK();
}

/*!
 * @verifies PPL-SPEC-001435
 */
bool
convert_direct_product_to_constraints_reduced_product() {
  Variable A(0);
  Variable C(2);

  DProduct dp(3);
  dp.refine_with_constraint(A - C == 0);

  CProduct cp(dp);

  CProduct known_result(3);
  known_result.refine_with_constraint(A - C == 0);
  bool ok = (cp == known_result);

  print_congruences(cp, "*** cp congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  return ok && dp.OK();
}

/*!
  @verifies PPL-SPEC-001435
*/
typedef Domain_Product<TBox, Grid>::Constraints_Product TBox_Grid;
/*!
  @verifies PPL-SPEC-001435
*/
typedef Domain_Product<Grid, TBox>::Constraints_Product Grid_TBox;
/*!
  @verifies PPL-SPEC-001435
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product NNCPoly_Grid;

// Copy constructor.
/*!
 * @verifies PPL-SPEC-001435
 */
bool
complexity_limited_product_copy_preserves_bounds() {
  Variable A(0);

  const Constraint_System cs(A >= 0);

  NNCPoly_Grid src(1);
  src.refine_with_constraints(cs);

  NNCPoly_Grid prp(src, POLYNOMIAL_COMPLEXITY);

  NNCPoly_Grid prp1(src);

  NNCPoly_Grid known_prp(1);
  known_prp.refine_with_constraint(A >= 0);

  bool ok = (prp == known_prp && prp1 == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  return ok && prp.OK();
}

// Constructing an NNCPoly_Grid from a TBox_Grid.
/*!
 * @verifies PPL-SPEC-001435
 */
bool
convert_box_grid_product_to_polyhedron_grid() {
  Variable A(0);

  const Constraint_System cs(A >= 0);
  const Congruence_System cgs(A %= 0);

  TBox_Grid src(1);
  src.refine_with_constraints(cs);
  src.refine_with_congruences(cgs);

  NNCPoly_Grid prp(src, POLYNOMIAL_COMPLEXITY);

  NNCPoly_Grid prp1(src);

  NNCPoly_Grid known_prp(1);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_congruence(A %= 0);

  bool ok = (prp == known_prp && prp1 == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  return ok && prp.OK();
}

// Constructing an NNCPoly_Grid from a Grid_TBox.
/*!
 * @verifies PPL-SPEC-001435
 */
bool
convert_reversed_grid_box_product_to_polyhedron_grid() {
  Variable A(0);

  const Constraint_System cs(A >= 0);
  const Congruence_System cgs(A %= 0);

  Grid_TBox src(1);
  src.refine_with_constraints(cs);
  src.refine_with_congruences(cgs);

  NNCPoly_Grid prp(src);

  NNCPoly_Grid prp1(src);

  NNCPoly_Grid known_prp(1);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_congruence(A %= 0);

  bool ok = (prp == known_prp && prp1 == known_prp);

  print_congruences(src, "*** src congruences ***");
  print_constraints(src, "*** src constraints ***");
  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(known_prp, "*** known_prp congruences ***");
  print_constraints(known_prp, "*** known_prp constraints ***");

  return ok && prp.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(copy_direct_product_preserves_relational_equality);
  DO_TEST(convert_direct_product_to_constraints_reduced_product);
  DO_TEST(complexity_limited_product_copy_preserves_bounds);
  DO_TEST(convert_box_grid_product_to_polyhedron_grid);
  DO_TEST(convert_reversed_grid_box_product_to_polyhedron_grid);
END_MAIN
