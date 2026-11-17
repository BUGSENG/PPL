/* Test Box::expand_space_dimension().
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
  @verifies PPL-SPEC-000967
*/
bool
expand_universe_with_unconstrained_axis() {
  Variable A(0);

  TBox box(3);

  print_constraints(box, "*** box ***");

  box.expand_space_dimension(A, 1);

  TBox known_result(4);

  bool ok = (box == known_result);

  print_constraints(box, "*** after box.expand_space_dimension(A, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000967
*/
bool
expand_empty_shape_preserves_emptiness() {
  //  Variable A(0);
  Variable B(1);

  TBox box(3, EMPTY);

  print_constraints(box, "*** box ***");

  box.expand_space_dimension(B, 1);

  TBox known_result(4, EMPTY);

  bool ok = (box == known_result);

  print_constraints(box, "*** box.expand_space_dimension(B, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000967
*/
bool
zero_expansion_preserves_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(2);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  box.expand_space_dimension(A, 0);

  TBox known_result(2);
  known_result.add_constraint(A >= 0);

  bool ok = (box == known_result);

  print_constraints(box, "*** box.expand_space_dimension(A, 0) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000967
*/
bool
expand_empty_shape_with_recorded_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(2, EMPTY);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  box.expand_space_dimension(A, 1);

  TBox known_result(3, EMPTY);

  bool ok = (box == known_result);

  print_constraints(box, "*** box.expand_space_dimension(A, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000967
*/
bool
duplicate_nonnegative_axis_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(2);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  box.expand_space_dimension(A, 1);

  TBox known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(C >= 0);

  bool ok = (box == known_result);

  print_constraints(box, "*** box.expand_space_dimension(A, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000967
*/
bool
duplicate_axis_into_two_new_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBox box(2);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  box.expand_space_dimension(A, 2);

  TBox known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(D >= 0);

  bool ok = (box == known_result);

  print_constraints(box, "*** box.expand_space_dimension(A, 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000967
*/
bool
expand_bounded_and_fixed_axes_successively() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(C == 1);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  box.expand_space_dimension(A, 1);
  box.expand_space_dimension(C, 1);

  TBox known_result(5);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(C == 1);
  known_result.add_constraint(E == 1);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(D <= 1);

  bool ok = (box == known_result);

  print_constraints(box,
                    "*** box.expand_space_dimension(A, 1);"
                    " box.expand_space_dimension(C, 1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000967
*/
bool
expand_empty_bounded_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(2, EMPTY);
  box.add_constraint(A <= 2);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  box.expand_space_dimension(B, 1);

  TBox known_result(3, EMPTY);

  bool ok = (box == known_result);

  print_constraints(box, "*** box.expand_space_dimension(A, 2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(expand_universe_with_unconstrained_axis);
  DO_TEST(expand_empty_shape_preserves_emptiness);
  DO_TEST(zero_expansion_preserves_constraints);
  DO_TEST(expand_empty_shape_with_recorded_constraints);
  DO_TEST(duplicate_nonnegative_axis_constraints);
  DO_TEST(duplicate_axis_into_two_new_coordinates);
  DO_TEST(expand_bounded_and_fixed_axes_successively);
  DO_TEST(expand_empty_bounded_axis);
END_MAIN
