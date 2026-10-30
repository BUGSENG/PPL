/* Boundary and cache-state checks for Grid operations.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

/*! Zero-dimensional contradictions and empty receivers.
 * @verifies PPL-SPEC-001276
 * @verifies PPL-SPEC-001279
 * @verifies PPL-SPEC-001280
 */
bool
trivial_refinement_and_minimized_extraction() {
  Congruence_System contradiction;
  contradiction.insert((Linear_Expression(0) %= 1) / 0);
  Grid zero;
  zero.add_recycled_congruences(contradiction);
  if (!zero.is_empty()) {
    return false;
  }
  Grid empty(2, EMPTY);
  empty.refine_with_constraint(Variable(0) >= 0);
  if (!empty.is_empty()) {
    return false;
  }
  Congruence_System rows;
  rows.insert((Variable(0) %= 1) / 2);
  Grid g(rows);
  g.minimized_congruences();
  return Grid(g.constraints()).is_universe();
}

/*! Neutral origins and the zero-dimensional Cartesian identity.
 * @verifies PPL-SPEC-001297
 * @verifies PPL-SPEC-001303
 */
bool
origin_evolution_and_zero_dimensional_product() {
  const Variable x(0), y(1);
  Grid source(2);
  source.add_congruence((2 * x + y %= 1) / 3);
  Grid_Generator_System origin(grid_point(0 * y));
  Grid evolved(source);
  evolved.time_elapse_assign(Grid(origin));
  if (evolved != source) {
    return false;
  }
  Grid product;
  product.concatenate_assign(source);
  if (product != source) {
    return false;
  }
  product.concatenate_assign(Grid());
  return product == source;
}

/*! Projection discards disappearing parameter and line directions.
 * @verifies PPL-SPEC-001300
 */
bool
projection_discards_directions_and_permutation_can_be_identity() {
  const Variable x(0), y(1);
  Partial_Function select_y;
  select_y.insert(1, 0);
  for (bool line : {false, true}) {
    Grid_Generator_System rows;
    // Keep a non-point before the supporting point in the current view.
    rows.insert(line ? grid_line(x) : parameter(2 * x));
    rows.insert(grid_point(0 * y));
    Grid g(rows);
    g.map_space_dimensions(select_y);
    Grid expected(1);
    expected.add_constraint(x == 0);
    if (g != expected) {
      return false;
    }
  }
  Partial_Function identity;
  identity.insert(0, 0);
  identity.insert(1, 1);
  Grid g(2);
  g.add_congruence((x + y %= 1) / 3);
  const Grid before(g);
  g.map_space_dimensions(identity);
  Partial_Function swap;
  swap.insert(0, 1);
  swap.insert(1, 0);
  g.map_space_dimensions(swap);
  Grid zero;
  zero.map_space_dimensions(Partial_Function());
  return g == before && zero == Grid();
}

/*! NNC closure points can be the first generator in an affine hull.
 * @verifies PPL-SPEC-001315
 */
bool
nnc_conversion_from_generators() {
  const Variable x(0), y(1);
  Generator_System rows;
  rows.insert(closure_point(0 * y));
  rows.insert(point(x + y));
  rows.insert(ray(x));
  NNC_Polyhedron source(rows);
  Grid result(source);
  if (!result.is_universe() || !source.contains(NNC_Polyhedron(rows))) {
    return false;
  }
  for (bool line : {false, true}) {
    Generator_System directions_first;
    directions_first.insert(line ? Parma_Polyhedra_Library::line(x) : ray(x));
    directions_first.insert(point(x + y));
    C_Polyhedron input(directions_first);
    Grid hull(input), expected(2);
    expected.add_constraint(y == 1);
    if (hull != expected) {
      return false;
    }
  }
  return true;
}

/*! Certificate ranks agree after reloading, with either nonminimal
 * descriptions or a separately minimized generator description.
 * @verifies PPL-SPEC-001311
 */
bool
certificate_uses_reloaded_descriptions() {
  Grid source(2);
  source.add_congruence((Variable(0) %= 1) / 3);
  source.minimized_grid_generators();
  source.minimized_congruences();
  std::ostringstream dump;
  source.ascii_dump(dump);
  for (bool minimized_generators : {false, true}) {
    std::istringstream input(dump.str());
    Grid restored;
    if (!restored.ascii_load(input)) {
      return false;
    }
    if (minimized_generators) {
      restored.minimized_grid_generators();
    }
    const Grid_Certificate expected(source), actual(restored);
    if (actual.compare(expected) != 0 || restored != source) {
      return false;
    }
  }
  return true;
}

/*! Equality extraction ignores valid reloadable tautological rows.
 * @verifies PPL-SPEC-000120
 */
bool
extraction_ignores_reloadable_tautological_equalities() {
  std::istringstream input("1 x 1 SPARSE\nsize 2 0 0 m 0\n");
  Congruence_System rows;
  if (!rows.ascii_load(input) || !rows.OK()) {
    return false;
  }
  const Constraint_System result(rows);
  return result.space_dimension() == 1 && result.begin() == result.end();
}

/*! Mixed line and parameter elimination preserves reduced generator views.
 * @verifies PPL-SPEC-001250
 * @verifies PPL-SPEC-001264
 */
bool
mixed_generator_normalization() {
  const Variable x(0), y(1);
  // The two independent line directions span the whole plane.  Inserting
  // any parameter therefore preserves that plane and its valid views.
  for (bool reverse : {false, true}) {
    for (int scale : {-3, -1, 1, 3}) {
      Grid_Generator_System rows;
      rows.insert(grid_point(x));
      const Grid_Generator first = grid_line(scale * (-2 * x + 3 * y));
      const Grid_Generator second = grid_line(scale * (4 * x + y));
      rows.insert(reverse ? second : first);
      rows.insert(reverse ? first : second);
      Grid g(rows);
      g.add_grid_generator(parameter(2 * x));
      g.minimized_grid_generators();
      if (!g.OK()) {
        return false;
      }
      g.congruences();
      if (!g.OK() || g != Grid(2)) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(mixed_generator_normalization);
DO_TEST(extraction_ignores_reloadable_tautological_equalities);
DO_TEST(trivial_refinement_and_minimized_extraction);
DO_TEST(origin_evolution_and_zero_dimensional_product);
DO_TEST(projection_discards_directions_and_permutation_can_be_identity);
DO_TEST(nnc_conversion_from_generators);
DO_TEST(certificate_uses_reloaded_descriptions);
END_MAIN
