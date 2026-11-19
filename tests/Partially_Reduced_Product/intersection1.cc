/* Test Product<NNC_Polyhedron, Grid>::intersection_assign().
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
  @verifies PPL-SPEC-001449
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// intersection_assign()
/*!
 * @verifies PPL-SPEC-001449
 */
bool
product_intersection_combines_opposite_coordinate_bounds() {
  Variable A(0);
  Variable B(1);

  Product prp1(3);
  prp1.refine_with_constraint(A >= 0);
  prp1.refine_with_congruence((A %= 0) / 2);

  Product prp2(3);
  prp2.refine_with_constraint(A <= 0);
  prp2.refine_with_congruence((A %= 0) / 7);

  prp1.intersection_assign(prp2);

  Product known_prp(3);
  known_prp.refine_with_congruence((A %= 0) / 14);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_constraint(A <= 0);

  bool ok = (prp1 == known_prp);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  return ok;
}

// intersection_assign()
/*!
 * @verifies PPL-SPEC-001449
 */
bool
product_intersection_combines_bound_with_fixed_other_coordinate() {
  Variable A(0);
  Variable B(1);

  Product prp1(3);
  prp1.refine_with_constraint(A >= 0);
  prp1.refine_with_congruence((A %= 0) / 2);
  prp1.refine_with_constraint(B <= 1);

  Product prp2(3);
  prp2.refine_with_constraint(A <= 0);
  prp2.refine_with_congruence((A %= 0) / 7);
  prp2.refine_with_constraint(B >= 1);

  prp1.intersection_assign(prp2);

  Product known_prp(3);
  known_prp.refine_with_constraint(A == 0);
  known_prp.refine_with_constraint(B == 1);

  bool ok = (prp1 == known_prp);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  return ok;
}

// intersection_assign()
/*!
 * @verifies PPL-SPEC-001449
 */
bool
product_intersection_detects_incompatible_residues() {
  Variable A(0);
  Variable B(1);

  Product prp1(3);
  prp1.refine_with_constraint(A >= 0);
  prp1.refine_with_congruence((A %= 0) / 2);
  prp1.refine_with_constraint(B <= 1);

  Product prp2(3);
  prp2.refine_with_constraint(A <= 0);
  prp2.refine_with_congruence((A %= 0) / 7);
  prp2.refine_with_constraint(B >= 2);

  prp1.intersection_assign(prp2);

  prp1.intersection_assign(prp2);
  bool ok = prp1.is_empty();

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(product_intersection_combines_opposite_coordinate_bounds);
  DO_TEST(product_intersection_combines_bound_with_fixed_other_coordinate);
  DO_TEST(product_intersection_detects_incompatible_residues);
END_MAIN
