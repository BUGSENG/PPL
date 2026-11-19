/* Test Box::refine_with_congruences(const Congruence_System&).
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
  \brief Universe Box constructed from empty congruences
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001045
*/
bool
empty_congruence_system_constructs_universe() {
  Congruence_System cgs;
  TBox box(cgs);

  Rational_Box known_result(0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// Box constructed from non-empty congruences and refine_with_congruences()
/*!
  @verifies PPL-SPEC-001019
*/
bool
unbounded_relational_equalities_do_not_bound_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Congruence_System cgs;
  cgs.insert(A + B %= 0);
  cgs.insert((1*A + 2*B + 3*C + 4*D %= 0) / 0);
  cgs.insert((2*A + 3*B + 4*C + 5*D %= 1) / 0);
  TBox box(4);
  box.refine_with_congruences(cgs);

  Rational_Box known_result(4);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// Box constructed from non-empty congruences
/*!
  @verifies PPL-SPEC-001019
*/
bool
proper_congruences_leave_equality_fixed_axis_unchanged() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert(B %= 3);
  cgs.insert(B %= 0);
  cgs.insert(C %= 7);

  TBox box(3);
  box.refine_with_congruences(cgs);

  Rational_Box known_result(3);
  known_result.add_constraint(A == 7);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001019
*/
bool
inconsistent_constant_congruence_system_is_empty() {
  Variable A(0);

  Congruence_System cgs;
  cgs.insert((0*A %= 1) / 2);

  TBox box(1);
  box.refine_with_congruences(cgs);

  Rational_Box known_result(1, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// Box constructed from non-empty congruences; congruences().
/*!
  @verifies PPL-SPEC-001019
*/
bool
refined_equality_hull_roundtrips_through_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert(B %= 3);
  cgs.insert(B %= 0);
  cgs.insert(C %= 7);

  TBox box(3);
  box.refine_with_congruences(cgs);

  TBox box1(box.congruences());

  Rational_Box known_result(3);
  known_result.add_constraint(A == 7);

  bool ok = check_result(box1, known_result);

  print_constraints(box, "*** box ***");
  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

// Box constructed from non-empty congruences.
/*!
  @verifies PPL-SPEC-001019
*/
bool
relational_equality_conflicts_with_fixed_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert((B %= 3) / 0);
  cgs.insert((A + B %= 0) / 0);
  cgs.insert(C %= 7);

  TBox box(3);
  box.refine_with_congruences(cgs);

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// refine_with_congruence()
/*!
  @verifies PPL-SPEC-001019
*/
bool
successive_unbounded_equalities_preserve_coordinate_universe() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBox box(4);
  box.refine_with_congruence((1*A + 2*B + 3*C + 4*D %= 0) / 0);
  box.refine_with_congruence((2*A + 3*B + 4*C + 5*D %= 1) / 0);

  Rational_Box known_result(4);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// Non-empty box; congruences().
/*!
  @verifies PPL-SPEC-001019
*/
bool
proper_residues_do_not_change_exported_equality_hull() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert(B %= 3);
  cgs.insert(B %= 0);
  cgs.insert(C %= 7);

  TBox box(3);
  box.refine_with_congruences(cgs);

  TBox box1(box.congruences());

  Rational_Box known_result(3);
  known_result.add_constraint(A == 7);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

// Non-empty Box; minimized_congruences().
/*!
  @verifies PPL-SPEC-001019
*/
bool
minimized_refined_congruences_retain_two_fixed_axes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert((B %= 3) / 0);
  cgs.insert((C %= 3) / 5);

  TBox box(3);
  box.refine_with_congruences(cgs);
  TBox box1(box.minimized_congruences());

  Rational_Box known_result(3);
  known_result.add_constraint(A == 7);
  known_result.add_constraint(B == 3);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

// Empty Box; minimized_congruences().
/*!
  @verifies PPL-SPEC-001019
*/
bool
minimized_refined_congruences_preserve_emptiness() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 0);
  cgs.insert((B %= 3) / 0);
  cgs.insert((A %= 0) / 0);
  cgs.insert(C %= 7);

  TBox box(3);
  box.refine_with_congruences(cgs);

  TBox box1(box.minimized_congruences());

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

/*!
  \brief Zero dimension universe; congruences()
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001031
*/
bool
zero_dimensional_universe_equality_hull_roundtrips() {
  TBox box(0);
  TBox box1(box.congruences());

  Rational_Box known_result(0);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

/*!
  \brief Zero dimension empty; congruences()
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001031
*/
bool
zero_dimensional_empty_equality_hull_roundtrips() {
  TBox box(0, EMPTY);
  TBox box1(box.congruences());

  Rational_Box known_result(0, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1(box.congruences()) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001019
*/
bool
reject_relational_congruence_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box1(2);

  try {
    // This is an invalid use of method
    // Box::refine_with_congruence: it is illegal
    // to refine with a congruence with bigger dimension.
    box1.refine_with_congruence(x %= 0);
    box1.refine_with_congruence(y - x + z %= 0);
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
  @verifies PPL-SPEC-001019
*/
bool
reject_congruence_system_outside_space() {
  Variable x(0);
  Variable y(1);

  TBox box(1);

  try {
    // This is an invalid use of the method
    // Box::refine_with_congruences(cs): it is illegal to
    // refine with a system of congruences that is dimensional incompatible
    // with the box.
    Congruence_System cgs;
    cgs.insert(x - y %= 0);
    box.refine_with_congruences(cgs);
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
  @verifies PPL-SPEC-001019
*/
bool
reject_equality_congruence_outside_space() {
  Variable y(1);

  TBox box(1);

  try {
    // This is an invalid use of the method
    // Box::refine_with_congruence(c): it is illegal to refine with a
    // congruence that contains a variable that is not in the space
    // of the box.
    box.refine_with_congruence((y %= 0) / 0);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_congruence_system_constructs_universe);
  DO_TEST(unbounded_relational_equalities_do_not_bound_coordinates);
  DO_TEST(proper_congruences_leave_equality_fixed_axis_unchanged);
  DO_TEST(inconsistent_constant_congruence_system_is_empty);
  DO_TEST(refined_equality_hull_roundtrips_through_congruences);
  DO_TEST(relational_equality_conflicts_with_fixed_coordinates);
  DO_TEST(successive_unbounded_equalities_preserve_coordinate_universe);
  DO_TEST(proper_residues_do_not_change_exported_equality_hull);
  DO_TEST(minimized_refined_congruences_retain_two_fixed_axes);
  DO_TEST(minimized_refined_congruences_preserve_emptiness);
  DO_TEST(zero_dimensional_universe_equality_hull_roundtrips);
  DO_TEST(zero_dimensional_empty_equality_hull_roundtrips);
  DO_TEST(reject_relational_congruence_outside_space);
  DO_TEST(reject_congruence_system_outside_space);
  DO_TEST(reject_equality_congruence_outside_space);
END_MAIN
