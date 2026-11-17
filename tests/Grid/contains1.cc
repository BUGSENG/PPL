/* Test Grid::contains().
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

// Grid of points containing empty grid.
/*!
  @verifies PPL-SPEC-001253
*/
bool
point_grid_contains_empty_grid() {
  Variable A(0);

  Grid_Generator_System gs;
  gs.insert(grid_point(A));

  Grid gr1(gs);

  Grid gr2(1, EMPTY);

  bool ok = (gr1.contains(gr2));

  print_generators(gr1, "*** gr1 ***");
  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Empty grid and grid of points.
/*!
  @verifies PPL-SPEC-001253
*/
bool
empty_grid_does_not_contain_point_grid() {
  Variable B(1);

  Grid gr1(2, EMPTY);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(B));

  Grid gr2(gs);

  bool ok = (!gr1.contains(gr2));

  print_generators(gr1, "*** gr1 ***");
  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Both empty.
/*!
  @verifies PPL-SPEC-001253
*/
bool
empty_grid_contains_empty_grid() {
  Grid gr1(4, EMPTY);

  Grid gr2(4, EMPTY);

  bool ok = (gr1.contains(gr2));

  print_generators(gr1, "*** gr1 ***");
  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Zero dimension universes.
/*!
  @verifies PPL-SPEC-001253
*/
bool
zero_dimensional_universe_contains_itself() {
  Grid gr1(0);

  Grid gr2(0);

  bool ok = (gr1.contains(gr2));

  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Self containment.
/*!
  @verifies PPL-SPEC-001253
*/
bool
grid_contains_itself() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence(A - B %= 0);
  gr.add_congruence(C %= 0);

  bool ok = (gr.contains(gr));

  print_congruences(gr, "*** gr ***");

  return ok;
}

// A grid strictly containing another.
/*!
  @verifies PPL-SPEC-001253
*/
bool
periodic_plane_grid_contains_diagonal_sublattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3);
  gr1.add_congruence(A - B %= 0);
  gr1.add_congruence(C %= 0);

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point());
  gr2.add_grid_generator(grid_point(2*A + 2*B + 2*C));

  bool ok = (gr1.contains(gr2));

  print_congruences(gr1, "*** gr1 ***");
  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// periodic_plane_grid_contains_diagonal_sublattice, the other way round.
/*!
  @verifies PPL-SPEC-001253
*/
bool
diagonal_sublattice_does_not_contain_periodic_planes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(grid_point(2*A + 2*B + 2*C));

  Grid gr2(3);
  gr2.add_congruence(A - B %= 0);
  gr2.add_congruence(C %= 0);

  bool ok = (!gr1.contains(gr2));

  print_generators(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// CHINA example that showed an error in cgs::is_included_in.
/*!
  @verifies PPL-SPEC-001253
*/
bool
distinct_singletons_do_not_contain_each_other() {
  Variable A(0);

  Grid gr1(1, EMPTY);
  gr1.add_grid_generator(grid_point());

  Grid gr2(1, EMPTY);
  gr2.add_grid_generator(grid_point(A));

  bool ok = !gr1.contains(gr2) && !gr2.contains(gr1);

  print_generators(gr1, "*** gr1 ***");
  print_generators(gr2, "*** gr2 ***");

  return ok;
}

// Space dimension exception
/*!
  @verifies PPL-SPEC-001253
*/
bool
containment_rejects_dimension_mismatch() {
  Grid gr1(1, EMPTY);
  gr1.add_grid_generator(grid_point());

  Grid gr2(21, EMPTY);

  try {
    gr1.contains(gr2);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(point_grid_contains_empty_grid);
  DO_TEST(empty_grid_does_not_contain_point_grid);
  DO_TEST(empty_grid_contains_empty_grid);
  DO_TEST(zero_dimensional_universe_contains_itself);
  DO_TEST(grid_contains_itself);
  DO_TEST(periodic_plane_grid_contains_diagonal_sublattice);
  DO_TEST(diagonal_sublattice_does_not_contain_periodic_planes);
  DO_TEST(distinct_singletons_do_not_contain_each_other);
  DO_TEST(containment_rejects_dimension_mismatch);
END_MAIN
