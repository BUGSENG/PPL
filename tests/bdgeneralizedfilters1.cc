/* Test generalized BD refinement by bounded native interval linear forms.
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
#include <cfenv>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace {

#if PPL_SUPPORTED_DOUBLE
/* @verifies PPL-SPEC-001134 */
using Native = double;
#elif PPL_SUPPORTED_LONG_DOUBLE
using Native = long double;
#elif PPL_SUPPORTED_FLOAT
using Native = float;
#endif // PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE ||
       // PPL_SUPPORTED_FLOAT

#if PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE || PPL_SUPPORTED_FLOAT
/* @verifies PPL-SPEC-001134 */
using Native_Interval = Interval<Native, Floating_Real_Open_Interval_Info>;
/* @verifies PPL-SPEC-001134 */
using Form = Linear_Form<Native_Interval>;
/* @verifies PPL-SPEC-001134 */
using Shape = BD_Shape<Native>;

/* @verifies PPL-SPEC-001134 */
class Environment_Guard {
  std::fenv_t saved;
  bool held;

public:
  /* @verifies PPL-SPEC-001134 */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /* @verifies PPL-SPEC-001134 */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /* @verifies PPL-SPEC-001134 */
  bool
  valid() const {
    return held;
  }
};

/* @verifies PPL-SPEC-001134 */
Shape
rectangle(int lower_a, int upper_a, int lower_b, int upper_b) {
  const Variable A(0), B(1);
  Shape shape(2);
  shape.add_constraint(A >= lower_a);
  shape.add_constraint(A <= upper_a);
  shape.add_constraint(B >= lower_b);
  shape.add_constraint(B <= upper_b);
  return shape;
}

// Literal rational vertices are independent of the floating refinement
// routine.
/* @verifies PPL-SPEC-001134 */
C_Polyhedron
polygon(std::initializer_list<std::pair<int, int>> vertices,
        int denominator = 1) {
  const Variable A(0), B(1);
  Generator_System generators;
  for (const auto& vertex : vertices) {
    generators.insert(
      point(vertex.first * A + vertex.second * B, denominator));
  }
  return C_Polyhedron(generators);
}

/* @verifies PPL-SPEC-001134 */
bool
refine_and_compare(const Shape& input, const Form& left, const Form& right,
                   Relation_Symbol relation, const C_Polyhedron& expected) {
  const Shape saved_input(input);
  const Form saved_left(left), saved_right(right);
  Shape result(input);
  result.generalized_refine_with_linear_form_inequality(left, right,
                                                        relation);
  print_constraints(result, "*** generalized native BD filter ***");
  print_constraints(expected, "*** literal rational hull ***");
  return result.OK() && expected.OK() &&
         result.space_dimension() == expected.space_dimension() &&
         C_Polyhedron(result) == expected && input.OK() &&
         input == saved_input && left.OK() && right.OK() &&
         left == saved_left && right == saved_right;
}

/* @verifies PPL-SPEC-001134 */
bool
run_native_case(unsigned scenario) {
  Environment_Guard environment;
  if (!environment.valid()) {
    return false;
  }
  const Variable A(0), B(1);
  const Native_Interval half(Native(0.5));
  if (scenario == 0) {
    const Shape input = rectangle(-2, 3, -1, 4);
    const Form left(A);
    Form right(B);
    right += half;
    // A=B+1/2: B ranges from -1 to 5/2; both segment ends are attained.
    const C_Polyhedron expected = polygon({{-1, -2}, {6, 5}}, 2);
    return refine_and_compare(input, left, right, EQUAL, expected);
  }
  if (scenario == 1) {
    const Shape input = rectangle(-2, 3, -1, 4);
    Form left(A), right(B);
    left += half;
    right += Native_Interval(1);
    // A+1/2 <= B+1 is the rational cut A-B<=1/2.
    const C_Polyhedron expected =
      polygon({{-4, -2}, {-1, -2}, {6, 5}, {6, 8}, {-4, 8}}, 2);
    return refine_and_compare(input, left, right, LESS_OR_EQUAL, expected);
  }
  if (scenario == 2) {
    const Shape input = rectangle(-2, 3, -1, 4);
    const Form left(B);
    Form right(A);
    right += half;
    // B>=A+1/2 is the opposite oriented cut A-B<=-1/2.
    const C_Polyhedron expected =
      polygon({{-4, -2}, {-3, -2}, {6, 7}, {6, 8}, {-4, 8}}, 2);
    return refine_and_compare(input, left, right, GREATER_OR_EQUAL, expected);
  }
  if (scenario == 3) {
    const Shape input = rectangle(0, 2, 0, 2);
    const Form a(A), b(B);
    Form b_plus_half(b), a_minus_half(a);
    b_plus_half += half;
    a_minus_half -= half;
    // Every excluded boundary point is a limit of feasible points. Thus this
    // polygon is the least closed hull for both equivalent strict predicates.
    const C_Polyhedron expected =
      polygon({{0, 0}, {1, 0}, {4, 3}, {4, 4}, {0, 4}}, 2);
    return refine_and_compare(input, a, b_plus_half, LESS_THAN, expected) &&
           refine_and_compare(input, b, a_minus_half, GREATER_THAN, expected);
  }
  if (scenario == 4) {
    const Shape input = rectangle(-1, 1, -1, 1);
    const Form left(A), right(B);
    // Removing the diagonal does not change the least closed convex hull.
    const C_Polyhedron expected =
      polygon({{-1, -1}, {1, -1}, {1, 1}, {-1, 1}});
    return refine_and_compare(input, left, right, NOT_EQUAL, expected);
  }
  if (scenario == 5) {
    const Shape input = rectangle(-2, 3, -1, 4);
    const Form left(A);
    Native_Interval constant(half);
    constant.join_assign(1);
    const Form right(constant);
    // The bounded uncertain constant ranges over [1/2,1]. The union of its
    // feasible states has A<=1, and all four displayed corners are feasible.
    const C_Polyhedron expected =
      polygon({{-2, -1}, {1, -1}, {1, 4}, {-2, 4}});
    return refine_and_compare(input, left, right, LESS_OR_EQUAL, expected);
  }
  if (scenario == 6) {
    const Form too_large(B), zero(Native_Interval(0));
    bool rejected_left = false;
    try {
      Shape receiver(1);
      receiver.generalized_refine_with_linear_form_inequality(too_large, zero,
                                                              LESS_OR_EQUAL);
    } catch (const std::invalid_argument&) {
      rejected_left = true;
    }
    bool rejected_right = false;
    try {
      Shape receiver(1);
      receiver.generalized_refine_with_linear_form_inequality(zero, too_large,
                                                              LESS_OR_EQUAL);
    } catch (const std::invalid_argument&) {
      rejected_right = true;
    }
    // Failed receivers are destroyed. A fresh compatible filter remains
    // valid.
    Shape fresh(1);
    fresh.add_constraint(A >= -1);
    fresh.add_constraint(A <= 2);
    const Form left(A), right(half);
    Generator_System ends;
    ends.insert(point(-A));
    ends.insert(point(A, 2));
    const C_Polyhedron expected(ends);
    return rejected_left && rejected_right &&
           refine_and_compare(fresh, left, right, LESS_OR_EQUAL, expected);
  }
  // Scalar tautologies are nonempty filters; no empty source is passed.
  const Shape scalar(0);
  const Form zero(Native_Interval(0)), other_zero(Native_Interval(0));
  const Form one(Native_Interval(1));
  const C_Polyhedron expected(0);
  return refine_and_compare(scalar, zero, one, LESS_OR_EQUAL, expected) &&
         refine_and_compare(scalar, one, zero, GREATER_OR_EQUAL, expected) &&
         refine_and_compare(scalar, zero, other_zero, EQUAL, expected) &&
         refine_and_compare(scalar, zero, one, LESS_THAN, expected) &&
         refine_and_compare(scalar, one, zero, GREATER_THAN, expected) &&
         refine_and_compare(scalar, zero, one, NOT_EQUAL, expected);
}
#endif // PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE ||
       // PPL_SUPPORTED_FLOAT

/* @verifies PPL-SPEC-001134 */
bool
supported_case(unsigned scenario) {
#if PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE || PPL_SUPPORTED_FLOAT
  return run_native_case(scenario);
#else  // !(PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE ||
       // PPL_SUPPORTED_FLOAT)
  PPL_USED(scenario);
  nout << "Native floating-point refinement body is inapplicable: no "
          "configured supported native floating-point type.\n";
  return true;
#endif // PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE ||
       // PPL_SUPPORTED_FLOAT
}

/*!
  \brief Check equality retains the exact dyadic segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001134
*/
bool
equality_retains_the_exact_dyadic_segment() {
  return supported_case(0);
}

/*!
  \brief Check nonstrict upper filter has the literal polygon.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001134
*/
bool
nonstrict_upper_filter_has_the_literal_polygon() {
  return supported_case(1);
}

/*!
  \brief Check nonstrict lower filter reverses the relation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001134
*/
bool
nonstrict_lower_filter_reverses_the_relation() {
  return supported_case(2);
}

/*!
  \brief Check strict filters compute the closed dyadic hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001134
*/
bool
strict_filters_compute_the_closed_dyadic_hull() {
  return supported_case(3);
}

/*!
  \brief Check disequality retains the closed convex hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001134
*/
bool
disequality_retains_the_closed_convex_hull() {
  return supported_case(4);
}

/*!
  \brief Check bounded constant uncertainty retains feasible corners.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001134
*/
bool
bounded_constant_uncertainty_retains_feasible_corners() {
  return supported_case(5);
}

/*!
  \brief Check dimensions are rejected before a fresh valid filter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001134
*/
bool
dimensions_are_rejected_before_a_fresh_valid_filter() {
  return supported_case(6);
}

/*!
  \brief Check scalar tautologies preserve the zero dimensional point.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001134
*/
bool
scalar_tautologies_preserve_the_zero_dimensional_point() {
  return supported_case(7);
}

} // namespace

BEGIN_MAIN
DO_TEST(equality_retains_the_exact_dyadic_segment);
DO_TEST(nonstrict_upper_filter_has_the_literal_polygon);
DO_TEST(nonstrict_lower_filter_reverses_the_relation);
DO_TEST(strict_filters_compute_the_closed_dyadic_hull);
DO_TEST(disequality_retains_the_closed_convex_hull);
DO_TEST(bounded_constant_uncertainty_retains_feasible_corners);
DO_TEST(dimensions_are_rejected_before_a_fresh_valid_filter);
DO_TEST(scalar_tautologies_preserve_the_zero_dimensional_point);
END_MAIN
