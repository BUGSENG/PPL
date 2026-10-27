/* Test Grid::maximize(const Linear_Expression&, ...)
   and Grid::minimize(const Linear_Expression&, ...).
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
#include <string>

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
check_both(Grid& gr, const Linear_Expression& le,
           const std::string grid_name) {
  Generator ext_pnt(point());
  bool dummy;
  Coefficient ext_n, ext_d;

  bool ok = (!gr.maximize(le, ext_n, ext_d, dummy, ext_pnt)
             && !gr.minimize(le, ext_n, ext_d, dummy, ext_pnt));

  if (!ok)
    nout << grid_name << " bounded expr" << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001269 */
bool
check_minimize(Grid& gr, const Linear_Expression& le,
               Coefficient_traits::const_reference expected_n,
               Coefficient_traits::const_reference expected_d,
               const Generator& expected_pnt,
               const std::string grid_name) {
  Generator inf_pnt(point());

  bool dummy;
  Coefficient inf_n, inf_d;

  bool ok = (gr.minimize(le, inf_n, inf_d, dummy, inf_pnt)
             && inf_n == expected_n
             && inf_d == expected_d
             && inf_pnt == expected_pnt);

  if (!ok)
    nout << "grid name " << grid_name << " min point " << inf_pnt
         << " (expected " << expected_pnt << ")" << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001268 */
bool
check_maximize(Grid& gr, const Linear_Expression& le,
               Coefficient_traits::const_reference expected_n,
               Coefficient_traits::const_reference expected_d,
               const Generator& expected_pnt,
               const std::string grid_name) {
  Generator sup_pnt(point());

  bool dummy;
  Coefficient sup_n, sup_d;

  bool ok = (gr.maximize(le, sup_n, sup_d, dummy, sup_pnt)
             && sup_n == expected_n
             && sup_d == expected_d
             && sup_pnt == expected_pnt);

  if (!ok)
    nout << "grid name " << grid_name << " max point " << sup_pnt
         << " (expected " << expected_pnt << ")" << endl;

  return ok;
}

// Empty.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
empty_grid_has_no_extrema() {
  Grid gr(7, EMPTY);

  Coefficient extr_n, extr_d;
  bool dummy;
  Generator pnt(point());

  bool ok = (!gr.maximize(Linear_Expression(0), extr_n, extr_d, dummy, pnt)
             && !gr.minimize(Linear_Expression(0), extr_n, extr_d, dummy, pnt));
  return ok;
}

// Zero dimension empty.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
zero_dimensional_empty_grid_has_no_extrema() {
  Grid gr(0, EMPTY);
  print_congruences(gr, "*** gr ***");

  Linear_Expression le = Linear_Expression::zero();

  return check_both(gr, le, "gr");
}

// Zero dimension universe.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
zero_dimensional_universe_has_zero_objective_extrema() {
  Grid gr(0);
  print_congruences(gr, "*** gr ***");

  Linear_Expression le = Linear_Expression::zero();

  Generator exp_pnt(point());

  bool ok = check_maximize(gr, le, 0, 1, exp_pnt, "gr")
    && check_minimize(gr, le, 0, 1, exp_pnt, "gr");

  return ok;
}

// Point.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
rational_singleton_has_exact_linear_objective_extrema() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B, 3));
  print_generators(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B, 3));
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_constraint(A == 1);
  gr_cgs_needs_min.add_constraint(3*B == 2);
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  Linear_Expression le = A + B;

  Generator exp_pnt(point(3*A + 2*B, 3));

  bool ok = check_maximize(gr_gs_min, le, 5, 3, exp_pnt, "gr_gs_min")
    && check_minimize(gr_gs_min, le, 5, 3, exp_pnt, "gr_gs_min");

  ok &= check_maximize(
        gr_gs_needs_min, le, 5, 3, exp_pnt, "gr_gs_needs_min")
    && check_minimize(gr_gs_needs_min, le, 5, 3, exp_pnt, "gr_gs_needs_min");

  ok &= check_maximize(
        gr_cgs_needs_min, le, 5, 3, exp_pnt, "gr_cgs_needs_min")
    && check_minimize(gr_cgs_needs_min, le, 5, 3, exp_pnt, "gr_cgs_needs_min");

  return ok;
}

// Rectilinear line.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
varying_coordinate_line_has_no_finite_extrema() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_line(B));
  print_generators(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_line(B));
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_constraint(A == 0);
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  Linear_Expression le = 2*A - B;

  bool ok = check_both(gr_gs_min, le, "gr_gs_min")
    && check_both(gr_gs_needs_min, le, "gr_gs_needs_min")
    && check_both(gr_cgs_needs_min, le, "gr_cgs_needs_min");

  return ok;
}

// Line.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
varying_skew_line_has_no_finite_extrema() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_line(2*A + B));
  print_generators(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_line(2*A + B));
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_constraint(A - 2*B == 0);
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  Linear_Expression le = 2*A + B;

  bool ok = check_both(gr_gs_min, le, "gr_gs_min")
    && check_both(gr_gs_needs_min, le, "gr_gs_needs_min")
    && check_both(gr_cgs_needs_min, le, "gr_cgs_needs_min");

  return ok;
}

// A line along the equality `expr == 0'.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
annihilated_line_has_zero_objective_extrema() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_line(A + 2*B));
  print_generators(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_line(A + 2*B));
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_constraint(2*A - B == 0);
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  Linear_Expression le = 2*A - B;

  Generator exp_pnt(point(0*B));

  bool ok = check_maximize(gr_gs_min, le, 0, 1, exp_pnt, "gr_gs_min")
    && check_minimize(gr_gs_min, le, 0, 1, exp_pnt, "gr_gs_min");

  ok &= check_maximize(gr_gs_needs_min, le, 0, 1, exp_pnt, "gr_gs_needs_min")
    && check_minimize(gr_gs_needs_min, le, 0, 1, exp_pnt, "gr_gs_needs_min");

  ok &= check_maximize(
          gr_cgs_needs_min, le, 0, 1, exp_pnt, "gr_cgs_needs_min")
    && check_minimize(
          gr_cgs_needs_min, le, 0, 1, exp_pnt, "gr_cgs_needs_min");

  return ok;
}

// A parameter along the equality `expr == 0'.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
annihilated_parameter_has_zero_objective_extrema() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_point(A + 2*B));
  print_generators(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_point(A + 2*B));
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_constraint(2*A - B == 0);
  gr_cgs_needs_min.add_congruence((B %= 0) / 2);
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  Linear_Expression le = 2*A - B;

  Generator exp_pnt(point(0*B));

  bool ok = check_maximize(gr_gs_min, le, 0, 1, exp_pnt, "gr_gs_min")
    && check_minimize(gr_gs_min, le, 0, 1, exp_pnt, "gr_gs_min");

  ok &= check_maximize(gr_gs_needs_min, le, 0, 1, exp_pnt, "gr_gs_needs_min")
    && check_minimize(gr_gs_needs_min, le, 0, 1, exp_pnt, "gr_gs_needs_min");

  ok &= check_maximize(
          gr_cgs_needs_min, le, 0, 1, exp_pnt, "gr_cgs_needs_min")
    && check_minimize(
          gr_cgs_needs_min, le, 0, 1, exp_pnt, "gr_cgs_needs_min");

  return ok;
}

// Two lines which combine to cover any (affine) line defined by expr.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
independent_lines_leave_objective_unbounded() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_line(A));
  gr_gs_min.add_grid_generator(grid_line(B));
  print_generators(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_line(A));
  gr_gs_needs_min.add_grid_generator(grid_line(B));
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");

  Grid gr_cgs_needs_min(2);
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  Linear_Expression le = A - B;

  bool ok = check_both(gr_gs_min, le, "gr_gs_min")
    && check_both(gr_gs_needs_min, le, "gr_gs_needs_min")
    && check_both(gr_cgs_needs_min, le, "gr_cgs_needs_min");

  return ok;
}

// In three dimensions, lines and parameters which combine to include
// expr.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
mixed_lines_and_parameters_leave_objective_unbounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_line(A));
  gr_gs_min.add_grid_generator(grid_point(B + C));
  print_generators(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_line(A));
  gr_gs_needs_min.add_grid_generator(grid_point(B + C));
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_constraint(B - C == 0);
  gr_cgs_needs_min.add_congruence(B %= 0);
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  Linear_Expression le = 2*A + B - C;

  bool ok = check_both(gr_gs_min, le, "gr_gs_min")
    && check_both(gr_gs_needs_min, le, "gr_gs_needs_min")
    && check_both(gr_cgs_needs_min, le, "gr_cgs_needs_min");

  return ok;
}

// Grid which bounds a 3D expr.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
affine_plane_has_constant_objective_and_valid_witnesses() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(A));
  gr_gs_min.add_grid_generator(grid_line(3*B + C));
  gr_gs_min.add_grid_generator(grid_line(A - 2*B));
  print_generators(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(A));
  gr_gs_needs_min.add_grid_generator(grid_line(3*B + C));
  gr_gs_needs_min.add_grid_generator(grid_line(A - 2*B));
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_constraint(2*A + B - 3*C - 2 == 0);
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  Linear_Expression le = 2*A + B - 3*C;

  // The centered normal form chooses this point on 2*A + B - 3*C == 2.
  // It differs from 2*B by the grid line -(3*B + C).
  Generator exp_pnt1(point(-B - C));

  bool ok = check_maximize(gr_gs_min, le, 2, 1, exp_pnt1, "gr_gs_min")
    && check_minimize(gr_gs_min, le, 2, 1, exp_pnt1, "gr_gs_min");

  ok &= check_maximize(gr_gs_needs_min, le, 2, 1, exp_pnt1, "gr_gs_needs_min")
    &&check_minimize(gr_gs_needs_min, le, 2, 1, exp_pnt1, "gr_gs_needs_min");

  Generator exp_pnt2(point(-2*C, 3));

  ok &= check_maximize(
          gr_cgs_needs_min, le, 2, 1, exp_pnt2, "gr_cgs_needs_min")
    && check_minimize(
          gr_cgs_needs_min, le, 2, 1, exp_pnt2, "gr_cgs_needs_min");

  return ok;
}

// Point in 6D.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
six_dimensional_singleton_has_exact_objective_value() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);

  Grid gr_gs_min(6, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(7*A - 11*B + 19*F));
  print_generators(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(6, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(7*A - 11*B + 19*F));
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");

  Grid gr_cgs_needs_min(6);
  gr_cgs_needs_min.add_constraint(A == 7);
  gr_cgs_needs_min.add_constraint(B == -11);
  gr_cgs_needs_min.add_constraint(C == 0);
  gr_cgs_needs_min.add_constraint(D == 0);
  gr_cgs_needs_min.add_constraint(E == 0);
  gr_cgs_needs_min.add_constraint(F == 19);
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  Linear_Expression le = A + 2*B + 3*C + 4*D + 6*F;

  Generator exp_pnt(point(7*A - 11*B + 19*F));

  bool ok = check_maximize(gr_gs_min, le, 99, 1, exp_pnt, "gr_gs_min")
    && check_minimize(gr_gs_min, le, 99, 1, exp_pnt, "gr_gs_min");

  ok &= check_maximize(gr_gs_needs_min, le, 99, 1, exp_pnt, "gr_gs_needs_min")
    &&check_minimize(gr_gs_needs_min, le, 99, 1, exp_pnt, "gr_gs_needs_min");

  ok &= check_maximize(
          gr_cgs_needs_min, le, 99, 1, exp_pnt, "gr_cgs_needs_min")
    && check_minimize(
          gr_cgs_needs_min, le, 99, 1, exp_pnt, "gr_cgs_needs_min");

  return ok;
}

// Unbounded grid in 1D where the generator system is up-to-date but
// not minimized.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
unminimized_scalar_lattice_has_no_finite_extrema() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(A, 2));
  print_generators(gr, "*** gr generators before ***");

  bool ok = check_both(gr, A, "gr");
  print_generators(gr, "*** gr generators after ***");

  return ok;
}

// Check all four overloads without prescribing a particular witness.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
check_constant_extrema(const Grid& gr, const Linear_Expression& expr,
                       Coefficient_traits::const_reference expected_n,
                       Coefficient_traits::const_reference expected_d) {
  bool ok = true;
  for (unsigned mode = 0; mode != 4; ++mode) {
    Coefficient n = 17;
    Coefficient d = 19;
    bool attained = false;
    Generator g(point());
    const bool result
      = mode == 0 ? gr.maximize(expr, n, d, attained)
      : mode == 1 ? gr.minimize(expr, n, d, attained)
      : mode == 2 ? gr.maximize(expr, n, d, attained, g)
                  : gr.minimize(expr, n, d, attained, g);
    bool correct = result && attained && d > 0
      && n*expected_d == expected_n*d;
    if (result && mode >= 2) {
      correct = correct && g.is_point()
        && gr.relation_with(g).implies(Poly_Gen_Relation::subsumes());
      if (g.is_point()) {
        Coefficient value = expr.inhomogeneous_term()*g.divisor();
        for (dimension_type i = 0; i < expr.space_dimension(); ++i) {
          value += expr.coefficient(Variable(i))*g.coefficient(Variable(i));
        }
        correct = correct
          && value*expected_d == expected_n*g.divisor();
      }
    }
    nout << "constant extrema: " << expr << ", overload " << mode
         << ", value " << n << '/' << d << ", attained " << attained
         << ", correct " << correct << endl;
    ok = correct && ok;
  }
  return ok && gr.OK();
}

/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
check_failed_extrema(const Grid& gr, const Linear_Expression& expr) {
  bool ok = true;
  const Generator sentinel = point(23*Variable(0));
  for (unsigned mode = 0; mode != 4; ++mode) {
    Coefficient n = 17;
    Coefficient d = 19;
    bool attained = true;
    Generator g(sentinel);
    const bool result
      = mode == 0 ? gr.maximize(expr, n, d, attained)
      : mode == 1 ? gr.minimize(expr, n, d, attained)
      : mode == 2 ? gr.maximize(expr, n, d, attained, g)
                  : gr.minimize(expr, n, d, attained, g);
    const bool correct = !result && n == 17 && d == 19 && attained
      && g == sentinel;
    nout << "failed extrema: " << expr << ", overload " << mode
         << ", outputs unchanged " << correct << endl;
    ok = correct && ok;
  }
  return ok && gr.OK();
}

// Constant objectives retain their value in zero dimensions.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
zero_dimensional_constant_objectives_keep_their_value() {
  const Grid universe(0);
  const Grid empty(0, EMPTY);
  const int constants[] = {-7, 0, 5};
  bool ok = true;
  for (int value : constants) {
    const Linear_Expression expr(value);
    ok = check_constant_extrema(universe, expr, value, 1) && ok;
    ok = check_failed_extrema(empty, expr) && ok;
  }
  return ok;
}

// Affine objectives on rational points, including both representations.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
rational_singletons_preserve_affine_objective_constants() {
  Variable A(0);
  Grid from_generators(1, EMPTY);
  from_generators.add_grid_generator(grid_point(A, 2));
  Grid from_constraints(1);
  from_constraints.add_constraint(2*A == 1);
  const Grid grids[] = {from_generators, from_constraints};
  struct Test_Case {
    Linear_Expression expr;
    int n;
    int d;
  };
  const Test_Case cases[] = {
    {A + 1, 3, 2}, {A - 1, -1, 2}, {-3*A - 2, -7, 2},
    {Linear_Expression(5), 5, 1}, {A, 1, 2}, {2*A + 1, 2, 1},
    {Linear_Expression(0), 0, 1}
  };
  bool ok = true;
  for (const Grid& gr : grids) {
    for (const Test_Case& test_case : cases) {
      ok = check_constant_extrema(gr, test_case.expr,
                                  test_case.n, test_case.d) && ok;
    }
  }
  Grid negative(1, EMPTY);
  negative.add_grid_generator(grid_point(-2*A, 3));
  ok = check_constant_extrema(negative, A - 1, -5, 3) && ok;
  Grid integer(1, EMPTY);
  integer.add_grid_generator(grid_point(A));
  ok = check_constant_extrema(integer, A + 1, 2, 1) && ok;
  return ok;
}

// Constant objectives on non-singleton grids and failure controls.
/*! @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269 */
bool
constant_objectives_on_non_singletons_and_failure_controls() {
  Variable A(0);
  Variable B(1);
  Grid line(2, EMPTY);
  line.add_grid_generator(grid_point(A, 4));
  line.add_grid_generator(grid_line(3*A + 2*B));
  Grid line_from_constraints(2);
  line_from_constraints.add_constraint(4*A - 6*B == 1);
  const Grid lines[] = {line, line_from_constraints};
  bool ok = true;
  for (const Grid& gr : lines) {
    ok = check_constant_extrema(gr, 2*A - 3*B + 5, 11, 2) && ok;
    ok = check_constant_extrema(gr, 2*A - 3*B - 5, -9, 2) && ok;
    ok = check_constant_extrema(gr, 2*A - 3*B, 1, 2) && ok;
    ok = check_failed_extrema(gr, A + 1) && ok;
  }
  Grid discrete(2, EMPTY);
  discrete.add_grid_generator(grid_point(A, 2));
  discrete.add_grid_generator(parameter(B, 3));
  ok = check_constant_extrema(discrete, 3*A + 2, 7, 2) && ok;
  ok = check_failed_extrema(discrete, B + 1) && ok;
  ok = check_constant_extrema(Grid(2), Linear_Expression(-7), -7, 1) && ok;
  ok = check_failed_extrema(Grid(2, EMPTY), Linear_Expression(5)) && ok;
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_grid_has_no_extrema);
  DO_TEST(zero_dimensional_empty_grid_has_no_extrema);
  DO_TEST(zero_dimensional_universe_has_zero_objective_extrema);
  DO_TEST(rational_singleton_has_exact_linear_objective_extrema);
  DO_TEST(varying_coordinate_line_has_no_finite_extrema);
  DO_TEST(varying_skew_line_has_no_finite_extrema);
  DO_TEST(annihilated_line_has_zero_objective_extrema);
  DO_TEST(annihilated_parameter_has_zero_objective_extrema);
  DO_TEST(independent_lines_leave_objective_unbounded);
  DO_TEST(mixed_lines_and_parameters_leave_objective_unbounded);
  DO_TEST(affine_plane_has_constant_objective_and_valid_witnesses);
  DO_TEST(six_dimensional_singleton_has_exact_objective_value);
  DO_TEST(unminimized_scalar_lattice_has_no_finite_extrema);
  DO_TEST(zero_dimensional_constant_objectives_keep_their_value);
  DO_TEST(rational_singletons_preserve_affine_objective_constants);
  DO_TEST(constant_objectives_on_non_singletons_and_failure_controls);
END_MAIN
