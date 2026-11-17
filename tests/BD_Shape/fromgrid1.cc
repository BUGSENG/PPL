/* Test BD_Shape::BD_Shape(const Grid&).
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

// Constructs the polyhedron { x - y == 0, y - z == 0 }
// from a grid with the same equalities but 1 extra congruence.
/*! @verifies PPL-SPEC-001075 */
bool
convert_grid_equalities_ignoring_proper_congruence() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence((x - y %= 0) / 0);
  gr.add_congruence((y - z %= 0) / 0);
  gr.add_congruence((z %= 0) / 1);

  TBD_Shape bds(gr);


  BD_Shape<mpq_class> known_bds(gr.space_dimension());
  known_bds.add_constraint(x - y == 0);
  known_bds.add_constraint(y - z == 0);

  bool ok = (check_result(bds, known_bds));

  print_constraints(bds, "*** bds ***");
  print_constraints(known_bds, "*** known_bds ***");

  return ok;
}

// The grid is the xy plane.
/*! @verifies PPL-SPEC-001075 */
bool
convert_grid_universe() {
  Grid gr(2);

  TBD_Shape bds(gr);

  BD_Shape<mpq_class> known_bds(gr.space_dimension());

  bool ok = (check_result(bds, known_bds));

  print_constraints(bds, "*** bds ***");
  print_constraints(known_bds, "*** known_bds ***");

  return ok;
}

// This grid is unbounded.
/*! @verifies PPL-SPEC-001075 */
bool
proper_congruences_without_equalities_give_universe() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence((x + y %= 1) / 3);
  gr.add_congruence((y - z %= 2) / 5);

  TBD_Shape bds(gr);

  BD_Shape<mpq_class> known_bds(gr.space_dimension());

  bool ok = (check_result(bds, known_bds));

  print_constraints(bds, "*** bds ***");
  print_constraints(known_bds, "*** known_bds ***");

  return ok;
}

// A zero-dimensional grid.
/*! @verifies PPL-SPEC-001075 */
bool
convert_zero_dimensional_grid_universe() {
  Grid gr(0);

  TBD_Shape bds(gr);

  BD_Shape<mpq_class> known_bds;

  bool ok = (check_result(bds, known_bds));

  print_constraints(bds, "*** bds ***");
  print_constraints(known_bds, "*** known_bds ***");

  return ok;
}

// An empty closed grid in 2D.
/*! @verifies PPL-SPEC-001075 */
bool
convert_empty_positive_dimensional_grid() {
  Grid gr(2, EMPTY);

  TBD_Shape bds(gr);

  BD_Shape<mpq_class> known_bds(2, EMPTY);

  bool ok = (check_result(bds, known_bds));

  print_constraints(bds, "*** bds ***");
  print_constraints(known_bds, "*** known_bds ***");

  return ok;
}

// A single point.
/*! @verifies PPL-SPEC-001075 */
bool
convert_fixed_grid_axes_with_free_coordinate() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Grid gr(3);
  gr.add_congruence((x - y %= 1) / 0);
  gr.add_congruence((y %= 0) / 0);

  TBD_Shape bds(gr);

  BD_Shape<mpq_class> known_bds(gr.space_dimension());
  known_bds.add_constraint(x == 1);
  known_bds.add_constraint(y == 0);

  bool ok = (check_result(bds, known_bds));

  print_constraints(bds, "*** bds ***");
  print_constraints(known_bds, "*** known_bds ***");

  return ok;
}

// A zero-dimensional empty grid.
/*! @verifies PPL-SPEC-001075 */
bool
convert_zero_dimensional_empty_grid() {
  Grid gr(0, EMPTY);

  TBD_Shape bds(gr);

  BD_Shape<mpq_class> known_bds(0, EMPTY);

  bool ok = (check_result(bds, known_bds));

  print_constraints(bds, "*** bds ***");
  print_constraints(known_bds, "*** known_bds ***");

  return ok;
}

// The grid is the xy plane.
/*! @verifies PPL-SPEC-001075 */
bool
construct_from_universe_grid_constraints() {
  Grid gr(2);
  Constraint_System cs = gr.constraints();

  TBD_Shape bds(cs);

  BD_Shape<mpq_class> known_bds(gr.space_dimension());

  bool ok = (check_result(bds, known_bds));

  print_constraints(bds, "*** bds ***");
  print_constraints(known_bds, "*** known_bds ***");

  return ok;
}

// An empty grid, but not known to be so (yet).
/*! @verifies PPL-SPEC-001075 */
bool
detect_inconsistent_grid_congruences_before_conversion() {
  Variable A(0);
  Grid gr(1);
  gr.add_congruence((A %= 0) / 2);
  gr.add_congruence((A %= 1) / 2);

  TBD_Shape bds(gr);

  BD_Shape<mpq_class> known_bds(gr.space_dimension(), EMPTY);

  bool ok = (check_result(bds, known_bds));

  print_constraints(bds, "*** bds ***");
  print_constraints(known_bds, "*** known_bds ***");

  return ok;
}


// Integer parameter coefficients do not impose convex bounds: each parameter
// varies over all of Z, whose closed convex hull is R. Literal invariant
// directions survive, while nonzero directions become unbounded both ways.
/*!
  @verifies PPL-SPEC-001075
*/
bool grid_literal_policy_hull(const Grid& source, const TBD_Shape& expected) {
  for (Complexity_Class policy : {POLYNOMIAL_COMPLEXITY,
                                 SIMPLEX_COMPLEXITY, ANY_COMPLEXITY}) {
    const TBD_Shape actual(source, policy);
    if (!actual.OK() || actual != expected) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001075 */
bool signed_lattice_chain_has_literal_unbounded_affine_hull() {
  const Variable A(0), B(1), C(2), D(3);
  Grid_Generator_System generators;
  generators.insert(grid_point(2*A - B + 3*C + 0*D));
  generators.insert(parameter(2*A + 2*B + 2*C));
  generators.insert(grid_line(D));
  Grid source(generators);
  const Grid saved(source);
  TBD_Shape expected(4);
  expected.add_constraint(A - B == 3);
  expected.add_constraint(B - C == -4);
  if (!grid_literal_policy_hull(source, expected)) return false;
  source.minimized_grid_generators();
  if (!grid_literal_policy_hull(source, expected)) return false;
  source.minimized_congruences();
  return grid_literal_policy_hull(source, expected) && source == saved;
}

/*! @verifies PPL-SPEC-001075 */
bool independent_lattice_parameters_drop_only_discrete_spacing() {
  const Variable A(0), B(1), C(2), D(3);
  Grid_Generator_System generators;
  generators.insert(grid_point(2*A - B + 3*D));
  generators.insert(parameter(2*A));
  generators.insert(parameter(3*B + 3*C));
  const Grid source(generators);
  TBD_Shape expected(4);
  expected.add_constraint(B - C == -1);
  expected.add_constraint(D == 3);
  if (!grid_literal_policy_hull(source, expected)) return false;
  // This point has the correct affine coordinates but its A offset is odd:
  // no integer multiple of the 2*A parameter reaches it. The closed convex
  // hull nevertheless contains it, distinguishing grid membership from hull.
  const Linear_Expression missing(3*A - B + 3*D);
  Grid singleton(4, EMPTY);
  singleton.add_grid_generator(grid_point(missing));
  const TBD_Shape actual(source);
  return !source.contains(singleton)
    && actual.relation_with(point(missing)).implies(Poly_Gen_Relation::subsumes());
}

/*! @verifies PPL-SPEC-001075 */
bool congruence_cache_and_singleton_cut_leave_owned_affine_hulls() {
  const Variable A(0), B(1), C(2), D(3);
  Grid source(4);
  source.add_congruence((A - B %= 3) / 0);
  source.add_congruence((B - C %= -4) / 0);
  source.add_congruence((C %= 1) / 3);
  source.add_congruence((D %= 4) / 0);
  TBD_Shape expected(4);
  expected.add_constraint(A - B == 3);
  expected.add_constraint(B - C == -4);
  expected.add_constraint(D == 4);
  if (!grid_literal_policy_hull(source, expected)) return false;
  source.minimized_grid_generators();
  if (!grid_literal_policy_hull(source, expected)) return false;
  const TBD_Shape owned(source);
  source.add_congruence((C %= 1) / 0);
  TBD_Shape singleton(4);
  singleton.add_constraint(A == 0);
  singleton.add_constraint(B == -3);
  singleton.add_constraint(C == 1);
  singleton.add_constraint(D == 4);
  return grid_literal_policy_hull(source, singleton) && owned == expected;
}

/*! @verifies PPL-SPEC-001075 */
bool permuted_lattice_axes_and_donor_lifetime_keep_literal_equalities() {
  const Variable A(0), B(1), C(2), D(3);
  TBD_Shape owned(4, EMPTY), expected(4);
  expected.add_constraint(A - D == 2);
  {
    Grid_Generator_System generators;
    generators.insert(grid_point(2*A - 3*B + C + 0*D));
    generators.insert(parameter(2*A + 2*D));
    generators.insert(grid_line(B));
    generators.insert(grid_line(C));
    const Grid source(generators);
    if (!grid_literal_policy_hull(source, expected)) return false;
    owned = TBD_Shape(source, POLYNOMIAL_COMPLEXITY);
  }
  const TBD_Shape saved(owned);
  owned.add_constraint(D >= 0);
  TBD_Shape expected_cut(expected); expected_cut.add_constraint(D >= 0);
  return owned.OK() && saved.OK() && owned == expected_cut && saved == expected;
}

} // namespace

BEGIN_MAIN
  DO_TEST(convert_grid_equalities_ignoring_proper_congruence);
  DO_TEST(convert_grid_universe);
  DO_TEST(proper_congruences_without_equalities_give_universe);
  DO_TEST(convert_zero_dimensional_grid_universe);
  DO_TEST(convert_empty_positive_dimensional_grid);
  DO_TEST(convert_fixed_grid_axes_with_free_coordinate);
  DO_TEST(convert_zero_dimensional_empty_grid);
  DO_TEST(construct_from_universe_grid_constraints);
  DO_TEST(detect_inconsistent_grid_congruences_before_conversion);
  DO_TEST(signed_lattice_chain_has_literal_unbounded_affine_hull);
  DO_TEST(independent_lattice_parameters_drop_only_discrete_spacing);
  DO_TEST(congruence_cache_and_singleton_cut_leave_owned_affine_hulls);
  DO_TEST(permuted_lattice_axes_and_donor_lifetime_keep_literal_equalities);
END_MAIN
