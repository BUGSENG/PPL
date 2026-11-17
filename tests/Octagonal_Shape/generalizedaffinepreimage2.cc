/* Test Octagonal_Shape::generalized_affine_preimage().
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
#include "bdshapeconversionoracle.hh"
#include <initializer_list>

namespace {

/*!
  @verifies PPL-SPEC-001209
*/
bool
reject_variable_preimage_zero_denominator() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(x + y >= 0);
  oct.add_constraint(y >= 0);
  oct.add_constraint(z <= 2);
  oct.add_constraint(z - x >= 9);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::generalized_affine_preimage(v, e, d):
    // it is illegal to apply the method with denominator equal to zero.
    Coefficient d = 0;
    oct.generalized_affine_preimage(y, LESS_OR_EQUAL, y + 1, d);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
reject_variable_preimage_strict_less_relation() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::generalized_affine_preimage(v, r, expr, d):
    // it is illegal to use a strict relation symbol.
    oct.generalized_affine_preimage(x, LESS_THAN, x + 1);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
reject_variable_preimage_strict_greater_relation() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::generalized_affine_preimage(v, r, expr, d):
    // it is illegal to use a strict relation symbol.
    oct.generalized_affine_preimage(x, GREATER_THAN, x + 1);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
reject_variable_preimage_rhs_axis_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::generalized_affine_preimage(v, r, expr, d):
    // it is illegal to apply the method to an expression having
    // space dimension greater than the octagon's space dimension.
    oct.generalized_affine_preimage(y, GREATER_OR_EQUAL, z);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
reject_variable_preimage_multivariate_rhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);

  try {
    // This is an incorrect use of method
    // Octagonal_Shape::generalized_affine_preimage(v, r, expr, d):
    // it is illegal to use a variable in the 'expr' expression that
    // does not appear in the octagon.
    oct.generalized_affine_preimage(A, GREATER_OR_EQUAL, B + C);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
  }
  catch (...) {
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
reject_variable_preimage_target_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);

  try {
    // This is an incorrect use of method
    // Octagonal_Shape::generalized_affine_preimage(v, r, expr, d):
    // it is illegal to apply the method to a variable having space dimension
    // greater than the octagon's space dimension.
    oct.generalized_affine_preimage(C, GREATER_OR_EQUAL, B - A);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
scaled_copy_lower_update_tightens_source_lower_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B >= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 4);

  oct.generalized_affine_preimage(A, GREATER_OR_EQUAL, B + 3, 2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "GREATER_OR_EQUAL, B + 3, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
negative_scaled_copy_lower_update_derives_fractional_source_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 4);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(2*B >= 3);

  oct.generalized_affine_preimage(A, GREATER_OR_EQUAL, -B + 3, 2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "GREATER_OR_EQUAL, -B + 3, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
incompatible_negative_scaled_copy_lower_update_is_empty() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.generalized_affine_preimage(A, GREATER_OR_EQUAL, -B + 3, 5);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A, "
                    "GREATER_OR_EQUAL, -B + 3, 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
constant_lhs_guard_fixes_source_endpoint() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(2);
  Linear_Expression e2(-B + 3);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B == 1);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(2, "
                    "GREATER_OR_EQUAL, -B + 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
constant_lhs_lower_guard_preserves_difference_postcondition() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(-3);
  Linear_Expression e2(B + 12);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B >= -15);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(B - A >= 2);

  oct.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(-3, "
                    "LESS_OR_EQUAL, B + 12) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
constant_lhs_equality_fixes_source_and_preserves_sum_bound() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(-3);
  Linear_Expression e2(B + 12);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B == -15);
  known_result.add_constraint(B - A >= 2);
  known_result.add_constraint(B + A <= 0);

  oct.generalized_affine_preimage(e1, EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(-3, "
                    "EQUAL, B + 12) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001211
*/
bool
offset_lhs_preimage_matches_variable_overload() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(A - 1);
  Linear_Expression e2(B - 2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A >= 2);
  oct.add_constraint(B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.generalized_affine_preimage(A, GREATER_OR_EQUAL, e2 + 1);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(A - 1, "
                    "GREATER_OR_EQUAL, B - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001211
*/
bool
negative_lhs_preimage_matches_reversed_variable_overload() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(-A - 1);
  Linear_Expression e2(2*C + B - 2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(B - A <= 2);
  oct.add_constraint(B <= 1);
  oct.add_constraint(C + B <= 1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.generalized_affine_preimage(A, GREATER_OR_EQUAL,
                                           2*C + B - 1, -1);

  oct.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(-A - 1, "
                    "LESS_OR_EQUAL, 2*C + B - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001209
  @verifies PPL-SPEC-001211
*/
bool
negative_lhs_equality_matches_affine_preimage() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Linear_Expression e1(-A - 1);
  Linear_Expression e2(D - 3*C - B - 2);

  TOctagonal_Shape oct(4);
  oct.add_constraint(B + A <= 2);
  oct.add_constraint(B >= 1);
  oct.add_constraint(B - D >= 1);
  oct.add_constraint(C <= 1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);
  known_result.generalized_affine_preimage(A, EQUAL, D - 3*C - B - 1, -1);

  oct.generalized_affine_preimage(e1, EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(-A - 1, "
                    "EQUAL, D - 3*C - B - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
difference_lhs_preimage_preserves_untouched_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(B - A - 1);
  Linear_Expression e2(3*C - 2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(B + A <= 2);
  oct.add_constraint(B >= 1);
  oct.add_constraint(C <= 1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 1);
  known_result.add_constraint(C >= -2);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B - A - 1, "
                    "GREATER_OR_EQUAL, 3*C - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
overlapping_difference_rhs_retains_target_lower_range() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(B - A - 1);
  Linear_Expression e2(B + 3*C - 2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 2);
  oct.add_constraint(B + A <= 2);
  oct.add_constraint(B >= 1);
  oct.add_constraint(C <= 1);
  oct.add_constraint(C >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 1);
  known_result.add_constraint(C >= -2);
  // A'+B' <= 2 and B' >= 1 imply B'-A'-1 >= -1. Hence
  // B+3*C-2 >= -1; with framed C <= 1 this requires old B >= -2.
  known_result.add_constraint(B >= -2);

  oct.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B - A - 1, "
                    "LESS_OR_EQUAL, B + 3*C - 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
difference_lhs_with_self_rhs_bounds_old_source() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1(B - A);
  Linear_Expression e2(A);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 2);
  oct.add_constraint(B <= 5);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 3);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B - A, "
                    "GREATER_OR_EQUAL, A) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
partially_overlapping_difference_preimage_tightens_old_source() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(B - A);
  Linear_Expression e2(B + 1);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A >= 1);
  oct.add_constraint(A <= 2);
  oct.add_constraint(B <= 3);
  oct.add_constraint(C <= -1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(C <= -1);

  oct.generalized_affine_preimage(e1, GREATER_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(B - A, "
                    "GREATER_OR_EQUAL, B + 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001211
*/
bool
difference_lhs_preimage_keeps_only_untouched_bounded_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Linear_Expression e1(-C + B - 2);
  Linear_Expression e2(B + 1);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A >= 1);
  oct.add_constraint(A <= 2);
  oct.add_constraint(B <= 3);
  oct.add_constraint(C >= -1);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(A <= 2);

  oct.generalized_affine_preimage(e1, LESS_OR_EQUAL, e2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.generalized_affine_preimage(-C + B - 2, "
                    "LESS_OR_EQUAL, B + 1) ***");

  return ok;
}


// Polyhedral generator conversion can overflow narrow Coefficients even
// when every result inequality fits. Check the frame independently with
// unbounded GMP-rational halfspaces, without materializing result vertices.
/*!
  @verifies PPL-SPEC-001209
*/
template <typename Shape>
bool
oct_matrix_preserves_frame(const Shape& actual,
                           const Constraint_System& frame) {
  namespace Rational = BD_Shape_Conversion_Oracle;
  const dimension_type dim = actual.space_dimension();
  return dim == frame.space_dimension()
    && Rational::subset(PPL_Test::checked_integer_cast<unsigned>(dim), Rational::observe(actual.constraints()),
                        Rational::observe(frame));
}

// These oracles use an independent post-state coordinate and literal scalar
// endpoint elimination. General transfers need only contain the exact set;
// no chosen octagonal/difference hull or solution representation is required.
/*!
  @verifies PPL-SPEC-001209
*/
template <typename Shape>
C_Polyhedron oct_matrix_project_relation(const C_Polyhedron& post, Variable target,
                                    Relation_Symbol relation,
                                    const Linear_Expression& rhs, int divisor) {
  const dimension_type dim = post.space_dimension();
  const Variable before(dim);
  C_Polyhedron exact(post);
  exact.add_space_dimensions_and_embed(1);
  Linear_Expression old_rhs(rhs.inhomogeneous_term());
  for (dimension_type i = 0; i != dim; ++i) {
    const Variable v(i);
    old_rhs += rhs.coefficient(v)*(i == target.id() ? before : v);
  }
  const Linear_Expression left = divisor*target;
  const bool less = (relation == LESS_OR_EQUAL) == (divisor > 0);
  if (relation == EQUAL)
    exact.add_constraint(left == old_rhs);
  else if (less)
    exact.add_constraint(left <= old_rhs);
  else
    exact.add_constraint(left >= old_rhs);
  Partial_Function swap;
  for (dimension_type i = 0; i <= dim; ++i)
    swap.insert(i, i == target.id() ? dim : i == dim ? target.id() : i);
  exact.map_space_dimensions(swap);
  exact.remove_higher_space_dimensions(dim);
  return exact;
}

/*!
  @verifies PPL-SPEC-001209
*/
void
oct_matrix_quotient_cut(C_Polyhedron& literal, const Linear_Expression& rhs,
                    const Linear_Expression& endpoint, int divisor,
                    bool lower) {
  if (lower == (divisor > 0))
    literal.add_constraint(rhs >= divisor*endpoint);
  else
    literal.add_constraint(rhs <= divisor*endpoint);
}

/*!
  @verifies PPL-SPEC-001209
*/
template <typename Shape>
bool
oct_matrix_check_cell(unsigned family, unsigned order, bool cached,
                  Relation_Symbol relation, int divisor, int sign) {
  const Variable A(order == 0 ? 0 : 2), B(order == 0 ? 1 : 0);
  const Variable C(order == 0 ? 2 : 1), D(3);
  // B and C retain their coordinates. Families 6 and 7 have one and two
  // unbounded donor directions respectively; D is an independent fixed frame.
  Constraint_System frame;
  frame.insert(B >= -2);
  if (family != 7)
    frame.insert(B <= 3);
  if (family != 6 && family != 7)
    frame.insert(C >= 1);
  frame.insert(C <= 2);
  frame.insert(D == 5);
  if (family == 8) {
    frame.insert(B-C <= 0);
    frame.insert(C-B <= 1);
  }
  Constraint_System input(frame);
  input.insert(A >= 0);
  input.insert(A <= 4);
  // A correlated post-state adds a second endpoint cutoff rather than
  // reducing the oracle to a Cartesian interval computation.
  const bool correlated = family == 3 || family == 4 || family == 8;
  if (correlated) {
    input.insert(A-B <= 2);
    input.insert(B-A <= 1);
  }
  C_Polyhedron post(4);
  post.add_constraints(input);
  C_Polyhedron literal(4);
  literal.add_constraints(frame);
  if (correlated) {
    literal.add_constraint(B >= -2);
    literal.add_constraint(B <= 5);
  }
  Linear_Expression rhs(0);
  switch (family) {
  case 1: rhs = divisor*(B + sign); break;
  case 2: rhs = divisor*(-B + sign); break;
  case 3: rhs = divisor*(sign*A + 2); break;
  case 4: rhs = (divisor > 0 ? 1 : -1)*(2*sign*A + B - C + 1); break;
  case 5: rhs = Linear_Expression(divisor*(sign == -1 ? -1 : sign == 0 ? 2 : 5)); break;
  case 6: rhs = (divisor > 0 ? 1 : -1)*(sign*C + B + 1); break;
  case 7: rhs = (divisor > 0 ? 1 : -1)*(sign*B + 2*C + 1); break;
  case 8: rhs = (divisor > 0 ? 1 : -1)*(sign*B + C + 1); break;
  case 9: rhs = divisor*(B + C - 1); break;
  default: return false;
  }
  if (relation != GREATER_OR_EQUAL) {
    oct_matrix_quotient_cut(literal, rhs, Linear_Expression(0), divisor, true);
    if (correlated)
      oct_matrix_quotient_cut(literal, rhs, B-1, divisor, true);
  }
  if (relation != LESS_OR_EQUAL) {
    oct_matrix_quotient_cut(literal, rhs, Linear_Expression(4), divisor, false);
    if (correlated)
      oct_matrix_quotient_cut(literal, rhs, B+2, divisor, false);
  }
  const C_Polyhedron projected
    = oct_matrix_project_relation<Shape>(post, A, relation, rhs, divisor);
  const bool expected_empty = family == 5
    && (relation == EQUAL ? sign != 0
        : relation == LESS_OR_EQUAL ? sign == -1 : sign == 1);
  if (projected != literal || post.is_empty()
      || literal.is_empty() != expected_empty)
    return false;
  Shape original(4);
  original.add_constraints(input);
  if (C_Polyhedron(original) != post)
    return false;
  if (cached)
    original.minimized_constraints();
  const Shape saved(original);
  Shape actual(original);
  actual.generalized_affine_preimage(A, relation, rhs, divisor);
  bool ok = actual.OK() && actual.space_dimension() == 4
    && C_Polyhedron(actual).contains(literal)
    && oct_matrix_preserves_frame(actual, frame)
    && C_Polyhedron(original) == post && C_Polyhedron(saved) == post;
  // General octagonal preimages require sound enclosure. Distinct-variable
  // copies need not retain every representable predecessor constraint.
  if (family == 9) {
    // A second overwrite C'=-A+1, with both denominator encodings. Substitute
    // that value into every literal first-stage halfspace, then cross-check
    // with another fresh-coordinate projection. Old C is unconstrained.
    const Linear_Expression second_rhs = divisor*(-A+1);
    C_Polyhedron second_literal(4);
    for (const Constraint& c : literal.constraints()) {
      Linear_Expression expression(c.inhomogeneous_term());
      for (dimension_type i = 0; i != 4; ++i) {
        const Variable v(i);
        expression += c.coefficient(v)*(i == C.id() ? -A+1
                                                    : Linear_Expression(v));
      }
      second_literal.add_constraint(c.is_equality() ? expression == 0
                                                    : expression >= 0);
    }
    const C_Polyhedron second_projected
      = oct_matrix_project_relation<Shape>(literal, C, EQUAL, second_rhs, divisor);
    if (second_projected != second_literal || second_literal.is_empty())
      return false;
    actual.generalized_affine_preimage(C, EQUAL, second_rhs, divisor);
    Constraint_System second_frame;
    second_frame.set_space_dimension(4);
    second_frame.insert(B >= -2);
    second_frame.insert(B <= 3);
    second_frame.insert(D == 5);
    ok = actual.OK() && C_Polyhedron(actual).contains(second_literal)
      && oct_matrix_preserves_frame(actual, second_frame) && ok;
  }
  if (!ok) {
    nout << "oct_matrix preimage family=" << family << " order=" << order
         << " cached=" << cached << " relation=" << relation
         << " divisor=" << divisor << " sign=" << sign << '\n';
    print_constraints(actual, "*** computed enclosure ***");
    print_constraints(literal, "*** literal exact preimage ***");
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
template <typename Shape>
bool
oct_matrix_run_matrix(unsigned family) {
  bool ok = true;
  for (unsigned order : {0U, 1U}) {
    for (bool cached : {false, true}) {
      for (Relation_Symbol relation : {LESS_OR_EQUAL, GREATER_OR_EQUAL, EQUAL}) {
        for (int divisor : {-2, -1, 1, 2}) {
          for (int sign : {-1, 1})
            ok = oct_matrix_check_cell<Shape>(family, order, cached, relation,
                                          divisor, sign) && ok;
          if (family == 5)
            ok = oct_matrix_check_cell<Shape>(family, order, cached, relation,
                                          divisor, 0) && ok;
        }
      }
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
oct_matrix_unit_donor_substitution() {
  return oct_matrix_run_matrix<TOctagonal_Shape>(1);
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
oct_matrix_reflected_donor_cutoffs() {
  return oct_matrix_run_matrix<TOctagonal_Shape>(2);
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
oct_matrix_overlapping_unit_target() {
  return oct_matrix_run_matrix<TOctagonal_Shape>(3);
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
oct_matrix_nonunit_target_and_two_donors() {
  return oct_matrix_run_matrix<TOctagonal_Shape>(4);
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
oct_matrix_constant_feasible_and_impossible_relations() {
  return oct_matrix_run_matrix<TOctagonal_Shape>(5);
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
oct_matrix_one_unbounded_donor() {
  return oct_matrix_run_matrix<TOctagonal_Shape>(6);
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
oct_matrix_two_unbounded_donor_directions() {
  return oct_matrix_run_matrix<TOctagonal_Shape>(7);
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
oct_matrix_correlated_donor_cache_histories() {
  return oct_matrix_run_matrix<TOctagonal_Shape>(8);
}

/*!
  @verifies PPL-SPEC-001209
*/
bool
oct_matrix_successive_overwrite_projection() {
  return oct_matrix_run_matrix<TOctagonal_Shape>(9);
}

} // namespace

BEGIN_MAIN
  DO_TEST(reject_variable_preimage_zero_denominator);
  DO_TEST(reject_variable_preimage_strict_less_relation);
  DO_TEST(reject_variable_preimage_strict_greater_relation);
  DO_TEST(reject_variable_preimage_rhs_axis_outside_space);
  DO_TEST(reject_variable_preimage_multivariate_rhs_outside_space);
  DO_TEST(reject_variable_preimage_target_outside_space);
  DO_TEST(scaled_copy_lower_update_tightens_source_lower_bound);
  DO_TEST(negative_scaled_copy_lower_update_derives_fractional_source_bound);
  DO_TEST(incompatible_negative_scaled_copy_lower_update_is_empty);
  DO_TEST(constant_lhs_guard_fixes_source_endpoint);
  DO_TEST(constant_lhs_lower_guard_preserves_difference_postcondition);
  DO_TEST(constant_lhs_equality_fixes_source_and_preserves_sum_bound);
  DO_TEST(offset_lhs_preimage_matches_variable_overload);
  DO_TEST(negative_lhs_preimage_matches_reversed_variable_overload);
  DO_TEST(negative_lhs_equality_matches_affine_preimage);
  DO_TEST(difference_lhs_preimage_preserves_untouched_axis);
  DO_TEST(overlapping_difference_rhs_retains_target_lower_range);
  DO_TEST(difference_lhs_with_self_rhs_bounds_old_source);
  DO_TEST(partially_overlapping_difference_preimage_tightens_old_source);
  DO_TEST(difference_lhs_preimage_keeps_only_untouched_bounded_axis);
  DO_TEST(oct_matrix_unit_donor_substitution);
  DO_TEST(oct_matrix_reflected_donor_cutoffs);
  DO_TEST(oct_matrix_overlapping_unit_target);
  DO_TEST(oct_matrix_nonunit_target_and_two_donors);
  DO_TEST(oct_matrix_constant_feasible_and_impossible_relations);
  DO_TEST(oct_matrix_one_unbounded_donor);
  DO_TEST(oct_matrix_two_unbounded_donor_directions);
  DO_TEST(oct_matrix_correlated_donor_cache_histories);
  DO_TEST(oct_matrix_successive_overwrite_projection);
END_MAIN
