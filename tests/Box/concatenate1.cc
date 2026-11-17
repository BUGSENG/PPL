/* Test Box::concatenate_assign().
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
  @verifies PPL-SPEC-000963
*/
bool
concatenate_disjoint_coordinate_blocks() {
  // Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  // Variable x4(3);
  Variable x5(4);
  Variable x6(5);
  // Variable x7(6);
  Variable x8(7);
  Variable x9(8);

  TBox box1(6);
  box1.add_constraint(x3 <= 2);
  box1.add_constraint(x5 <= 3);

  TBox box2(3);
  box2.add_constraint(x3 <= 7);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.concatenate_assign(box2);

  Rational_Box known_result(9);
  known_result.add_constraint(x3 <= 2);
  known_result.add_constraint(x5 <= 3);
  known_result.add_constraint(x9 <= 7);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.concatenate_assign(box2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000963
*/
bool
empty_zero_dimensional_left_operand_absorbs_product() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x <= 3);

  TBox box2(0, EMPTY);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box2.concatenate_assign(box1);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box2, known_result);

  print_constraints(box2, "*** box2.concatenate_assign(box1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000963
*/
bool
zero_dimensional_universe_preserves_left_operand() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x <= 0);
  cs.insert(y == 3);
  cs.insert(3*x - 3*y <= 5);

  TBox box1(2);
  box1.refine_with_constraints(cs);

  TBox box2(0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.concatenate_assign(box2);

  Rational_Box known_result(2);
  known_result.add_constraint(x <= 0);
  known_result.add_constraint(y == 3);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.concatenate_assign(box2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000963
*/
bool
concatenate_orthant_and_bounded_rectangle() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box1(3);
  box1.add_constraint(A >= 0);
  box1.add_constraint(B >= 0);
  box1.add_constraint(C >= 0);

  TBox box2(2);
  box2.add_constraint(A >= 0);
  box2.add_constraint(A <= 1);
  box2.add_constraint(B >= 0);
  box2.add_constraint(B <= 2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.concatenate_assign(box2);

  Rational_Box known_result(5);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(D <= 1);
  known_result.add_constraint(E >= 0);
  known_result.add_constraint(E <= 2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.concatenate_assign(box2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000963
*/
bool
empty_zero_dimensional_right_operand_absorbs_product() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x <= 3);

  TBox box2(0, EMPTY);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.concatenate_assign(box2);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.concatenate_assign(box2) ***");

  return ok;
}

/* Concatenate an empty box to a universe */
/*
   This shows a bug in either concatenate_assign() or OK()
   When executing box1.concatenate_assign(box2),
   the assertion `box1.OK()' fails.
*/
/*!
  @verifies PPL-SPEC-000963
*/
bool
concatenating_contradictory_box_preserves_empty_invariant() {
  Variable x(0);

  TBox box1(1);

  TBox box2(1);
  box2.add_constraint(x <= 0);
  box2.add_constraint(x >= 1);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.OK();
  box2.OK();

  box1.concatenate_assign(box2);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.concatenate_assign(box2) ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-000963
*/
bool cartesian_concatenation_renames_open_bounds_and_fractional_coordinates() {
  const Variable A(0), B(1), C(2), D(3);
  TBox left(2), right(2), literal(4);
  left.add_constraint(2*A > -3);
  left.add_constraint(2*A <= 5);
  left.add_constraint(2*B == 1);
  right.add_constraint(A >= -2);
  right.add_constraint(2*B < 3);
  literal.add_constraint(2*A > -3);
  literal.add_constraint(2*A <= 5);
  literal.add_constraint(2*B == 1);
  literal.add_constraint(C >= -2);
  literal.add_constraint(2*D < 3);
  const TBox::interval_type live_axis(right.get_interval(A));
  right.set_interval(A, live_axis);
  const TBox right_before(right);
  left.concatenate_assign(right);
  return left == literal && left.OK() && right == right_before
    && left.relation_with(point(B-4*C, 2)).implies(Poly_Gen_Relation::subsumes())
    && !left.relation_with(point(-3*A+B-4*C, 2)).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-000963
*/
bool concatenation_detects_deferred_empty_factors_after_coordinate_extension() {
  const Variable A(0), B(1);
  for (bool empty_right : {false, true}) {
    TBox left(2), right(2);
    left.add_constraint(B == 3);
    right.add_constraint(B == -2);
    if (empty_right) {
      right.add_constraint(A >= 1);
      right.add_constraint(A <= 0);
    }
    else {
      left.add_constraint(A > 1);
      left.add_constraint(A <= 1);
    }
    // Neither factor is inspected for emptiness before concatenation.
    left.concatenate_assign(right);
    if (left.space_dimension() != 4 || !left.is_empty() || !left.OK())
      return false;
  }

  for (bool empty_right : {false, true}) {
    TBox left(2), right(2);
    left.add_constraint(B == 3);
    right.add_constraint(B == -2);
    if (empty_right)
      right.set_interval(A, TBox::interval_type(EMPTY));
    else
      left.set_interval(A, TBox::interval_type(EMPTY));
    left.concatenate_assign(right);
    if (!left.is_empty() || left.space_dimension() != 4 || !left.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000963
*/
bool zero_dimensional_factors_obey_literal_cartesian_product_identities() {
  const Variable A(0), B(1);
  TBox model(2);
  model.add_constraint(2*A >= -1);
  model.add_constraint(2*A < 7);
  model.add_constraint(B == -3);
  for (bool scalar_first : {false, true}) {
    for (Degenerate_Element element : {EMPTY, UNIVERSE}) {
      TBox scalar(0, element), actual = scalar_first ? scalar : model;
      if (scalar_first)
        actual.concatenate_assign(model);
      else
        actual.concatenate_assign(scalar);
      const TBox literal = element == EMPTY ? TBox(2, EMPTY) : model;
      if (actual != literal || actual.space_dimension() != 2 || !actual.OK())
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000963
*/
bool concatenated_values_own_coordinates_after_donor_replacement_and_swap() {
  const Variable A(0), B(1), C(2);
  TBox value(0), saved(0);
  {
    TBox left(1), right(2);
    left.add_constraint(A > -2);
    left.add_constraint(A <= 1);
    right.add_constraint(2*A == 3);
    right.add_constraint(B >= -1);
    value = left;
    value.concatenate_assign(right);
    saved = value;
    left = TBox(1, EMPTY);
    right = TBox(0);
  }
  TBox literal(3), transferred(1);
  literal.add_constraint(A > -2);
  literal.add_constraint(A <= 1);
  literal.add_constraint(2*B == 3);
  literal.add_constraint(C >= -1);
  transferred.add_constraint(A == -7);
  swap(value, transferred);
  TBox singleton(1);
  singleton.add_constraint(A == -7);
  if (transferred != literal || saved != literal || value != singleton)
    return false;
  transferred = TBox(2, EMPTY);
  return saved == literal && saved.OK() && value == singleton;
}

} // namespace

BEGIN_MAIN
  DO_TEST(concatenate_disjoint_coordinate_blocks);
  DO_TEST(empty_zero_dimensional_left_operand_absorbs_product);
  DO_TEST(zero_dimensional_universe_preserves_left_operand);
  DO_TEST(concatenate_orthant_and_bounded_rectangle);
  DO_TEST(empty_zero_dimensional_right_operand_absorbs_product);
  DO_TEST(concatenating_contradictory_box_preserves_empty_invariant);
  DO_TEST(cartesian_concatenation_renames_open_bounds_and_fractional_coordinates);
  DO_TEST(concatenation_detects_deferred_empty_factors_after_coordinate_extension);
  DO_TEST(zero_dimensional_factors_obey_literal_cartesian_product_identities);
  DO_TEST(concatenated_values_own_coordinates_after_donor_replacement_and_swap);
END_MAIN
