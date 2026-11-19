/* Test Product<>::is_bounded().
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

// is_bounded().
/*!
 * @verifies PPL-SPEC-001444
 */
bool
coordinate_equalities_make_product_bounded() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  prp.refine_with_congruence((A %= 0) / 0);
  prp.refine_with_congruence((B %= 0) / 0);
  prp.refine_with_constraint(B <= 0);

  bool ok = prp.is_bounded();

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

// Every row has a literal geometric oracle.  Proper congruences constrain
// spacing, not magnitude; a free coordinate makes a nonempty set unbounded.
/*!
  @verifies PPL-SPEC-001444
*/
template <typename P>
bool
boundedness_geometry_matrix() {
  const Variable A(0);
  const Variable B(1);
  for (unsigned c = 0; c != 12; ++c) {
    const dimension_type dim = c < 2 ? 0 : (c < 9 ? 1 : 2);
    P value(dim, (c == 1 || c == 3) ? EMPTY : UNIVERSE);
    switch (c) {
    case 4:
      value.refine_with_constraint(A >= -2);
      value.refine_with_constraint(A <= 3);
      break;
    case 5:
      value.refine_with_constraint(A > -2);
      value.refine_with_constraint(A < 3);
      break;
    case 6:
      value.refine_with_constraint(A >= -2);
      break;
    case 7:
      value.refine_with_congruence((A %= 1) / 3);
      break;
    case 8:
      value.refine_with_constraint(A >= 1);
      value.refine_with_constraint(A <= 1);
      break;
    case 9:
      value.refine_with_constraint(A + B == 1);
      break;
    case 10:
      value.refine_with_constraint(A >= -2);
      value.refine_with_constraint(A <= 2);
      value.refine_with_constraint(B == 1);
      value.refine_with_congruence((A %= 0) / 2);
      break;
    case 11:
      value.refine_with_constraint(A < 0);
      value.refine_with_constraint(A >= 0);
      break;
    default:
      break;
    }
    const bool expected = c < 2 || c == 3 || c == 4 || c == 5
      || c == 8 || c == 10 || c == 11;
    // The first query reduces a dirty value; the second uses its cached flag.
    if (value.is_bounded() != expected || value.is_bounded() != expected
        || !value.OK()) {
      nout << "boundedness geometry row " << c << " failed\n";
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
boundedness_mutation_history() {
  const Variable A(0);
  const Variable B(1);
  for (int lower = -3; lower <= 2; ++lower) {
    P value(1);
    if (value.is_bounded())
      return false;
    value.refine_with_constraint(A >= lower);
    if (value.is_bounded())
      return false;
    value.refine_with_constraint(A <= lower + 2);
    if (!value.is_bounded())
      return false;
    P copy(value);
    value.add_space_dimensions_and_embed(1);
    if (value.is_bounded() || !copy.is_bounded())
      return false;
    value.refine_with_constraint(B == lower);
    if (!value.is_bounded())
      return false;
    value.unconstrain(A);
    if (value.is_bounded())
      return false;
    value.m_swap(copy);
    if (!value.is_bounded() || copy.is_bounded())
      return false;
    copy = value;
    copy.add_space_dimensions_and_project(1);
    if (!copy.is_bounded())
      return false;
    copy.remove_higher_space_dimensions(1);
    if (!copy.is_bounded() || !copy.OK() || !value.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_boundedness_matches_literal_geometry_in_both_orders() {
  return boundedness_geometry_matrix<Poly_Grid_Smash>()
    && boundedness_geometry_matrix<Grid_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
constraints_boundedness_matches_literal_geometry_in_both_orders() {
  return boundedness_geometry_matrix<Poly_Grid_Constraints>()
    && boundedness_geometry_matrix<Grid_Poly_Constraints>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
smash_boundedness_survives_cached_mutations_and_value_transfers() {
  return boundedness_mutation_history<Poly_Grid_Smash>()
    && boundedness_mutation_history<Grid_Poly_Smash>();
}

/*!
  @verifies PPL-SPEC-001444
*/
bool
constraints_boundedness_survives_cached_mutations_and_value_transfers() {
  return boundedness_mutation_history<Poly_Grid_Constraints>()
    && boundedness_mutation_history<Grid_Poly_Constraints>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(coordinate_equalities_make_product_bounded);
  DO_TEST(smash_boundedness_matches_literal_geometry_in_both_orders);
  DO_TEST(constraints_boundedness_matches_literal_geometry_in_both_orders);
  DO_TEST(smash_boundedness_survives_cached_mutations_and_value_transfers);
  DO_TEST(constraints_boundedness_survives_cached_mutations_and_value_transfers);
END_MAIN
