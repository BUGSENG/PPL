/* Test Polyhedron::H79_widening_assign().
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

namespace {

/*!
 * @verifies PPL-SPEC-001365
 */
bool
h79_empty_arguments_preserve_expected_operands() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(x >= 0);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(x <= 2);
  ph1.add_constraint(y <= 2);

  C_Polyhedron ph2(2);
  // Add inconsistent constraints to ph2.
  ph2.add_constraint(x+y <= 0);
  ph2.add_constraint(x+y >= 2);

  C_Polyhedron ph1_1(ph1);
  print_constraints(ph1_1, "*** ph1_1 ***");
  C_Polyhedron ph2_1(ph2);
  print_constraints(ph2_1, "*** ph2_1 ***");
  ph1_1.H79_widening_assign(ph2_1);
  print_generators(ph1_1, "*** after H79_widening_assign ***");
  C_Polyhedron ph1_2(ph1);
  bool ok = (ph1_1 == ph1_2);

  C_Polyhedron ph2_2(ph2);
  print_constraints(ph2_2, "*** ph2_2 ***");
  C_Polyhedron ph2_3(ph2);
  print_constraints(ph2_3, "*** ph2_3 ***");
  ph2_2.H79_widening_assign(ph2_3);
  print_generators(ph2_2, "*** after H79_widening_assign ***");
  C_Polyhedron ph2_4(ph2);
  ok = ok && (ph2_2 == ph2_4);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001365
 */
bool
h79_discards_unstable_coordinate_lower_bound() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 2);
  ph1.add_constraint(B >= 0);

  C_Polyhedron ph2(2);
  ph2.add_constraint(A >= 0);
  ph2.add_constraint(B >= 0);
  ph2.add_constraint(A-B >= 2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.H79_widening_assign(ph2);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after H79_widening_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001365
 */
bool
h79_rotating_ray_keeps_only_horizontal_boundary() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(ray(A));
  gs1.insert(ray(A + B));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(ray(A));
  gs2.insert(ray(A + 2*B));
  C_Polyhedron ph2(gs2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph2.H79_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** after ph2.H79_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001365
 */
bool
h79_zero_dimensional_universe_above_empty() {
  C_Polyhedron ph1;
  C_Polyhedron ph2(0, EMPTY);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.H79_widening_assign(ph2);

  C_Polyhedron known_result;
  known_result = ph1;

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.H79_widening_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001365
 */
bool
h79_keeps_stable_sloping_facet() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(-A - 2*B >= -6);
  ph1.add_constraint(B >= 0);
  ph1.add_constraint(A - 2*B >= 2);

  C_Polyhedron ph2(2);
  ph2.add_constraint(-A - 2*B >= -10);
  ph2.add_constraint(B >= 0);
  ph2.add_constraint(A - 2*B >= 2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph2.H79_widening_assign(ph1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A - 2*B >= 2);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** after ph2.H79_widening_assign(ph1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001365
 */
bool
h79_incompatible_constraints_widen_to_universe() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(-A + B >= 2);
  ph1.add_constraint(A >= 0);

  C_Polyhedron ph2(2);
  ph2.add_constraint(-A + B >= 3);
  ph2.add_constraint(A - B >= -8);
  ph2.add_constraint(A >= 1);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.H79_widening_assign(ph2);

  bool ok = ph1.is_universe();

  print_constraints(ph1, "*** after H79_widening_assign ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001365
 */
bool
h79_pending_horizontal_line_keeps_upper_halfplane() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B >= 0);
  // The addition of the following generator shows a bug
  // that was affecting PPL version 0.6.1 (now corrected).
  ph1.add_generator(line(A));

  C_Polyhedron ph2(2);
  ph2.add_constraint(A >= 0);
  ph2.add_constraint(B >= 0);

  // Avoid computing the constraints of ph1.
  C_Polyhedron ph1_copy = ph1;
  print_constraints(ph1_copy, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.H79_widening_assign(ph2);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after H79_widening_assign ***");

  return ok;
}

// Widening with tokens preserves the budget when no precision is lost;
// see Section 7 of BagnaraHRZ05SCP.  Redundant constraints must not turn
// this stable step into a token-consuming step.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
stable_h79_widening_keeps_tokens() {
  Variable A(0);

  C_Polyhedron previous(1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);

  C_Polyhedron current(previous);
  current.add_constraint(2*A >= 0);
  current.add_constraint(A <= 2);

  unsigned tokens = 2;
  current.H79_widening_assign(previous, &tokens);

  bool ok = current == previous && tokens == 2;
  print_constraints(current, "*** stable widening with tokens ***");
  nout << "*** remaining tokens: " << tokens << " ***" << endl;
  return ok;
}

// The first expanding interval spends the last token to retain its upper
// bound.  The next step must discard that bound, without underflowing the
// counter.  The lower bound zero is stable throughout.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
interval_h79_widening_spends_last_token() {
  Variable A(0);

  C_Polyhedron previous(1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  C_Polyhedron current(1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 2);
  const C_Polyhedron first_expected(current);

  unsigned tokens = 1;
  current.H79_widening_assign(previous, &tokens);
  bool ok = current == first_expected && tokens == 0;

  previous = current;
  current = C_Polyhedron(1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 3);
  current.H79_widening_assign(previous, &tokens);

  C_Polyhedron known_result(1);
  known_result.add_constraint(A >= 0);
  ok = ok && current == known_result && tokens == 0;
  print_constraints(current, "*** widening after the last token ***");
  nout << "*** remaining tokens: " << tokens << " ***" << endl;
  return ok;
}

// A generator-defined half-line is already the exact widening of the
// previous interval.  This exercises the generator-based computation
// without spending a token merely because the arguments differ.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
exact_generator_halfline_keeps_tokens() {
  Variable A(0);

  C_Polyhedron previous(1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A));
  C_Polyhedron current(gs);

  unsigned tokens = 2;
  current.H79_widening_assign(previous, &tokens);

  C_Polyhedron known_result(1);
  known_result.add_constraint(A >= 0);
  bool ok = current == known_result && tokens == 2;
  print_constraints(current, "*** precise generator-based widening ***");
  nout << "*** remaining tokens: " << tokens << " ***" << endl;
  return ok;
}

// Repeat the loss-of-precision decision with a generator-defined input:
// no constraint query may precede the widening, since that would bypass
// the generator-based computation.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
generator_interval_widening_spends_last_token() {
  Variable A(0);

  C_Polyhedron previous(1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(point(2*A));
  C_Polyhedron current(gs);

  unsigned tokens = 1;
  current.H79_widening_assign(previous, &tokens);

  C_Polyhedron first_expected(1);
  first_expected.add_constraint(A >= 0);
  first_expected.add_constraint(A <= 2);
  bool ok = current == first_expected && tokens == 0;

  previous = current;
  gs.clear();
  gs.insert(point());
  gs.insert(point(3*A));
  current = C_Polyhedron(gs);
  current.H79_widening_assign(previous, &tokens);

  C_Polyhedron known_result(1);
  known_result.add_constraint(A >= 0);
  ok = ok && current == known_result && tokens == 0;
  print_constraints(current, "*** generator-based widening after last token ***");
  nout << "*** remaining tokens: " << tokens << " ***" << endl;
  return ok;
}


// These checks run only after widening.  In particular, no observer on the
// receiver may consume its pending generators between insertion and widening.
// The helper is specialized on the actual C/NNC type, keeping its profiling
// identity distinct for the two genuine configured programs.
/*!
  @verifies PPL-SPEC-001365
*/
template <typename Poly>
bool
check_pending_growth(const Poly& current, const Poly& previous,
                     const Poly& previous_literal, const Poly& before_literal,
                     const Poly& expected, const char* label) {
  const bool nonempty = !previous_literal.is_empty()
    && !before_literal.is_empty() && !expected.is_empty();
  const bool sound = current.contains(before_literal)
    && current.contains(previous_literal);
  const bool donor_unchanged = previous == previous_literal;
  const bool exact = current == expected;
  print_constraints(current, label);
  nout << "nonempty=" << nonempty << ", sound=" << sound
       << ", donor_unchanged=" << donor_unchanged
       << ", exact=" << exact << endl;
  return nonempty && sound && donor_unchanged && exact;
}

// A finite segment has a stable facet at the old point and a new far facet.
// H79 retains the former and the affine frame, producing the signed ray.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
pending_axis_segment_to_signed_ray() {
  Variable A(0);
  Variable B(1);
  bool ok = true;
  for (int sign : {-1, 1}) {
    C_Polyhedron previous(2);
    previous.add_constraint(A == 0);
    previous.add_constraint(B == 0);
    const C_Polyhedron previous_literal(previous);
    C_Polyhedron current(previous);
    (void) current.minimized_constraints();
    current.add_generator(point(sign*A));
    current.H79_widening_assign(previous);

    C_Polyhedron before_literal(2);
    before_literal.add_constraint(B == 0);
    before_literal.add_constraint(sign*A >= 0);
    before_literal.add_constraint(sign*A <= 1);
    C_Polyhedron expected(2);
    expected.add_constraint(B == 0);
    expected.add_constraint(sign*A >= 0);
    ok = check_pending_growth(current, previous, previous_literal,
                              before_literal, expected,
                              "*** pending signed segment to ray ***") && ok;
  }
  return ok;
}

// Only the two facets through the old singleton saturate its point.
// The opposite edge is removed, in each of the four signed quadrants.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
pending_axis_triangle_to_signed_orthant() {
  Variable A(0);
  Variable B(1);
  bool ok = true;
  for (int a_sign : {-1, 1}) {
    for (int b_sign : {-1, 1}) {
      C_Polyhedron previous(2);
      previous.add_constraint(A == 0);
      previous.add_constraint(B == 0);
      const C_Polyhedron previous_literal(previous);
      C_Polyhedron current(previous);
      (void) current.minimized_constraints();
      current.add_generator(point(a_sign*A));
      current.add_generator(point(b_sign*B));
      current.H79_widening_assign(previous);

      C_Polyhedron before_literal(2);
      before_literal.add_constraint(a_sign*A >= 0);
      before_literal.add_constraint(b_sign*B >= 0);
      before_literal.add_constraint(a_sign*A + b_sign*B <= 1);
      C_Polyhedron expected(2);
      expected.add_constraint(a_sign*A >= 0);
      expected.add_constraint(b_sign*B >= 0);
      ok = check_pending_growth(current, previous, previous_literal,
                                before_literal, expected,
                                "*** pending signed triangle to orthant ***")
        && ok;
    }
  }
  return ok;
}

// The translated line has equation 9*A + 6*B = 7, C = 1/2.
// Its parameter is sign*(3*A - 1)/6; widening removes its upper bound.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
pending_rational_oblique_segment_to_ray() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  bool ok = true;
  for (int sign : {-1, 1}) {
    C_Polyhedron previous(3);
    previous.add_constraint(3*A == 1);
    previous.add_constraint(3*B == 2);
    previous.add_constraint(2*C == 1);
    const C_Polyhedron previous_literal(previous);
    C_Polyhedron current(previous);
    (void) current.minimized_constraints();
    current.add_generator(point((2 + 12*sign)*A
                                + (4 - 18*sign)*B + 3*C, 6));
    current.H79_widening_assign(previous);

    C_Polyhedron before_literal(3);
    before_literal.add_constraint(9*A + 6*B == 7);
    before_literal.add_constraint(2*C == 1);
    before_literal.add_constraint(sign*(3*A - 1) >= 0);
    before_literal.add_constraint(sign*(3*A - 1) <= 6);
    C_Polyhedron expected(3);
    expected.add_constraint(9*A + 6*B == 7);
    expected.add_constraint(2*C == 1);
    expected.add_constraint(sign*(3*A - 1) >= 0);
    ok = check_pending_growth(current, previous, previous_literal,
                              before_literal, expected,
                              "*** pending rational segment to ray ***") && ok;
  }
  return ok;
}

// Write x = p + alpha*(1,0,0) + beta*(1,1,0), where
// p=(1/3,2/3,1/2).  The triangle requires alpha,beta >= 0 and
// alpha+beta <= 1.  H79 retains the first two facets and the C frame.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
pending_sheared_triangle_retains_rational_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  C_Polyhedron previous(3);
  previous.add_constraint(3*A == 1);
  previous.add_constraint(3*B == 2);
  previous.add_constraint(2*C == 1);
  const C_Polyhedron previous_literal(previous);
  C_Polyhedron current(previous);
  (void) current.minimized_constraints();
  current.add_generator(point(8*A + 4*B + 3*C, 6));
  current.add_generator(point(8*A + 10*B + 3*C, 6));
  current.H79_widening_assign(previous);

  C_Polyhedron before_literal(3);
  before_literal.add_constraint(2*C == 1);
  before_literal.add_constraint(3*B >= 2);
  before_literal.add_constraint(3*A - 3*B >= -1);
  before_literal.add_constraint(3*A <= 4);
  C_Polyhedron expected(3);
  expected.add_constraint(2*C == 1);
  expected.add_constraint(3*B >= 2);
  expected.add_constraint(3*A - 3*B >= -1);
  return check_pending_growth(current, previous, previous_literal,
                              before_literal, expected,
                              "*** pending sheared triangle to cone ***");
}

// The two varying coordinates are A and C.  In cone coordinates,
// beta=(C-3)/2 and alpha=A-2-beta; the other three coordinates stay fixed.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
pending_sparse_triangle_retains_unused_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  C_Polyhedron previous(5);
  previous.add_constraint(A == 2);
  previous.add_constraint(B == -1);
  previous.add_constraint(C == 3);
  previous.add_constraint(4*D == 1);
  previous.add_constraint(E == -2);
  const C_Polyhedron previous_literal(previous);
  C_Polyhedron current(previous);
  (void) current.minimized_constraints();
  current.add_generator(point(12*A - 4*B + 12*C + D - 8*E, 4));
  current.add_generator(point(12*A - 4*B + 20*C + D - 8*E, 4));
  current.H79_widening_assign(previous);

  C_Polyhedron before_literal(5);
  before_literal.add_constraint(B == -1);
  before_literal.add_constraint(4*D == 1);
  before_literal.add_constraint(E == -2);
  before_literal.add_constraint(C >= 3);
  before_literal.add_constraint(2*A - C >= 1);
  before_literal.add_constraint(A <= 3);
  C_Polyhedron expected(5);
  expected.add_constraint(B == -1);
  expected.add_constraint(4*D == 1);
  expected.add_constraint(E == -2);
  expected.add_constraint(C >= 3);
  expected.add_constraint(2*A - C >= 1);
  return check_pending_growth(current, previous, previous_literal,
                              before_literal, expected,
                              "*** pending sparse triangle to cone ***");
}

// Every constraint of the new affine line is saturated by the old point.
// There is no loss of precision and no reason to spend a delay token.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
pending_lineality_growth_preserves_tokens() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  C_Polyhedron previous(3);
  previous.add_constraint(3*A == 1);
  previous.add_constraint(3*B == 2);
  previous.add_constraint(2*C == 1);
  const C_Polyhedron previous_literal(previous);
  C_Polyhedron current(previous);
  (void) current.minimized_constraints();
  current.add_generator(line(2*A + 3*B));
  unsigned tokens = 3;
  current.H79_widening_assign(previous, &tokens);

  C_Polyhedron expected(3);
  expected.add_constraint(9*A - 6*B == -1);
  expected.add_constraint(2*C == 1);
  const bool ok = check_pending_growth(current, previous, previous_literal,
                                       expected, expected,
                                       "*** pending point to affine line ***");
  nout << "remaining tokens=" << tokens << endl;
  return ok && tokens == 3;
}

// Affine-dimension growth first spends the last token to keep a triangle.
// A further finite expansion must then discard its moving far facet.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
pending_triangle_growth_exhausts_delay_token() {
  Variable A(0);
  Variable B(1);
  C_Polyhedron previous(2);
  previous.add_constraint(A == 0);
  previous.add_constraint(B == 0);
  const C_Polyhedron previous_literal(previous);
  C_Polyhedron current(previous);
  (void) current.minimized_constraints();
  current.add_generator(point(A));
  current.add_generator(point(B));
  unsigned tokens = 1;
  current.H79_widening_assign(previous, &tokens);

  C_Polyhedron triangle(2);
  triangle.add_constraint(A >= 0);
  triangle.add_constraint(B >= 0);
  triangle.add_constraint(A + B <= 1);
  bool ok = check_pending_growth(current, previous, previous_literal,
                                 triangle, triangle,
                                 "*** pending triangle spends last token ***");
  ok = tokens == 0 && ok;

  previous = current;
  const C_Polyhedron second_previous_literal(triangle);
  C_Polyhedron next(previous);
  (void) next.minimized_constraints();
  next.add_generator(point(2*A));
  next.add_generator(point(2*B));
  next.H79_widening_assign(previous, &tokens);

  C_Polyhedron enlarged(2);
  enlarged.add_constraint(A >= 0);
  enlarged.add_constraint(B >= 0);
  enlarged.add_constraint(A + B <= 2);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(B >= 0);
  ok = check_pending_growth(next, previous, second_previous_literal,
                            enlarged, expected,
                            "*** pending triangle after token exhaustion ***")
    && ok;
  nout << "remaining tokens=" << tokens << endl;
  return ok && tokens == 0;
}

// Interior and duplicate generators leave the represented set unchanged.
// This is the all-selected CH78 path, distinct from growing affine dimension.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
pending_interior_generators_preserve_delay_budget() {
  Variable A(0);
  Variable B(1);
  C_Polyhedron previous(2);
  previous.add_constraint(B == 0);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 2);
  const C_Polyhedron previous_literal(previous);
  C_Polyhedron current(previous);
  (void) current.minimized_constraints();
  current.add_generator(point(A));
  current.add_generator(point(2*A));
  unsigned tokens = 2;
  current.H79_widening_assign(previous, &tokens);

  const bool ok = check_pending_growth(current, previous, previous_literal,
                                       previous_literal, previous_literal,
                                       "*** pending redundant segment points ***");
  nout << "remaining tokens=" << tokens << endl;
  return ok && tokens == 2;
}

// Both growing receivers already are their exact widened cones.  Their
// affine dimensions grow 0 -> 1 -> 2 while their token budget stays fixed.
/*!
 * @verifies PPL-SPEC-001365
 */
bool
pending_unbounded_dimension_growth_preserves_budget() {
  Variable A(0);
  Variable B(1);
  C_Polyhedron previous(2);
  previous.add_constraint(A == 0);
  previous.add_constraint(B == 0);
  const C_Polyhedron previous_literal(previous);
  C_Polyhedron current(previous);
  (void) current.minimized_constraints();
  current.add_generator(ray(A));
  unsigned tokens = 2;
  current.H79_widening_assign(previous, &tokens);

  C_Polyhedron axis_ray(2);
  axis_ray.add_constraint(A >= 0);
  axis_ray.add_constraint(B == 0);
  bool ok = check_pending_growth(current, previous, previous_literal,
                                 axis_ray, axis_ray,
                                 "*** pending point to unbounded ray ***");
  ok = tokens == 2 && ok;

  previous = current;
  C_Polyhedron next(previous);
  (void) next.minimized_constraints();
  next.add_generator(ray(B));
  next.H79_widening_assign(previous, &tokens);

  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(B >= 0);
  ok = check_pending_growth(next, previous, axis_ray, expected, expected,
                            "*** pending ray to unbounded quadrant ***") && ok;
  nout << "remaining tokens=" << tokens << endl;
  return ok && tokens == 2;
}

} // namespace

BEGIN_MAIN
  DO_TEST(h79_empty_arguments_preserve_expected_operands);
  DO_TEST(h79_discards_unstable_coordinate_lower_bound);
  DO_TEST(h79_rotating_ray_keeps_only_horizontal_boundary);
  DO_TEST(h79_zero_dimensional_universe_above_empty);
  DO_TEST(h79_keeps_stable_sloping_facet);
  DO_TEST(h79_incompatible_constraints_widen_to_universe);
  DO_TEST(h79_pending_horizontal_line_keeps_upper_halfplane);
  DO_TEST(stable_h79_widening_keeps_tokens);
  DO_TEST(interval_h79_widening_spends_last_token);
  DO_TEST(exact_generator_halfline_keeps_tokens);
  DO_TEST(generator_interval_widening_spends_last_token);
  DO_TEST(pending_axis_segment_to_signed_ray);
  DO_TEST(pending_axis_triangle_to_signed_orthant);
  DO_TEST(pending_rational_oblique_segment_to_ray);
  DO_TEST(pending_sheared_triangle_retains_rational_frame);
  DO_TEST(pending_sparse_triangle_retains_unused_equalities);
  DO_TEST(pending_lineality_growth_preserves_tokens);
  DO_TEST(pending_triangle_growth_exhausts_delay_token);
  DO_TEST(pending_interior_generators_preserve_delay_budget);
  DO_TEST(pending_unbounded_dimension_growth_preserves_budget);
END_MAIN
