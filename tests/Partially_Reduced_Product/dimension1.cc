/* Test Product<NNC_Polyhedron, Grid>::space_dimension() and
   Product<NNC_Polyhedron, Grid>::affine_dimension().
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
  @verifies PPL-SPEC-001434
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// space_dimension()
/*!
 * @verifies PPL-SPEC-001434
 */
bool
product_reports_ambient_dimension_after_refinement() {
  Variable A(0);
  Variable E(4);

  Constraint_System cs(A + E < 9);

  Product prp(5);
  prp.refine_with_constraints(cs);

  bool ok = (prp.space_dimension() == 5);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}


// affine_dimension()
/*!
 * @verifies PPL-SPEC-001434
 */
bool
product_affine_dimension_decreases_with_added_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_constraint(A - C >= 9);
  prp.refine_with_constraint(A - C <= 9);
  prp.refine_with_constraint(B >= 2);

  bool ok = (prp.affine_dimension() == 2);

  prp.refine_with_constraint(C == 4);
  prp.refine_with_constraint(B == 2);

  ok &= (ok && prp.affine_dimension() == 0);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(product_reports_ambient_dimension_after_refinement);
  DO_TEST(product_affine_dimension_decreases_with_added_equalities);
END_MAIN
