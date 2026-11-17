/* Test BD_Shape::generalized_affine_image().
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

/*! @verifies PPL-SPEC-001115 */
bool
negative_self_upper_update_fixes_finite_endpoint() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 4);
  bds.add_constraint(x >= -6);
  bds.add_constraint(y == 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(y, LESS_OR_EQUAL, -y + 1);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 4);
  known_result.add_constraint(x >= -6);
  known_result.add_constraint(y <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(y, "
                        "LESS_OR_EQUAL, -y + 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
negative_self_lower_update_uses_old_maximum() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 4);
  bds.add_constraint(x >= -6);
  bds.add_constraint(y == 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(x, GREATER_OR_EQUAL, -x - 3);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x >= -7);
  known_result.add_constraint(y == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(x, "
                        "GREATER_OR_EQUAL, -x - 3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
fractional_self_upper_update_uses_scaled_endpoint() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B <= 1);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(B, LESS_OR_EQUAL, 3*B + 1, 2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(B, "
                        "LESS_OR_EQUAL, 3*B + 1, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
self_lower_translation_drops_upper_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A == 0);
  bds.add_constraint(B >= 1);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(B, GREATER_OR_EQUAL, B - 2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B >= -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(B, "
                        "GREATER_OR_EQUAL, B - 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
fractional_self_offset_retains_difference_lower_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(B <= 1);
  bds.add_constraint(A - B == 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(A, GREATER_OR_EQUAL, 2*A + 3, 2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(2*B - 2*A <= -3);

  bool ok = check_result(bds, known_result, "7.63e-17", "3.82e-17", "1.91e-17");

  print_constraints(bds, "*** bds.generalized_affine_image(A, "
                        "GREATER_OR_EQUAL, 2*A + 3, 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
fractional_self_upper_update_keeps_unary_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(C, LESS_OR_EQUAL, 2*C + 1, 5);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A - B == 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(5*C <= 7);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result, "9.54e-8", "9.54e-8", "9.54e-8");

  print_constraints(bds, "*** bds.generalized_affine_image(C, "
                        "LESS_OR_EQUAL, 2*C + 1, 5) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
scaled_self_equality_matches_affine_image() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.generalized_affine_image(C, EQUAL, 5*C - 3, 4);

  known_result.affine_image(C, 5*C - 3, 4);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(C, "
                        "EQUAL, 5*C - 3, 4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
negative_self_fractional_lower_update_keeps_unaffected_relation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(B, GREATER_OR_EQUAL, -B - 2, 3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= -1);
  known_result.add_constraint(C - A <= 2);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(B, "
                        "GREATER_OR_EQUAL, -B - 2, 3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
negative_denominator_unbounded_update_forgets_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(B, LESS_OR_EQUAL, 4*A -2*C + 3, -3);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(C - A <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(B, "
                        "LESS_OR_EQUAL, 4*A - 2*C + 3, -3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
multivariate_equality_matches_affine_image() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <=2);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.generalized_affine_image(B, EQUAL, 2*A - 4*B + C + 3, 3);

  known_result.affine_image(B, 2*A - 4*B + C + 3, 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(B, "
                        "EQUAL, 2*A - 4*B + C + 3, 3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
expression_equality_with_constant_fixes_target() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(A);
  Linear_Expression e2(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(e1, EQUAL, e2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A == 1);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(A, EQUAL, 1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
overlapping_expression_equality_uses_old_target() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(B - 3);
  Linear_Expression e2(B + 1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(e1, EQUAL, e2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B <= 9);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_image(B-3, EQUAL, B+1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001115 */
bool
reject_strict_less_relation_for_variable_image() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::generalized_affine_image(v, r, expr, d): it is illegal
    // to use a strict relation symbol.
    bds.generalized_affine_image(x, LESS_THAN, x + 1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001115 */
bool
reject_strict_greater_relation_for_variable_image() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::generalized_affine_image(v, r, expr, d): it is illegal
    // to use a strict relation symbol.
    bds.generalized_affine_image(x, GREATER_THAN, x + 1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001115 */
bool
reject_zero_denominator_for_relational_image() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::generalized_affine_image(v, r, expr, d): it is illegal
    // to apply it to a expression with the denominator
    // equal to zero.
    Coefficient d = 0;
    bds.generalized_affine_image(x, LESS_OR_EQUAL, x + 1, d);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001115 */
bool
reject_rhs_axis_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::generalized_affine_image(v, r, expr, d): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the BDS's space dimension.
    bds.generalized_affine_image(y, GREATER_OR_EQUAL, z);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001115 */
bool
reject_expression_rhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);

  try {
    // This is an incorrect use of the method
    // BD_Shape::generalized_affine_image(lhs, r, rhs):
    // it is illegal to use a variable in the `rhs' expression that
    // does not appear in the BDS.

    bds.generalized_affine_image(A + B, GREATER_OR_EQUAL, B + C);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001115 */
bool
reject_expression_lhs_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // BD_Shape::generalized_affine_image(lhs, r, rhs):
    // it is illegal to use a variable in the `lhs' expression that
    // does not appear in the BDS.
    bds.generalized_affine_image(B + C, LESS_OR_EQUAL, A + 1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001115 */
bool
check_expression_image(const TBD_Shape& input,
                       const Linear_Expression& lhs,
                       const Relation_Symbol rel,
                       const Linear_Expression& rhs,
                       const BD_Shape<mpq_class>& exact_image,
                       const BD_Shape<mpq_class>* envelope = nullptr) {
  using namespace Parma_Polyhedra_Library::IO_Operators;
  const dimension_type dim = input.space_dimension();
  TBD_Shape actual(input);
  // The first coordinates describe the old state; the second describe
  // the new state.  Only variables occurring in lhs may change.
  C_Polyhedron reference(dim);
  reference.add_constraints(input.constraints());
  reference.add_space_dimensions_and_embed(dim);
  Linear_Expression new_lhs(lhs.inhomogeneous_term());
  Variables_Set updated;
  for (Linear_Expression::const_iterator i = lhs.begin(),
       i_end = lhs.end(); i != i_end; ++i) {
    const dimension_type id = i.variable().id();
    new_lhs += *i * Variable(dim + id);
    updated.insert(i.variable());
  }
  Variables_Set old_coordinates;
  for (dimension_type i = 0; i != dim; ++i) {
    if (updated.find(i) == updated.end()) {
      reference.add_constraint(Variable(dim + i) == Variable(i));
    }
    old_coordinates.insert(Variable(i));
  }
  if (rel == LESS_OR_EQUAL) {
    reference.add_constraint(new_lhs <= rhs);
  }
  else if (rel == GREATER_OR_EQUAL) {
    reference.add_constraint(new_lhs >= rhs);
  }
  else {
    reference.add_constraint(new_lhs == rhs);
  }
  // Existential projection is independent of every affine transformer.
  reference.remove_space_dimensions(old_coordinates);
  C_Polyhedron expected(dim);
  expected.add_constraints(exact_image.constraints());
  const bool reference_ok = reference == expected;

  actual.generalized_affine_image(lhs, rel, rhs);
  C_Polyhedron result(dim);
  result.add_constraints(actual.constraints());
  bool precision_ok = result == expected;
  if (envelope != nullptr) {
    C_Polyhedron ceiling(dim);
    ceiling.add_constraints(envelope->constraints());
    precision_ok = ceiling.contains(result);
  }
  const bool sound = result.contains(reference);
  nout << "expression image: " << lhs << " relation " << rel
       << " " << rhs << "\n";
  print_constraints(actual, "*** expression image ***");
  if (!reference_ok || !sound || !precision_ok) {
    nout << "reference_ok = " << reference_ok << ", sound = " << sound
         << ", precision_ok = " << precision_ok << "\n";
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001115
*/
bool
negative_lhs_coefficient_reverses_difference_relation() {
  const Variable w(0);
  const Variable v(2);
  const Variable z(3);
  TBD_Shape input(5);
  input.add_constraint(v - w == -2);
  input.add_constraint(w >= -2);
  input.add_constraint(w <= 2);
  input.add_constraint(z - w == 2);
  const std::array<Relation_Symbol, 3> relations
    = {{LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL}};
  for (const Relation_Symbol rel : relations) {
    BD_Shape<mpq_class> expected(5);
    expected.add_constraint(w >= -2);
    expected.add_constraint(w <= 2);
    expected.add_constraint(z - w == 2);
    // -2*v' + 3 rel -2*w + 1 reverses the inequality when
    // solving for v'.  The old v-w == -2 must be forgotten.
    if (rel == LESS_OR_EQUAL) {
      expected.add_constraint(v - w >= 1);
    }
    else if (rel == GREATER_OR_EQUAL) {
      expected.add_constraint(v - w <= 1);
    }
    else {
      expected.add_constraint(v - w == 1);
    }
    if (!check_expression_image(input, -2*v + 3, rel, -2*w + 1,
                                expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001115
*/
bool
two_updated_axes_keep_only_new_difference_relation() {
  const Variable x(0);
  const Variable w(1);
  const Variable y(2);
  const Variable z(3);
  TBD_Shape input(5);
  input.add_constraint(x - w == 4);
  input.add_constraint(y - w == 2);
  input.add_constraint(z - w == 2);
  input.add_constraint(w >= -2);
  input.add_constraint(w <= 2);
  const std::array<Relation_Symbol, 3> relations
    = {{LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL}};
  const std::array<bool, 2> minimized = {{false, true}};
  for (const bool minimize : minimized) {
    TBD_Shape represented(input);
    if (minimize) {
      represented.minimized_constraints();
    }
    for (const Relation_Symbol rel : relations) {
      BD_Shape<mpq_class> expected(5);
      expected.add_constraint(z - w == 2);
      expected.add_constraint(w >= -2);
      expected.add_constraint(w <= 2);
      // Both x and y are updated: their old individual correlations
      // disappear, leaving precisely x'-y' rel 2 and untouched bounds.
      if (rel == LESS_OR_EQUAL) {
        expected.add_constraint(x - y <= 2);
      }
      else if (rel == GREATER_OR_EQUAL) {
        expected.add_constraint(x - y >= 2);
      }
      else {
        expected.add_constraint(x - y == 2);
      }
      if (!check_expression_image(represented, 2*x - 2*y + 3, rel,
                                  Linear_Expression(7), expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001115
*/
bool
overlapping_rhs_reads_old_updated_coordinates() {
  const Variable x(0);
  const Variable w(1);
  const Variable y(2);
  const Variable z(3);
  TBD_Shape input(5);
  input.add_constraint(x - w == 4);
  input.add_constraint(y - w == 2);
  input.add_constraint(z - w == 2);
  input.add_constraint(w >= -2);
  input.add_constraint(w <= 2);
  BD_Shape<mpq_class> envelope(5);
  envelope.add_constraint(z - w == 2);
  envelope.add_constraint(w >= -2);
  envelope.add_constraint(w <= 2);

  // The RHS uses old coordinates even when both updated variables occur
  // there.  Since old x-y == 2, the exact new difference is 3.  Treating
  // both sides as new coordinates would instead produce an empty set.
  BD_Shape<mpq_class> expected(envelope);
  expected.add_constraint(x - y == 3);
  if (!check_expression_image(input, x - y, EQUAL, x - y + 1,
                              expected, &envelope)) {
    return false;
  }
  // Partial overlap: old x-w == 4, so the exact new difference is >= 4.
  expected = envelope;
  expected.add_constraint(x - y >= 4);
  if (!check_expression_image(input, x - y, GREATER_OR_EQUAL, x - w,
                              expected, &envelope)) {
    return false;
  }
  // Disjoint nonconstant RHS: z-w == 2 gives new x-y <= 2.  In all
  // three cases the implementation may omit this derived constraint,
  // but must preserve the full projection on untouched coordinates.
  expected = envelope;
  expected.add_constraint(x - y <= 2);
  return check_expression_image(input, x - y, LESS_OR_EQUAL, z - w,
                                expected, &envelope);
}

/*!
  @verifies PPL-SPEC-001115
*/
bool
constant_lhs_guard_preserves_old_correlations() {
  const Variable w(0);
  const Variable x(1);
  const Variable y(2);
  TBD_Shape input(4);
  input.add_constraint(x - w == 2);
  input.add_constraint(y - w == -1);
  input.add_constraint(w >= 0);
  input.add_constraint(w <= 4);
  const std::array<Relation_Symbol, 3> relations
    = {{LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL}};
  for (const Relation_Symbol rel : relations) {
    // A constant LHS updates no coordinate: this is the guard 6 rel 2*x,
    // equivalently 1 rel w, with all the old correlations retained.
    BD_Shape<mpq_class> expected(input);
    if (rel == LESS_OR_EQUAL) {
      expected.add_constraint(w >= 1);
    }
    else if (rel == GREATER_OR_EQUAL) {
      expected.add_constraint(w <= 1);
    }
    else {
      expected.add_constraint(w == 1);
    }
    if (!check_expression_image(input, Linear_Expression(6), rel, 2*x,
                                expected)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001115
*/
bool
expression_image_handles_zero_dimensions_and_empty_input() {
  const TBD_Shape universe(0);
  const TBD_Shape empty(0, EMPTY);
  const BD_Shape<mpq_class> universe_result(0);
  const BD_Shape<mpq_class> empty_result(0, EMPTY);
  if (!check_expression_image(universe, Linear_Expression(0), LESS_OR_EQUAL,
                              Linear_Expression(0), universe_result)
      || !check_expression_image(universe, Linear_Expression(1), LESS_OR_EQUAL,
                                 Linear_Expression(0), empty_result)
      || !check_expression_image(empty, Linear_Expression(0), LESS_OR_EQUAL,
                                 Linear_Expression(0), empty_result)) {
    return false;
  }
  const TBD_Shape positive_dim_empty(4, EMPTY);
  const BD_Shape<mpq_class> positive_dim_result(4, EMPTY);
  return check_expression_image(positive_dim_empty, Variable(0) - Variable(2),
                                EQUAL, Variable(1), positive_dim_result);
}

/*! @verifies PPL-SPEC-001115 */
bool
unsupported_expression_relations_preserve_input() {
  const Variable x(0);
  const Variable y(1);
  TBD_Shape input(2);
  input.add_constraint(x - y == 2);
  const std::array<Relation_Symbol, 3> rejected
    = {{LESS_THAN, GREATER_THAN, NOT_EQUAL}};
  for (const Relation_Symbol rel : rejected) {
    TBD_Shape actual(input);
    try {
      actual.generalized_affine_image(x - y, rel, x + 1);
      return false;
    }
    catch (const std::invalid_argument&) {
      if (actual != input) {
        return false;
      }
      nout << "rejected expression relation " << rel << "\n";
    }
    catch (...) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(negative_self_upper_update_fixes_finite_endpoint);
  DO_TEST(negative_self_lower_update_uses_old_maximum);
  DO_TEST(fractional_self_upper_update_uses_scaled_endpoint);
  DO_TEST(self_lower_translation_drops_upper_bound);
  DO_TEST(fractional_self_offset_retains_difference_lower_bound);
  DO_TEST(fractional_self_upper_update_keeps_unary_bound);
  DO_TEST(scaled_self_equality_matches_affine_image);
  DO_TEST(negative_self_fractional_lower_update_keeps_unaffected_relation);
  DO_TEST(negative_denominator_unbounded_update_forgets_target);
  DO_TEST(multivariate_equality_matches_affine_image);
  DO_TEST(expression_equality_with_constant_fixes_target);
  DO_TEST(overlapping_expression_equality_uses_old_target);
  DO_TEST(reject_strict_less_relation_for_variable_image);
  DO_TEST(reject_strict_greater_relation_for_variable_image);
  DO_TEST(reject_zero_denominator_for_relational_image);
  DO_TEST(reject_rhs_axis_outside_space);
  DO_TEST(reject_expression_rhs_outside_space);
  DO_TEST(reject_expression_lhs_outside_space);
  DO_TEST(negative_lhs_coefficient_reverses_difference_relation);
  DO_TEST(two_updated_axes_keep_only_new_difference_relation);
  DO_TEST(overlapping_rhs_reads_old_updated_coordinates);
  DO_TEST(constant_lhs_guard_preserves_old_correlations);
  DO_TEST(expression_image_handles_zero_dimensions_and_empty_input);
  DO_TEST(unsupported_expression_relations_preserve_input);
END_MAIN
