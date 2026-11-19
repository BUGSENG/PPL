/* Test Product<NNC_Polyhedron, Grid>::()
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
/*!
  @verifies PPL-SPEC-001452
  @verifies PPL-SPEC-001453
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// affine_image()
/*!
 * @verifies PPL-SPEC-001452
 */
bool
affine_image_preserves_product_bounds_and_modular_information() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_congruence((B %= 2) / 14);
  prp.refine_with_constraint(A <= 5);
  prp.refine_with_constraint(B <= 10);

  prp.affine_image(A, B + C);

  Product known_prp(3);
  known_prp.refine_with_congruence((B %= 2) / 14);
  known_prp.refine_with_constraint(A - B - C == 0);
  known_prp.refine_with_constraint(A - C <= 10);
  known_prp.refine_with_constraint(B <= 10);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

// affine_preimage()
/*!
 * @verifies PPL-SPEC-001453
 */
bool
affine_preimage_preserves_product_coupling_and_integrality() {
  Variable A(0);
  Variable B(1);

  Product prp(3);
  prp.refine_with_constraint(A - B == 0);
  prp.refine_with_congruence((A %= 0) / 3);

  prp.affine_preimage(A, B);

  Product known_prp(3);
  known_prp.refine_with_congruence((B %= 0) / 3);

  bool ok = (prp == known_prp);

  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp, "*** prp congruences ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(affine_image_preserves_product_bounds_and_modular_information);
  DO_TEST(affine_preimage_preserves_product_coupling_and_integrality);
END_MAIN
