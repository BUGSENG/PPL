/* Test Grid::minimized_grid_generators().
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

// Empty grid.
/*!
  \brief Check roundtrip empty grid through minimized generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_empty_grid_through_minimized_generators() {
  Grid gr1(17, EMPTY);
  print_generators(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.minimized_grid_generators();

  Grid gr2(gs);

  bool ok = (known_gr == gr2);

  print_generators(gr2, "*** gr2(gs) ***");

  return ok;
}

// Universe grid.

/*!
  \brief Check roundtrip universe through minimized generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_universe_through_minimized_generators() {
  Grid gr1(1);
  print_generators(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.minimized_grid_generators();

  Grid gr2(gs);

  bool ok = (known_gr == gr2);

  print_generators(gr2, "*** gr2(gs) ***");

  return ok;
}

// Zero dimension empty grid.
/*!
  \brief Check roundtrip zero dimensional empty through minimized generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_zero_dimensional_empty_through_minimized_generators() {
  Grid gr1(0, EMPTY);

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.minimized_grid_generators();

  Grid gr2(gs);

  bool ok = (known_gr == gr2);

  print_generators(gr2, "*** gr2(gs) ***");

  return ok;
}

// Zero dimension universe grid.
/*!
  \brief Check roundtrip zero dimensional universe through minimized
  generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_zero_dimensional_universe_through_minimized_generators() {
  Grid gr1(0);
  print_generators(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.minimized_grid_generators();

  Grid gr2(gs);

  bool ok = (known_gr == gr2);

  print_generators(gr2, "*** gr2(gs) ***");

  return ok;
}

// Skew grid in 3D.
/*!
  \brief Check roundtrip skew grid through minimized generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_skew_grid_through_minimized_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(3*B));
  gr1.add_grid_generator(grid_point(5*A + 2*B));
  gr1.add_grid_generator(grid_point(10*A + B));
  gr1.add_grid_generator(grid_point(7*B));
  gr1.add_grid_generator(grid_point(3*B + 4*C));
  gr1.add_grid_generator(grid_line(C));
  print_generators(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.minimized_grid_generators();

  Grid gr2(gs);

  bool ok = (known_gr == gr2);

  print_generators(gr2, "*** gr2(gs) ***");

  return ok;
}

// 3D rectilinear grid defined by congruences.
/*!
  \brief Check roundtrip rectilinear congruences through minimized
  generators.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
roundtrip_rectilinear_congruences_through_minimized_generators() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_congruence((A %= 0) / 10);
  gr1.add_congruence((B %= 10) / 0);
  print_congruences(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.minimized_grid_generators();

  Grid gr2(gs);

  bool ok = (known_gr == gr2);

  print_generators(gr2, "*** gr2(gs) ***");

  return ok;
}

// Get a reference to the empty generators, add a point, use the
// reference to create a new grid.
/*!
  \brief Check borrowed minimized generators track point insertion.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
borrowed_minimized_generators_track_point_insertion() {
  Grid gr1(2, EMPTY);

  const Grid_Generator_System& gs = gr1.minimized_grid_generators();

  // Add a point.  The idea is to check that `gs' still refers to a
  // generator system that matches the grid.
  gr1.add_grid_generator(grid_point());
  print_generators(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Grid gr2(gs);

  bool ok = (known_gr == gr2);

  print_generators(gr2, "*** gr2(gs) ***");

  return ok;
}

// In zero dimensions get a reference to the universe generators,
// empty the grid, and then use the reference to create a new grid.
/*!
  \brief Check borrowed zero dimensional minimized generators track
  emptiness.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
borrowed_zero_dimensional_minimized_generators_track_emptiness() {
  Grid gr1(0);

  const Grid_Generator_System& gs = gr1.minimized_grid_generators();

  // Empty the grid.  The idea is to check that `gs' still refers to a
  // generator system that matches the grid.
  gr1.add_congruence(Congruence::zero_dim_false());
  print_congruences(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Grid gr2(gs);

  bool ok = (known_gr == gr2);

  print_generators(gr2, "*** gr2(gs) ***");

  return ok;
}

// Empty grid, where updating the generators finds the grid empty.
/*!
  \brief Check generator minimization discovers inconsistent equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001250
*/
bool
generator_minimization_discovers_inconsistent_equalities() {
  Variable C(2);

  Grid gr1(4);
  gr1.add_constraint(C == 4);
  gr1.add_constraint(C == 0);
  print_congruences(gr1, "*** gr1 ***");

  Grid known_gr = gr1;

  Grid_Generator_System gs = gr1.minimized_grid_generators();

  Grid gr2(gs);

  bool ok = (known_gr == gr2);

  print_generators(gr2, "*** gr2(gs) ***");

  return ok;
}

} // namespace


BEGIN_MAIN
  DO_TEST(roundtrip_empty_grid_through_minimized_generators);
  DO_TEST(roundtrip_universe_through_minimized_generators);
  DO_TEST(roundtrip_zero_dimensional_empty_through_minimized_generators);
  DO_TEST(roundtrip_zero_dimensional_universe_through_minimized_generators);
  DO_TEST(roundtrip_skew_grid_through_minimized_generators);
  DO_TEST(roundtrip_rectilinear_congruences_through_minimized_generators);
  DO_TEST(borrowed_minimized_generators_track_point_insertion);
  DO_TEST(borrowed_zero_dimensional_minimized_generators_track_emptiness);
  DO_TEST(generator_minimization_discovers_inconsistent_equalities);
END_MAIN
