/* Test limited widening function objects with live constraint systems.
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
  @verifies PPL-SPEC-001572
*/
C_Polyhedron
closed_interval(int upper) {
  const Variable A(0);
  Generator_System generators;
  generators.insert(point(0 * A));
  generators.insert(point(upper * A));
  return C_Polyhedron(generators);
}

/*! @verifies PPL-SPEC-001572 */
bool
limited_function_selects_only_bounds_satisfied_by_the_current_interval() {
  const Variable A(0);
  const C_Polyhedron previous = closed_interval(1);
  C_Polyhedron current = closed_interval(2);
  Constraint_System limits;
  limits.insert(A <= 10);
  limits.insert(A <= 1);
  const auto widen =
    widen_fun_ref(&Polyhedron::limited_H79_extrapolation_assign, limits);
  widen(current, previous);
  // The stable lower facet is A>=0; A<=1 is not valid for current.
  return current.OK() && current == closed_interval(10) &&
         previous == closed_interval(1);
}

/*! @verifies PPL-SPEC-001572 */
bool
copied_function_objects_borrow_the_same_live_limiting_system() {
  const Variable A(0);
  Constraint_System limits;
  limits.insert(A <= 10);
  const Limited_Widening_Function<Polyhedron, Constraint_System> widen(
    &Polyhedron::limited_H79_extrapolation_assign, limits);
  const auto copied = widen;
  const C_Polyhedron previous = closed_interval(1);
  C_Polyhedron first = closed_interval(2);
  copied(first, previous);
  if (first != closed_interval(10)) {
    return false;
  }
  // Both objects retain a reference to this same living object.
  limits.clear();
  limits.insert(A <= 7);
  C_Polyhedron second = closed_interval(2);
  C_Polyhedron third = closed_interval(3);
  widen(second, previous);
  copied(third, previous);
  return second.OK() && third.OK() && second == closed_interval(7) &&
         third == closed_interval(7);
}

/*! @verifies PPL-SPEC-001572 */
bool
function_objects_forward_the_same_delay_token_budget() {
  const Variable A(0);
  Constraint_System limits;
  limits.insert(A <= 10);
  const auto widen =
    widen_fun_ref(&Polyhedron::limited_H79_extrapolation_assign, limits);
  unsigned tokens = 2;
  C_Polyhedron previous = closed_interval(1);
  for (int upper = 2; upper <= 4; ++upper) {
    C_Polyhedron current = closed_interval(upper);
    widen(current, previous, &tokens);
    const unsigned expected_tokens = upper == 2 ? 1 : 0;
    const int expected_upper = upper < 4 ? upper : 10;
    if (tokens != expected_tokens || !current.OK() ||
        current != closed_interval(expected_upper)) {
      return false;
    }
    previous = current;
  }
  return true;
}

/*! @verifies PPL-SPEC-001572 */
bool
strict_limits_are_forwarded_to_nnc_widening() {
  const Variable A(0);
  const NNC_Polyhedron previous(closed_interval(1));
  NNC_Polyhedron current(closed_interval(2));
  Constraint_System limits;
  limits.insert(A < 5);
  const auto widen =
    widen_fun_ref(&Polyhedron::limited_H79_extrapolation_assign, limits);
  widen(current, previous);
  Generator_System generators;
  generators.insert(point(0 * A));
  generators.insert(closure_point(5 * A));
  const NNC_Polyhedron expected(generators);
  return current.OK() && current == expected &&
         current.relation_with(point(0 * A))
           .implies(Poly_Gen_Relation::subsumes()) &&
         !current.relation_with(point(5 * A))
            .implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001572
*/
C_Polyhedron
triangle(int upper) {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(0 * B));
  generators.insert(point(upper * A));
  generators.insert(point(upper * A + upper * B));
  return C_Polyhedron(generators);
}

/*! @verifies PPL-SPEC-001572 */
bool
limited_widening_preserves_stable_relational_facets() {
  const Variable A(0), B(1);
  const C_Polyhedron previous = triangle(1);
  C_Polyhedron current = triangle(2);
  Constraint_System limits;
  limits.insert(A <= 5);
  limits.insert(B <= 5);
  const auto widen =
    widen_fun_ref(&Polyhedron::limited_H79_extrapolation_assign, limits);
  widen(current, previous);
  // Stable facets B>=0 and B<=A plus A<=5 yield these three vertices.
  return current.OK() && current == triangle(5) &&
         current.relation_with(point(5 * A + 5 * B))
           .implies(Poly_Gen_Relation::subsumes()) &&
         !current.relation_with(point(3 * A + 4 * B))
            .implies(Poly_Gen_Relation::subsumes());
}

/*! @verifies PPL-SPEC-001572 */
bool
empty_limits_and_bottom_histories_keep_the_documented_results() {
  const Variable A(0);
  Constraint_System limits;
  const auto widen =
    widen_fun_ref(&Polyhedron::limited_H79_extrapolation_assign, limits);
  const C_Polyhedron previous = closed_interval(1);
  C_Polyhedron current = closed_interval(2);
  widen(current, previous);
  Generator_System ray_generators;
  ray_generators.insert(point(0 * A));
  ray_generators.insert(ray(A));
  const C_Polyhedron expected(ray_generators);
  if (!current.OK() || current != expected) {
    return false;
  }
  limits.insert(A <= 10);
  const C_Polyhedron bottom(1, EMPTY);
  C_Polyhedron from_bottom = closed_interval(2);
  widen(from_bottom, bottom);
  C_Polyhedron empty(1, EMPTY);
  widen(empty, bottom);
  Constraint_System scalar_limits;
  scalar_limits.insert(Linear_Expression(1) >= 0);
  const auto scalar_widen = widen_fun_ref(
    &Polyhedron::limited_H79_extrapolation_assign, scalar_limits);
  const C_Polyhedron scalar_previous(0, UNIVERSE);
  C_Polyhedron scalar_current(0, UNIVERSE);
  scalar_widen(scalar_current, scalar_previous);
  return from_bottom == closed_interval(2) && empty.is_empty() &&
         empty.OK() && scalar_current.is_universe() && scalar_current.OK();
}

} // namespace

BEGIN_MAIN
DO_TEST(
  limited_function_selects_only_bounds_satisfied_by_the_current_interval);
DO_TEST(copied_function_objects_borrow_the_same_live_limiting_system);
DO_TEST(function_objects_forward_the_same_delay_token_budget);
DO_TEST(strict_limits_are_forwarded_to_nnc_widening);
DO_TEST(limited_widening_preserves_stable_relational_facets);
DO_TEST(empty_limits_and_bottom_histories_keep_the_documented_results);
END_MAIN
