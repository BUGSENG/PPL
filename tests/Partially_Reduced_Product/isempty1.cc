/* Test Product<>::is_empty().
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
#include "partially_reduced_product_test.hh"

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// is_empty() where both domain objects have points.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
consistent_nonempty_components_give_nonempty_product() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_congruence(A %= 9);
  prp.refine_with_congruence(B + C %= 3);

  bool ok = !prp.is_empty();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_empty() where one domain object is empty.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
inconsistent_grid_component_makes_product_empty() {
  Variable A(0);

  Product prp(3);

  prp.refine_with_congruence((A %= 0) / 2);
  prp.refine_with_congruence((A %= 1) / 2);

  bool ok = prp.is_empty();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_empty() where both domain objects are empty.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
inconsistent_shared_equalities_make_product_empty() {
  Variable A(0);

  Product prp(3);
  prp.refine_with_constraint(A == 1);
  prp.refine_with_constraint(A == 3);

  bool ok = prp.is_empty();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(consistent_nonempty_components_give_nonempty_product);
  DO_TEST(inconsistent_grid_component_makes_product_empty);
  DO_TEST(inconsistent_shared_equalities_make_product_empty);
END_MAIN
