/* Test Grid::is_pointed().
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

namespace {

// Empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
empty_grid_is_discrete() {
  Grid gr(7, EMPTY);

  bool ok = (gr.is_discrete());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_empty_grid_is_discrete() {

  Grid gr(0, EMPTY);

  bool ok = (gr.is_discrete());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension universe.
/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_universe_is_discrete() {
  Grid gr(0);

  bool ok = (gr.is_discrete());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Point.
/*!
  @verifies PPL-SPEC-001249
*/
bool
singleton_discreteness_is_representation_independent() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B));

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B));

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_constraint(A == 3);
  gr_cgs_needs_min.add_constraint(B == 2);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (gr_gs_min.is_discrete())
    && (gr_gs_needs_min.is_discrete())
    && (gr_cgs_needs_min.is_discrete());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Line.
/*!
  @verifies PPL-SPEC-001249
*/
bool
continuous_line_is_not_discrete() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_min.add_grid_generator(grid_line(C));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_needs_min.add_grid_generator(grid_line(C));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_constraint(A == 3);
  gr_cgs_needs_min.add_constraint(B == 2);

  Grid gr_cgs_min(3);
  gr_cgs_min.add_constraint(A == 3);
  gr_cgs_min.add_constraint(B == 2);
  // Minimize the congruences.
  gr_cgs_min.minimized_congruences();

  // Grids gr_gs_min, gr_gs_needs_min, gr_cgs_needs_min and gr_cgs_min
  // are the same grids.

  bool ok = (!gr_gs_min.is_discrete())
    && (!gr_gs_needs_min.is_discrete())
    && (!gr_cgs_needs_min.is_discrete())
    && (!gr_cgs_min.is_discrete());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");
  print_congruences(gr_cgs_min, "*** gr_cgs_min ***");

  return ok;
}

// Rectilinear.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rectilinear_point_lattice_is_discrete() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_min.add_grid_generator(grid_point(3*A + B));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + B));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_constraint(A == 3);
  gr_cgs_needs_min.add_congruence(B %= 0);
  gr_cgs_needs_min.add_constraint(C == 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (gr_gs_min.is_discrete())
    && (gr_gs_needs_min.is_discrete())
    && (gr_cgs_needs_min.is_discrete());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Rectilinear with lines.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rectilinear_lattice_with_line_is_not_discrete() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_min.add_grid_generator(grid_point(3*A + B));
  gr_gs_min.add_grid_generator(grid_line(C));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + B));
  gr_gs_needs_min.add_grid_generator(grid_line(C));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_constraint(A == 3);
  gr_cgs_needs_min.add_congruence(B %= 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (!gr_gs_min.is_discrete())
    && (!gr_gs_needs_min.is_discrete())
    && (!gr_cgs_needs_min.is_discrete());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Skew.
/*!
  @verifies PPL-SPEC-001249
*/
bool
skew_point_lattice_is_discrete() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_point(A));
  gr_gs_min.add_grid_generator(grid_point(3*A + 3*B, 4));

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_point(A));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 3*B, 4));

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_congruence((4*B %= 0) / 3);
  gr_cgs_needs_min.add_congruence(A - B %= 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (gr_gs_min.is_discrete())
    && (gr_gs_needs_min.is_discrete())
    && (gr_cgs_needs_min.is_discrete());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Skew with lines.
/*!
  @verifies PPL-SPEC-001249
*/
bool
skew_lattice_with_line_is_not_discrete() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_point(A));
  gr_gs_min.add_grid_generator(grid_line(C));
  gr_gs_min.add_grid_generator(grid_point(3*A + 3*B, 4));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_point(A));
  gr_gs_needs_min.add_grid_generator(grid_line(C));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 3*B, 4));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_congruence((4*B %= 0) / 3);
  gr_cgs_needs_min.add_congruence(A - B %= 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (!gr_gs_min.is_discrete())
    && (!gr_gs_needs_min.is_discrete())
    && (!gr_cgs_needs_min.is_discrete());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Plane.
/*!
  @verifies PPL-SPEC-001249
*/
bool
embedded_plane_is_not_discrete() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr_gs_min(4, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_line(B));
  gr_gs_min.add_grid_generator(grid_line(C));

  Grid gr_gs_needs_min(4, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_line(B));
  gr_gs_needs_min.add_grid_generator(grid_line(C));

  Grid gr_cgs_needs_min(4);
  gr_cgs_needs_min.add_constraint(A == 0);
  gr_cgs_needs_min.add_constraint(D == 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (!gr_gs_min.is_discrete())
    && (!gr_gs_needs_min.is_discrete())
    && (!gr_cgs_needs_min.is_discrete());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
latent_empty_grid_is_discrete() {
  Variable A(0);

  Grid gr(3);
  gr.add_constraint(A == 1);
  gr.add_constraint(A == 2);

  bool ok = (gr.is_discrete());

  print_congruences(gr, "*** gr ***");

  return ok;
}


/*! @verifies PPL-SPEC-001249 */
bool
discreteness_counts_independent_pivots_including_the_integrality_row() {
  const Variable x(0), y(1), z(2);
  for (Representation rep : {DENSE, SPARSE}) {
    for (bool minimized : {false, true}) {
      Congruence_System rows(3, rep);
      rows.insert((x-y %= 0) / 2);
      rows.insert((y-z %= 0) / 2);
      rows.insert((2*x-2*y %= 0) / 4);
      Grid grid(std::move(rows));
      if (minimized) {
        (void) grid.minimized_congruences();
      }
      // These relations retain the real line (t,t,t).
      if (grid.is_discrete() || grid.is_discrete() || !grid.OK()) {
        return false;
      }
      // A third independent congruence leaves isolated lattice points.
      grid.add_congruence((z %= 1) / 2);
      if (!grid.is_discrete() || !grid.is_discrete() || !grid.OK()) {
        return false;
      }
      const Grid from_generators(grid.grid_generators());
      if (grid != from_generators || !grid.is_discrete()) {
        return false;
      }
      grid.add_congruence((z %= 0) / 2);
      if (!grid.is_discrete() || !grid.is_empty() || !grid.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001249 */
bool
mixed_equality_and_periodic_pivots_give_discrete_grids() {
  for (Representation rep : {DENSE, SPARSE}) {
    for (unsigned mask = 0; mask < 8; ++mask) {
      for (bool minimized : {false, true}) {
        Congruence_System rows(3, rep);
        for (dimension_type i = 0; i < 3; ++i) {
          if ((mask & (1U << i)) != 0) {
            rows.insert(2*Variable(i) == i+1);
          }
          else {
            rows.insert((2*Variable(i) %= i+1) / 3);
          }
        }
        Grid grid(std::move(rows));
        if (minimized) {
          (void) grid.minimized_congruences();
        }
        if (!grid.is_discrete() || !grid.is_discrete() || !grid.OK()) {
          return false;
        }
        const Grid from_generators(grid.grid_generators());
        if (grid != from_generators || !grid.is_discrete()) {
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_grid_is_discrete);
  DO_TEST(zero_dimensional_empty_grid_is_discrete);
  DO_TEST(zero_dimensional_universe_is_discrete);
  DO_TEST(singleton_discreteness_is_representation_independent);
  DO_TEST(continuous_line_is_not_discrete);
  DO_TEST(rectilinear_point_lattice_is_discrete);
  DO_TEST(rectilinear_lattice_with_line_is_not_discrete);
  DO_TEST(skew_point_lattice_is_discrete);
  DO_TEST(skew_lattice_with_line_is_not_discrete);
  DO_TEST(embedded_plane_is_not_discrete);
  DO_TEST(latent_empty_grid_is_discrete);
  DO_TEST(discreteness_counts_independent_pivots_including_the_integrality_row);
  DO_TEST(mixed_equality_and_periodic_pivots_give_discrete_grids);
END_MAIN
