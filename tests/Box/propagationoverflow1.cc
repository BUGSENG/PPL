/* Test sound Box propagation when finite-format arithmetic overflows.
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

// These controls require coefficients wider than every native FP format.
#if PPL_COEFFICIENT_BITS == 0

namespace {

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  @verifies PPL-SPEC-001020
*/
const Variable A(0);
/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  @verifies PPL-SPEC-001020
*/
const Variable B(1);
/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  @verifies PPL-SPEC-001020
*/
const Variable C(2);

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001020
*/
Coefficient
wide_coefficient() {
  Coefficient value(1);
  value <<= 20000;
  return value;
}

/*!
  \brief The independent oracle is the exact rational halfspace intersection.
    No best-box promise is imposed: every feasible point must survive, and a
    refinement must not enlarge its finite input box.  Each case also
    requires a nonempty exact intersection, avoiding a vacuous containment
    oracle.
  \param constraint Constraint supplied to the independent model or
    operation.
  \param shape Geometric receiver or independently expected shape.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
sound_refinement(const Constraint& constraint, unsigned shape = 0) {
  Rational_Box input(3);
  input.add_constraint(A >= -2);
  input.add_constraint(A <= 2);
  input.add_constraint(B >= -1);
  input.add_constraint(B <= 1);
  input.add_constraint(C >= -1);
  input.add_constraint(C <= 1);
  if (shape == 1) {
    input.add_constraint(B == 0);
  } else if (shape == 2) {
    input.add_constraint(B >= 0);
    input.add_constraint(C <= 0);
  }
  NNC_Polyhedron exact(input);
  exact.add_constraint(constraint);
  if (exact.is_empty()) {
    return false;
  }
  TBox actual(input);
  actual.propagate_constraint(constraint);
  if (!actual.OK() || actual.space_dimension() != 3 || actual.is_empty()) {
    return false;
  }
  const NNC_Polyhedron result(actual);
  const bool sound = result.contains(exact);
  const bool reductive = NNC_Polyhedron(input).contains(result);
  if (!sound || !reductive) {
    print_constraints(actual, "finite-format propagation result");
    print_constraints(exact, "exact feasible halfspace intersection");
  }
  return sound && reductive;
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
huge_positive_pivot_lower_bound_is_sound() {
  return sound_refinement(wide_coefficient() * A + B + C >= 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
huge_negative_pivot_upper_bound_is_sound() {
  return sound_refinement(-wide_coefficient() * A + B + C >= 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
huge_positive_pivot_strict_lower_bound_is_sound() {
  return sound_refinement(wide_coefficient() * A + B + C > 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
huge_negative_pivot_strict_upper_bound_is_sound() {
  return sound_refinement(-wide_coefficient() * A + B + C > 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
huge_positive_donor_lower_contribution_is_sound() {
  return sound_refinement(A + wide_coefficient() * B + C >= 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
huge_negative_donor_upper_contribution_is_sound() {
  return sound_refinement(A - wide_coefficient() * B + C >= 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
huge_positive_donor_upper_contribution_is_sound() {
  return sound_refinement(A + wide_coefficient() * B + C <= 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
huge_negative_donor_lower_contribution_is_sound() {
  return sound_refinement(A - wide_coefficient() * B + C <= 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
opposing_huge_coefficients_preserve_the_exact_feasible_set() {
  const Coefficient wide(wide_coefficient());
  return sound_refinement(wide * A - wide * B + C >= 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
huge_coefficient_on_a_fixed_zero_donor_preserves_feasible_points() {
  return sound_refinement(A + wide_coefficient() * B + C >= 1, 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
negative_huge_coefficient_on_zero_preserves_feasible_points() {
  return sound_refinement(A - wide_coefficient() * B + C <= 1, 1);
}

/*!
  \brief Compare overflow-sensitive box propagation with exact feasible
    points.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001020
*/
bool
opposite_one_sided_donor_bounds_remain_sound_after_overflow() {
  return sound_refinement(A - wide_coefficient() * B + C >= -1, 2);
}

} // namespace

BEGIN_MAIN
DO_TEST(huge_positive_pivot_lower_bound_is_sound);
DO_TEST(huge_negative_pivot_upper_bound_is_sound);
DO_TEST(huge_positive_pivot_strict_lower_bound_is_sound);
DO_TEST(huge_negative_pivot_strict_upper_bound_is_sound);
DO_TEST(huge_positive_donor_lower_contribution_is_sound);
DO_TEST(huge_negative_donor_upper_contribution_is_sound);
DO_TEST(huge_positive_donor_upper_contribution_is_sound);
DO_TEST(huge_negative_donor_lower_contribution_is_sound);
DO_TEST(opposing_huge_coefficients_preserve_the_exact_feasible_set);
DO_TEST(huge_coefficient_on_a_fixed_zero_donor_preserves_feasible_points);
DO_TEST(negative_huge_coefficient_on_zero_preserves_feasible_points);
DO_TEST(opposite_one_sided_donor_bounds_remain_sound_after_overflow);
END_MAIN

#else

int
main() {
  return 77;
}

#endif // PPL_COEFFICIENT_BITS == 0
