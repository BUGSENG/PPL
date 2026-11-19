/* Test Grid::add_space_dimensions_and_embed().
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
#include <vector>

// From congruences, adding to both congruences and generators.
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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
/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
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


namespace {

/* @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296 */
struct Dimension_Row {
  /*!
    @verifies PPL-SPEC-001295
    @verifies PPL-SPEC-001296
  */
  enum Kind { POINT, PARAMETER, LINE } kind;
  int x;
  int y;
  int divisor;
};

/* @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296 */
struct Dimension_Formula {
  unsigned target;
  int target_coefficient;
  int other_coefficient;
  int constant;
  int denominator;
};

/*!
  @verifies PPL-SPEC-001295
  @verifies PPL-SPEC-001296
*/
std::vector<Dimension_Row>
dimension_model_rows(unsigned model) {
  if (model == 0) {
    return {{Dimension_Row::POINT, 1, 2, 6},
            {Dimension_Row::PARAMETER, 2, 0, 6},
            {Dimension_Row::PARAMETER, 0, 3, 6}};
  }
  if (model == 1) {
    return {{Dimension_Row::POINT, -1, 3, 6},
            {Dimension_Row::PARAMETER, 2, -2, 6},
            {Dimension_Row::LINE, 1, 1, 1}};
  }
  return {{Dimension_Row::POINT, 1, -2, 6}};
}

/*!
  @verifies PPL-SPEC-001295
  @verifies PPL-SPEC-001296
*/
Grid_Generator_System
dimension_literal_rows(const std::vector<Dimension_Row>& rows,
                       const Dimension_Formula* formula,
                       Representation representation,
                       unsigned extension) {
  const Variable A(0), B(1), C(2), D(3);
  Grid_Generator_System result;
  for (const Dimension_Row& row : rows) {
    int x = row.x;
    int y = row.y;
    int divisor = row.divisor;
    if (formula != nullptr) {
      const int old_target = formula->target == 0 ? x : y;
      const int old_other = formula->target == 0 ? y : x;
      int target = formula->target_coefficient*old_target
        + formula->other_coefficient*old_other;
      if (row.kind == Dimension_Row::POINT) {
        target += formula->constant*divisor;
      }
      int other = formula->denominator*old_other;
      divisor *= formula->denominator;
      if (divisor < 0) {
        divisor = -divisor;
        target = -target;
        other = -other;
      }
      x = formula->target == 0 ? target : other;
      y = formula->target == 0 ? other : target;
    }
    Linear_Expression expression(x*A + y*B);
    expression.set_space_dimension(extension == 3 ? 2 : 4);
    expression.set_representation(representation);
    if (row.kind == Dimension_Row::POINT) {
      result.insert(grid_point(expression, divisor));
    }
    else if (row.kind == Dimension_Row::PARAMETER) {
      result.insert(parameter(expression, divisor));
    }
    else {
      // Multiplication of a real line direction by its nonzero common
      // denominator changes its presentation, not the represented line.
      result.insert(grid_line(expression));
    }
  }
  if (extension == 0 || extension == 2) {
    result.insert(grid_line(C));
  }
  if (extension == 0) {
    result.insert(grid_line(D));
  }
  return result;
}

// The oracle applies the literal rational map to each row numerator. A point
// contributes the affine constant, a parameter or real line does not. New
// embedded coordinates are independent real lines; projected ones stay zero.
/*!
  @verifies PPL-SPEC-001295
  @verifies PPL-SPEC-001296
*/
bool
grid_dimension_history(unsigned model, unsigned extension, bool preimage) {
  const Variable A(0), B(1);
  const Dimension_Formula formulas[] = {
    {0, 2, 1, 1, 2},
    {1, -3, 1, -2, -2},
    {0, 1, 2, -1, 3}
  };
  const std::vector<Dimension_Row> rows = dimension_model_rows(model);
  for (const Dimension_Formula& formula : formulas) {
    Dimension_Formula expected_formula = formula;
    if (preimage) {
      // Inverting d*v' = a*v+b*w+e gives a*v = d*v'-b*w-e.
      expected_formula.target_coefficient = formula.denominator;
      expected_formula.other_coefficient = -formula.other_coefficient;
      expected_formula.constant = -formula.constant;
      expected_formula.denominator = formula.target_coefficient;
    }
    for (Representation representation : {DENSE, SPARSE}) {
      for (unsigned history = 0; history != 4; ++history) {
        const Grid_Generator_System seed
          = dimension_literal_rows(rows, nullptr, representation, 3);
        const Grid_Generator_System saved_seed(seed);
        Grid actual(seed);
        actual.minimized_grid_generators();
        actual.minimized_congruences();
        const Variable target(formula.target);
        const Variable other(1 - formula.target);
        const Linear_Expression expression
          = formula.target_coefficient*target
          + formula.other_coefficient*other + formula.constant;
        if (preimage) {
          actual.affine_preimage(target, expression, formula.denominator);
        }
        else {
          actual.affine_image(target, expression, formula.denominator);
        }
        // Invertible affine updates retain both representations but clear
        // both minimized flags. These public queries establish F/F, F/T,
        // T/F and T/T histories before any equality query can normalize them.
        if (history == 1 || history == 3) {
          actual.minimized_grid_generators();
        }
        if (history == 2 || history == 3) {
          actual.minimized_congruences();
        }
        if (extension == 0) {
          actual.add_space_dimensions_and_embed(2);
        }
        else if (extension == 1) {
          actual.add_space_dimensions_and_project(2);
        }
        else {
          actual.add_space_dimensions_and_embed(1);
          actual.add_space_dimensions_and_project(1);
        }
        const Grid expected(dimension_literal_rows(rows, &expected_formula,
                                                    representation, extension));
        if (!actual.OK() || actual.space_dimension() != 4
            || actual != expected || !seed.is_equal_to(saved_seed)) {
          nout << "dimension history: model=" << model
               << " extension=" << extension << " history=" << history
               << " preimage=" << preimage << '\n';
          return false;
        }
        actual.remove_higher_space_dimensions(2);
        const Grid recovered(dimension_literal_rows(rows, &expected_formula,
                                                     representation, 3));
        if (!actual.OK() || actual != recovered) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
bool
rational_lattice_embedding_commutes_with_invertible_shears() {
  return grid_dimension_history(0, 0, false);
}

/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
bool
rational_lattice_projection_appends_only_zero_coordinates() {
  return grid_dimension_history(0, 1, false);
}

/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
bool
coupled_line_embedding_keeps_discrete_transverse_steps() {
  return grid_dimension_history(1, 0, false);
}

/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
bool
coupled_line_projection_preserves_its_zero_extension() {
  return grid_dimension_history(1, 1, false);
}

/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
bool
rational_point_embedding_adds_only_free_line_directions() {
  return grid_dimension_history(2, 0, false);
}

/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
bool
rational_point_projection_remains_one_exact_point() {
  return grid_dimension_history(2, 1, false);
}

/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
bool
successive_free_and_zero_extensions_keep_their_axis_roles() {
  return grid_dimension_history(0, 2, false)
    && grid_dimension_history(1, 2, false)
    && grid_dimension_history(2, 2, false);
}

/*! addspacedims1 behavior checks.
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 */
bool
inverse_rational_shears_preserve_each_dimension_extension() {
  for (unsigned model = 0; model != 3; ++model) {
    for (unsigned extension = 0; extension != 3; ++extension) {
      if (!grid_dimension_history(model, extension, true)) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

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
  DO_TEST(rational_lattice_embedding_commutes_with_invertible_shears);
  DO_TEST(rational_lattice_projection_appends_only_zero_coordinates);
  DO_TEST(coupled_line_embedding_keeps_discrete_transverse_steps);
  DO_TEST(coupled_line_projection_preserves_its_zero_extension);
  DO_TEST(rational_point_embedding_adds_only_free_line_directions);
  DO_TEST(rational_point_projection_remains_one_exact_point);
  DO_TEST(successive_free_and_zero_extensions_keep_their_axis_roles);
  DO_TEST(inverse_rational_shears_preserve_each_dimension_extension);
END_MAIN
