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
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Direct_Product Product;

namespace {

// is_empty() where both domain objects have points.
/*!
  @verifies PPL-SPEC-001444
*/
bool
nonempty_components_give_nonempty_direct_product() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_congruence(A %= 9);
  dp.refine_with_congruence(B + C %= 3);

  bool ok = !dp.is_empty();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_empty() where one domain object is empty.
/*!
  @verifies PPL-SPEC-001444
*/
bool
empty_grid_component_makes_direct_product_empty() {
  Variable A(0);

  Product dp(3);

  dp.refine_with_congruence((A %= 0) / 2);
  dp.refine_with_congruence((A %= 1) / 2);

  bool ok = dp.is_empty();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_empty() where both domain objects are empty.
/*!
  @verifies PPL-SPEC-001444
*/
bool
both_empty_components_make_direct_product_empty() {
  Variable A(0);

  Product dp(3);
  dp.refine_with_constraint(A == 1);
  dp.refine_with_constraint(A == 3);

  bool ok = dp.is_empty();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_universe() where both domain objects are empty.
/*!
  @verifies PPL-SPEC-001444
*/
bool
empty_direct_product_is_not_universe() {
  Product dp(3, EMPTY);

  bool ok = !dp.is_universe();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_universe() where one domain object is universe.
/*!
  @verifies PPL-SPEC-001444
*/
bool
one_universe_component_does_not_make_universe_product() {
  Variable A(0);

  Product dp(3);
  dp.refine_with_congruence((A %= 0) / 2);
  dp.refine_with_congruence((A %= 1) / 2);

  bool ok = !dp.is_universe();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_universe() where both domain objects are universe.
/*!
  @verifies PPL-SPEC-001444
*/
bool
universe_components_make_universe_direct_product() {
  Product dp(3);

  bool ok = dp.is_universe();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_topologically_closed() where the NNC Polyhedron is topologically
// open.
/*!
  @verifies PPL-SPEC-001444
*/
bool
direct_product_closedness_tracks_polyhedron_boundary() {
  Variable A(0);

  Product dp(3);
  dp.refine_with_constraint(A < 3);
  dp.refine_with_congruence((A %= 0) / 3);

  bool ok = !dp.is_topologically_closed();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_topologically_closed() where the Polyhedron is topologically
// closed.
/*!
  @verifies PPL-SPEC-001444
*/
bool
closed_polyhedron_component_gives_closed_direct_product() {
  Variable A(0);

  Product dp(3);
  dp.refine_with_constraint(A <= 3);
  dp.refine_with_congruence((A %= 0) / 3);

  bool ok = dp.is_topologically_closed();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_topologically_closed() where the Polyhedron is topologically
// open and the intersection is closed.
/*!
  @verifies PPL-SPEC-001444
*/
bool
componentwise_closedness_uses_selected_boundary_precision() {
  Variable A(0);

  Product dp(3);
  dp.refine_with_congruence((A %= 0) / 4);
  dp.refine_with_constraint(A < 3);

  bool ok = !dp.is_topologically_closed();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_disjoint_from(dp), due to the Polyhedra.
/*!
  @verifies PPL-SPEC-001444
*/
bool
disjoint_polyhedron_components_imply_product_disjointness() {
  Variable B(1);

  Product dp1(12);
  Product dp2(12);
  dp1.refine_with_constraint(B < 2);
  dp2.refine_with_constraint(B > 3);
  bool ok = dp1.is_disjoint_from(dp2);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok;
}

// is_disjoint_from(dp), due to the Grids.
/*!
  @verifies PPL-SPEC-001444
*/
bool
disjoint_grid_components_imply_product_disjointness() {
  Variable A(0);

  Product dp1(3);
  dp1.refine_with_congruence((A %= 0) / 7);

  Product dp2(3);
  dp2.refine_with_congruence((A %= 1) / 7);

  bool ok = dp1.is_disjoint_from(dp2);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok;
}

// is_disjoint_from(dp), due to either.
/*!
  @verifies PPL-SPEC-001444
*/
bool
either_component_can_establish_product_disjointness() {
  Variable A(0);

  Product dp1(3);
  dp1.refine_with_congruence((A %= 0) / 7);
  Product dp2(3);
  dp2.refine_with_congruence((A %= 1) / 7);
  dp1.refine_with_constraint(A < 3);
  dp2.refine_with_constraint(A > 3);

  bool ok = dp1.is_disjoint_from(dp2);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok;
}

// is_disjoint_from(dp), due to both.
/*!
  @verifies PPL-SPEC-001444
*/
bool
intersecting_components_do_not_establish_product_disjointness() {
  Variable A(0);

  Product dp1(3);
  dp1.refine_with_congruence((A %= 1) / 7);
  Product dp2(3);
  dp2.refine_with_congruence((A %= 1) / 14);
  dp1.refine_with_constraint(A < 6);
  dp2.refine_with_constraint(A > 3);

  bool ok = !dp1.is_disjoint_from(dp2);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok;
}

// is_disjoint_from(dp), due to the intersection of the entire direct
// products (i.e. the dp1 and dp2 polyhedron components intersect, as
// do the grid components).
/*!
  @verifies PPL-SPEC-001444
*/
bool
relational_disjointness_depends_on_component_precision() {
  Variable A(0);
  Variable B(1);

  Product dp1(2);
  dp1.refine_with_constraint(A <= 4);
  dp1.refine_with_constraint(A >= 0);
  dp1.refine_with_constraint(A - B <= 0);
  dp1.refine_with_constraint(A - B >= 2);
  dp1.refine_with_congruence((A %= 0) / 2);
  dp1.refine_with_congruence((A %= 0) / 4);

  Product dp2(2);
  dp2.refine_with_constraint(A <= 4);
  dp2.refine_with_constraint(A <= 0);
  dp2.refine_with_constraint(A + B >= 4);
  dp2.refine_with_constraint(A + B <= 6);
  // Same grid as dp1.
  dp2.refine_with_congruence((A %= 0) / 2);
  dp2.refine_with_congruence((A %= 0) / 4);

  bool ok = dp1.is_disjoint_from(dp2);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok;
}

// is_discrete(), due to grid.
/*!
  @verifies PPL-SPEC-001444
*/
bool
discrete_grid_component_makes_direct_product_discrete() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(A == 1);
  dp.refine_with_constraint(B == 2);
  dp.refine_with_constraint(C <= 3);
  dp.refine_with_congruence((C %= 0) / 3);

  bool ok = dp.is_discrete();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_discrete(), due to polyhedron.
/*!
  @verifies PPL-SPEC-001444
*/
bool
singleton_polyhedron_component_makes_direct_product_discrete() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(A <= 3);
  dp.refine_with_constraint(A >= 3);
  dp.refine_with_constraint(B == 0);

  bool ok = dp.is_discrete();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_discrete() is false, as the components are not discrete
// although the intersection is discrete..
/*!
  @verifies PPL-SPEC-001444
*/
bool
componentwise_discreteness_can_miss_discrete_intersection() {
  Variable A(0);
  Variable B(1);

  Product dp(3);
  dp.refine_with_congruence((A - B %= 0) / 0);
  dp.refine_with_constraint(B >= 0);
  dp.refine_with_constraint(B <= 0);

  bool ok = !dp.is_discrete();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_bounded(), due to polyhedron.
/*!
  @verifies PPL-SPEC-001444
*/
bool
bounded_polyhedron_component_bounds_direct_product() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_congruence((A %= 1) / 3);
  dp.refine_with_constraint(A > 1);
  dp.refine_with_constraint(A < 4);
  dp.refine_with_constraint(B > 1);
  dp.refine_with_constraint(B < 4);

  bool ok = dp.is_bounded();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// is_bounded(), due to grid.
/*!
  @verifies PPL-SPEC-001444
*/
bool
singleton_grid_component_bounds_direct_product() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_congruence((A %= 0) / 0);
  dp.refine_with_congruence((B %= 0) / 0);
  dp.refine_with_constraint(B <= 0);

  bool ok = dp.is_bounded();

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(nonempty_components_give_nonempty_direct_product);
  DO_TEST(empty_grid_component_makes_direct_product_empty);
  DO_TEST(both_empty_components_make_direct_product_empty);
  DO_TEST(empty_direct_product_is_not_universe);
  DO_TEST(one_universe_component_does_not_make_universe_product);
  DO_TEST(universe_components_make_universe_direct_product);
  DO_TEST(direct_product_closedness_tracks_polyhedron_boundary);
  DO_TEST(closed_polyhedron_component_gives_closed_direct_product);
  DO_TEST(componentwise_closedness_uses_selected_boundary_precision);
  DO_TEST(disjoint_polyhedron_components_imply_product_disjointness);
  DO_TEST(disjoint_grid_components_imply_product_disjointness);
  DO_TEST(either_component_can_establish_product_disjointness);
  DO_TEST(intersecting_components_do_not_establish_product_disjointness);
  DO_TEST(relational_disjointness_depends_on_component_precision);
  DO_TEST(discrete_grid_component_makes_direct_product_discrete);
  DO_TEST(singleton_polyhedron_component_makes_direct_product_discrete);
  DO_TEST(componentwise_discreteness_can_miss_discrete_intersection);
  DO_TEST(bounded_polyhedron_component_bounds_direct_product);
  DO_TEST(singleton_grid_component_bounds_direct_product);
END_MAIN
