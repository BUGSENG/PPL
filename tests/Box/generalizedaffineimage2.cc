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

#include "ppl_test.hh"
#include <array>

namespace {

/*!
  @verifies PPL-SPEC-001023
*/
bool
strict_lower_update_uses_source_minimum() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(B, GREATER_THAN, A+2);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 4);
  cs.insert(B > 2);

  Rational_Box known_result(cs);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image"
                    "(B, GREATER_THAN, A+2) ***");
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

  print_constraints(box, "*** box.generalized_affine_image"
                    "(A, EQUAL, A + 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
strict_relational_update_preserves_empty_input() {
  Variable A(0);
  Variable B(1);

  TBox box(2, EMPTY);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(A, LESS_THAN, B + 1);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image"
                    "(A, LESS_THAN, B + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
strict_self_lower_update_forgets_unbounded_minimum() {
  Variable x(0);
  Variable y(1);

  TBox box(3);

  box.add_constraint(x <= 5);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(x, GREATER_THAN, 2*x - 2, 2);

  Rational_Box known_result(3);
  known_result.add_constraint(y <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image(x, "
                    "GREATER_THAN, 2*x - 2, 2) ***");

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

  print_constraints(box, "*** box.generalized_affine_image(y, "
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

  print_constraints(box, "*** box.generalized_affine_image(A, "
                    "LESS_THAN, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
constant_strict_lower_update_opens_endpoint() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(A, GREATER_THAN, Linear_Expression(1));

  Rational_Box known_result(2);
  known_result.add_constraint(A > 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image(A, "
                        "GREATER_THAN, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
strict_self_expression_update_matches_polyhedral_oracle() {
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

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(e1, GREATER_THAN, e2);
  ph.generalized_affine_image(e1, GREATER_THAN, e2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(A, "
                    "GREATER_THAN, A) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(A, "
                    "GREATER_THAN, A) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
negative_lhs_strict_update_matches_polyhedral_lower_bound() {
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

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(-B, LESS_THAN, Linear_Expression(1));
  ph.generalized_affine_image(-B, LESS_THAN, Linear_Expression(1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(-B, "
                    "LESS_THAN, 1) ***");
  print_constraints(Rational_Box(ph),
                    "*** ph.generalized_affine_image(-B, "
                    "LESS_THAN, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
other_axis_strict_upper_update_matches_polyhedron() {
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

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(e1, LESS_THAN, e2);
  ph.generalized_affine_image(e1, LESS_THAN, e2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(C, "
                    "LESS_THAN, A + 1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(C, "
                    "LESS_THAN, A + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
scaled_lhs_strict_lower_update_reads_old_rhs() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 4);
  box.add_constraint(B <= 0);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(3*A + 2, GREATER_THAN, 2*A - 3);
  ph.generalized_affine_image(3*A + 2, GREATER_THAN, 2*A - 3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(3*A + 2, "
                    "GREATER_THAN, 2*A - 3) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(3*A + 2, "
                    "GREATER_THAN, 2*A - 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
multivariate_strict_lhs_has_universe_box_hull() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(2*B + 3*A,
                              LESS_THAN, Linear_Expression(1));
  ph.generalized_affine_image(2*B + 3*A,
                              LESS_THAN, Linear_Expression(1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(3*A + 2*B, "
                    "LESS_THAN, 1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(3*A + 2*B, "
                    "LESS_THAN, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
constant_strict_lower_guard_matches_polyhedral_projection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(Linear_Expression(-4),
                               LESS_THAN, A - 3*B + 2*C);
  ph.generalized_affine_image(Linear_Expression(-4),
                               LESS_THAN, A - 3*B + 2*C);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(-4, "
                    "LESS_THAN, A - 3*B + 2*C) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "-4, LESS_THAN, A - 3*B + 2*C) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
constant_strict_upper_guard_matches_polyhedral_projection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);
  box.add_constraint(C <= 3);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(Linear_Expression(2),
                              GREATER_THAN, A - 3*B + 2*C);
  ph.generalized_affine_image(Linear_Expression(2),
                              GREATER_THAN, A - 3*B + 2*C);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(2, "
                    "GREATER_THAN, A - 3*B + 2*C) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "2, GREATER_THAN, A - 3*B + 2*C) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
strict_multivariate_update_preserves_hidden_emptiness() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 0);
  box.add_constraint(B <= 1);
  box.add_constraint(B >= 2);
  box.add_constraint(C <= 3);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(-2*A - B - 1,
                              GREATER_THAN, 3*A + B + 4*C - 2);
  ph.generalized_affine_image(-2*A - B - 1,
                              GREATER_THAN, 3*A + B + 4*C - 2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(-2*A - B - 1, "
                        "GREATER_THAN, 3*A + B + 4*C - 2) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "-2*A - B - 1, GREATER_THAN, 3*A + B + 4*C - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
  negative_scaled_strict_lhs_matches_polyhedral_extrema() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);
  box.add_constraint(C <= 3);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(-2*C + 3, GREATER_THAN, -3*B + 4);
  ph.generalized_affine_image(-2*C + 3, GREATER_THAN, -3*B + 4);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(-2*C + 3, "
                        "GREATER_THAN, -3*B + 4) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(-2*C + 3, "
                        "GREATER_THAN, -3*B + 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
false_strict_constant_guard_makes_image_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(Linear_Expression(3),
                               GREATER_THAN,
                               Linear_Expression(4));

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.generalized_affine_image(3, "
                    "GREATER_THAN, 4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
  reject_equality_rhs_axis_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(2);
  box.add_constraint(A >= 1);

  try {
    // This is an incorrect use of the method
    // Box::generalized_affine_image(): it is illegal
    // for either expression to have space dimension
    // greater than the box's space dimension.
    box.generalized_affine_image(B, EQUAL, C);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
reject_strict_expression_lhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(2);
  box.add_constraint(A >= 1);

  try {
    // This is an incorrect use of the method
    // Box::generalized_affine_image(): it is illegal
    // for either expression to have space dimension
    // greater than the box's space dimension.
    box.generalized_affine_image(C + 1, GREATER_THAN, B);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001023
*/
bool
reject_zero_denominator_for_variable_update() {
  Variable A(0);
  Variable B(1);
  Variable C(1);

  TBox box(2);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);

  try {
    // This is an incorrect use of the method
    // Box::generalized_affine_image(): it is illegal to apply it with
    // the denominator equal to zero.
    box.generalized_affine_image(C, GREATER_OR_EQUAL, B, 0);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001025
*/
Constraint
multi_lhs_relation(const Linear_Expression& lhs, Relation_Symbol rel,
                   const Linear_Expression& rhs) {
  switch (rel) {
  case LESS_THAN:
    return lhs < rhs;
  case LESS_OR_EQUAL:
    return lhs <= rhs;
  case GREATER_OR_EQUAL:
    return lhs >= rhs;
  case GREATER_THAN:
    return lhs > rhs;
  default:
    return lhs == rhs;
  }
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
check_multi_lhs_image(const TBox& input, const Linear_Expression& lhs,
                      Relation_Symbol rel, const Linear_Expression& rhs,
                      const Rational_Box& expected) {
  const dimension_type dim = input.space_dimension();
  NNC_Polyhedron exact(input);
  exact.add_space_dimensions_and_embed(dim);
  Linear_Expression new_lhs(lhs.inhomogeneous_term());
  Variables_Set old_variables;
  for (dimension_type i = 0; i < dim; ++i) {
    const Variable old_var(i), new_var(dim + i);
    old_variables.insert(old_var);
    const Coefficient& coefficient = lhs.coefficient(old_var);
    if (coefficient == 0) {
      exact.add_constraint(new_var == old_var);
    }
    else {
      new_lhs += coefficient * new_var;
    }
  }
  // Build the old/new relation explicitly, then project away the old state.
  // In particular, RHS occurrences of updated variables retain old values.
  exact.add_constraint(multi_lhs_relation(new_lhs, rel, rhs));
  exact.remove_space_dimensions(old_variables);
  const Rational_Box exact_hull(exact);
  TBox actual(input);
  actual.generalized_affine_image(lhs, rel, rhs);
  nout << "multiple-LHS image oracle: relation=" << rel
       << ", dimension=" << dim << '\n';
  print_constraints(actual, "*** actual image ***");
  print_constraints(expected, "*** expected interval hull ***");
  return exact_hull == expected
    && NNC_Polyhedron(actual) == NNC_Polyhedron(expected);
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
three_updated_axes_with_zero_sum_have_universe_coordinate_hull() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A == 0);
  input.add_constraint(B == 0);
  input.add_constraint(C == 0);
  // The exact image is A+B+C=0.  Every coordinate can be arbitrary by
  // choosing another coordinate as its negative, so its box hull is universe.
  const Rational_Box expected(3);
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(A + B + C, representation);
    if (!check_multi_lhs_image(input, lhs, EQUAL, Linear_Expression(0),
                              expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
sparse_multi_axis_update_preserves_untouched_coordinates() {
  const Variable A(0), B(1), C(2), D(3), E(4), F(5), G(6), H(7);
  Constraint_System unchanged;
  unchanged.insert(B >= -2);
  unchanged.insert(B <= 3);
  unchanged.insert(D == 4);
  unchanged.insert(F <= 1);
  unchanged.insert(H == 9);
  TBox input(8);
  input.add_constraints(unchanged);
  input.add_constraint(A == 0);
  input.add_constraint(C == 1);
  input.add_constraint(E == 2);
  input.add_constraint(G == 3);
  // Four nonzero LHS coefficients overwrite A,C,E,G.  Any one of these
  // can take any value, since another can satisfy each relation; B,D,F,H
  // keep their old bounds.  The RHS deliberately overlaps the updated set.
  Rational_Box expected(8);
  expected.add_constraints(unchanged);
  const std::array<Relation_Symbol, 5> relations = {{
    LESS_THAN, LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL, GREATER_THAN
  }};
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(A - 2*C + 3*E - G + 5, representation);
    const Linear_Expression rhs(2*A - C + G + B - 7, representation);
    for (Relation_Symbol rel : relations) {
      if (!check_multi_lhs_image(input, lhs, rel, rhs, expected)) {
        return false;
      }
    }
  }
  return true;
}


// The literal hulls below follow directly from 2*s*A'+1 rel 2*B.
// The existing doubled-state helper supplies a separate NNC projection oracle.
/*!
  @verifies PPL-SPEC-001025
*/
bool
open_expression_image_positive_equality() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= -4);
  input.add_constraint(A <= 4);
  input.add_constraint(B > 0);
  input.add_constraint(B < 1);
  input.add_constraint(C == 2);
  const TBox saved(input);
  Rational_Box expected(3);
  expected.add_constraint(2*A > -1);
  expected.add_constraint(2*A < 1);
  expected.add_constraint(B > 0);
  expected.add_constraint(B < 1);
  expected.add_constraint(C == 2);
  // A'=B-1/2, so both target endpoint values are unattained.
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(2*A + 1 + 0*C, representation);
    const Linear_Expression rhs(2*B + 0*C, representation);
    if (!check_multi_lhs_image(input, lhs, EQUAL, rhs, expected)) return false;
  }
  return input == saved && input.OK();
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
open_expression_image_negative_equality() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= -4);
  input.add_constraint(A <= 4);
  input.add_constraint(B >= 0);
  input.add_constraint(B < 1);
  input.add_constraint(C == -2);
  const TBox saved(input);
  Rational_Box expected(3);
  expected.add_constraint(2*A > -1);
  expected.add_constraint(2*A <= 1);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B < 1);
  expected.add_constraint(C == -2);
  // A'=1/2-B: the open donor upper face becomes the open target lower face.
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(-2*A + 1 + 0*C, representation);
    const Linear_Expression rhs(2*B + 0*C, representation);
    if (!check_multi_lhs_image(input, lhs, EQUAL, rhs, expected)) return false;
  }
  return input == saved && input.OK();
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
open_expression_image_unattained_supremum() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= -4);
  input.add_constraint(A <= 4);
  input.add_constraint(B >= 0);
  input.add_constraint(B < 1);
  input.add_constraint(C == 3);
  const TBox saved(input);
  for (int sign : {-1, 1}) {
    Rational_Box expected(3);
    expected.add_constraint(B >= 0);
    expected.add_constraint(B < 1);
    expected.add_constraint(C == 3);
    expected.add_constraint(sign > 0 ? 2*A < 1 : 2*A > -1);
    // sup(2B)=2 is unattained. Both <= and < have the same strict hull face.
    for (Relation_Symbol rel : {LESS_OR_EQUAL, LESS_THAN}) {
      for (Representation representation : {DENSE, SPARSE}) {
        const Linear_Expression lhs(sign*2*A + 1 + 0*C, representation);
        const Linear_Expression rhs(2*B + 0*C, representation);
        if (!check_multi_lhs_image(input, lhs, rel, rhs, expected)) return false;
      }
    }
  }
  return input == saved && input.OK();
}

/*!
  @verifies PPL-SPEC-001025
*/
bool
open_expression_image_unattained_infimum() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= -4);
  input.add_constraint(A <= 4);
  input.add_constraint(B > 0);
  input.add_constraint(B <= 1);
  input.add_constraint(C == -3);
  const TBox saved(input);
  for (int sign : {-1, 1}) {
    Rational_Box expected(3);
    expected.add_constraint(B > 0);
    expected.add_constraint(B <= 1);
    expected.add_constraint(C == -3);
    expected.add_constraint(sign > 0 ? 2*A > -1 : 2*A < 1);
    // inf(2B)=0 is unattained. Both >= and > have the same strict hull face.
    for (Relation_Symbol rel : {GREATER_OR_EQUAL, GREATER_THAN}) {
      for (Representation representation : {DENSE, SPARSE}) {
        const Linear_Expression lhs(sign*2*A + 1 + 0*C, representation);
        const Linear_Expression rhs(2*B + 0*C, representation);
        if (!check_multi_lhs_image(input, lhs, rel, rhs, expected)) return false;
      }
    }
  }
  return input == saved && input.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(strict_lower_update_uses_source_minimum);
  DO_TEST(equality_update_matches_affine_translation);
  DO_TEST(strict_relational_update_preserves_empty_input);
  DO_TEST(strict_self_lower_update_forgets_unbounded_minimum);
  DO_TEST(negative_denominator_strict_lower_update_uses_source_maximum);
  DO_TEST(constant_strict_upper_update_opens_endpoint);
  DO_TEST(constant_strict_lower_update_opens_endpoint);
  DO_TEST(strict_self_expression_update_matches_polyhedral_oracle);
  DO_TEST(negative_lhs_strict_update_matches_polyhedral_lower_bound);
  DO_TEST(other_axis_strict_upper_update_matches_polyhedron);
  DO_TEST(scaled_lhs_strict_lower_update_reads_old_rhs);
  DO_TEST(multivariate_strict_lhs_has_universe_box_hull);
  DO_TEST(constant_strict_lower_guard_matches_polyhedral_projection);
  DO_TEST(constant_strict_upper_guard_matches_polyhedral_projection);
  DO_TEST(strict_multivariate_update_preserves_hidden_emptiness);
  DO_TEST(negative_scaled_strict_lhs_matches_polyhedral_extrema);
  DO_TEST(false_strict_constant_guard_makes_image_empty);
  DO_TEST(reject_equality_rhs_axis_outside_space);
  DO_TEST(reject_strict_expression_lhs_outside_space);
  DO_TEST(reject_zero_denominator_for_variable_update);
  DO_TEST(three_updated_axes_with_zero_sum_have_universe_coordinate_hull);
  DO_TEST(sparse_multi_axis_update_preserves_untouched_coordinates);
  DO_TEST(open_expression_image_positive_equality);
  DO_TEST(open_expression_image_negative_equality);
  DO_TEST(open_expression_image_unattained_supremum);
  DO_TEST(open_expression_image_unattained_infimum);
END_MAIN
