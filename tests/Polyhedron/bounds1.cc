/* Test Polyhedron::bounds_from_below() and Polyhedron::bounds_from_above().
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
 * @verifies PPL-SPEC-001335
 */
bool
constants_and_empty_sets_are_bounded() {
  Variable A(0);

  C_Polyhedron ph1;
  C_Polyhedron ph2(2, EMPTY);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  bool ok = ph1.bounds_from_above(Linear_Expression(3))
    && ph2.bounds_from_below(A);

  return ok;
}

/*!
 * @verifies PPL-SPEC-001335
 */
bool
positive_coordinate_sum_has_only_lower_bound() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 1);
  ph.add_constraint(B >= 1);

  print_constraints(ph, "*** ph ***");

  bool ok = !ph.bounds_from_above(A + B) && ph.bounds_from_below(A + B);

  return ok;
}

// On this affine line A - B is constantly 1/6, while A + B varies
// without either bound.  Query the generator representation first.
/*!
 * @verifies PPL-SPEC-001335
 */
bool
affine_line_bounds() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(3*A + 2*B, 6));
  gs.insert(line(A + B));
  C_Polyhedron ph(gs);

  const bool bounds = ph.bounds_from_above(A - B)
    && ph.bounds_from_below(A - B)
    && !ph.bounds_from_above(A + B)
    && !ph.bounds_from_below(A + B)
    && ph.bounds_from_above(Linear_Expression(3))
    && ph.bounds_from_below(Linear_Expression(3));

  C_Polyhedron known_result(2);
  known_result.add_constraint(6*A - 6*B == 1);
  const bool ok = bounds && ph == known_result && ph.OK();
  print_generators(ph, "*** affine line bounds ***");
  return ok;
}

// The ray starts at (-1/3, 2/3) and has direction (1, 2).
// A + B increases along it; 2*A - B is constantly -4/3.
/*!
 * @verifies PPL-SPEC-001335
 */
bool
single_ray_bounds() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(-A + 2*B, 3));
  gs.insert(ray(A + 2*B));
  C_Polyhedron ph(gs);

  const bool bounds = ph.bounds_from_above(2*A - B + 13)
    && ph.bounds_from_below(2*A - B + 13)
    && !ph.bounds_from_above(A + B)
    && ph.bounds_from_below(A + B)
    && ph.bounds_from_above(-A - B)
    && !ph.bounds_from_below(-A - B);

  C_Polyhedron known_result(2);
  known_result.add_constraint(3*A >= -1);
  known_result.add_constraint(6*A - 3*B == -4);
  const bool ok = bounds && ph == known_result && ph.OK();
  print_generators(ph, "*** single ray bounds ***");
  return ok;
}

// Independent directions (1, 0) and (0, -1) generate the quadrant
// A >= -2/5, B <= 3/5.  Their effects on A + B have opposite signs.
/*!
 * @verifies PPL-SPEC-001335
 */
bool
opposed_ray_bounds() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(-2*A + 3*B, 5));
  gs.insert(ray(A));
  gs.insert(ray(-B));
  C_Polyhedron ph(gs);

  const bool bounds = !ph.bounds_from_above(A)
    && ph.bounds_from_below(A)
    && ph.bounds_from_above(B)
    && !ph.bounds_from_below(B)
    && !ph.bounds_from_above(A + B)
    && !ph.bounds_from_below(A + B)
    && !ph.bounds_from_above(A - B)
    && ph.bounds_from_below(A - B)
    && ph.bounds_from_above(B - A)
    && !ph.bounds_from_below(B - A);

  C_Polyhedron known_result(2);
  known_result.add_constraint(5*A >= -2);
  known_result.add_constraint(5*B <= 3);
  const bool ok = bounds && ph == known_result && ph.OK();
  print_generators(ph, "*** opposed ray bounds ***");
  return ok;
}


// Use separate owned copies so that each direction is the first query on
// the same prepared state.  Copy construction does not query the source.
/*!
 * @verifies PPL-SPEC-001335
 */
bool
check_first_directional_bounds(const C_Polyhedron& source,
                               const C_Polyhedron& expected,
                               const Linear_Expression& expression,
                               bool expected_above, bool expected_below,
                               const char* label, bool expected_empty = false) {
  C_Polyhedron upper(source);
  C_Polyhedron lower(source);
  const bool above = upper.bounds_from_above(expression);
  const bool below = lower.bounds_from_below(expression);
  const bool emptiness = upper.is_empty() == expected_empty
    && lower.is_empty() == expected_empty;
  const bool geometry = upper == expected && lower == expected;
  const bool valid = upper.OK() && lower.OK();
  nout << label << ": above=" << above << ", below=" << below
       << ", geometry=" << geometry << ", OK=" << valid << '\n';
  return above == expected_above && below == expected_below
    && emptiness && geometry && valid;
}

/*!
  \brief Check constraint only first directional bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001335
*/
bool
constraint_only_first_directional_bounds() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  bool ok = true;
  for (int model = 0; model != 3; ++model) {
    Constraint_System cs;
    cs.insert(2*C == 1);
    cs.insert(A + B >= 1);
    cs.insert(A + B <= (model == 0 ? 0 : 2));
    if (model == 2) {
      cs.insert(A >= 0);
      cs.insert(B >= 0);
    }
    const C_Polyhedron actual(cs);
    const C_Polyhedron expected(cs);
    ok = check_first_directional_bounds(actual, expected, A + B + 3,
                                       true, true, "sum in a finite strip", model == 0)
      && ok;
    ok = check_first_directional_bounds(actual, expected, A - B,
                                       model != 1, model != 1,
                                       "transverse strip direction", model == 0) && ok;
  }
  return ok;
}

/*!
  \brief Check cached pending cut directional bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001335
*/
bool
cached_pending_cut_directional_bounds() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  bool ok = true;
  for (int contradictory = 0; contradictory != 2; ++contradictory) {
    Constraint_System cs;
    cs.insert(2*C == 1);
    cs.insert(A + B >= 0);
    cs.insert(A + B <= 2);
    C_Polyhedron actual(cs);
    (void) actual.minimized_generators();
    const Constraint cut = contradictory ? A + B >= 3 : A >= 0;
    actual.add_constraint(cut);
    cs.insert(cut);
    const C_Polyhedron expected(cs);
    // In the nonempty case A may increase, while B may decrease.
    ok = check_first_directional_bounds(actual, expected, A,
                                       contradictory != 0, true,
                                       "pending cut and positive recession", contradictory != 0)
      && ok;
    ok = check_first_directional_bounds(actual, expected, B,
                                       true, contradictory != 0,
                                       "pending cut and negative recession", contradictory != 0)
      && ok;
  }
  return ok;
}

/*!
  \brief Check pending affine line directional bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001335
*/
bool
pending_affine_line_directional_bounds() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Constraint_System cs;
  cs.insert(2*C == 1);
  cs.insert(B == 2*A + 1);
  C_Polyhedron actual(cs);
  (void) actual.minimized_generators();
  actual.add_constraint(3*A >= -1);
  cs.insert(3*A >= -1);
  C_Polyhedron expected(cs);
  bool ok = check_first_directional_bounds(actual, expected, A,
                                           false, true,
                                           "line cut to a lower ray");
  ok = check_first_directional_bounds(actual, expected, 2*A - B + 5,
                                     true, true,
                                     "affine level along the ray") && ok;

  (void) actual.minimized_generators();
  actual.add_constraint(3*A <= 2);
  cs.insert(3*A <= 2);
  expected = C_Polyhedron(cs);
  ok = check_first_directional_bounds(actual, expected, A + B,
                                     true, true,
                                     "ray clipped to a segment") && ok;

  (void) actual.minimized_generators();
  actual.add_constraint(A >= 1);
  cs.insert(A >= 1);
  expected = C_Polyhedron(cs);
  return check_first_directional_bounds(actual, expected, -A - B,
                                       true, true,
                                       "segment removed by a pending cut", true)
    && ok;
}

/*!
  \brief Check strict face first directional bounds.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001335
*/
bool
strict_face_first_directional_bounds() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
#ifdef DERIVED_TEST
  const bool nnc = true;
#else
  const bool nnc = false;
#endif // defined(DERIVED_TEST)
  bool ok = true;
  for (int cached = 0; cached != 2; ++cached) {
    Constraint_System cs;
    cs.insert(2*C == 1);
    cs.insert(A + B <= 1);
    C_Polyhedron actual(cs);
    if (cached != 0) {
      (void) actual.minimized_generators();
    }
    const Constraint cut = nnc ? A + B > 1 : A + B >= 1;
    actual.add_constraint(cut);
    cs.insert(cut);
    const C_Polyhedron expected(cs);
    // NNC is empty; the closed counterpart is the full affine line.
    ok = check_first_directional_bounds(actual, expected, A - B,
                                       nnc, nnc,
                                       "strict versus closed level set", nnc)
      && ok;
    ok = check_first_directional_bounds(actual, expected, A + B,
                                       true, true,
                                       "the boundary level is bounded", nnc)
      && ok;
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(constants_and_empty_sets_are_bounded);
  DO_TEST(positive_coordinate_sum_has_only_lower_bound);
  DO_TEST(affine_line_bounds);
  DO_TEST(single_ray_bounds);
  DO_TEST(opposed_ray_bounds);
  DO_TEST(constraint_only_first_directional_bounds);
  DO_TEST(cached_pending_cut_directional_bounds);
  DO_TEST(pending_affine_line_directional_bounds);
  DO_TEST(strict_face_first_directional_bounds);
END_MAIN
