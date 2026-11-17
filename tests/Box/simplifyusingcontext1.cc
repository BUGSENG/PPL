/* Test Box::simplify_using_context_assign().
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

/*! @verifies PPL-SPEC-000980 */
bool
disjoint_translated_square_needs_one_separating_halfspace() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x >= 0);
  box1.add_constraint(x <= 2);
  box1.add_constraint(y >= 0);
  box1.add_constraint(y <= 2);

  print_constraints(box1, "*** box1 ***");

  TBox box2(box1);
  box2.affine_image(x, x + 6);

  print_constraints(box2, "*** box2 ***");

  TBox known_result(2);
  known_result.add_constraint(x <= 2);

  bool ok = !box1.simplify_using_context_assign(box2);
  ok &= (box1 == known_result);

  print_constraints(box1,
                    "*** box1.simplify_using_context_assign(box2) ***");
  return ok;
}

/*! @verifies PPL-SPEC-000980 */
bool
disjoint_shifted_rectangle_forgets_nonseparating_coordinate() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x >= 0);
  box1.add_constraint(x <= 2);
  box1.add_constraint(y >= 0);
  box1.add_constraint(y <= 2);

  print_constraints(box1, "*** box1 ***");

  TBox box2(box1);
  box2.affine_image(x, x + 1);
  box2.affine_image(y, y + 6);

  print_constraints(box2, "*** box2 ***");

  // The half-line y <= 2 alone keeps the meet empty: the context has
  // y >= 6, so the other coordinate can be forgotten.
  TBox known_result(2);
  known_result.add_constraint(y <= 2);

  bool ok = !box1.simplify_using_context_assign(box2);
  ok &= (box1 == known_result);

  print_constraints(box1,
                    "*** box1.simplify_using_context_assign(box2) ***");
  return ok;
}

/*! @verifies PPL-SPEC-000980 */
bool
stronger_interval_context_removes_all_input_bounds() {
  Variable x(0);

  TBox box1(1);
  box1.add_constraint(x >= 0);
  box1.add_constraint(x <= 6);

  print_constraints(box1, "*** box1 ***");

  TBox box2(1);
  box2.add_constraint(x >= 0);
  box2.add_constraint(x <= 5);

  print_constraints(box2, "*** box2 ***");

  TBox computed_result = box1;

  computed_result.simplify_using_context_assign(box2);

  TBox known_result(1);

  bool ok = (computed_result == known_result);

  print_constraints(computed_result,
                    "*** box1.simplify_using_context_assign ***");

  return ok;
}

/*! @verifies PPL-SPEC-000980 */
bool
context_removes_implied_rectangle_and_fixed_axis_bounds() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TBox box1 = TBox(3, UNIVERSE);
  box1.add_constraint(i >= 1);
  box1.add_constraint(i <= 10);
  box1.add_constraint(j >= 1);
  box1.add_constraint(j <= 10);
  box1.add_constraint(k == 0);

  TBox box2 = TBox(3, UNIVERSE);
  box2.add_constraint(i >= 0);
  box2.add_constraint(i <= 2);
  box2.add_constraint(j >= 2);
  box2.add_constraint(j <= 9);
  box2.add_constraint(k == 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  TBox known_result = TBox(3, UNIVERSE);
  known_result.add_constraint(i >= 1);

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1, "*** box1.simplify_using_context_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000980 */
bool
context_keeps_only_missing_direction_of_fixed_coordinate() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TBox box1(3, UNIVERSE);
  box1.add_constraint(i == 1);
  box1.add_constraint(j + 1 == 0);
  box1.add_constraint(k == 3);

  TBox box2(3, UNIVERSE);
  box2.add_constraint(i == 1);
  box2.add_constraint(k >= 0);
  box2.add_constraint(k <= 3);

  TBox known_result(3, UNIVERSE);
  known_result.add_constraint(k >= 3);
  known_result.add_constraint(j + 1 == 0);

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1.minimized_constraints(),
                    "*** box1.simplify_using_context_assign(box2) ***");
  print_constraints(known_result.minimized_constraints(),
                    "*** known_result ***");

  return ok;
}

/*! @verifies PPL-SPEC-000980 */
bool
context_removes_shared_fixed_and_lower_bounded_axes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box1(3, UNIVERSE);
  box1.add_constraint(A == 0);
  box1.add_constraint(B >= 2);
  box1.add_constraint(C >= 2);
  print_constraints(box1, "\n*** box1 ***");

  TBox box2(3, UNIVERSE);
  box2.add_constraint(A == 0);
  box2.add_constraint(C >= 2);
  print_constraints(box2, "\n*** box2 ***");

  box1.simplify_using_context_assign(box2);

  TBox known_result(3, UNIVERSE);
  known_result.add_constraint(B >= 2);

  bool ok = (box1 == known_result);

  print_constraints(box1, "\n*** box1.simplify_using_context_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000980 */
bool
empty_zero_dimensional_input_stays_empty_against_universe() {
  TBox box1(0, EMPTY);
  TBox box2;

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  TBox known_result = box1;

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1,
                    "*** box1.simplify_using_context_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000980 */
bool
universe_input_needs_no_context_constraints() {
  Variable A(0);

  TBox box1(1);
  TBox box2(1);

  box2.add_constraint(A == 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  TBox known_result = box1;

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1,
                    "*** box1.simplify_using_context_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000980 */
bool
weaker_context_removes_only_shared_fixed_coordinate() {
  Variable i(0);
  Variable j(1);
  Variable k(2);

  TBox box1(3, UNIVERSE);
  box1.add_constraint(i >= 1);
  box1.add_constraint(i <= 10);
  box1.add_constraint(j >= 1);
  box1.add_constraint(j <= 10);
  box1.add_constraint(k == 0);

  TBox box2(3, UNIVERSE);
  box2.add_constraint(i <= 25);
  box2.add_constraint(j <= 25);
  box2.add_constraint(k == 0);

  TBox known_result(3, UNIVERSE);
  known_result.add_constraint(i >= 1);
  known_result.add_constraint(i <= 10);
  known_result.add_constraint(j >= 1);
  known_result.add_constraint(j <= 10);

  box1.simplify_using_context_assign(box2);

  bool ok = (box1 == known_result);

  print_constraints(box1);

  return ok;
}

// Compare the original and simplified meets exactly, without prescribing
// the simplification heuristic.  Keep raw copies before constructing the
// oracle, since converting a box can update its cached emptiness state.
/*!
  @verifies PPL-SPEC-000980
*/
bool
check_context(const TBox& input, const TBox& context,
              const Rational_Box* expected = nullptr, bool alias = false) {
  TBox actual(input);
  TBox actual_context(context);
  const NNC_Polyhedron original(input);
  const NNC_Polyhedron saved_context(context);
  NNC_Polyhedron original_meet(original);
  original_meet.intersection_assign(saved_context);

  const bool intersects
    = actual.simplify_using_context_assign(alias ? actual : actual_context);
  const NNC_Polyhedron simplified(actual);
  NNC_Polyhedron simplified_meet(simplified);
  simplified_meet.intersection_assign(saved_context);
  nout << "context meet oracle: dimension=" << input.space_dimension()
       << ", alias=" << alias << '\n';
  print_constraints(actual, "*** simplified box ***");
  return simplified_meet == original_meet
    && simplified.contains(original)
    && (intersects || original_meet.is_empty())
    && (!expected || simplified == NNC_Polyhedron(*expected));
}

/*! @verifies PPL-SPEC-000980 */
bool
separator_search_handles_every_coordinate_position() {
  // Every other coordinate overlaps but retains a bound until the
  // separating coordinate is found.  Its retained half-line alone must
  // prove disjointness, whether it is first, intermediate, or last.
  for (dimension_type separating = 0; separating < 3; ++separating) {
    for (bool context_above : {false, true}) {
      TBox input(3);
      TBox context(3);
      for (dimension_type i = 0; i < 3; ++i) {
        const Variable v(i);
        input.add_constraint(v >= 0);
        input.add_constraint(v <= 2);
        if (i == separating) {
          context.add_constraint(v >= (context_above ? 6 : -8));
          context.add_constraint(v <= (context_above ? 8 : -6));
        }
        else {
          context.add_constraint(v >= 1);
          context.add_constraint(v <= 3);
        }
      }
      Rational_Box expected(3);
      const Variable v(separating);
      expected.add_constraint(context_above ? v <= 2 : v >= 0);
      if (!check_context(input, context, &expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000980 */
bool
degenerate_and_self_alias_contexts_preserve_meet() {
  // Empty and zero-dimensional operands use earlier paths: the index fix
  // must preserve their meet and return-value contract too.
  for (unsigned dim : {0U, 3U}) {
    for (Degenerate_Element input_kind : {EMPTY, UNIVERSE}) {
      for (Degenerate_Element context_kind : {EMPTY, UNIVERSE}) {
        if (!check_context(TBox(dim, input_kind), TBox(dim, context_kind))) {
          return false;
        }
      }
    }
  }
  const Variable B(1);
  TBox context(3);
  context.add_constraint(B >= 0);
  context.add_constraint(B <= 2);
  // This bounded context exercises searching for a separating interval
  // when the input is empty, without demanding a precision improvement.
  if (!check_context(TBox(3, EMPTY), context)) {
    return false;
  }
  return check_context(context, context, nullptr, true);
}

/*! @verifies PPL-SPEC-000980 */
bool
empty_input_expands_to_maximal_disjoint_halfline() {
  // Enlarge an empty input in a bounded context by retaining only a maximal
  // separating half-line. The other coordinates can become unconstrained.
  const Variable B(1);
  TBox context(3), result(3, EMPTY), expected(3);
  context.add_constraint(B >= 0);
  context.add_constraint(B <= 2);
  expected.add_constraint(B < 0);
  return !result.simplify_using_context_assign(context)
    && !result.is_empty() && result == expected && result.is_disjoint_from(context);
}

} // namespace


namespace {
/*!
  @verifies PPL-SPEC-000980
*/
bool context_result_has_the_literal_meet(const TBox& source,const TBox& context,
                                         const NNC_Polyhedron& literal) {
  TBox actual(source);const TBox saved_context(context);
  const NNC_Polyhedron original(source);
  const bool maybe_intersects=actual.simplify_using_context_assign(context);
  const NNC_Polyhedron simplified(actual);
  NNC_Polyhedron meet(simplified);meet.intersection_assign(NNC_Polyhedron(context));
  return meet==literal && simplified.contains(original) && context==saved_context
    && (maybe_intersects || literal.is_empty()) && actual.OK();
}
/*! @verifies PPL-SPEC-000980 */
bool context_contact_faces_preserve_literal_empty_or_singleton_intersections() {
  for (dimension_type axis : {0U,1U,2U})
    for (bool left_open : {false,true}) for (bool right_open : {false,true}) {
      const Variable v(axis),fixed((axis+1)%3);
      TBox source(3),context(3);
      source.add_constraint(v>=-2);source.add_constraint(left_open ? v<0 : v<=0);
      context.add_constraint(right_open ? v>0 : v>=0);context.add_constraint(v<=3);
      source.add_constraint(fixed>=-1);source.add_constraint(fixed<=1);
      context.add_constraint(fixed==0);
      NNC_Polyhedron literal(3,left_open || right_open ? EMPTY : UNIVERSE);
      if (!literal.is_empty()) { literal.add_constraint(v==0);literal.add_constraint(fixed==0); }
      if (!context_result_has_the_literal_meet(source,context,literal))return false;
    }
  return true;
}
/*! @verifies PPL-SPEC-000980 */
bool context_strict_overlapping_frames_keep_each_independently_derived_bound() {
  const Variable A(0),B(1),C(2);
  for (bool source_open : {false,true}) for (bool context_open : {false,true}) {
    TBox source(3),context(3);NNC_Polyhedron literal(3);
    source.add_constraint(source_open ? A>-2 : A>=-2);source.add_constraint(A<=2);
    source.add_constraint(B>=-1);source.add_constraint(B<=3);source.add_constraint(C==4);
    context.add_constraint(A>=-3);context.add_constraint(context_open ? A<1 : A<=1);
    context.add_constraint(B>=0);context.add_constraint(B<=4);context.add_constraint(C==4);
    literal.add_constraint(source_open ? A>-2 : A>=-2);
    literal.add_constraint(context_open ? A<1 : A<=1);
    literal.add_constraint(B>=0);literal.add_constraint(B<=3);literal.add_constraint(C==4);
    if (!context_result_has_the_literal_meet(source,context,literal))return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-000980 */
bool empty_box_context_simplification_searches_past_free_axes_and_stays_disjoint() {
  for (dimension_type constrained : {0U,1U,2U}) for (bool lower : {false,true})
    for (bool open : {false,true}) {
      const Variable v(constrained);TBox source(3,EMPTY),context(3);
      context.add_constraint(lower ? (open ? v>0 : v>=0) : (open ? v<0 : v<=0));
      const NNC_Polyhedron literal(3,EMPTY);
      if (!context_result_has_the_literal_meet(source,context,literal))return false;
      TBox actual(source);actual.simplify_using_context_assign(context);
      // A finite one-sided cut always has a representable nonempty complement.
      if (actual.is_empty() || !actual.is_disjoint_from(context))return false;
    }
  return true;
}
/*! @verifies PPL-SPEC-000980 */
bool context_dimension_rejection_preserves_inputs_and_valid_meet_followups() {
  const Variable A(0);
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    TBox actual(dim,kind);const TBox before(actual),wrong(dim+1,EMPTY);
    bool caught=false;try { actual.simplify_using_context_assign(wrong); }
    catch (const std::invalid_argument&) { caught=true; }
    if (!caught || actual!=before || wrong!=TBox(dim+1,EMPTY))return false;
    const TBox universe(dim);
    if (!context_result_has_the_literal_meet(actual,universe,NNC_Polyhedron(dim,kind)))return false;
    if (dim>0) {
      actual=TBox(dim);actual.add_constraint(A>=-1);actual.add_constraint(A<=1);
      TBox context(dim);context.add_constraint(A>=0);
      NNC_Polyhedron literal(dim);literal.add_constraint(A>=0);literal.add_constraint(A<=1);
      if (!context_result_has_the_literal_meet(actual,context,literal))return false;
    }
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(disjoint_translated_square_needs_one_separating_halfspace);
  DO_TEST(disjoint_shifted_rectangle_forgets_nonseparating_coordinate);
  DO_TEST(stronger_interval_context_removes_all_input_bounds);
  DO_TEST(context_removes_implied_rectangle_and_fixed_axis_bounds);
  DO_TEST(context_keeps_only_missing_direction_of_fixed_coordinate);
  DO_TEST(context_removes_shared_fixed_and_lower_bounded_axes);
  DO_TEST(empty_zero_dimensional_input_stays_empty_against_universe);
  DO_TEST(universe_input_needs_no_context_constraints);
  DO_TEST(weaker_context_removes_only_shared_fixed_coordinate);
  DO_TEST(separator_search_handles_every_coordinate_position);
  DO_TEST(degenerate_and_self_alias_contexts_preserve_meet);
  DO_TEST(empty_input_expands_to_maximal_disjoint_halfline);
  DO_TEST(context_contact_faces_preserve_literal_empty_or_singleton_intersections);
  DO_TEST(context_strict_overlapping_frames_keep_each_independently_derived_bound);
  DO_TEST(empty_box_context_simplification_searches_past_free_axes_and_stays_disjoint);
  DO_TEST(context_dimension_rejection_preserves_inputs_and_valid_meet_followups);
END_MAIN
