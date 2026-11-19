/* Test bounded affine images of latent-empty polyhedra.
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

#include "ppl_test.hh"

namespace {

/*!
 * @verifies PPL-SPEC-001352
 */
template <typename Domain, int Case>
bool
latent_empty_bounded_image() {
  const Variable A(0), B(1), C(2);
  for (int scale : {2, -2}) {
    Domain input(3);
    input.add_constraint(C == 1);
    input.add_constraint(C == 2);
    // Preserve the pending contradiction until the image operation.
    if (Case == 0) {
      input.bounded_affine_image(A, scale * (B + 4), scale * (A + B), scale);
    } else if (Case == 1) {
      input.bounded_affine_image(A, scale * (A + B), scale * (B + 4), scale);
    } else {
      input.bounded_affine_image(A, scale * (A + B), scale * (A + B + 1),
                                 scale);
    }
    if (!input.is_empty() || !input.OK() || input.space_dimension() != 3) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001352 */
template <typename Domain>
bool
upper_bound_uses_assigned_coordinate() {
  return latent_empty_bounded_image<Domain, 0>();
}

/* @verifies PPL-SPEC-001352 */
template <typename Domain>
bool
lower_bound_uses_assigned_coordinate() {
  return latent_empty_bounded_image<Domain, 1>();
}

/* @verifies PPL-SPEC-001352 */
template <typename Domain>
bool
both_bounds_use_assigned_coordinate() {
  return latent_empty_bounded_image<Domain, 2>();
}

} // namespace

BEGIN_MAIN
DO_TEST(upper_bound_uses_assigned_coordinate<C_Polyhedron>);
DO_TEST(upper_bound_uses_assigned_coordinate<NNC_Polyhedron>);
DO_TEST(lower_bound_uses_assigned_coordinate<C_Polyhedron>);
DO_TEST(lower_bound_uses_assigned_coordinate<NNC_Polyhedron>);
DO_TEST(both_bounds_use_assigned_coordinate<C_Polyhedron>);
DO_TEST(both_bounds_use_assigned_coordinate<NNC_Polyhedron>);
END_MAIN
