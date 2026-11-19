/* Test Product<NNC_Polyhedron, Grid>::maximize() and
   Product<NNC_Polyhedron, Grid>::minimize()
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
  @verifies PPL-SPEC-001446
*/
typedef Domain_Product<DOMAIN1x, DOMAIN2x>::Constraints_Product Product;

namespace {

// Empty. maximize() and minimize()
/*!
 * @verifies PPL-SPEC-001446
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
 * @verifies PPL-SPEC-001446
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
 * @verifies PPL-SPEC-001446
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
 * @verifies PPL-SPEC-001446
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
 * @verifies PPL-SPEC-001446
 */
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
/*!
 * @verifies PPL-SPEC-001446
 */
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
/*!
 * @verifies PPL-SPEC-001446
 */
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

/*!
  @verifies PPL-SPEC-001446
*/
mpz_class
reference_integer(Coefficient_traits::const_reference value) {
  mpz_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

// Check both overloads against a hand-derived bound.  The witness need not
// have a particular representation, but must attain the objective in the
// supplied exact polyhedron (or its closure for an unattained bound).
/*!
  @verifies PPL-SPEC-001446
*/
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
  if (!ok || d <= 0 || reference_integer(n)*reference_integer(expected_d)
        != reference_integer(expected_n)*reference_integer(d)
      || attained != expected_attained) {
    return false;
  }
  ok = maximize ? prp.maximize(expr, n, d, attained, g)
                : prp.minimize(expr, n, d, attained, g);
  if (!ok || d <= 0 || reference_integer(n)*reference_integer(expected_d)
        != reference_integer(expected_n)*reference_integer(d)
      || attained != expected_attained
      || g.is_point() != expected_attained
      || !exact.relation_with(g).implies(Poly_Gen_Relation::subsumes())) {
    return false;
  }
  mpz_class value = reference_integer(expr.inhomogeneous_term())
    * reference_integer(g.divisor());
  // A lower-dimensional point has implicit zero trailing coordinates.
  const dimension_type common_dimension
    = std::min(expr.space_dimension(), g.space_dimension());
  for (dimension_type i = 0; i < common_dimension; ++i) {
    value += reference_integer(expr.coefficient(Variable(i)))
      * reference_integer(g.coefficient(Variable(i)));
  }
  print_generator(g, "*** extremum witness ***");
  return value*reference_integer(expected_d)
    == reference_integer(expected_n)*reference_integer(g.divisor());
}

/*!
  @verifies PPL-SPEC-001446
*/
template <typename P>
bool
check_band(const NNC_Polyhedron& band, bool attained, int scale = 1) {
  Variable A(0);
  Variable B(1);
  P prp(band);
  // A,B >= 0 and A+B has bounds 1/2 and 4/3, possibly open.
  // The box alone gives bounds 0 and 8/3; the polyhedron is tighter.
  return check_extremum(prp, scale*(A+B), false, scale, 2, attained, band)
    && check_extremum(prp, scale*(A+B), true, 4*scale, 3, attained, band)
    && check_extremum(prp, -scale*(A+B), false, -4*scale, 3, attained, band)
    && check_extremum(prp, -scale*(A+B), true, -scale, 2, attained, band);
}

/*!
  @verifies PPL-SPEC-001446
*/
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
      || !check_band<Poly_Box>(band, true)
      || !check_band<Box_Poly>(band, true, 13)
      || !check_band<Poly_Box>(band, true, 13)) {
    return false;
  }
  band.add_constraint(2*A + 2*B > 1);
  band.add_constraint(3*A + 3*B < 4);
  return check_band<Box_Poly>(band, false) && check_band<Poly_Box>(band, false)
    && check_band<Box_Poly>(band, false, 13)
    && check_band<Poly_Box>(band, false, 13);
}

/*!
  @verifies PPL-SPEC-001446
*/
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
/*!
  @verifies PPL-SPEC-001446
*/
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

/*!
  @verifies PPL-SPEC-001446
*/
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
/*!
  @verifies PPL-SPEC-001446
*/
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
/*!
  @verifies PPL-SPEC-001446
*/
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

/*!
  @verifies PPL-SPEC-001446
*/
bool
componentwise_grid_polyhedron_bound_can_exceed_intersection_optimum() {
  typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product Poly_Grid;
  typedef Domain_Product<Grid, NNC_Polyhedron>::Constraints_Product Grid_Poly;
  return check_component_bound<Poly_Grid>()
    && check_component_bound<Grid_Poly>()
    && check_no_extrema(Grid_Poly(1));
}

// Every affine line below has two unbounded coordinate projections.
// On the line d*e=n, however, k*e+c is the attained constant (k*n+c*d)/d.
// This separates the box component's missing bound from the polyhedron's
// exact bound, and also checks rational constants supplied by the grid.
/*!
  @verifies PPL-SPEC-001446
*/
template <typename P>
bool
check_affine_line_extrema_table() {
  const Variable A(0), B(1);
  for (bool sheared : { false, true }) {
    const Linear_Expression e = sheared ? 2*A - 3*B : A + 2*B;
    for (int numerator : { -3, 0, 7 }) {
      for (int denominator : { 2, 3, 5 }) {
        NNC_Polyhedron line(2);
        line.add_constraint(denominator*e == numerator);
        const NNC_Polyhedron saved_line(line);
        const P product(line);
        for (int scale : { -2, 0, 3 }) {
          for (int offset : { -4, 1 }) {
            const Linear_Expression objective = scale*e + offset;
            const Coefficient expected_n
              = scale*numerator + offset*denominator;
            // For a constant objective the componentwise API may select
            // a point in the unbounded box rather than in the intersection.
            // Its value is still the stated constant; do not overspecify
            // intersection membership for that documented case.
            const NNC_Polyhedron witness_domain = scale == 0
              ? NNC_Polyhedron(2, UNIVERSE) : line;
            if (!check_extremum(product, objective, false, expected_n,
                                Coefficient(denominator), true, witness_domain)
                || !check_extremum(product, objective, true, expected_n,
                                   Coefficient(denominator), true,
                                   witness_domain)) {
              nout << "affine line extrema: sheared=" << sheared
                   << " numerator=" << numerator
                   << " denominator=" << denominator
                   << " scale=" << scale << " offset=" << offset
                   << std::endl;
              return false;
            }
          }
        }
        // The kernel direction (-b,a) has nonzero A coordinate, so A
        // remains unbounded in both directions on either affine line.
        if (!check_no_extrema(product) || !product.OK() || line != saved_line) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001446
*/
bool
box_polyhedron_affine_line_extrema_use_the_bounded_component() {
  typedef Domain_Product<Rational_Box, NNC_Polyhedron>
    ::Constraints_Product Box_Poly;
  typedef Domain_Product<NNC_Polyhedron, Rational_Box>
    ::Constraints_Product Poly_Box;
  return check_affine_line_extrema_table<Box_Poly>()
    && check_affine_line_extrema_table<Poly_Box>();
}

/*!
  @verifies PPL-SPEC-001446
*/
bool
grid_polyhedron_affine_line_extrema_preserve_rational_constants() {
  typedef Domain_Product<Grid, NNC_Polyhedron>::Constraints_Product Grid_Poly;
  typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product Poly_Grid;
  return check_affine_line_extrema_table<Grid_Poly>()
    && check_affine_line_extrema_table<Poly_Grid>();
}

/*!
  @verifies PPL-SPEC-001446
*/
template <typename P>
bool
check_empty_product_extrema_histories() {
  const Variable A(0), B(1);
  const P empty(2, EMPTY);
  if (!empty.is_empty() || !check_no_extrema(empty)) {
    return false;
  }
  P contradictory_bounds(2);
  contradictory_bounds.refine_with_constraint(A + 2*B > 0);
  contradictory_bounds.refine_with_constraint(A + 2*B <= 0);
  if (!contradictory_bounds.is_empty()
      || !check_no_extrema(contradictory_bounds)) {
    return false;
  }
  P contradictory_congruences(2);
  contradictory_congruences.refine_with_congruence((A %= 0) / 2);
  contradictory_congruences.refine_with_congruence((A %= 1) / 2);
  if (!contradictory_congruences.is_empty()
      || !check_no_extrema(contradictory_congruences)) {
    return false;
  }
  P replaced(2);
  replaced = contradictory_congruences;
  const P copied(replaced);
  return replaced.is_empty() && copied.is_empty()
    && check_no_extrema(replaced) && check_no_extrema(copied)
    && empty.OK() && contradictory_bounds.OK()
    && contradictory_congruences.OK() && replaced.OK() && copied.OK();
}

/*!
  @verifies PPL-SPEC-001446
*/
bool
empty_grid_polyhedron_histories_preserve_all_extremum_outputs() {
  typedef Domain_Product<Grid, NNC_Polyhedron>::Constraints_Product Grid_Poly;
  typedef Domain_Product<NNC_Polyhedron, Grid>::Constraints_Product Poly_Grid;
  return check_empty_product_extrema_histories<Grid_Poly>()
    && check_empty_product_extrema_histories<Poly_Grid>();
}

// The two components return representable equal bounds, but comparing
// the scaled upper bound 52/3 by cross-products needs 156. Negate the
// interval and objective independently, vary openness and reverse donors.
// Witness coordinates are checked as unbounded integer fractions.
/*!
  @verifies PPL-SPEC-001446
*/
template <typename P>
bool
check_large_equal_bounds(const NNC_Polyhedron& interval,
                         int lower_n, int lower_d, int upper_n, int upper_d,
                         bool lower_closed, bool upper_closed) {
  const Variable A(0);
  const P product(interval);
  for (int direction : {-1, 1}) {
    for (bool maximize : {false, true}) {
      const bool upper_endpoint = maximize == (direction > 0);
      const int endpoint_n = upper_endpoint ? upper_n : lower_n;
      const int endpoint_d = upper_endpoint ? upper_d : lower_d;
      const int expected_n = 13 * direction * endpoint_n;
      const bool expected_attained
        = upper_endpoint ? upper_closed : lower_closed;
      for (bool with_witness : {false, true}) {
        Coefficient n = 7, d = 9;
        bool attained = !expected_attained;
        Generator witness(point());
        const Linear_Expression objective = 13 * direction * A;
        const bool success = maximize
          ? (with_witness ? product.maximize(objective, n, d, attained, witness)
                          : product.maximize(objective, n, d, attained))
          : (with_witness ? product.minimize(objective, n, d, attained, witness)
                          : product.minimize(objective, n, d, attained));
        if (!success || d <= 0 || attained != expected_attained
            || endpoint_d * reference_integer(n)
                 != expected_n * reference_integer(d)) {
          return false;
        }
        if (with_witness) {
          if (witness.space_dimension() > 1
              || witness.is_point() != expected_attained
              || witness.is_closure_point() == expected_attained) return false;
          const mpz_class coordinate = witness.space_dimension() == 0
            ? mpz_class(0) : reference_integer(witness.coefficient(A));
          if (endpoint_d * coordinate
              != endpoint_n * reference_integer(witness.divisor())) return false;
        }
      }
    }
  }
  return product.OK();
}

/*! @verifies PPL-SPEC-001446 */
bool
large_equal_bounds_preserve_attainment_and_witness_selection() {
  const Variable A(0);
  using Closed_Open = Domain_Product<C_Polyhedron, NNC_Polyhedron>
    ::Direct_Product;
  using Open_Closed = Domain_Product<NNC_Polyhedron, C_Polyhedron>
    ::Direct_Product;
  for (int sign : {-1, 1}) {
    const int lower_n = sign > 0 ? 1 : -4;
    const int lower_d = sign > 0 ? 2 : 3;
    const int upper_n = sign > 0 ? 4 : -1;
    const int upper_d = sign > 0 ? 3 : 2;
    for (unsigned endpoints = 0; endpoints != 4; ++endpoints) {
      const bool lower_closed = (endpoints & 1) != 0;
      const bool upper_closed = (endpoints & 2) != 0;
      NNC_Polyhedron interval(1);
      interval.add_constraint(lower_closed ? lower_d*A >= lower_n
                                           : lower_d*A > lower_n);
      interval.add_constraint(upper_closed ? upper_d*A <= upper_n
                                           : upper_d*A < upper_n);
      if (!check_large_equal_bounds<Closed_Open>(interval,
             lower_n, lower_d, upper_n, upper_d, lower_closed, upper_closed)
          || !check_large_equal_bounds<Open_Closed>(interval,
             lower_n, lower_d, upper_n, upper_d, lower_closed, upper_closed))
        return false;
    }
  }
  return true;
}

// Compare the internal fraction ordering against independent unbounded
// products, including signed minima, full-width products, zero, reducible
// fractions and close large values. Exercise raw and checked native inputs
// and GMP under every configured coefficient profile.
/*!
  @verifies PPL-SPEC-001446
*/
template <typename Native>
bool
check_bound_comparison_storage() {
  using Checked_Integer
    = Checked_Number<Native, Check_Overflow_Policy<Native>>;
  const Native minimum = std::numeric_limits<Native>::lowest();
  const Native maximum = std::numeric_limits<Native>::max();
  const Native numerators[] = {minimum, Native(minimum + 1), -17, -1,
                               0, 1, 17, Native(maximum - 1), maximum};
  const Native denominators[] = {1, 2, 3, 7, 64, maximum};
  for (Native n1 : numerators) {
    for (Native d1 : denominators) {
      for (Native n2 : numerators) {
        for (Native d2 : denominators) {
          mpz_class qn1, qd1, qn2, qd2;
          assign_r(qn1, n1, ROUND_NOT_NEEDED);
          assign_r(qd1, d1, ROUND_NOT_NEEDED);
          assign_r(qn2, n2, ROUND_NOT_NEEDED);
          assign_r(qd2, d2, ROUND_NOT_NEEDED);
          const mpz_class left = qn1 * qd2;
          const mpz_class right = qn2 * qd1;
          const int expected = cmp(left, right);
          Checked_Integer cn1, cd1, cn2, cd2;
          assign_r(cn1, n1, ROUND_NOT_NEEDED);
          assign_r(cd1, d1, ROUND_NOT_NEEDED);
          assign_r(cn2, n2, ROUND_NOT_NEEDED);
          assign_r(cd2, d2, ROUND_NOT_NEEDED);
          using Implementation::Partially_Reduced_Products::compare_bounds;
          if (compare_bounds(n1, d1, n2, d2) != expected
              || compare_bounds(cn1, cd1, cn2, cd2) != expected
              || compare_bounds(qn1, qd1, qn2, qd2) != expected) return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001446 */
bool
bound_comparisons_match_unbounded_fraction_ordering() {
  return check_bound_comparison_storage<int8_t>()
    && check_bound_comparison_storage<int16_t>()
    && check_bound_comparison_storage<int32_t>()
    && check_bound_comparison_storage<int64_t>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(bound_comparisons_match_unbounded_fraction_ordering);
  DO_TEST(large_equal_bounds_preserve_attainment_and_witness_selection);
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
  DO_TEST(box_polyhedron_affine_line_extrema_use_the_bounded_component);
  DO_TEST(grid_polyhedron_affine_line_extrema_preserve_rational_constants);
  DO_TEST(empty_grid_polyhedron_histories_preserve_all_extremum_outputs);
END_MAIN
