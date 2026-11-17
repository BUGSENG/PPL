/* Test Box::fold_space_dimensions().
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
  @verifies PPL-SPEC-000968
*/
bool
fold_universe_preserves_universe() {
  Variable A(0);
  Variable B(1);

  TBox box(3);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);

  box.fold_space_dimensions(to_fold, B);

  TBox known_result(2);

  bool ok = (box == known_result);

  print_constraints(box, "*** after folding {A} into B ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000968
*/
bool
fold_empty_shape_preserves_emptiness() {
  Variable A(0);
  Variable B(1);

  TBox box(3, EMPTY);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);

  box.fold_space_dimensions(to_fold, B);

  TBox known_result(2, EMPTY);

  bool ok = (box == known_result);

  print_constraints(box, "*** after folding {A} into B ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000968
*/
bool
fold_empty_axis_set_preserves_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;

  box.fold_space_dimensions(to_fold, B);

  TBox known_result(3);
  known_result.add_constraint(A >= 0);

  bool ok = (box == known_result);

  print_constraints(box, "*** after folding {} into B ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000968
*/
bool
fold_disjoint_intervals_takes_interval_hull() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 3);
  box.add_constraint(B >= 7);
  box.add_constraint(B <= 12);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);

  box.fold_space_dimensions(to_fold, B);

  TBox known_result(1);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(A <= 12);

  bool ok = (box == known_result);

  print_constraints(box, "*** after folding {A} into B ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000968
*/
bool
fold_two_intervals_into_fixed_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 3);
  box.add_constraint(B >= 7);
  box.add_constraint(B <= 12);
  box.add_constraint(C == 15);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);
  to_fold.insert(B);

  box.fold_space_dimensions(to_fold, C);

  TBox known_result(1);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(A <= 15);

  bool ok = (box == known_result);

  print_constraints(box, "*** after folding {A, B} into C ***");

  return ok;
}

// Test folding dimensions into a lower dimension.
/*!
  @verifies PPL-SPEC-000968
*/
bool
fold_higher_axes_into_lower_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBox box(4);
  box.add_constraint(A >= 0);
  box.add_constraint(C >= 0);
  box.add_constraint(D >= 0);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(C);
  to_fold.insert(D);

  box.fold_space_dimensions(to_fold, A);

  TBox known_result(2);
  known_result.add_constraint(A >= 0);

  bool ok = (box == known_result);

  print_constraints(box, "*** after folding {C, D} into A ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000968
*/
bool
fold_fixed_and_bounded_axes_into_middle_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBox box(4);
  box.add_constraint(A >= 0);
  box.add_constraint(B == 0);
  box.add_constraint(C >= 0);
  box.add_constraint(D >= 0);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(B);
  to_fold.insert(D);

  box.fold_space_dimensions(to_fold, C);

  TBox known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);

  bool ok = (box == known_result);

  print_constraints(box, "*** after folding {B, D} into C ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000968
*/
bool
fold_contradictory_shape_preserves_emptiness() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= -1);
  box.add_constraint(C >= 0);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(B);

  box.fold_space_dimensions(to_fold, A);

  TBox known_result(2, EMPTY);

  bool ok = (box == known_result);

  print_constraints(box, "*** after folding {B} into A ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-000968
*/
bool fold_rejects_invalid_dimensions_and_destination_overlap() {
  const Variable x(0), y(1), outside(2);
  for (bool empty : {false, true}) {
    for (unsigned bad_case = 0; bad_case < 4; ++bad_case) {
      TBox actual(2, empty ? EMPTY : UNIVERSE);
      actual.add_constraint(x >= 0);
      actual.add_constraint(x <= 2);
      actual.add_constraint(y == 3);
      const TBox before(actual);
      bool rejected = false;
      try {
        switch (bad_case) {
        case 0: actual.fold_space_dimensions(Variables_Set(x), outside); break;
        case 1: actual.fold_space_dimensions(Variables_Set(outside), x); break;
        case 2: actual.fold_space_dimensions(Variables_Set(x), x); break;
        default: actual.fold_space_dimensions(Variables_Set(), outside); break;
        }
      }
      catch (const std::invalid_argument& e) {
        rejected = true;
        nout << e.what() << '\n';
        if (std::string(e.what()).find("fold_space_dimensions") == std::string::npos)
          return false;
      }
      if (!rejected || actual != before || !actual.OK()) return false;
      actual.fold_space_dimensions(Variables_Set(x), y);
      TBox expected(1, empty ? EMPTY : UNIVERSE);
      expected.add_constraint(x >= 0);
      expected.add_constraint(x <= 3);
      if (actual != expected || !actual.OK()) return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000968
*/
bool fold_open_extrema_renumbers_the_destination() {
  const Variable a(0), b(1), c(2), d(3);
  TBox actual(4);
  actual.add_constraint(a >= -8);
  actual.add_constraint(a <= -7);
  actual.add_constraint(b > 0);
  actual.add_constraint(b <= 1);
  actual.add_constraint(c >= 3);
  actual.add_constraint(c < 4);
  actual.add_constraint(d == 9);
  const TBox donor(actual);
  actual.fold_space_dimensions(Variables_Set(b), c);
  // hull((0,1] union [3,4))=(0,4). Old C becomes B, and old D becomes C.
  TBox expected(3);
  expected.add_constraint(a >= -8);
  expected.add_constraint(a <= -7);
  expected.add_constraint(b > 0);
  expected.add_constraint(b < 4);
  expected.add_constraint(c == 9);
  const auto included = Poly_Gen_Relation::subsumes();
  return actual == expected && actual.space_dimension() == 3
    && actual.relation_with(point(-8*a + 2*b + 9*c)).implies(included)
    && !actual.relation_with(point(-8*a + 9*c)).implies(included)
    && !actual.relation_with(point(-8*a + 4*b + 9*c)).implies(included)
    && donor.space_dimension() == 4 && donor.OK() && actual.OK();
}

/*!
  @verifies PPL-SPEC-000968
*/
bool fold_unbounded_coordinate_preserves_the_frame() {
  const Variable a(0), b(1), c(2);
  TBox actual(3);
  actual.add_constraint(a == -1);
  actual.add_constraint(b >= 0);
  actual.add_constraint(b <= 1);
  actual.fold_space_dimensions(Variables_Set(c), b);
  TBox expected(2);
  expected.add_constraint(a == -1);
  const auto included = Poly_Gen_Relation::subsumes();
  TBox empty(3, EMPTY);
  empty.fold_space_dimensions(Variables_Set(c), b);
  return actual == expected && actual.space_dimension() == 2
    && actual.relation_with(point(-a - 100*b)).implies(included)
    && actual.relation_with(point(-a + 100*b)).implies(included)
    && !actual.relation_with(point(100*b)).implies(included)
    && empty.space_dimension() == 2 && empty.is_empty()
    && actual.OK() && empty.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(fold_universe_preserves_universe);
  DO_TEST(fold_empty_shape_preserves_emptiness);
  DO_TEST(fold_empty_axis_set_preserves_constraints);
  DO_TEST(fold_disjoint_intervals_takes_interval_hull);
  DO_TEST(fold_two_intervals_into_fixed_axis);
  DO_TEST(fold_higher_axes_into_lower_axis);
  DO_TEST(fold_fixed_and_bounded_axes_into_middle_axis);
  DO_TEST(fold_contradictory_shape_preserves_emptiness);
  DO_TEST(fold_rejects_invalid_dimensions_and_destination_overlap);
  DO_TEST(fold_open_extrema_renumbers_the_destination);
  DO_TEST(fold_unbounded_coordinate_preserves_the_frame);
END_MAIN
