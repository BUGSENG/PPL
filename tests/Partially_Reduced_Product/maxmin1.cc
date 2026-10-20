/* Test Product<NNC_Polyhedron, Grid>::maximize() and
   Product<NNC_Polyhedron, Grid>::minimize()
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "partially_reduced_product_test.hh"

typedef NNC_Polyhedron DOMAIN1;
typedef Grid DOMAIN2;
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// Empty. maximize() and minimize()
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
bool
single_bounded_component_supplies_product_extrema() {
  Variable A(0);
  Variable B(1);

  Product prp(2);
  prp.refine_with_constraint(A - B >= 1);
  prp.refine_with_constraint(A - B <= 1);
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
bool
free_coordinate_line_makes_product_objective_unbounded() {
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
bool
strict_component_endpoints_are_not_attained() {
  Variable A(0);
  Variable B(1);

  Product prp(2);

  prp.refine_with_constraint(A - B > 0);
  prp.refine_with_constraint(A - B < 1);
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

  bool ok = !max && !min;

  ok = ok && max_n == 1 && max_d == 1 && min_n == 0 && min_d == 1;

  print_generator(pnt_max, "*** maximum point ***");

  print_congruences(prp, "*** prp congruences ***");
  print_constraints(prp, "*** prp constraints ***");

  return ok;
}

// Check both overloads against a hand-derived bound.  The witness need not
// have a particular representation, but must attain the objective in the
// supplied exact polyhedron (or its closure for an unattained bound).
template <typename P>
bool
check_extremum(const P& prp, const Linear_Expression& expr, bool maximize,
               Coefficient_traits::const_reference expected_n,
               Coefficient_traits::const_reference expected_d,
               bool expected_attained, const NNC_Polyhedron& exact) {
  Coefficient n;
  Coefficient d;
  bool attained;
  Generator g(point());
  bool ok = maximize ? prp.maximize(expr, n, d, attained)
                     : prp.minimize(expr, n, d, attained);
  if (!ok || d <= 0 || n*expected_d != expected_n*d
      || attained != expected_attained) {
    return false;
  }
  ok = maximize ? prp.maximize(expr, n, d, attained, g)
                : prp.minimize(expr, n, d, attained, g);
  if (!ok || d <= 0 || n*expected_d != expected_n*d
      || attained != expected_attained
      || g.is_point() != expected_attained
      || !exact.relation_with(g).implies(Poly_Gen_Relation::subsumes())) {
    return false;
  }
  Coefficient value = expr.inhomogeneous_term()*g.divisor();
  for (dimension_type i = 0; i < expr.space_dimension(); ++i) {
    value += expr.coefficient(Variable(i))*g.coefficient(Variable(i));
  }
  print_generator(g, "*** extremum witness ***");
  return value*expected_d == expected_n*g.divisor();
}

template <typename P>
bool
check_band(const NNC_Polyhedron& band, bool attained) {
  Variable A(0);
  Variable B(1);
  P prp(band);
  // A,B >= 0 and A+B has bounds 1/2 and 4/3, possibly open.
  // The box alone gives bounds 0 and 8/3; the polyhedron is tighter.
  return check_extremum(prp, A+B, false, 1, 2, attained, band)
    && check_extremum(prp, A+B, true, 4, 3, attained, band)
    && check_extremum(prp, -A-B, false, -4, 3, attained, band)
    && check_extremum(prp, -A-B, true, -1, 2, attained, band);
}

bool
tighter_polyhedron_bounds_override_looser_box_bounds() {
  Variable A(0);
  Variable B(1);
  NNC_Polyhedron band(2);
  band.add_constraint(A >= 0);
  band.add_constraint(B >= 0);
  band.add_constraint(2*A + 2*B >= 1);
  band.add_constraint(3*A + 3*B <= 4);
  typedef Domain_Product<Rational_Box, NNC_Polyhedron>
    ::Constraints_Product Box_Poly;
  typedef Domain_Product<NNC_Polyhedron, Rational_Box>
    ::Constraints_Product Poly_Box;
  if (!check_band<Box_Poly>(band, true)
      || !check_band<Poly_Box>(band, true)) {
    return false;
  }
  band.add_constraint(2*A + 2*B > 1);
  band.add_constraint(3*A + 3*B < 4);
  return check_band<Box_Poly>(band, false) && check_band<Poly_Box>(band, false);
}

template <typename P>
bool
check_interval(const NNC_Polyhedron& interval,
               bool lower_closed, bool upper_closed) {
  Variable A(0);
  P prp(interval);
  return check_extremum(prp, A, false, -1, 2, lower_closed, interval)
    && check_extremum(prp, A, true, 4, 3, upper_closed, interval);
}

// A closed component and an NNC component give equal numerical bounds.
// An open endpoint excludes attainment, whichever component comes first.
bool
equal_numerical_bounds_preserve_open_endpoint_nonattainment() {
  Variable A(0);
  typedef Domain_Product<C_Polyhedron, NNC_Polyhedron>
    ::Direct_Product Closed_Open;
  typedef Domain_Product<NNC_Polyhedron, C_Polyhedron>
    ::Direct_Product Open_Closed;
  for (unsigned endpoints = 0; endpoints != 4; ++endpoints) {
    const bool lower_closed = (endpoints & 1) != 0;
    const bool upper_closed = (endpoints & 2) != 0;
    NNC_Polyhedron interval(1);
    interval.add_constraint(lower_closed ? 2*A >= -1 : 2*A > -1);
    interval.add_constraint(upper_closed ? 3*A <= 4 : 3*A < 4);
    if (!check_interval<Closed_Open>(interval, lower_closed, upper_closed)
        || !check_interval<Open_Closed>(interval, lower_closed, upper_closed)) {
      return false;
    }
  }
  return true;
}

template <typename P>
bool
check_no_extrema(const P& prp) {
  Variable A(0);
  Coefficient n = 7;
  Coefficient d = 11;
  bool attained = true;
  const Generator original = point(3*A, 2);
  Generator g(original);
  return !prp.maximize(A, n, d, attained)
    && !prp.maximize(A, n, d, attained, g)
    && !prp.minimize(A, n, d, attained)
    && !prp.minimize(A, n, d, attained, g)
    && n == 7 && d == 11 && attained && g == original;
}

// Both empty and unbounded inputs leave every output argument untouched.
bool
failed_extrema_leave_all_output_arguments_untouched() {
  typedef Domain_Product<Rational_Box, NNC_Polyhedron>
    ::Constraints_Product Box_Poly;
  typedef Domain_Product<NNC_Polyhedron, Rational_Box>
    ::Constraints_Product Poly_Box;
  return check_no_extrema(Box_Poly(1, EMPTY))
    && check_no_extrema(Poly_Box(1, EMPTY))
    && check_no_extrema(Box_Poly(1))
    && check_no_extrema(Poly_Box(1));
}

// The componentwise result need not optimize their intersection: the
// polyhedron [0,3] has supremum 3, while the even grid is unbounded.
// Their intersection is {0,2}, so the reported witness is not in the grid.
template <typename P>
bool
check_component_bound() {
  Variable A(0);
  P prp(1);
  prp.refine_with_constraint(A >= 0);
  prp.refine_with_constraint(A <= 3);
  prp.refine_with_congruence((A %= 0) / 2);
  NNC_Polyhedron interval(1);
  interval.add_constraint(A >= 0);
  interval.add_constraint(A <= 3);
  Grid even(1);
  even.add_congruence((A %= 0) / 2);
  Coefficient n;
  Coefficient d;
  bool attained;
  Generator g(point());
  return check_extremum(prp, A, true, 3, 1, true, interval)
    && check_extremum(prp, A, false, 0, 1, true, interval)
    && prp.maximize(A, n, d, attained, g)
    && !even.relation_with(g).implies(Poly_Gen_Relation::subsumes());
}

bool
componentwise_grid_polyhedron_bound_can_exceed_intersection_optimum() {
  typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product Poly_Grid;
  typedef Domain_Product<Grid, NNC_Polyhedron>::Constraints_Product Grid_Poly;
  return check_component_bound<Poly_Grid>()
    && check_component_bound<Grid_Poly>()
    && check_no_extrema(Grid_Poly(1));
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_product_has_no_extrema);
  DO_TEST(zero_dimensional_empty_product_has_no_extrema);
  DO_TEST(zero_dimensional_universe_has_constant_extrema);
  DO_TEST(rational_singleton_product_has_exact_extrema_and_witnesses);
  DO_TEST(single_bounded_component_supplies_product_extrema);
  DO_TEST(free_coordinate_line_makes_product_objective_unbounded);
  DO_TEST(strict_component_endpoints_are_not_attained);
  DO_TEST(tighter_polyhedron_bounds_override_looser_box_bounds);
  DO_TEST(equal_numerical_bounds_preserve_open_endpoint_nonattainment);
  DO_TEST(failed_extrema_leave_all_output_arguments_untouched);
  DO_TEST(componentwise_grid_polyhedron_bound_can_exceed_intersection_optimum);
END_MAIN
