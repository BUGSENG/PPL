/* Test Box containment and ownership transfer.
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
  @verifies PPL-SPEC-000960
*/
bool
contradictory_box_does_not_contain_universe() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box1(3);
  box1.add_constraint(x <= 1);
  box1.add_constraint(x >= 7);

  // The contradictory bounds x <= 1 and x >= 7 make the box empty.
  TBox box2(3);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  bool ok = !box1.contains(box2);

  nout << "*** !box1.contains(box2) ***"
       << endl
       << (ok ? "true" : "false")
       << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-000960
*/
bool
zero_dimensional_universe_contains_empty_box() {
  TBox box1;
  TBox box2(0, EMPTY);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  bool ok = box1.contains(box2);

  nout << "*** box1.contains(box2) ***"
       << endl
       << (ok ? "true" : "false")
       << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-000960
*/
bool
empty_box_contains_empty_box() {
  TBox box1(0, EMPTY);
  TBox box2(0, EMPTY);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  bool ok = box1.contains(box2);

  nout << "*** box1.contains(box2) ***"
       << endl
       << (ok ? "true" : "false")
       << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-000960
*/
bool
reject_containment_between_different_dimensions() {
  Variable x(0);
  Variable y(1);

  TBox box1(3);

  TBox box2(2);

  try {
    // Box::contains() requires dimension-compatible operands.
    box1.contains(box2);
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
  @verifies PPL-SPEC-000960
*/
bool
identical_coordinate_bounds_contain_each_other() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(D >= 0);
  cs.insert(C >= 0);
  cs.insert(B <= 0);
  cs.insert(A >= 0);

  TBox box1(cs);

  print_constraints(box1, "*** box1 ***");

  TBox box2(cs);

  print_constraints(box2, "*** box2 ***");

  bool contained = box1.contains(box2);

  nout << "*** box1.contains(box2) ***" << endl;
  nout << (contained ? "true" : "false") << endl;

  return contained;
}

/*!
  @verifies PPL-SPEC-000960
*/
bool
unbounded_axis_contains_fixed_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box1(3);
  box1.add_constraint(C <= 0);

  print_constraints(box1, "*** box1 ***");

  TBox box2(3);
  box2.add_constraint(A == 0);
  box2.add_constraint(C <= 0);

  print_constraints(box2, "*** box2 ***");

  bool ok = box1.contains(box2);

  nout << "*** box1.contains(box2) ***" << endl;
  nout << (ok ? "true" : "false") << endl;

  return ok;
}


// Each bound is dyadic, so the same geometric witnesses apply to exact
// rational and all supported native floating-point interval incarnations.
/*!
  @verifies PPL-SPEC-000960
*/
bool
strict_containment_coordinate_witnesses() {
  const Variable x(0), y(1);
  TBox outer(2);
  outer.add_constraint(2*x >= -1);
  outer.add_constraint(2*x <= 5);
  outer.add_constraint(2*y >= -3);
  outer.add_constraint(2*y <= 7);
  TBox inner(2);
  inner.add_constraint(2*x >= 1);
  inner.add_constraint(2*x <= 3);
  inner.add_constraint(2*y >= -1);
  inner.add_constraint(2*y <= 5);
  TBox incomparable(inner);
  incomparable.add_constraint(x >= 1);
  // Extend the second coordinate past outer, while narrowing the first.
  incomparable.unconstrain(y);
  incomparable.add_constraint(y >= 0);
  incomparable.add_constraint(y <= 4);
  const TBox equal(outer), empty(2, EMPTY);
  const TBox universe(2);
  return outer.strictly_contains(inner)
    && !inner.strictly_contains(outer)
    && !outer.strictly_contains(equal)
    && !equal.strictly_contains(outer)
    && !outer.strictly_contains(incomparable)
    && !incomparable.strictly_contains(outer)
    && outer.relation_with(point(-x - 3*y, 2))
         .implies(Poly_Gen_Relation::subsumes())
    && !inner.relation_with(point(-x - 3*y, 2))
          .implies(Poly_Gen_Relation::subsumes())
    && incomparable.relation_with(point(x + 4*y))
         .implies(Poly_Gen_Relation::subsumes())
    && !outer.relation_with(point(x + 4*y))
          .implies(Poly_Gen_Relation::subsumes())
    && universe.strictly_contains(outer)
    && outer.strictly_contains(empty)
    && !empty.strictly_contains(outer)
    && !empty.strictly_contains(empty)
    && !outer.strictly_contains(universe)
    && outer.OK() && inner.OK() && incomparable.OK();
}

/*!
  @verifies PPL-SPEC-000960
*/
bool
strict_containment_equal_closures() {
  const Variable x(0);
  TBox closed(1);
  closed.add_constraint(x >= 0);
  closed.add_constraint(x <= 1);
  TBox open(1);
  open.add_constraint(x > 0);
  open.add_constraint(x < 1);
  TBox left_closed(1);
  left_closed.add_constraint(x >= 0);
  left_closed.add_constraint(x < 1);
  TBox right_closed(1);
  right_closed.add_constraint(x > 0);
  right_closed.add_constraint(x <= 1);
  const Generator zero = point(0*x), one = point(x);
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  // The common closure is [0,1]. Endpoint membership, not closure equality,
  // distinguishes proper containment and the incomparable half-open pair.
  return closed.strictly_contains(open)
    && closed.strictly_contains(left_closed)
    && closed.strictly_contains(right_closed)
    && left_closed.strictly_contains(open)
    && right_closed.strictly_contains(open)
    && !open.strictly_contains(closed)
    && !left_closed.strictly_contains(right_closed)
    && !right_closed.strictly_contains(left_closed)
    && closed.relation_with(zero).implies(included)
    && closed.relation_with(one).implies(included)
    && left_closed.relation_with(zero).implies(included)
    && !left_closed.relation_with(one).implies(included)
    && !right_closed.relation_with(zero).implies(included)
    && right_closed.relation_with(one).implies(included)
    && !open.relation_with(zero).implies(included)
    && !open.relation_with(one).implies(included)
    && open.relation_with(point(x, 2)).implies(included)
    && closed.OK() && open.OK() && left_closed.OK() && right_closed.OK();
}

/*!
  @verifies PPL-SPEC-000960
*/
bool
strict_containment_opposing_open_faces() {
  const Variable x(0), y(1);
  TBox closed(2);
  closed.add_constraint(x >= 0);
  closed.add_constraint(x <= 1);
  closed.add_constraint(y >= 0);
  closed.add_constraint(y <= 1);
  TBox missing_left(closed), missing_top(closed);
  missing_left.add_constraint(x > 0);
  missing_top.add_constraint(y < 1);
  TBox missing_both(missing_left);
  missing_both.add_constraint(y < 1);
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  return closed.strictly_contains(missing_left)
    && closed.strictly_contains(missing_top)
    && missing_left.strictly_contains(missing_both)
    && missing_top.strictly_contains(missing_both)
    && !missing_left.strictly_contains(missing_top)
    && !missing_top.strictly_contains(missing_left)
    && missing_left.relation_with(point(x + y)).implies(included)
    && !missing_top.relation_with(point(x + y)).implies(included)
    && missing_top.relation_with(point(0*x + 0*y)).implies(included)
    && !missing_left.relation_with(point(0*x + 0*y)).implies(included)
    && missing_both.OK();
}

/*!
  \brief Check qualified box swap transfers dimensions and owned set values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000955
*/
bool
qualified_swap_transfers_dimensions_and_states() {
  const Variable x(0), y(1);
  TBox bounded(2);
  bounded.add_constraint(2*x >= -1);
  bounded.add_constraint(2*x <= 3);
  bounded.add_constraint(y >= 0);
  bounded.add_constraint(y <= 2);
  TBox other(4, EMPTY);
  const TBox saved(bounded);
  Parma_Polyhedra_Library::swap(bounded, other);
  if (bounded.space_dimension() != 4 || !bounded.is_empty()
      || other.space_dimension() != 2 || other != saved) {
    return false;
  }
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  if (!other.relation_with(point(-x, 2)).implies(included)
      || !other.relation_with(point(3*x + 4*y, 2)).implies(included)
      || other.relation_with(point(2*x + y)).implies(included)) {
    return false;
  }
  bounded = TBox(3);
  Parma_Polyhedra_Library::swap(bounded, other);
  return bounded.space_dimension() == 2 && bounded == saved
    && other.space_dimension() == 3 && other.is_universe()
    && saved.space_dimension() == 2 && !saved.is_empty()
    && bounded.OK() && other.OK();
}

/*!
  \brief Check qualified box swap transfers dimensions and owned set values.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000955
*/
bool
qualified_swap_preserves_independent_copies() {
  const Variable x(0);
  TBox segment(1);
  segment.add_constraint(2*x >= 1);
  segment.add_constraint(2*x <= 3);
  const TBox copy(segment);
  TBox zero_universe(0);
  Parma_Polyhedra_Library::swap(segment, zero_universe);
  if (segment.space_dimension() != 0 || !segment.is_universe()
      || zero_universe.space_dimension() != 1 || zero_universe != copy) {
    return false;
  }
  zero_universe.add_constraint(x <= 1);
  const Poly_Gen_Relation included = Poly_Gen_Relation::subsumes();
  if (!copy.relation_with(point(3*x, 2)).implies(included)
      || zero_universe.relation_with(point(3*x, 2)).implies(included)) {
    return false;
  }
  TBox zero_empty(0, EMPTY);
  Parma_Polyhedra_Library::swap(segment, zero_empty);
  return segment.space_dimension() == 0 && segment.is_empty()
    && zero_empty.space_dimension() == 0 && zero_empty.is_universe()
    && copy.space_dimension() == 1 && copy.OK()
    && segment.OK() && zero_universe.OK() && zero_empty.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(contradictory_box_does_not_contain_universe);
  DO_TEST(zero_dimensional_universe_contains_empty_box);
  DO_TEST(empty_box_contains_empty_box);
  DO_TEST(reject_containment_between_different_dimensions);
  DO_TEST(identical_coordinate_bounds_contain_each_other);
  DO_TEST(unbounded_axis_contains_fixed_axis);
  DO_TEST(strict_containment_coordinate_witnesses);
  DO_TEST(strict_containment_equal_closures);
  DO_TEST(strict_containment_opposing_open_faces);
  DO_TEST(qualified_swap_transfers_dimensions_and_states);
  DO_TEST(qualified_swap_preserves_independent_copies);
END_MAIN
