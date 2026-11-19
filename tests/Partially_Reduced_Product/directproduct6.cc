/* Test Grid::congruences().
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
site: https://bugseng.com/ppl .

Tests bounds_from_above(), bounds_from_below(), maximize() and minimize()
for the product domains */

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
  @verifies PPL-SPEC-001446
  @verifies PPL-SPEC-001456
  @verifies PPL-SPEC-001457
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Direct_Product Product;

namespace {

// Empty.
/*!
  @verifies PPL-SPEC-001444
*/
bool
direct_product_empty_product_bounds_constant_expression() {
  Product dp(7, EMPTY);

  bool ok = (dp.bounds_from_above(Linear_Expression(0))
             && dp.bounds_from_below(Linear_Expression(0)));

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Zero dimension empty.
/*!
  @verifies PPL-SPEC-001444
*/
bool
direct_product_zero_dimensional_empty_product_bounds_constant_expression() {
  Product dp(0, EMPTY);

  bool ok = (dp.bounds_from_above(Linear_Expression(3))
             && dp.bounds_from_below(Linear_Expression(3)));

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Zero dimension universe.
/*!
  @verifies PPL-SPEC-001444
*/
bool
direct_product_zero_dimensional_universe_bounds_constant_expression() {
  Product dp(0);

  bool ok = (dp.bounds_from_above(Linear_Expression(1))
             && dp.bounds_from_below(Linear_Expression(1)));

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Point.
/*!
  @verifies PPL-SPEC-001444
*/
bool
direct_product_rational_singleton_product_bounds_linear_form() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(A == 1);
  dp.refine_with_constraint(3*B == 2);

  Linear_Expression le = A + B;
  bool ok = dp.bounds_from_above(le)
    && dp.bounds_from_below(le);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// only one component is bounded.
/*!
  @verifies PPL-SPEC-001444
*/
bool
direct_product_one_bounded_component_bounds_shared_linear_form() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(A - B >= 1);
  dp.refine_with_constraint(A - B <= 1);
  dp.refine_with_congruence(3*B %= 2);

  Linear_Expression le = A - B;
  bool ok = dp.bounds_from_above(le)
    && dp.bounds_from_below(le);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Line and neither component is bounded.
/*!
  @verifies PPL-SPEC-001444
*/
bool
direct_product_line_product_leaves_varying_linear_form_unbounded() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(B == 1);

  Linear_Expression le = 2*A - B;

  bool ok = !dp.bounds_from_above(le)
    && !dp.bounds_from_below(le);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Empty. maximize() and minimize()
/*!
  @verifies PPL-SPEC-001446
*/
bool
direct_product_empty_product_has_no_extrema() {
  Product dp(7, EMPTY);

  Coefficient extr_n;
  Coefficient extr_d;
  bool dummy;

  bool ok = (!dp.maximize(Linear_Expression(0), extr_n, extr_d, dummy));

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Zero dimension empty.
/*!
  @verifies PPL-SPEC-001446
*/
bool
direct_product_zero_dimensional_empty_product_has_no_extrema() {
  Product dp(0, EMPTY);

  Coefficient extr_n;
  Coefficient extr_d;
  bool dummy;
  Generator pnt(point());

  bool ok = !dp.maximize(Linear_Expression(0), extr_n, extr_d, dummy)
    && !dp.maximize(Linear_Expression(0), extr_n, extr_d, dummy, pnt);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Zero dimension universe.
/*!
  @verifies PPL-SPEC-001446
*/
bool
direct_product_zero_dimensional_universe_has_constant_extrema() {
  Product dp(0);

  Coefficient extr_n, extr_d;
  bool dummy;
  Generator pnt(point());

  bool ok = dp.maximize(Linear_Expression(0), extr_n, extr_d, dummy)
    && dp.maximize(Linear_Expression(0), extr_n, extr_d, dummy, pnt);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Point.
/*!
  @verifies PPL-SPEC-001446
*/
bool
direct_product_rational_singleton_product_has_exact_extrema_and_witnesses() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(A == 1);
  dp.refine_with_constraint(3*B == 2);

  Linear_Expression le = A + B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());
  Generator known_pnt(point(3*A + 2*B, 3));
  bool max;
  bool min;

  bool ok = dp.maximize(le, max_n, max_d, max)
    && dp.minimize(le, min_n, min_d, min)
    && dp.maximize(le, max_n, max_d, max, pnt_max)
    && dp.minimize(le, min_n, min_d, min, pnt_min);

  ok = ok
    && max && min && max_n == 5 && max_d == 3 && min_n == 5 && min_d == 3
    && pnt_max == known_pnt && pnt_min == known_pnt;

  print_generator(pnt_max, "*** max point ***");
  print_generator(pnt_min, "*** min point ***");

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// only one component is bounded.
/*!
  @verifies PPL-SPEC-001446
*/
bool
direct_product_componentwise_extrema_select_tighter_available_component() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(A - B >= 1);
  dp.refine_with_constraint(A - B <= 1);
  dp.refine_with_congruence(3*B %= 2);
  Linear_Expression le = A - B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());
  bool max;
  bool min;

  bool ok = dp.maximize(le, max_n, max_d, max)
    && dp.minimize(le, min_n, min_d, min)
    && dp.maximize(le, max_n, max_d, max, pnt_max)
    && dp.minimize(le, min_n, min_d, min, pnt_min);

  ok = ok
    && max && min && max_n == 1 && max_d == 1 && min_n == 1 && min_d == 1
    && pnt_max == pnt_min;

  print_generator(pnt_max, "*** maximum point ***");

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Line and neither component is bounded.
/*!
  @verifies PPL-SPEC-001446
*/
bool
direct_product_line_product_has_no_finite_extrema() {
  Variable A(0);
  Variable B(1);

  Product dp(2);
  dp.refine_with_constraint(B == 1);

  Linear_Expression le = 2*A - B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());
  bool max;
  bool min;

  bool ok = !dp.maximize(le, max_n, max_d, max)
    && !dp.minimize(le, min_n, min_d, min)
    && !dp.maximize(le, max_n, max_d, max, pnt_max)
    && !dp.minimize(le, min_n, min_d, min, pnt_min);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// only one component is strictly bounded.
/*!
  @verifies PPL-SPEC-001446
*/
bool
direct_product_componentwise_extrema_of_strict_difference_interval() {
  Variable A(0);
  Variable B(1);

  Product dp(2);

  dp.refine_with_constraint(A - B > 0);
  dp.refine_with_constraint(A - B < 1);
  dp.refine_with_congruence(3*B %= 2);

  Linear_Expression le = A - B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());

  bool max;
  bool min;

  bool ok = dp.maximize(le, max_n, max_d, max)
    && dp.minimize(le, min_n, min_d, min)
    && dp.maximize(le, max_n, max_d, max, pnt_max)
    && dp.minimize(le, min_n, min_d, min, pnt_min);

  ok = ok && !max && !min;

  ok = ok && max_n == 1 && max_d == 1 && min_n == 0 && min_d == 1;

  print_generator(pnt_max, "*** maximum point ***");

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Non-empty product. bounded_affine_image/3
/*!
  @verifies PPL-SPEC-001456
*/
bool
direct_product_bounded_affine_image_preserves_product_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_congruence((A ==  0) / 0);
  dp.refine_with_congruence((B ==  0) / 0);
  dp.refine_with_congruence((C == -2) / 0);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  dp.bounded_affine_image(A, 7-B, B+3);

  Product known_dp(3);
  known_dp.refine_with_constraint(C == -2);
  known_dp.refine_with_constraint(B == 0);
  known_dp.refine_with_constraint(A <= 3);
  known_dp.refine_with_constraint(A - B >= 7);

  bool ok = (dp == known_dp);

  print_congruences(dp,
     "*** dp.bounded_affine_image(A, 7-B, B+3) congruences ***");
  print_constraints(dp,
     "*** dp.bounded_affine_image(A, 7-B, B+3) constraints ***");

  return ok;
}

// Empty product component. bounded_affine_image/3
/*!
  @verifies PPL-SPEC-001456
*/
bool
direct_product_bounded_affine_image_preserves_empty_product_component() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(A ==  0);
  dp.refine_with_constraint(A ==  1);
  dp.refine_with_constraint(C == -2);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  dp.bounded_affine_image(A, 7-B, B+3);

  Product known_dp(3, EMPTY);

  bool ok = (dp == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Non-empty product. bounded_affine_preimage/3
/*!
  @verifies PPL-SPEC-001457
*/
bool
direct_product_bounded_affine_preimage_preserves_product_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_congruence((A ==  0) / 0);
  dp.refine_with_congruence((B ==  0) / 0);
  dp.refine_with_congruence((C == -2) / 0);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  dp.bounded_affine_preimage(A, 7-B, B+3);

  Constraint_System cs;
  cs.insert(C == -2);
  cs.insert(B == 0);
  cs.insert(C >= 3);

  Product known_dp(3);
  known_dp.refine_with_constraints(cs);

  bool ok = (dp == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

// Empty product. bounded_affine_preimage/3
/*!
  @verifies PPL-SPEC-001457
*/
bool
direct_product_bounded_affine_preimage_preserves_empty_product() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product dp(3);
  dp.refine_with_constraint(A ==  0);
  dp.refine_with_constraint(A ==  1);
  dp.refine_with_constraint(C == -2);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  dp.bounded_affine_preimage(A, 7-B, B+3);

  Product known_dp(3, EMPTY);

  bool ok = (dp == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001437
*/
typedef Domain_Product<TBox, Grid>::Direct_Product TBox_Grid;
/*!
  @verifies PPL-SPEC-001437
*/
typedef Domain_Product<Grid, TBox>::Direct_Product Grid_TBox;
/*!
  @verifies PPL-SPEC-001434
  @verifies PPL-SPEC-001435
  @verifies PPL-SPEC-001437
*/
typedef Domain_Product<NNC_Polyhedron, Grid>::Direct_Product NNCPoly_Grid;

// TBox_Grid(nnc_polyhedron, POLYNOMIAL_COMPLEXITY).
/*!
  @verifies PPL-SPEC-001437
*/
bool
direct_product_polynomial_polyhedron_conversion_matches_box_grid_product() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.refine_with_constraint(3*x + y >= 2);
  ph.refine_with_constraint(x <= 4);
  ph.refine_with_constraint(y <= 4);

  TBox_Grid pdp(ph, POLYNOMIAL_COMPLEXITY);

  TBox_Grid ndp(ph);

  TBox_Grid known_dp(2);
  known_dp.refine_with_constraint(3*x >= -2);
  known_dp.refine_with_constraint(x <= 4);
  known_dp.refine_with_constraint(y >= -10);
  known_dp.refine_with_constraint(y <= 4);

  bool ok = (ndp == known_dp && pdp == known_dp);

  print_constraints(ph, "*** ph ***");
  print_constraints(ndp, "*** ndp ***");
  print_congruences(ndp, "*** ndp ***");
  print_constraints(pdp, "*** pdp ***");
  print_congruences(pdp, "*** pdp ***");

  return ok;
}

// Copy constructor.
/*!
  @verifies PPL-SPEC-001435
*/
bool
direct_product_complexity_limited_copy_preserves_polyhedron_grid_product() {
  Variable A(0);

  const Constraint_System cs(A >= 0);

  NNCPoly_Grid src(1);
  src.refine_with_constraints(cs);

  NNCPoly_Grid dp(src, POLYNOMIAL_COMPLEXITY);

  NNCPoly_Grid dp1(src);

  NNCPoly_Grid known_dp(1);
  known_dp.refine_with_constraint(A >= 0);

  bool ok = (dp == known_dp && dp1 == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");

  return ok && dp.OK();
}

// Constructing an NNCPoly_Grid from a TBox_Grid.
/*!
  @verifies PPL-SPEC-001437
*/
bool
direct_product_convert_box_grid_product_to_polyhedron_grid_product() {
  Variable A(0);

  const Constraint_System cs(A >= 0);
  const Congruence_System cgs(A %= 0);

  TBox_Grid src(1);
  src.refine_with_constraints(cs);
  src.refine_with_congruences(cgs);

  NNCPoly_Grid dp(src, POLYNOMIAL_COMPLEXITY);

  NNCPoly_Grid dp1(src);

  NNCPoly_Grid known_dp(1);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_congruence(A %= 0);

  bool ok = (dp == known_dp && dp1 == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");

  return ok && dp.OK();
}

// Constructing an NNCPoly_Grid from a Grid_TBox.
/*!
  @verifies PPL-SPEC-001437
*/
bool
direct_product_convert_reversed_grid_box_product_to_polyhedron_grid_product() {
  Variable A(0);

  const Constraint_System cs(A >= 0);
  const Congruence_System cgs(A %= 0);

  Grid_TBox src(1);
  src.refine_with_constraints(cs);
  src.refine_with_congruences(cgs);

  NNCPoly_Grid dp(src, POLYNOMIAL_COMPLEXITY);

  NNCPoly_Grid dp1(src);

  NNCPoly_Grid known_dp(1);
  known_dp.refine_with_constraint(A >= 0);
  known_dp.refine_with_congruence(A %= 0);

  bool ok = (dp == known_dp && dp1 == known_dp);

  print_congruences(dp, "*** dp congruences ***");
  print_constraints(dp, "*** dp constraints ***");
  print_congruences(dp1, "*** dp1 congruences ***");
  print_constraints(dp1, "*** dp1 constraints ***");

  return ok && dp.OK();
}

// Attempt to construct a product with too many dimensions.
/*!
  @verifies PPL-SPEC-001434
*/
bool
direct_product_rejects_dimension_capacity_overflow() {
  try {
    // This is an invalid use of the constructor of a product:
    // it is illegal to (try to) build a product with a dimensions
    // greater than max_space_dimension().
    NNCPoly_Grid pg(NNCPoly_Grid::max_space_dimension() + 1);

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

} // namespace

BEGIN_MAIN
  DO_TEST(direct_product_empty_product_bounds_constant_expression);
  DO_TEST(direct_product_zero_dimensional_empty_product_bounds_constant_expression);
  DO_TEST(direct_product_zero_dimensional_universe_bounds_constant_expression);
  DO_TEST(direct_product_rational_singleton_product_bounds_linear_form);
  DO_TEST(direct_product_one_bounded_component_bounds_shared_linear_form);
  DO_TEST(direct_product_line_product_leaves_varying_linear_form_unbounded);
  DO_TEST(direct_product_empty_product_has_no_extrema);
  DO_TEST(direct_product_zero_dimensional_empty_product_has_no_extrema);
  DO_TEST(direct_product_zero_dimensional_universe_has_constant_extrema);
  DO_TEST(direct_product_rational_singleton_product_has_exact_extrema_and_witnesses);
  DO_TEST(direct_product_componentwise_extrema_select_tighter_available_component);
  DO_TEST(direct_product_line_product_has_no_finite_extrema);
  DO_TEST(direct_product_componentwise_extrema_of_strict_difference_interval);
  DO_TEST(direct_product_bounded_affine_image_preserves_product_frame);
  DO_TEST(direct_product_bounded_affine_image_preserves_empty_product_component);
  DO_TEST(direct_product_bounded_affine_preimage_preserves_product_frame);
  DO_TEST(direct_product_bounded_affine_preimage_preserves_empty_product);
  DO_TEST(direct_product_polynomial_polyhedron_conversion_matches_box_grid_product);
  DO_TEST(direct_product_complexity_limited_copy_preserves_polyhedron_grid_product);
  DO_TEST(direct_product_convert_box_grid_product_to_polyhedron_grid_product);
  DO_TEST(direct_product_convert_reversed_grid_box_product_to_polyhedron_grid_product);
  DO_TEST(direct_product_rejects_dimension_capacity_overflow);
END_MAIN
