/* Test Octagonal_Shape::CC76_narrowing_assign().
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
  @verifies PPL-SPEC-001218
*/
bool
narrowing_two_positive_dimensional_empty_octagons() {
  TOctagonal_Shape oc1(3, EMPTY);
  TOctagonal_Shape oc2(3, EMPTY);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  oc1.CC76_narrowing_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_narrowing_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
narrowing_zero_dimensional_empty_with_universe() {
  TOctagonal_Shape oc1(0, EMPTY);
  TOctagonal_Shape oc2(0);

#if NOISY
  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");
#endif

  Octagonal_Shape<mpq_class> known_result(0, EMPTY);

  oc1.CC76_narrowing_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_narrowing_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
narrowing_positive_dimensional_universes() {
  TOctagonal_Shape oc1(2);
  TOctagonal_Shape oc2(2);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  oc1.CC76_narrowing_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_narrowing_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
narrowing_two_zero_dimensional_empty_octagons() {
  TOctagonal_Shape oc1(0, EMPTY);
  TOctagonal_Shape oc2(0, EMPTY);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(0, EMPTY);

  oc1.CC76_narrowing_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_narrowing_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
narrowing_zero_dimensional_universes() {
  TOctagonal_Shape oc1(0);
  TOctagonal_Shape oc2(0);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(0);

  oc1.CC76_narrowing_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_narrowing_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
narrowing_retains_fixed_axis_and_updates_sum_bounds() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(B == 2);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(A <= 3);
  oc2.add_constraint(A + B <= 5);

  print_constraints(oc2, "*** oc2 ***");

  oc1.CC76_narrowing_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 3);
  known_result.add_constraint(A + B <= 5);
  known_result.add_constraint(A - B <= 0);
  known_result.add_constraint(B == 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_narrowing_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
narrowing_replaces_finite_difference_endpoints() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(-x <= 3);
  oc1.add_constraint(y - x <= 2);
  oc1.add_constraint(x - y <= 5);
  oc1.add_constraint(x <= 0);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x <= 1);
  oc2.add_constraint(y - x <= 7);
  oc2.add_constraint(x - y <= 6);

  print_constraints(oc2, "*** oc2 ***");

  oc1.CC76_narrowing_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y - x <= 7);
  known_result.add_constraint(-x <= 3);
  known_result.add_constraint(x - y <= 6);
  known_result.add_constraint(-y <= 8);
  known_result.add_constraint(y <= 8);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_narrowing_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
reject_narrowing_between_different_dimensions() {
  Variable y(1);

  TOctagonal_Shape oc1(1);

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(y >= 6);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::CC76_narrowing_assign(oc2): it is
    // illegal to apply this method to two polyhedra that are not
    // dimension-compatible.
    oc2.CC76_narrowing_assign(oc1);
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
  @verifies PPL-SPEC-001218
*/
bool
narrowing_preserves_hidden_empty_receiver() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x >= 3);
  oc1.add_constraint(y - x <= 2);
  oc1.add_constraint(x - y <= 5);
  oc1.add_constraint(x <= 0);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x <= 1);
  oc2.add_constraint(y - x <= 7);
  oc2.add_constraint(x - y <= 6);

  print_constraints(oc2, "*** oc2 ***");

  oc1.CC76_narrowing_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_narrowing_assign(oc2) ***");

  return ok;
}

// Literal facets below follow from exact directional support bounds. This check uses public polyhedral set operations, not native matrices.
// Every call proves the documented current-subset-of-reference precondition.
/*!
  @verifies PPL-SPEC-001218
*/
template <typename Shape>
bool
check_literal_narrowing(Shape& current, const Shape& reference,
                       const Constraint_System& literal,
                       const Generator* enlargement = nullptr) {
  const dimension_type dim = current.space_dimension();
  if (reference.space_dimension() != dim)
    return false;
  const C_Polyhedron before(current);
  const C_Polyhedron saved_reference(reference);
  C_Polyhedron expected(dim, UNIVERSE);
  expected.add_constraints(literal);
  if (before.is_empty() || saved_reference.is_empty() || expected.is_empty()
      || !saved_reference.contains(before) || !expected.contains(before)
      || !saved_reference.contains(expected))
    return false;
  if (enlargement != nullptr
      && (!expected.relation_with(*enlargement)
             .implies(Poly_Gen_Relation::subsumes())
          || before.relation_with(*enlargement)
             .implies(Poly_Gen_Relation::subsumes())))
    return false;
  current.CC76_narrowing_assign(reference);
  const C_Polyhedron actual(current);
  print_constraints(current, "*** literal narrowing result ***");
  print_constraints(expected, "*** expected literal facets ***");
  return current.OK() && reference.OK() && actual == expected
    && actual.contains(before) && saved_reference.contains(actual)
    && C_Polyhedron(reference) == saved_reference
    && (enlargement == nullptr
        || actual.relation_with(*enlargement)
             .implies(Poly_Gen_Relation::subsumes()));
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
stable_signed_pentagon_with_free_coordinate() {
  const Variable A(0), B(1), C(2);
  TOctagonal_Shape current(3, UNIVERSE);
  Constraint_System input;
  input.insert(-A <= 0);
  input.insert(-B <= 0);
  input.insert(A + B <= 4);
  input.insert(A - B <= 2);
  input.insert(-A + B <= 1);
  current.add_constraints(input);
  {
    // The bounded signed pentagon is stable; a third coordinate is free. Equal
    // finite entries must not trigger a transfer.
    TOctagonal_Shape reference(3, UNIVERSE);
    Constraint_System context;
    context.insert(-A <= 0);
    context.insert(-B <= 0);
    context.insert(A + B <= 4);
    context.insert(A - B <= 2);
    context.insert(-A + B <= 1);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(-A <= 0);
    literal.insert(-B <= 0);
    literal.insert(A + B <= 4);
    literal.insert(A - B <= 2);
    literal.insert(-A + B <= 1);
    if (!check_literal_narrowing(current, reference, literal))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
retained_lower_faces_signed_difference_caps() {
  const Variable A(0), B(1);
  TOctagonal_Shape current(2, UNIVERSE);
  Constraint_System input;
  input.insert(A <= 2);
  input.insert(-A <= 0);
  input.insert(B <= 3);
  input.insert(-B <= 0);
  current.add_constraints(input);
  {
    // Transfer upper unary and upper sum supports. Old lower faces and signed
    // difference caps survive infinite reference directions; the sum cap 9 is
    // implied.
    TOctagonal_Shape reference(2, UNIVERSE);
    Constraint_System context;
    context.insert(A <= 4);
    context.insert(B <= 5);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(A <= 4);
    literal.insert(-A <= 0);
    literal.insert(B <= 5);
    literal.insert(-B <= 0);
    literal.insert(A - B <= 2);
    literal.insert(-A + B <= 3);
    const Generator witness(point(4*A + 2*B));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
opposite_diagonal_fiber_becomes_triangle() {
  const Variable A(0), B(1);
  TOctagonal_Shape current(2, UNIVERSE);
  Constraint_System input;
  input.insert(A + B <= 3);
  input.insert(-A - B <= -3);
  input.insert(A <= 2);
  input.insert(-A <= -1);
  current.add_constraints(input);
  {
    // The reference weakens only the lower sum. Retained coordinate intervals
    // [1,2] and A+B<=3 give triangle vertices (1,1),(2,1),(1,2).
    TOctagonal_Shape reference(2, UNIVERSE);
    Constraint_System context;
    context.insert(-A - B <= -1);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(-A <= -1);
    literal.insert(A <= 2);
    literal.insert(-B <= -1);
    literal.insert(B <= 2);
    literal.insert(A + B <= 3);
    const Generator witness(point(A + B));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
rotated_strip_retains_coordinate_hull() {
  const Variable A(0), B(1);
  TOctagonal_Shape current(2, UNIVERSE);
  Constraint_System input;
  input.insert(A + B <= 2);
  input.insert(-A - B <= 0);
  input.insert(A - B <= 2);
  input.insert(-A + B <= 0);
  current.add_constraints(input);
  {
    // Retain A in [0,2], B>=-1, A-B in [0,2] and lower sum0. The reference
    // implies B<=2 and transfers that upper face along with upper sum4.
    TOctagonal_Shape reference(2, UNIVERSE);
    Constraint_System context;
    context.insert(A + B <= 4);
    context.insert(-A + B <= 0);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(A <= 2);
    literal.insert(-A <= 0);
    literal.insert(B <= 2);
    literal.insert(-B <= 1);
    literal.insert(A - B <= 2);
    literal.insert(-A + B <= 0);
    literal.insert(-A - B <= 0);
    const Generator witness(point(2*A + 2*B));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
reflected_equality_class_retains_signed_frame() {
  const Variable A(0), B(1), C(2);
  TOctagonal_Shape current(3, UNIVERSE);
  Constraint_System input;
  input.insert(A + B <= 2);
  input.insert(-A - B <= -2);
  input.insert(B - C <= 1);
  input.insert(-B + C <= -1);
  input.insert(C <= 1);
  input.insert(-C <= 0);
  current.add_constraints(input);
  {
    // Reference weakens A+B upper and B-C lower and implies A+C<=4. Retain
    // coordinate intervals, A+B>=2, B-C<=1 and A+C>=1.
    TOctagonal_Shape reference(3, UNIVERSE);
    Constraint_System context;
    context.insert(A + B <= 4);
    context.insert(-B + C <= 0);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(A <= 1);
    literal.insert(-A <= 0);
    literal.insert(B <= 2);
    literal.insert(-B <= -1);
    literal.insert(C <= 1);
    literal.insert(-C <= 0);
    literal.insert(-A - B <= -2);
    literal.insert(B - C <= 1);
    literal.insert(-A - C <= -1);
    const Generator witness(point(A + 2*B + C));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001218
*/
bool
staged_sum_and_difference_closure_history() {
  const Variable A(0), B(1);
  TOctagonal_Shape current(2, UNIVERSE);
  Constraint_System input;
  input.insert(A <= 1);
  input.insert(-A <= 0);
  input.insert(B <= 2);
  input.insert(-B <= 0);
  current.add_constraints(input);
  {
    // Retained upper sum3 and difference1 induce A<=2 after transfer of A<=3.
    TOctagonal_Shape reference(2, UNIVERSE);
    Constraint_System context;
    context.insert(A <= 3);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(-A <= 0);
    literal.insert(B <= 2);
    literal.insert(-B <= 0);
    literal.insert(A + B <= 3);
    literal.insert(A - B <= 1);
    const Generator witness(point(2*A + B));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  {
    // Second reference transfers upper sum to6, retaining inferred A<=2, B<=2
    // and A-B<=1. Sum6 becomes redundant.
    TOctagonal_Shape reference(2, UNIVERSE);
    Constraint_System context;
    context.insert(A + B <= 6);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(A <= 2);
    literal.insert(-A <= 0);
    literal.insert(B <= 2);
    literal.insert(-B <= 0);
    literal.insert(A - B <= 1);
    const Generator witness(point(2*A + 2*B));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT && defined(PPL_GMP_INTEGERS)
/*! @verifies PPL-SPEC-001156 Checks implication from an exact unary half-sum.
    @verifies PPL-SPEC-001218 Checks both inclusions after rounded narrowing. */
bool
narrowing_retains_finite_previous_bound_after_half_sum_overflow() {
  const Variable x(0), y(1);
  Coefficient large = 1;
  large <<= std::numeric_limits<float>::max_exponent - 1;
  Octagonal_Shape<float> current(2);
  current.add_constraint(2*x <= large);
  current.add_constraint(2*y <= large);
  const Octagonal_Shape<mpq_class> original(current);

  // The native doubled unary sum overflows, although its exact half is
  // large. The previous shape has weaker unary bounds but keeps x+y <= large.
  Octagonal_Shape<float> previous(2);
  previous.add_constraint(4*x <= 3*large);
  previous.add_constraint(4*y <= 3*large);
  previous.add_constraint(x + y <= large);
  const Octagonal_Shape<mpq_class> expected(previous);
  if (!previous.strictly_contains(current)) {
    return false;
  }
  current.CC76_narrowing_assign(previous);
  const Octagonal_Shape<mpq_class> result(current);
  return result.contains(original) && expected.contains(result)
    && result == expected && Octagonal_Shape<mpq_class>(previous) == expected;
}
#endif

} // namespace

BEGIN_MAIN
  DO_TEST(narrowing_two_positive_dimensional_empty_octagons);
  DO_TEST(narrowing_zero_dimensional_empty_with_universe);
  DO_TEST(narrowing_positive_dimensional_universes);
  DO_TEST(narrowing_two_zero_dimensional_empty_octagons);
  DO_TEST(narrowing_zero_dimensional_universes);
  DO_TEST(narrowing_retains_fixed_axis_and_updates_sum_bounds);
  DO_TEST(narrowing_replaces_finite_difference_endpoints);
  DO_TEST(reject_narrowing_between_different_dimensions);
  DO_TEST(narrowing_preserves_hidden_empty_receiver);
  DO_TEST(stable_signed_pentagon_with_free_coordinate);
  DO_TEST(retained_lower_faces_signed_difference_caps);
  DO_TEST(opposite_diagonal_fiber_becomes_triangle);
  DO_TEST(rotated_strip_retains_coordinate_hull);
  DO_TEST(reflected_equality_class_retains_signed_frame);
  DO_TEST(staged_sum_and_difference_closure_history);
#if PPL_SUPPORTED_FLOAT && defined(PPL_GMP_INTEGERS)
  DO_TEST(narrowing_retains_finite_previous_bound_after_half_sum_overflow);
#endif
END_MAIN


