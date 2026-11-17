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

// Universe Box, zero dimensions and trivial congruence.
/*!
  @verifies PPL-SPEC-001019
*/
bool
tautological_constant_congruence_preserves_zero_dimensional_universe() {
  Congruence cg(Linear_Expression(0) %= 1);
  TBox box(0);
  box.refine_with_congruence(cg);

  Rational_Box known_result(0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// Universe Box, 4 dimensions and refine with a proper congruence
/*!
  @verifies PPL-SPEC-001019
*/
bool
proper_relational_congruence_does_not_bound_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Congruence cg(A + B %= 0);
  TBox box(4);
  box.refine_with_congruence(cg);

  Rational_Box known_result(4);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// Universe Box in 3D and refine with an equality congruence.
/*!
  @verifies PPL-SPEC-001019
*/
bool
equality_congruence_fixes_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence cg((A %= 7) / 0);

  TBox box(3);
  box.refine_with_congruence(cg);

  Rational_Box known_result(3);
  known_result.add_constraint(A == 7);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// Box in 1D and refine with an inconsistent proper congruence.
/*!
  @verifies PPL-SPEC-001019
*/
bool
inconsistent_constant_modulus_makes_box_empty() {
  Variable A(0);

  Congruence cg((0*A %= 1) / 2);

  TBox box(1);
  box.refine_with_congruence(cg);

  Rational_Box known_result(1, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

  return ok;
}

// refine_with_congruence()
/*!
  @verifies PPL-SPEC-001019
*/
bool
nonnegative_weighted_equality_forces_origin() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(A <= 5);
  cs.insert(A >= 0);
  cs.insert(B <= 5);
  cs.insert(B >= 0);
  cs.insert(C <= 5);
  cs.insert(C >= 0);
  cs.insert(D <= 5);
  cs.insert(D >= 0);
  TBox box(cs);
  box.refine_with_congruence((1*A + 2*B + 3*C + 4*D %= 0) / 0);

  Constraint_System known_cs;
  known_cs.insert(A == 0);
  known_cs.insert(B == 0);
  known_cs.insert(C == 0);
  known_cs.insert(D == 0);
  Rational_Box known_result(known_cs);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box ***");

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
  DO_TEST(tautological_constant_congruence_preserves_zero_dimensional_universe);
  DO_TEST(proper_relational_congruence_does_not_bound_coordinates);
  DO_TEST(equality_congruence_fixes_coordinate);
  DO_TEST(inconsistent_constant_modulus_makes_box_empty);
  DO_TEST(nonnegative_weighted_equality_forces_origin);
  DO_TEST(reject_relational_congruence_outside_space);
  DO_TEST(reject_equality_congruence_outside_space);
END_MAIN
