/* Test Box<Interval>::time_elapse_assign().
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

/*! @verifies PPL-SPEC-001039 */
bool
empty_state_or_rate_box_makes_time_elapse_empty() {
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

/*! @verifies PPL-SPEC-001039 */
bool
nonnegative_rates_preserve_nonnegative_orthant() {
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

/*! @verifies PPL-SPEC-001039 */
bool
unconstrained_rate_axis_removes_its_bounds() {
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

/*! @verifies PPL-SPEC-001039 */
bool
rates_of_both_signs_remove_upper_bounds() {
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

/*! @verifies PPL-SPEC-001039 */
bool
time_elapse_preserves_hidden_emptiness() {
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

/*! @verifies PPL-SPEC-001039 */
bool
reject_dimension_incompatible_rate_box() {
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

/*!
  @verifies PPL-SPEC-001039
*/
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

/*! @verifies PPL-SPEC-001039 */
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

/*! @verifies PPL-SPEC-001039 */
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

/*! @verifies PPL-SPEC-001039 */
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

/*! @verifies PPL-SPEC-001039 */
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

/*! @verifies PPL-SPEC-001039 */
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

/*! @verifies PPL-SPEC-001039 */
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


namespace {
/*!
  @verifies PPL-SPEC-001039
*/
TBox time_box_literal_frame(bool open_lower,bool open_upper) {
  const Variable A(0),B(1),C(2);TBox result(3);
  result.add_constraint(open_lower ? 2*A>-3 : 2*A>=-3);
  result.add_constraint(open_upper ? 2*A<5 : 2*A<=5);
  result.add_constraint(B==1);result.add_constraint(C==5);return result;
}
/*! @verifies PPL-SPEC-001039 */
bool unbounded_velocity_tails_preserve_only_the_uncrossable_initial_extreme() {
  const Variable A(0),B(1),C(2);
  for (bool open_lower : {false,true}) for (bool open_upper : {false,true})
    for (bool positive : {false,true}) for (bool strict_velocity : {false,true}) {
      TBox input=time_box_literal_frame(open_lower,open_upper),velocity(3);
      velocity.add_constraint(B==0);velocity.add_constraint(C==0);
      if (positive)velocity.add_constraint(strict_velocity ? A>0 : A>=0);
      else velocity.add_constraint(strict_velocity ? A<0 : A<=0);
      const TBox before_velocity(velocity);input.time_elapse_assign(velocity);
      TBox expected(3);expected.add_constraint(B==1);expected.add_constraint(C==5);
      if (positive)expected.add_constraint(open_lower ? 2*A>-3 : 2*A>=-3);
      else expected.add_constraint(open_upper ? 2*A<5 : 2*A<=5);
      if (input!=expected || velocity!=before_velocity || !input.OK())return false;
    }
  return true;
}
/*! @verifies PPL-SPEC-001039 */
bool independent_unbounded_rate_signs_keep_the_fixed_coordinate() {
  const Variable A(0),B(1),C(2);
  for (bool open : {false,true}) {
    TBox input(3);input.add_constraint(2*A>=-3);
    input.add_constraint(open ? 2*A<5 : 2*A<=5);
    input.add_constraint(open ? B>-3 : B>=-3);input.add_constraint(B<=4);
    input.add_constraint(C==5);
    TBox velocity(3);velocity.add_constraint(A<=0);
    velocity.add_constraint(B>=0);velocity.add_constraint(C==0);
    input.time_elapse_assign(velocity);
    TBox expected(3);expected.add_constraint(open ? 2*A<5 : 2*A<=5);
    expected.add_constraint(open ? B>-3 : B>=-3);expected.add_constraint(C==5);
    if (input!=expected || !input.OK())return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001039 */
bool unconstrained_velocity_on_one_axis_keeps_the_other_closed_and_open_bounds() {
  const Variable A(0),B(1),C(2);
  for (bool open_lower : {false,true}) for (bool open_upper : {false,true}) {
    TBox input=time_box_literal_frame(open_lower,open_upper),velocity(3);
    velocity.add_constraint(A==0);velocity.add_constraint(B==0);
    input.time_elapse_assign(velocity);
    TBox expected(3);expected.add_constraint(B==1);
    expected.add_constraint(open_lower ? 2*A>-3 : 2*A>=-3);
    expected.add_constraint(open_upper ? 2*A<5 : 2*A<=5);
    if (input!=expected || !input.OK())return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001039 */
bool box_time_elapse_zero_dimension_empty_products_and_rejections_follow_literal_sets() {
  for (Degenerate_Element left : {EMPTY,UNIVERSE}) for (Degenerate_Element right : {EMPTY,UNIVERSE}) {
    TBox input(0,left);const TBox velocity(0,right);input.time_elapse_assign(velocity);
    if (input!=TBox(0,left==EMPTY || right==EMPTY ? EMPTY : UNIVERSE))return false;
  }
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    TBox input(dim,kind);const TBox before(input),wrong(dim+1,EMPTY);
    bool caught=false;try { input.time_elapse_assign(wrong); }
    catch (const std::invalid_argument&) { caught=true; }
    if (!caught || input!=before || !input.OK())return false;
    TBox zero(dim);for (dimension_type k=0;k!=dim;++k)zero.add_constraint(Variable(k)==0);
    input.time_elapse_assign(zero);if (input!=before)return false;
    input.time_elapse_assign(TBox(dim,EMPTY));if (!input.is_empty())return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(empty_state_or_rate_box_makes_time_elapse_empty);
  DO_TEST(nonnegative_rates_preserve_nonnegative_orthant);
  DO_TEST(unconstrained_rate_axis_removes_its_bounds);
  DO_TEST(rates_of_both_signs_remove_upper_bounds);
  DO_TEST(time_elapse_preserves_hidden_emptiness);
  DO_TEST(reject_dimension_incompatible_rate_box);
  DO_TEST(finite_negative_velocity_with_fixed_frame);
  DO_TEST(finite_dyadic_positive_velocity);
  DO_TEST(zero_velocity_preserves_open_dyadic_frame);
  DO_TEST(mixed_finite_velocity_signs);
  DO_TEST(velocity_touching_zero_preserves_finite_endpoint_policy);
  DO_TEST(opposing_velocity_history_preserves_unused_coordinates);
  DO_TEST(unbounded_velocity_tails_preserve_only_the_uncrossable_initial_extreme);
  DO_TEST(independent_unbounded_rate_signs_keep_the_fixed_coordinate);
  DO_TEST(unconstrained_velocity_on_one_axis_keeps_the_other_closed_and_open_bounds);
  DO_TEST(box_time_elapse_zero_dimension_empty_products_and_rejections_follow_literal_sets);
END_MAIN
