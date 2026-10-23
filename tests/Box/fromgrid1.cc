/* Test Box::Box(const Grid&, Complexity_Class).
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

// Minimized rectilinear grid.
/*! @verifies PPL-SPEC-001050 */
bool
rectangular_lattice_has_universe_coordinate_hull() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(B));
  gr.add_grid_generator(grid_point(3*A + B));
  gr.add_grid_generator(grid_point(3*A + 3*B));

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(2, UNIVERSE);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Skew grid.
/*! @verifies PPL-SPEC-001050 */
bool
skew_lattice_has_universe_coordinate_hull() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(  A +   B));
  gr.add_grid_generator(grid_point(2*A + 3*B));
  gr.add_grid_generator(grid_point(  A + 4*B));

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(2, UNIVERSE);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Skew grid, with a divisor.
/*! @verifies PPL-SPEC-001050 */
bool
fractional_skew_lattice_has_universe_coordinate_hull() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(2*A));
  gr.add_grid_generator(grid_point(  A + 2*B, 2));

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(2, UNIVERSE);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Grid containing a line.
/*! @verifies PPL-SPEC-001050 */
bool
grid_line_and_independent_period_free_all_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_line(A + 2*B));
  gr.add_grid_generator(grid_point(C, 2));

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(3, UNIVERSE);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Universe grid.
/*! @verifies PPL-SPEC-001050 */
bool
convert_universe_grid() {
  Grid gr(3, UNIVERSE);

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(3, UNIVERSE);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Grid which is a single point.
/*! @verifies PPL-SPEC-001050 */
bool
roundtrip_fractional_grid_singleton() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(16*A + 6*B - 6*C, 7));

  print_congruences(gr1, "*** gr1 before ***");

  Rational_Box box1(gr1);

  Rational_Box known_box(3);
  known_box.add_constraint(7*A == 16);
  known_box.add_constraint(7*B == 6);
  known_box.add_constraint(7*C == -6);

  bool ok = (box1 == known_box);

  print_constraints(box1, "*** box1 ***");
  print_congruences(gr1, "*** gr1 after ***");
  print_constraints(known_box, "*** known_box ***");

  if (ok) {
    Grid gr2(box1);

    print_congruences(gr2, "*** gr2 before ***");

    Rational_Box box2(gr2);

    ok = (box2 == known_box);

    print_constraints(box2, "*** box2 ***");
    print_congruences(gr2, "*** gr2 after ***");
    print_constraints(known_box, "*** known_box ***");
  }

  return ok;
}

// Empty grid.
/*! @verifies PPL-SPEC-001050 */
bool
roundtrip_empty_grid() {
  Grid gr1(3, EMPTY);

  print_congruences(gr1, "*** gr1 before ***");

  Rational_Box box1(gr1);

  Rational_Box known_box(3, EMPTY);

  bool ok = (box1 == known_box);

  print_constraints(box1, "*** box1 ***");
  print_congruences(gr1, "*** gr1 after ***");
  print_constraints(known_box, "*** known_box ***");

  if (ok) {
    Grid gr2(box1);

    print_congruences(gr2, "*** gr2 before ***");

    Rational_Box box2(gr2);

    ok = (box2 == known_box);

    print_constraints(box2, "*** box2 ***");
    print_congruences(gr2, "*** gr2 after ***");
    print_constraints(known_box, "*** known_box ***");
  }

  return ok;
}

// A grid with redundant generators.
/*! @verifies PPL-SPEC-001050 */
bool
redundant_grid_generators_preserve_fixed_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A + B));
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(2*A));

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(3);
  known_box.add_constraint(C == 0);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// A grid defined by congruences.
/*! @verifies PPL-SPEC-001050 */
bool
grid_equalities_fix_axis_despite_proper_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A + 2*C %= 0) / 2);
  gr.add_congruence((A %= 0) / 5);
  gr.add_constraint(2*B == 3);

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(3);
  known_box.add_constraint(2*B == 3);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Grid which is a single point.
/*! @verifies PPL-SPEC-001050 */
bool
roundtrip_grid_singleton_with_integral_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(16*A + 14*B - 6*C, 7));

  print_congruences(gr1, "*** gr1 before ***");

  Rational_Box box1(gr1);

  Rational_Box known_box(3);
  known_box.add_constraint(7*A == 16);
  known_box.add_constraint(B == 2);
  known_box.add_constraint(7*C == -6);

  bool ok = (box1 == known_box);

  print_constraints(box1, "*** box1 ***");
  print_congruences(gr1, "*** gr1 after ***");
  print_constraints(known_box, "*** known_box ***");

  if (ok) {
    Grid gr2(box1);

    print_congruences(gr2, "*** gr2 before ***");

    Rational_Box box2(gr2);

    ok = (box2 == known_box);

    print_constraints(box2, "*** box2 ***");
    print_congruences(gr2, "*** gr2 after ***");
    print_constraints(known_box, "*** known_box ***");
  }

  return ok;
}

// An empty grid defined by congruences.
/*! @verifies PPL-SPEC-001050 */
bool
roundtrip_inconsistent_congruence_grid() {
  Variable A(0);

  Grid gr1(3);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_congruence((A %= 1) / 2);

  print_congruences(gr1, "*** gr1 before ***");

  Rational_Box box1(gr1);

  Rational_Box known_box(3, EMPTY);

  bool ok = (box1 == known_box);

  print_constraints(box1, "*** box1 ***");
  print_congruences(gr1, "*** gr1 after ***");
  print_constraints(known_box, "*** known_box ***");

  if (ok) {
    Grid gr2(box1);

    print_congruences(gr2, "*** gr2 before ***");

    Rational_Box box2(gr2);

    ok = (box2 == known_box);

    print_constraints(box2, "*** box2 ***");
    print_congruences(gr2, "*** gr2 after ***");
    print_constraints(known_box, "*** known_box ***");
  }

  return ok;
}

// Simple grid where all the points have the same value in one of the
// dimensions (B).
/*! @verifies PPL-SPEC-001050 */
bool
grid_parameters_leave_missing_axis_fixed() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(C));
  gr.add_grid_generator(grid_point(D));

  print_generators(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(4);
  known_box.add_constraint(B == 0);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Simple grid, with a divisor, such that the fractions for some
// intervals (B and C) will be reduced before being assigned to the
// intervals.
/*! @verifies PPL-SPEC-001050 */
bool
reduce_fractional_fixed_coordinates_during_grid_conversion() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4, EMPTY);
  gr.add_grid_generator(grid_point(  A + 2*B + 4*C, 4));
  gr.add_grid_generator(grid_point(2*A + 2*B + 4*C, 4));
  gr.add_grid_generator(grid_point(  A + 2*B + 4*C + D, 4));

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(4, UNIVERSE);
  known_box.add_constraint(2*B == 1);
  known_box.add_constraint(C == 1);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Zero dimension empty grid.
/*! @verifies PPL-SPEC-001050 */
bool
convert_zero_dimensional_empty_grid() {
  Grid gr(0, EMPTY);

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(0, EMPTY);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Zero dimension universe grid.
/*! @verifies PPL-SPEC-001050 */
bool
convert_zero_dimensional_grid_universe() {
  Grid gr(0, UNIVERSE);

  print_congruences(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(0, UNIVERSE);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Simple grid, with a divisor and 2 points.
/*! @verifies PPL-SPEC-001050 */
bool
distinct_fractional_grid_points_span_unbounded_axis() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(A, 2));
  print_generators(gr, "*** gr before ***");

  Rational_Box box(gr);

  Rational_Box known_box(1, UNIVERSE);

  bool ok = (box == known_box);

  print_constraints(box, "*** box ***");
  print_generators(gr, "*** gr after ***");
  print_congruences(gr, "*** gr after ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}


/*! @verifies PPL-SPEC-001050 */
bool
box_of_grid_degenerate_states_preserves_ambient_dimension() {
  for (dimension_type dim : {0U, 1U, 4U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Grid grid(dim, kind);
      const TBox box(grid);
      if (!box.OK() || !grid.OK() || box.space_dimension() != dim
          || C_Polyhedron(box) != C_Polyhedron(dim, kind))
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001050 */
bool
box_of_a_correlated_lattice_has_free_varying_coordinates() {
  const Variable A(0), B(1), C(2);
  Grid_Generator_System rows;
  rows.insert(grid_point(2*A-B+3*C));
  rows.insert(parameter(3*A+6*B));
  const Grid grid(rows), saved(grid);
  const TBox box(grid);
  C_Polyhedron literal(3);
  literal.add_constraint(C == 3);
  return box.OK() && C_Polyhedron(box) == literal && grid == saved
    && !box.constrains(A) && !box.constrains(B);
}

/*! @verifies PPL-SPEC-001050 */
bool
box_of_lattice_and_line_directions_retains_only_fixed_coordinates() {
  const Variable A(0), B(1), C(2), D(3);
  Grid_Generator_System rows;
  rows.insert(grid_point(2*A+B-3*C+4*D));
  rows.insert(parameter(3*A+B));
  rows.insert(parameter(3*A-B));
  rows.insert(grid_line(C));
  const Grid grid(rows);
  const TBox box(grid);
  C_Polyhedron literal(4);
  literal.add_constraint(D == 4);
  return box.OK() && C_Polyhedron(box) == literal
    && !box.constrains(A) && !box.constrains(B) && !box.constrains(C);
}

/*! @verifies PPL-SPEC-001050 */
bool
dyadic_singleton_grid_box_roundtrips_without_losing_coordinates() {
  const Variable A(0), B(1), C(2);
  Grid_Generator_System rows;
  rows.insert(grid_point(5*A-3*B+2*C, 2));
  const Grid source(rows);
  const TBox box(source);
  C_Polyhedron literal(3);
  literal.add_constraint(2*A == 5);
  literal.add_constraint(2*B == -3);
  literal.add_constraint(C == 1);
  const Grid recovered(box);
  return box.OK() && recovered.OK() && C_Polyhedron(box) == literal
    && recovered == source;
}

} // namespace

BEGIN_MAIN
  DO_TEST(rectangular_lattice_has_universe_coordinate_hull);
  DO_TEST(skew_lattice_has_universe_coordinate_hull);
  DO_TEST(fractional_skew_lattice_has_universe_coordinate_hull);
  DO_TEST(grid_line_and_independent_period_free_all_coordinates);
  DO_TEST(convert_universe_grid);
  DO_TEST(roundtrip_fractional_grid_singleton);
  DO_TEST(roundtrip_empty_grid);
  DO_TEST(redundant_grid_generators_preserve_fixed_axis);
  DO_TEST(grid_equalities_fix_axis_despite_proper_congruences);
  DO_TEST(roundtrip_grid_singleton_with_integral_coordinate);
  DO_TEST(roundtrip_inconsistent_congruence_grid);
  DO_TEST(grid_parameters_leave_missing_axis_fixed);
  DO_TEST(reduce_fractional_fixed_coordinates_during_grid_conversion);
  DO_TEST(convert_zero_dimensional_empty_grid);
  DO_TEST(convert_zero_dimensional_grid_universe);
  DO_TEST(distinct_fractional_grid_points_span_unbounded_axis);
  DO_TEST(box_of_grid_degenerate_states_preserves_ambient_dimension);
  DO_TEST(box_of_a_correlated_lattice_has_free_varying_coordinates);
  DO_TEST(box_of_lattice_and_line_directions_retains_only_fixed_coordinates);
  DO_TEST(dyadic_singleton_grid_box_roundtrips_without_losing_coordinates);
END_MAIN
