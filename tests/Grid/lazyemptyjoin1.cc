/* Test Grid joins with lazily inconsistent congruences.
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
#include <initializer_list>

namespace {

/* @verifies PPL-SPEC-001282 */
Grid
literal_lattice() {
  const Variable A(0), B(1), C(2), D(3);
  Grid_Generator_System generators;
  generators.insert(grid_point(A + 2 * B + 6 * C, 2));
  generators.insert(parameter(2 * A + 2 * B));
  generators.insert(grid_line(D));
  return Grid(generators);
}

/* @verifies PPL-SPEC-001282 */
Grid
lazy_empty(unsigned family) {
  const Variable A(0), B(1), C(2);
  Grid donor(4);
  if (family == 0) {
    donor.add_congruence((A %= 0) / 2);
    donor.add_congruence((A %= 1) / 2);
  } else if (family == 1) {
    donor.add_congruence((4 * C %= 0) / 8);
    donor.add_congruence((4 * C %= 4) / 8);
  } else if (family == 2) {
    donor.add_congruence((A - B %= 0) / 2);
    donor.add_congruence((A - B %= 1) / 2);
  } else {
    donor.add_congruence((2 * B %= 0) / 4);
    Grid odd(4);
    odd.add_congruence((2 * B %= 2) / 4);
    donor.intersection_assign(odd);
  }
  // No semantic query belongs here: detecting emptiness before the join
  // would remove the representation history this test is meant to exercise.
  return donor;
}

/* @verifies PPL-SPEC-001282 */
bool
lattice_membership(const Grid& lattice) {
  const Variable A(0), B(1), C(2), D(3);
  const Poly_Gen_Relation subsumes = Poly_Gen_Relation::subsumes();
  // The exact receiver is (1/2+2*k, 1+2*k, 3, d), k integral, d real.
  for (int k : {-2, -1, 0, 1, 2}) {
    for (int twice_d : {-3, 0, 5}) {
      if (!lattice
             .relation_with(grid_point(
               (1 + 4 * k) * A + (2 + 4 * k) * B + 6 * C + twice_d * D, 2))
             .implies(subsumes)) {
        return false;
      }
    }
  }
  return !lattice.relation_with(grid_point(3 * A + 4 * B + 6 * C, 2))
            .implies(subsumes) &&
         !lattice.relation_with(grid_point(A + 4 * B + 6 * C, 2))
            .implies(subsumes) &&
         !lattice.relation_with(grid_point(A + 2 * B + 8 * C, 2))
            .implies(subsumes);
}

/* @verifies PPL-SPEC-001282 */
bool
join_lazy_empty(unsigned family) {
  const Variable A(0), B(1), C(2);
  const Grid expected = literal_lattice();
  Grid actual(4);
  if (family % 2 == 0) {
    actual.add_congruence((2 * A %= 1) / 4);
    actual.add_constraint(2 * B - 2 * A == 1);
    actual.add_constraint(C == 3);
  } else {
    actual = expected;
    (void)actual.minimized_congruences();
  }
  Grid donor = lazy_empty(family);
  // Copying the donor does not minimize or query it.  This snapshot is
  // checked only after the operation, when semantic emptiness is permitted.
  const Grid snapshot(donor);
  actual.upper_bound_assign(donor);
  const bool preserved = actual == expected && lattice_membership(actual);
  const bool empty_donor = donor.is_empty() && donor == snapshot;
  const bool invariants = actual.space_dimension() == 4 && actual.OK();

  // Independently reconstruct the lazy contradiction in the receiver role.
  // The symmetric identity empty join L=L uses a different early return.
  Grid reverse = lazy_empty(family);
  reverse.upper_bound_assign(expected);
  const bool symmetric = reverse == expected && reverse.OK();
  nout << "join lazy empty: family=" << family << " preserved=" << preserved
       << " donor-empty=" << empty_donor << " invariants=" << invariants
       << " symmetric=" << symmetric << '\n';
  return preserved && empty_donor && invariants && symmetric;
}

/*!
  \brief Check join direct parity contradiction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001282
*/
bool
join_direct_parity_contradiction() {
  return join_lazy_empty(0);
}

/*!
  \brief Check join scaled parity contradiction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001282
*/
bool
join_scaled_parity_contradiction() {
  return join_lazy_empty(1);
}

/*!
  \brief Check join difference parity contradiction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001282
*/
bool
join_difference_parity_contradiction() {
  return join_lazy_empty(2);
}

/*!
  \brief Check join intersected parity contradiction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001282
*/
bool
join_intersected_parity_contradiction() {
  return join_lazy_empty(3);
}

} // namespace

BEGIN_MAIN
DO_TEST(join_direct_parity_contradiction);
DO_TEST(join_scaled_parity_contradiction);
DO_TEST(join_difference_parity_contradiction);
DO_TEST(join_intersected_parity_contradiction);
END_MAIN
