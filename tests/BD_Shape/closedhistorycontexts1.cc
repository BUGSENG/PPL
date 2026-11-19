/* Test BD closed histories, Cartesian products and contextual cycles.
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

/* @verifies PPL-SPEC-001101 */
const Variable A(0);
/* @verifies PPL-SPEC-001101 */
const Variable B(1);
/* @verifies PPL-SPEC-001101 */
const Variable C(2);
/* @verifies PPL-SPEC-001101 */
const Variable D(3);
/* @verifies PPL-SPEC-001101 */
const Variable E(4);

/* @verifies PPL-SPEC-001101 */
bool
literal_shape(const TBD_Shape& actual, const Constraint_System& constraints,
              dimension_type dimension) {
  C_Polyhedron expected(dimension);
  expected.add_constraints(constraints);
  print_constraints(actual, "*** closed-history result ***");
  return actual.OK() && C_Polyhedron(actual) == expected;
}

/*!
  \brief Check reduced assignment owns bounded equality classes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001058
*/
bool
reduced_assignment_owns_bounded_equality_classes() {
  Constraint_System constraints;
  constraints.insert(A - B == 1);
  constraints.insert(C - D == -2);
  constraints.insert(B >= -2);
  constraints.insert(B <= 3);
  constraints.insert(D >= 0);
  constraints.insert(D <= 4);
  TBD_Shape donor(constraints), actual(1, EMPTY);
  donor.minimized_constraints();
  actual = donor;
  donor.unconstrain(A);
  donor.add_constraint(B == 0);
  // Assignment must preserve both the value and reduced-history metadata,
  // independently of subsequent donor mutation.
  if (!literal_shape(actual, constraints, 4)) {
    return false;
  }
  actual.add_constraint(A <= 2);
  constraints.insert(B <= 1);
  return literal_shape(actual, constraints, 4);
}

/*!
  \brief Check reduced assignment owns unbounded difference chain.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001058
*/
bool
reduced_assignment_owns_unbounded_difference_chain() {
  Constraint_System constraints;
  constraints.insert(B - A == 2);
  constraints.insert(C - B == -1);
  constraints.insert(D - C <= 3);
  TBD_Shape actual(2);
  actual.add_constraint(A == 9);
  {
    TBD_Shape donor(5);
    donor.add_constraints(constraints);
    donor.minimized_constraints();
    actual = donor;
  }
  if (!literal_shape(actual, constraints, 5)) {
    return false;
  }
  actual.add_constraint(C <= 4);
  constraints.insert(C <= 4);
  return literal_shape(actual, constraints, 5);
}

/*!
  \brief Check closed product recovers cross block bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001104
*/
bool
closed_product_recovers_cross_block_bounds() {
  TBD_Shape left(1), right(2);
  left.add_constraint(A >= -2);
  left.add_constraint(A <= 3);
  right.add_constraint(B - A == 2);
  right.add_constraint(A >= 4);
  right.add_constraint(A <= 6);
  left.minimized_constraints();
  right.minimized_constraints();
  left.concatenate_assign(right);
  Constraint_System expected;
  expected.insert(A >= -2);
  expected.insert(A <= 3);
  expected.insert(C - B == 2);
  expected.insert(B >= 4);
  expected.insert(B <= 6);
  return literal_shape(left, expected, 3) &&
         C_Polyhedron(left)
           .relation_with(A - B <= -1)
           .implies(Poly_Con_Relation::is_included()) &&
         C_Polyhedron(left)
           .relation_with(B - A <= 8)
           .implies(Poly_Con_Relation::is_included());
}

/*!
  \brief Check closed product preserves free and fixed axes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001104
*/
bool
closed_product_preserves_free_and_fixed_axes() {
  TBD_Shape left(2), right(3);
  left.add_constraint(A - B == -3);
  right.add_constraint(A == 2);
  right.add_constraint(C - B <= 1);
  left.minimized_constraints();
  right.minimized_constraints();
  left.concatenate_assign(right);
  Constraint_System expected;
  expected.insert(A - B == -3);
  expected.insert(C == 2);
  expected.insert(E - D <= 1);
  return literal_shape(left, expected, 5);
}

/* @verifies PPL-SPEC-001101 */
bool
context_result(const Constraint_System& input,
               const Constraint_System& context,
               const Constraint_System& literal_intersection,
               bool empty = false) {
  TBD_Shape actual(4), rhs(4);
  actual.add_constraints(input);
  rhs.add_constraints(context);
  C_Polyhedron before(4), frame(4), expected(4, empty ? EMPTY : UNIVERSE);
  before.add_constraints(input);
  frame.add_constraints(context);
  expected.add_constraints(literal_intersection);
  C_Polyhedron independently_intersected(before);
  independently_intersected.intersection_assign(frame);
  if (independently_intersected != expected) {
    return false;
  }
  const bool result = actual.simplify_using_context_assign(rhs);
  const C_Polyhedron simplified(actual);
  C_Polyhedron intersection(simplified);
  intersection.intersection_assign(frame);
  // No most-general simplification is promised. Check the exact contract:
  // enlargement, identical context intersection and false => empty target.
  return actual.OK() && rhs.OK() && C_Polyhedron(rhs) == frame &&
         simplified.contains(before) && intersection == expected &&
         (result || expected.is_empty());
}

/*!
  \brief Check context supplies one bounded equality class.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001101
*/
bool
context_supplies_one_bounded_equality_class() {
  Constraint_System input, context;
  input.insert(A - B == 1);
  input.insert(C - D == 2);
  input.insert(B >= 0);
  input.insert(B <= 4);
  input.insert(D >= -2);
  input.insert(D <= 3);
  context.insert(A >= 1);
  context.insert(A <= 5);
  context.insert(C - D == 2);
  return context_result(input, context, input);
}

/*!
  \brief Check contextual difference cycle proves empty intersection.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001101
*/
bool
contextual_difference_cycle_proves_empty_intersection() {
  Constraint_System input, context, empty;
  input.insert(A - B <= 1);
  input.insert(B - C <= 2);
  input.insert(A >= 0);
  input.insert(C <= 4);
  context.insert(C - A <= -4);
  // Summing the three cycle edges gives 0<=-1.
  return context_result(input, context, empty, true);
}

/*!
  \brief Check unary context fixes an entire difference class.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001101
*/
bool
unary_context_fixes_an_entire_difference_class() {
  Constraint_System input, context, expected;
  input.insert(A - B == 2);
  input.insert(B - C == -1);
  input.insert(C >= -1);
  input.insert(C <= 2);
  context.insert(A == 1);
  expected.insert(A == 1);
  expected.insert(B == -1);
  expected.insert(C == 0);
  return context_result(input, context, expected);
}

/*!
  \brief Check bounded context tightens a nonleader coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001101
*/
bool
bounded_context_tightens_a_nonleader_coordinate() {
  Constraint_System input, context, expected;
  input.insert(A == 1);
  input.insert(B - C == 2);
  input.insert(C >= -1);
  input.insert(C <= 3);
  context.insert(B >= 0);
  context.insert(B <= 2);
  expected.insert(A == 1);
  expected.insert(B - C == 2);
  expected.insert(C >= -1);
  expected.insert(C <= 0);
  return context_result(input, context, expected);
}

} // namespace

BEGIN_MAIN
DO_TEST(reduced_assignment_owns_bounded_equality_classes);
DO_TEST(reduced_assignment_owns_unbounded_difference_chain);
DO_TEST(closed_product_recovers_cross_block_bounds);
DO_TEST(closed_product_preserves_free_and_fixed_axes);
DO_TEST(context_supplies_one_bounded_equality_class);
DO_TEST(contextual_difference_cycle_proves_empty_intersection);
DO_TEST(unary_context_fixes_an_entire_difference_class);
DO_TEST(bounded_context_tightens_a_nonleader_coordinate);
END_MAIN
