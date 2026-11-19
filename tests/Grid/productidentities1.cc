/* Test Grid Cartesian identities and tautological refinements.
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

/* @verifies PPL-SPEC-001297 */
const Variable A(0);
/* @verifies PPL-SPEC-001297 */
const Variable B(1);
/* @verifies PPL-SPEC-001297 */
const Variable C(2);

/*!
  \brief Check congruence coset times zero dimensional universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001297
*/
bool
congruence_coset_times_zero_dimensional_universe() {
  Grid actual(3);
  actual.add_congruence((2 * A %= 1) / 4);
  actual.add_congruence((B - A %= 1) / 3);
  actual.add_constraint(C - B == 2);
  Grid expected(3);
  expected.add_congruence((2 * A %= 1) / 4);
  expected.add_congruence((B - A %= 1) / 3);
  expected.add_constraint(C - B == 2);
  const Grid unit(0);
  actual.concatenate_assign(unit);
  return actual.OK() && actual == expected && unit == Grid(0);
}

/*!
  \brief Check generator coset times zero dimensional universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001297
*/
bool
generator_coset_times_zero_dimensional_universe() {
  Grid_Generator_System generators;
  generators.insert(grid_point(A + 2 * B, 2));
  generators.insert(parameter(3 * A + 3 * B, 2));
  generators.insert(grid_line(C));
  Grid actual(generators);
  const Grid unit(0);
  actual.concatenate_assign(unit);
  // a=1/2+3k/2, b=1+3k/2 and c unrestricted.
  Grid expected(3);
  expected.add_congruence((2 * A %= 1) / 3);
  expected.add_constraint(2 * (B - A) == 1);
  return actual.OK() && actual == expected && unit == Grid(0);
}

/*!
  \brief Check tautological single constraints preserve periodic residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001297
*/
bool
tautological_single_constraints_preserve_periodic_residues() {
  Grid actual(3);
  actual.add_congruence((A %= 1) / 3);
  actual.add_congruence((B %= 2) / 5);
  actual.add_constraint(C - A == -2);
  Grid expected(3);
  expected.add_congruence((A %= 1) / 3);
  expected.add_congruence((B %= 2) / 5);
  expected.add_constraint(C - A == -2);
  actual.add_constraint(Linear_Expression(7) > 0);
  actual.add_constraint(Linear_Expression(0) >= 0);
  return actual.OK() && actual == expected;
}

/*!
  \brief Check tautological constraint system preserves rational plane.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001297
*/
bool
tautological_constraint_system_preserves_rational_plane() {
  Grid_Generator_System generators;
  generators.insert(grid_point(A + 2 * B, 2));
  generators.insert(grid_line(C));
  Grid actual(generators);
  Constraint_System tautologies;
  tautologies.insert(Linear_Expression(1) >= 0);
  tautologies.insert(Linear_Expression(3) > 0);
  actual.add_constraints(tautologies);
  Grid expected(3);
  expected.add_constraint(2 * A == 1);
  expected.add_constraint(B == 1);
  return actual.OK() && actual == expected;
}

} // namespace

BEGIN_MAIN
DO_TEST(congruence_coset_times_zero_dimensional_universe);
DO_TEST(generator_coset_times_zero_dimensional_universe);
DO_TEST(tautological_single_constraints_preserve_periodic_residues);
DO_TEST(tautological_constraint_system_preserves_rational_plane);
END_MAIN
