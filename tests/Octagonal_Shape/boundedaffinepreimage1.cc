/* Test Octagonal_Shape::bounded_affine_preimage().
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
#include <initializer_list>
#include <limits>

namespace {

// Exact rational lower images recover additional donor facets.
/* @verifies PPL-SPEC-001213 */
using Octagonal_Coefficient = TOctagonal_Shape::coefficient_type_base;
/*!
  @verifies PPL-SPEC-001213
*/
constexpr bool exact_rational_arithmetic
  = std::numeric_limits<Octagonal_Coefficient>::is_exact
    && !std::numeric_limits<Octagonal_Coefficient>::is_bounded
    && !std::numeric_limits<Octagonal_Coefficient>::is_integer;

// For integer bounds check_result() only requires the computed shape to
// contain the expected one, so the exact facets are a sound expectation:
// bounded integer profiles compute the transfer exactly before rounding.
constexpr bool expect_exact_facets
  = exact_rational_arithmetic
    || std::numeric_limits<Octagonal_Coefficient>::is_integer;

/*!
  @verifies PPL-SPEC-001213
*/
bool
inverted_constant_update_interval_has_empty_preimage() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.bounded_affine_preimage(A, Linear_Expression(7), Linear_Expression(3));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 7, 3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
constant_interval_preimage_transfers_difference_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(B <= 4);

  oct.bounded_affine_preimage(A, Linear_Expression(3), Linear_Expression(7));

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 3, 7) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
negative_constant_interval_misses_postcondition() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.bounded_affine_preimage(A, Linear_Expression(3), Linear_Expression(7),
                              -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 3, 7, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
negative_denominator_inverted_interval_has_empty_preimage() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  oct.bounded_affine_preimage(A, Linear_Expression(7),
                              Linear_Expression(3), -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 7, 3, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
self_upper_endpoint_preimage_derives_sum_and_difference_bounds() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(B - A <= 3);
  known_result.add_constraint(A + B >= 2);

  oct.bounded_affine_preimage(A, Linear_Expression(3), A+2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 3, A+2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
negative_self_upper_endpoint_preimage_reverses_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= -1);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(B <= 4);

  oct.bounded_affine_preimage(A, Linear_Expression(3), -A+2);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 3, -A+2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
other_axis_upper_endpoint_preimage_projects_target() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(B <= 4);

  oct.bounded_affine_preimage(A, Linear_Expression(3), B+5);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 3, B+5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
negative_denominator_endpoint_preimage_tightens_source() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(2*B <= 7);

  oct.bounded_affine_preimage(A, Linear_Expression(3), B-5, -1);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 3, B-5, -1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
multivariate_self_endpoint_preimage_derives_fractional_facets() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(4*A >= -5);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(4*(B - A) <= 21);
  // Eliminating the updated coordinate gives 4*A + 3*B >= 7.
  known_result.add_constraint
    (4*(A + B) >= (expect_exact_facets ? 7 : -5));

  oct.bounded_affine_preimage(A, Linear_Expression(2), 4*A + 3*B - 5);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 2, "
                    "4*A + 3*B - 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
negative_denominator_preimage_derives_sum_upper_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(4*A <= 5);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(4*(A + B) <= 9);

  oct.bounded_affine_preimage(A, Linear_Expression(2), 4*A + 3*B - 5, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 2, "
                    "4*A + 3*B - 5, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
equal_multivariate_endpoints_match_affine_preimage() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(4*A >= -7);
  known_result.add_constraint(4*A <= 9);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(4*(A + B) <= 13);
  if constexpr (expect_exact_facets) {
    // The common endpoint and the postcondition A >= 0 give this bound.
    known_result.add_constraint(4*(A + B) >= 5);
  }
  known_result.add_constraint(4*(B - A) <= 23);

  oct.bounded_affine_preimage(A, 4*A + 3*B - 5, 4*A + 3*B - 5);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 4*A + 3*B - 5, "
                    "4*A + 3*B - 5) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
identity_interval_preimage_preserves_octagon() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(oct);

  oct.bounded_affine_preimage(A, A, A);

  bool ok = (Octagonal_Shape<mpq_class>(oct) == known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, A, A) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
unequal_self_slopes_preimage_bounds_both_axes() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(2*A >= 1);
  known_result.add_constraint(4*A <= 9);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(4*B <= 11);
  known_result.add_constraint(4*(A + B) <= 13);
  if constexpr (expect_exact_facets) {
    // The upper endpoint must be nonnegative, and B >= 0.
    known_result.add_constraint(2*(A - B) >= 1);
  }

  oct.bounded_affine_preimage(A, 4*A + 3*B - 5, 2*A - 5*B - 1);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 4*A + 3*B - 5, "
                    "2*A - 5*B - 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
negative_denominator_unequal_slopes_preimage_preserves_facets() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 0);
  oct.add_constraint(B <= 4);
  oct.add_constraint(A - B <= 2);
  oct.add_constraint(A - B >= -2);

  print_constraints(oct, "*** oct ***");

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(4*A >= -15);
  known_result.add_constraint(2*A <= 21);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(4*(A + B) >= -3);
  known_result.add_constraint(2*(A - B) <= 13);

  oct.bounded_affine_preimage(A, 4*A + 3*B - 5, 2*A - 5*B - 1, -2);

  bool ok = check_result(oct, known_result);

  print_constraints(oct,
                    "*** oct.bounded_affine_preimage(A, 4*A + 3*B - 5, "
                    "2*A - 5*B - 1, -2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
reject_upper_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::bounded_affine_preimage(v, lb_expr, ub_expr, d):
    // it is illegal to apply this method to an expression having a
    // space dimension greater than the OS's space dimension.
    oct.bounded_affine_preimage(y, x, z);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
reject_lower_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::bounded_affine_preimage(v, lb_expr, ub_expr, d):
    // it is illegal to apply this method to an expression having a
    // space dimension greater than the OS's space dimension.
    oct.bounded_affine_preimage(y, z, x);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
reject_zero_denominator() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::bounded_affine_preimage(v, lb_expr, ub_expr, d):
    // it is illegal to apply this method to an expression with the denominator
    // equal to zero.
    Coefficient d = 0;
    oct.bounded_affine_preimage(x, Linear_Expression(0), x + 1, d);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
reject_target_axis_outside_space() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(1);
  oct.add_constraint(x >= 1);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::bounded_affine_preimage(v, lb_expr, ub_epxr, d):
    // it is illegal to apply this method to a variable
    // that is not in the space of the octagon.
    oct.bounded_affine_preimage(y, x + 1, Linear_Expression(8));
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


// Keep the post target distinct from the old target.  Project only the
// post target after adding both transition inequalities; no affine
// transformer participates in the exact oracle.
/*!
  @verifies PPL-SPEC-001213
*/
C_Polyhedron
project_bounded_window(const Constraint_System& post, Variable target,
                       const Linear_Expression& lb,
                       const Linear_Expression& ub, int denominator) {
  const Variable after(4);
  C_Polyhedron exact(5);
  for (const Constraint& c : post) {
    Linear_Expression renamed(c.expression());
    const Coefficient coefficient = c.coefficient(target);
    renamed -= coefficient*target;
    renamed += coefficient*after;
    exact.add_constraint(c.is_equality() ? renamed == 0 : renamed >= 0);
  }
  const Linear_Expression lhs = denominator*after;
  exact.add_constraint(denominator > 0 ? lhs >= lb : lhs <= lb);
  exact.add_constraint(denominator > 0 ? lhs <= ub : lhs >= ub);
  exact.remove_higher_space_dimensions(4);
  return exact;
}

// A nonnative transfer may lose precision.  The exact literal precondition
// must be enclosed, while the result must retain the independent frame and
// the native precision controls.  A precision failure is distinct from
// excluding concrete states; these envelopes accept more precise results.
/*!
  @verifies PPL-SPEC-001213
*/
bool
check_bounded_window(const Constraint_System& post, Variable target,
                     const Linear_Expression& lb,
                     const Linear_Expression& ub, int denominator,
                     const C_Polyhedron& literal,
                     const Constraint_System& envelope,
                     bool require_empty = false,
                     bool observe_precision_only = false) {
  TOctagonal_Shape input(4);
  input.add_constraints(post);
  const TOctagonal_Shape snapshot(input);
  TOctagonal_Shape actual(input);
  const Linear_Expression saved_lb(lb), saved_ub(ub);
  const Coefficient divisor(denominator), saved_divisor(divisor);
  const C_Polyhedron exact
    = project_bounded_window(post, target, lb, ub, denominator);
  C_Polyhedron outer(4);
  outer.add_constraints(envelope);
  actual.bounded_affine_preimage(target, lb, ub, divisor);
  const C_Polyhedron geometry(actual);
  const bool oracle = exact == literal;
  const bool sound = geometry.contains(exact);
  const bool precise = outer.contains(geometry);
  C_Polyhedron frame(4);
  for (const Constraint& c : post)
    if (c.coefficient(target) == 0)
      frame.add_constraint(c);
  const bool framed = frame.contains(geometry);
  const bool retained = framed && (observe_precision_only || precise)
    && (!require_empty || actual.is_empty());
  const bool preserved = input == snapshot && input.OK()
    && lb.is_equal_to(saved_lb) && ub.is_equal_to(saved_ub)
    && divisor == saved_divisor;
  const bool invariants = actual.space_dimension() == 4 && actual.OK();
  nout << "bounded preimage window: target=" << target.id()
       << " denominator=" << denominator << " oracle=" << oracle
       << " sound=" << sound << " precision-observed=" << precise
       << " frame-retained=" << framed
       << " preserved=" << preserved << " invariants=" << invariants
       << '\n';
  if (!oracle || !sound || !retained) {
    print_constraints(actual, "*** computed bounded preimage ***");
    print_constraints(exact, "*** independent projected preimage ***");
    print_constraints(literal, "*** literal precondition ***");
    print_constraints(outer, "*** literal scalar precision envelope ***");
    print_constraints(frame, "*** required unchanged frame ***");
  }
  return oracle && sound && retained && preserved && invariants;
}

/*!
  @verifies PPL-SPEC-001213
*/
enum Bounded_Window_Case {
  CONSTANT_ENDPOINT,
  CONSTANT_DISJOINT,
  SHIFTED_DONOR,
  REFLECTED_DONOR,
  CROSSING_SLOPES,
  GENERAL_DONOR_STRIP,
  BOUNDED_NONUNIT_DONOR,
  TWO_FREE_NONUNIT_DONORS,
  COMMON_SELF_SLOPE,
  OPPOSITE_SELF_SLOPES
};

/*!
  @verifies PPL-SPEC-001213
*/
bool
bounded_window_case(Bounded_Window_Case kind) {
  const Variable B(1);
  bool ok = true;
  for (bool target_first : {true, false}) {
    const Variable A(target_first ? 0 : 3);
    const Variable C(target_first ? 2 : 0);
    const Variable D(target_first ? 3 : 2);
    Constraint_System frame;
    frame.insert(B >= -2);
    frame.insert(B <= 3);
    if (kind != TWO_FREE_NONUNIT_DONORS)
      frame.insert(D == 5);
    Constraint_System exact_conditions, envelope_conditions;
    Linear_Expression lower, upper;
    bool empty = false;
    switch (kind) {
    case CONSTANT_ENDPOINT:
      // [1,3] meets the singleton post target at its upper endpoint.
      lower = Linear_Expression(1);
      upper = Linear_Expression(3);
      break;
    case CONSTANT_DISJOINT:
      // No value in [4,6] can satisfy the post target A'=3.
      lower = Linear_Expression(4);
      upper = Linear_Expression(6);
      empty = true;
      break;
    case SHIFTED_DONOR:
      // C-1 <= 3 <= C+2 is equivalent to 1 <= C <= 4.
      lower = C - 1;
      upper = C + 2;
      exact_conditions.insert(C >= 1);
      exact_conditions.insert(C <= 4);
      envelope_conditions = exact_conditions;
      break;
    case REFLECTED_DONOR:
      // -C-1 <= 3 <= -C+2 gives -4 <= C <= -1.
      lower = -C - 1;
      upper = -C + 2;
      exact_conditions.insert(C >= -4);
      exact_conditions.insert(C <= -1);
      envelope_conditions = exact_conditions;
      break;
    case CROSSING_SLOPES:
      // C <= 3 <= 2C gives 3/2 <= C <= 3; the native
      // unit-slope side alone guarantees the retained C<=3 bound.
      lower = C;
      upper = 2*C;
      exact_conditions.insert(2*C >= 3);
      exact_conditions.insert(C <= 3);
      envelope_conditions.insert(C <= 3);
      break;
    case GENERAL_DONOR_STRIP:
      // C+2B+1 <= 3 <= C+2B+5 gives -2 <= C+2B <= 2.
      // B in [-2,3] implies -8 <= C <= 6 independently.
      // This nonoctagonal transfer need not retain both scalar bounds;
      // observe that precision separately from mandatory soundness.
      lower = C + 2*B + 1;
      upper = C + 2*B + 5;
      exact_conditions.insert(C + 2*B >= -2);
      exact_conditions.insert(C + 2*B <= 2);
      envelope_conditions.insert(C >= -8);
      envelope_conditions.insert(C <= 6);
      break;
    case BOUNDED_NONUNIT_DONOR:
      // With B=1, overlap of [2C-1,2C+3] with post [1,3]
      // is equivalent to -1 <= C <= 2.  Keep the original
      // donor frame as the permitted nonoptimal outer envelope.
      frame.insert(B == 1);
      frame.insert(C >= -2);
      frame.insert(C <= 4);
      lower = 2*C + B - 2;
      upper = 2*C + B + 2;
      exact_conditions.insert(C >= -1);
      exact_conditions.insert(C <= 2);
      break;
    case TWO_FREE_NONUNIT_DONORS:
      // The strip -1 <= 2C-3D+B <= 3 has no additional
      // finite unary or native unit-coefficient binary bound.
      lower = 2*C - 3*D + B;
      upper = 2*C - 3*D + B + 4;
      exact_conditions.insert(2*C - 3*D + B >= -1);
      exact_conditions.insert(2*C - 3*D + B <= 3);
      break;
    case COMMON_SELF_SLOPE:
      // A+1 <= 3 <= A+3 gives 0 <= old A <= 2.
      frame.insert(B == 1);
      lower = A + B;
      upper = A + B + 2;
      exact_conditions.insert(A >= 0);
      exact_conditions.insert(A <= 2);
      envelope_conditions = exact_conditions;
      break;
    case OPPOSITE_SELF_SLOPES:
      // 2A <= 3 <= -A+5 gives A<=3/2.  A<=2 is an
      // independently justified envelope also usable by integer bounds.
      frame.insert(B == 1);
      lower = 2*A + B - 1;
      upper = -A + B + 4;
      exact_conditions.insert(2*A <= 3);
      envelope_conditions.insert(A <= 2);
      break;
    }
    Constraint_System post(frame), envelope(frame);
    if (kind == BOUNDED_NONUNIT_DONOR) {
      post.insert(A >= 1);
      post.insert(A <= 3);
    }
    else
      post.insert(A == 3);
    for (const Constraint& c : envelope_conditions)
      envelope.insert(c);
    C_Polyhedron literal(4, empty ? EMPTY : UNIVERSE);
    if (!empty) {
      literal.add_constraints(frame);
      literal.add_constraints(exact_conditions);
    }
    for (int d : {2, -2})
      ok = check_bounded_window(post, A, d*lower, d*upper, d,
                                literal, envelope, empty,
                                kind == GENERAL_DONOR_STRIP) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
constant_endpoint_window() {
  return bounded_window_case(CONSTANT_ENDPOINT);
}
/*!
  @verifies PPL-SPEC-001213
*/
bool
constant_disjoint_window() {
  return bounded_window_case(CONSTANT_DISJOINT);
}
/*!
  @verifies PPL-SPEC-001213
*/
bool
shifted_free_donor_window() {
  return bounded_window_case(SHIFTED_DONOR);
}
/*!
  @verifies PPL-SPEC-001213
*/
bool
reflected_free_donor_window() {
  return bounded_window_case(REFLECTED_DONOR);
}
/*!
  @verifies PPL-SPEC-001213
*/
bool
crossing_nonunit_windows() {
  return bounded_window_case(CROSSING_SLOPES);
}
/*!
  @verifies PPL-SPEC-001213
*/
bool
general_donor_strip_window() {
  return bounded_window_case(GENERAL_DONOR_STRIP);
}
/*!
  @verifies PPL-SPEC-001213
*/
bool
bounded_nonunit_donor_window() {
  return bounded_window_case(BOUNDED_NONUNIT_DONOR);
}
/*!
  @verifies PPL-SPEC-001213
*/
bool
two_free_nonunit_donor_windows() {
  return bounded_window_case(TWO_FREE_NONUNIT_DONORS);
}
/*!
  @verifies PPL-SPEC-001213
*/
bool
common_self_slope_window() {
  return bounded_window_case(COMMON_SELF_SLOPE);
}
/*!
  @verifies PPL-SPEC-001213
*/
bool
opposite_self_slope_windows() {
  return bounded_window_case(OPPOSITE_SELF_SLOPES);
}


// Check documented rejection contracts before the empty-set shortcuts.
// The literal oracle is constructed independently and never queries the
// receiver before the rejected operation, retaining pending empty histories.
/*!
  @verifies PPL-SPEC-001209
*/
template <typename Operation>
bool
preimage_contract_rejection_preserves_receiver(Operation operation,
                                               dimension_type min_dim = 0) {
  for (dimension_type dim : {0U, 1U, 3U}) {
    if (dim < min_dim)
      continue;
    for (unsigned state = 0; state != 4; ++state) {
      if (dim == 0 && state > 1)
        continue;
      const Degenerate_Element kind = state == 0 ? EMPTY : UNIVERSE;
      TOctagonal_Shape receiver(dim, kind);
      C_Polyhedron literal(dim, kind);
      Constraint_System cs;
      if (state == 2) {
        const Variable A(0);
        cs.insert(A >= 0);
        cs.insert(A <= 2);
        if (dim == 3) {
          const Variable B(1), C(2);
          cs.insert(B-A == 1);
          cs.insert(C <= 3);
        }
      }
      else if (state == 3) {
        const Variable A(0);
        if (dim == 1) {
          cs.insert(A >= 0);
          cs.insert(A <= -1);
        }
        else {
          const Variable B(1), C(2);
          // Summing these three rows gives 0 <= -1.
          cs.insert(A-B <= 0);
          cs.insert(B-C <= 0);
          cs.insert(C-A <= -1);
        }
      }
      receiver.add_constraints(cs);
      literal.add_constraints(cs);
      bool caught = false;
      try {
        operation(receiver, dim);
      }
      catch (const std::invalid_argument&) {
        caught = true;
      }
      if (!caught || receiver.space_dimension() != dim || !receiver.OK()
          || C_Polyhedron(receiver) != literal)
        return false;
      if (dim != 0) {
        // A'=A has the identity preimage: a valid operation after rejection
        // must preserve the same literal set, including an empty receiver.
        receiver.generalized_affine_preimage(Variable(0), EQUAL, Variable(0));
      }
      else {
        receiver.intersection_assign(TOctagonal_Shape(0, UNIVERSE));
      }
      if (receiver.space_dimension() != dim || !receiver.OK()
          || C_Polyhedron(receiver) != literal)
        return false;
    }
  }
  return true;
}


/*!
  @verifies PPL-SPEC-001213
*/
bool
bounded_preimage_zero_denominator_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TOctagonal_Shape& receiver, dimension_type) {
      receiver.bounded_affine_preimage
        (Variable(0), Linear_Expression(0), Linear_Expression(1), Coefficient(0));
    });
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
bounded_preimage_invalid_target_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TOctagonal_Shape& receiver, dimension_type dim) {
      receiver.bounded_affine_preimage
        (Variable(dim), Linear_Expression(0), Linear_Expression(1));
    });
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
bounded_preimage_oversized_lower_expression_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TOctagonal_Shape& receiver, dimension_type dim) {
      Linear_Expression lower;
      lower.set_space_dimension(dim+1);
      receiver.bounded_affine_preimage
        (Variable(0), lower, Linear_Expression(1));
    }, 1);
}

/*!
  @verifies PPL-SPEC-001213
*/
bool
bounded_preimage_oversized_upper_expression_preserves_receiver() {
  return preimage_contract_rejection_preserves_receiver(
    [](TOctagonal_Shape& receiver, dimension_type dim) {
      Linear_Expression upper;
      upper.set_space_dimension(dim+1);
      receiver.bounded_affine_preimage
        (Variable(0), Linear_Expression(0), upper);
    }, 1);
}

} // namespace

BEGIN_MAIN
  DO_TEST(inverted_constant_update_interval_has_empty_preimage);
  DO_TEST(constant_interval_preimage_transfers_difference_bound);
  DO_TEST(negative_constant_interval_misses_postcondition);
  DO_TEST(negative_denominator_inverted_interval_has_empty_preimage);
  DO_TEST(self_upper_endpoint_preimage_derives_sum_and_difference_bounds);
  DO_TEST(negative_self_upper_endpoint_preimage_reverses_bound);
  DO_TEST(other_axis_upper_endpoint_preimage_projects_target);
  DO_TEST(negative_denominator_endpoint_preimage_tightens_source);
  DO_TEST(multivariate_self_endpoint_preimage_derives_fractional_facets);
  DO_TEST(negative_denominator_preimage_derives_sum_upper_bound);
  DO_TEST(equal_multivariate_endpoints_match_affine_preimage);
  DO_TEST(identity_interval_preimage_preserves_octagon);
  DO_TEST(unequal_self_slopes_preimage_bounds_both_axes);
  DO_TEST(negative_denominator_unequal_slopes_preimage_preserves_facets);
  DO_TEST(reject_upper_expression_outside_space);
  DO_TEST(reject_lower_expression_outside_space);
  DO_TEST(reject_zero_denominator);
  DO_TEST(reject_target_axis_outside_space);
  DO_TEST(constant_endpoint_window);
  DO_TEST(constant_disjoint_window);
  DO_TEST(shifted_free_donor_window);
  DO_TEST(reflected_free_donor_window);
  DO_TEST(crossing_nonunit_windows);
  DO_TEST(general_donor_strip_window);
  DO_TEST(bounded_nonunit_donor_window);
  DO_TEST(two_free_nonunit_donor_windows);
  DO_TEST(common_self_slope_window);
  DO_TEST(opposite_self_slope_windows);
  DO_TEST(bounded_preimage_zero_denominator_preserves_receiver);
  DO_TEST(bounded_preimage_invalid_target_preserves_receiver);
  DO_TEST(bounded_preimage_oversized_lower_expression_preserves_receiver);
  DO_TEST(bounded_preimage_oversized_upper_expression_preserves_receiver);
END_MAIN
