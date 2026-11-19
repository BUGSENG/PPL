/* Test exact finite Box preimage histories with nonzero target coefficients.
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

/*!
  \brief Check affine box preimages against exact finite witness sets.
  \param actual Observed value to compare with the independent expectation.
  \param dimension Ambient dimension of the independent geometric model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001028
*/
bool
empty_result(const Rational_Box& actual, dimension_type dimension) {
  print_constraints(actual, "*** exact empty preimage ***");
  return actual.space_dimension() == dimension && actual.is_empty() &&
         actual.OK();
}

/*!
  \brief Check affine box preimages against exact finite witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001028
*/
bool
positive_slopes_have_incompatible_finite_requirements() {
  const Variable A(0), B(1);
  Rational_Box actual(2);
  actual.add_constraint(A >= 0);
  actual.add_constraint(A <= 1);
  actual.add_constraint(B >= -2);
  actual.add_constraint(B <= 3);
  // A successor t in [0,1] with 2*A+2 <= t <= A-2 requires
  // A <= -1/2 and A >= 2, so no predecessor exists.
  actual.bounded_affine_preimage(A, 2 * A + 2, A - 2);
  return empty_result(actual, 2);
}

/*!
  \brief Check affine box preimages against exact finite witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001028
*/
bool
negative_slopes_reverse_both_incompatible_requirements() {
  const Variable A(1), B(0);
  Rational_Box actual(2);
  actual.add_constraint(A >= 0);
  actual.add_constraint(A <= 1);
  actual.add_constraint(B == 3);
  // -2*A+2 <= t <= -A-2 and 0 <= t <= 1 require
  // A >= 1/2 and A <= -2. Both target coefficients are negative.
  actual.bounded_affine_preimage(A, -2 * A + 2, -A - 2);
  return empty_result(actual, 2);
}

/*!
  \brief Check affine box preimages against exact finite witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001028
*/
bool
negative_denominator_preserves_the_empty_relation() {
  const Variable A(0), B(1);
  Rational_Box actual(2);
  actual.add_constraint(A >= 0);
  actual.add_constraint(A <= 1);
  actual.add_constraint(B >= -1);
  actual.add_constraint(B <= 1);
  // Division by -3 gives the same endpoint functions as the first
  // history: [2*A+2,A-2]. This exercises explicit denominator reversal.
  actual.bounded_affine_preimage(A, -6 * A - 6, -3 * A + 6, -3);
  return empty_result(actual, 2);
}

/*!
  \brief Check affine box preimages against exact finite witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001028
*/
bool
open_output_face_removes_the_only_closed_endpoint_witness() {
  const Variable A(0), B(1);
  Rational_Box closed_post(2);
  closed_post.add_constraint(A >= 0);
  closed_post.add_constraint(A <= 1);
  closed_post.add_constraint(B == 4);
  Rational_Box open_post(closed_post);
  open_post.add_constraint(A > 0);
  // 2*A <= t <= A and 0 <= t <= 1 imply A=t=0. Removing
  // the output face t=0 therefore removes every predecessor.
  closed_post.bounded_affine_preimage(A, 2 * A, A);
  open_post.bounded_affine_preimage(A, 2 * A, A);
  Rational_Box expected(2);
  expected.add_constraint(A == 0);
  expected.add_constraint(B == 4);
  return closed_post.OK() && closed_post == expected &&
         empty_result(open_post, 2);
}

/*!
  \brief Check affine box preimages against exact finite witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001028
*/
bool
high_coordinate_open_window_has_exact_rational_preimage() {
  const Variable A(0), B(1), C(2);
  Rational_Box actual(3);
  actual.add_constraint(A == -2);
  actual.add_constraint(B >= 4);
  actual.add_constraint(B < 5);
  actual.add_constraint(3 * C > 1);
  actual.add_constraint(3 * C < 2);
  // [2*C-1/3,C+1/3] meets (1/3,2/3) iff C>0 and C<1/2;
  // the endpoint-order condition C<=2/3 adds no further restriction.
  actual.bounded_affine_preimage(C, 6 * C - 1, 3 * C + 1, 3);
  Rational_Box expected(3);
  expected.add_constraint(A == -2);
  expected.add_constraint(B >= 4);
  expected.add_constraint(B < 5);
  expected.add_constraint(C > 0);
  expected.add_constraint(2 * C < 1);
  print_constraints(actual, "*** rational open-window preimage ***");
  return actual.OK() && actual == expected;
}

/*!
  \brief Check affine box preimages against exact finite witness sets.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001028
*/
bool
equal_nonzero_slopes_preserve_open_rational_translation_bounds() {
  const Variable A(0), B(1);
  Rational_Box actual(2);
  actual.add_constraint(A > 0);
  actual.add_constraint(A < 1);
  actual.add_constraint(2 * B == 1);
  // [A+1/3,A+2/3] intersects (0,1) iff -2/3<A<2/3.
  // The frame coordinate remains exactly 1/2.
  actual.bounded_affine_preimage(A, 3 * A + 1, 3 * A + 2, 3);
  Rational_Box expected(2);
  expected.add_constraint(3 * A > -2);
  expected.add_constraint(3 * A < 2);
  expected.add_constraint(2 * B == 1);
  print_constraints(actual, "*** equal-slope rational preimage ***");
  return actual.OK() && actual == expected;
}

} // namespace

BEGIN_MAIN
DO_TEST(positive_slopes_have_incompatible_finite_requirements);
DO_TEST(negative_slopes_reverse_both_incompatible_requirements);
DO_TEST(negative_denominator_preserves_the_empty_relation);
DO_TEST(open_output_face_removes_the_only_closed_endpoint_witness);
DO_TEST(high_coordinate_open_window_has_exact_rational_preimage);
DO_TEST(equal_nonzero_slopes_preserve_open_rational_translation_bounds);
END_MAIN
