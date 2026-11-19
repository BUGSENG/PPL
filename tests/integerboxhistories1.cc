/* Test integer-endpoint Box ownership, hull and transformation histories.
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
#include "Integer_Interval.hh"
#include <initializer_list>
#include <stdexcept>

namespace {

/*!
  \brief Check integral box value histories against exact coordinate models.
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000954
  @verifies PPL-SPEC-001021
*/
using Integral_Box = Box<Integer_Interval>;
/*!
  \brief Check integral box value histories against exact coordinate models.
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000954
  @verifies PPL-SPEC-001021
*/
const Variable A(0);
/*!
  \brief Check integral box value histories against exact coordinate models.
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000954
  @verifies PPL-SPEC-001021
*/
const Variable B(1);
/*!
  \brief Check integral box value histories against exact coordinate models.
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000954
  @verifies PPL-SPEC-001021
*/
const Variable C(2);

/*!
  \brief Check integral box value histories against exact coordinate models.
  \param dimension Ambient dimension of the independent geometric model.
  \param constraints Constraint system supplied to the independent model or
    operation.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000954
  @verifies PPL-SPEC-001021
*/
Integral_Box
integer_box(dimension_type dimension,
            std::initializer_list<Constraint> constraints) {
  Integral_Box result(dimension);
  for (const Constraint& constraint : constraints) {
    result.add_constraint(constraint);
  }
  return result;
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \param dimension Ambient dimension of the independent geometric model.
  \param constraints Constraint system supplied to the independent model or
    operation.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000954
  @verifies PPL-SPEC-001021
*/
Rational_Box
rational_box(dimension_type dimension,
             std::initializer_list<Constraint> constraints) {
  Rational_Box result(dimension);
  for (const Constraint& constraint : constraints) {
    result.add_constraint(constraint);
  }
  return result;
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \param actual Observed value to compare with the independent expectation.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000953
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000954
  @verifies PPL-SPEC-001021
*/
bool
matches(const Integral_Box& actual, const Rational_Box& expected) {
  return actual.OK() &&
         actual.space_dimension() == expected.space_dimension() &&
         Rational_Box(actual) == expected;
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000977
*/
bool
finite_union_has_the_literal_coordinate_hull_and_independent_owners() {
  Integral_Box actual = integer_box(2, {A >= -3, A <= -1, B >= 2, B <= 4});
  const Integral_Box other =
    integer_box(2, {A >= 2, A <= 5, B >= -2, B <= 3});
  const Integral_Box old(actual);
  actual.upper_bound_assign(other);
  const Rational_Box expected =
    rational_box(2, {A >= -3, A <= 5, B >= -2, B <= 4});
  if (!matches(actual, expected) ||
      !matches(other, rational_box(2, {A >= 2, A <= 5, B >= -2, B <= 3})) ||
      !matches(old, rational_box(2, {A >= -3, A <= -1, B >= 2, B <= 4}))) {
    return false;
  }
  actual.add_constraint(A <= 0);
  return matches(actual,
                 rational_box(2, {A >= -3, A <= 0, B >= -2, B <= 4})) &&
         matches(old, rational_box(2, {A >= -3, A <= -1, B >= 2, B <= 4}));
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000953
*/
bool
assignment_transfers_dimensions_and_status_without_sharing_updates() {
  const Integral_Box source =
    integer_box(3, {A == -2, B >= 1, B <= 4, C == 7});
  Integral_Box actual(1, EMPTY);
  if (&(actual = source) != &actual ||
      !matches(actual, rational_box(3, {A == -2, B >= 1, B <= 4, C == 7}))) {
    return false;
  }
  actual.unconstrain(C);
  actual.add_constraint(B <= 2);
  if (!matches(actual, rational_box(3, {A == -2, B >= 1, B <= 2})) ||
      !matches(source, rational_box(3, {A == -2, B >= 1, B <= 4, C == 7}))) {
    return false;
  }
  const Integral_Box empty(2, EMPTY);
  actual = empty;
  if (!matches(actual, Rational_Box(2, EMPTY))) {
    return false;
  }
  const Integral_Box universe(4);
  actual = universe;
  return matches(actual, Rational_Box(4));
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000977
*/
bool
scalar_and_bottom_union_identities_preserve_the_ambient_set() {
  Integral_Box actual(0, EMPTY);
  const Integral_Box scalar(0);
  actual.upper_bound_assign(scalar);
  if (!matches(actual, Rational_Box(0))) {
    return false;
  }
  const Integral_Box scalar_empty(0, EMPTY);
  actual.upper_bound_assign(scalar_empty);
  if (!matches(actual, Rational_Box(0))) {
    return false;
  }
  Integral_Box finite = integer_box(2, {A >= -1, A <= 2, B == 3});
  const Integral_Box empty(2, EMPTY);
  finite.upper_bound_assign(empty);
  if (!matches(finite, rational_box(2, {A >= -1, A <= 2, B == 3}))) {
    return false;
  }
  Integral_Box bottom(2, EMPTY);
  bottom.upper_bound_assign(finite);
  return matches(bottom, rational_box(2, {A >= -1, A <= 2, B == 3}));
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000977
*/
bool
contradictory_intersection_and_latent_bottom_can_rejoin_a_live_box() {
  const Integral_Box left =
    integer_box(2, {A >= -3, A <= -1, B >= 0, B <= 2});
  const Integral_Box right = integer_box(2, {A >= 1, A <= 4, B >= 0, B <= 2});
  Integral_Box actual(left);
  actual.intersection_assign(right);
  if (!matches(actual, Rational_Box(2, EMPTY))) {
    return false;
  }
  actual.upper_bound_assign(right);
  if (!matches(actual, rational_box(2, {A >= 1, A <= 4, B >= 0, B <= 2}))) {
    return false;
  }
  Integral_Box latent(left);
  latent.set_interval(B, Integer_Interval(EMPTY));
  // No semantic query is made before join discovers the empty coordinate.
  latent.upper_bound_assign(right);
  return matches(latent, rational_box(2, {A >= 1, A <= 4, B >= 0, B <= 2})) &&
         matches(left, rational_box(2, {A >= -3, A <= -1, B >= 0, B <= 2}));
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000977
*/
bool
unbounded_union_keeps_exact_finite_sides_and_free_coordinates() {
  Integral_Box actual =
    integer_box(3, {A >= -3, A <= -1, B >= 0, B <= 2, C == 5});
  const Integral_Box other = integer_box(3, {A >= 2, A <= 4, B >= 7});
  actual.upper_bound_assign(other);
  const Rational_Box expected = rational_box(3, {A >= -3, A <= 4, B >= 0});
  if (!matches(actual, expected)) {
    return false;
  }
  actual.intersection_assign(integer_box(3, {A <= 1, B <= 8, C == -4}));
  return matches(actual, rational_box(
                           3, {A >= -3, A <= 1, B >= 0, B <= 8, C == -4})) &&
         matches(other, rational_box(3, {A >= 2, A <= 4, B >= 7}));
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001021
*/
bool
negative_denominator_image_rounds_the_real_hull_outward() {
  Integral_Box actual = integer_box(2, {A >= -2, A <= 4, B >= 1, B <= 3});
  const Integral_Box saved(actual);
  actual.affine_image(A, A - 2 * B + 1, -3);
  // Numerator ranges from -7 to3. Dividing by -3 gives [-1,7/3].
  // Integral boundaries enclose this real interval by [-1,3]; they do not
  // assert that every represented coordinate is an integer.
  return matches(actual,
                 rational_box(2, {A >= -1, A <= 3, B >= 1, B <= 3})) &&
         matches(saved, rational_box(2, {A >= -2, A <= 4, B >= 1, B <= 3}));
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000954
*/
bool
rational_conversion_closes_and_encloses_finite_real_endpoints() {
  const Rational_Box source =
    rational_box(2, {3 * A >= 1, 3 * A <= 7, 2 * B >= -5, 2 * B <= -1});
  const Integral_Box enclosed(source);
  const Rational_Box expected =
    rational_box(2, {A >= 0, A <= 3, B >= -3, B <= 0});
  if (!matches(enclosed, expected)) {
    return false;
  }
  const Rational_Box open = rational_box(2, {A > 0, A < 1, B == 2});
  const Integral_Box closed(open);
  if (!matches(closed, rational_box(2, {A >= 0, A <= 1, B == 2}))) {
    return false;
  }
  // A=1/2 remains represented: integer endpoints do not mean integer-only
  // sets.
  const Rational_Box fractional_point =
    rational_box(2, {2 * A == 1, 2 * B == -1});
  return Rational_Box(enclosed).contains(fractional_point) &&
         source == rational_box(
                     2, {3 * A >= 1, 3 * A <= 7, 2 * B >= -5, 2 * B <= -1});
}

/*!
  \brief Check integral box value histories against exact coordinate models.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000957
  @verifies PPL-SPEC-001016
*/
bool
documented_dimension_and_unsupported_constraint_rejections_are_distinct() {
  unsigned rejected = 0;
  Integral_Box join_receiver(2);
  const Integral_Box wrong_dimension(3);
  try {
    join_receiver.upper_bound_assign(wrong_dimension);
  } catch (const std::invalid_argument&) {
    ++rejected;
  }
  Integral_Box variable_receiver(2);
  try {
    (void) variable_receiver.get_interval(C);
  } catch (const std::invalid_argument&) {
    ++rejected;
  }
  Integral_Box constraint_receiver(2);
  const Constraint outside(C >= 0);
  try {
    constraint_receiver.add_constraint(outside);
  } catch (const std::invalid_argument&) {
    ++rejected;
  }
  Integral_Box unsupported_receiver(2);
  const Constraint non_box(A + B >= 0);
  try {
    unsupported_receiver.add_constraint(non_box);
  } catch (const std::invalid_argument&) {
    ++rejected;
  }
  // Rejected receivers are not queried or reused; only destruction follows.
  const Integral_Box fresh = integer_box(2, {A >= -1, A <= 1, B == 2});
  return rejected == 4 &&
         matches(fresh, rational_box(2, {A >= -1, A <= 1, B == 2}));
}

} // namespace

BEGIN_MAIN
DO_TEST(finite_union_has_the_literal_coordinate_hull_and_independent_owners);
DO_TEST(assignment_transfers_dimensions_and_status_without_sharing_updates);
DO_TEST(scalar_and_bottom_union_identities_preserve_the_ambient_set);
DO_TEST(contradictory_intersection_and_latent_bottom_can_rejoin_a_live_box);
DO_TEST(unbounded_union_keeps_exact_finite_sides_and_free_coordinates);
DO_TEST(negative_denominator_image_rounds_the_real_hull_outward);
DO_TEST(rational_conversion_closes_and_encloses_finite_real_endpoints);
DO_TEST(
  documented_dimension_and_unsupported_constraint_rejections_are_distinct);
END_MAIN
