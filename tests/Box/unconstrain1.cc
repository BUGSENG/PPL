/* Test Box::unconstrain().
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
  @verifies PPL-SPEC-000961
*/
bool
unconstrain_single_axis_of_empty_shape() {
  Variable A(0);
  Variable B(1);

  TBox box(2, EMPTY);
  print_constraints(box, "*** box ***");

  box.unconstrain(A);

  TBox known_result(2, EMPTY);
  bool ok = (box == known_result);

  print_constraints(box, "*** after box.unconstrain(A) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool
unconstrain_all_axes_of_empty_shape() {
  Variable A(0);
  Variable B(1);

  TBox box(2, EMPTY);
  print_constraints(box, "*** box ***");

  Variables_Set vs(A, B);
  box.unconstrain(vs);

  TBox known_result(2, EMPTY);
  bool ok = (box == known_result);

  print_constraints(box, "*** after box.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool
unconstrain_only_bounded_axis_leaves_universe() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(B >= 0);
  print_constraints(box, "*** box ***");

  box.unconstrain(B);

  TBox known_result(2);

  bool ok = (box == known_result);

  print_constraints(box, "*** after box.unconstrain(B) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool
unconstrain_singleton_set_leaves_universe() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(B >= 0);
  print_constraints(box, "*** box ***");

  Variables_Set vs(B);
  box.unconstrain(vs);

  TBox known_result(2);

  bool ok = (box == known_result);

  print_constraints(box, "*** after box.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool
empty_axis_set_preserves_zero_dimensional_empty_shape() {
  TBox box(0, EMPTY);
  print_constraints(box, "*** box ***");

  Variables_Set vs;
  box.unconstrain(vs);

  TBox known_result(0, EMPTY);

  bool ok = (box == known_result);

  print_constraints(box, "*** after box.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool
empty_axis_set_preserves_zero_dimensional_universe() {
  TBox box(0);
  print_constraints(box, "*** box ***");

  Variables_Set vs;
  box.unconstrain(vs);

  TBox known_result(0);

  bool ok = (box == known_result);

  print_constraints(box, "*** after box.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool
reject_far_out_of_space_axis() {
  try {
    TBox box(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    box.unconstrain(Variable(7));

    // It is an error if the exception is not thrown.
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool
reject_axis_set_containing_out_of_space_axis() {
  try {
    TBox box(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    Variables_Set vs(Variable(0), Variable(3));
    box.unconstrain(vs);

    // It is an error if the exception is not thrown.
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool
unconstrain_multiple_axes_preserves_other_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A == 9);
  box.add_constraint(E >= 0);
  box.add_constraint(9 >= D + 2);
  box.add_constraint(C <= 7);
  box.add_constraint(0 <= B);
  print_constraints(box, "*** box ***");

  Variables_Set vs(A, B);
  vs.insert(D);
  box.unconstrain(vs);

  TBox known_result(5);
  known_result.add_constraint(C <= 7);
  known_result.add_constraint(E >= 0);

  bool ok = (box == known_result);

  print_constraints(box, "*** after box.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool
reject_axis_equal_to_space_dimension() {
  try {
    TBox box(128);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    box.unconstrain(Variable(128));

    // It is an error if the exception is not thrown.
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}


/*!
  @verifies PPL-SPEC-000961
*/
bool selected_cylindrification_preserves_fresh_interval_contradictions() {
  const Variable A(0), B(1), C(2);
  for (bool use_set : {false, true}) {
    TBox actual(3);
    actual.add_constraint(B == 3);
    actual.add_constraint(A >= 1);
    actual.add_constraint(A <= 0);
    // No emptiness or dual-representation query precedes this operation.
    if (use_set) {
      Variables_Set selected;
      selected.insert(A);
      selected.insert(C);
      actual.unconstrain(selected);
    }
    else
      actual.unconstrain(A);
    if (actual.space_dimension() != 3 || !actual.is_empty() || !actual.OK())
      return false;
  }

  for (bool use_set : {false, true}) {
    TBox actual(3);
    actual.add_constraint(B == 3);
    actual.set_interval(A, TBox::interval_type(EMPTY));
    // set_interval deliberately defers the whole-box emptiness query.
    if (use_set) {
      Variables_Set selected;
      selected.insert(A);
      selected.insert(C);
      actual.unconstrain(selected);
    }
    else
      actual.unconstrain(A);
    if (!actual.is_empty() || actual.space_dimension() != 3 || !actual.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool unselected_contradictions_survive_real_axis_release() {
  const Variable A(0), B(1), C(2);
  for (bool use_set : {false, true}) {
    TBox actual(3);
    actual.add_constraint(A == -2);
    actual.add_constraint(B > 1);
    actual.add_constraint(B <= 1);
    if (use_set) {
      Variables_Set selected;
      selected.insert(A);
      selected.insert(C);
      actual.unconstrain(selected);
    }
    else
      actual.unconstrain(A);
    if (!actual.is_empty() || actual.space_dimension() != 3 || !actual.OK())
      return false;
  }

  for (bool use_set : {false, true}) {
    TBox actual(3);
    actual.add_constraint(A == -2);
    actual.set_interval(B, TBox::interval_type(EMPTY));
    if (use_set) {
      Variables_Set selected;
      selected.insert(A);
      selected.insert(C);
      actual.unconstrain(selected);
    }
    else
      actual.unconstrain(A);
    if (!actual.is_empty() || actual.space_dimension() != 3 || !actual.OK())
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000961
*/
TBox cartesian_release_model(unsigned released) {
  const Variable A(0), B(1), C(2);
  TBox literal(3);
  if ((released & 1U) == 0) {
    literal.add_constraint(2*A > -3);
    literal.add_constraint(2*A <= 5);
  }
  if ((released & 2U) == 0)
    literal.add_constraint(2*B == 1);
  if ((released & 4U) == 0)
    literal.add_constraint(C >= -2);
  return literal;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool cylindrical_products_retain_all_unselected_real_coordinates() {
  for (unsigned mask : {1U, 2U, 4U, 5U, 7U}) {
    TBox actual = cartesian_release_model(0);
    const TBox sibling(actual);
    Variables_Set selected;
    for (dimension_type id = 0; id < 3; ++id)
      if ((mask & (1U << id)) != 0)
        selected.insert(Variable(id));
    actual.unconstrain(selected);
    const TBox literal = cartesian_release_model(mask);
    if (actual != literal || sibling != cartesian_release_model(0)
        || !actual.OK())
      return false;
    actual.unconstrain(selected);
    if (actual != literal)
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000961
*/
bool cylindrical_admission_and_empty_axis_identities_have_valid_followups() {
  const Variable C(2), D(3);
  TBox actual = cartesian_release_model(0);
  const TBox before(actual);
  bool caught = false;
  try {
    actual.unconstrain(Variables_Set(D));
  }
  catch (const std::invalid_argument&) {
    caught = true;
  }
  if (!caught || actual != before)
    return false;
  actual.unconstrain(Variables_Set());
  if (actual != before)
    return false;
  actual.unconstrain(C);
  if (actual != cartesian_release_model(4))
    return false;
  for (Degenerate_Element element : {EMPTY, UNIVERSE}) {
    TBox scalar(0, element);
    const TBox original(scalar);
    scalar.unconstrain(Variables_Set());
    if (scalar != original || !scalar.OK())
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(unconstrain_single_axis_of_empty_shape);
  DO_TEST(unconstrain_all_axes_of_empty_shape);
  DO_TEST(unconstrain_only_bounded_axis_leaves_universe);
  DO_TEST(unconstrain_singleton_set_leaves_universe);
  DO_TEST(empty_axis_set_preserves_zero_dimensional_empty_shape);
  DO_TEST(empty_axis_set_preserves_zero_dimensional_universe);
  DO_TEST(reject_far_out_of_space_axis);
  DO_TEST(reject_axis_set_containing_out_of_space_axis);
  DO_TEST(unconstrain_multiple_axes_preserves_other_bounds);
  DO_TEST(reject_axis_equal_to_space_dimension);
  DO_TEST(selected_cylindrification_preserves_fresh_interval_contradictions);
  DO_TEST(unselected_contradictions_survive_real_axis_release);
  DO_TEST(cylindrical_products_retain_all_unselected_real_coordinates);
  DO_TEST(cylindrical_admission_and_empty_axis_identities_have_valid_followups);
END_MAIN
