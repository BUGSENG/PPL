/* Test BD_Shape::CC76_narrowing_assign().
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

/*! @verifies PPL-SPEC-001124 Checks narrowing replaces finite endpoints from larger operand. */
bool
narrowing_replaces_finite_endpoints_from_larger_operand() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(3);
  bds1.add_constraint(x <= 1);
  bds1.add_constraint(y - x <= 7);
  bds1.add_constraint(x - y <= 6);

  TBD_Shape bds2(3);
  bds2.add_constraint(-x <= 3);
  bds2.add_constraint(y - x <= 2);
  bds2.add_constraint(x - y <= 5);
  bds2.add_constraint(x <= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds2.CC76_narrowing_assign(bds1);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y - x <= 7);
  known_result.add_constraint(-x <= 3);
  known_result.add_constraint(x - y <= 6);
  known_result.add_constraint(-y <= 8);
  known_result.add_constraint(y <= 8);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2, "*** bds2.CC76_narrowing_assign(bds1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001124 Checks narrowing keeps unbounded operand coordinates. */
bool
narrowing_keeps_unbounded_operand_coordinates() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(4);
  bds1.add_constraint(z <= 1);

  TBD_Shape bds2(4);
  bds2.add_constraint(-y <= 3);
  bds2.add_constraint(-x <= 2);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(y - x <= 4);
  bds2.add_constraint(z <= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds2.CC76_narrowing_assign(bds1);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(z <= 1);
  known_result.add_constraint(-y <= 3);
  known_result.add_constraint(y <= 7);
  known_result.add_constraint(-x <= 2);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(y - x <= 4);
  known_result.add_constraint(x - y <= 6);
  known_result.add_constraint(z - y <= 3);
  known_result.add_constraint(z - x <= 2);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2, "*** bds2.CC76_narrowing_assign(bds1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001124 Checks narrowing preserves hidden empty receiver. */
bool
narrowing_preserves_hidden_empty_receiver() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(3);
  TBD_Shape bds2(3);

  bds1.add_constraint(z <= 1);
  BD_Shape<mpq_class> known_result(3, EMPTY);

  bds2.add_constraint(-y <= 3);
  bds2.add_constraint(x >= 4);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(y - x <= 4);
  bds2.add_constraint(z <= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds2.CC76_narrowing_assign(bds1);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2, "*** bds2.CC76_narrowing_assign(bds1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001124 Checks narrowing of two inconsistent shapes is empty. */
bool
narrowing_of_two_inconsistent_shapes_is_empty() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(z <= 1);
  bds1.add_constraint(z >= 3);

  TBD_Shape bds2(3);
  bds2.add_constraint(-y <= 3);
  bds2.add_constraint(x >= 4);
  bds2.add_constraint(x <= 3);
  bds2.add_constraint(y - x <= 4);
  bds2.add_constraint(z <= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds2.CC76_narrowing_assign(bds1);

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2, "*** bds2.CC76_narrowing_assign(bds1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001124 Checks narrowing zero dimensional empty receiver. */
bool
narrowing_zero_dimensional_empty_receiver() {
  TBD_Shape bds1;
  TBD_Shape bds2(0, EMPTY);
  BD_Shape<mpq_class> known_result(bds2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds2.CC76_narrowing_assign(bds1);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2, "*** bds2.CC76_narrowing_assign(bds1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001124 Checks reject narrowing between different dimensions. */
bool
reject_narrowing_between_different_dimensions() {
  Variable y(1);

  TBD_Shape bds1(1);
  TBD_Shape bds2(2);

  Constraint_System cs;
  cs.insert(y >= 6);

  try {
    // This is an invalid use of the method
    // BD_Shape::CC76_narrowing_assign(bds2, cs): it is
    // illegal to apply this method to two polyhedra that are not
    // dimension-compatible.
    bds2.CC76_narrowing_assign(bds1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Literal facets below follow from exact directional support bounds. This check uses public polyhedral set operations, not native matrices.
// Every call proves the documented current-subset-of-reference precondition.
/*!
  @verifies PPL-SPEC-001124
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

/*! @verifies PPL-SPEC-001124 Checks stable closed difference chain. */
bool
stable_closed_difference_chain() {
  const Variable A(0), B(1), C(2), D(3);
  TBD_Shape current(4, UNIVERSE);
  Constraint_System input;
  input.insert(A - B <= 3);
  input.insert(-A + B <= -1);
  input.insert(B - C <= 2);
  input.insert(-B + C <= 2);
  input.insert(C <= 2);
  input.insert(-C <= 1);
  input.insert(D <= -1);
  input.insert(-D <= 3);
  current.add_constraints(input);
  {
    // A-B in [1,3], B-C in [-2,2], C in [-1,2], and a disconnected D in
    // [-3,-1] remain unchanged.
    TBD_Shape reference(4, UNIVERSE);
    Constraint_System context;
    context.insert(A - B <= 3);
    context.insert(-A + B <= -1);
    context.insert(B - C <= 2);
    context.insert(-B + C <= 2);
    context.insert(C <= 2);
    context.insert(-C <= 1);
    context.insert(D <= -1);
    context.insert(-D <= 3);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(A - B <= 3);
    literal.insert(-A + B <= -1);
    literal.insert(B - C <= 2);
    literal.insert(-B + C <= 2);
    literal.insert(C <= 2);
    literal.insert(-C <= 1);
    literal.insert(D <= -1);
    literal.insert(-D <= 3);
    if (!check_literal_narrowing(current, reference, literal))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001124 Checks retained lower faces and difference caps. */
bool
retained_lower_faces_and_difference_caps() {
  const Variable A(0), B(1);
  TBD_Shape current(2, UNIVERSE);
  Constraint_System input;
  input.insert(A <= 2);
  input.insert(-A <= 0);
  input.insert(B <= 3);
  input.insert(-B <= 0);
  current.add_constraints(input);
  {
    // The reference loses both lower faces and both difference caps. Retain
    // A,B>=0 and A-B<=2, B-A<=3; transfer upper faces to 4 and 5.
    TBD_Shape reference(2, UNIVERSE);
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

/*! @verifies PPL-SPEC-001124 Checks retained affine fiber closes transferred bounds. */
bool
retained_affine_fiber_closes_transferred_bounds() {
  const Variable A(0), B(1);
  TBD_Shape current(2, UNIVERSE);
  Constraint_System input;
  input.insert(A - B <= 2);
  input.insert(-A + B <= -2);
  input.insert(B <= 2);
  input.insert(-B <= 0);
  current.add_constraints(input);
  {
    // A-B=2 and the old finite A bounds survive the reference infinite
    // directions. They restore B in [0,2] after finite B bounds were
    // transferred to [-1,4].
    TBD_Shape reference(2, UNIVERSE);
    Constraint_System context;
    context.insert(B <= 4);
    context.insert(-B <= 1);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(A - B <= 2);
    literal.insert(-A + B <= -2);
    literal.insert(B <= 2);
    literal.insert(-B <= 0);
    if (!check_literal_narrowing(current, reference, literal))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001124 Checks one sided donor restores finite frame. */
bool
one_sided_donor_restores_finite_frame() {
  const Variable A(0), B(1);
  TBD_Shape current(2, UNIVERSE);
  Constraint_System input;
  input.insert(A - B <= 2);
  input.insert(-A + B <= 1);
  input.insert(B <= 2);
  input.insert(-B <= 0);
  current.add_constraints(input);
  {
    // Transfer A-B<=4; retain A in [-1,4], B in [0,2], and B-A<=1. The new
    // upper difference cap is redundant with A<=4 and B>=0.
    TBD_Shape reference(2, UNIVERSE);
    Constraint_System context;
    context.insert(A - B <= 4);
    context.insert(-B <= 0);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(A <= 4);
    literal.insert(-A <= 1);
    literal.insert(B <= 2);
    literal.insert(-B <= 0);
    literal.insert(-A + B <= 1);
    const Generator witness(point(4*A));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001124 Checks three variable chain with lost unary frame. */
bool
three_variable_chain_with_lost_unary_frame() {
  const Variable A(0), B(1), C(2);
  TBD_Shape current(3, UNIVERSE);
  Constraint_System input;
  input.insert(A - B <= 1);
  input.insert(-A + B <= 0);
  input.insert(B - C <= 1);
  input.insert(-B + C <= 0);
  input.insert(C <= 0);
  input.insert(-C <= 0);
  current.add_constraints(input);
  {
    // C=0 and unary A,B caps survive; finite chain upper bounds transfer.
    // Exact result is 0<=B<=1, B<=A<=2, C=0.
    TBD_Shape reference(3, UNIVERSE);
    Constraint_System context;
    context.insert(A - B <= 2);
    context.insert(B - C <= 3);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(-A <= 0);
    literal.insert(A <= 2);
    literal.insert(-B <= 0);
    literal.insert(B <= 1);
    literal.insert(-A + B <= 0);
    literal.insert(C <= 0);
    literal.insert(-C <= 0);
    const Generator witness(point(2*A));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001124 Checks staged induced upper bound history. */
bool
staged_induced_upper_bound_history() {
  const Variable A(0), B(1);
  TBD_Shape current(2, UNIVERSE);
  Constraint_System input;
  input.insert(A <= 2);
  input.insert(-A <= 0);
  input.insert(B <= 1);
  input.insert(-B <= 0);
  current.add_constraints(input);
  {
    // A-B<=2 and B<=1 induce A<=3 after A<=4 was transferred.
    TBD_Shape reference(2, UNIVERSE);
    Constraint_System context;
    context.insert(A <= 4);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(-A <= 0);
    literal.insert(B <= 1);
    literal.insert(-B <= 0);
    literal.insert(A - B <= 2);
    const Generator witness(point(3*A + B));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  {
    // Second reference contains the first result. Retain difference caps 2 and
    // 1 while transferring unary maxima to 5 and 4.
    TBD_Shape reference(2, UNIVERSE);
    Constraint_System context;
    context.insert(A <= 5);
    context.insert(B <= 4);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(A <= 5);
    literal.insert(-A <= 0);
    literal.insert(B <= 4);
    literal.insert(-B <= 0);
    literal.insert(A - B <= 2);
    literal.insert(-A + B <= 1);
    const Generator witness(point(5*A + 4*B));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001124 Checks negative unbounded chain finite lower retention. */
bool
negative_unbounded_chain_finite_lower_retention() {
  const Variable A(0), B(1), C(2);
  TBD_Shape current(3, UNIVERSE);
  Constraint_System input;
  input.insert(A - B <= -1);
  input.insert(-A + B <= 3);
  input.insert(B - C <= 0);
  input.insert(-B + C <= 2);
  input.insert(-C <= 1);
  current.add_constraints(input);
  {
    // Keep finite A>=-6 and B>=-3 in reference-unbounded directions; transfer
    // C>=-2 and upper chain differences to 0 and 2. Lower differences remain
    // -3 and -2.
    TBD_Shape reference(3, UNIVERSE);
    Constraint_System context;
    context.insert(A - B <= 0);
    context.insert(B - C <= 2);
    context.insert(-C <= 2);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(A - B <= 0);
    literal.insert(-A + B <= 3);
    literal.insert(B - C <= 2);
    literal.insert(-B + C <= 2);
    literal.insert(-C <= 2);
    literal.insert(-B <= 3);
    literal.insert(-A <= 6);
    const Generator witness(point(-3*A - 3*B - 2*C));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001124 Checks unbounded recession chain retains missing gap. */
bool
unbounded_recession_chain_retains_missing_gap() {
  const Variable A(0), B(1), C(2);
  TBD_Shape current(3, UNIVERSE);
  Constraint_System input;
  input.insert(-A + B <= -1);
  input.insert(-B + C <= -1);
  input.insert(C <= 0);
  input.insert(A <= 4);
  current.add_constraints(input);
  {
    // Transfer A-B>=0 and A<=5; retain B-C>=1, A-C>=2 and C<=0 where the
    // reference has no bounds.
    TBD_Shape reference(3, UNIVERSE);
    Constraint_System context;
    context.insert(-A + B <= 0);
    context.insert(A <= 5);
    reference.add_constraints(context);
    Constraint_System literal;
    literal.insert(-A + B <= 0);
    literal.insert(-B + C <= -1);
    literal.insert(-A + C <= -2);
    literal.insert(C <= 0);
    literal.insert(A <= 5);
    const Generator witness(point(5*A + 5*B));
    if (!check_literal_narrowing(current, reference, literal, &witness))
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(narrowing_replaces_finite_endpoints_from_larger_operand);
  DO_TEST(narrowing_keeps_unbounded_operand_coordinates);
  DO_TEST(narrowing_preserves_hidden_empty_receiver);
  DO_TEST(narrowing_of_two_inconsistent_shapes_is_empty);
  DO_TEST(narrowing_zero_dimensional_empty_receiver);
  DO_TEST(reject_narrowing_between_different_dimensions);
  DO_TEST(stable_closed_difference_chain);
  DO_TEST(retained_lower_faces_and_difference_caps);
  DO_TEST(retained_affine_fiber_closes_transferred_bounds);
  DO_TEST(one_sided_donor_restores_finite_frame);
  DO_TEST(three_variable_chain_with_lost_unary_frame);
  DO_TEST(staged_induced_upper_bound_history);
  DO_TEST(negative_unbounded_chain_finite_lower_retention);
  DO_TEST(unbounded_recession_chain_retains_missing_gap);
END_MAIN
