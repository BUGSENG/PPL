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

/*! Every component uses the entry denominator, including borrowed storage.
 * @verifies PPL-SPEC-001452
 * @verifies PPL-SPEC-001453
 * @verifies PPL-SPEC-001454
 * @verifies PPL-SPEC-001455
 * @verifies PPL-SPEC-001456
 * @verifies PPL-SPEC-001457
 */
template <typename Poly>
bool
borrowed_denominators() {
  using Product = typename Domain_Product<Poly, Poly>::Direct_Product;
  for (unsigned operation = 0; operation != 6; ++operation) {
    for (unsigned origin = 0; origin != 4; ++origin) {
      for (unsigned side = 0; side != 2; ++side) {
        Product actual(component<Poly>(0)), expected(component<Poly>(0));
        const Poly& source = side == 0 ? actual.domain1() : actual.domain2();
        const Coefficient& borrowed = scalar(source, origin);
        const Coefficient owned(borrowed);
        transform(expected, operation, owned);
        transform(actual, operation, borrowed);
        if (actual != expected) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001452
  @verifies PPL-SPEC-001453
  @verifies PPL-SPEC-001454
  @verifies PPL-SPEC-001455
  @verifies PPL-SPEC-001456
  @verifies PPL-SPEC-001457
*/
bool
closed_borrowing() {
  return borrowed_denominators<C_Polyhedron>();
}

/*!
  @verifies PPL-SPEC-001452
  @verifies PPL-SPEC-001453
  @verifies PPL-SPEC-001454
  @verifies PPL-SPEC-001455
  @verifies PPL-SPEC-001456
  @verifies PPL-SPEC-001457
*/
bool
nnc_borrowing() {
  return borrowed_denominators<NNC_Polyhedron>();
}

/*! Empty values retain their dimension through every transfer.
 * @verifies PPL-SPEC-001452
 * @verifies PPL-SPEC-001453
 * @verifies PPL-SPEC-001454
 * @verifies PPL-SPEC-001455
 * @verifies PPL-SPEC-001456
 * @verifies PPL-SPEC-001457
 */
bool
empty_transfers() {
  using Domain = Domain_Product<C_Polyhedron, C_Polyhedron>::Direct_Product;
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
