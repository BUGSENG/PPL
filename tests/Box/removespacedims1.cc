/* Remove some variables from the space.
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
  @verifies PPL-SPEC-000964
*/
bool
remove_all_constrained_axes_leaves_universe() {
  // Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);
  Variable x6(5);

  TBox box(6);
  box.add_constraint(x3 <= 2);
  box.add_constraint(x5 <= 3);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(x3);
  to_be_removed.insert(x5);

  box.remove_space_dimensions(to_be_removed);

  Rational_Box known_result(4);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.remove_space_dimensions({x3, x5}) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000964
*/
bool
remove_every_axis_of_nonempty_shape() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);
  Variable x6(5);
  Variable x7(6);
  Variable x8(7);

  TBox box(8);
  box.add_constraint(x1 <= 2);
  box.add_constraint(x5 <= 7);
  box.add_constraint(x2 <= 10);

  print_constraints(box, "*** box ***");

  // This is the set of the variables that we want to remove.
  Variables_Set to_be_removed;
  to_be_removed.insert(x1);
  to_be_removed.insert(x2);
  to_be_removed.insert(x3);
  to_be_removed.insert(x4);
  to_be_removed.insert(x5);
  to_be_removed.insert(x6);
  to_be_removed.insert(x7);
  to_be_removed.insert(x8);

  box.remove_space_dimensions(to_be_removed);

  Rational_Box known_result(0);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.remove_space_dimensions"
                    "({x1, x2, x3, x4, x5, x6, x7, x8}) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000964
*/
bool
removing_contradictory_axes_preserves_emptiness() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);

  TBox box(4);
  box.add_constraint(x2 >= 5);
  box.add_constraint(x4 >= 3);
  box.add_constraint(x4 <= 0);

  print_constraints(box, "*** box ***");

  Variables_Set to_be_removed;
  to_be_removed.insert(x1);
  to_be_removed.insert(x3);
  to_be_removed.insert(x4);

  box.remove_space_dimensions(to_be_removed);

  Rational_Box known_result(1, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.remove_space_dimensions({x1, x3, x4}) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000965
*/
bool
remove_higher_axes_down_to_zero_dimensions() {
  Variable x1(0);
  Variable x2(1);

  TBox box(2);
  box.add_constraint(x1 <= 2);
  box.add_constraint(x2 <= 10);

  print_constraints(box, "*** box ***");

  box.remove_higher_space_dimensions(0);

  Rational_Box known_result(0, UNIVERSE);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.remove_higher_space_dimensions(0) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000965
*/
bool
remove_higher_axes_preserves_hidden_emptiness() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);

  TBox box(4);
  box.add_constraint(x2 >= 5);
  box.add_constraint(x2 <= 0);
  box.add_constraint(x4 >= 3);

  print_constraints(box, "*** box ***");

  box.remove_higher_space_dimensions(1);

  Rational_Box known_result(1, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.remove_higher_space_dimensions(1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000965
*/
bool
remove_suffix_preserves_prefix_constraints() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);

  TBox box(5);
  box.add_constraint(x2 >= 5);
  box.add_constraint(x4 >= 3);

  print_constraints(box, "*** box ***");

  box.remove_higher_space_dimensions(3);

  Rational_Box known_result(3);
  known_result.add_constraint(x2 >= 5);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.remove_higher_space_dimensions(3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000965
*/
bool
removing_empty_suffix_is_identity() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);

  TBox box(3);
  box.add_constraint(x2 >= 5);

  print_constraints(box, "*** box ***");

  Rational_Box known_result(box);

  box.remove_higher_space_dimensions(3);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.remove_higher_space_dimensions(3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000965
*/
bool
reject_suffix_start_beyond_space_dimension() {
  TBox box(5);

  try {
    // This is an invalid use of the method
    // Box::remove_higher_dimensions(n): it is illegal to erase
    // a variable that is not in the space of the polyhedron.
    box.remove_higher_space_dimensions(7);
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
  @verifies PPL-SPEC-000964
*/
bool
reject_stale_axis_after_previous_projection() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x <= 3);
  cs.insert(y - 0*z <= 2);
  TBox box(cs);

  Variables_Set to_be_removed;
  to_be_removed.insert(z);

  box.remove_space_dimensions(to_be_removed);

  try {
    to_be_removed.insert(x);
    // This is an incorrect use use of method
    // Box::remove_dimensions(to_be_remove).
    // Here the set `to_be_removed' still contains variable `z'.
    // This variable is now beyond the space dimension,
    // so that a dimension-incompatibility exception is obtained.
    box.remove_space_dimensions(to_be_removed);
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
  @verifies PPL-SPEC-000965
*/
bool
remove_suffix_after_constraint_minimization() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);

  Constraint_System cs;
  cs.insert(x2 >= 6);
  cs.insert(x4 >= 4);
  cs.insert(x5 == 3);
  TBox box(cs);

  print_constraints(box, "*** box ***");

  cs = box.minimized_constraints();
  box.remove_higher_space_dimensions(3);

  Rational_Box known_result(3);
  known_result.add_constraint(x2 >= 6);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.remove_higher_space_dimensions(3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000964
*/
bool
remove_explicit_suffix_set_after_minimization() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);

  Constraint_System cs;
  cs.insert(x2 >= 6);
  cs.insert(x4 >= 4);
  cs.insert(x5 == 3);
  TBox box(cs);

  print_constraints(box, "*** box ***");

  Variables_Set to_be_removed;
  to_be_removed.insert(x4);
  to_be_removed.insert(x5);

  cs = box.minimized_constraints();
  box.remove_space_dimensions(to_be_removed);

  Rational_Box known_result(3);
  known_result.add_constraint(x2 >= 6);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.remove_space_dimensions({x4, x5}) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000964
*/
bool
removing_no_dimensions_preserves_empty_and_nonempty_boxes() {
  const Variables_Set none;
  for (dimension_type dimension : {dimension_type(0), dimension_type(2)}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      TBox box(dimension, kind);
      if (dimension != 0 && kind == UNIVERSE) {
        box.add_constraint(Variable(0) >= -3);
        box.add_constraint(Variable(0) <= 7);
        box.add_constraint(Variable(1) == 5);
      }
      const TBox saved(box);
      box.remove_space_dimensions(none);
      box.remove_space_dimensions(none);
      if (!box.OK() || box.space_dimension() != dimension || box != saved)
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(remove_all_constrained_axes_leaves_universe);
  DO_TEST(remove_every_axis_of_nonempty_shape);
  DO_TEST(removing_contradictory_axes_preserves_emptiness);
  DO_TEST(remove_higher_axes_down_to_zero_dimensions);
  DO_TEST(remove_higher_axes_preserves_hidden_emptiness);
  DO_TEST(remove_suffix_preserves_prefix_constraints);
  DO_TEST(removing_empty_suffix_is_identity);
  DO_TEST(reject_suffix_start_beyond_space_dimension);
  DO_TEST(reject_stale_axis_after_previous_projection);
  DO_TEST(remove_suffix_after_constraint_minimization);
  DO_TEST(remove_explicit_suffix_set_after_minimization);
  DO_TEST(removing_no_dimensions_preserves_empty_and_nonempty_boxes);
END_MAIN
