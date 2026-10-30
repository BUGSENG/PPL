/* Test wrapping guards on selected and unselected Box dimensions.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <sstream>
#include <string>
#include <initializer_list>

namespace {

/*! @verifies PPL-SPEC-001043 */
bool
wrap_guard_can_mention_an_unwrapped_coordinate() {
  const Variable A(0), B(1);
  TBox value(2);
  value.add_constraint(A == 255);
  value.add_constraint(B == 7);
  const TBox expected(value);
  Constraint_System guard;
  guard.insert(B <= 8);
  value.wrap_assign(Variables_Set(A), BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                    &guard);
  return value.OK() && value == expected;
}

/*! @verifies PPL-SPEC-001043 */
bool
empty_wrap_selection_can_refine_an_existing_coordinate() {
  const Variable A(0), B(1);
  TBox value(2);
  value.add_constraint(A >= 0);
  value.add_constraint(A <= 2);
  value.add_constraint(B == 3);
  Constraint_System guard;
  guard.insert(A <= 1);
  value.wrap_assign(Variables_Set(), BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                    &guard);
  NNC_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 1);
  expected.add_constraint(B == 3);
  return value.OK() && NNC_Polyhedron(value) == expected;
}

/*! @verifies PPL-SPEC-001043 */
bool
wrap_guard_rejects_dimensions_outside_the_box() {
  const Variable A(0), C(2);
  TBox value(2);
  value.add_constraint(A == 1);
  const TBox original(value);
  Constraint_System guard;
  guard.insert(C >= 0);
  bool caught = false;
  try {
    value.wrap_assign(Variables_Set(A), BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                      &guard);
  } catch (const std::invalid_argument&) {
    caught = true;
  }
  return caught && value.OK() && value == original;
}
} // namespace

BEGIN_MAIN
DO_TEST(wrap_guard_can_mention_an_unwrapped_coordinate);
DO_TEST(empty_wrap_selection_can_refine_an_existing_coordinate);
DO_TEST(wrap_guard_rejects_dimensions_outside_the_box);
END_MAIN
