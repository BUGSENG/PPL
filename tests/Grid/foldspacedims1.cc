/* Test Grid::fold_space_dimensions().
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

// Universe grid.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
folding_universe_preserves_universe() {
  Variable A(0);
  Variable B(1);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");

  Variables_Set to_fold;
  to_fold.insert(A);

  gr.fold_space_dimensions(to_fold, B);

  Grid known_gr(2);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, B) ***");

  return ok;
}

// Empty grid.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
folding_empty_grid_preserves_emptiness() {
  Variable A(0);
  Variable B(1);

  Grid gr(3, EMPTY);
  print_congruences(gr, "*** gr ***");

  Variables_Set to_fold;
  to_fold.insert(A);

  gr.fold_space_dimensions(to_fold, B);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, B) ***");

  return ok;
}

// Trivial fold.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
empty_dimension_fold_is_identity() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A + B + C %= 2) / 3);
  print_congruences(gr, "*** gr ***");

  Grid known_gr = gr;

  Variables_Set to_fold;

  gr.fold_space_dimensions(to_fold, B);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, B) ***");

  return ok;
}

// Simple fold from congruences.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_congruence_defined_coordinates() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 1);
  gr.add_congruence((B %= 1) / 3);
  print_congruences(gr, "*** gr ***");

  Variables_Set to_fold;
  to_fold.insert(A);

  gr.fold_space_dimensions(to_fold, B);

  Grid known_gr(1);
  known_gr.add_congruence(A %= 1);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, B) ***");

  return ok;
}

// Simple fold from generators.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_generator_defined_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(A + 2*B + 2*C));
  gr.add_grid_generator(grid_point(A + 2*B + 4*C));
  gr.add_grid_generator(grid_point(A + 6*B + 2*C));
  print_generators(gr, "*** gr ***");

  Variables_Set to_fold;
  to_fold.insert(C);

  gr.fold_space_dimensions(to_fold, B);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(A + 2*B));
  known_gr.add_grid_generator(grid_point(A + 4*B));

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, B) ***");

  return ok;
}

// Folding several dimensions into a higher dimension.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_multiple_coordinates_into_higher_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 2) / 3);
  gr.add_congruence((B %= 8) / 9);
  gr.add_congruence((C == 17) / 0);
  print_congruences(gr, "*** gr ***");

  Variables_Set to_fold;
  to_fold.insert(A);
  to_fold.insert(B);

  gr.fold_space_dimensions(to_fold, C);

  Grid known_gr(1);
  known_gr.add_congruence((A %= 2) / 3);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, C) ***");

  return ok;
}

// Folding dimensions into a lower dimension.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_coordinates_into_lower_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4);
  gr.add_congruence((A - B %= 3) / 4);
  gr.add_congruence((C %= 5) / 9);
  gr.add_congruence((D %= 2) / 6);
  print_congruences(gr, "*** gr ***");

  Variables_Set to_fold;
  to_fold.insert(C);
  to_fold.insert(D);

  gr.fold_space_dimensions(to_fold, A);

  Grid known_gr(2);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, A) ***");

  return ok;
}

// Folding dimensions into an intermediate dimension.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_coordinates_into_intermediate_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4);
  gr.add_congruence((A %= 0) / 2);
  gr.add_congruence((B %= 0) / 9);
  gr.add_congruence((C %= 0) / 6);
  gr.add_congruence((D %= 0) / 12);
  print_congruences(gr, "*** gr ***");

  Variables_Set to_fold;
  to_fold.insert(B);
  to_fold.insert(D);

  gr.fold_space_dimensions(to_fold, C);

  Grid known_gr(2);
  known_gr.add_congruence((A %= 0) / 2);
  known_gr.add_congruence((B %= 0) / 3);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, C) ***");

  return ok;
}

// Test folding dimensions of a relational grid into an intermediate
// dimension.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_relational_coordinates_to_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(4);
  gr.add_congruence((A - B %= 0) / 9);
  gr.add_congruence((C %= 0) / 6);
  gr.add_congruence((D %= 0) / 12);
  print_congruences(gr, "*** gr ***");

  Variables_Set to_fold;
  to_fold.insert(B);
  to_fold.insert(D);

  gr.fold_space_dimensions(to_fold, C);

  Grid known_gr(2);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, C) ***");

  return ok;
}

// One dimension.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
empty_fold_preserves_one_dimensional_residue() {
  Variable A(0);

  Grid gr(1);
  gr.add_congruence((A %= 3) / 7);
  print_congruences(gr, "*** gr ***");

  Grid known_gr = gr;

  Variables_Set to_fold;

  gr.fold_space_dimensions(to_fold, A);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, A) ***");

  return ok;
}

// Test folding dimensions of a relational grid into an intermediate
// dimension, where the resulting grid is smaller than the universe.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_relational_coordinates_retains_integrality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_constraint(A - B == 0);
  gr.add_congruence(A %= 0);
  gr.add_constraint(C == 0);
  print_congruences(gr, "*** gr ***");

  Variables_Set to_fold;
  to_fold.insert(A);

  gr.fold_space_dimensions(to_fold, C);

  Grid known_gr(2);
  known_gr.add_congruence(A %= 0);
  known_gr.add_congruence(B %= 0);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.fold_space_dimensions(to_fold, C) ***");

  return ok;
}

// Second parameter of greater dimension than grid.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_rejects_out_of_range_target() {
  Variable A(0);
  Variable B(1);

  Grid gr(1, EMPTY);

  Variables_Set vars;
  vars.insert(A);

  try {
    gr.fold_space_dimensions(vars, B);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Highest variable in set of greater dimension than grid.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_rejects_out_of_range_highest_source() {
  Variable B(1);

  Grid gr(3, EMPTY);

  Variables_Set vars;
  vars.insert(B);

  try {
    gr.fold_space_dimensions(vars, B);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Dimension of highest variable in set greater than dimension of
// grid.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_rejects_source_beyond_single_coordinate_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr(1, EMPTY);

  Variables_Set vars;
  vars.insert(B);

  try {
    gr.fold_space_dimensions(vars, A);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// The folded period is gcd(6, 10, 3-1)=2, including the anchor difference.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_anchor_difference_and_periods() {
  Variable A(0);
  Variable B(1);

  Grid actual(2, EMPTY);
  actual.add_grid_generator(grid_point(A + 3*B));
  actual.add_grid_generator(parameter(6*A));
  actual.add_grid_generator(parameter(10*B));
  Variables_Set folded;
  folded.insert(B);

  Grid expected(1, EMPTY);
  expected.add_grid_generator(grid_point(A));
  expected.add_grid_generator(parameter(2*A));
  actual.fold_space_dimensions(folded, A);

  // Moving the second anchor by one changes the hull to all integers.
  Grid changed_phase(2, EMPTY);
  changed_phase.add_grid_generator(grid_point(A + 2*B));
  changed_phase.add_grid_generator(parameter(6*A));
  changed_phase.add_grid_generator(parameter(10*B));
  Grid phase_expected(1, EMPTY);
  phase_expected.add_grid_generator(grid_point(A));
  phase_expected.add_grid_generator(parameter(A));
  changed_phase.fold_space_dimensions(folded, A);

  const bool ok = actual == expected && actual.space_dimension() == 1
    && changed_phase == phase_expected && changed_phase.space_dimension() == 1
    && actual.OK() && changed_phase.OK();
  print_generators(actual, "*** folded anchor difference and periods ***");
  return ok;
}

// The two offsets share A=1/3+2*k and differ by one whole unit.
/*! foldspacedims1 behavior checks.
 * @verifies PPL-SPEC-001302
 */
bool
fold_correlated_fractional_offsets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid actual(3);
  actual.add_congruence((3*A %= 1) / 6);
  actual.add_constraint(2*B - 2*A == 1);
  actual.add_constraint(2*C - 2*A == 3);
  Variables_Set folded;
  folded.insert(C);

  Grid expected(2, EMPTY);
  expected.add_grid_generator(grid_point(2*A + 5*B, 6));
  expected.add_grid_generator(parameter(2*A + 2*B));
  expected.add_grid_generator(parameter(B));
  actual.fold_space_dimensions(folded, B);

  const bool ok = actual == expected && actual.space_dimension() == 2
    && actual.OK();
  print_generators(actual, "*** folded correlated rational offsets ***");
  return ok;
}

// Each oracle image is taken from the entry grid, not the growing join.
/*!
 * @verifies PPL-SPEC-001302
 */
bool
fold_original_grid_images_with_periods_and_lines() {
  for (const Representation rep : {DENSE, SPARSE}) {
    for (const dimension_type destination : {0U, 2U, 4U}) {
      const Variable dest(destination);
      for (unsigned kind = 0; kind < 5; ++kind) {
        Grid_Generator_System gs(rep);
        Linear_Expression a(rep);
        a.set_space_dimension(5);
        a.set_coefficient(Variable(0), 1);
        a.set_coefficient(Variable(2), -1);
        a.set_coefficient(Variable(4), 1);
        gs.insert(grid_point(a, 2));
        gs.insert(grid_point(a + Variable(1) + Variable(3), 2));
        if (kind == 3) {
          gs.insert(parameter(dest, 2));
          gs.insert(parameter(Variable(1) - Variable(3), 2));
        }
        if (kind == 4) {
          gs.insert(grid_line(dest));
          gs.insert(grid_line(Variable(1) - Variable(3)));
        }
        const Grid seed = kind == 0 ? Grid(5, UNIVERSE)
                        : kind == 1 ? Grid(5, EMPTY) : Grid(gs);
        for (unsigned history = 0; history < 3; ++history) {
          Grid input(seed);
          if (history == 1) {
            input.minimized_congruences();
            input.minimized_grid_generators();
          }
          else if (history == 2) {
            input.add_congruence(Variable(1) %= 0);
          }
          for (const unsigned count : {0U, 1U, 3U}) {
            Variables_Set sources;
            for (dimension_type i = 0; i < 5 && sources.size() < count; ++i) {
              if (i != destination) {
                sources.insert(Variable(i));
              }
            }
            Grid expected(input);
            for (const dimension_type i : sources) {
              Grid image(input);
              image.affine_image(dest, Variable(i));
              expected.upper_bound_assign(image);
            }
            expected.remove_space_dimensions(sources);
            Grid actual(input);
            actual.fold_space_dimensions(sources, dest);
            if (actual != expected || !actual.OK()
                || actual.space_dimension() != 5 - count) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(fold_original_grid_images_with_periods_and_lines);
  DO_TEST(folding_universe_preserves_universe);
  DO_TEST(folding_empty_grid_preserves_emptiness);
  DO_TEST(empty_dimension_fold_is_identity);
  DO_TEST(fold_congruence_defined_coordinates);
  DO_TEST(fold_generator_defined_coordinates);
  DO_TEST(fold_multiple_coordinates_into_higher_coordinate);
  DO_TEST(fold_coordinates_into_lower_coordinate);
  DO_TEST(fold_coordinates_into_intermediate_coordinate);
  DO_TEST(fold_relational_coordinates_to_universe);
  DO_TEST(empty_fold_preserves_one_dimensional_residue);
  DO_TEST(fold_relational_coordinates_retains_integrality);
  DO_TEST(fold_rejects_out_of_range_target);
  DO_TEST(fold_rejects_out_of_range_highest_source);
  DO_TEST(fold_rejects_source_beyond_single_coordinate_grid);
  DO_TEST(fold_anchor_difference_and_periods);
  DO_TEST(fold_correlated_fractional_offsets);
END_MAIN
