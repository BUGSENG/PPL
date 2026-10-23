/* Test BD_Shape::unconstrain().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

/*! @verifies PPL-SPEC-001094 */
bool
unconstrain_single_axis_of_empty_shape() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2, EMPTY);
  print_constraints(bds, "*** bds ***");

  bds.unconstrain(A);

  TBD_Shape known_result(2, EMPTY);
  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.unconstrain(A) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001095 */
bool
unconstrain_all_axes_of_empty_shape() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2, EMPTY);
  print_constraints(bds, "*** bds ***");

  Variables_Set vs(A, B);
  bds.unconstrain(vs);

  TBD_Shape known_result(2, EMPTY);
  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.unconstrain(vs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001094 */
bool
unconstrain_equal_axis_preserves_implied_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A == B);
  bds.add_constraint(B >= 0);
  print_constraints(bds, "*** bds ***");

  bds.unconstrain(B);

  TBD_Shape known_result(2);
  known_result.add_constraint(A >= 0);

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.unconstrain(B) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001095 */
bool
unconstrain_axis_set_preserves_implied_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A == B);
  bds.add_constraint(B >= 0);
  print_constraints(bds, "*** bds ***");

  Variables_Set vs(B);
  bds.unconstrain(vs);

  TBD_Shape known_result(2);
  known_result.add_constraint(A >= 0);

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.unconstrain(vs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001095 */
bool
empty_axis_set_preserves_zero_dimensional_empty_shape() {
  TBD_Shape bds(0, EMPTY);
  print_constraints(bds, "*** bds ***");

  Variables_Set vs;
  bds.unconstrain(vs);

  TBD_Shape known_result(0, EMPTY);

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.unconstrain(vs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001095 */
bool
empty_axis_set_preserves_zero_dimensional_universe() {
  TBD_Shape bds(0);
  print_constraints(bds, "*** bds ***");

  Variables_Set vs;
  bds.unconstrain(vs);

  TBD_Shape known_result(0);

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.unconstrain(vs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001094 */
bool
reject_far_out_of_space_axis() {
  try {
    TBD_Shape bds(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    bds.unconstrain(Variable(7));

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

/*! @verifies PPL-SPEC-001095 */
bool
reject_axis_set_containing_out_of_space_axis() {
  try {
    TBD_Shape bds(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    Variables_Set vs(Variable(0), Variable(3));
    bds.unconstrain(vs);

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

/*! @verifies PPL-SPEC-001095 */
bool
unconstrain_multiple_axes_preserves_other_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A - B == 9);
  bds.add_constraint(A >= D + 2);
  bds.add_constraint(C <= D);
  bds.add_constraint(E <= B);
  bds.add_constraint(E >= 0);
  print_constraints(bds, "*** bds ***");

  Variables_Set vs(A, B);
  vs.insert(D);
  bds.unconstrain(vs);

  TBD_Shape known_result(5);
  known_result.add_constraint(E >= 0);

  bool ok = (bds == known_result);

  print_constraints(bds, "*** after bds.unconstrain(vs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001094 */
bool
reject_axis_equal_to_space_dimension() {
  try {
    TBD_Shape bds(7);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    bds.unconstrain(Variable(7));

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
  DO_TEST(unconstrain_single_axis_of_empty_shape);
  DO_TEST(unconstrain_all_axes_of_empty_shape);
  DO_TEST(unconstrain_equal_axis_preserves_implied_bound);
  DO_TEST(unconstrain_axis_set_preserves_implied_bound);
  DO_TEST(empty_axis_set_preserves_zero_dimensional_empty_shape);
  DO_TEST(empty_axis_set_preserves_zero_dimensional_universe);
  DO_TEST(reject_far_out_of_space_axis);
  DO_TEST(reject_axis_set_containing_out_of_space_axis);
  DO_TEST(unconstrain_multiple_axes_preserves_other_bounds);
  DO_TEST(reject_axis_equal_to_space_dimension);
END_MAIN
