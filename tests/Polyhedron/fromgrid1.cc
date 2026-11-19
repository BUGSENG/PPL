/* Test C_Polyhedron::C_Polyhedron(const Grid&)
   and NNC_Polyhedron::NNC_Polyhedron(const Grid&).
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

namespace {

// Constructs the polyhedron { x + y == 0, y - z == 0 }
// from a grid with the same equalities but 1 extra congruence.
/*!
  \brief Check grid conversion keeps equalities and forgets periodicity.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001325
*/
bool
grid_conversion_keeps_equalities_and_forgets_periodicity() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence((x + y %= 0) / 0);
  gr.add_congruence((y - z %= 0) / 0);
  gr.add_congruence((z %= 0) / 1);

  C_Polyhedron ph(gr);


  C_Polyhedron known_ph(gr.space_dimension());
  known_ph.add_constraint(x + y == 0);
  known_ph.add_constraint(y - z == 0);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// The grid is the xy plane.
/*!
  \brief Check convert universal grid to polyhedron.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001325
*/
bool
convert_universal_grid_to_polyhedron() {
  Grid gr(2);

  C_Polyhedron ph(gr);

  C_Polyhedron known_ph(gr.space_dimension());

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// This grid is unbounded.
/*!
  \brief Check proper grid congruences have universal convex hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001325
*/
bool
proper_grid_congruences_have_universal_convex_hull() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence((x + y %= 1) / 3);
  gr.add_congruence((y - z %= 2) / 5);

  C_Polyhedron ph(gr);

  C_Polyhedron known_ph(gr.space_dimension());

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// A zero-dimensional grid.
/*!
  \brief Check convert zero dimensional universal grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001325
*/
bool
convert_zero_dimensional_universal_grid() {
  Grid gr(0);

  C_Polyhedron ph(gr);

  C_Polyhedron known_ph;

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// An empty closed grid in 2D.
/*!
  \brief Check convert positive dimensional empty grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001325
*/
bool
convert_positive_dimensional_empty_grid() {
  Grid gr(2, EMPTY);

  C_Polyhedron ph(gr);

  C_Polyhedron known_ph(2, EMPTY);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// A single point.
/*!
  \brief Check convert grid affine point with free coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001325
*/
bool
convert_grid_affine_point_with_free_coordinate() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence((x + y %= 1) / 0);
  gr.add_congruence((y %= 0) / 0);

  C_Polyhedron ph(gr);

  C_Polyhedron known_ph(gr.space_dimension());
  known_ph.add_constraint(x == 1);
  known_ph.add_constraint(y == 0);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// A zero-dimensional empty grid.
/*!
  \brief Check convert zero dimensional empty grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001325
*/
bool
convert_zero_dimensional_empty_grid() {
  Grid gr(0, EMPTY);

  C_Polyhedron ph(gr);

  C_Polyhedron known_ph(0, EMPTY);

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

// The grid is the xy plane.
/*!
  \brief Check construct from universal grid constraint export.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001325
*/
bool
construct_from_universal_grid_constraint_export() {
  Grid gr(2);
  Constraint_System cs = gr.constraints();

  C_Polyhedron ph(cs);

  C_Polyhedron known_ph(gr.space_dimension());

  bool ok = (ph == known_ph);

  print_constraints(ph, "*** ph ***");
  print_constraints(known_ph, "*** known_ph ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(grid_conversion_keeps_equalities_and_forgets_periodicity);
  DO_TEST(convert_universal_grid_to_polyhedron);
  DO_TEST(proper_grid_congruences_have_universal_convex_hull);
  DO_TEST(convert_zero_dimensional_universal_grid);
  DO_TEST(convert_positive_dimensional_empty_grid);
  DO_TEST(convert_grid_affine_point_with_free_coordinate);
  DO_TEST(convert_zero_dimensional_empty_grid);
  DO_TEST(construct_from_universal_grid_constraint_export);
END_MAIN
