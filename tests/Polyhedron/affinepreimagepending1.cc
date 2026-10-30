/* Test affine preimages while integrating pending constraints.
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

template <typename Domain>
/*!
 * @verifies PPL-SPEC-001347
 */
bool
pending_empty_noninvertible_preimage() {
  const Variable A(0), B(1);
  Domain input(2);
  (void)input.minimized_generators();
  input.add_constraint(A >= 1);
  input.add_constraint(A <= 0);
  input.affine_preimage(A, B + 1);
  return input.is_empty() && input.space_dimension() == 2 && input.OK();
}

template <typename Domain>
/*!
 * @verifies PPL-SPEC-001347
 */
bool
nonempty_noninvertible_preimage_keeps_free_assigned_coordinate() {
  const Variable A(0), B(1);
  Domain input(2);
  (void)input.minimized_generators();
  input.add_constraint(A >= 1);
  input.add_constraint(A <= 2);
  input.affine_preimage(A, B + 1);
  Domain expected(2);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 1);
  return input == expected && input.OK();
}
} // namespace

BEGIN_MAIN
DO_TEST(pending_empty_noninvertible_preimage<C_Polyhedron>);
DO_TEST(pending_empty_noninvertible_preimage<NNC_Polyhedron>);
DO_TEST(nonempty_noninvertible_preimage_keeps_free_assigned_coordinate<
        C_Polyhedron>);
DO_TEST(nonempty_noninvertible_preimage_keeps_free_assigned_coordinate<
        NNC_Polyhedron>);
END_MAIN
