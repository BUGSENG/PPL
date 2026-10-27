/* Test Grid::Grid(const Box&).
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

namespace {

/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
box_conversion_retains_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A == 5);
  cs.insert(B <= 7);
  TBox box(cs);

  Grid gr(box);

  Grid known_result(2);

  known_result.refine_with_constraints(cs);

  bool ok = gr == known_result;

  print_congruences(gr, "*** gr ***");

  return ok;
}

/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
box_conversion_recognizes_coincident_bounds_as_equality() {
  Variable A(0);

  Constraint_System cs;
  cs.insert(A >= 5);
  cs.insert(A <= 5);
  TBox box(cs);

  Grid gr(box);

  Grid known_result(1);
  known_result.refine_with_constraint(A == 5);

  bool ok = gr == known_result;

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Three rational singleton coordinates share the denominator 30;
// the remaining coordinate spans a real line.
/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
rational_singleton_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Box<rt_r_oc> box(4);
  box.add_constraint(2*A == 1);
  box.add_constraint(3*B == -2);
  box.add_constraint(5*C == 7);
  Grid gr(box);

  Grid_Generator_System gs;
  gs.insert(grid_point(15*A - 20*B + 42*C, 30));
  gs.insert(grid_line(D));
  Grid known_result(gs);

  const bool ok = gr == known_result && gr.space_dimension() == 4
    && gr.OK();
  print_generators(gr, "*** rational singleton coordinates ***");
  return ok;
}

// Every coordinate has an interval with positive width.  Its affine
// hull is a real line, whether the bounds are strict or one-sided.
/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
interval_affine_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Box<rt_r_oc> box(3);
  box.add_constraint(A > -2);
  box.add_constraint(A < 3);
  box.add_constraint(B >= 7);
  box.add_constraint(C <= -5);
  Grid gr(box);

  Grid known_result(3);
  const bool ok = gr == known_result && gr.space_dimension() == 3
    && gr.OK();
  print_generators(gr, "*** interval affine hull ***");
  return ok;
}

// R^0 consists of the empty tuple.  An empty box has no affine hull
// points, including when emptiness follows from incompatible bounds.
/*! frombox1 behavior checks.
 * @verifies PPL-SPEC-001312
 */
bool
empty_and_zero_dimensional_boxes() {
  Variable A(0);

  Box<rt_r_oc> zero_universe(0);
  Box<rt_r_oc> zero_empty(0, EMPTY);
  Box<rt_r_oc> empty(3);
  empty.add_constraint(A >= 2);
  empty.add_constraint(A <= 1);

  Grid gr_zero_universe(zero_universe);
  Grid gr_zero_empty(zero_empty);
  Grid gr_empty(empty);
  Grid known_zero_universe(0);
  Grid known_zero_empty(0, EMPTY);
  Grid known_empty(3, EMPTY);

  return gr_zero_universe == known_zero_universe
    && gr_zero_empty == known_zero_empty
    && gr_empty == known_empty
    && gr_zero_universe.space_dimension() == 0
    && gr_zero_empty.space_dimension() == 0
    && gr_empty.space_dimension() == 3
    && gr_zero_universe.OK() && gr_zero_empty.OK() && gr_empty.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(box_conversion_retains_fixed_coordinate);
  DO_TEST(box_conversion_recognizes_coincident_bounds_as_equality);
  DO_TEST(rational_singleton_coordinates);
  DO_TEST(interval_affine_hull);
  DO_TEST(empty_and_zero_dimensional_boxes);
END_MAIN
