/* Test Grid::is_topologically_closed().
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

// Empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
empty_grid_is_topologically_closed() {
  Grid gr(7, EMPTY);

  bool ok = (gr.is_topologically_closed());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension empty.

/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_empty_grid_is_topologically_closed() {
  Grid gr(0, EMPTY);

  bool ok = (gr.is_topologically_closed());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension universe.

/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_universe_is_topologically_closed() {
  Grid gr(0);

  bool ok = (gr.is_topologically_closed());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Point.

/*!
  @verifies PPL-SPEC-001249
*/
bool
singleton_is_topologically_closed_in_each_representation() {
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

  bool ok = (gr_gs_min.is_topologically_closed())
    && (gr_gs_needs_min.is_topologically_closed())
    && (gr_cgs_needs_min.is_topologically_closed());

  print_generators(gr_gs_min, "*** gr_gs_min ***");
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Line.

/*!
  @verifies PPL-SPEC-001249
*/
bool
affine_line_is_topologically_closed() {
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

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (gr_gs_min.is_topologically_closed())
    && (gr_gs_needs_min.is_topologically_closed())
    && (gr_cgs_needs_min.is_topologically_closed());

  print_generators(gr_gs_min, "*** gr_gs_min ***");
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Rectilinear.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rectilinear_lattice_is_topologically_closed() {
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

  bool ok = (gr_gs_min.is_topologically_closed())
    && (gr_gs_needs_min.is_topologically_closed())
    && (gr_cgs_needs_min.is_topologically_closed());

  print_generators(gr_gs_min, "*** gr_gs_min ***");
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Rectilinear with lines.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rectilinear_lattice_with_line_is_topologically_closed() {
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

  bool ok = (gr_gs_min.is_topologically_closed())
    && (gr_gs_needs_min.is_topologically_closed())
    && (gr_cgs_needs_min.is_topologically_closed());

  print_generators(gr_gs_min, "*** gr_gs_min ***");
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Skew.
/*!
  @verifies PPL-SPEC-001249
*/
bool
skew_lattice_is_topologically_closed() {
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

  bool ok = (gr_gs_min.is_topologically_closed())
    && (gr_gs_needs_min.is_topologically_closed())
    && (gr_cgs_needs_min.is_topologically_closed());

  print_generators(gr_gs_min, "*** gr_gs_min ***");
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Skew with lines.
/*!
  @verifies PPL-SPEC-001249
*/
bool
skew_lattice_with_line_is_topologically_closed() {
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

  bool ok = (gr_gs_min.is_topologically_closed())
    && (gr_gs_needs_min.is_topologically_closed())
    && (gr_cgs_needs_min.is_topologically_closed());

  print_generators(gr_gs_min, "*** gr_gs_min ***");
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Plane.
/*!
  @verifies PPL-SPEC-001249
*/
bool
embedded_plane_is_topologically_closed() {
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

  bool ok = (gr_gs_min.is_topologically_closed())
    && (gr_gs_needs_min.is_topologically_closed())
    && (gr_cgs_needs_min.is_topologically_closed());

  print_generators(gr_gs_min, "*** gr_gs_min ***");
  print_generators(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
latent_empty_grid_is_topologically_closed() {
  Variable A(0);

  Grid gr(3);
  gr.add_constraint(A == 1);
  gr.add_constraint(A == 2);

  print_congruences(gr, "*** gr ***");

  bool ok = (gr.is_topologically_closed());

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_grid_is_topologically_closed);
  DO_TEST(zero_dimensional_empty_grid_is_topologically_closed);
  DO_TEST(zero_dimensional_universe_is_topologically_closed);
  DO_TEST(singleton_is_topologically_closed_in_each_representation);
  DO_TEST(affine_line_is_topologically_closed);
  DO_TEST(rectilinear_lattice_is_topologically_closed);
  DO_TEST(rectilinear_lattice_with_line_is_topologically_closed);
  DO_TEST(skew_lattice_is_topologically_closed);
  DO_TEST(skew_lattice_with_line_is_topologically_closed);
  DO_TEST(embedded_plane_is_topologically_closed);
  DO_TEST(latent_empty_grid_is_topologically_closed);
END_MAIN
