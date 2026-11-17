/* Test Box::generalized_affine_image().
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

#include "../checked_test_conversions.hh"
#include "ppl_test.hh"
#include "rationalreference.hh"
#include <array>

namespace {

/*!
  @verifies PPL-SPEC-001023
*/
bool
lower_update_uses_source_minimum() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(B, GREATER_OR_EQUAL, A+2);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 4);
  cs.insert(B >= 2);

  Rational_Box known_result(cs);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.generalized_affine_image"
                    "(B, GREATER_OR_EQUAL, A+2) ***");
  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
equality_update_matches_affine_translation() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(B >= 0);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  Rational_Box known_result(box);

  box.generalized_affine_image(A, EQUAL, A + 2);

  known_result.affine_image(A, A + 2);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.generalized_affine_image"
                    "(A, EQUAL, A + 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
relational_update_preserves_empty_input() {
  Variable A(0);
  Variable B(1);

  TBox box(2, EMPTY);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(A, LESS_OR_EQUAL, B + 1);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.generalized_affine_image"
                    "(A, LESS_OR_EQUAL, B + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
self_lower_update_shifts_minimum() {
  Variable x(0);
  Variable y(1);

  TBox box(3);

  box.add_constraint(x >= 2);
  box.add_constraint(x <= 5);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(x, GREATER_OR_EQUAL, 2*x - 2, 2);

  Rational_Box known_result(3);
  known_result.add_constraint(x >= 1);
  known_result.add_constraint(y <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.generalized_affine_image(x, "
                    "GREATER_OR_EQUAL, 2*x - 2, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
negative_denominator_strict_lower_update_uses_source_maximum() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x >= 2);
  box.add_constraint(x <= 5);
  box.add_constraint(y >= 2);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(y, GREATER_THAN, 2*x - 2, -2);

  Rational_Box known_result(3);
  known_result.add_constraint(x >= 2);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(y > -4);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.generalized_affine_image(y, "
                    "GREATER_THAN, 2*x - 2, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
constant_strict_upper_update_opens_endpoint() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(A, LESS_THAN, Linear_Expression(1));

  Rational_Box known_result(2);
  known_result.add_constraint(A < 1);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.generalized_affine_image(A, "
                    "LESS_THAN, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
constant_lower_update_replaces_old_target_interval() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(A, GREATER_OR_EQUAL, Linear_Expression(1));

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.generalized_affine_image(A, "
                    "GREATER_OR_EQUAL, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
self_expression_lower_update_matches_polyhedral_oracle() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(A);
  Linear_Expression e2(A);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);
  ph.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(A, "
                    "GREATER_OR_EQUAL, A) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(A, "
                    "GREATER_OR_EQUAL, A) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
negative_lhs_update_matches_polyhedral_lower_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);
  box.add_constraint(B >= 0);
  box.add_constraint(C >= -2);
  box.add_constraint(C <= 2);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(-B, LESS_OR_EQUAL, Linear_Expression(1));
  ph.generalized_affine_image(-B, LESS_OR_EQUAL, Linear_Expression(1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(-B, "
                    "LESS_OR_EQUAL, 1) ***");
  print_constraints(Rational_Box(ph),
                    "*** ph.generalized_affine_image(-B, "
                    "LESS_OR_EQUAL, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
other_axis_expression_upper_update_matches_polyhedron() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(C);
  Linear_Expression e2(A + 1);

  TBox box(3);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);
  box.add_constraint(C <= 2);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(e1, LESS_OR_EQUAL, e2);
  ph.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(C, "
                    "LESS_OR_EQUAL, A + 1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(C, "
                    "LESS_OR_EQUAL, A + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
scaled_lhs_lower_update_reads_old_rhs() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x == 4);
  box.add_constraint(y <= 0);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(3*x + 2, GREATER_OR_EQUAL, 2*x - 3);
  ph.generalized_affine_image(3*x + 2, GREATER_OR_EQUAL, 2*x - 3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(3*x + 2, "
                    "GREATER_OR_EQUAL, 2*x - 3) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(3*x + 2, "
                    "GREATER_OR_EQUAL, 2*x - 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
constant_lhs_equality_filters_fractional_coordinate() {
  Variable x(0);
  Variable y(1);

  TBox box(2);
  box.add_constraint(x <= 7);
  box.add_constraint(x >= 0);
  box.add_constraint(y >= 1);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(Linear_Expression(6), EQUAL, 3*x - 4);
  ph.generalized_affine_image(Linear_Expression(6), EQUAL, 3*x - 4);

  bool ok = check_result(box, Rational_Box(ph),
                         "2.39e-7", "1.78e-7", "1.59e-7");

  print_constraints(box,
                    "*** box.generalized_affine_image(6, EQUAL, 3*x - 4) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "6, EQUAL, 3*x - 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
multivariate_lhs_halfspace_has_universe_box_hull() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(2*B + 3*A,
                              LESS_OR_EQUAL, Linear_Expression(1));
  ph.generalized_affine_image(2*B + 3*A,
                              LESS_OR_EQUAL, Linear_Expression(1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(3*A + 2*B, "
                    "LESS_OR_EQUAL, 1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(3*A + 2*B, "
                    "LESS_OR_EQUAL, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
negative_lhs_equality_matches_polyhedral_copy() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 0);
  box.add_constraint(B >= 1);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(-2*A + 5, EQUAL, -4*B);
  ph.generalized_affine_image(-2*A + 5, EQUAL, -4*B);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(-2*A + 5, "
                    "EQUAL, -4*B) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(-2*A + 5, "
                    "EQUAL, -4*B) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
overlapping_single_axis_equality_uses_old_target() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(2*B - 5, EQUAL, 3*B);
  ph.generalized_affine_image(2*B - 5, EQUAL, 3*B);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(2*B - 5, "
                    "EQUAL, 3*B) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "2*B - 5, EQUAL, 3*B) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
constant_lhs_lower_guard_matches_polyhedral_projection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(Linear_Expression(-4),
                               LESS_OR_EQUAL, A - 3*B + 2*C);
  ph.generalized_affine_image(Linear_Expression(-4),
                               LESS_OR_EQUAL, A - 3*B + 2*C);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(-4, "
                    "LESS_OR_EQUAL, A - 3*B + 2*C) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "-4, LESS_OR_EQUAL, A - 3*B + 2*C) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
constant_lhs_upper_guard_matches_polyhedral_projection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);
  box.add_constraint(C <= 3);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(Linear_Expression(2),
                              GREATER_OR_EQUAL, A - 3*B + 2*C);
  ph.generalized_affine_image(Linear_Expression(2),
                              GREATER_OR_EQUAL, A - 3*B + 2*C);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(2, "
                    "GREATER_OR_EQUAL, A - 3*B + 2*C) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "2, GREATER_OR_EQUAL, A - 3*B + 2*C) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
multivariate_expression_update_preserves_hidden_emptiness() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 0);
  box.add_constraint(B <= 1);
  box.add_constraint(B >= 2);
  box.add_constraint(C <= 3);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(-2*A - B - 1,
                              GREATER_OR_EQUAL, 3*A + B + 4*C - 2);
  ph.generalized_affine_image(-2*A - B - 1,
                              GREATER_OR_EQUAL, 3*A + B + 4*C - 2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(-2*A - B - 1, "
                    "GREATER_OR_EQUAL, 3*A + B + 4*C - 2) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "-2*A - B - 1, GREATER_OR_EQUAL, 3*A + B + 4*C - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
negative_scaled_lhs_update_matches_polyhedral_extrema() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);
  box.add_constraint(C <= 3);

  print_constraints(box, "*** box ***");

  C_Polyhedron ph(box);

  box.generalized_affine_image(-2*C + 3, GREATER_OR_EQUAL, -3*B + 4);
  ph.generalized_affine_image(-2*C + 3, GREATER_OR_EQUAL, -3*B + 4);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(-2*C + 3, "
                    "GREATER_OR_EQUAL, -3*B + 4) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(-2*C + 3, "
                    "GREATER_OR_EQUAL, -3*B + 4) ***");

  return ok;
}

// Compute the exact relation in separate pre/post coordinates, then project
// away the entire pre-state.  This does not call generalized_affine_image().
// Literal expected boxes characterize these simple dyadic images; mandatory
// containment separately checks soundness of the returned approximation.
/*!
  @verifies PPL-SPEC-001025
*/
bool
check_expression_image(const TBox& initial,
                       const Linear_Expression& lhs,
                       Relation_Symbol relation,
                       const Linear_Expression& rhs,
                       const Rational_Box& expected,
                       TBox* tested_image = nullptr) {
  const dimension_type dim = initial.space_dimension();
  Rational_Reference::Polyhedron exact(initial);
  exact.add_space_dimensions_and_embed(PPL_Test::checked_integer_cast<unsigned>(dim));
  Linear_Expression post_lhs(lhs.inhomogeneous_term());
  for (dimension_type i = 0; i < lhs.space_dimension(); ++i) {
    post_lhs += lhs.coefficient(Variable(i)) * Variable(dim + i);
  }
  for (dimension_type i = 0; i < dim; ++i) {
    if (i >= lhs.space_dimension() || lhs.coefficient(Variable(i)) == 0) {
      exact.add_constraint(Variable(dim + i) == Variable(i));
    }
  }
  switch (relation) {
  case LESS_THAN:
    exact.add_constraint(post_lhs < rhs);
    break;
  case LESS_OR_EQUAL:
    exact.add_constraint(post_lhs <= rhs);
    break;
  case EQUAL:
    exact.add_constraint(post_lhs == rhs);
    break;
  case GREATER_OR_EQUAL:
    exact.add_constraint(post_lhs >= rhs);
    break;
  case GREATER_THAN:
    exact.add_constraint(post_lhs > rhs);
    break;
  default:
    return false;
  }
  Variables_Set pre_variables;
  for (dimension_type i = 0; i < dim; ++i) {
    pre_variables.insert(Variable(i));
  }
  exact.remove_space_dimensions(pre_variables);

  TBox actual(initial);
  actual.generalized_affine_image(lhs, relation, rhs);
  const Rational_Box actual_box(actual);
  const Rational_Box projected_box = exact.box();
  const Rational_Reference::Polyhedron represented(actual);
  const bool sound = represented.contains(exact);
  const bool literal = projected_box == expected;
  const bool characterized = actual_box == expected;
  const bool ok = !initial.is_empty() && !expected.is_empty()
    && !exact.is_empty() && actual.OK() && sound && literal && characterized;
  nout << "projected_literal=" << literal << ", sound=" << sound
       << ", characterized=" << characterized << endl;
  print_constraints(actual, "*** expression image ***");
  print_constraints(expected, "*** literal image box ***");
  if (tested_image != nullptr) {
    *tested_image = actual;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
TBox
expression_donor_frame() {
  Variable A(0);
  Variable C(2);
  TBox initial(3, UNIVERSE);
  initial.add_constraint(A >= 8);
  initial.add_constraint(A <= 9);
  initial.add_constraint(C == 5);
  return initial;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
positive_upper_open_extremum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B >= 1);
  initial.add_constraint(2*B < 3);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B >= 1);
  expected.add_constraint(2*B < 3);
  expected.add_constraint(2*A < 3);
  return check_expression_image(initial, 2*A + 1, LESS_OR_EQUAL,
                                2*B + 1, expected);
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
positive_upper_unbounded_donor() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B >= 1);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B >= 1);
  const bool closed_ok = check_expression_image(initial, 2*A + 1, LESS_OR_EQUAL,
                                2*B + 1, expected);
  const bool strict_ok = check_expression_image(initial, 2*A + 1, LESS_THAN,
                                2*B + 1, expected);
  return closed_ok && strict_ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
positive_lower_open_extremum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B > 1);
  initial.add_constraint(2*B <= 3);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B > 1);
  expected.add_constraint(2*B <= 3);
  expected.add_constraint(2*A > 1);
  return check_expression_image(initial, 2*A + 1, GREATER_OR_EQUAL,
                                2*B + 1, expected);
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
positive_lower_unbounded_donor() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B <= 3);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B <= 3);
  const bool closed_ok = check_expression_image(initial, 2*A + 1, GREATER_OR_EQUAL,
                                2*B + 1, expected);
  const bool strict_ok = check_expression_image(initial, 2*A + 1, GREATER_THAN,
                                2*B + 1, expected);
  return closed_ok && strict_ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
positive_equal_open_strip() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B > 1);
  initial.add_constraint(2*B <= 3);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B > 1);
  expected.add_constraint(2*B <= 3);
  expected.add_constraint(4*A > 1);
  expected.add_constraint(4*A <= 3);
  return check_expression_image(initial, 4*A + 1, EQUAL,
                                2*B + 1, expected);
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
positive_equal_lower_halfline() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B >= 1);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B >= 1);
  expected.add_constraint(4*A >= 1);
  bool ok = check_expression_image(initial, 4*A + 1, EQUAL,
                                2*B + 1, expected);
  TBox upper_initial(expression_donor_frame());
  upper_initial.add_constraint(2*B <= 3);
  Rational_Box upper_expected(3, UNIVERSE);
  upper_expected.add_constraint(C == 5);
  upper_expected.add_constraint(2*B <= 3);
  upper_expected.add_constraint(4*A <= 3);
  ok = check_expression_image(upper_initial, 4*A + 1, EQUAL,
                              2*B + 1, upper_expected) && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
negative_lower_open_extremum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B >= 1);
  initial.add_constraint(2*B < 3);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B >= 1);
  expected.add_constraint(2*B < 3);
  expected.add_constraint(2*A > -3);
  return check_expression_image(initial, -2*A + 1, LESS_OR_EQUAL,
                                2*B + 1, expected);
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
negative_lower_unbounded_donor() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B >= 1);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B >= 1);
  const bool closed_ok = check_expression_image(initial, -2*A + 1, LESS_OR_EQUAL,
                                2*B + 1, expected);
  const bool strict_ok = check_expression_image(initial, -2*A + 1, LESS_THAN,
                                2*B + 1, expected);
  return closed_ok && strict_ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
negative_upper_open_extremum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B > 1);
  initial.add_constraint(2*B <= 3);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B > 1);
  expected.add_constraint(2*B <= 3);
  expected.add_constraint(2*A < -1);
  return check_expression_image(initial, -2*A + 1, GREATER_OR_EQUAL,
                                2*B + 1, expected);
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
negative_upper_unbounded_donor() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B <= 3);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B <= 3);
  const bool closed_ok = check_expression_image(initial, -2*A + 1, GREATER_OR_EQUAL,
                                2*B + 1, expected);
  const bool strict_ok = check_expression_image(initial, -2*A + 1, GREATER_THAN,
                                2*B + 1, expected);
  return closed_ok && strict_ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
negative_equal_lower_halfline() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(expression_donor_frame());
  initial.add_constraint(2*B >= 1);
  Rational_Box expected(3, UNIVERSE);
  expected.add_constraint(C == 5);
  expected.add_constraint(2*B >= 1);
  expected.add_constraint(4*A <= -1);
  bool ok = check_expression_image(initial, -4*A + 1, EQUAL,
                                2*B + 1, expected);
  TBox upper_initial(expression_donor_frame());
  upper_initial.add_constraint(2*B <= 3);
  Rational_Box upper_expected(3, UNIVERSE);
  upper_expected.add_constraint(C == 5);
  upper_expected.add_constraint(2*B <= 3);
  upper_expected.add_constraint(4*A >= -3);
  ok = check_expression_image(upper_initial, -4*A + 1, EQUAL,
                              2*B + 1, upper_expected) && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
overlapping_expression_history() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  TBox initial(3, UNIVERSE);
  initial.add_constraint(A > -1);
  initial.add_constraint(A <= 2);
  initial.add_constraint(B >= 0);
  initial.add_constraint(B <= 1);
  initial.add_constraint(C == 5);
  Rational_Box first_expected(3, UNIVERSE);
  first_expected.add_constraint(A > -3);
  first_expected.add_constraint(A <= 3);
  first_expected.add_constraint(B >= 0);
  first_expected.add_constraint(B <= 1);
  first_expected.add_constraint(C == 5);
  TBox middle(3, UNIVERSE);
  if (!check_expression_image(initial, 2*A + 1, EQUAL,
                              4*A - 1, first_expected, &middle)) {
    return false;
  }
  Rational_Box second_expected(3, UNIVERSE);
  second_expected.add_constraint(2*A >= -3);
  second_expected.add_constraint(2*A < 3);
  second_expected.add_constraint(B >= 0);
  second_expected.add_constraint(B <= 1);
  second_expected.add_constraint(C == 5);
  return check_expression_image(middle, -2*A + 1, EQUAL,
                                A + 1, second_expected);
}


/*!
  @verifies PPL-SPEC-001021
*/
template <typename Update>
bool image_rejection_preserves_state(Update update, const char* method) {
  const Variable x(0), y(1);
  for (bool empty : {false, true}) {
    TBox actual(2, empty ? EMPTY : UNIVERSE);
    actual.add_constraint(x >= 0);
    actual.add_constraint(x <= 2);
    actual.add_constraint(y == 3);
    const TBox before(actual);
    bool rejected = false;
    try { update(actual); }
    catch (const std::invalid_argument& e) {
      rejected = true;
      nout << e.what() << '\n';
      if (std::string(e.what()).find(method) == std::string::npos) return false;
    }
    if (!rejected || actual != before || !actual.OK()) return false;
    actual.affine_image(x, x + 1);
    TBox expected(2, empty ? EMPTY : UNIVERSE);
    expected.add_constraint(x >= 1);
    expected.add_constraint(x <= 3);
    expected.add_constraint(y == 3);
    if (actual != expected || !actual.OK()) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool variable_image_rejects_invalid_updates_without_mutation() {
  const Variable x(0), outside(2);
  const char* const method = "generalized_affine_image";
  return image_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_image(x, EQUAL, x + 1, 0); }, method)
    && image_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_image(x, EQUAL, outside); }, method)
    && image_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_image(outside, EQUAL, x); }, method)
    && image_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_image(x, NOT_EQUAL, x); }, method);
}

/*!
  @verifies PPL-SPEC-001025
*/
bool expression_image_rejects_invalid_updates_without_mutation() {
  const Variable x(0), outside(2);
  const char* const method = "generalized_affine_image";
  return image_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_image(Linear_Expression(outside),
                                               EQUAL, Linear_Expression(x)); }, method)
    && image_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_image(Linear_Expression(x),
                                               EQUAL, Linear_Expression(outside)); }, method)
    && image_rejection_preserves_state(
      [&](TBox& b) { b.generalized_affine_image(Linear_Expression(x),
                                               NOT_EQUAL, Linear_Expression(0)); }, method);
}

/*!
  @verifies PPL-SPEC-001025
*/
bool zero_dimensional_constant_relation_images() {
  for (int rhs : {1, 2, 3}) {
    for (Relation_Symbol relation : {LESS_THAN, LESS_OR_EQUAL, EQUAL,
                                     GREATER_OR_EQUAL, GREATER_THAN}) {
      const bool true_relation = relation == LESS_THAN ? 2 < rhs
        : relation == LESS_OR_EQUAL ? 2 <= rhs
        : relation == EQUAL ? 2 == rhs
        : relation == GREATER_OR_EQUAL ? 2 >= rhs : 2 > rhs;
      for (bool initially_empty : {false, true}) {
        TBox actual(0, initially_empty ? EMPTY : UNIVERSE);
        actual.generalized_affine_image(Linear_Expression(2), relation,
                                         Linear_Expression(rhs));
        if (actual.space_dimension() != 0
            || actual.is_empty() != (initially_empty || !true_relation)
            || !actual.OK()) return false;
      }
    }
  }
  return true;
}

} // namespace

namespace {

/*!
  @verifies PPL-SPEC-001023
*/
typedef Box<rt_r_oc> Relational_Image_Box;

/*!
  @verifies PPL-SPEC-001023
*/
struct Image_Range {
  int lower;
  int upper;
  bool lower_finite;
  bool upper_finite;
  bool lower_open;
  bool upper_open;
};

/*!
  @verifies PPL-SPEC-001023
*/
enum Variable_Image_Model {
  IMAGE_UNBOUNDED_SUPREMUM,
  IMAGE_UNBOUNDED_INFIMUM,
  IMAGE_SIGNED_DENOMINATOR,
  IMAGE_OLD_TARGET,
  IMAGE_MIXED_DONORS,
  IMAGE_RATIONAL_CONSTANT,
  IMAGE_BOTH_EXTREMA_UNBOUNDED,
  IMAGE_LATE_EMPTY_FRAME
};

/*!
  @verifies PPL-SPEC-001023
*/
void
insert_image_range(Constraint_System& rows, Variable v,
                   const Image_Range& range) {
  if (range.lower_finite) {
    rows.insert(range.lower_open ? 2*v > range.lower : 2*v >= range.lower);
  }
  if (range.upper_finite) {
    rows.insert(range.upper_open ? 2*v < range.upper : 2*v <= range.upper);
  }
}

/*!
  @verifies PPL-SPEC-001023
*/
void
insert_image_rational_bound(Constraint_System& rows, Variable v,
                            const mpq_class& q, bool lower, bool open) {
  Coefficient n, d;
  assign_r(n, q.get_num(), ROUND_NOT_NEEDED);
  assign_r(d, q.get_den(), ROUND_NOT_NEEDED);
  if (lower) {
    rows.insert(open ? d*v > n : d*v >= n);
  }
  else {
    rows.insert(open ? d*v < n : d*v <= n);
  }
}

// A linear expression over a Cartesian product has the Minkowski sum of
// its scalar intervals as exact image. Strict relational images open the
// appropriate finite extremum; an infinite extremum leaves a free axis.
/*!
  @verifies PPL-SPEC-001023
*/
bool
variable_relational_image_history(Variable_Image_Model model) {
  for (unsigned target_id : {0U, 1U}) {
    const Variable target(target_id), donor(1 - target_id), frame(2);
    for (int denominator : {-3, 2}) {
      for (int offset : {-2, 3}) {
        for (bool warm : {false, true}) {
          std::array<Image_Range, 3> ranges = {{
            {-3, 5, true, true, false, true},
            {-1, 3, true, true, true, false},
            {10, 10, true, true, false, false}
          }};
          ranges.at(target_id) = {-3, 5, true, true, false, true};
          ranges.at(donor.id()) = {-1, 3, true, true, true, false};
          std::array<int, 3> coefficients = {{0, 0, 0}};
          coefficients.at(donor.id()) = 2;
          std::vector<Relation_Symbol> relations = {
            LESS_THAN, LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL, GREATER_THAN
          };
          if (model == IMAGE_UNBOUNDED_SUPREMUM) {
            ranges.at(donor.id()).upper_finite = false;
            coefficients.at(donor.id()) = denominator;
            relations = {LESS_THAN, LESS_OR_EQUAL};
          }
          else if (model == IMAGE_UNBOUNDED_INFIMUM) {
            ranges.at(donor.id()).lower_finite = false;
            coefficients.at(donor.id()) = denominator;
            relations = {GREATER_THAN, GREATER_OR_EQUAL};
          }
          else if (model == IMAGE_OLD_TARGET) {
            coefficients.at(donor.id()) = 0;
            coefficients.at(target_id) = -3;
          }
          else if (model == IMAGE_MIXED_DONORS) {
            coefficients.at(target_id) = 1;
            coefficients.at(donor.id()) = -2;
          }
          else if (model == IMAGE_RATIONAL_CONSTANT) {
            coefficients.at(donor.id()) = 0;
          }
          else if (model == IMAGE_BOTH_EXTREMA_UNBOUNDED) {
            ranges.at(target_id).upper_finite = false;
            ranges.at(donor.id()).upper_finite = false;
            coefficients.at(target_id) = 1;
            coefficients.at(donor.id()) = -2;
          }
          Constraint_System input_rows;
          for (dimension_type i = 0; i != 3; ++i) {
            insert_image_range(input_rows, Variable(i), ranges.at(i));
          }
          Linear_Expression expression(offset);
          mpq_class lower(offset), upper(offset);
          bool lower_finite = true, upper_finite = true;
          bool lower_open = false, upper_open = false;
          for (dimension_type i = 0; i != 3; ++i) {
            const int a = coefficients.at(i);
            expression += a*Variable(i);
            if (a == 0) {
              continue;
            }
            const Image_Range& r = ranges.at(i);
            lower_finite = lower_finite
              && (a > 0 ? r.lower_finite : r.upper_finite);
            upper_finite = upper_finite
              && (a > 0 ? r.upper_finite : r.lower_finite);
            lower += mpq_class(a*(a > 0 ? r.lower : r.upper), 2);
            upper += mpq_class(a*(a > 0 ? r.upper : r.lower), 2);
            lower_open = lower_open || (a > 0 ? r.lower_open : r.upper_open);
            upper_open = upper_open || (a > 0 ? r.upper_open : r.lower_open);
          }
          lower /= denominator;
          upper /= denominator;
          if (denominator < 0) {
            using std::swap;
            swap(lower, upper);
            swap(lower_finite, upper_finite);
            swap(lower_open, upper_open);
          }
          for (Relation_Symbol relation : relations) {
            Relational_Image_Box input(input_rows);
            if (model == IMAGE_LATE_EMPTY_FRAME) {
              const rt_r_oc empty(EMPTY);
              input.set_interval(frame, empty);
            }
            if (warm && model != IMAGE_LATE_EMPTY_FRAME) {
              input.constraints();
            }
            const Relational_Image_Box saved(input);
            Relational_Image_Box actual(input);
            actual.generalized_affine_image(target, relation,
                                             expression, denominator);
            Constraint_System expected_rows;
            for (dimension_type i = 0; i != 3; ++i) {
              if (i != target_id) {
                insert_image_range(expected_rows, Variable(i), ranges.at(i));
              }
            }
            if (lower_finite && (relation == EQUAL
                                || relation == GREATER_OR_EQUAL
                                || relation == GREATER_THAN)) {
              insert_image_rational_bound(expected_rows, target, lower, true,
                                           lower_open || relation == GREATER_THAN);
            }
            if (upper_finite && (relation == EQUAL
                                || relation == LESS_OR_EQUAL
                                || relation == LESS_THAN)) {
              insert_image_rational_bound(expected_rows, target, upper, false,
                                           upper_open || relation == LESS_THAN);
            }
            const Rational_Reference::Polyhedron expected = model == IMAGE_LATE_EMPTY_FRAME
              ? Rational_Reference::Polyhedron(3, EMPTY) : Rational_Reference::Polyhedron(expected_rows);
            const Rational_Reference::Polyhedron original = model == IMAGE_LATE_EMPTY_FRAME
              ? Rational_Reference::Polyhedron(3, EMPTY) : Rational_Reference::Polyhedron(input_rows);
            if (!actual.OK() || !input.OK()
                || Rational_Reference::Polyhedron(actual.constraints()) != expected
                || Rational_Reference::Polyhedron(saved.constraints()) != original
                || Rational_Reference::Polyhedron(input.constraints()) != original) {
              nout << "variable relational image: model=" << model
                   << " target=" << target_id << " d=" << denominator
                   << " offset=" << offset << " relation=" << relation
                   << " warm=" << warm << '\n';
              print_constraints(actual, "*** computed relational image ***");
              print_constraints(expected, "*** literal interval image ***");
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
strict_variable_upper_images_with_infinite_suprema_keep_a_free_target() {
  return variable_relational_image_history(IMAGE_UNBOUNDED_SUPREMUM);
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
strict_variable_lower_images_with_infinite_infima_keep_a_free_target() {
  return variable_relational_image_history(IMAGE_UNBOUNDED_INFIMUM);
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
signed_denominators_reverse_finite_relational_endpoint_roles() {
  return variable_relational_image_history(IMAGE_SIGNED_DENOMINATOR);
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
variable_relational_images_read_the_old_target_interval() {
  return variable_relational_image_history(IMAGE_OLD_TARGET);
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
mixed_donor_variable_images_have_the_literal_minkowski_interval() {
  return variable_relational_image_history(IMAGE_MIXED_DONORS);
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
rational_constant_variable_images_preserve_the_unmodified_frame() {
  return variable_relational_image_history(IMAGE_RATIONAL_CONSTANT);
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
oppositely_signed_unbounded_donors_make_both_image_extrema_infinite() {
  return variable_relational_image_history(IMAGE_BOTH_EXTREMA_UNBOUNDED);
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
variable_relational_images_discover_a_stale_empty_frame() {
  return variable_relational_image_history(IMAGE_LATE_EMPTY_FRAME);
}

} // namespace

BEGIN_MAIN
  DO_TEST(lower_update_uses_source_minimum);
  DO_TEST(equality_update_matches_affine_translation);
  DO_TEST(relational_update_preserves_empty_input);
  DO_TEST(self_lower_update_shifts_minimum);
  DO_TEST(negative_denominator_strict_lower_update_uses_source_maximum);
  DO_TEST(constant_strict_upper_update_opens_endpoint);
  DO_TEST(constant_lower_update_replaces_old_target_interval);
  DO_TEST(self_expression_lower_update_matches_polyhedral_oracle);
  DO_TEST(negative_lhs_update_matches_polyhedral_lower_bound);
  DO_TEST(other_axis_expression_upper_update_matches_polyhedron);
  DO_TEST(scaled_lhs_lower_update_reads_old_rhs);
  DO_TEST(constant_lhs_equality_filters_fractional_coordinate);
  DO_TEST(multivariate_lhs_halfspace_has_universe_box_hull);
  DO_TEST(negative_lhs_equality_matches_polyhedral_copy);
  DO_TEST(overlapping_single_axis_equality_uses_old_target);
  DO_TEST(constant_lhs_lower_guard_matches_polyhedral_projection);
  DO_TEST(constant_lhs_upper_guard_matches_polyhedral_projection);
  DO_TEST(multivariate_expression_update_preserves_hidden_emptiness);
  DO_TEST(negative_scaled_lhs_update_matches_polyhedral_extrema);
  DO_TEST(positive_upper_open_extremum);
  DO_TEST(positive_upper_unbounded_donor);
  DO_TEST(positive_lower_open_extremum);
  DO_TEST(positive_lower_unbounded_donor);
  DO_TEST(positive_equal_open_strip);
  DO_TEST(positive_equal_lower_halfline);
  DO_TEST(negative_lower_open_extremum);
  DO_TEST(negative_lower_unbounded_donor);
  DO_TEST(negative_upper_open_extremum);
  DO_TEST(negative_upper_unbounded_donor);
  DO_TEST(negative_equal_lower_halfline);
  DO_TEST(overlapping_expression_history);
  DO_TEST(variable_image_rejects_invalid_updates_without_mutation);
  DO_TEST(expression_image_rejects_invalid_updates_without_mutation);
  DO_TEST(zero_dimensional_constant_relation_images);
  DO_TEST(strict_variable_upper_images_with_infinite_suprema_keep_a_free_target);
  DO_TEST(strict_variable_lower_images_with_infinite_infima_keep_a_free_target);
  DO_TEST(signed_denominators_reverse_finite_relational_endpoint_roles);
  DO_TEST(variable_relational_images_read_the_old_target_interval);
  DO_TEST(mixed_donor_variable_images_have_the_literal_minkowski_interval);
  DO_TEST(rational_constant_variable_images_preserve_the_unmodified_frame);
  DO_TEST(oppositely_signed_unbounded_donors_make_both_image_extrema_infinite);
  DO_TEST(variable_relational_images_discover_a_stale_empty_frame);
END_MAIN
