/* Test Octagonal_Shape::unconstrain().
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
  @verifies PPL-SPEC-001205
*/
bool
unconstraining_one_coordinate_preserves_empty() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape os(2, EMPTY);
  print_constraints(os, "*** os ***");

  os.unconstrain(A);

  TOctagonal_Shape known_result(2, EMPTY);
  bool ok = (os == known_result);

  print_constraints(os, "*** after os.unconstrain(A) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001205
*/
bool
unconstraining_all_coordinates_preserves_empty() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape os(2, EMPTY);
  print_constraints(os, "*** os ***");

  Variables_Set vs(A, B);
  os.unconstrain(vs);

  TOctagonal_Shape known_result(2, EMPTY);
  bool ok = (os == known_result);

  print_constraints(os, "*** after os.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001205
*/
bool
single_coordinate_unconstraining_keeps_implied_bounds_on_other_coordinates() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape os(2);
  os.add_constraint(A == B);
  os.add_constraint(B >= 0);
  print_constraints(os, "*** os ***");

  os.unconstrain(B);

  TOctagonal_Shape known_result(2);
  known_result.add_constraint(A >= 0);

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.unconstrain(B) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001205
*/
bool
set_unconstraining_keeps_implied_bounds_on_other_coordinates() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape os(2);
  os.add_constraint(A == B);
  os.add_constraint(B >= 0);
  print_constraints(os, "*** os ***");

  Variables_Set vs(B);
  os.unconstrain(vs);

  TOctagonal_Shape known_result(2);
  known_result.add_constraint(A >= 0);

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001205
*/
bool
unconstraining_no_coordinates_preserves_zero_dimensional_empty() {
  TOctagonal_Shape os(0, EMPTY);
  print_constraints(os, "*** os ***");

  Variables_Set vs;
  os.unconstrain(vs);

  TOctagonal_Shape known_result(0, EMPTY);

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001205
*/
bool
unconstraining_no_coordinates_preserves_zero_dimensional_universe() {
  TOctagonal_Shape os(0);
  print_constraints(os, "*** os ***");

  Variables_Set vs;
  os.unconstrain(vs);

  TOctagonal_Shape known_result(0);

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001205
*/
bool
unconstraining_rejects_a_distant_out_of_space_coordinate() {
  try {
    TOctagonal_Shape os(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    os.unconstrain(Variable(7));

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
  @verifies PPL-SPEC-001205
*/
bool
unconstraining_rejects_a_set_with_an_out_of_space_coordinate() {
  try {
    TOctagonal_Shape os(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    Variables_Set vs(Variable(0), Variable(3));
    os.unconstrain(vs);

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
  @verifies PPL-SPEC-001205
*/
bool
unconstraining_multiple_coordinates_keeps_unrelated_unary_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape os(5);
  os.add_constraint(A - B == 9);
  os.add_constraint(A >= D + 2);
  os.add_constraint(C <= D);
  os.add_constraint(E <= B);
  os.add_constraint(E >= 0);
  print_constraints(os, "*** os ***");

  Variables_Set vs(A, B);
  vs.insert(D);
  os.unconstrain(vs);

  TOctagonal_Shape known_result(5);
  known_result.add_constraint(E >= 0);

  bool ok = (os == known_result);

  print_constraints(os, "*** after os.unconstrain(vs) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001205
*/
bool
unconstraining_rejects_the_first_coordinate_past_the_space() {
  try {
    TOctagonal_Shape os(4);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    os.unconstrain(Variable(4));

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

} // namespace

BEGIN_MAIN
  DO_TEST(unconstraining_one_coordinate_preserves_empty);
  DO_TEST(unconstraining_all_coordinates_preserves_empty);
  DO_TEST(single_coordinate_unconstraining_keeps_implied_bounds_on_other_coordinates);
  DO_TEST(set_unconstraining_keeps_implied_bounds_on_other_coordinates);
  DO_TEST(unconstraining_no_coordinates_preserves_zero_dimensional_empty);
  DO_TEST(unconstraining_no_coordinates_preserves_zero_dimensional_universe);
  DO_TEST(unconstraining_rejects_a_distant_out_of_space_coordinate);
  DO_TEST(unconstraining_rejects_a_set_with_an_out_of_space_coordinate);
  DO_TEST(unconstraining_multiple_coordinates_keeps_unrelated_unary_bounds);
  DO_TEST(unconstraining_rejects_the_first_coordinate_past_the_space);
END_MAIN
