/* Test Grid::remove_space_dimensions().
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

// Testing remove_space_dimensions

// Simple grid.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
remove_coordinate_from_relational_integral_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A - B == 0);
  gr.add_congruence(A %= 0);
  print_congruences(gr, "*** gr ***");

  Variables_Set vars;
  vars.insert(B);

  gr.remove_space_dimensions(vars);

  Grid known_gr(1);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// Empty grid.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
coordinate_removal_preserves_empty_grid() {
  Variable B(1);

  Grid gr(4, EMPTY);
  print_congruences(gr, "*** gr ***");

  Variables_Set vars;
  vars.insert(B);

  gr.remove_space_dimensions(vars);

  Grid known_gr(3, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// Universe grid.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
coordinate_removal_preserves_universe() {
  Variable C(2);
  Variable D(3);

  Grid gr(7, UNIVERSE);

  Variables_Set vars;
  vars.insert(C);
  vars.insert(D);

  gr.remove_space_dimensions(vars);

  Grid known_gr(5, UNIVERSE);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// From generators.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
remove_coordinates_from_generator_lattice() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System ggs;
  ggs.insert(grid_point(0*A));
  ggs.insert(grid_point(2*A));
  ggs.insert(grid_point(3*B));

  Grid gr(ggs);
  print_generators(gr, "*** gr ***");

  Variables_Set vars;
  vars.insert(B);

  gr.remove_space_dimensions(vars);

  Congruence_System known_cgs;
  known_cgs.insert((A %= 0) / 2);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// From congruences.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
remove_coordinates_from_congruence_lattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Variables_Set vars;
  vars.insert(B);
  vars.insert(D);

  Congruence_System cgs;
  cgs.insert((A + 2*C %= 0) / 3);
  cgs.insert((B - E %= 0) / 2);

  Grid gr(cgs);
  print_congruences(gr, "*** gr ***");

  gr.remove_space_dimensions(vars);

  Grid_Generator_System known_ggs;
  known_ggs.insert(grid_point());
  known_ggs.insert(grid_line(2*A - B));
  known_ggs.insert(grid_point(3*B, 2));
  known_ggs.insert(grid_line(C));

  Grid known_gr(known_ggs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// Variable set includes first dimension.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
coordinate_removal_including_first_variable_reindexes_residue() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_constraint(A - B == 0);
  gr.add_congruence(A %= 0);
  print_congruences(gr, "*** gr ***");

  Variables_Set vars;
  vars.insert(A);
  vars.insert(C);

  gr.remove_space_dimensions(vars);

  Grid known_gr(1);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// The resulting grid contains a parameter that is all zeros.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
projection_discards_zero_image_parameter() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(B));
  gr.add_grid_generator(grid_line(C));
  print_generators(gr, "*** gr ***");

  Variables_Set vars;
  vars.insert(B);

  gr.remove_space_dimensions(vars);

  Grid known_gr(2);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// The resulting grid contains a line that is all zeros.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
projection_discards_zero_image_line() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(parameter(B));
  gr.add_grid_generator(grid_line(C));
  print_generators(gr, "*** gr ***");

  Variables_Set vars;
  vars.insert(C);

  gr.remove_space_dimensions(vars);

  Grid known_gr(2);
  known_gr.add_congruence(A %= 0);
  known_gr.add_congruence(B %= 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// Empty variable set.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
empty_dimension_selection_preserves_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(B));
  gr.add_grid_generator(grid_line(C));
  print_generators(gr, "*** gr ***");

  Variables_Set vars;

  Grid known_gr = gr;

  gr.remove_space_dimensions(vars);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// Zero dimension universe resulting grid.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
removing_all_coordinates_yields_zero_dimensional_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(B));
  gr.add_grid_generator(grid_line(C));
  print_generators(gr, "*** gr ***");

  Variables_Set vars;
  vars.insert(A);
  vars.insert(B);
  vars.insert(C);

  gr.remove_space_dimensions(vars);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_space_dimensions(vars) ***");

  return ok;
}

// Space dimension exception.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
coordinate_removal_rejects_out_of_range_variable() {
  Variable B(1);

  Grid gr(1, EMPTY);
  print_congruences(gr, "*** gr ***");

  Variables_Set vars;
  vars.insert(B);

  try {
    gr.remove_space_dimensions(vars);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Eliminate the rational anchor C while retaining both lattice indices.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
fractional_correlated_projection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid actual(3);
  actual.add_congruence((3*C %= 1) / 6);
  actual.add_constraint(2*A - 2*C == 1);
  actual.add_congruence((B - 2*C %= 1) / 3);
  Variables_Set removed;
  removed.insert(C);

  Grid expected(2, EMPTY);
  expected.add_grid_generator(grid_point(5*A + 10*B, 6));
  expected.add_grid_generator(parameter(2*A + 4*B));
  expected.add_grid_generator(parameter(3*B));
  actual.remove_space_dimensions(removed);

  const bool ok = actual == expected && actual.space_dimension() == 2
    && actual.OK();
  print_generators(actual, "*** fractional correlated projection ***");
  return ok;
}

// Sparse removal renumbers the surviving A, C and E to A, B and C.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
sparse_fractional_projection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Grid actual(5);
  actual.add_congruence((2*A %= 1) / 4);
  actual.add_constraint(B - A == 1);
  actual.add_constraint(C - 3*A == -2);
  actual.add_constraint(3*E - 3*C == 1);
  Variables_Set removed;
  removed.insert(B);
  removed.insert(D);

  Grid expected(3, EMPTY);
  expected.add_grid_generator(grid_point(3*A - 3*B - C, 6));
  expected.add_grid_generator(parameter(2*A + 6*B + 6*C));
  actual.remove_space_dimensions(removed);

  const bool ok = actual == expected && actual.space_dimension() == 3
    && actual.OK();
  print_generators(actual, "*** sparse rational projection ***");
  return ok;
}

// Removed coordinates hide a line and two different integer periods.
/*! removespacedims1 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
generator_projection_periods() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid actual(4, EMPTY);
  actual.add_grid_generator(grid_point(A + 2*B + 3*C + 4*D, 3));
  actual.add_grid_generator(parameter(2*A + 3*B + 6*C));
  actual.add_grid_generator(parameter(3*A + 2*B + 4*D));
  actual.add_grid_generator(grid_line(B));
  Variables_Set removed;
  removed.insert(B);
  removed.insert(D);

  // After renumbering, B=1+6*k and B-3*A=-9*j.
  Grid expected(2);
  expected.add_congruence((B %= 1) / 6);
  expected.add_congruence((B - 3*A %= 0) / 9);
  actual.remove_space_dimensions(removed);

  const bool ok = actual == expected && actual.space_dimension() == 2
    && actual.OK();
  print_congruences(actual, "*** projected independent integer periods ***");
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(remove_coordinate_from_relational_integral_grid);
  DO_TEST(coordinate_removal_preserves_empty_grid);
  DO_TEST(coordinate_removal_preserves_universe);
  DO_TEST(remove_coordinates_from_generator_lattice);
  DO_TEST(remove_coordinates_from_congruence_lattice);
  DO_TEST(coordinate_removal_including_first_variable_reindexes_residue);
  DO_TEST(projection_discards_zero_image_parameter);
  DO_TEST(projection_discards_zero_image_line);
  DO_TEST(empty_dimension_selection_preserves_grid);
  DO_TEST(removing_all_coordinates_yields_zero_dimensional_universe);
  DO_TEST(coordinate_removal_rejects_out_of_range_variable);
  DO_TEST(fractional_correlated_projection);
  DO_TEST(sparse_fractional_projection);
  DO_TEST(generator_projection_periods);
END_MAIN
