/* Test Box<Interval>::time_elapse_assign().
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

bool
test01() {
  TBox box1(2, EMPTY);
  TBox box2(2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.time_elapse_assign(box2);

  TBox box3(2);
  TBox box4(2, EMPTY);

  print_constraints(box3, "*** box3 ***");
  print_constraints(box4, "*** box4 ***");

  box3.time_elapse_assign(box4);

  bool ok = (box1.is_empty() && box3.is_empty());

  print_constraints(box1, "*** box1_time_elapse_assign(box2) ***");
  print_constraints(box3, "*** box3_time_elapse_assign(box4) ***");

  return ok;
}

bool
test02() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x >= 0);
  box1.add_constraint(y >= 0);

  TBox box2(2);
  box2.add_constraint(x >= 2);
  box2.add_constraint(x <= 4);
  box2.add_constraint(y == 3);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.time_elapse_assign(box2);

  Rational_Box known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(y >= 0);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1_time_elapse_assign(box2) ***");

  return ok;
}

bool
test03() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x >= 1);
  box1.add_constraint(x <= 3);
  box1.add_constraint(y >= 1);
  box1.add_constraint(y <= 3);

  TBox box2(2);
  box2.add_constraint(y == 5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.time_elapse_assign(box2);

  Rational_Box known_result(2);
  known_result.add_constraint(y >= 1);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1_time_elapse_assign(box2) ***");

  return ok;
}

bool
test04() {
  Variable x(0);
  Variable y(1);

  TBox box1(3);
  box1.add_constraint(x <= 3);
  box1.add_constraint(y <= 5);

  TBox box2(3);
  box2.add_constraint(x <= 2);
  box2.add_constraint(y <= 3);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.time_elapse_assign(box2);

  Rational_Box known_result(3);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1_time_elapse_assign(box2) ***");

  return ok;
}

bool
test05() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box1(3);
  box1.add_constraint(x <= 2);
  box1.add_constraint(x >= 1);
  box1.add_constraint(y <= 5);
  box1.add_constraint(y >= 10);
  box1.add_constraint(z >= 1);

  TBox box2(3);
  box2.add_constraint(x <= 9);
  box2.add_constraint(x >= 0);
  box2.add_constraint(y <= 3);
  box2.add_constraint(y >= -1);
  box2.add_constraint(z >= 2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.time_elapse_assign(box2);

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.time_elapse_assign(box2) ***");

  return ok;
}

bool
test06() {
  Variable x(0);

  TBox box1(1);
  box1.add_constraint(x == 1);

  TBox box2(2);

  try {
    // This is an invalid use of the method Box::time_elapse_assign(box2):
    // it is illegal to apply the method to two boxes that are not
    // dimension-compatible.
    box1.time_elapse_assign(box2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

template <typename Box_Type>
bool
check_finite_velocity_hull(Box_Type& state, const Box_Type& velocity,
                           const Rational_Box& literal_hull) {
  const Box_Type before(state), saved_velocity(velocity);
  state.time_elapse_assign(velocity);
  const NNC_Polyhedron represented(state);
  const NNC_Polyhedron time_zero(before);
  print_constraints(state, "*** finite-velocity time-elapse result ***");
  print_constraints(literal_hull, "*** literal coordinate hull ***");
  return state.OK() && velocity == saved_velocity
    && Rational_Box(state) == literal_hull
    && represented.contains(time_zero);
}

bool
finite_negative_velocity_with_fixed_frame() {
  const Variable A(0), B(1), C(2);
  TBox state(3), velocity(3);
  state.add_constraint(A >= 0);
  state.add_constraint(A <= 1);
  state.add_constraint(B >= 0);
  state.add_constraint(B <= 1);
  state.add_constraint(C == 3);
  velocity.add_constraint(A >= -2);
  velocity.add_constraint(A <= -1);
  velocity.add_constraint(B == 0);
  velocity.add_constraint(C == 0);
  Rational_Box hull(3);
  hull.add_constraint(A <= 1);
  hull.add_constraint(B >= 0);
  hull.add_constraint(B <= 1);
  hull.add_constraint(C == 3);
  return check_finite_velocity_hull(state, velocity, hull);
}

bool
finite_dyadic_positive_velocity() {
  const Variable A(0), B(1);
  TBox state(2), velocity(2);
  state.add_constraint(A >= -1);
  state.add_constraint(A <= 0);
  state.add_constraint(B == 2);
  velocity.add_constraint(2*A >= 1);
  velocity.add_constraint(A <= 1);
  velocity.add_constraint(B == 0);
  Rational_Box hull(2);
  hull.add_constraint(A >= -1);
  hull.add_constraint(B == 2);
  return check_finite_velocity_hull(state, velocity, hull);
}

bool
zero_velocity_preserves_open_dyadic_frame() {
  const Variable A(0), B(1);
  TBox state(2), velocity(2);
  state.add_constraint(2*A > -1);
  state.add_constraint(A <= 1);
  state.add_constraint(B >= 2);
  state.add_constraint(B < 3);
  velocity.add_constraint(A == 0);
  velocity.add_constraint(B == 0);
  Rational_Box hull(2);
  hull.add_constraint(2*A > -1);
  hull.add_constraint(A <= 1);
  hull.add_constraint(B >= 2);
  hull.add_constraint(B < 3);
  return check_finite_velocity_hull(state, velocity, hull);
}

bool
mixed_finite_velocity_signs() {
  const Variable A(0), B(1);
  TBox state(2), velocity(2);
  state.add_constraint(A >= 0);
  state.add_constraint(A <= 1);
  state.add_constraint(B >= 0);
  state.add_constraint(B <= 1);
  velocity.add_constraint(A >= -1);
  velocity.add_constraint(A <= 1);
  velocity.add_constraint(B >= -2);
  velocity.add_constraint(B <= -1);
  Rational_Box hull(2);
  hull.add_constraint(B <= 1);
  return check_finite_velocity_hull(state, velocity, hull);
}

bool
velocity_touching_zero_preserves_finite_endpoint_policy() {
  const Variable A(0), B(1);
  TBox state(2), velocity(2);
  state.add_constraint(A > -1);
  state.add_constraint(A < 2);
  state.add_constraint(B >= 3);
  state.add_constraint(B <= 4);
  velocity.add_constraint(A >= -1);
  velocity.add_constraint(A <= 0);
  velocity.add_constraint(B >= 0);
  velocity.add_constraint(B <= 1);
  Rational_Box hull(2);
  hull.add_constraint(A < 2);
  hull.add_constraint(B >= 3);
  return check_finite_velocity_hull(state, velocity, hull);
}

bool
opposing_velocity_history_preserves_unused_coordinates() {
  const Variable A(0), B(1), C(2);
  TBox state(3), negative(3), positive(3);
  state.add_constraint(A >= 0);
  state.add_constraint(A <= 1);
  state.add_constraint(B == 2);
  state.add_constraint(C >= -1);
  state.add_constraint(C <= 0);
  negative.add_constraint(A >= -2);
  negative.add_constraint(A <= -1);
  negative.add_constraint(B == 0);
  negative.add_constraint(C == 0);
  positive.add_constraint(A >= 1);
  positive.add_constraint(A <= 2);
  positive.add_constraint(B == 0);
  positive.add_constraint(C == 0);
  Rational_Box first_hull(3);
  first_hull.add_constraint(A <= 1);
  first_hull.add_constraint(B == 2);
  first_hull.add_constraint(C >= -1);
  first_hull.add_constraint(C <= 0);
  bool ok = check_finite_velocity_hull(state, negative, first_hull);
  Rational_Box final_hull(3);
  final_hull.add_constraint(B == 2);
  final_hull.add_constraint(C >= -1);
  final_hull.add_constraint(C <= 0);
  ok &= check_finite_velocity_hull(state, positive, final_hull);
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(finite_negative_velocity_with_fixed_frame);
  DO_TEST(finite_dyadic_positive_velocity);
  DO_TEST(zero_velocity_preserves_open_dyadic_frame);
  DO_TEST(mixed_finite_velocity_signs);
  DO_TEST(velocity_touching_zero_preserves_finite_endpoint_policy);
  DO_TEST(opposing_velocity_history_preserves_unused_coordinates);
END_MAIN
