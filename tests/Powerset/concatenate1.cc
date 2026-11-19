/* Test powerset Cartesian products and time elapse.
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

// Powerset of polyhedra: concatenate_assign().
/*!
 * @verifies PPL-SPEC-001390
 * @verifies PPL-SPEC-001423
 */
bool
self_concatenate_polyhedral_disjunction() {
  Variable x(0);
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  c_ps.add_disjunct(C_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);
  c_ps.add_disjunct(C_Polyhedron(cs));

  c_ps.concatenate_assign(c_ps);

  return c_ps.OK();
}

// Powerset of boxes: concatenate_assign().
/*!
 * @verifies PPL-SPEC-001390
 * @verifies PPL-SPEC-001423
 */
bool
self_concatenate_box_disjunction() {
  Variable x(0);
  Pointset_Powerset<TBox> pps_box(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  pps_box.add_disjunct(TBox(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);
  pps_box.add_disjunct(TBox(cs));

  pps_box.concatenate_assign(pps_box);

  return pps_box.OK();
}

/*!
  @verifies PPL-SPEC-001390
  @verifies PPL-SPEC-001423
*/
using NNC_Powerset = Pointset_Powerset<NNC_Polyhedron>;

/*!
  @verifies PPL-SPEC-001390
  @verifies PPL-SPEC-001423
*/
NNC_Polyhedron
singleton(dimension_type dimension, const Linear_Expression& coordinates,
          int divisor = 1) {
  NNC_Polyhedron result(dimension, EMPTY);
  result.add_generator(point(coordinates, divisor));
  return result;
}

/*!
  @verifies PPL-SPEC-001390
  @verifies PPL-SPEC-001423
*/
bool
matches(const NNC_Powerset& actual, const NNC_Powerset& expected) {
  const bool ok = actual.space_dimension() == expected.space_dimension()
    && actual.geometrically_equals(expected) && actual.OK() && expected.OK();
  if (!ok) {
    nout << "*** powerset result ***\n";
    actual.ascii_dump(nout);
    nout << "\n*** independent literal oracle ***\n";
    expected.ascii_dump(nout);
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001390
  @verifies PPL-SPEC-001423
*/
bool
has_point(const NNC_Powerset& set, const Linear_Expression& coordinates,
          int divisor = 1) {
  return set.relation_with(point(coordinates, divisor))
    .implies(Poly_Gen_Relation::subsumes());
}

/*!
 * @verifies PPL-SPEC-001390
 * @verifies PPL-SPEC-001423
 */
bool
cartesian_product_preserves_four_rational_point_pairs() {
  const Variable A(0), B(1);
  NNC_Powerset left(1, EMPTY), right(1, EMPTY), expected(2, EMPTY);
  left.add_disjunct(singleton(1, A, 2));
  left.add_disjunct(singleton(1, 3*A, 2));
  right.add_disjunct(singleton(1, -A, 3));
  right.add_disjunct(singleton(1, 2*A, 3));
  expected.add_disjunct(singleton(2, 3*A - 2*B, 6));
  expected.add_disjunct(singleton(2, 3*A + 4*B, 6));
  expected.add_disjunct(singleton(2, 9*A - 2*B, 6));
  expected.add_disjunct(singleton(2, 9*A + 4*B, 6));
  const NNC_Powerset saved_left(left), saved_right(right);
  NNC_Powerset actual(left);
  actual.concatenate_assign(right);
  // The Cartesian product has exactly the four ordered pairs, not
  // their rectangular hull; (1,0) is in that hull but not the product.
  return matches(actual, expected) && !has_point(actual, A)
    && matches(left, saved_left) && matches(right, saved_right);
}

/*!
 * @verifies PPL-SPEC-001390
 * @verifies PPL-SPEC-001423
 */
bool
self_product_preserves_open_and_closed_interval_faces() {
  const Variable A(0), B(1);
  NNC_Polyhedron open(1), closed(1);
  open.add_constraint(A > 0);
  open.add_constraint(A < 1);
  closed.add_constraint(A >= 2);
  closed.add_constraint(A <= 3);
  NNC_Powerset source(1, EMPTY), expected(2, EMPTY);
  source.add_disjunct(open);
  source.add_disjunct(closed);
  for (bool left_open : {false, true}) {
    for (bool right_open : {false, true}) {
      NNC_Polyhedron rectangle(2);
      rectangle.add_constraint(left_open ? A > 0 : A >= 2);
      rectangle.add_constraint(left_open ? A < 1 : A <= 3);
      rectangle.add_constraint(right_open ? B > 0 : B >= 2);
      rectangle.add_constraint(right_open ? B < 1 : B <= 3);
      expected.add_disjunct(rectangle);
    }
  }
  const NNC_Powerset saved(source);
  NNC_Powerset actual(source);
  actual.concatenate_assign(actual);
  return matches(actual, expected) && has_point(actual, A + 5*B, 2)
    && !has_point(actual, 2*A + B, 2) && matches(source, saved);
}

/*!
 * @verifies PPL-SPEC-001390
 * @verifies PPL-SPEC-001423
 */
bool
zero_dimensional_cartesian_unit_and_empty_annihilators() {
  const Variable A(0), B(1);
  NNC_Polyhedron slanted(2);
  slanted.add_constraint(B == 2*A + 1);
  slanted.add_constraint(A > -1);
  slanted.add_constraint(A <= 2);
  const NNC_Powerset source(slanted), saved(source);
  const NNC_Powerset unit(0), zero(0, EMPTY), empty_three(3, EMPTY);
  NNC_Powerset right_unit(source), left_unit(unit);
  right_unit.concatenate_assign(unit);
  left_unit.concatenate_assign(source);
  if (!matches(right_unit, source) || !matches(left_unit, source))
    return false;
  NNC_Powerset right_zero(source), left_zero(zero);
  right_zero.concatenate_assign(zero);
  left_zero.concatenate_assign(source);
  NNC_Powerset right_empty(source), left_empty(empty_three);
  right_empty.concatenate_assign(empty_three);
  left_empty.concatenate_assign(source);
  return matches(right_zero, NNC_Powerset(2, EMPTY))
    && matches(left_zero, NNC_Powerset(2, EMPTY))
    && matches(right_empty, NNC_Powerset(5, EMPTY))
    && matches(left_empty, NNC_Powerset(5, EMPTY)) && matches(source, saved);
}

/*!
  \brief Check disjunctive velocities preserve two rays instead of their
  cone.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001423
  @verifies PPL-SPEC-001424
*/
bool
disjunctive_velocities_preserve_two_rays_instead_of_their_cone() {
  const Variable A(0), B(1);
  const NNC_Powerset source(singleton(2, 0*A));
  NNC_Powerset rates(2, EMPTY), expected(2, EMPTY);
  rates.add_disjunct(singleton(2, A));
  rates.add_disjunct(singleton(2, B));
  NNC_Polyhedron horizontal(2), vertical(2);
  horizontal.add_constraint(A >= 0);
  horizontal.add_constraint(B == 0);
  vertical.add_constraint(A == 0);
  vertical.add_constraint(B >= 0);
  expected.add_disjunct(horizontal);
  expected.add_disjunct(vertical);
  const NNC_Powerset saved_rates(rates);
  NNC_Powerset actual(source);
  actual.time_elapse_assign(rates);
  if (!matches(actual, expected) || has_point(actual, A + B)
      || !matches(rates, saved_rates))
    return false;
  // Replacing the two velocity choices by the segment between them
  // genuinely gives the whole quadrant, including (1,1).
  NNC_Polyhedron segment(2), quadrant(2);
  segment.add_constraint(A >= 0);
  segment.add_constraint(B >= 0);
  segment.add_constraint(A + B == 1);
  quadrant.add_constraint(A >= 0);
  quadrant.add_constraint(B >= 0);
  NNC_Powerset convex_rates(segment), convex_actual(source);
  convex_actual.time_elapse_assign(convex_rates);
  return matches(convex_actual, NNC_Powerset(quadrant))
    && has_point(convex_actual, A + B);
}

/*!
  \brief Check disjoint initial states retain two parallel time elapse rays.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001423
  @verifies PPL-SPEC-001424
*/
bool
disjoint_initial_states_retain_two_parallel_time_elapse_rays() {
  const Variable A(0), B(1);
  NNC_Powerset source(2, EMPTY), expected(2, EMPTY);
  source.add_disjunct(singleton(2, 0*A));
  source.add_disjunct(singleton(2, A + B));
  const NNC_Powerset rates(singleton(2, A - B));
  const NNC_Powerset saved_source(source), saved_rates(rates);
  NNC_Polyhedron first(2), second(2);
  first.add_constraint(A + B == 0);
  first.add_constraint(A >= 0);
  second.add_constraint(A + B == 2);
  second.add_constraint(A >= 1);
  expected.add_disjunct(first);
  expected.add_disjunct(second);
  NNC_Powerset actual(source);
  actual.time_elapse_assign(rates);
  // Time t>=0 yields (t,-t) or (1+t,1-t), never (1,0).
  return matches(actual, expected) && !has_point(actual, A)
    && matches(source, saved_source) && matches(rates, saved_rates);
}

/*!
  \brief Check zero velocity is identity and empty velocities annihilate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001423
  @verifies PPL-SPEC-001424
*/
bool
zero_velocity_is_identity_and_empty_velocities_annihilate() {
  const Variable A(0), B(1);
  NNC_Powerset source(2, EMPTY);
  source.add_disjunct(singleton(2, A, 2));
  source.add_disjunct(singleton(2, 2*B, 3));
  const NNC_Powerset saved_source(source), still(singleton(2, 0*A));
  const NNC_Powerset empty_rates(2, EMPTY);
  NNC_Powerset actual(source), empty_result(source);
  actual.time_elapse_assign(still);
  empty_result.time_elapse_assign(empty_rates);
  if (!matches(actual, source)
      || !matches(empty_result, NNC_Powerset(2, EMPTY)))
    return false;
  // There is one zero-dimensional state/rate tuple. Removing either
  // operand leaves no existential pair, even when elapsed time is zero.
  const NNC_Powerset unit(0), zero(0, EMPTY);
  NNC_Powerset unit_unit(unit), unit_zero(unit), zero_unit(zero);
  unit_unit.time_elapse_assign(unit);
  unit_zero.time_elapse_assign(zero);
  zero_unit.time_elapse_assign(unit);
  return matches(unit_unit, unit) && matches(unit_zero, zero)
    && matches(zero_unit, zero) && matches(source, saved_source);
}

} // namespace

BEGIN_MAIN
  DO_TEST(self_concatenate_polyhedral_disjunction);
  DO_TEST(self_concatenate_box_disjunction);
  DO_TEST(cartesian_product_preserves_four_rational_point_pairs);
  DO_TEST(self_product_preserves_open_and_closed_interval_faces);
  DO_TEST(zero_dimensional_cartesian_unit_and_empty_annihilators);
  DO_TEST(disjunctive_velocities_preserve_two_rays_instead_of_their_cone);
  DO_TEST(disjoint_initial_states_retain_two_parallel_time_elapse_rays);
  DO_TEST(zero_velocity_is_identity_and_empty_velocities_annihilate);
END_MAIN
