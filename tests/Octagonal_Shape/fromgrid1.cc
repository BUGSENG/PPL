/* Test Octagonal_Shape construction from grids and exported constraints.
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

// Constructs the polyhedron { x + y == 0, y - z == 0 }
// from a grid with the same equalities but 1 extra congruence.
/*! @verifies PPL-SPEC-001165 */
bool
grid_conversion_keeps_octagonal_equalities_and_forgets_periodicity() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence((x + y %= 0) / 0);
  gr.add_congruence((y - z %= 0) / 0);
  gr.add_congruence((z %= 0) / 1);

  TOctagonal_Shape oct(gr);


  Octagonal_Shape<mpq_class> known_oct(gr.space_dimension());
  known_oct.add_constraint(x + y == 0);
  known_oct.add_constraint(y - z == 0);

  bool ok = (check_result(oct, known_oct));

  print_constraints(oct, "*** oct ***");
  print_constraints(known_oct, "*** known_oct ***");

  return ok;
}

// The grid is the xy plane.
/*! @verifies PPL-SPEC-001165 */
bool
grid_universe_converts_to_octagonal_universe() {
  Grid gr(2);

  TOctagonal_Shape oct(gr);

  Octagonal_Shape<mpq_class> known_oct(gr.space_dimension());

  bool ok = (check_result(oct, known_oct));

  print_constraints(oct, "*** oct ***");
  print_constraints(known_oct, "*** known_oct ***");

  return ok;
}

// This grid is unbounded.
/*! @verifies PPL-SPEC-001165 */
bool
proper_grid_congruences_convert_to_octagonal_universe() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence((x + y %= 1) / 3);
  gr.add_congruence((y - z %= 2) / 5);

  TOctagonal_Shape oct(gr);

  Octagonal_Shape<mpq_class> known_oct(gr.space_dimension());

  bool ok = (check_result(oct, known_oct));

  print_constraints(oct, "*** oct ***");
  print_constraints(known_oct, "*** known_oct ***");

  return ok;
}

// A zero-dimensional grid.
/*! @verifies PPL-SPEC-001165 */
bool
zero_dimensional_grid_universe_converts_to_universe() {
  Grid gr(0);

  TOctagonal_Shape oct(gr);

  Octagonal_Shape<mpq_class> known_oct;

  bool ok = (check_result(oct, known_oct));

  print_constraints(oct, "*** oct ***");
  print_constraints(known_oct, "*** known_oct ***");

  return ok;
}

// An empty closed grid in 2D.
/*! @verifies PPL-SPEC-001165 */
bool
empty_grid_converts_to_empty_octagon() {
  Grid gr(2, EMPTY);

  TOctagonal_Shape oct(gr);

  Octagonal_Shape<mpq_class> known_oct(2, EMPTY);

  bool ok = (check_result(oct, known_oct));

  print_constraints(oct, "*** oct ***");
  print_constraints(known_oct, "*** known_oct ***");

  return ok;
}

// A single point.
/*! @verifies PPL-SPEC-001165 */
bool
grid_equalities_derive_fixed_octagonal_coordinates() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence((x - y %= 1) / 0);
  gr.add_congruence((y %= 0) / 0);

  TOctagonal_Shape oct(gr);

  Octagonal_Shape<mpq_class> known_oct(gr.space_dimension());
  known_oct.add_constraint(x == 1);
  known_oct.add_constraint(y == 0);

  bool ok = (check_result(oct, known_oct));

  print_constraints(oct, "*** oct ***");
  print_constraints(known_oct, "*** known_oct ***");

  return ok;
}

// A zero-dimensional empty grid.
/*! @verifies PPL-SPEC-001165 */
bool
zero_dimensional_empty_grid_converts_to_empty_octagon() {
  Grid gr(0, EMPTY);

  TOctagonal_Shape oct(gr);

  Octagonal_Shape<mpq_class> known_oct(0, EMPTY);

  bool ok = (check_result(oct, known_oct));

  print_constraints(oct, "*** oct ***");
  print_constraints(known_oct, "*** known_oct ***");

  return ok;
}

// The grid is the xy plane.
/*! @verifies PPL-SPEC-001151 */
bool
universe_grid_constraint_export_constructs_octagonal_universe() {
  Grid gr(2);
  Constraint_System cs = gr.constraints();

  TOctagonal_Shape oct(cs);

  Octagonal_Shape<mpq_class> known_oct(gr.space_dimension());

  bool ok = (check_result(oct, known_oct));

  print_constraints(oct, "*** oct ***");
  print_constraints(known_oct, "*** known_oct ***");

  return ok;
}


// Integer parameter coefficients do not impose convex bounds: each parameter
// varies over all of Z, whose closed convex hull is R. Literal invariant
// directions survive, while nonzero directions become unbounded both ways.
/*!
  @verifies PPL-SPEC-001165
*/
bool grid_literal_policy_hull(const Grid& source, const TOctagonal_Shape& expected) {
  for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                 SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    const TOctagonal_Shape actual(source, policy);
    if (!actual.OK() || actual != expected) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001165 */
bool signed_lattice_chain_has_literal_unbounded_affine_hull() {
  const Variable A(0), B(1), C(2), D(3);
  Grid_Generator_System generators;
  generators.insert(grid_point(2*A - B + 3*C + 0*D));
  generators.insert(parameter(2*A - 2*B + 2*C));
  generators.insert(grid_line(D));
  Grid source(generators);
  const Grid saved(source);
  TOctagonal_Shape expected(4);
  expected.add_constraint(A + B == 1);
  expected.add_constraint(B + C == 2);
  if (!grid_literal_policy_hull(source, expected)) return false;
  source.minimized_grid_generators();
  if (!grid_literal_policy_hull(source, expected)) return false;
  source.minimized_congruences();
  return grid_literal_policy_hull(source, expected) && source == saved;
}

/*! @verifies PPL-SPEC-001165 */
bool independent_lattice_parameters_drop_only_discrete_spacing() {
  const Variable A(0), B(1), C(2), D(3);
  Grid_Generator_System generators;
  generators.insert(grid_point(2*A - B + 3*D));
  generators.insert(parameter(2*A));
  generators.insert(parameter(3*B - 3*C));
  const Grid source(generators);
  TOctagonal_Shape expected(4);
  expected.add_constraint(B + C == -1);
  expected.add_constraint(D == 3);
  if (!grid_literal_policy_hull(source, expected)) return false;
  // This point has the correct affine coordinates but its A offset is odd:
  // no integer multiple of the 2*A parameter reaches it. The closed convex
  // hull nevertheless contains it, distinguishing grid membership from hull.
  const Linear_Expression missing(3*A - B + 3*D);
  Grid singleton(4, EMPTY);
  singleton.add_grid_generator(grid_point(missing));
  const TOctagonal_Shape actual(source);
  return !source.contains(singleton)
    && actual.relation_with(point(missing)).implies(Poly_Gen_Relation::subsumes());
}

/*! @verifies PPL-SPEC-001165 */
bool congruence_cache_and_singleton_cut_leave_owned_affine_hulls() {
  const Variable A(0), B(1), C(2), D(3);
  Grid source(4);
  source.add_congruence((A + B %= 1) / 0);
  source.add_congruence((B - C %= -4) / 0);
  source.add_congruence((C %= 1) / 3);
  source.add_congruence((D %= 4) / 0);
  TOctagonal_Shape expected(4);
  expected.add_constraint(A + B == 1);
  expected.add_constraint(B - C == -4);
  expected.add_constraint(D == 4);
  if (!grid_literal_policy_hull(source, expected)) return false;
  source.minimized_grid_generators();
  if (!grid_literal_policy_hull(source, expected)) return false;
  const TOctagonal_Shape owned(source);
  source.add_congruence((C %= 1) / 0);
  TOctagonal_Shape singleton(4);
  singleton.add_constraint(A == 4);
  singleton.add_constraint(B == -3);
  singleton.add_constraint(C == 1);
  singleton.add_constraint(D == 4);
  return grid_literal_policy_hull(source, singleton) && owned == expected;
}

/*! @verifies PPL-SPEC-001165 */
bool permuted_lattice_axes_and_donor_lifetime_keep_literal_equalities() {
  const Variable A(0), B(1), C(2), D(3);
  TOctagonal_Shape owned(4, EMPTY), expected(4);
  expected.add_constraint(A + D == 2);
  {
    Grid_Generator_System generators;
    generators.insert(grid_point(2*A - 3*B + C + 0*D));
    generators.insert(parameter(2*A - 2*D));
    generators.insert(grid_line(B));
    generators.insert(grid_line(C));
    const Grid source(generators);
    if (!grid_literal_policy_hull(source, expected)) return false;
    owned = TOctagonal_Shape(source, POLYNOMIAL_COMPLEXITY);
  }
  const TOctagonal_Shape saved(owned);
  owned.add_constraint(D >= 0);
  TOctagonal_Shape expected_cut(expected); expected_cut.add_constraint(D >= 0);
  return owned.OK() && saved.OK() && owned == expected_cut && saved == expected;
}

} // namespace

BEGIN_MAIN
  DO_TEST(grid_conversion_keeps_octagonal_equalities_and_forgets_periodicity);
  DO_TEST(grid_universe_converts_to_octagonal_universe);
  DO_TEST(proper_grid_congruences_convert_to_octagonal_universe);
  DO_TEST(zero_dimensional_grid_universe_converts_to_universe);
  DO_TEST(empty_grid_converts_to_empty_octagon);
  DO_TEST(grid_equalities_derive_fixed_octagonal_coordinates);
  DO_TEST(zero_dimensional_empty_grid_converts_to_empty_octagon);
  DO_TEST(universe_grid_constraint_export_constructs_octagonal_universe);
  DO_TEST(signed_lattice_chain_has_literal_unbounded_affine_hull);
  DO_TEST(independent_lattice_parameters_drop_only_discrete_spacing);
  DO_TEST(congruence_cache_and_singleton_cut_leave_owned_affine_hulls);
  DO_TEST(permuted_lattice_axes_and_donor_lifetime_keep_literal_equalities);
END_MAIN
