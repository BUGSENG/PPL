/* Test affine-form contracts and sparse integer normalization.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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

#include <limits>
#include <stdexcept>

namespace {

/* @verifies PPL-SPEC-001029
   @verifies PPL-SPEC-001119
   @verifies PPL-SPEC-001236
   @verifies PPL-SPEC-001377 */
FP_Interval
bounded_interval(int lower, int upper) {
  FP_Interval result(lower);
  result.join_assign(upper);
  return result;
}

/*!
  \brief Check interval affine image with negative coefficient and uncertain
  addend.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001029
*/
bool
interval_affine_image_with_negative_coefficient_and_uncertain_addend() {
  const Variable A(0), B(1);
  FP_Interval_Abstract_Store box(2);
  box.set_interval(A, bounded_interval(1, 2));
  box.set_interval(B, bounded_interval(-2, 3));
  FP_Linear_Form lf(A);
  lf *= bounded_interval(-2, -1);
  FP_Linear_Form addend(B);
  addend *= bounded_interval(0, 1);
  lf += addend;
  lf += bounded_interval(1, 2);
  box.affine_form_image(A, lf);
  Rational_Box expected(2);
  expected.add_constraint(A >= -5);
  expected.add_constraint(A <= 4);
  expected.add_constraint(B >= -2);
  expected.add_constraint(B <= 3);
  return box.OK() && Rational_Box(box) == expected;
}

/* @verifies PPL-SPEC-001029
   @verifies PPL-SPEC-001119
   @verifies PPL-SPEC-001236
   @verifies PPL-SPEC-001377 */
template <typename Domain>
bool
empty_and_dimensions() {
  const Variable A(0), B(1);
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    Domain input(1, kind);
    for (bool invalid_form : {false, true}) {
      Domain result(input);
      try {
        result.affine_form_image(invalid_form ? A : B,
                                 FP_Linear_Form(invalid_form ? B : A));
        return false;
      } catch (const std::invalid_argument&) {
        if (!result.OK() || result != input) {
          return false;
        }
      }
    }
  }
  Domain empty(1, EMPTY);
  empty.affine_form_image(A, FP_Linear_Form(bounded_interval(-2, 3)));
  return empty.OK() && empty.is_empty();
}

/*!
  \brief Check affine form image checks empty and dimension contracts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001029
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001377
*/
bool
affine_form_image_checks_empty_and_dimension_contracts() {
  return empty_and_dimensions<FP_Interval_Abstract_Store>() &&
         empty_and_dimensions<FP_BD_Shape>() &&
         empty_and_dimensions<FP_Octagonal_Shape>();
}

/* @verifies PPL-SPEC-001029
   @verifies PPL-SPEC-001119
   @verifies PPL-SPEC-001236
   @verifies PPL-SPEC-001377 */
template <typename Domain>
bool
sparse_dyadic_image() {
  const Variable A(0), B(1), C(2);
  Domain input(3);
  input.add_constraint(A == 2);
  input.add_constraint(B == 4);
  input.add_constraint(C == 7);
  Linear_Expression expression(A);
  expression.set_space_dimension(3);
  FP_Linear_Form lf(expression);
  lf *= FP_Interval(static_cast<FP_Interval::boundary_type>(0.5));
  lf += FP_Interval(static_cast<FP_Interval::boundary_type>(-0.0));
  input.affine_form_image(B, lf);
  C_Polyhedron expected(3);
  expected.add_constraint(A == 2);
  expected.add_constraint(B == 1);
  expected.add_constraint(C == 7);
  return input.OK() && C_Polyhedron(input) == expected;
}

/*!
  \brief Check sparse dyadic affine image normalizes integer expression.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001029
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001377
*/
bool
sparse_dyadic_affine_image_normalizes_integer_expression() {
  return sparse_dyadic_image<FP_Interval_Abstract_Store>() &&
         sparse_dyadic_image<FP_BD_Shape>() &&
         sparse_dyadic_image<FP_Octagonal_Shape>() &&
         sparse_dyadic_image<C_Polyhedron>() &&
         sparse_dyadic_image<NNC_Polyhedron>();
}

/* @verifies PPL-SPEC-001377 */
template <typename Poly>
bool
polyhedral_overflow() {
  const Variable A(0), B(1);
  Poly input(2);
  input.add_constraint(B == 7);
  input.affine_form_image(A, FP_Linear_Form(FP_Interval(UNIVERSE)));
  if (!input.OK() || !input.is_universe() || input.space_dimension() != 2) {
    return false;
  }
  input.add_constraint(B == 7);
  FP_Linear_Form lf(A);
  lf *= bounded_interval(-1, 1);
  // The input form is bounded, but approximating its uncertain coefficient
  // against the unbounded A interval produces an unbounded constant term.
  input.affine_form_image(A, lf);
  return input.OK() && input.is_universe() && input.space_dimension() == 2;
}

/*!
  \brief Check polyhedral affine form overflow is detected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
polyhedral_affine_form_overflow_is_detected() {
  return polyhedral_overflow<C_Polyhedron>() &&
         polyhedral_overflow<NNC_Polyhedron>();
}

/*!
  \brief Check signed zero conversion and dyadic inequality refinement.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000919
  @verifies PPL-SPEC-001376
*/
bool
signed_zero_conversion_and_dyadic_inequality_refinement() {
  typedef FP_Interval::boundary_type Boundary;
  for (Boundary zero :
       {static_cast<Boundary>(0.0), static_cast<Boundary>(-0.0)}) {
    Coefficient numerator, denominator;
    numer_denom(zero, numerator, denominator);
    if (numerator != 0 || denominator != 1) {
      return false;
    }
  }
  const Variable C(2);
  C_Polyhedron ph(3);
  FP_Linear_Form lf(C);
  lf *= FP_Interval(static_cast<Boundary>(0.5));
  ph.refine_with_linear_form_inequality(lf, FP_Linear_Form(FP_Interval(1)));
  C_Polyhedron expected(3);
  expected.add_constraint(C <= 2);
  return ph.OK() && ph == expected;
}

/*!
  \brief Check subnormal affine coefficient preserves exact rational value.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001377
*/
bool
subnormal_affine_coefficient_preserves_exact_rational_value() {
  typedef FP_Interval::boundary_type Boundary;
  if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
    // A native subnormal's rational denominator exceeds bounded Coefficient
    // configurations; the finite dyadic test above remains applicable there.
    return true;
  } else {
    const Boundary tiny = std::numeric_limits<Boundary>::denorm_min();
    if (tiny == 0) {
      return true;
    }
    const Variable A(0), B(1);
    C_Polyhedron ph(2);
    ph.add_constraint(A == 1);
    FP_Linear_Form lf(A);
    lf *= FP_Interval(tiny);
    ph.affine_form_image(B, lf);
    Coefficient numerator, denominator;
    numer_denom(tiny, numerator, denominator);
    C_Polyhedron expected(2);
    expected.add_constraint(A == 1);
    expected.add_constraint(denominator * B == numerator);
    return ph.OK() && ph == expected;
  }
}

} // namespace

BEGIN_MAIN
DO_TEST(interval_affine_image_with_negative_coefficient_and_uncertain_addend);
DO_TEST(affine_form_image_checks_empty_and_dimension_contracts);
DO_TEST(sparse_dyadic_affine_image_normalizes_integer_expression);
DO_TEST(polyhedral_affine_form_overflow_is_detected);
DO_TEST(signed_zero_conversion_and_dyadic_inequality_refinement);
DO_TEST(subnormal_affine_coefficient_preserves_exact_rational_value);
END_MAIN
