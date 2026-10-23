/* Test Box::upper_bound_assign_if_exact().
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

/*! @verifies PPL-SPEC-000978 */
bool
zero_dimensional_exact_hulls_handle_all_degenerate_pairs() {
  TBox box_empty(0, EMPTY);
  TBox box_universe(0, UNIVERSE);

  // Testing all combinations for 0-dim polyhedra.
  bool ok = true;
  TBox box;

  // empty, empty
  box = box_empty;
  ok &= box.upper_bound_assign_if_exact(box_empty);
  ok &= (box == box_empty);
  print_constraints(box, "*** empty union empty ***");

  // empty, universe
  box = box_empty;
  ok &= box.upper_bound_assign_if_exact(box_universe);
  ok &= (box == box_universe);
  print_constraints(box, "*** empty union universe ***");

  // universe, empty
  box = box_universe;
  ok &= box.upper_bound_assign_if_exact(box_empty);
  ok &= (box == box_universe);
  print_constraints(box, "*** universe union empty ***");

  // universe, universe
  box = box_universe;
  ok &= box.upper_bound_assign_if_exact(box_universe);
  ok &= (box == box_universe);
  print_constraints(box, "*** universe union universe ***");

  return ok;
}

/*! @verifies PPL-SPEC-000978 */
bool
separated_rectangles_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  TBox box1(2, UNIVERSE);
  box1.add_constraint(x >= -2);
  box1.add_constraint(x <= -1);
  box1.add_constraint(y >= 0);
  box1.add_constraint(y <= 2);

  print_constraints(box1, "*** box1 ***");

  TBox box2(2, UNIVERSE);
  box2.add_constraint(x >= 1);
  box2.add_constraint(x <= 2);
  box2.add_constraint(y >= 0);
  box2.add_constraint(y <= 2);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(box1);

  bool ok = !box1.upper_bound_assign_if_exact(box2);
  ok &= (box1 == known_result);

  print_constraints(box1, "*** box1.upper_bound_assign_if_exact(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000978 */
bool
touching_rectangles_have_exact_hull() {
  Variable x(0);
  Variable y(1);

  TBox box1(2, UNIVERSE);
  box1.add_constraint(x >= -2);
  box1.add_constraint(x <= 0);
  box1.add_constraint(y >= 0);
  box1.add_constraint(y <= 2);

  print_constraints(box1, "*** box1 ***");

  TBox box2(2, UNIVERSE);
  box2.add_constraint(x >= 0);
  box2.add_constraint(x <= 2);
  box2.add_constraint(y >= 0);
  box2.add_constraint(y <= 2);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(2, UNIVERSE);
  known_result.add_constraint(x >= -2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = box1.upper_bound_assign_if_exact(box2);
  ok &= (box1 == known_result);

  print_constraints(box1, "*** box1.upper_bound_assign_if_exact(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000978 */
bool
contained_singleton_has_exact_hull() {
  Variable x(0);
  Variable y(1);

  TBox box1(2, UNIVERSE);
  box1.add_constraint(x == 0);
  box1.add_constraint(y == 0);

  print_constraints(box1, "*** box1 ***");

  TBox box2(2, UNIVERSE);
  box2.add_constraint(x >= 0);
  box2.add_constraint(x <= 2);
  box2.add_constraint(y >= -2);
  box2.add_constraint(y <= 2);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(box2);

  bool ok = box1.upper_bound_assign_if_exact(box2);
  ok &= (box1 == known_result);

  print_constraints(box1, "*** box1.upper_bound_assign_if_exact(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000978 */
bool
separated_horizontal_components_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  TBox box1(2, UNIVERSE);
  box1.add_constraint(x >= 0);
  box1.add_constraint(y == 0);

  print_constraints(box1, "*** box1 ***");

  TBox box2(2, UNIVERSE);
  box2.add_constraint(x >= 0);
  box2.add_constraint(y >= 2);
  box2.add_constraint(y <= 4);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(box1);

  bool ok = !box1.upper_bound_assign_if_exact(box2);
  ok &= (box1 == known_result);

  print_constraints(box1, "*** box1.upper_bound_assign_if_exact(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000978 */
bool
crossing_coordinate_lines_reject_exact_hull() {
  Variable x(0);
  Variable y(1);

  TBox box1(2, UNIVERSE);
  box1.add_constraint(x == 0);

  print_constraints(box1, "*** box1 ***");

  TBox box2(2, UNIVERSE);
  box2.add_constraint(y == 0);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(box1);

  bool ok = !box1.upper_bound_assign_if_exact(box2);
  ok &= (box1 == known_result);

  print_constraints(box1, "*** box1.upper_bound_assign_if_exact(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000978 */
bool
opposite_overlapping_halflines_have_universe_hull() {
  Variable x(0);
  Variable y(1);

  TBox box1(2, UNIVERSE);
  box1.add_constraint(y >= 0);

  print_constraints(box1, "*** box1 ***");

  TBox box2(2, UNIVERSE);
  box2.add_constraint(y <= 5);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(2, UNIVERSE);

  bool ok = box1.upper_bound_assign_if_exact(box2);
  ok &= (box1 == known_result);

  print_constraints(box1, "*** box1.upper_bound_assign_if_exact(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000978 */
bool
cross_shaped_union_rejects_exact_box_hull() {
  Variable x(0);
  Variable y(1);

  TBox box1(2, UNIVERSE);
  box1.add_constraint(x >= 0);
  box1.add_constraint(x <= 4);
  box1.add_constraint(y >= 1);
  box1.add_constraint(y <= 3);

  print_constraints(box1, "*** box1 ***");

  TBox box2(2, UNIVERSE);
  box2.add_constraint(x >= 1);
  box2.add_constraint(x <= 3);
  box2.add_constraint(y >= 0);
  box2.add_constraint(y <= 4);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(box1);

  bool ok = !box1.upper_bound_assign_if_exact(box2);
  ok &= (box1 == known_result);

  print_constraints(box1, "*** box1.upper_bound_assign_if_exact(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000978 */
bool
partially_overlapping_rectangles_reject_exact_box_hull() {
  Variable x(0);
  Variable y(1);

  TBox box1(2, UNIVERSE);
  box1.add_constraint(x >= 0);
  box1.add_constraint(x <= 1);
  box1.add_constraint(y >= 0);
  box1.add_constraint(y <= 2);

  print_constraints(box1, "*** box1 ***");

  TBox box2(2, UNIVERSE);
  box2.add_constraint(x >= 0);
  box2.add_constraint(x <= 3);
  box2.add_constraint(y >= 1);
  box2.add_constraint(y <= 2);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(box1);

  bool ok = !box1.upper_bound_assign_if_exact(box2);
  ok &= (box1 == known_result);

  print_constraints(box1, "*** box1.upper_bound_assign_if_exact(box2) ***");

  return ok;
}

} // namespace


namespace {
/*! @verifies PPL-SPEC-000978 */
bool overlapping_open_slabs_have_literal_exact_product_unions() {
  for (dimension_type axis : {0U,1U,2U})
    for (bool left_open : {false,true}) for (bool right_open : {false,true})
      for (bool reverse : {false,true}) {
        const Variable v(axis),fixed((axis+1)%3);
        TBox left(3),right(3),expected(3);
        left.add_constraint(v>=-2);left.add_constraint(left_open ? v<1 : v<=1);
        right.add_constraint(right_open ? v>0 : v>=0);right.add_constraint(v<=3);
        for (TBox* box : {&left,&right,&expected})box->add_constraint(fixed==1);
        expected.add_constraint(v>=-2);expected.add_constraint(v<=3);
        TBox actual(reverse ? right : left);
        const TBox other(reverse ? left : right),saved_other(other);
        // Every endpoint choice overlaps on (0,1), so no contact hole exists.
        if (!actual.upper_bound_assign_if_exact(other) || actual!=expected
            || other!=saved_other || !actual.OK())return false;
      }
  return true;
}
/*! @verifies PPL-SPEC-000978 */
bool product_slabs_with_crossed_coordinate_growth_keep_the_missing_corner() {
  const Variable A(0),B(1);
  for (bool reverse : {false,true}) {
    TBox first(3),second(3);
    first.add_constraint(A>=-2);first.add_constraint(A<=0);
    first.add_constraint(B>=0);first.add_constraint(B<=2);
    second.add_constraint(A>=0);second.add_constraint(A<=3);
    second.add_constraint(B>=0);second.add_constraint(B<=1);
    TBox actual(reverse ? second : first);const TBox before(actual);
    const TBox other(reverse ? first : second);
    // (2,2,0) belongs to the coordinate hull, but to neither operand.
    const Generator missing=point(2*A+2*B);
    if (first.relation_with(missing).implies(Poly_Gen_Relation::subsumes())
        || second.relation_with(missing).implies(Poly_Gen_Relation::subsumes())
        || actual.upper_bound_assign_if_exact(other) || actual!=before)return false;
    TBox containing(3);containing.add_constraint(A>=-3);containing.add_constraint(A<=4);
    containing.add_constraint(B>=-1);containing.add_constraint(B<=3);
    if (!actual.upper_bound_assign_if_exact(containing) || actual!=containing)return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-000978 */
bool separated_and_overlapping_open_unbounded_tails_have_literal_union_decisions() {
  const Variable A(0),B(1);
  TBox negative(3),positive(3),overlapping(3),expected(3);
  negative.add_constraint(A<0);positive.add_constraint(A>0);overlapping.add_constraint(A<1);
  for (TBox* box : {&negative,&positive,&overlapping,&expected})box->add_constraint(B==2);
  const TBox before(negative),saved_positive(positive);
  if (negative.upper_bound_assign_if_exact(positive) || negative!=before)return false;
  // The overlap (0,1) makes the two tails cover the whole A axis.
  if (!overlapping.upper_bound_assign_if_exact(positive))return false;
  return overlapping==expected && positive==saved_positive && overlapping.OK();
}
/*! @verifies PPL-SPEC-000978 */
bool exact_box_union_rejections_precede_empty_shortcuts_and_allow_recovery() {
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    TBox actual(dim,kind);const TBox before(actual),wrong(dim+1,EMPTY);
    bool caught=false;try { actual.upper_bound_assign_if_exact(wrong); }
    catch (const std::invalid_argument&) { caught=true; }
    if (!caught || actual!=before || wrong!=TBox(dim+1,EMPTY))return false;
    const TBox empty(dim,EMPTY);
    if (!actual.upper_bound_assign_if_exact(empty) || actual!=before)return false;
    if (!actual.upper_bound_assign_if_exact(actual) || actual!=before)return false;
    const TBox universe(dim);
    if (!actual.upper_bound_assign_if_exact(universe) || actual!=universe)return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_exact_hulls_handle_all_degenerate_pairs);
  DO_TEST(separated_rectangles_reject_exact_hull);
  DO_TEST(touching_rectangles_have_exact_hull);
  DO_TEST(contained_singleton_has_exact_hull);
  DO_TEST(separated_horizontal_components_reject_exact_hull);
  DO_TEST(crossing_coordinate_lines_reject_exact_hull);
  DO_TEST(opposite_overlapping_halflines_have_universe_hull);
  DO_TEST(cross_shaped_union_rejects_exact_box_hull);
  DO_TEST(partially_overlapping_rectangles_reject_exact_box_hull);
  DO_TEST(overlapping_open_slabs_have_literal_exact_product_unions);
  DO_TEST(product_slabs_with_crossed_coordinate_growth_keep_the_missing_corner);
  DO_TEST(separated_and_overlapping_open_unbounded_tails_have_literal_union_decisions);
  DO_TEST(exact_box_union_rejections_precede_empty_shortcuts_and_allow_recovery);
END_MAIN
