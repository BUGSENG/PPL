/* Test Polyhedron::is_bounded().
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
#include <utility>

namespace {

/*!
 * @verifies PPL-SPEC-001329
 */
bool
halfspace_is_unbounded() {
  Variable x(0);
  Variable y(1);

  // This is a non-bounded polyhedron.
  C_Polyhedron ph1(2);
  ph1.add_constraint(x >= 0);

  print_constraints(ph1, "*** ph1 ***");

  return !ph1.is_bounded();
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
square_is_bounded() {
  Variable x(0);
  Variable y(1);

  // This is a bounded polyhedron (it is a square);
  C_Polyhedron ph2(2);
  ph2.add_constraint(x >= 2);
  ph2.add_constraint(y >= 2);
  ph2.add_constraint(x <= 4);
  ph2.add_constraint(y <= 4);

  print_constraints(ph2, "*** ph2 ***");

  return ph2.is_bounded();
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
zero_dimensional_universe_is_bounded() {
  Variable x(0);
  Variable y(1);

  // This is a universal, zero-dimensional polyhedron.
  C_Polyhedron ph3;

  print_constraints(ph3, "*** ph3 ***");

  return ph3.is_bounded();
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
zero_dimensional_contradiction_is_bounded() {
  Variable x(0);
  Variable y(1);

  // This is an empty, zero-dimensional polyhedron.
  C_Polyhedron ph4;
  ph4.add_constraint(Linear_Expression(-3) >= 0);

  print_constraints(ph4, "*** ph4 ***");

  return ph4.is_bounded();
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
empty_positive_dimensional_polyhedron_is_bounded() {
  Variable x(0);
  Variable y(1);

  // This is an empty polyhedron.
  C_Polyhedron ph5(4, EMPTY);

  print_constraints(ph5, "*** ph5 ***");

  return ph5.is_bounded();
}


// Keep the first observer on the receiver inside this helper: printing or
// comparing it earlier would prepare the generator cache being tested.
/*!
 * @verifies PPL-SPEC-001329
 */
bool
check_first_boundedness(C_Polyhedron& actual, const C_Polyhedron& expected,
                        bool expected_bounded, const char* label,
                        bool expected_empty = false) {
  const bool bounded = actual.is_bounded();
  const bool emptiness = actual.is_empty() == expected_empty;
  const bool geometry = actual == expected;
  const bool valid = actual.OK();
  nout << label << ": bounded=" << bounded << ", geometry=" << geometry
       << ", OK=" << valid << '\n';
  return bounded == expected_bounded && emptiness && geometry && valid;
}

/*!
  @verifies PPL-SPEC-001329
*/
bool
constraint_only_first_boundedness() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  bool ok = true;
  for (int model = 0; model != 4; ++model) {
    Constraint_System cs;
    cs.insert(2*C == 1);
    cs.insert(A + B >= 1);
    cs.insert(A + B <= (model == 0 ? 0 : 2));
    if (model == 1) {
      cs.insert(A >= 0);
      cs.insert(B >= 0);
    }
    if (model == 2) {
      cs.insert(A + B == 1);
    }
    C_Polyhedron actual(cs);
    const C_Polyhedron expected(cs);
    // Model 0 is contradictory; model 1 is a compact triangle strip.
    // Models 2 and 3 retain the recession line (1, -1, 0).
    ok = check_first_boundedness(actual, expected, model <= 1,
                                "constraint-only boundedness", model == 0) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001329
*/
bool
cached_generators_pending_boundedness() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  bool ok = true;
  for (int model = 0; model != 3; ++model) {
    Constraint_System cs;
    cs.insert(2*C == 1);
    cs.insert(A + B >= 0);
    cs.insert(A + B <= 2);
    C_Polyhedron actual(cs);
    (void) actual.minimized_generators();
    Constraint_System cuts;
    if (model == 0) {
      cuts.insert(A + B >= 3);
    }
    else if (model == 1) {
      cuts.insert(A >= 0);
      cuts.insert(B >= 0);
    }
    else {
      cuts.insert(A + B >= 1);
    }
    actual.add_constraints(cuts);
    for (const auto& constraint : std::as_const(cuts)) {
      cs.insert(constraint);
    }
    const C_Polyhedron expected(cs);
    ok = check_first_boundedness(actual, expected, model != 2,
                                "cached generators then pending cuts", model == 0) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001329
*/
bool
strict_face_first_boundedness() {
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
    cs.insert(A >= 0);
    cs.insert(B >= 0);
    cs.insert(A + B <= 1);
    C_Polyhedron actual(cs);
    if (cached != 0) {
      (void) actual.minimized_generators();
    }
    const Constraint cut = nnc ? A + B > 1 : A + B >= 1;
    actual.add_constraint(cut);
    cs.insert(cut);
    const C_Polyhedron expected(cs);
    // The strict cut removes the face; the closed cut keeps its segment.
    ok = check_first_boundedness(actual, expected, true,
                                "strict or closed boundary cut", nnc) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001329
*/
bool
pending_recession_clipping_boundedness() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Constraint_System cs;
  cs.insert(2*C == 1);
  C_Polyhedron actual(cs);
  (void) actual.minimized_generators();
  actual.add_constraint(B == 2*A + 1);
  cs.insert(B == 2*A + 1);
  C_Polyhedron expected(cs);
  bool ok = check_first_boundedness(actual, expected, false,
                                   "pending equality keeps an affine line");

  (void) actual.minimized_generators();
  Constraint_System cuts;
  cuts.insert(3*A >= -1);
  cuts.insert(3*A <= 2);
  actual.add_constraints(cuts);
  for (const auto& constraint : std::as_const(cuts)) {
    cs.insert(constraint);
  }
  expected = C_Polyhedron(cs);
  ok = check_first_boundedness(actual, expected, true,
                              "two cuts clip the line to a segment") && ok;

  (void) actual.minimized_generators();
  actual.add_constraint(A >= 1);
  cs.insert(A >= 1);
  expected = C_Polyhedron(cs);
  return check_first_boundedness(actual, expected, true,
                                "pending cut removes the segment", true) && ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(halfspace_is_unbounded);
  DO_TEST(square_is_bounded);
  DO_TEST(zero_dimensional_universe_is_bounded);
  DO_TEST(zero_dimensional_contradiction_is_bounded);
  DO_TEST(empty_positive_dimensional_polyhedron_is_bounded);
  DO_TEST(constraint_only_first_boundedness);
  DO_TEST(cached_generators_pending_boundedness);
  DO_TEST(strict_face_first_boundedness);
  DO_TEST(pending_recession_clipping_boundedness);
END_MAIN
