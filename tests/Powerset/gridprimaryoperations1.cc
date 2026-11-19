/* Test primary powerset operations on rational grids and residue classes.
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

/*!
  @verifies PPL-SPEC-001408
  @verifies PPL-SPEC-001420
  @verifies PPL-SPEC-001421
*/
using Grid_Powerset = Pointset_Powerset<Grid>;

/*!
  @verifies PPL-SPEC-001408
  @verifies PPL-SPEC-001420
*/
Grid
residue(dimension_type dimension, Variable var, int value, int modulus) {
  Grid result(dimension);
  result.add_congruence((var %= value) / modulus);
  return result;
}

/*!
  @verifies PPL-SPEC-001408
  @verifies PPL-SPEC-001420
  @verifies PPL-SPEC-001421
*/
bool
matches(const Grid_Powerset& actual, const Grid_Powerset& expected) {
  return actual.space_dimension() == expected.space_dimension() &&
         actual.geometrically_equals(expected) && actual.OK() &&
         expected.OK();
}

/*!
  @verifies PPL-SPEC-001408
  @verifies PPL-SPEC-001420
  @verifies PPL-SPEC-001421
*/
bool
has_point(const Grid_Powerset& grids, const Linear_Expression& coordinates,
          int divisor = 1) {
  return grids.relation_with(point(coordinates, divisor))
    .implies(Poly_Gen_Relation::subsumes());
}

/*!
 * @verifies PPL-SPEC-001408
 */
bool
single_refinement_solves_both_coprime_residue_classes() {
  const Variable A(0);
  Grid_Powerset actual(1, EMPTY);
  actual.add_disjunct(residue(1, A, 0, 2));
  actual.add_disjunct(residue(1, A, 1, 2));
  actual.refine_with_congruence((A %= 1) / 3);

  Grid first(1, EMPTY), second(1, EMPTY);
  first.add_grid_generator(grid_point(4 * A));
  first.add_grid_generator(parameter(6 * A));
  second.add_grid_generator(grid_point(A));
  second.add_grid_generator(parameter(6 * A));
  Grid_Powerset expected(1, EMPTY);
  expected.add_disjunct(first);
  expected.add_disjunct(second);
  if (!matches(actual, expected)) {
    return false;
  }
  for (int x = -14; x <= 14; ++x) {
    if (has_point(actual, x * A) != ((x - 1) % 3 == 0)) {
      return false;
    }
  }
  return !has_point(actual, A, 2);
}

/*!
 * @verifies PPL-SPEC-001408
 */
bool
system_refinement_removes_incompatible_rational_coset() {
  const Variable A(0), B(1);
  Grid integer_cylinder(2, EMPTY), half_integer_cylinder(2, EMPTY);
  integer_cylinder.add_grid_generator(grid_point(0 * B));
  integer_cylinder.add_grid_generator(parameter(A));
  integer_cylinder.add_grid_generator(grid_line(B));
  half_integer_cylinder.add_grid_generator(grid_point(A, 2));
  half_integer_cylinder.add_grid_generator(parameter(A));
  half_integer_cylinder.add_grid_generator(grid_line(B));
  Grid_Powerset actual(2, EMPTY);
  actual.add_disjunct(integer_cylinder);
  actual.add_disjunct(half_integer_cylinder);
  Congruence_System conditions;
  conditions.insert((A %= 1) / 3);
  conditions.insert((A + B %= 4) / 0);
  actual.refine_with_congruences(conditions);

  Grid lattice(2, EMPTY);
  lattice.add_grid_generator(grid_point(A + 3 * B));
  lattice.add_grid_generator(parameter(3 * A - 3 * B));
  const Grid_Powerset expected(lattice);
  return matches(actual, expected) && has_point(actual, -2 * A + 6 * B) &&
         has_point(actual, 4 * A) && !has_point(actual, 3 * A + 5 * B, 2) &&
         !has_point(actual, A + 2 * B);
}

/*!
 * @verifies PPL-SPEC-001420
 */
bool
projection_adds_zero_coordinates_to_each_disjunct() {
  const Variable A(0), B(1), C(2);
  Grid singleton(1, EMPTY);
  singleton.add_grid_generator(grid_point(A));
  Grid_Powerset actual(residue(1, A, 0, 2));
  actual.add_disjunct(singleton);
  actual.add_space_dimensions_and_project(2);

  Grid even_axis(3, EMPTY), one(3, EMPTY);
  even_axis.add_grid_generator(grid_point(0 * C));
  even_axis.add_grid_generator(parameter(2 * A));
  one.add_grid_generator(grid_point(A + 0 * C));
  Grid_Powerset expected(3, EMPTY);
  expected.add_disjunct(even_axis);
  expected.add_disjunct(one);
  if (!matches(actual, expected) || !has_point(actual, -4 * A + 0 * C) ||
      !has_point(actual, A + 0 * C) || has_point(actual, 3 * A + 0 * C) ||
      has_point(actual, B + 0 * C) || has_point(actual, C)) {
    return false;
  }
  actual.add_space_dimensions_and_project(0);
  Grid_Powerset empty(1, EMPTY);
  empty.add_space_dimensions_and_project(2);
  return matches(actual, expected) && empty.space_dimension() == 3 &&
         empty.is_empty() && empty.OK();
}

/*!
 * @verifies PPL-SPEC-001421
 */
bool
suffix_projection_keeps_exact_rational_lattices() {
  const Variable A(0), B(1), C(2);
  Grid first(3, EMPTY), second(3, EMPTY);
  first.add_grid_generator(grid_point(A + 2 * B - 3 * C));
  first.add_grid_generator(parameter(4 * A + 6 * B + 2 * C));
  first.add_grid_generator(grid_line(C));
  second.add_grid_generator(grid_point(A - 2 * B + 14 * C, 2));
  second.add_grid_generator(parameter(2 * A + B));
  Grid_Powerset actual(3, EMPTY);
  actual.add_disjunct(first);
  actual.add_disjunct(second);
  actual.remove_higher_space_dimensions(1);

  Grid first_axis(1, EMPTY), second_axis(1, EMPTY);
  first_axis.add_grid_generator(grid_point(A));
  first_axis.add_grid_generator(parameter(4 * A));
  second_axis.add_grid_generator(grid_point(A, 2));
  second_axis.add_grid_generator(parameter(2 * A));
  Grid_Powerset expected(1, EMPTY);
  expected.add_disjunct(first_axis);
  expected.add_disjunct(second_axis);
  if (!matches(actual, expected) || !has_point(actual, -3 * A) ||
      !has_point(actual, 5 * A, 2) || has_point(actual, 0 * A)) {
    return false;
  }
  actual.remove_higher_space_dimensions(1);
  return matches(actual, expected);
}

/*!
 * @verifies PPL-SPEC-001421
 */
bool
partial_permutation_forgets_only_unmapped_coordinates() {
  const Variable A(0), B(1), C(2);
  Grid first(3, EMPTY), second(3, EMPTY);
  first.add_grid_generator(grid_point(A + 2 * B + 3 * C));
  first.add_grid_generator(parameter(2 * A + 4 * B + 6 * C));
  second.add_grid_generator(grid_point(-A + 5 * C));
  second.add_grid_generator(parameter(4 * A + 2 * B));
  Grid_Powerset actual(3, EMPTY);
  actual.add_disjunct(first);
  actual.add_disjunct(second);
  Partial_Function mapping;
  mapping.insert(0, 1);
  mapping.insert(2, 0);
  actual.map_space_dimensions(mapping);

  Grid mapped_first(2, EMPTY), mapped_second(2, EMPTY);
  mapped_first.add_grid_generator(grid_point(3 * A + B));
  mapped_first.add_grid_generator(parameter(6 * A + 2 * B));
  mapped_second.add_grid_generator(grid_point(5 * A - B));
  mapped_second.add_grid_generator(parameter(4 * B));
  Grid_Powerset expected(2, EMPTY);
  expected.add_disjunct(mapped_first);
  expected.add_disjunct(mapped_second);
  return matches(actual, expected) && has_point(actual, -3 * A - B) &&
         has_point(actual, 5 * A + 3 * B) &&
         !has_point(actual, 3 * A + 2 * B) &&
         !has_point(actual, 4 * A + 3 * B);
}

/* @verifies PPL-SPEC-001422 */
Grid
parity_square(int value) {
  const Variable A(0), B(1);
  Grid result(2, EMPTY);
  result.add_grid_generator(grid_point(value * A + value * B));
  result.add_grid_generator(parameter(2 * A));
  result.add_grid_generator(parameter(2 * B));
  return result;
}

/*!
  \brief Check expansion replicates residues without equating coordinates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001422
*/
bool
expansion_replicates_residues_without_equating_coordinates() {
  const Variable A(0), B(1);
  Grid_Powerset actual(1, EMPTY);
  actual.add_disjunct(residue(1, A, 0, 2));
  actual.add_disjunct(residue(1, A, 1, 2));
  actual.expand_space_dimension(A, 1);
  Grid_Powerset expected(2, EMPTY);
  expected.add_disjunct(parity_square(0));
  expected.add_disjunct(parity_square(1));
  if (!matches(actual, expected)) {
    return false;
  }
  for (int x = -3; x <= 3; ++x) {
    for (int y = -3; y <= 3; ++y) {
      if (has_point(actual, x * A + y * B) != ((x - y) % 2 == 0)) {
        return false;
      }
    }
  }
  actual.expand_space_dimension(B, 0);
  return matches(actual, expected);
}

/*!
  \brief Check folding equal residue projections preserves disjunction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001422
*/
bool
folding_equal_residue_projections_preserves_disjunction() {
  const Variable A(0), B(1);
  Grid_Powerset actual(2, EMPTY);
  actual.add_disjunct(parity_square(0));
  actual.add_disjunct(parity_square(1));
  Variables_Set folded;
  folded.insert(B);
  actual.fold_space_dimensions(folded, A);
  Grid_Powerset expected(1, EMPTY);
  expected.add_disjunct(residue(1, A, 0, 2));
  expected.add_disjunct(residue(1, A, 1, 2));
  if (!matches(actual, expected)) {
    return false;
  }
  for (int x = -8; x <= 8; ++x) {
    if (!has_point(actual, x * A)) {
      return false;
    }
  }
  Variables_Set none;
  actual.fold_space_dimensions(none, A);
  return matches(actual, expected) && !has_point(actual, A, 2);
}

/*!
 * @verifies PPL-SPEC-001408
 */
bool
relations_combine_inclusion_disjointness_and_point_membership() {
  const Variable A(0), B(1);
  Grid even_zero = residue(2, A, 0, 2);
  even_zero.add_congruence((B %= 0) / 0);
  Grid odd_one = residue(2, A, 1, 2);
  odd_one.add_congruence((B %= 1) / 0);
  Grid_Powerset actual(2, EMPTY);
  actual.add_disjunct(even_zero);
  actual.add_disjunct(odd_one);
  return actual.relation_with((A %= 0) / 1)
           .implies(Poly_Con_Relation::is_included()) &&
         actual.relation_with((B %= 2) / 0)
           .implies(Poly_Con_Relation::is_disjoint()) &&
         actual.relation_with(B >= 0).implies(
           Poly_Con_Relation::is_included()) &&
         actual.relation_with(B >= 2).implies(
           Poly_Con_Relation::is_disjoint()) &&
         actual.relation_with(B == 0).implies(
           Poly_Con_Relation::strictly_intersects()) &&
         has_point(actual, 4 * A + 0 * B) && has_point(actual, -3 * A + B) &&
         !has_point(actual, 3 * A + 0 * B) && !has_point(actual, B) &&
         !has_point(actual, 3 * A + 2 * B, 2) && actual.OK();
}

} // namespace

BEGIN_MAIN
DO_TEST(single_refinement_solves_both_coprime_residue_classes);
DO_TEST(system_refinement_removes_incompatible_rational_coset);
DO_TEST(projection_adds_zero_coordinates_to_each_disjunct);
DO_TEST(suffix_projection_keeps_exact_rational_lattices);
DO_TEST(partial_permutation_forgets_only_unmapped_coordinates);
DO_TEST(expansion_replicates_residues_without_equating_coordinates);
DO_TEST(folding_equal_residue_projections_preserves_disjunction);
DO_TEST(relations_combine_inclusion_disjointness_and_point_membership);
END_MAIN
