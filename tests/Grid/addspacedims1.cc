/* Test Grid::add_space_dimensions_and_embed().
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

// From congruences, adding to both congruences and generators.
static bool
embed_dimensions_with_both_representations_current() {
  Variable A(0);
  Variable C(2);
  Variable E(4);

  Congruence_System cgs;
  cgs.insert((A + 0*C %= 0) / 2);

  Grid gr(cgs);

  print_congruences(gr, "*** gr ***");

  gr.add_space_dimensions_and_embed(2);

  Congruence_System known_cgs;
  known_cgs.insert((A + 0*E %= 0) / 2);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr ***");

  return ok;
}

// An empty grid.
static bool
embedding_dimensions_preserves_empty_grid() {
  Grid gr(2, EMPTY);

  print_congruences(gr, "*** gr ***");

  gr.add_space_dimensions_and_embed(3);

  Grid known_gr(5, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_embed(3) ***");

  return ok;
}

// A universe grid.
static bool
embedding_dimensions_preserves_universe() {
  Grid gr(1);

  print_congruences(gr, "*** gr ***");

  gr.add_space_dimensions_and_embed(4);

  Grid known_gr(5);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_embed(4) ***");

  return ok;
}

// From generators.
static bool
embed_dimensions_from_point_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable E(4);

  Grid_Generator_System gs;
  gs.insert(grid_point(A));
  gs.insert(grid_point(A + C));

  Grid gr(gs);

  print_generators(gr, "*** gr ***");

  gr.add_space_dimensions_and_embed(2);

  Congruence_System known_cgs;
  known_cgs.insert((A == 1) / 0);
  known_cgs.insert((C + 0*E %= 0) / 1);
  known_cgs.insert((B == 0) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_embed(2) ***");

  return ok;
}

// From congruences, where dimensions are only added to the grid's
// congruence system.
static bool
embed_dimensions_with_only_congruences_current() {
  Variable A(0);
  Variable C(2);
  Variable E(4);

  Congruence_System cgs;
  cgs.insert((A + 0*C %= 0) / 2);

  Grid gr(cgs);

  print_congruences(gr, "*** gr ***");

  // Add space dimensions directly after creating the grid, to ensure
  // that only the congruences are up to date.

  gr.add_space_dimensions_and_embed(2);

  Congruence_System known_cgs;
  known_cgs.insert((A + 0*E %= 0) / 2);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_embed(2) ***");

  return ok;
}

// Space dimension exception.
static bool
embedding_dimensions_rejects_capacity_overflow() {
  Grid gr(10);

  try {
    gr.add_space_dimensions_and_embed(Grid::max_space_dimension());
  }
  catch (const std::length_error& e) {
    nout << "max_space_dimension_exceeded: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Zero dimension universe grid.
static bool
embed_zero_dimensional_universe_as_universe() {
  Grid gr(0);

  print_congruences(gr, "*** gr ***");

  gr.add_space_dimensions_and_embed(13);

  Grid known_gr(13);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_embed(13) ***");

  return ok;
}

// Add to a grid which has minimized congruences.
static bool
embed_dimensions_with_minimized_congruences() {
  Variable A(0);

  Grid gr(2);
  gr.add_congruence(A %= 0);

  gr.minimized_congruences();

  print_congruences(gr, "*** gr ***");

  gr.add_space_dimensions_and_embed(2);

  Grid known_gr(4);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_embed(2) ***");

  return ok;
}

// Add to a grid which has out of date congruences and minimized
// generators.
static bool
embed_dimensions_with_minimized_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(B));
  gr.add_grid_generator(grid_line(A));

  gr.minimized_grid_generators();

  print_generators(gr, "*** gr ***");

  gr.add_space_dimensions_and_embed(2);

  Grid known_gr(4);
  known_gr.add_congruence(B %= 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_embed(2) ***");

  return ok;
}

// From congruences.
static bool
project_new_dimensions_to_zero_from_congruences() {
  Variable A(0);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Congruence_System cgs;
  cgs.insert((A + 0*C %= 0) / 2);

  Grid gr(cgs);

  print_congruences(gr, "*** gr ***");

  gr.add_space_dimensions_and_project(2);

  Congruence_System known_cgs;
  known_cgs.insert((E %= 0) / 0);
  known_cgs.insert((D %= 0) / 0);
  known_cgs.insert((A %= 0) / 2);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_project(2) ***");

  return ok;
}

// Empty grid.
static bool
projecting_new_dimensions_preserves_empty_grid() {
  Grid gr(2, EMPTY);

  print_generators(gr, "*** gr ***");

  gr.add_space_dimensions_and_project(3);

  Grid known_gr(5, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_project(3) ***");

  return ok;
}

// Universe grid, compared to congruences.
static bool
projected_universe_has_zero_new_coordinate_congruences() {
  Grid gr(1);

  print_congruences(gr, "*** gr ***");

  gr.add_space_dimensions_and_project(4);

  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Congruence_System known_cgs;
  known_cgs.insert((B %= 0) / 0);
  known_cgs.insert((C %= 0) / 0);
  known_cgs.insert((D %= 0) / 0);
  known_cgs.insert((E %= 0) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_project(4) ***");

  return ok;
}

// Universe grid, compared to generators.
static bool
projected_universe_retains_original_generator_line() {
  Grid gr(1);

  print_generators(gr, "*** gr ***");

  gr.add_space_dimensions_and_project(3);

  Variable A(0);
  Variable D(3);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point());
  known_gs.insert(grid_line(A + 0*D));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr ***");

  return ok;
}

// From generators.
static bool
project_new_dimensions_to_zero_from_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Grid_Generator_System gs;
  gs.insert(grid_point(A));
  gs.insert(grid_point(A + B + C));

  Grid gr(gs);

  print_generators(gr, "*** gr ***");

  gr.add_space_dimensions_and_project(2);

  Congruence_System known_cgs;
  known_cgs.insert(A == 1);
  known_cgs.insert(B - C == 0);
  known_cgs.insert(B %= 0);
  known_cgs.insert(D == 0);
  known_cgs.insert(E == 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_project(2) ***");

  return ok;
}

// From generators, where dimensions are only added to the grid's
// generator system.
static bool
project_dimensions_with_only_generators_current() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Grid_Generator_System gs;
  gs.insert(grid_point(A));
  gs.insert(grid_point(A + B + C));

  Grid gr(gs);

  print_generators(gr, "*** gr ***");

  // Add space dimensions directly after creating the grid, to ensure
  // that only the generators are up to date.

  gr.add_space_dimensions_and_project(2);

  Congruence_System known_cgs;
  known_cgs.insert((A == 1) / 0);
  known_cgs.insert((B - C %= 0) / 0);
  known_cgs.insert((B %= 0) / 1);
  known_cgs.insert((D %= 0) / 0);
  known_cgs.insert((E %= 0) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_project(2) ***");

  return ok;
}

// Space dimension exception.
static bool
projecting_new_dimensions_rejects_capacity_overflow() {
  Grid gr(10);

  try {
    gr.add_space_dimensions_and_project(Grid::max_space_dimension());
  }
  catch (const std::length_error& e) {
    nout << "max_space_dimension_exceeded: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Zero dimension universe grid.
static bool
project_zero_dimensional_universe_to_origin() {
  Grid gr(0);

  print_congruences(gr, "*** gr ***");

  gr.add_space_dimensions_and_project(13);

  Grid known_gr(13);
  // Project adds zero coordinates even from R^0, whose sole point is ().
  for (dimension_type dim = 0; dim < 13; ++dim) {
    known_gr.add_congruence((Variable(dim) %= 0) / 0);
  }

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_project(13) ***");

  return ok;
}

// Add to a grid which has minimized congruences.
static bool
project_dimensions_with_minimized_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);

  gr.minimized_congruences();

  print_congruences(gr, "*** gr ***");

  gr.add_space_dimensions_and_project(2);

  Grid known_gr(4, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(parameter(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_project(2) ***");

  return ok;
}

// Add to a grid which has out of date congruences and minimized
// generators.
static bool
project_dimensions_with_minimized_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_line(A));

  gr.minimized_grid_generators();

  print_generators(gr, "*** gr ***");

  gr.add_space_dimensions_and_project(2);

  Grid known_gr(4);
  known_gr.add_constraint(B == 0);
  known_gr.add_constraint(C == 0);
  known_gr.add_constraint(D == 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_space_dimensions_and_project(2) ***");

  return ok;
}

// Existential removal gives R^0; embedding and zero extension then differ.
static bool
zero_dimension_project_embed_empty_history() {
  const Variable A(0), B(1);
  Grid source(2);
  source.add_congruence((2*A %= 1) / 0);
  source.add_congruence((3*B %= -2) / 0);
  const Grid saved(source);
  source.remove_higher_space_dimensions(0);
  const Grid zero_universe(0);
  bool ok = source == zero_universe && source.OK();
  source.add_space_dimensions_and_project(0);
  source.add_space_dimensions_and_embed(0);
  ok &= source == zero_universe;

  Grid projected(source), embedded(source);
  projected.add_space_dimensions_and_project(2);
  embedded.add_space_dimensions_and_embed(2);
  Grid origin(2);
  origin.add_congruence((A %= 0) / 0);
  origin.add_congruence((B %= 0) / 0);
  const Grid universe(2);
  Grid nonzero(2, EMPTY);
  nonzero.add_grid_generator(grid_point(A - 2*B));
  ok &= projected == origin && embedded == universe;
  ok &= !projected.contains(nonzero) && embedded.contains(nonzero);

  Grid empty_project(0, EMPTY), empty_embed(0, EMPTY);
  empty_project.add_space_dimensions_and_project(0);
  empty_embed.add_space_dimensions_and_embed(0);
  const Grid zero_empty(0, EMPTY);
  ok &= empty_project == zero_empty && empty_embed == zero_empty;
  empty_project.add_space_dimensions_and_project(2);
  empty_embed.add_space_dimensions_and_embed(2);
  const Grid empty(2, EMPTY);
  ok &= empty_project == empty && empty_embed == empty;

  // The independent point is (1/2,-2/3), not a reconstructed output.
  Grid original(2, EMPTY);
  original.add_grid_generator(grid_point(3*A - 4*B, 6));
  print_congruences(projected, "*** zero-dimensional project history ***");
  print_congruences(embedded, "*** zero-dimensional embed history ***");
  return ok && saved == original && saved.OK()
    && projected.OK() && embedded.OK()
    && empty_project.OK() && empty_embed.OK();
}

// Zero extension composes, and both histories must equal the literal origin.
static bool
zero_dimension_project_composition_literal_origin() {
  const Variable A(0), B(1);
  Grid direct(0), staged(0);
  direct.add_space_dimensions_and_project(2);
  staged.add_space_dimensions_and_project(1);
  Grid one_origin(1);
  one_origin.add_congruence((A %= 0) / 0);
  const bool first_stage = staged == one_origin && staged.OK();
  staged.add_space_dimensions_and_project(1);

  Grid origin(2);
  origin.add_congruence((A %= 0) / 0);
  origin.add_congruence((B %= 0) / 0);
  print_congruences(direct, "*** direct zero extension by two ***");
  print_congruences(staged, "*** successive zero extensions by one ***");
  return first_stage && direct == origin && staged == origin
    && direct == staged && direct.OK() && staged.OK();
}

BEGIN_MAIN
  DO_TEST(embed_dimensions_with_both_representations_current);
  DO_TEST(embedding_dimensions_preserves_empty_grid);
  DO_TEST(embedding_dimensions_preserves_universe);
  DO_TEST(embed_dimensions_from_point_generators);
  DO_TEST(embed_dimensions_with_only_congruences_current);
  DO_TEST(embedding_dimensions_rejects_capacity_overflow);
  DO_TEST(embed_zero_dimensional_universe_as_universe);
  DO_TEST(embed_dimensions_with_minimized_congruences);
  DO_TEST(embed_dimensions_with_minimized_generators);
  DO_TEST(project_new_dimensions_to_zero_from_congruences);
  DO_TEST(projecting_new_dimensions_preserves_empty_grid);
  DO_TEST(projected_universe_has_zero_new_coordinate_congruences);
  DO_TEST(projected_universe_retains_original_generator_line);
  DO_TEST(project_new_dimensions_to_zero_from_generators);
  DO_TEST(project_dimensions_with_only_generators_current);
  DO_TEST(projecting_new_dimensions_rejects_capacity_overflow);
  DO_TEST(project_zero_dimensional_universe_to_origin);
  DO_TEST(project_dimensions_with_minimized_congruences);
  DO_TEST(project_dimensions_with_minimized_generators);
  DO_TEST(zero_dimension_project_embed_empty_history);
  DO_TEST(zero_dimension_project_composition_literal_origin);
END_MAIN
