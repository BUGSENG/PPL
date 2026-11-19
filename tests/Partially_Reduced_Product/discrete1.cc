/* Test Product<>::is_discrete().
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

// is_discrete(), due to grid.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
discrete_grid_component_makes_reduced_product_discrete() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_constraint(A == 1);
  prp.refine_with_constraint(B == 2);
  prp.refine_with_constraint(C <= 3);
  prp.refine_with_congruence((C %= 0) / 3);

  bool ok = prp.is_discrete();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_discrete(), due to polyhedron.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
singleton_polyhedron_component_makes_reduced_product_discrete() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  prp.refine_with_constraint(A <= 3);
  prp.refine_with_constraint(A >= 3);
  prp.refine_with_constraint(B == 0);

  bool ok = prp.is_discrete();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// is_discrete() is false, as the components are not discrete
// although the intersection is discrete..
/*!
 * @verifies PPL-SPEC-001444
 */
bool
componentwise_discreteness_can_miss_discrete_intersection() {
  Variable A(0);
  Variable B(1);

  Product prp(3);
  prp.refine_with_congruence((A - B %= 0) / 0);
  prp.refine_with_constraint(B >= 0);
  prp.refine_with_constraint(B <= 0);

  bool ok = !prp.is_discrete();

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Smash_Product Poly_Grid_Smash;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<Grid, NNC_Polyhedron>::Smash_Product Grid_Poly_Smash;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product
  Poly_Grid_Constraints;
/*!
  @verifies PPL-SPEC-001444
*/
typedef Domain_Product<Grid, NNC_Polyhedron>::Constraints_Product
  Grid_Poly_Constraints;

/*!
  @verifies PPL-SPEC-001444
*/
template <typename P, bool Share_Constraints>
bool
discreteness_rank_matrix() {
  const Variable A(0);
  const Variable B(1);
  for (unsigned c = 0; c != 10; ++c) {
    const dimension_type dim = c < 2 ? 0 : (c < 6 ? 1 : 2);
    P value(dim, (c == 1 || c == 3) ? EMPTY : UNIVERSE);
    switch (c) {
    case 4:
      value.refine_with_congruence((A %= 1) / 3);
      break;
    case 5:
      value.refine_with_constraint(A >= 1);
      value.refine_with_constraint(A <= 1);
      break;
    case 6:
      value.refine_with_congruence((A %= 0) / 2);
      break;
    case 7:
      value.refine_with_congruence((A %= 0) / 2);
      value.refine_with_congruence((B %= 1) / 3);
      break;
    case 8:
      value.refine_with_constraint(A >= -2);
      value.refine_with_constraint(A <= 2);
      value.refine_with_constraint(B >= 1);
      value.refine_with_constraint(B <= 1);
      value.refine_with_congruence((A %= 0) / 2);
      break;
    case 9:
      value.refine_with_congruence((A %= 0) / 2);
      value.refine_with_congruence((A %= 1) / 2);
      break;
    default:
      break;
    }
    // Row 8 has a continuous NNC segment and a grid with a free B coordinate.
    // Exchanging the equality B == 1 makes only the latter grid discrete.
    const bool expected = c < 2 || c == 3 || c == 4 || c == 5
      || c == 7 || c == 9 || (c == 8 && Share_Constraints);
    if (value.is_discrete() != expected || value.is_discrete() != expected
        || !value.OK()) {
      nout << "discreteness rank row " << c << " failed\n";
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001444
*/
template <typename P>
bool
discreteness_mutation_history() {
  const Variable A(0);
  const Variable B(1);
  for (int modulus = 2; modulus <= 5; ++modulus) {
    P value(2);
    if (value.is_discrete())
      return false;
    value.refine_with_congruence((A %= 1) / modulus);
    if (value.is_discrete())
      return false;
    value.refine_with_congruence((B %= -1) / (modulus + 1));
    if (!value.is_discrete())
      return false;
    P saved(value);
    value.unconstrain(B);
    if (value.is_discrete() || !saved.is_discrete())
      return false;
    value.m_swap(saved);
    if (!value.is_discrete() || saved.is_discrete())
      return false;
    saved = value;
    saved.add_space_dimensions_and_embed(1);
    if (saved.is_discrete())
      return false;
    saved.remove_higher_space_dimensions(2);
    if (!saved.is_discrete())
      return false;
    saved.add_space_dimensions_and_project(1);
    if (!saved.is_discrete() || !saved.OK() || !value.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_discreteness_distinguishes_lattice_rank_and_polyhedral_points() {
  return discreteness_rank_matrix<Poly_Grid_Smash, false>()
    && discreteness_rank_matrix<Grid_Poly_Smash, false>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
constraints_discreteness_exchanges_only_equalities_needed_for_rank() {
  return discreteness_rank_matrix<Poly_Grid_Constraints, true>()
    && discreteness_rank_matrix<Grid_Poly_Constraints, true>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_discreteness_survives_cached_rank_changes_and_value_transfers() {
  return discreteness_mutation_history<Poly_Grid_Smash>()
    && discreteness_mutation_history<Grid_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
constraints_discreteness_survives_cached_rank_changes_and_value_transfers() {
  return discreteness_mutation_history<Poly_Grid_Constraints>()
    && discreteness_mutation_history<Grid_Poly_Constraints>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(discrete_grid_component_makes_reduced_product_discrete);
  DO_TEST(singleton_polyhedron_component_makes_reduced_product_discrete);
  DO_TEST(componentwise_discreteness_can_miss_discrete_intersection);
  DO_TEST(smash_discreteness_distinguishes_lattice_rank_and_polyhedral_points);
  DO_TEST(constraints_discreteness_exchanges_only_equalities_needed_for_rank);
  DO_TEST(smash_discreteness_survives_cached_rank_changes_and_value_transfers);
  DO_TEST(constraints_discreteness_survives_cached_rank_changes_and_value_transfers);
END_MAIN
