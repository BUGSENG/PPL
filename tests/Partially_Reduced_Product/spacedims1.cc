/* Test
   Product<NNC_Polyhedron, Grid>::add_space_dimensions_and_embed() and
   Product<NNC_Polyhedron, Grid>::add_space_dimensions_and_project() and
   Product<NNC_Polyhedron, Grid>::remove_space_dimensions() and
   Product<NNC_Polyhedron, Grid>::remove_higher_space_dimensions() and
   Product<NNC_Polyhedron, Grid>::fold_space_dimensions() and
   Product<NNC_Polyhedron, Grid>::expand_space_dimension() and
   Product<NNC_Polyhedron, Grid>::map_space_dimensions().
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
  @verifies PPL-SPEC-001459
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// add_space_dimensions_and_embed()
/*!
 * @verifies PPL-SPEC-001459
 */
bool
embed_product_dimensions_as_free_coordinates() {
  Variable A(0);
  Variable B(1);

  Product prp1(2);
  prp1.refine_with_constraint(A >= 0);
  prp1.refine_with_congruence((A %= 0) / 2);

  prp1.add_space_dimensions_and_embed(3);

  Product known_prp(5);
  known_prp.refine_with_congruence((A %= 0) / 2);
  known_prp.refine_with_constraint(A >= 0);

  bool ok = (prp1 == known_prp);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  return ok;
}

// add_space_dimensions_and_project()
/*!
 * @verifies PPL-SPEC-001459
 */
bool
project_new_product_dimensions_to_zero() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp1(2);
  prp1.refine_with_constraint(A >= 0);
  prp1.refine_with_congruence((A %= 0) / 2);

  prp1.add_space_dimensions_and_project(1);

  Product known_prp(3);
  known_prp.refine_with_congruence((A %= 0) / 2);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_constraint(C == 0);

  bool ok = (prp1 == known_prp);

  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  return ok;
}

// remove_space_dimensions()
/*!
 * @verifies PPL-SPEC-001459
 */
bool
remove_selected_product_coordinates() {
  Variable A(0);
  Variable C(2);
  Variable D(3);

  Product prp(4);
  prp.refine_with_constraint(A >= 0);
  prp.refine_with_congruence((A %= 0) / 2);
  prp.refine_with_congruence((A - C %= 0) / 2);

  Variables_Set vars;
  vars.insert(C);
  vars.insert(D);

  prp.remove_space_dimensions(vars);

  Product known_prp(2);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_congruence((A %= 0) / 2);

  bool ok = (prp == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp ***");

  return ok;
}

// remove_higher_space_dimensions()
/*!
 * @verifies PPL-SPEC-001459
 */
bool
remove_higher_product_coordinates() {
  Variable A(0);
  Variable C(2);
  Variable D(3);

  Product prp(4);
  prp.refine_with_constraint(A >= 0);
  prp.refine_with_congruence((A %= 0) / 2);
  prp.refine_with_congruence((A - C %= 0) / 2);

  prp.remove_higher_space_dimensions(2);

  Product known_prp(2);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_congruence((A %= 0) / 2);

  bool ok = (prp == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// map_space_dimensions()
/*!
 * @verifies PPL-SPEC-001459
 */
bool
map_product_coordinates_preserves_coupled_period() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  prp.refine_with_constraint(A >= 0);
  prp.refine_with_congruence((A - B %= 0) / 2);

  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  prp.map_space_dimensions(function);

  Product known_prp(2);
  known_prp.refine_with_constraint(B >= 0);
  known_prp.refine_with_congruence((B - A %= 0) / 2);

  bool ok = (prp == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// expand_space_dimension()
/*!
  @verifies PPL-SPEC-001459
*/
bool
  expand_product_coordinate_bounds_and_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Product prp(3);
  prp.refine_with_congruence((A + B %= 2) / 7);
  prp.refine_with_constraint(A >= 0);

  prp.expand_space_dimension(A, 1);

  Product known_prp(4);
  known_prp.refine_with_congruence((A + B %= 2) / 7);
  known_prp.refine_with_congruence((D + B %= 2) / 7);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_constraint(D >= 0);

  bool ok = (prp == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// fold_space_dimensions()
/*!
 * @verifies PPL-SPEC-001459
 */
bool
fold_product_coordinate_bounds_and_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_congruence((A %= 2) / 7);
  prp.refine_with_congruence((B %= 2) / 14);
  prp.refine_with_congruence((C %= 2) / 21);
  prp.refine_with_constraint(A <= 5);
  prp.refine_with_constraint(B <= 10);
  prp.refine_with_constraint(C <= 0);
  prp.refine_with_constraint(C >= 0);

  Variables_Set to_fold;
  to_fold.insert(A);
  to_fold.insert(C);

  prp.fold_space_dimensions(to_fold, B);

  Product known_prp(1);
  known_prp.refine_with_congruence((A %= 2) / 7);
  known_prp.refine_with_constraint(A <= 10);

  bool ok = (prp == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// max_space_dimension().
/*!
  @verifies PPL-SPEC-001434
*/
bool
product_dimension_capacity_is_bounded_by_components() {
  dimension_type msd1 = NNC_Polyhedron::max_space_dimension();
  nout << "NNCPolyhedron max space dimension = "
       << msd1 << endl;
  dimension_type msd2 = Grid::max_space_dimension();
  nout << "Grid max space dimension = "
       << msd2 << endl;
  dimension_type msd = Product::max_space_dimension();
  bool ok = (msd <= msd1 && msd <= msd2);

  nout << "Product max space dimension = "
       << msd << endl << endl;

  return ok;
}

// Attempt to construct a product with too many dimensions.
/*!
  @verifies PPL-SPEC-001434
*/
bool
product_construction_rejects_dimension_capacity_overflow() {
  try {
    // This is an invalid use of the constructor of a product:
    // it is illegal to (try to) build a product with a dimension
    // greater than max_space_dimension().
    Product pg(Product::max_space_dimension() + 2);

    // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}


/*!
  @verifies PPL-SPEC-001459
*/
Product literal_separated_product() {
  const Variable A(0), B(1), C(2);
  Product result(4);
  result.refine_with_constraint(A >= 0);
  result.refine_with_constraint(A <= 3);
  result.refine_with_constraint(B == A + 1);
  result.refine_with_congruence((C %= 1) / 2);
  return result;
}
/*!
  @verifies PPL-SPEC-001459
*/
Product literal_cylinder_product(bool release_a, bool release_b, bool release_c) {
  const Variable A(0), B(1), C(2);
  Product result(4);
  if (!release_a) {
    result.refine_with_constraint(A >= 0);
    result.refine_with_constraint(A <= 3);
  }
  if (!release_b) {
    if (!release_a) result.refine_with_constraint(B == A + 1);
    else {
      result.refine_with_constraint(B >= 1);
      result.refine_with_constraint(B <= 4);
    }
  }
  if (!release_c) result.refine_with_congruence((C %= 1) / 2);
  return result;
}

/*!
  @verifies PPL-SPEC-001459
*/
bool product_cylindrification_releases_equalities_with_literal_remaining_bounds() {
  const Product input = literal_separated_product();
  for (dimension_type axis : {dimension_type(0), dimension_type(1)}) {
    Product result(input);
    result.unconstrain(Variable(axis));
    if (result != literal_cylinder_product(axis == 0, axis == 1, false)
        || result.constrains(Variable(axis)) || !result.constrains(Variable(2))) return false;
  }
  return input == literal_separated_product() && input.OK();
}
/*!
  @verifies PPL-SPEC-001459
*/
bool product_multi_axis_cylinders_keep_independent_modular_factors() {
  const Variable A(0), B(1), C(2);
  Product input = literal_separated_product();
  Variables_Set release; release.insert(A); release.insert(B);
  input.unconstrain(release);
  if (input != literal_cylinder_product(true, true, false)
      || input.constrains(A) || input.constrains(B) || !input.constrains(C)) return false;
  input.unconstrain(C);
  return input == Product(4, UNIVERSE) && !input.constrains(C) && input.OK();
}
/*!
  @verifies PPL-SPEC-001459
*/
bool product_partial_reordering_maps_bounded_and_discrete_factors() {
  const Variable A(0), B(1);
  const Product input = literal_separated_product();
  Product mapped(input);
  Partial_Function select; select.insert(1, 1); select.insert(2, 0);
  mapped.map_space_dimensions(select);
  Product expected(2);
  expected.refine_with_constraint(B >= 1);
  expected.refine_with_constraint(B <= 4);
  expected.refine_with_congruence((A %= 1) / 2);
  return mapped.space_dimension() == 2 && mapped == expected
    && input == literal_separated_product() && mapped.OK() && expected.OK();
}
/*!
  @verifies PPL-SPEC-001459
*/
bool product_empty_universe_and_identity_projection_histories() {
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    Product input(4, kind);
    input.unconstrain(Variable(0));
    Variables_Set release; release.insert(Variable(1)); release.insert(Variable(2));
    input.unconstrain(release);
    if (input != Product(4, kind)) return false;
    Partial_Function identity;
    for (dimension_type i = 0; i != 4; ++i) identity.insert(i, i);
    input.map_space_dimensions(identity);
    if (input != Product(4, kind) || !input.OK()) return false;
    Partial_Function empty;
    input.map_space_dimensions(empty);
    input.unconstrain(Variables_Set());
    if (input.space_dimension() != 0 || input != Product(0, kind) || !input.OK()) return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(embed_product_dimensions_as_free_coordinates);
  DO_TEST(project_new_product_dimensions_to_zero);
  DO_TEST(remove_selected_product_coordinates);
  DO_TEST(remove_higher_product_coordinates);
  DO_TEST(map_product_coordinates_preserves_coupled_period);
  DO_TEST(expand_product_coordinate_bounds_and_congruences);
  DO_TEST(fold_product_coordinate_bounds_and_congruences);
  DO_TEST(product_dimension_capacity_is_bounded_by_components);
  DO_TEST(product_construction_rejects_dimension_capacity_overflow);
  DO_TEST(product_cylindrification_releases_equalities_with_literal_remaining_bounds);
  DO_TEST(product_multi_axis_cylinders_keep_independent_modular_factors);
  DO_TEST(product_partial_reordering_maps_bounded_and_discrete_factors);
  DO_TEST(product_empty_universe_and_identity_projection_histories);
END_MAIN
