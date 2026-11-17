/* Test Grid::is_universe().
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

// One dimension.
/*!
  @verifies PPL-SPEC-001249
*/
bool
one_dimensional_universe_reports_universe() {
  Grid gr(1);

  bool ok = (gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Many dimensions.

/*!
  @verifies PPL-SPEC-001249
*/
bool
multidimensional_universe_reports_universe() {
  Grid gr(6);

  bool ok = (gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension universe.

/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_universe_reports_universe() {
  Grid gr(0);

  bool ok = (gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension empty.

/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_empty_grid_is_not_universe() {
  Grid gr(0, EMPTY);

  bool ok = (!gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Empty grid.

/*!
  @verifies PPL-SPEC-001249
*/
bool
positive_dimensional_empty_grid_is_not_universe() {
  Grid gr(2, EMPTY);

  bool ok = (!gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Grid of congruences.

/*!
  @verifies PPL-SPEC-001249
*/
bool
proper_congruence_grid_is_not_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + B + C %= 0) / 3);

  Grid gr(cgs);

  bool ok = (!gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Universe grid of congruences.

/*!
  @verifies PPL-SPEC-001249
*/
bool
tautological_constant_congruence_defines_universe() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((0*C %= 6) / 3);

  Grid gr(cgs);

  bool ok = (gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Grid of generators.

/*!
  @verifies PPL-SPEC-001249
*/
bool
single_point_generator_does_not_define_universe() {
  Variable A(0);
  Variable E(4);

  Grid_Generator_System gs;
  gs.insert(grid_point(A + 3*E));

  Grid gr(gs);

  bool ok = (!gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Universe grid of generators.
/*!
  @verifies PPL-SPEC-001249
*/
bool
independent_line_generators_define_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Grid_Generator_System gs;
  gs.insert(grid_point(A + 3*E));
  gs.insert(grid_line(A));
  gs.insert(grid_line(B));
  gs.insert(grid_line(C));
  gs.insert(grid_line(D));
  gs.insert(grid_line(E));

  Grid gr(gs);

  bool ok = (gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Minimized congruences.
/*!
  @verifies PPL-SPEC-001249
*/
bool
minimized_proper_congruence_grid_is_not_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + B + C %= 0) / 3);

  Grid gr(cgs);

  // Minimize the congruences.
  gr.minimized_congruences();

  bool ok = (!gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Minimized universe congruences.
/*!
  @verifies PPL-SPEC-001249
*/
bool
minimized_zero_residue_constant_congruence_defines_universe() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((0*C %= 3) / 3);

  Grid gr(cgs);

  // Minimize the congruences.
  gr.minimized_congruences();

  bool ok = (gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Minimized universe congruences.
/*!
  @verifies PPL-SPEC-001249
*/
bool
minimized_multiple_residue_constant_congruence_defines_universe() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((0*C %= 4) / 2);

  Grid gr(cgs);

  // Minimize the congruences.
  gr.minimized_congruences();

  bool ok = (gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Universe after remove_space_dimensions.

/*!
  @verifies PPL-SPEC-001249
*/
bool
removing_constrained_dimension_yields_universe() {
  Variable A(0);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + 0*C %= 4) / 2);

  Grid gr(cgs);

  Variables_Set vars;
  vars.insert(A);

  gr.remove_space_dimensions(vars);

  // Minimize the congruences.
  gr.minimized_congruences();

  bool ok = (gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Empty from a simple constraint.

/*!
  @verifies PPL-SPEC-001249
*/
bool
trivial_constant_equality_defines_universe() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert(0*C == 0);

  Grid gr(cgs);

  // Minimize the congruences.
  gr.minimized_congruences();

  bool ok = (gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Congruences before minimization, where a point is required to
// determine that the grid is a strict subset of the universe.

/*!
  @verifies PPL-SPEC-001249
*/
bool
unminimized_fixed_coordinate_is_not_universe() {
  Variable A(0);

  Congruence_System cgs;
  cgs.insert(A == 3);

  Grid gr(cgs);

  bool ok = (!gr.is_universe());

  print_congruences(gr, "*** gr ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(one_dimensional_universe_reports_universe);
  DO_TEST(multidimensional_universe_reports_universe);
  DO_TEST(zero_dimensional_universe_reports_universe);
  DO_TEST(zero_dimensional_empty_grid_is_not_universe);
  DO_TEST(positive_dimensional_empty_grid_is_not_universe);
  DO_TEST(proper_congruence_grid_is_not_universe);
  DO_TEST(tautological_constant_congruence_defines_universe);
  DO_TEST(single_point_generator_does_not_define_universe);
  DO_TEST(independent_line_generators_define_universe);
  DO_TEST(minimized_proper_congruence_grid_is_not_universe);
  DO_TEST(minimized_zero_residue_constant_congruence_defines_universe);
  DO_TEST(minimized_multiple_residue_constant_congruence_defines_universe);
  DO_TEST(removing_constrained_dimension_yields_universe);
  DO_TEST(trivial_constant_equality_defines_universe);
  DO_TEST(unminimized_fixed_coordinate_is_not_universe);
END_MAIN
