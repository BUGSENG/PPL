/* Test Box::difference_assign().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

// Difference of an empty with a non-empty box.
/*! @verifies PPL-SPEC-000979 */
bool
empty_left_difference_stays_empty() {
  Variable A(0);
  Variable B(1);

  TBox box1(2);
  box1.add_constraint(A >= 0);
  box1.add_constraint(A <= -2);
  print_constraints(box1, "*** box1 ***");
  box1.add_constraint(B == 0);

  TBox box2(2);
  box2.add_constraint(A >= 0);
  box2.add_constraint(A <= 2);
  box2.add_constraint(B >= 0);
  box2.add_constraint(B <= 2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.difference_assign(box2);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");

  return ok;
}

// Difference of a non-empty with an empty box.
/*! @verifies PPL-SPEC-000979 */
bool
subtracting_empty_box_preserves_box() {
  Variable A(0);
  Variable B(1);

  TBox box1(2);
  box1.add_constraint(A >= 0);
  box1.add_constraint(A <= 2);
  box1.add_constraint(B >= 0);
  box1.add_constraint(B <= 2);

  TBox box2(2, EMPTY);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** ph2 ***");

  Rational_Box known_result(box1);

  box1.difference_assign(box2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(ph2) ***");

  return ok;
}

// Both universe.
/*! @verifies PPL-SPEC-000979 */
bool
zero_dimensional_universe_minus_itself_is_empty() {
  TBox box1;
  TBox box2;

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.difference_assign(box2);

  Constraint_System cs;
  cs.insert(Linear_Expression(-4) >= 0);
  Rational_Box known_result(cs);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");

  return ok;
}

// Intersecting rectangles; difference leaves the original box unchanged.
/*! @verifies PPL-SPEC-000979 */
bool
partial_rectangle_difference_preserves_bounding_box() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x <= 2);
  box1.add_constraint(x >= 0);
  box1.add_constraint(y <= 5);
  box1.add_constraint(y >= 2);

  TBox box2(2);
  box2.add_constraint(x <= 3);
  box2.add_constraint(x >= 1);
  box2.add_constraint(y <= 4);
  box2.add_constraint(y >= 1);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.difference_assign(box2);

  Rational_Box known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y <= 5);
  known_result.add_constraint(y >= 2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");

  return ok;
}

// Both are rectangles, second strictly included in first;
// so the first box is unchanged.
/*! @verifies PPL-SPEC-000979 */
bool
subtracting_contradictory_rectangle_preserves_box() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x <= 8);
  box1.add_constraint(x >= 0);
  box1.add_constraint(y <= 7);
  box1.add_constraint(y >= 2);

  TBox box2(2);
  box2.add_constraint(x <= 3);
  box2.add_constraint(x >= 1);
  box2.add_constraint(y <= 0);
  box2.add_constraint(y >= 1);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  Rational_Box known_result(box1);

  box1.difference_assign(box2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");

  return ok;
}

// Both rectangles; original box unchanged.
/*! @verifies PPL-SPEC-000979 */
bool
subtracting_covering_rectangle_is_empty() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x <= 8);
  box1.add_constraint(x >= 0);
  box1.add_constraint(y <= 7);
  box1.add_constraint(y >= 2);

  TBox box2(2);
  box2.add_constraint(x <= 9);
  box2.add_constraint(x >= 0);
  box2.add_constraint(y <= 8);
  box2.add_constraint(y >= 1);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.difference_assign(box2);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");

  return ok;
}

// Unbounded boxes in 3D; original box is unchanged.
/*! @verifies PPL-SPEC-000979 */
bool
subtracting_partial_boundary_preserves_box() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box1(3);
  box1.add_constraint(x <= 8);
  box1.add_constraint(y <= 7);
  box1.add_constraint(y >= 1);
  box1.add_constraint(z <= 2);

  TBox box2(3);
  box2.add_constraint(x == 8);
  box2.add_constraint(y <= 2);
  box2.add_constraint(y >= 1);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.difference_assign(box2);

  Rational_Box known_result(3);
  known_result.add_constraint(x <= 8);
  known_result.add_constraint(y <= 7);
  known_result.add_constraint(y >= 1);
  known_result.add_constraint(z <= 2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");

  return ok;
}

// Both closed rectangles; the difference makes the first strictly smaller.
/*! @verifies PPL-SPEC-000979 */
bool
subtracting_adjacent_closed_rectangle_opens_endpoint() {
  Variable A(0);
  Variable B(1);

  TBox box1(2);
  box1.add_constraint(A >= 0);
  box1.add_constraint(A <= 4);
  box1.add_constraint(B >= 0);
  box1.add_constraint(B <= 2);

  TBox box2(2);
  box2.add_constraint(A >= 2);
  box2.add_constraint(A <= 4);
  box2.add_constraint(B >= 0);
  box2.add_constraint(B <= 2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A < 2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 2);

  box1.difference_assign(box2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

// Both rectangles; difference removes an open section of the original box.
/*! @verifies PPL-SPEC-000979 */
bool
subtracting_open_side_keeps_closed_endpoint() {
  Variable A(0);
  Variable B(1);

  TBox box1(2);
  box1.add_constraint(A >= 0);
  box1.add_constraint(A <= 4);
  box1.add_constraint(B >= 0);
  box1.add_constraint(B <= 2);

  TBox box2(2);
  box2.add_constraint(A > 2);
  box2.add_constraint(A <= 8);
  box2.add_constraint(B >= 0);
  box2.add_constraint(B <= 5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 2);

  box1.difference_assign(box2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

// Both rectangles; difference removes a closed section of the original box.
/*! @verifies PPL-SPEC-000979 */
bool
subtracting_closed_side_opens_endpoint() {
  Variable A(0);
  Variable B(1);

  TBox box1(2);
  box1.add_constraint(A >= 0);
  box1.add_constraint(A <= 4);
  box1.add_constraint(B >= 0);
  box1.add_constraint(B <= 2);

  TBox box2(2);
  box2.add_constraint(A >= 2);
  box2.add_constraint(A <= 8);
  box2.add_constraint(B >= 0);
  box2.add_constraint(B <= 5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A < 2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 2);

  box1.difference_assign(box2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

// Both empty.
/*! @verifies PPL-SPEC-000979 */
bool
difference_of_empty_boxes_is_empty() {
  Variable A(0);
  Variable B(1);

  TBox box1(2);
  box1.add_constraint(A >= 0);
  box1.add_constraint(A <= -2);
  print_constraints(box1, "*** box1 ***");

  TBox box2(2, EMPTY);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** ph2 ***");

  box1.difference_assign(box2);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(ph2) ***");

  return ok;
}

// Find difference of a rectangle and a boundary edge.
/*! @verifies PPL-SPEC-000979 */
bool
subtracting_full_boundary_edge_opens_endpoint() {
  Variable A(0);
  Variable B(1);

  TBox box1(2);
  box1.add_constraint(A >= 0);
  box1.add_constraint(A <= 4);
  box1.add_constraint(B >= 0);
  box1.add_constraint(B <= 2);

  TBox box2(2);
  box2.add_constraint(A == 4);
  box2.add_constraint(B >= 0);
  box2.add_constraint(B <= 3);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  Rational_Box known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A < 4);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 2);

  box1.difference_assign(box2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

// Different number of dimensions.
/*! @verifies PPL-SPEC-000979 */
bool
reject_difference_between_different_dimensions() {
  TBox box1(3);
  TBox box2(5);

  try {
    // This is an incorrect use of method
    // Box::difference_assign(box2): it is impossible to apply
    // this method to two boxes of different dimensions.
    box1.difference_assign(box2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Difference of 2 closed half spaces, where the second is
// strictly contained in the first.
/*! @verifies PPL-SPEC-000979 */
bool
subtracting_nested_halfspace_creates_open_strip() {
  Variable A(0);
  Variable B(1);

  TBox box1(3);
  box1.refine_with_constraint(A >= 0);
  TBox box2(3);
  box2.refine_with_constraint(A >= 3);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.difference_assign(box2);

  Rational_Box known_box(3);
  known_box.refine_with_constraint(A >= 0);
  known_box.refine_with_constraint(A < 3);

  bool ok = check_result(box1, known_box);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");
  print_constraints(known_box, "*** known_box ***");

  return ok;
}

// Both universe.
/*! @verifies PPL-SPEC-000979 */
bool
positive_dimensional_universe_minus_itself_is_empty() {
  Variable A(0);

  TBox box1(1);
  box1.refine_with_constraint(A == A);
  print_constraints(box1, "*** box1 ***");

  TBox box2(1);
  box2.refine_with_constraint(A == A);

  print_constraints(box1, "*** box1 ***");

  box1.difference_assign(box2);

  Rational_Box known_result(1, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** after box1.difference_assign(box2) ***");

  return ok;
}


/*! @verifies PPL-SPEC-000979 */
bool cartesian_slab_differences_have_literal_complementary_open_faces() {
  const Variable A(0), B(1), C(2);
  for (bool upper_slab : {false, true}) {
    for (bool removed_open : {false, true}) {
      for (bool original_open : {false, true}) {
        TBox actual(3), removed(3), literal(3);
        actual.add_constraint(original_open ? A > -3 : A >= -3);
        actual.add_constraint(original_open ? A < 5 : A <= 5);
        actual.add_constraint(B >= 0);
        actual.add_constraint(B <= 2);
        actual.add_constraint(2*C == 1);
        literal.add_constraint(original_open ? A > -3 : A >= -3);
        literal.add_constraint(original_open ? A < 5 : A <= 5);
        literal.add_constraint(B >= 0);
        literal.add_constraint(B <= 2);
        literal.add_constraint(2*C == 1);
        if (upper_slab) {
          removed.add_constraint(removed_open ? A > 1 : A >= 1);
          literal.add_constraint(removed_open ? A <= 1 : A < 1);
        }
        else {
          removed.add_constraint(removed_open ? A < 1 : A <= 1);
          literal.add_constraint(removed_open ? A >= 1 : A > 1);
        }
        const TBox removed_before(removed);
        actual.difference_assign(removed);
        if (actual != literal || !actual.OK() || removed != removed_before)
          return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000979 */
bool removing_cartesian_boundary_faces_preserves_all_other_real_fibers() {
  for (dimension_type axis = 0; axis < 3; ++axis) {
    for (bool upper_face : {false, true}) {
      TBox actual(3), removed(3), literal(3);
      for (dimension_type id = 0; id < 3; ++id) {
        const Variable variable(id);
        actual.add_constraint(variable >= -2);
        actual.add_constraint(variable <= 2);
        literal.add_constraint(id == axis && !upper_face ? variable > -2 : variable >= -2);
        literal.add_constraint(id == axis && upper_face ? variable < 2 : variable <= 2);
      }
      removed.add_constraint(Variable(axis) == (upper_face ? 2 : -2));
      actual.difference_assign(removed);
      if (actual != literal || !actual.OK())
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000979 */
bool cartesian_differences_respect_deferred_empty_operands_and_scalar_sets() {
  const Variable A(0), B(1);
  TBox original(2);
  original.add_constraint(A >= -2);
  original.add_constraint(A <= 3);
  original.add_constraint(2*B == 1);
  for (bool empty_left : {false, true}) {
    TBox actual(original), removed(2);
    if (empty_left) {
      actual.add_constraint(A >= 5);
    }
    else {
      removed.add_constraint(A >= 2);
      removed.add_constraint(A <= 1);
    }
    actual.difference_assign(removed);
    const TBox literal = empty_left ? TBox(2, EMPTY) : original;
    if (actual != literal || !actual.OK())
      return false;
  }
  TBox scalar(0), scalar_other(0), scalar_empty(0, EMPTY);
  scalar.difference_assign(scalar_empty);
  if (!scalar.is_universe())
    return false;
  scalar.difference_assign(scalar_other);
  return scalar.is_empty() && scalar.space_dimension() == 0 && scalar.OK();
}

/*! @verifies PPL-SPEC-000979 */
bool cartesian_difference_results_survive_both_operand_owners() {
  const Variable A(0), B(1), C(2);
  TBox saved(0), sibling(0);
  {
    TBox left(3), right(3);
    left.add_constraint(A >= -3);
    left.add_constraint(A <= 5);
    left.add_constraint(B > -2);
    left.add_constraint(B <= 2);
    left.add_constraint(2*C == 1);
    right.add_constraint(A >= -1);
    saved = left;
    saved.difference_assign(right);
    sibling = saved;
    left = TBox(2);
    right = TBox(0, EMPTY);
  }
  TBox literal(3), transferred(1);
  literal.add_constraint(A >= -3);
  literal.add_constraint(A < -1);
  literal.add_constraint(B > -2);
  literal.add_constraint(B <= 2);
  literal.add_constraint(2*C == 1);
  transferred.add_constraint(A == 7);
  swap(saved, transferred);
  transferred = TBox(1, EMPTY);
  TBox singleton(1);
  singleton.add_constraint(A == 7);
  return sibling == literal && sibling.OK() && saved == singleton;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_left_difference_stays_empty);
  DO_TEST(subtracting_empty_box_preserves_box);
  DO_TEST(zero_dimensional_universe_minus_itself_is_empty);
  DO_TEST(partial_rectangle_difference_preserves_bounding_box);
  DO_TEST(subtracting_contradictory_rectangle_preserves_box);
  DO_TEST(subtracting_covering_rectangle_is_empty);
  DO_TEST(subtracting_partial_boundary_preserves_box);
  DO_TEST(subtracting_adjacent_closed_rectangle_opens_endpoint);
  DO_TEST(subtracting_open_side_keeps_closed_endpoint);
  DO_TEST(subtracting_closed_side_opens_endpoint);
  DO_TEST(difference_of_empty_boxes_is_empty);
  DO_TEST(subtracting_full_boundary_edge_opens_endpoint);
  DO_TEST(reject_difference_between_different_dimensions);
  DO_TEST(subtracting_nested_halfspace_creates_open_strip);
  DO_TEST(positive_dimensional_universe_minus_itself_is_empty);
  DO_TEST(cartesian_slab_differences_have_literal_complementary_open_faces);
  DO_TEST(removing_cartesian_boundary_faces_preserves_all_other_real_fibers);
  DO_TEST(cartesian_differences_respect_deferred_empty_operands_and_scalar_sets);
  DO_TEST(cartesian_difference_results_survive_both_operand_owners);
END_MAIN
