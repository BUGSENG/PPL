/* Test operator==() and operator!=().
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
  @verifies PPL-SPEC-001447
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

/*!
 * @verifies PPL-SPEC-001447
 */
bool
copied_product_preserves_bounds_and_modular_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs(A + B >= 9);

  Product dp(2);
  dp.refine_with_constraints(cs);
  dp.refine_with_congruence((A %= 9) / 19);

  Product dp1 = dp;

  bool ok = (dp == dp1);

  print_congruences(dp, "*** dp1 congruences ***");
  print_constraints(dp, "*** dp1 constraints ***");

  return ok && dp.OK() && dp1.OK();
}

/*!
 * @verifies PPL-SPEC-001447
 */
bool
bounded_modular_product_differs_from_universe() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs(A + B >= 9);

  Product dp(2);
  dp.refine_with_constraints(cs);
  dp.refine_with_congruence((A %= 9) / 19);

  Product dp1(2);

  bool ok = (dp != dp1);

  print_congruences(dp, "*** dp1 congruences ***");
  print_constraints(dp, "*** dp1 constraints ***");

  return ok && dp.OK() && dp1.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(copied_product_preserves_bounds_and_modular_equality);
  DO_TEST(bounded_modular_product_differs_from_universe);
END_MAIN
