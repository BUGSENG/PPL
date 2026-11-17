/* Test Box::Box(const Direct_Product<D1, D2>&, Complexity_Class).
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

namespace {

/*!
  @verifies PPL-SPEC-001051
*/
typedef Domain_Product<C_Polyhedron, Grid>::Direct_Product DProduct;
/*!
  @verifies PPL-SPEC-001051
*/
typedef Domain_Product<C_Polyhedron, Grid>::Smash_Product SProduct;
/*!
  @verifies PPL-SPEC-001051
*/
typedef Domain_Product<C_Polyhedron, Grid>::Constraints_Product CProduct;

/*! @verifies PPL-SPEC-001051 */
bool
direct_product_conversion_keeps_componentwise_bounds() {
  Variable A(0);

  DProduct dp(1);
  dp.refine_with_constraint(A <= 4);
  dp.refine_with_constraint(A >= 2);
  dp.refine_with_congruence((A %= 1) / 5);

  print_congruences(dp, "*** dp.congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  Rational_Box box(dp);

  Rational_Box known_box(1);
  known_box.refine_with_constraint(A >= 2);
  known_box.refine_with_constraint(A <= 4);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001051 */
bool
refining_direct_product_enclosure_preserves_bounds() {
  Variable A(0);

  DProduct dp(1);
  dp.refine_with_constraint(A <= 4);
  dp.refine_with_constraint(A >= 2);
  dp.refine_with_congruence((A %= 0) / 3);

  Rational_Box box(dp);
  box.refine_with_constraint(3*A >= 2);
  box.refine_with_constraint(A <= 6);

  print_congruences(dp, "*** dp.congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  Rational_Box known_box(1);
  known_box.refine_with_constraint(A >= 2);
  known_box.refine_with_constraint(A <= 4);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001051 */
bool
smash_product_conversion_preserves_empty_interval_component() {
  Variable A(0);

  SProduct sp(1);
  sp.refine_with_constraint(A >= 4);
  sp.refine_with_constraint(A <= 2);
  sp.refine_with_congruence((A %= 0) / 3);

  Rational_Box box(sp);

  print_congruences(sp, "*** sp.congruences ***");
  print_constraints(sp, "*** sp constraints ***");

  bool ok = box.is_empty();

  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001051 */
bool
constraint_product_detects_inconsistent_singleton_residue() {
  Variable A(0);

  CProduct cp(1);
  cp.refine_with_constraint(A <= 4);
  cp.refine_with_constraint(A >= 4);
  cp.refine_with_congruence((A %= 0) / 3);

  Rational_Box box(cp);

  print_congruences(cp, "*** cp.congruences ***");
  print_constraints(cp, "*** cp constraints ***");

  Rational_Box known_box(1, EMPTY);

  bool ok = box.is_empty();

  print_constraints(box, "*** box ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(direct_product_conversion_keeps_componentwise_bounds);
  DO_TEST(refining_direct_product_enclosure_preserves_bounds);
  DO_TEST(smash_product_conversion_preserves_empty_interval_component);
  DO_TEST(constraint_product_detects_inconsistent_singleton_residue);
END_MAIN
