/* Test Partially_Reduced_Product<>:: Shape_Preserving_Reduction()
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

/*!
  @verifies PPL-SPEC-001441
*/
typedef NNC_Polyhedron Poly;

#ifdef REVERSED_TESTS
/*!
  @verifies PPL-SPEC-001441
*/
typedef Domain_Product<Grid, Poly>::Shape_Preserving_Product SHPProduct;
#else
/*!
  @verifies PPL-SPEC-001441
*/
typedef Domain_Product<Poly, Grid>::Shape_Preserving_Product SHPProduct;
#endif
namespace {

// Shape_Preserving_Reduction with non-strict constraints and
// equality found. Positive coefficients.
/*!
  @verifies PPL-SPEC-001441
*/
bool
shape_preserving_reduction_finds_unique_positive_residue() {
  Variable A(0);
  Variable B(1);

  SHPProduct shpp(2);
  Constraint_System cs;
  cs.insert(4*A >= 6);
  cs.insert(4*A <= 17);
  shpp.refine_with_constraints(cs);
  shpp.refine_with_congruence((A %= 0)/ 2);

  SHPProduct known_shpp(2);

  known_shpp.refine_with_constraint(A >= 2);
  known_shpp.refine_with_constraint(A <= 4);
  known_shpp.refine_with_congruence((A %= 0)/ 2);

  bool ok = shpp.OK() && shpp == known_shpp;

  print_congruences(shpp, "*** after ok check: shpp congruences ***");
  print_constraints(shpp, "*** after ok check: shpp constraints ***");

  return ok;
}

// Shape_Preserving_Reduction with non-strict constraints and
// constraints tightened. Negative coefficients.
/*!
  @verifies PPL-SPEC-001441
*/
bool
shape_preserving_reduction_tightens_negative_rational_bounds() {
  Variable A(0);
  Variable B(1);

  SHPProduct shpp(2);
  Constraint_System cs;
  cs.insert(4*A >= -5);
  cs.insert(4*A <= -1);
  shpp.refine_with_constraints(cs);
  shpp.refine_with_congruence((2*A %= 0)/ 1);

  SHPProduct known_shpp(2);

  known_shpp.refine_with_constraint(A >= -1);
  known_shpp.refine_with_constraint(2*A <= -1);
  known_shpp.refine_with_congruence((2*A %= 0)/ 1);

  bool ok = shpp.OK() && shpp == known_shpp;

  print_congruences(shpp, "*** after ok check: shpp congruences ***");
  print_constraints(shpp, "*** after ok check: shpp constraints ***");

  return ok;
}

// Shape_Preserving_Reduction with strict bounds.
/*!
  @verifies PPL-SPEC-001441
*/
bool
shape_preserving_reduction_tightens_strict_interval() {
  Variable A(0);
  Variable B(1);

  SHPProduct shpp(2);
  Constraint_System cs;
  cs.insert(A > 1);
  cs.insert(A < 5);
  shpp.refine_with_constraints(cs);
  shpp.refine_with_congruence((A %= 0)/ 2);

  SHPProduct known_shpp(2);

  known_shpp.refine_with_constraint(A >= 2);
  known_shpp.refine_with_constraint(A <= 4);
  known_shpp.refine_with_congruence((A %= 0)/ 2);

  bool ok = shpp.OK() && shpp == known_shpp;

  print_congruences(shpp, "*** after ok check: shpp congruences ***");
  print_constraints(shpp, "*** after ok check: shpp constraints ***");

  return ok;
}

// Shape_Preserving_Reduction where an equality is found, not found
// by the congruences reduction.
/*!
  @verifies PPL-SPEC-001441
*/
bool
shape_preserving_reduction_finds_relational_equality() {
  Variable A(0);
  Variable B(1);

  SHPProduct shpp(2);
  Constraint_System cs;
  cs.insert(A + B >= 1);
  cs.insert(A + B <= 3);
  shpp.refine_with_constraints(cs);
  shpp.refine_with_congruence((A %= 0)/ 2);
  shpp.refine_with_congruence((B %= 0)/ 2);

  SHPProduct known_shpp(2);

  known_shpp.refine_with_constraint(A + B == 2);
  known_shpp.refine_with_congruence((A %= 0)/ 2);
  known_shpp.refine_with_congruence((B %= 0)/ 2);

  bool ok = shpp.OK() && shpp == known_shpp;

  print_congruences(shpp, "*** after ok check: shpp congruences ***");
  print_constraints(shpp, "*** after ok check: shpp constraints ***");

  return ok;
}

// The rational congruence 2*A = 1 (mod 3) gives the points
// ..., -5/2, -1, 1/2, 2, 7/2, ... (BagnaraDHMZ05TR, Section 2.3).
// Inside (-2, 3) the extreme points are -1 and 2.  Shape-preserving
// reduction tightens the interval to those bounds and retains the grid.
/*!
  @verifies PPL-SPEC-001441
*/
bool
shape_preserving_reduction_uses_extreme_grid_hyperplanes() {
  Variable A(0);
  SHPProduct shpp(1);
  shpp.refine_with_constraint(A > -2);
  shpp.refine_with_constraint(A < 3);
  shpp.refine_with_congruence((2*A %= 1) / 3);

  Poly known_poly(1);
  known_poly.add_constraint(A >= -1);
  known_poly.add_constraint(A <= 2);
  Grid known_grid(1);
  known_grid.add_congruence((2*A %= 1) / 3);

  // Compare the individual components with independent oracles, not
  // another product that would invoke the same reduction procedure.
#ifdef REVERSED_TESTS
  const Poly& poly = shpp.domain2();
  const Grid& grid = shpp.domain1();
#else
  const Poly& poly = shpp.domain1();
  const Grid& grid = shpp.domain2();
#endif
  print_constraints(poly, "*** reduced polyhedron ***");
  print_congruences(grid, "*** reduced grid ***");
  return shpp.OK() && poly == known_poly && grid == known_grid;
}

// Both components are nonempty, but no even integer lies strictly
// between 0 and 2.  Congruence reduction must empty both components.
/*!
  @verifies PPL-SPEC-001441
*/
bool
shape_preserving_reduction_propagates_empty_intersection() {
  Variable A(0);
  Poly poly(2);
  poly.add_constraint(A > 0);
  poly.add_constraint(A < 2);
  Grid grid(2);
  grid.add_congruence((A %= 0) / 2);
  if (poly.is_empty() || grid.is_empty()) {
    return false;
  }

  SHPProduct shpp(2);
  shpp.refine_with_constraints(poly.constraints());
  shpp.refine_with_congruences(grid.congruences());
  return shpp.is_empty()
    && shpp.domain1().is_empty() && shpp.domain2().is_empty()
    && shpp.domain1().space_dimension() == 2
    && shpp.domain2().space_dimension() == 2 && shpp.OK();
}

// A nonconstant expression has no discrete frequency in the universe
// grid.  It cannot tighten this halfspace, so both components stay as is.
/*!
  @verifies PPL-SPEC-001441
*/
bool
universe_grid_frequency_cannot_tighten_halfspace() {
  Variable A(0);
  Variable B(1);
  Poly known_poly(2);
  known_poly.add_constraint(3*A - 2*B > 1);
  const Grid known_grid(2);

  SHPProduct shpp(2);
  shpp.refine_with_constraints(known_poly.constraints());
#ifdef REVERSED_TESTS
  const Poly& poly = shpp.domain2();
  const Grid& grid = shpp.domain1();
#else
  const Poly& poly = shpp.domain1();
  const Grid& grid = shpp.domain2();
#endif
  print_constraints(poly, "*** unchanged halfspace ***");
  print_congruences(grid, "*** unchanged universe grid ***");
  return poly == known_poly && grid == known_grid && shpp.OK();
}

/*!
  @verifies PPL-SPEC-001441
*/
bool
check_literal_components(const SHPProduct& product, const Poly& expected_poly,
                         const Grid& expected_grid) {
#ifdef REVERSED_TESTS
  const Poly& poly = product.domain2();
  const Grid& grid = product.domain1();
#else
  const Poly& poly = product.domain1();
  const Grid& grid = product.domain2();
#endif
  print_constraints(poly, "*** reduced polyhedron ***");
  print_congruences(grid, "*** reduced grid ***");
  return poly == expected_poly && grid == expected_grid && product.OK();
}

// Only the sum has a discrete frequency: S = A+B = 1/2 + (3/2)Z.
// The strict strip -4/3 < S < 10/3 retains the levels -1, 1/2 and 2.
/*!
  @verifies PPL-SPEC-001441
*/
bool
correlated_rational_strip() {
  Variable A(0);
  Variable B(1);
  SHPProduct product(2);
  product.refine_with_congruence((2*A + 2*B %= 1) / 3);
  product.refine_with_constraint(3*A + 3*B > -4);
  product.refine_with_constraint(3*A + 3*B < 10);

  Poly expected_poly(2);
  expected_poly.add_constraint(A + B >= -1);
  expected_poly.add_constraint(A + B <= 2);
  Grid expected_grid(2);
  expected_grid.add_congruence((2*A + 2*B %= 1) / 3);
  return check_literal_components(product, expected_poly, expected_grid);
}

// T = 3A-2B is 1 modulo 4.  Neither A nor B is bounded individually;
// the two oblique facets retain exactly the levels T = 1 and T = 5.
/*!
  @verifies PPL-SPEC-001441
*/
bool
oblique_signed_facets() {
  Variable A(0);
  Variable B(1);
  const Linear_Expression expression = 3*A - 2*B;
  SHPProduct product(2);
  product.refine_with_congruence((expression %= 1) / 4);
  product.refine_with_constraint(2*expression >= -5);
  product.refine_with_constraint(3*expression <= 20);

  Poly expected_poly(2);
  expected_poly.add_constraint(expression >= 1);
  expected_poly.add_constraint(expression <= 5);
  Grid expected_grid(2);
  expected_grid.add_congruence((expression %= 1) / 4);
  return check_literal_components(product, expected_poly, expected_grid);
}

// A is odd and B is a multiple of 3, so A+B has unit frequency.
// The strip 1/2 < A+B < 3/2 forces A+B = 1, although the two separate
// grid congruences have unbounded ranges in the original polyhedron.
/*!
  @verifies PPL-SPEC-001441
*/
bool
derived_sum_equality() {
  Variable A(0);
  Variable B(1);
  SHPProduct product(2);
  product.refine_with_congruence((A %= 1) / 2);
  product.refine_with_congruence((B %= 0) / 3);
  product.refine_with_constraint(2*A + 2*B > 1);
  product.refine_with_constraint(2*A + 2*B < 3);

  Poly expected_poly(2);
  expected_poly.add_constraint(A + B == 1);
  // Independently, B = 3m and A = 1-B must be odd, hence m is even.
  Grid expected_grid(2, EMPTY);
  expected_grid.add_grid_generator(grid_point(A));
  expected_grid.add_grid_generator(parameter(6*A - 6*B));
  return check_literal_components(product, expected_poly, expected_grid);
}

// Independent rational periods occur along the sum and difference.
// S has period 4/3 and bounds [-5/6,1/2]; T=A-B has period 2/3
// and bounds [-1/3,1/3].  Neither coordinate
// bound is used as a substitute for these two literal facet directions.
/*!
  @verifies PPL-SPEC-001441
*/
bool
two_rational_facet_directions() {
  Variable A(0);
  Variable B(1);
  SHPProduct product(2);
  product.refine_with_congruence((6*A + 6*B %= 3) / 8);
  product.refine_with_congruence((3*A - 3*B %= 1) / 2);
  product.refine_with_constraint(A + B > -1);
  product.refine_with_constraint(A + B < 1);
  product.refine_with_constraint(A - B > -1);
  product.refine_with_constraint(A - B < 1);

  Poly expected_poly(2);
  expected_poly.add_constraint(6*A + 6*B >= -5);
  expected_poly.add_constraint(2*A + 2*B <= 1);
  expected_poly.add_constraint(3*A - 3*B >= -1);
  expected_poly.add_constraint(3*A - 3*B <= 1);
  Grid expected_grid(2);
  expected_grid.add_congruence((6*A + 6*B %= 3) / 8);
  expected_grid.add_congruence((3*A - 3*B %= 1) / 2);
  return check_literal_components(product, expected_poly, expected_grid);
}

// S=2A-B has levels 1/4+(3/2)Z, so S>-1 tightens to S>=1/4.
// B has no discrete frequency and its strict cutoff must stay intact.
/*!
  @verifies PPL-SPEC-001441
*/
bool
one_sided_frequency_with_free_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  SHPProduct product(3);
  product.refine_with_congruence((8*A - 4*B %= 1) / 6);
  product.refine_with_constraint(2*A - B > -1);
  product.refine_with_constraint(B < 3);
  product.refine_with_constraint(C == 2);

  Poly expected_poly(3);
  expected_poly.add_constraint(8*A - 4*B >= 1);
  expected_poly.add_constraint(B < 3);
  expected_poly.add_constraint(C == 2);
  Grid expected_grid(3);
  expected_grid.add_congruence((8*A - 4*B %= 1) / 6);
  expected_grid.add_constraint(C == 2);
  return check_literal_components(product, expected_poly, expected_grid);
}

// A := A-B+1 changes the sum S=A+B into T=A+2B=S+1.  After an
// earlier reduction, the new strip 1/2<T<5/2 selects only T=3/2.
// This equality must reach both components; a saved copy keeps S.
/*!
  @verifies PPL-SPEC-001441
*/
bool
affine_update_and_single_level_history() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  SHPProduct product(3);
  product.refine_with_congruence((2*A + 2*B %= 1) / 3);
  product.refine_with_constraint(3*A + 3*B > -4);
  product.refine_with_constraint(3*A + 3*B < 10);
  product.refine_with_constraint(C == 2);

  Poly initial_poly(3);
  initial_poly.add_constraint(A + B >= -1);
  initial_poly.add_constraint(A + B <= 2);
  initial_poly.add_constraint(C == 2);
  Grid initial_grid(3);
  initial_grid.add_congruence((2*A + 2*B %= 1) / 3);
  initial_grid.add_constraint(C == 2);
  bool ok = check_literal_components(product, initial_poly, initial_grid);
  const SHPProduct original(product);

  product.affine_image(A, A - B + 1);
  Poly transformed_poly(3);
  transformed_poly.add_constraint(A + 2*B >= 0);
  transformed_poly.add_constraint(A + 2*B <= 3);
  transformed_poly.add_constraint(C == 2);
  Grid transformed_grid(3);
  transformed_grid.add_congruence((2*A + 4*B %= 3) / 3);
  transformed_grid.add_constraint(C == 2);
  ok &= check_literal_components(product, transformed_poly, transformed_grid);

  product.refine_with_constraint(2*A + 4*B > 1);
  product.refine_with_constraint(2*A + 4*B < 5);
  Poly final_poly(3);
  final_poly.add_constraint(2*A + 4*B == 3);
  final_poly.add_constraint(C == 2);
  Grid final_grid(3);
  final_grid.add_constraint(2*A + 4*B == 3);
  final_grid.add_constraint(C == 2);
  ok &= check_literal_components(product, final_poly, final_grid);
  ok &= check_literal_components(original, initial_poly, initial_grid);
  return ok;
}

// Aligned strict endpoints exclude an admitted lattice level. The width
// leaves several levels, so congruence reduction cannot isolate one first.
/*! @verifies PPL-SPEC-001441 */
bool
strict_facets_advance_past_the_zero_residue() {
  const Variable A(0);
  for (int period : {1, 2}) {
    SHPProduct product(2);
    product.refine_with_congruence((A %= 0) / period);
    product.refine_with_constraint(A > -2*period);
    product.refine_with_constraint(A < 2*period);
    Poly expected_poly(2);
    expected_poly.add_constraint(A >= -period);
    expected_poly.add_constraint(A <= period);
    Grid expected_grid(2);
    expected_grid.add_congruence((A %= 0) / period);
    if (!check_literal_components(product, expected_poly, expected_grid))
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(shape_preserving_reduction_finds_unique_positive_residue);
  DO_TEST(shape_preserving_reduction_tightens_negative_rational_bounds);
  DO_TEST(shape_preserving_reduction_tightens_strict_interval);
  DO_TEST(shape_preserving_reduction_finds_relational_equality);
  DO_TEST(shape_preserving_reduction_uses_extreme_grid_hyperplanes);
  DO_TEST(shape_preserving_reduction_propagates_empty_intersection);
  DO_TEST(universe_grid_frequency_cannot_tighten_halfspace);
  DO_TEST(correlated_rational_strip);
  DO_TEST(oblique_signed_facets);
  DO_TEST(derived_sum_equality);
  DO_TEST(two_rational_facet_directions);
  DO_TEST(strict_facets_advance_past_the_zero_residue);
  DO_TEST(one_sided_frequency_with_free_coordinate);
  DO_TEST(affine_update_and_single_level_history);
END_MAIN
