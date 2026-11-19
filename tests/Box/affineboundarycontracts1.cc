/* Test Box affine transformation boundaries with literal geometric oracles.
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
  \brief Check exact box affine boundary images and preimages.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
const Variable A(0);
/*!
  \brief Check exact box affine boundary images and preimages.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
const Variable B(1);
/*!
  \brief Check exact box affine boundary images and preimages.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
const Variable C(2);

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
Rational_Box
strip() {
  Rational_Box result(3);
  result.add_constraint(A > -2);
  result.add_constraint(A <= 4);
  result.add_constraint(B == 7);
  result.add_constraint(C == -3);
  return result;
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
Rational_Box
unchanged_axes() {
  Rational_Box result(3);
  result.add_constraint(B == 7);
  result.add_constraint(C == -3);
  return result;
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \param actual Observed value to compare with the independent expectation.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
bool
matches(const TBox& actual, const Rational_Box& expected) {
  const bool equal = actual.OK() && actual.space_dimension() == 3 &&
                     NNC_Polyhedron(actual) == NNC_Polyhedron(expected);
  if (!equal) {
    print_constraints(actual, "actual affine boundary result");
    print_constraints(expected, "expected affine boundary result");
  }
  return equal;
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
equality_preimage_translates_open_and_closed_endpoints() {
  TBox actual(strip());
  actual.generalized_affine_preimage(A, EQUAL, 2 * A + 2, 2);
  Rational_Box expected(unchanged_axes());
  expected.add_constraint(A > -3);
  expected.add_constraint(A <= 3);
  return matches(actual, expected);
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
equality_preimage_reverses_openness_with_negative_numerator() {
  TBox actual(strip());
  actual.generalized_affine_preimage(A, EQUAL, -2 * A + 2, 2);
  Rational_Box expected(unchanged_axes());
  expected.add_constraint(A >= -3);
  expected.add_constraint(A < 3);
  return matches(actual, expected);
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
equality_preimage_reverses_openness_with_negative_denominator() {
  TBox actual(strip());
  actual.generalized_affine_preimage(A, EQUAL, 2 * A + 2, -2);
  Rational_Box expected(unchanged_axes());
  expected.add_constraint(A >= -5);
  expected.add_constraint(A < 1);
  return matches(actual, expected);
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
equality_preimage_projects_a_different_coordinate_soundly() {
  TBox actual(3);
  actual.add_constraint(A >= 1);
  actual.add_constraint(A <= 3);
  actual.add_constraint(B >= -4);
  actual.add_constraint(B <= 4);
  actual.add_constraint(C == -3);
  actual.generalized_affine_preimage(A, EQUAL, 2 * B, 2);
  NNC_Polyhedron exact(3);
  exact.add_constraint(B >= 1);
  exact.add_constraint(B <= 3);
  exact.add_constraint(C == -3);
  NNC_Polyhedron frame(3);
  frame.add_constraint(B >= -4);
  frame.add_constraint(B <= 4);
  frame.add_constraint(C == -3);
  // Existentially eliminating old A transfers the old A bounds to B.  The
  // Box operation may approximate that transfer, but must preserve all exact
  // preimage points and may not enlarge an unchanged coordinate.
  const NNC_Polyhedron result(actual);
  return actual.OK() && actual.space_dimension() == 3 &&
         result.contains(exact) && frame.contains(result);
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
equality_preimage_of_an_attained_constant_forgets_old_coordinate() {
  TBox actual(strip());
  actual.generalized_affine_preimage(A, EQUAL, Linear_Expression(4), 2);
  return matches(actual, unchanged_axes());
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
equality_preimage_rejects_a_constant_at_an_excluded_endpoint() {
  TBox actual(strip());
  actual.generalized_affine_preimage(A, EQUAL, Linear_Expression(-4), 2);
  return matches(actual, Rational_Box(3, EMPTY));
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
equality_preimage_preserves_empty_sets() {
  TBox actual(3, EMPTY);
  actual.generalized_affine_preimage(A, EQUAL, -2 * A + B, -2);
  return matches(actual, Rational_Box(3, EMPTY));
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001027
*/
bool
bounded_image_preserves_empty_sets() {
  TBox actual(3, EMPTY);
  actual.bounded_affine_image(A, A - 1, A + 1);
  return matches(actual, Rational_Box(3, EMPTY));
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
bounded_preimage_preserves_empty_sets() {
  TBox actual(3, EMPTY);
  actual.bounded_affine_preimage(A, A - 1, A + 1);
  return matches(actual, Rational_Box(3, EMPTY));
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001024
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
*/
Rational_Box
closed_window(int lower, int upper) {
  Rational_Box result(unchanged_axes());
  result.add_constraint(A >= lower);
  result.add_constraint(A <= upper);
  return result;
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001027
*/
bool
bounded_image_adds_a_closed_error_window() {
  TBox actual(closed_window(0, 4));
  actual.bounded_affine_image(A, A - 1, A + 1);
  return matches(actual, closed_window(-1, 5));
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001027
*/
bool
bounded_image_reflects_a_negative_denominator_window() {
  TBox actual(closed_window(0, 4));
  actual.bounded_affine_image(A, A + 2, A - 2, -2);
  return matches(actual, closed_window(-3, 1));
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
bounded_preimage_adds_a_closed_error_window() {
  TBox actual(closed_window(1, 3));
  actual.bounded_affine_preimage(A, A - 1, A + 1);
  return matches(actual, closed_window(0, 4));
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
bounded_preimage_preserves_open_extreme_witnesses() {
  Rational_Box source(unchanged_axes());
  source.add_constraint(A > 1);
  source.add_constraint(A < 3);
  TBox actual(source);
  actual.bounded_affine_preimage(A, A - 1, A + 1);
  Rational_Box expected(unchanged_axes());
  expected.add_constraint(A > 0);
  expected.add_constraint(A < 4);
  return matches(actual, expected);
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
bounded_preimage_reflects_a_negative_denominator_window() {
  TBox actual(closed_window(1, 3));
  actual.bounded_affine_preimage(A, A + 2, A - 2, -2);
  return matches(actual, closed_window(-8, 0));
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001027
*/
bool
bounded_image_of_an_inconsistent_window_is_empty() {
  TBox actual(closed_window(1, 3));
  actual.bounded_affine_image(A, A + 3, A + 1);
  return matches(actual, Rational_Box(3, EMPTY));
}

/*!
  \brief Check exact box affine boundary images and preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
bounded_preimage_of_an_inconsistent_window_is_empty() {
  TBox actual(closed_window(1, 3));
  actual.bounded_affine_preimage(A, A + 3, A + 1);
  return matches(actual, Rational_Box(3, EMPTY));
}

} // namespace

BEGIN_MAIN
DO_TEST(equality_preimage_translates_open_and_closed_endpoints);
DO_TEST(equality_preimage_reverses_openness_with_negative_numerator);
DO_TEST(equality_preimage_reverses_openness_with_negative_denominator);
DO_TEST(equality_preimage_projects_a_different_coordinate_soundly);
DO_TEST(equality_preimage_of_an_attained_constant_forgets_old_coordinate);
DO_TEST(equality_preimage_rejects_a_constant_at_an_excluded_endpoint);
DO_TEST(equality_preimage_preserves_empty_sets);
DO_TEST(bounded_image_preserves_empty_sets);
DO_TEST(bounded_preimage_preserves_empty_sets);
DO_TEST(bounded_image_adds_a_closed_error_window);
DO_TEST(bounded_image_reflects_a_negative_denominator_window);
DO_TEST(bounded_preimage_adds_a_closed_error_window);
DO_TEST(bounded_preimage_preserves_open_extreme_witnesses);
DO_TEST(bounded_preimage_reflects_a_negative_denominator_window);
DO_TEST(bounded_image_of_an_inconsistent_window_is_empty);
DO_TEST(bounded_preimage_of_an_inconsistent_window_is_empty);
END_MAIN
