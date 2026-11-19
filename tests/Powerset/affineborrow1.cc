/* Compound affine operations with borrowed denominators.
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
site: https://bugseng.com/ppl . */

#include "compoundaffinefixture.hh"

namespace {

using namespace Compound_Affine_Fixture;

/*! Every disjunct uses the entry denominator, including borrowed storage.
 * @verifies PPL-SPEC-001413
 * @verifies PPL-SPEC-001414
 * @verifies PPL-SPEC-001415
 * @verifies PPL-SPEC-001416
 * @verifies PPL-SPEC-001417
 * @verifies PPL-SPEC-001418
 */
template <typename Poly>
bool
borrowed_denominators() {
  using Set = Pointset_Powerset<Poly>;
  for (unsigned operation = 0; operation != 6; ++operation) {
    for (unsigned origin = 0; origin != 4; ++origin) {
      for (unsigned count : {1U, 2U, 4U}) {
        Set actual(1, EMPTY), expected(1, EMPTY);
        for (unsigned i = 0; i != count; ++i) {
          actual.add_disjunct(component<Poly>(i));
          expected.add_disjunct(component<Poly>(i));
        }
        const Coefficient& borrowed =
          scalar(actual.begin()->pointset(), origin);
        const Coefficient owned(borrowed);
        transform(expected, operation, owned);
        transform(actual, operation, borrowed);
        if (!actual.geometrically_equals(expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check closed borrowing.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001413
  @verifies PPL-SPEC-001414
  @verifies PPL-SPEC-001415
  @verifies PPL-SPEC-001416
  @verifies PPL-SPEC-001417
  @verifies PPL-SPEC-001418
*/
bool
closed_borrowing() {
  return borrowed_denominators<C_Polyhedron>();
}

/*!
  \brief Check nnc borrowing.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001413
  @verifies PPL-SPEC-001414
  @verifies PPL-SPEC-001415
  @verifies PPL-SPEC-001416
  @verifies PPL-SPEC-001417
  @verifies PPL-SPEC-001418
*/
bool
nnc_borrowing() {
  return borrowed_denominators<NNC_Polyhedron>();
}

/*! Empty values retain their dimension through every transfer.
 * @verifies PPL-SPEC-001413
 * @verifies PPL-SPEC-001414
 * @verifies PPL-SPEC-001415
 * @verifies PPL-SPEC-001416
 * @verifies PPL-SPEC-001417
 * @verifies PPL-SPEC-001418
 */
bool
empty_transfers() {
  using Domain = Pointset_Powerset<C_Polyhedron>;
  for (unsigned operation = 0; operation != 6; ++operation) {
    Domain actual(1, EMPTY);
    transform(actual, operation, Coefficient_one());
    if (!actual.is_empty() || actual.space_dimension() != 1) {
      return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(closed_borrowing);
DO_TEST(nnc_borrowing);
DO_TEST(empty_transfers);
END_MAIN
