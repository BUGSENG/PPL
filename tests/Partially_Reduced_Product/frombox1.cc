/* Test construction of product from a Box.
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
  @verifies PPL-SPEC-001437
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// Product(bounding_box)
/*!
 * @verifies PPL-SPEC-001437
 */
bool
box_conversion_shares_fixed_coordinate_with_grid() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.refine_with_constraint(3*B >= 2);
  box.refine_with_constraint(A >= 2);
  box.refine_with_constraint(A <= 2);

  Product dp(box);

  Product known_dp(2);
  known_dp.refine_with_constraint(3*B >= 2);
  known_dp.refine_with_constraint(A == 2);

  bool ok = (dp == known_dp) && dp.OK();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok && dp.OK();
}

/*!
 * @verifies PPL-SPEC-001437
 */
bool
open_box_conversion_preserves_strict_lower_bound() {
  Variable A(0);

  const Constraint_System cs(A > 0);

  TBox box(cs);

  Product dp(box);

  Product known_result(1);
  known_result.refine_with_constraint(A > 0);

  bool ok = (dp == known_result);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok && dp.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(box_conversion_shares_fixed_coordinate_with_grid);
  DO_TEST(open_box_conversion_preserves_strict_lower_bound);
END_MAIN
