/* Test Product<NNC_Polyhedron, Grid>::bounds_from_above() and
   Product<NNC_Polyhedron, Grid>::bounds_from_below()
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
  @verifies PPL-SPEC-001444
  @verifies PPL-SPEC-001446
  @verifies PPL-SPEC-001456
  @verifies PPL-SPEC-001457
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// Empty.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
empty_product_bounds_constant_expression() {
  Product prp(7, EMPTY);

  bool ok = (prp.bounds_from_above(Linear_Expression(0))
             && prp.bounds_from_below(Linear_Expression(0)));

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Zero dimension empty.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
zero_dimensional_empty_product_bounds_constant_expression() {
  Product prp(0, EMPTY);

  bool ok = (prp.bounds_from_above(Linear_Expression(3))
             && prp.bounds_from_below(Linear_Expression(3)));

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Zero dimension universe.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
zero_dimensional_universe_bounds_constant_expression() {
  Product prp(0);

  bool ok = (prp.bounds_from_above(Linear_Expression(1))
             && prp.bounds_from_below(Linear_Expression(1)));

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Point.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
rational_singleton_product_bounds_linear_form() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  prp.refine_with_constraint(A == 1);
  prp.refine_with_constraint(3*B == 2);

  Linear_Expression le = A + B;
  bool ok = prp.bounds_from_above(le)
    && prp.bounds_from_below(le);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// only one component is bounded.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
one_bounded_component_bounds_shared_linear_form() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
#if defined(Box_Class) && Box_Class
  prp.refine_with_constraint(A >= 1);
  prp.refine_with_constraint(A <= 1);
  prp.refine_with_constraint(B >= 1);
  prp.refine_with_constraint(B <= 0);
#else
  prp.refine_with_constraint(A - B >= 1);
  prp.refine_with_constraint(A - B <= 1);
#endif
  prp.refine_with_congruence(3*B %= 2);

  Linear_Expression le = A - B;
  bool ok = prp.bounds_from_above(le)
    && prp.bounds_from_below(le);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Line and neither component is bounded.
/*!
 * @verifies PPL-SPEC-001444
 */
bool
line_product_leaves_varying_linear_form_unbounded() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  prp.refine_with_constraint(B == 1);

  Linear_Expression le = 2*A - B;

  bool ok = !prp.bounds_from_above(le)
    && !prp.bounds_from_below(le);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Empty. maximize() and minimize()
/*!
  @verifies PPL-SPEC-001446
*/
bool
empty_product_has_no_extrema() {
  Product prp(7, EMPTY);

  Coefficient extr_n;
  Coefficient extr_d;
  bool dummy;

  bool ok = (!prp.maximize(Linear_Expression(0), extr_n, extr_d, dummy));

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Zero dimension empty.
/*!
  @verifies PPL-SPEC-001446
*/
bool
zero_dimensional_empty_product_has_no_extrema() {
  Product prp(0, EMPTY);

  Coefficient extr_n;
  Coefficient extr_d;
  bool dummy;
  Generator pnt(point());

  bool ok = !prp.maximize(Linear_Expression(0), extr_n, extr_d, dummy)
    && !prp.maximize(Linear_Expression(0), extr_n, extr_d, dummy, pnt);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Zero dimension universe.
/*!
  @verifies PPL-SPEC-001446
*/
bool
zero_dimensional_universe_has_constant_extrema() {
  Product prp(0);

  Coefficient extr_n, extr_d;
  bool dummy;
  Generator pnt(point());

  bool ok = prp.maximize(Linear_Expression(0), extr_n, extr_d, dummy)
    && prp.maximize(Linear_Expression(0), extr_n, extr_d, dummy, pnt);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Point.
/*!
  @verifies PPL-SPEC-001446
*/
bool
rational_singleton_product_has_exact_extrema_and_witnesses() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  prp.refine_with_constraint(A == 1);
  prp.refine_with_constraint(3*B == 2);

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

  if (!prp.maximize(le, max_n, max_d, max)
      || !prp.minimize(le, min_n, min_d, min)
      || !prp.maximize(le, max_n, max_d, max, pnt_max)
      || !prp.minimize(le, min_n, min_d, min, pnt_min)) {
    return false;
  }

  bool ok = max && min && max_n == 5 && max_d == 3 && min_n == 5 && min_d == 3
    && pnt_max == known_pnt && pnt_min == known_pnt;

  print_generator(pnt_max, "*** max point ***");
  print_generator(pnt_min, "*** min point ***");

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// only one component is bounded.
/*!
  @verifies PPL-SPEC-001446
*/
bool
componentwise_extrema_select_tighter_available_component() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
#if defined(Box_Class) && Box_Class
  prp.refine_with_constraint(A >= 2);
  prp.refine_with_constraint(A <= 2);
  prp.refine_with_constraint(B >= 1);
  prp.refine_with_constraint(B <= 1);
#else
  prp.refine_with_constraint(A - B >= 1);
  prp.refine_with_constraint(A - B <= 1);
#endif
  prp.refine_with_congruence(3*B %= 2);

  Linear_Expression le = A - B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());
  bool max;
  bool min;

  if (!prp.maximize(le, max_n, max_d, max)
      || !prp.minimize(le, min_n, min_d, min)
      || !prp.maximize(le, max_n, max_d, max, pnt_max)
      || !prp.minimize(le, min_n, min_d, min, pnt_min)) {
    return false;
  }

  bool ok = max && min && max_n == 1 && max_d == 1 && min_n == 1 && min_d == 1
    && pnt_max == pnt_min;

  print_generator(pnt_max, "*** maximum point ***");

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Line and neither component is bounded.
/*!
  @verifies PPL-SPEC-001446
*/
bool
line_product_has_no_finite_extrema() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  prp.refine_with_constraint(B == 1);

  Linear_Expression le = 2*A - B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());
  bool max;
  bool min;

  bool ok = !prp.maximize(le, max_n, max_d, max)
    && !prp.minimize(le, min_n, min_d, min)
    && !prp.maximize(le, max_n, max_d, max, pnt_max)
    && !prp.minimize(le, min_n, min_d, min, pnt_min);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// only one component is strictly bounded.
/*!
  @verifies PPL-SPEC-001446
*/
bool
componentwise_extrema_of_strict_difference_interval() {
  Variable A(0);
  Variable B(1);

  Product prp(2);

#if defined(NNC_Poly_Class) && NNC_Poly_Class
  prp.refine_with_constraint(A - B > 0);
  prp.refine_with_constraint(A - B < 1);
#else
#if !defined(Box_Class) || !Box_Class
  prp.refine_with_constraint(A - B >= 0);
  prp.refine_with_constraint(A - B <= 1);
#else
  prp.refine_with_constraint(A >= 2);
  prp.refine_with_constraint(A <= 2);
  prp.refine_with_constraint(B <= 2);
  prp.refine_with_constraint(B >= 1);
#endif
#endif
  prp.refine_with_congruence(3*B %= 2);

  Linear_Expression le = A - B;

  Coefficient max_n;
  Coefficient max_d;
  Coefficient min_n;
  Coefficient min_d;
  Generator pnt_max(point());
  Generator pnt_min(point());

  bool max;
  bool min;

  if (!prp.maximize(le, max_n, max_d, max)
      || !prp.minimize(le, min_n, min_d, min)
      || !prp.maximize(le, max_n, max_d, max, pnt_max)
      || !prp.minimize(le, min_n, min_d, min, pnt_min)) {
    return false;
  }

#if defined(NNC_Poly_Class) && NNC_Poly_Class
  bool ok = !max && !min;
#else
  bool ok = max && min;
#endif

  ok = ok && max_n == 1 && max_d == 1 && min_n == 0 && min_d == 1;

  print_generator(pnt_max, "*** maximum point ***");

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

#if !defined(Box_Class) || !Box_Class
// Non-empty product. bounded_affine_image/3
/*!
  @verifies PPL-SPEC-001456
*/
bool
bounded_affine_image_preserves_product_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_congruence((A ==  0) / 0);
  prp.refine_with_congruence((B ==  0) / 0);
  prp.refine_with_congruence((C == -2) / 0);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  prp.bounded_affine_image(A, 7-B, B+3);

  Product known_prp(3);
  known_prp.refine_with_constraint(C == -2);
  known_prp.refine_with_constraint(B == 0);
  known_prp.refine_with_constraint(A <= 3);
  known_prp.refine_with_constraint(A - B >= 7);

  bool ok = (prp == known_prp);

  print_congruences(prp,
     "*** prp.bounded_affine_image(A, 7-B, B+3) congruences ***");
  print_constraints(prp,
     "*** prp.bounded_affine_image(A, 7-B, B+3) constraints ***");

  return ok;
}

// Empty product component. bounded_affine_image/3
/*!
  @verifies PPL-SPEC-001456
*/
bool
bounded_affine_image_preserves_empty_product_component() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_constraint(A ==  0);
  prp.refine_with_constraint(A ==  1);
  prp.refine_with_constraint(C == -2);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  prp.bounded_affine_image(A, 7-B, B+3);

  Product known_prp(3, EMPTY);

  bool ok = (prp == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Non-empty product. bounded_affine_preimage/3
/*!
  @verifies PPL-SPEC-001457
*/
bool
bounded_affine_preimage_preserves_product_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_congruence((A ==  0) / 0);
  prp.refine_with_congruence((B ==  0) / 0);
  prp.refine_with_congruence((C == -2) / 0);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  prp.bounded_affine_preimage(A, 7-B, B+3);

  Constraint_System cs;
  cs.insert(C == -2);
  cs.insert(B == 0);
  cs.insert(C >= 3);

  Product known_prp(3);
  known_prp.refine_with_constraints(cs);

  bool ok = (prp == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Empty product. bounded_affine_preimage/3
/*!
  @verifies PPL-SPEC-001457
*/
bool
bounded_affine_preimage_preserves_empty_product() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Product prp(3);
  prp.refine_with_constraint(A ==  0);
  prp.refine_with_constraint(A ==  1);
  prp.refine_with_constraint(C == -2);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  prp.bounded_affine_preimage(A, 7-B, B+3);

  Product known_prp(3, EMPTY);

  bool ok = (prp == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}
#endif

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
polynomial_polyhedron_conversion_matches_box_grid_product() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.refine_with_constraint(3*x + y >= 2);
  ph.refine_with_constraint(x <= 4);
  ph.refine_with_constraint(y <= 4);

  TBox_Grid pprp(ph, POLYNOMIAL_COMPLEXITY);

  TBox_Grid nprp(ph);

  TBox_Grid known_prp(2);
  known_prp.refine_with_constraint(3*x >= -2);
  known_prp.refine_with_constraint(x <= 4);
  known_prp.refine_with_constraint(y >= -10);
  known_prp.refine_with_constraint(y <= 4);

  bool ok = (nprp == known_prp && pprp == known_prp);

  print_constraints(ph, "*** ph ***");
  print_constraints(nprp, "*** nprp ***");
  print_congruences(nprp, "*** nprp ***");
  print_constraints(pprp, "*** pprp ***");
  print_congruences(pprp, "*** pprp ***");

  return ok;
}

// Copy constructor.
/*!
  @verifies PPL-SPEC-001435
*/
bool
complexity_limited_copy_preserves_polyhedron_grid_product() {
  Variable A(0);

  const Constraint_System cs(A >= 0);

  NNCPoly_Grid src(1);
  src.refine_with_constraints(cs);

  NNCPoly_Grid prp(src, POLYNOMIAL_COMPLEXITY);

  NNCPoly_Grid prp1(src);

  NNCPoly_Grid known_prp(1);
  known_prp.refine_with_constraint(A >= 0);

  bool ok = (prp == known_prp && prp1 == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  return ok && prp.OK();
}

// Constructing an NNCPoly_Grid from a TBox_Grid.
/*!
  @verifies PPL-SPEC-001437
*/
bool
convert_box_grid_product_to_polyhedron_grid_product() {
  Variable A(0);

  const Constraint_System cs(A >= 0);
  const Congruence_System cgs(A %= 0);

  TBox_Grid src(1);
  src.refine_with_constraints(cs);
  src.refine_with_congruences(cgs);

  NNCPoly_Grid prp(src, POLYNOMIAL_COMPLEXITY);

  NNCPoly_Grid prp1(src);

  NNCPoly_Grid known_prp(1);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_congruence(A %= 0);

  bool ok = (prp == known_prp && prp1 == known_prp);

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");

  return ok && prp.OK();
}

// Constructing an NNCPoly_Grid from a Grid_TBox.
/*!
  @verifies PPL-SPEC-001437
*/
bool
convert_reversed_grid_box_product_to_polyhedron_grid_product() {
  Variable A(0);

  const Constraint_System cs(A >= 0);
  const Congruence_System cgs(A %= 0);

  Grid_TBox src(1);
  src.refine_with_constraints(cs);
  src.refine_with_congruences(cgs);

  NNCPoly_Grid prp(src);

  NNCPoly_Grid prp1(src);

  NNCPoly_Grid known_prp(1);
  known_prp.refine_with_constraint(A >= 0);
  known_prp.refine_with_congruence(A %= 0);

  bool ok = (prp == known_prp && prp1 == known_prp);

  print_congruences(src, "*** src congruences ***");
  print_constraints(src, "*** src constraints ***");
  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");
  print_congruences(prp1, "*** prp1 congruences ***");
  print_constraints(prp1, "*** prp1 constraints ***");
  print_congruences(known_prp, "*** known_prp congruences ***");
  print_constraints(known_prp, "*** known_prp constraints ***");

  return ok && prp.OK();
}

// max_space_dimension().
/*!
  @verifies PPL-SPEC-001434
*/
bool
product_dimension_capacity_does_not_exceed_components() {
  dimension_type msd1 = NNC_Polyhedron::max_space_dimension();
  nout << "NNCPolyhedron max space dimension = "
       << msd1 << endl;
  dimension_type msd2 = Grid::max_space_dimension();
  nout << "Grid max space dimension = "
       << msd2 << endl;
  dimension_type msd = NNCPoly_Grid::max_space_dimension();
  bool ok = (msd <= msd1 && msd <= msd2);

  nout << "NNCPoly_Grid max space dimension = "
       << msd << endl << endl;

  return ok;
}

// Attempt to construct a product with too many dimensions.
/*!
  @verifies PPL-SPEC-001434
*/
bool
reject_product_construction_beyond_dimension_capacity() {
  try {
    // This is an invalid use of the constructor of a product:
    // it is illegal to (try to) build a product with a dimension
    // greater than max_space_dimension().
    NNCPoly_Grid pg(NNCPoly_Grid::max_space_dimension() + 2);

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


/*! Directional boundedness follows either component in both domain orders.
    @verifies PPL-SPEC-001444
*/
template <typename P>
bool directional_bounds_match_literal_half_lines() {
  const Variable a(0), b(1);
  for (unsigned state = 0; state != 7; ++state) {
    P value(2, state == 5 ? EMPTY : UNIVERSE);
    if (state == 1 || state == 3) value.refine_with_constraint(a >= -2);
    if (state == 2 || state == 3) value.refine_with_constraint(a <= 3);
    if (state == 4) value.refine_with_constraint(2*a == 1);
    if (state == 6) value.refine_with_congruence((a %= 1) / 3);
    const bool lower = state == 1 || state == 3 || state == 4 || state == 5;
    const bool upper = state == 2 || state == 3 || state == 4 || state == 5;
    for (unsigned repeat = 0; repeat != 2; ++repeat) {
      if (value.bounds_from_below(a) != lower
          || value.bounds_from_above(a) != upper
          || value.bounds_from_below(-a) != upper
          || value.bounds_from_above(-a) != lower
          || value.bounds_from_above(a + b) != (state == 5)
          || value.bounds_from_below(a + b) != (state == 5)
          || !value.bounds_from_above(Linear_Expression(3))
          || !value.bounds_from_below(Linear_Expression(3)) || !value.OK())
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001444
*/
bool directional_bounds_cover_both_component_orders_and_reductions() {
  return directional_bounds_match_literal_half_lines<
      Domain_Product<Grid, NNC_Polyhedron>::Direct_Product>()
    && directional_bounds_match_literal_half_lines<
      Domain_Product<NNC_Polyhedron, Grid>::Direct_Product>()
    && directional_bounds_match_literal_half_lines<
      Domain_Product<Grid, NNC_Polyhedron>::Smash_Product>()
    && directional_bounds_match_literal_half_lines<
      Domain_Product<NNC_Polyhedron, Grid>::Smash_Product>()
    && directional_bounds_match_literal_half_lines<
      Domain_Product<Grid, Rational_Box>::Direct_Product>()
    && directional_bounds_match_literal_half_lines<
      Domain_Product<Rational_Box, Grid>::Direct_Product>()
    && directional_bounds_match_literal_half_lines<
      Domain_Product<Grid, Rational_Box>::Constraints_Product>()
    && directional_bounds_match_literal_half_lines<
      Domain_Product<Rational_Box, Grid>::Constraints_Product>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_product_bounds_constant_expression);
  DO_TEST(zero_dimensional_empty_product_bounds_constant_expression);
  DO_TEST(zero_dimensional_universe_bounds_constant_expression);
  DO_TEST(rational_singleton_product_bounds_linear_form);
  DO_TEST(one_bounded_component_bounds_shared_linear_form);
  DO_TEST(line_product_leaves_varying_linear_form_unbounded);
  DO_TEST(empty_product_has_no_extrema);
  DO_TEST(zero_dimensional_empty_product_has_no_extrema);
  DO_TEST(zero_dimensional_universe_has_constant_extrema);
  DO_TEST(rational_singleton_product_has_exact_extrema_and_witnesses);
  DO_TEST(componentwise_extrema_select_tighter_available_component);
  DO_TEST(line_product_has_no_finite_extrema);
  DO_TEST(componentwise_extrema_of_strict_difference_interval);
#if !defined(Box_Class) || !Box_Class
  DO_TEST(bounded_affine_image_preserves_product_frame);
  DO_TEST(bounded_affine_image_preserves_empty_product_component);
  DO_TEST(bounded_affine_preimage_preserves_product_frame);
  DO_TEST(bounded_affine_preimage_preserves_empty_product);
#endif
  DO_TEST(polynomial_polyhedron_conversion_matches_box_grid_product);
  DO_TEST(complexity_limited_copy_preserves_polyhedron_grid_product);
  DO_TEST(convert_box_grid_product_to_polyhedron_grid_product);
  DO_TEST(convert_reversed_grid_box_product_to_polyhedron_grid_product);
  DO_TEST(product_dimension_capacity_does_not_exceed_components);
  DO_TEST(reject_product_construction_beyond_dimension_capacity);
  DO_TEST(directional_bounds_cover_both_component_orders_and_reductions);
END_MAIN
