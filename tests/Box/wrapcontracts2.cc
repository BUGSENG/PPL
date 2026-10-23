/* Test Box wrapping with constant guard constraints.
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
#include <initializer_list>

namespace {

/*! @verifies PPL-SPEC-001043 */
bool
wrapping_selected_coordinates_respects_a_false_constant_guard() {
  const Variable A(0), B(1);
  Constraint_System guard;
  guard.insert(Linear_Expression(0) == 1);
  for (const auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (const auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                               OVERFLOW_IMPOSSIBLE}) {
      TBox actual(2);
      actual.add_constraint(A == 1);
      actual.add_constraint(B == 7);
      actual.wrap_assign(Variables_Set(A), BITS_8, representation, overflow,
                         &guard);
      if (!actual.OK() || actual.space_dimension() != 2 || !actual.is_empty()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001043 */
bool
wrapping_filters_true_constant_guards_before_modular_reduction() {
  const Variable A(0), B(1);
  Constraint_System guard;
  guard.insert(Linear_Expression(0) == 0);
  for (const auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    TBox actual(2);
    // The source value is an interval endpoint, not a library Coefficient:
    // it remains representable in a checked-int8 Coefficient configuration.
    TBox::interval_type source_value;
    source_value.assign(mpq_class(257));
    actual.set_interval(A, source_value);
    actual.add_constraint(B == 7);
    actual.wrap_assign(Variables_Set(A), BITS_8, representation, OVERFLOW_WRAPS,
                       &guard);
    Rational_Box expected(2);
    expected.add_constraint(A == 1);
    expected.add_constraint(B == 7);
    if (!actual.OK() || NNC_Polyhedron(actual) != NNC_Polyhedron(expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001043 */
bool
wrapping_rejects_a_guard_excluding_every_selected_coordinate_value() {
  const Variable A(0), B(1);
  Constraint_System guard;
  guard.insert(A >= 2);
  for (const auto overflow : {OVERFLOW_WRAPS, OVERFLOW_IMPOSSIBLE}) {
    TBox actual(2);
    actual.add_constraint(A == 1);
    actual.add_constraint(B == 7);
    actual.wrap_assign(Variables_Set(A), BITS_8, UNSIGNED, overflow, &guard);
    if (!actual.OK() || actual.space_dimension() != 2 || !actual.is_empty()) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(wrapping_selected_coordinates_respects_a_false_constant_guard);
  DO_TEST(wrapping_filters_true_constant_guards_before_modular_reduction);
  DO_TEST(wrapping_rejects_a_guard_excluding_every_selected_coordinate_value);
END_MAIN
