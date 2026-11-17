/* Test Grid::remove_higher_space_dimensions().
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

// From congruences.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_eliminates_coupled_congruence_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + 2*C %= 0) / 3);

  Grid gr(cgs);
  print_congruences(gr, "*** gr ***");

  gr.remove_higher_space_dimensions(2);

  Grid_Generator_System known_ggs;
  known_ggs.insert(grid_point(0*B));
  known_ggs.insert(grid_line(A));
  known_ggs.insert(grid_line(B));

  Grid known_gr(known_ggs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_higher_space_dimensions(2) ***");

  return ok;
}

// Empty grid.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_preserves_empty_grid() {
  Grid gr(2, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.remove_higher_space_dimensions(1);

  Grid known_gr(1, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_higher_space_dimensions(1) ***");

  return ok;
}

// Universe grid.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_preserves_universe() {
  Grid gr(7);
  print_generators(gr, "*** gr ***");

  gr.remove_higher_space_dimensions(3);

  Grid known_gr(3);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_higher_space_dimensions(3) ***");

  return ok;
}

// From generators.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_of_generator_lattice() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System ggs;
  ggs.insert(grid_point(0*A));
  ggs.insert(grid_point(2*A));
  ggs.insert(grid_point(3*B));

  Grid gr(ggs);
  print_generators(gr, "*** gr ***");

  gr.remove_higher_space_dimensions(1);

  Congruence_System known_cgs;
  known_cgs.insert((A %= 0) / 2);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_higher_space_dimensions(1) ***");

  return ok;
}

// Resulting grid the same.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
removing_no_higher_dimensions_is_identity() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(B));
  gr.add_grid_generator(grid_line(C));
  print_generators(gr, "*** gr ***");

  Grid known_gr = gr;

  gr.remove_higher_space_dimensions(gr.space_dimension());

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_higher_space_dimensions() ***");

  return ok;
}

// Zero dimension universe resulting grid.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
removing_all_higher_dimensions_yields_zero_dimensional_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(B));
  gr.add_grid_generator(grid_line(C));
  print_generators(gr, "*** gr ***");

  gr.remove_higher_space_dimensions(0);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_higher_space_dimensions(0) ***");

  return ok;
}

// Space dimension exception.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_rejects_requested_dimension_growth() {
  Grid gr(1, EMPTY);
  print_generators(gr, "*** gr ***");

  try {
    gr.remove_higher_space_dimensions(6);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// From congruences.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_preserves_remaining_integral_parameter() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_constraint(B - C == 0);
  gr.add_congruence(B %= 0);
  gr.add_constraint(A == 4);
  print_congruences(gr, "*** gr ***");

  gr.remove_higher_space_dimensions(2);

  Grid_Generator_System known_ggs;
  known_ggs.insert(grid_point(4*A));
  known_ggs.insert(parameter(B));

  Grid known_gr(known_ggs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_higher_space_dimensions(2) ***");

  return ok;
}

// From congruences.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_removes_last_parameter_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_constraint(B - C == 0);
  gr.add_congruence(B %= 0);
  gr.add_constraint(A == 4);
  print_congruences(gr, "*** gr ***");

  gr.remove_higher_space_dimensions(1);

  Grid_Generator_System known_ggs;
  known_ggs.insert(grid_point(4*A));

  Grid known_gr(known_ggs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_higher_space_dimensions(2) ***");

  return ok;
}

// Where the redundant row with the lowest dim_kinds entry is a
// congruence or equality.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_counts_redundant_lowest_pivot_row() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 0) / 2);
  gr.add_congruence((A - C %= 0) / 2);
  print_congruences(gr, "*** gr ***");

  gr.remove_higher_space_dimensions(2);

  Grid known_gr(2);
  known_gr.add_congruence((A %= 0) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.remove_higher_space_dimensions(2) ***");

  return ok;
}


// Fixed rational suffix coordinates introduce no independent generator rows.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
minimized_fractional_singleton_suffix() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Grid_Generator_System ggs;
  ggs.insert(grid_point(15*A - 10*B + 6*C - 5*D, 30));
  Grid actual(ggs);
  const Grid saved(actual);
  (void) actual.minimized_grid_generators();
  actual.remove_higher_space_dimensions(2);

  Grid expected(2);
  expected.add_congruence((2*A %= 1) / 0);
  expected.add_congruence((3*B %= -1) / 0);
  Grid original(4);
  original.add_congruence((2*A %= 1) / 0);
  original.add_congruence((3*B %= -1) / 0);
  original.add_congruence((5*C %= 1) / 0);
  original.add_congruence((6*D %= -1) / 0);
  bool ok = actual == expected && actual.space_dimension() == 2;
  ok &= actual.OK() && saved == original && saved.OK();
  print_congruences(actual, "*** fixed rational suffix projection ***");
  return ok;
}

// A dependent suffix and a fixed suffix leave the retained period unchanged.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
minimized_dependent_suffix() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Grid_Generator_System ggs;
  ggs.insert(grid_point(15*A - 10*B + 42*C + 20*D, 30));
  ggs.insert(parameter(2*A + 4*D));
  Grid actual(ggs);
  const Grid saved(actual);
  (void) actual.minimized_grid_generators();
  actual.remove_higher_space_dimensions(2);

  Grid expected(2);
  expected.add_congruence((2*A %= 1) / 4);
  expected.add_congruence((3*B %= -1) / 0);
  Grid original(4);
  original.add_congruence((2*A %= 1) / 4);
  original.add_congruence((3*B %= -1) / 0);
  original.add_congruence((5*C %= 7) / 0);
  original.add_congruence((D - 2*A - B %= 0) / 0);
  bool ok = actual == expected && actual.space_dimension() == 2;
  ok &= actual.OK() && saved == original && saved.OK();
  print_congruences(actual, "*** dependent rational suffix projection ***");
  return ok;
}

// Independent removed directions disappear; newly projected coordinates are
// zero rather than the original fractional period or free line.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
independent_suffix_directions_then_zero_extension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Grid_Generator_System ggs;
  ggs.insert(grid_point(15*A + 10*B + 6*C, 30));
  ggs.insert(parameter(2*A + B, 3));
  ggs.insert(parameter(4*C, 5));
  ggs.insert(grid_line(D));
  Grid actual(ggs);
  const Grid saved(actual);
  (void) actual.minimized_grid_generators();
  actual.remove_higher_space_dimensions(2);

  Grid projected(2);
  projected.add_congruence((6*A - 12*B %= -1) / 0);
  projected.add_congruence((3*B %= 0) / 1);
  bool ok = actual == projected && actual.space_dimension() == 2;
  ok &= actual.OK();
  actual.add_space_dimensions_and_project(2);
  Grid expected(4);
  expected.add_congruence((6*A - 12*B %= -1) / 0);
  expected.add_congruence((3*B %= 0) / 1);
  expected.add_congruence((C %= 0) / 0);
  expected.add_congruence((D %= 0) / 0);
  Grid original(4);
  original.add_congruence((6*A - 12*B %= -1) / 0);
  original.add_congruence((3*B %= 0) / 1);
  original.add_congruence((5*C %= 1) / 4);
  ok &= actual == expected && actual.space_dimension() == 4 && actual.OK();
  ok &= saved == original && saved.OK();
  print_congruences(actual, "*** projected then zero-extended lattice ***");
  return ok;
}

// Removing every coordinate is existential projection; subsequent embedding
// adds free coordinates whereas project adds zero coordinates.
/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
zero_dimension_projection_and_embedding_history() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Congruence_System cgs;
  cgs.insert(3*A - 6*B == 1);
  cgs.insert((2*B %= 1) / 4);
  cgs.insert(5*C == -2);
  Grid actual(cgs);
  const Grid saved(actual);
  actual.remove_higher_space_dimensions(0);
  Grid zero_universe(0);
  bool ok = actual == zero_universe && actual.space_dimension() == 0;
  ok &= actual.OK();

  Grid embedded(actual);
  Grid projected(actual);
  embedded.add_space_dimensions_and_embed(2);
  projected.add_space_dimensions_and_project(2);
  Grid expected_embed(2);
  Grid expected_project(2);
  expected_project.add_congruence((A %= 0) / 0);
  expected_project.add_congruence((B %= 0) / 0);
  Grid original(3);
  original.add_congruence((3*A - 6*B %= 1) / 0);
  original.add_congruence((2*B %= 1) / 4);
  original.add_congruence((5*C %= -2) / 0);
  ok &= embedded == expected_embed && projected == expected_project;
  ok &= embedded.OK() && projected.OK() && saved == original && saved.OK();
  print_congruences(embedded, "*** embedded zero-dimensional universe ***");
  print_congruences(projected, "*** projected zero-dimensional universe ***");
  return ok;
}

/*! removespacedims2 behavior checks.
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 */
bool
latent_inconsistent_phase_dimension_history() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Congruence_System cgs;
  cgs.insert((2*A %= 1) / 4);
  cgs.insert((2*A %= 3) / 4);
  cgs.insert(3*B - 3*A == 1);
  cgs.insert(5*C == 1);
  Grid bounds_query(cgs);
  Grid sparse_projection(cgs);
  Grid suffix_projection(cgs);

  bool ok = bounds_query.bounds_from_above(B);
  ok &= bounds_query.bounds_from_below(B) && bounds_query.is_empty();
  Variables_Set removed;
  removed.insert(A);
  removed.insert(C);
  sparse_projection.remove_space_dimensions(removed);
  suffix_projection.remove_higher_space_dimensions(2);
  ok &= sparse_projection.is_empty()
    && sparse_projection.space_dimension() == 1;
  ok &= suffix_projection.is_empty()
    && suffix_projection.space_dimension() == 2;
  ok &= bounds_query.OK() && sparse_projection.OK()
    && suffix_projection.OK();

  suffix_projection.add_grid_generator(grid_point(A + B, 3));
  Grid expected(2);
  expected.add_congruence((3*A %= 1) / 0);
  expected.add_congruence((3*B %= 1) / 0);
  ok &= suffix_projection == expected && suffix_projection.OK();
  print_congruences(suffix_projection, "*** reused inconsistent-phase grid ***");
  return ok;
}

// Independent prefix descriptions, without using either projection algorithm.
/*!
  @verifies PPL-SPEC-001299
*/
Grid
prefix_grid(dimension_type dimension, unsigned pattern, Representation rep) {
  Congruence_System cs(rep);
  cs.set_space_dimension(dimension);
  for (dimension_type i = 0; i < dimension; ++i) {
    const Variable v(i);
    if (pattern == 1 && i % 2 == 0) {
      cs.insert(2*v == static_cast<int>(i % 3));
    }
    else if (pattern == 2) {
      cs.insert((v %= static_cast<int>(i % 2)) / 2);
    }
    else if (pattern == 3) {
      if (i == 0) {
        cs.insert((v %= 0) / 2);
      }
      else {
        cs.insert(((v - Variable(0)) %= static_cast<int>(i % 2)) / 2);
      }
    }
  }
  return Grid(cs);
}

/*! Exact prefix projections preserve compatible minimal representations.
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_preserves_minimal_cache_histories() {
  for (dimension_type dimension : {2U, 4U, 8U, 16U}) {
    for (Representation rep : {DENSE, SPARSE}) {
      for (unsigned pattern = 0; pattern < 4; ++pattern) {
        for (unsigned history = 0; history < 3; ++history) {
          Grid entry = prefix_grid(dimension, pattern, rep);
          if (history == 0) {
            (void) entry.minimized_congruences();
            (void) entry.minimized_grid_generators();
          }
          else if (history == 1) {
            Grid generators(entry.minimized_grid_generators());
            entry.m_swap(generators);
            (void) entry.minimized_grid_generators();
          }
          else {
            Grid congruences(entry.minimized_congruences());
            entry.m_swap(congruences);
            (void) entry.minimized_congruences();
          }
          for (dimension_type keep : {dimension_type(1), dimension / 2,
                                      dimension - 1}) {
            Grid actual(entry);
            actual.remove_higher_space_dimensions(keep);
            // Inspect the cache before queries can reconstruct it.
            std::ostringstream state;
            actual.ascii_dump(state);
            if (history != 1 && state.str().find("+CM") == std::string::npos) {
              return false;
            }
            const Grid expected = prefix_grid(keep, pattern, rep);
            if (actual.space_dimension() != keep || !actual.OK(true)
                || Grid(actual.minimized_congruences()) != expected
                || Grid(actual.minimized_grid_generators()) != expected
                || !entry.OK(true)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! Prefix projection also accepts current, nonminimal generator systems.
 * @verifies PPL-SPEC-001299
 */
bool
suffix_projection_handles_nonminimal_box_generators() {
  for (dimension_type dimension : {4U, 8U, 16U}) {
    Rational_Box box(dimension);
    for (dimension_type i = 0; i < dimension; i += 2) {
      box.add_constraint(2*Variable(i) == 1);
    }
    for (bool minimize_congruences : {false, true}) {
      Grid actual(box);
      if (minimize_congruences) {
        (void) actual.minimized_congruences();
      }
      std::ostringstream before;
      actual.ascii_dump(before);
      if (before.str().find("-GM") == std::string::npos) {
        return false;
      }
      actual.remove_higher_space_dimensions(dimension - 1);
      Grid expected(dimension - 1);
      for (dimension_type i = 0; i < dimension - 1; i += 2) {
        expected.add_constraint(2*Variable(i) == 1);
      }
      if (!actual.OK(true)
          || Grid(actual.minimized_congruences()) != expected
          || Grid(actual.minimized_grid_generators()) != expected) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(suffix_projection_preserves_minimal_cache_histories);
  DO_TEST(suffix_projection_handles_nonminimal_box_generators);
  DO_TEST(suffix_projection_eliminates_coupled_congruence_coordinate);
  DO_TEST(suffix_projection_preserves_empty_grid);
  DO_TEST(suffix_projection_preserves_universe);
  DO_TEST(suffix_projection_of_generator_lattice);
  DO_TEST(removing_no_higher_dimensions_is_identity);
  DO_TEST(removing_all_higher_dimensions_yields_zero_dimensional_universe);
  DO_TEST(suffix_projection_rejects_requested_dimension_growth);
  DO_TEST(suffix_projection_preserves_remaining_integral_parameter);
  DO_TEST(suffix_projection_removes_last_parameter_coordinate);
  DO_TEST(suffix_projection_counts_redundant_lowest_pivot_row);
  DO_TEST(minimized_fractional_singleton_suffix);
  DO_TEST(minimized_dependent_suffix);
  DO_TEST(independent_suffix_directions_then_zero_extension);
  DO_TEST(zero_dimension_projection_and_embedding_history);
  DO_TEST(latent_inconsistent_phase_dimension_history);
END_MAIN
