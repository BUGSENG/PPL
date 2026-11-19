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

#ifndef REVERSED_TESTS
#define PH_IS_FIRST
#endif

/* @verifies PPL-SPEC-001433 */
typedef NNC_Polyhedron Poly;
/* @verifies PPL-SPEC-001433 */
typedef Poly DOMAIN1;
/* @verifies PPL-SPEC-001433 */
typedef Grid DOMAIN2;
/*!
  @verifies PPL-SPEC-001434
  @verifies PPL-SPEC-001447
  @verifies PPL-SPEC-001449
  @verifies PPL-SPEC-001450
  @verifies PPL-SPEC-001451
  @verifies PPL-SPEC-001459
  @verifies PPL-SPEC-001460
  @verifies PPL-SPEC-001461
  @verifies PPL-SPEC-001463
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Direct_Product Product;

namespace {

// space_dimension()
/*!
  @verifies PPL-SPEC-001434
*/
bool
direct_product_reports_ambient_dimension() {
  Variable A(0);
  Variable E(4);

  Constraint_System cs(A + E < 9);

  Product dp(5);
  dp.refine_with_constraints(cs);

  bool ok = (dp.space_dimension() == 5);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// affine_dimension()
/*! @verifies PPL-SPEC-001434 */
bool
direct_product_affine_dimension_tracks_component_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(A - C >= 9);
  dp.refine_with_constraint(A - C <= 9);
  dp.refine_with_constraint(B >= 2);

  bool ok;

#ifdef PH_IS_FIRST
  ok = (dp.domain2().affine_dimension() == 3
        && dp.domain1().affine_dimension() == 2);
#else
  ok = (dp.domain1().affine_dimension() == 3
        && dp.domain2().affine_dimension() == 2);
#endif
  ok = (ok && dp.affine_dimension() == 2);

  if (!ok)
    return false;

  dp.refine_with_constraint(C == 4);
  dp.refine_with_constraint(B == 2);

#ifdef PH_IS_FIRST
  ok = (dp.domain2().affine_dimension() == 1
        && dp.domain1().affine_dimension() == 0);
#else
  ok = (dp.domain1().affine_dimension() == 1
        && dp.domain2().affine_dimension() == 0);
#endif

  ok &= (ok && dp.affine_dimension() == 0);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// contains()
/*!
  @verifies PPL-SPEC-001447
*/
bool
direct_product_containment_combines_bounds_and_periods() {
  Variable A(0);

  Product dp1(1);
  dp1.refine_with_constraint(A <= 3);
  dp1.refine_with_congruence((A %= 3) / 2);

  Product dp2(1);
  dp2.refine_with_constraint(A <= 3);
  dp2.refine_with_congruence(A %= 3);

  bool ok1 = !dp1.contains(dp2);

  dp2.refine_with_congruence((A %= 1) / 4);

  bool ok2 = dp1.contains(dp2);

  dp1.refine_with_congruence((A == 1) / 0);
  dp2.refine_with_constraint(A <= 2);
  dp2.refine_with_constraint(A >= -1);
  dp2.refine_with_congruence((A %= 1) / 3);

  bool ok3 = !dp1.contains(dp2);

  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp1, "*** dp1 congruences ***");

  return ok1 && ok2 && ok3;
}

// strictly_contains()
/*!
  @verifies PPL-SPEC-001447
*/
bool
direct_product_strict_containment_distinguishes_equality() {
  Variable A(0);

  Product dp1(1);
  dp1.refine_with_constraint(A <= 2);
  dp1.refine_with_congruence(A %= 0);

  Product dp2(1);
  dp2.refine_with_constraint(A <= 1);
  dp2.refine_with_congruence(A %= 0);

  bool ok1 = dp1.strictly_contains(dp2);

  dp1.refine_with_constraint(A <= 1);
  dp2.refine_with_congruence((A %= 1) /2);

  bool ok2 = dp1.strictly_contains(dp2);

  dp1.refine_with_congruence((A %= 1) /2);

  bool ok3 = !dp1.strictly_contains(dp2);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok1 && ok2 && ok3;
}

// intersection_assign()
/*!
  @verifies PPL-SPEC-001449
*/
bool
direct_product_intersection_combines_component_refinements() {
  Variable A(0);
  Variable B(1);

  Product dp1(3);
  dp1.refine_with_constraint(A >= 0);
  dp1.refine_with_congruence((A %= 0) / 2);

  Product dp2(3);
  dp2.refine_with_constraint(A <= 0);
  dp2.refine_with_congruence((A %= 0) / 7);

  dp1.intersection_assign(dp2);

  Product known_dp(3);
  known_dp.refine_with_congruence((A %= 0) / 14);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_constraint(A <= 0);

  bool ok = (dp1 == known_dp);

  if (!ok) {
    print_congruences(dp1, "*** dp1 congruences ***");
    print_constraints(dp1, "*** dp1 constraints ***");
    print_congruences(dp2, "*** dp2 congruences ***");
    print_constraints(dp2, "*** dp2 constraints ***");
    return ok;
  }

  dp1.refine_with_constraint(B <= 1);
  dp2.refine_with_constraint(B >= 1);
  dp1.intersection_assign(dp2);
  ok = !dp1.is_empty();

  if (!ok) {
    print_congruences(dp1, "*** dp1 congruences ***");
    print_constraints(dp1, "*** dp1 constraints ***");
    print_congruences(dp2, "*** dp2 congruences ***");
    print_constraints(dp2, "*** dp2 constraints ***");
    return ok;
  }

  dp2.refine_with_constraint(B >= 2);
  dp1.intersection_assign(dp2);
  ok = dp1.is_empty();

  if (!ok) {
    print_congruences(dp1, "*** dp1 congruences ***");
    print_constraints(dp1, "*** dp1 constraints ***");
    print_congruences(dp2, "*** dp2 congruences ***");
    print_constraints(dp2, "*** dp2 constraints ***");
  }

  return ok;
}

// upper_bound_assign(dp2)
/*!
  @verifies PPL-SPEC-001450
*/
bool
direct_product_join_combines_coordinate_bound_and_period() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs(A == 9);

  Product dp1(cs);

  Product dp2(1);
  dp2.refine_with_constraint(A == 19);

  dp1.upper_bound_assign(dp2);

  Product known_dp(1);
  known_dp.refine_with_constraint(A >= 9);
  known_dp.refine_with_constraint(A <= 19);
  known_dp.refine_with_congruence((A %= 9) / 10);

  bool ok = (dp1 == known_dp);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok;
}

// upper_bound_assign_if_exact()
/*!
  @verifies PPL-SPEC-001450
*/
bool
exact_direct_product_join_preserves_shared_coordinate_equality() {
  Variable A(0);
  Variable B(1);

  Product dp1(3);
  dp1.refine_with_constraint(B == 0);

  Product dp2(3);
  dp2.refine_with_constraint(B == 0);
  dp2.refine_with_constraint(A == 8);

  const bool exact = dp1.upper_bound_assign_if_exact(dp2);

  Product known_dp(3);
  known_dp.refine_with_constraint(B == 0);

  bool ok = exact && (dp1 == known_dp);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok;
}

// difference_assign()
/*! @verifies PPL-SPEC-001451 */
bool
direct_product_difference_keeps_both_exclusion_branches() {
  Variable A(0);
  Variable B(1);

  Product dp1(3, UNIVERSE);
  dp1.refine_with_constraint(A >= 0);
  dp1.refine_with_congruence((A - B %= 0) / 2);

  Product dp2(3);
  dp2.refine_with_constraint(A >= 3);
  dp2.refine_with_congruence((A - B %= 0) / 4);

  // Either failing the halfspace or failing the modulus retains a point.
  // Joining the two product alternatives gives the original product.
  const Product known_dp(dp1);
  dp1.difference_assign(dp2);

  bool ok = (dp1 == known_dp);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2,  "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok;
}

// add_space_dimensions_and_embed()
/*!
  @verifies PPL-SPEC-001459
*/
bool
embed_direct_product_dimensions_as_free_coordinates() {
  Variable A(0);
  Variable B(1);

  Product dp1(2);
  dp1.refine_with_constraint(A >= 0);
  dp1.refine_with_congruence((A %= 0) / 2);

  dp1.add_space_dimensions_and_embed(3);

  Product known_dp(5);
  known_dp.refine_with_congruence((A %= 0) / 2);
  known_dp.refine_with_constraint(A >= 0);

  bool ok = (dp1 == known_dp);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");

  return ok;
}

// add_space_dimensions_and_project()
/*!
  @verifies PPL-SPEC-001459
*/
bool
project_new_direct_product_dimensions_to_zero() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp1(2);
  dp1.refine_with_constraint(A >= 0);
  dp1.refine_with_congruence((A %= 0) / 2);

  dp1.add_space_dimensions_and_project(1);

  Product known_dp(3);
  known_dp.refine_with_congruence((A %= 0) / 2);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_constraint(C == 0);

  bool ok = (dp1 == known_dp);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");

  return ok;
}

// concatenate_assign()
/*!
  @verifies PPL-SPEC-001460
*/
bool
concatenate_direct_product_coordinate_frames() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Product dp1(2);
  dp1.refine_with_constraint(A >= 0);
  dp1.refine_with_congruence((A %= 0) / 2);

  Product dp2(2);
  dp2.refine_with_constraint(A <= 1);
  dp2.refine_with_constraint(B >= 0);

  dp1.concatenate_assign(dp2);

  Product known_dp(4);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_congruence((A %= 0) / 2);
  known_dp.refine_with_constraint(C <= 1);
  known_dp.refine_with_constraint(D >= 0);

  bool ok = (dp1 == known_dp);

  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");
  print_congruences(dp2, "*** dp2 congruences ***");
  print_constraints(dp2, "*** dp2 constraints ***");

  return ok;
}

// remove_space_dimensions()
/*!
  @verifies PPL-SPEC-001459
*/
bool
remove_selected_direct_product_coordinates() {
  Variable A(0);
  Variable C(2);
  Variable D(3);

  Product dp(4);
  dp.refine_with_constraint(A >= 0);
  dp.refine_with_congruence((A %= 0) / 2);
  dp.refine_with_congruence((A - C %= 0) / 2);

  Variables_Set vars;
  vars.insert(C);
  vars.insert(D);

  dp.remove_space_dimensions(vars);

  Product known_dp(2);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_congruence((A %= 0) / 2);

  bool ok = (dp == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp ***");

  return ok;
}

// remove_higher_space_dimensions()
/*!
  @verifies PPL-SPEC-001459
*/
bool
remove_higher_direct_product_coordinates() {
  Variable A(0);
  Variable C(2);
  Variable D(3);

  Product dp(4);
  dp.refine_with_constraint(A >= 0);
  dp.refine_with_congruence((A %= 0) / 2);
  dp.refine_with_congruence((A - C %= 0) / 2);

  dp.remove_higher_space_dimensions(2);

  Product known_dp(2);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_congruence((A %= 0) / 2);

  bool ok = (dp == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// map_space_dimensions()
/*!
  @verifies PPL-SPEC-001459
*/
bool
map_direct_product_coordinates_preserves_coupled_period() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(A >= 0);
  dp.refine_with_congruence((A - B %= 0) / 2);

  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  dp.map_space_dimensions(function);

  Product known_dp(2);
  known_dp.refine_with_constraint(B >= 0);
  known_dp.refine_with_congruence((B - A %= 0) / 2);

  bool ok = (dp == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// expand_space_dimension()
/*!
  @verifies PPL-SPEC-001459
*/
bool
  expand_direct_product_coordinate_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Product dp(3);
  dp.refine_with_congruence((A + B %= 2) / 7);
  dp.refine_with_constraint(A >= 0);

  dp.expand_space_dimension(A, 1);

  Product known_dp(4);
  known_dp.refine_with_congruence((A + B %= 2) / 7);
  known_dp.refine_with_congruence((D + B %= 2) / 7);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_constraint(D >= 0);

  bool ok = (dp == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// fold_space_dimensions()
/*!
  @verifies PPL-SPEC-001459
*/
bool
fold_direct_product_coordinate_bounds_and_periods() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_congruence((A %= 2) / 7);
  dp.refine_with_congruence((B %= 2) / 14);
  dp.refine_with_congruence((C %= 2) / 21);
  dp.refine_with_constraint(A <= 5);
  dp.refine_with_constraint(B <= 10);
  dp.refine_with_constraint(C <= 0);
  dp.refine_with_constraint(C >= 0);

  Variables_Set to_fold;
  to_fold.insert(A);
  to_fold.insert(C);

  dp.fold_space_dimensions(to_fold, B);

  Product known_dp(1);
  known_dp.refine_with_congruence((A %= 2) / 7);
  known_dp.refine_with_constraint(A <= 10);

  bool ok = (dp == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// time_elapse_assign(y)
/*!
  @verifies PPL-SPEC-001461
*/
bool
direct_product_time_elapse_preserves_remaining_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp1(3);
  dp1.refine_with_constraint(A >= 0);
  dp1.refine_with_constraint(B >= 0);
  dp1.refine_with_constraint(A + B >= 3);
  dp1.refine_with_constraint(2*A - B == 0);
  dp1.refine_with_constraint(3*A + C == 0);
  dp1.refine_with_congruence(3*A %= 0);

  Product dp2(3);
  dp2.refine_with_constraint(7*C == 4);
  dp2.refine_with_constraint(7*B == -1);
  dp2.refine_with_constraint(7*A == 3);

  dp1.time_elapse_assign(dp2);

  Product known_dp(3);
  known_dp.refine_with_constraint(5*A - 13*B - 7*C == 0);
  known_dp.refine_with_constraint(3*A + C >= 0);
  known_dp.refine_with_constraint(A + B >= 3);
  known_dp.refine_with_constraint(4*A - 3*C >= 13);
  known_dp.refine_with_congruence((65*A - B %= 0) / 7);
  known_dp.refine_with_congruence(21*A %= 0);
  known_dp.refine_with_constraint(A >= 0);

  bool ok = (dp1 == known_dp);

  print_congruences(dp1, "*** dp1.time_elapse_assign(dp1) congruences ***");
  print_constraints(dp1, "*** dp1.time_elapse_assign(dp1) constraints ***");
  print_congruences(dp2, "*** dp2.time_elapse_assign(dp2) congruences ***");
  print_constraints(dp2, "*** dp2.time_elapse_assign(dp2) constraints ***");

  return ok;
}

// topological_closure_assign
/*!
  @verifies PPL-SPEC-001461
*/
bool
direct_product_closure_closes_strict_polyhedral_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(B >= 0);
  dp.refine_with_constraint(4*A + C == 0);
  dp.refine_with_constraint(2*A - B == 0);
  dp.refine_with_congruence(4*A %= 0);
  dp.refine_with_constraint(A > 0);

  dp.topological_closure_assign();

  Product known_dp(3);
  known_dp.refine_with_constraint(B >= 0);
  known_dp.refine_with_constraint(4*A + C == 0);
  known_dp.refine_with_constraint(2*A - B == 0);
  known_dp.refine_with_congruence(4*A %= 0);
  known_dp.refine_with_constraint(A >= 0);

  bool ok = (dp.is_topologically_closed() && dp == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// widening_assign
/*!
  @verifies PPL-SPEC-001463
*/
bool
direct_product_widening_keeps_stable_coordinate_period() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp_prev(3);
  dp_prev.refine_with_constraint(C == 0);
  dp_prev.refine_with_constraint(A - B >= 1);
  dp_prev.refine_with_constraint(A <= 2);
  dp_prev.refine_with_constraint(B >= 0);
  dp_prev.refine_with_congruence((B %= 0) / 2);
  dp_prev.refine_with_congruence(3*A %= 0);

  print_congruences(dp_prev, "*** dp_prev congruences ***");
  print_constraints(dp_prev, "*** dp_prev constraints ***");

  Product dp(3);
  dp.refine_with_constraint(C == 0);
  dp.refine_with_constraint(A <= 2);
  dp.refine_with_constraint(B >= 0);
  dp.refine_with_constraint(2*A - B >= 2);
  dp.refine_with_constraint(B >= 0);
  dp.refine_with_congruence(6*A %= 0);
  dp.refine_with_congruence((B %= 0) / 2);

  dp.upper_bound_assign(dp_prev);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  dp.widening_assign(dp_prev);

  Product known_dp(3);
  known_dp.refine_with_constraint(C == 0);
  known_dp.refine_with_constraint(A <= 2);
  known_dp.refine_with_constraint(B >= 0);
  known_dp.refine_with_congruence((B %= 0) / 2);

  bool ok = (dp == known_dp);

  print_congruences(dp, "*** dp.widening_assign(dp_prev) congruences ***");
  print_constraints(dp, "*** dp.widening_assign(dp_prev) constraints ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(direct_product_reports_ambient_dimension);
  DO_TEST(direct_product_affine_dimension_tracks_component_equalities);
  DO_TEST(direct_product_containment_combines_bounds_and_periods);
  DO_TEST(direct_product_strict_containment_distinguishes_equality);
  DO_TEST(direct_product_intersection_combines_component_refinements);
  DO_TEST(direct_product_join_combines_coordinate_bound_and_period);
  DO_TEST(exact_direct_product_join_preserves_shared_coordinate_equality);
  DO_TEST(direct_product_difference_keeps_both_exclusion_branches);
  DO_TEST(embed_direct_product_dimensions_as_free_coordinates);
  DO_TEST(project_new_direct_product_dimensions_to_zero);
  DO_TEST(concatenate_direct_product_coordinate_frames);
  DO_TEST(remove_selected_direct_product_coordinates);
  DO_TEST(remove_higher_direct_product_coordinates);
  DO_TEST(map_direct_product_coordinates_preserves_coupled_period);
  DO_TEST(expand_direct_product_coordinate_constraints);
  DO_TEST(fold_direct_product_coordinate_bounds_and_periods);
  DO_TEST_F8(direct_product_time_elapse_preserves_remaining_lower_bound);
  DO_TEST(direct_product_closure_closes_strict_polyhedral_bounds);
  DO_TEST(direct_product_widening_keeps_stable_coordinate_period);
END_MAIN
