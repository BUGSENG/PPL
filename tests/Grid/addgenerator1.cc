/* Test Grid::add_grid_generator().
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
#include <utility>

// grid1.cc also tests add_grid_generator.

// One dimension.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
first_negative_point_creates_singleton() {
  Variable A(0);

  Grid gr(1, EMPTY);

  print_congruences(gr, "*** gr ***");

  gr.add_grid_generator(grid_point(-A));

  Grid known_gr(1);
  known_gr.add_congruence((A == -1) / 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generator(grid_point(-A)) ***");

  return ok;
}

// Two dimensions.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
first_diagonal_point_creates_singleton() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);

  print_congruences(gr, "*** gr ***");
  gr.add_grid_generator(grid_point(A + B));

  Grid known_gr(2);
  known_gr.add_congruence((A == 1) / 0);
  known_gr.add_congruence((B == 1) / 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generator(grid_point(A + B)) ***");

  return ok;
}

// Add many generators to grid of two dimensions.

/*!
  @verifies PPL-SPEC-001273
*/
static bool
point_joins_and_line_leave_one_integral_coordinate() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);

  print_congruences(gr, "*** gr ***");

  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A + 2*B));
  gr.add_grid_generator(grid_point(A + B));
  gr.add_grid_generator(grid_point(2*A + 2*B));
  gr.add_grid_generator(grid_line(A));

  Grid known_gr(2);
  known_gr.add_congruence(B %= 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generator(...) ***");

  return ok;
}

// Add generators where one has a divisor.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
rational_point_and_line_create_shifted_affine_line() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_point(7*A, 4));
  gs.insert(grid_line(A - B));

  Grid gr(2, EMPTY);

  print_congruences(gr, "*** gr ***");

  for (const auto& generator : std::as_const(gs))
    gr.add_grid_generator(generator);

  Grid known_gr(2);
  known_gr.add_congruence((4*A + 4*B == 7) / 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generator(*i) ***");

  return ok;
}

// Add generators to a grid of a higher space dimension.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
lower_dimensional_generators_zero_extend_missing_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4, EMPTY);
  print_congruences(gr, "*** gr ***");

  gr.add_grid_generator(grid_point(7*A, 3));
  print_congruences(gr, "*** gr.add_grid_generator(grid_point(7*A, 3)) ***");
  gr.add_grid_generator(grid_line(A - B));

  Grid known_gr(4);

  known_gr.add_congruence((3*A + 3*B == 7) / 0);
  known_gr.add_congruence((C == 0) / 0);
  known_gr.add_congruence((D == 0) / 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generator(grid_line(A - B)) ***");

  return ok;
}

// Add a generator to a universe grid.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
adding_point_preserves_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4);

  print_congruences(gr, "*** gr ***");

  gr.add_grid_generator(grid_point(12*A + 7*D));

  Grid known_gr(4);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.add_grid_generator(grid_point(12*A + 7*D)) ***");

  return ok;
}

// adding a generator with a divisor to a grid of many generators.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
rational_parameter_updates_minimized_point_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);

  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));

  print_congruences(gr, "*** gr ***");

  // Minimize the grid.

  gr.add_grid_generator(grid_point(B, 3));

  Grid known_gr(2);
  known_gr.add_congruence(A %= 0);
  known_gr.add_congruence(3*B %= 0);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.add_grid_generator(grid_point(B, 3)) ***");

  return ok;
}

// Space dimension exception.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
reject_generator_beyond_grid_dimension() {
  Variable A(0);
  Variable C(2);

  Grid gr(2);

  try {
    gr.add_grid_generator(grid_point(A + C));
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Zero dimensions empty.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
first_point_fills_zero_dimensional_empty_grid() {
  Grid gr(0, EMPTY);

  print_congruences(gr, "*** gr ***");

  gr.add_grid_generator(grid_point());

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generator(grid_point()) ***");

  return ok;
}

// Zero dimension universe.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
adding_point_preserves_zero_dimensional_universe() {
  Grid gr(0);

  print_congruences(gr, "*** gr ***");

  gr.add_grid_generator(grid_point());

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generator(grid_point()) ***");

  return ok;
}

// Space dimension exception.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
reject_line_without_point_in_empty_grid() {
  Variable A(0);

  Grid gr(2, EMPTY);

  try {
    gr.add_grid_generator(grid_line(A));
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Try add parameter to empty grid.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
reject_parameter_without_point_in_empty_grid() {
  Grid gr(2, EMPTY);

  try {
    gr.add_grid_generator(parameter());
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Try add parameter to zero dimension empty grid.
/*!
  @verifies PPL-SPEC-001273
*/
static bool
reject_parameter_without_zero_dimensional_point() {
  Grid gr(0, EMPTY);

  try {
    gr.add_grid_generator(parameter());
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

BEGIN_MAIN
  DO_TEST(first_negative_point_creates_singleton);
  DO_TEST(first_diagonal_point_creates_singleton);
  DO_TEST(point_joins_and_line_leave_one_integral_coordinate);
  DO_TEST(rational_point_and_line_create_shifted_affine_line);
  DO_TEST(lower_dimensional_generators_zero_extend_missing_coordinates);
  DO_TEST(adding_point_preserves_universe);
  DO_TEST(rational_parameter_updates_minimized_point_lattice);
  DO_TEST(reject_generator_beyond_grid_dimension);
  DO_TEST(first_point_fills_zero_dimensional_empty_grid);
  DO_TEST(adding_point_preserves_zero_dimensional_universe);
  DO_TEST(reject_line_without_point_in_empty_grid);
  DO_TEST(reject_parameter_without_point_in_empty_grid);
  DO_TEST(reject_parameter_without_zero_dimensional_point);
END_MAIN
