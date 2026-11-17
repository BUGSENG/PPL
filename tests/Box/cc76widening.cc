/* Test Box::CC76_widening_assign().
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

/*! @verifies PPL-SPEC-001035 Checks retention at an exact default stop point. */
bool
cc76_widening_retains_next_default_stop_point() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x <= 1);

  TBox box2(2);
  box2.add_constraint(-x <= 3);
  box2.add_constraint(x <= 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.CC76_widening_assign(box2);

  Rational_Box known_result(2);
  known_result.add_constraint(x <= 1);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.CC76_widening_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001035 Checks wrapper agreement at a default threshold. */
bool
default_widening_matches_cc76_stop_point_behavior() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x <= 1);

  TBox box2(2);
  box2.add_constraint(-x <= 3);
  box2.add_constraint(x <= 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.widening_assign(box2);

  Rational_Box known_result(2);
  known_result.add_constraint(x <= 1);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.CC76_widening_assign(box2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001034 Checks unbounded extension when an explicit threshold range is empty. */
bool
empty_stop_point_range_drops_unstable_endpoint() {
  typedef TBox::interval_type::boundary_type tbt;
  // No stop point indeed.
  tbt stop_points;

  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x >= 1);
  box1.add_constraint(x <= 4);

  TBox box2(2);
  box2.add_constraint(x >= 3);
  box2.add_constraint(x <= 4);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.CC76_widening_assign(box2, &stop_points, &stop_points);

  Rational_Box known_result(2);
  known_result.add_constraint(x <= 4);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.CC76_widening_assign(box2) ***");

  return ok;
}

// All coordinates used below are integral or dyadic, hence exactly
// representable in each normal real interval instance.
/*!
  @verifies PPL-SPEC-001035
*/
template <typename Box_Type>
bool
check_token_result(const Box_Type& actual, const Rational_Box& expected,
                   const unsigned tokens, const unsigned expected_tokens) {
  print_constraints(actual, "*** token widening result ***");
  print_constraints(expected, "*** literal token widening oracle ***");
  nout << "remaining tokens: " << tokens << endl;
  return actual.OK() && Rational_Box(actual) == expected
    && tokens == expected_tokens;
}

/*! @verifies PPL-SPEC-001035 Checks one delayed upper escape followed by token exhaustion. */
bool
upper_escape_delay_then_widen() {
  const Variable A(0);
  TBox current(1), previous(1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 3);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 2);
  const TBox saved_previous(previous);
  Rational_Box delayed(1);
  delayed.add_constraint(A >= 0);
  delayed.add_constraint(A <= 3);
  Rational_Box widened(1);
  widened.add_constraint(A >= 0);
  unsigned tokens = 1;
  const bool precondition = current.contains(previous);
  current.CC76_widening_assign(previous, &tokens);
  bool ok = check_token_result(current, delayed, tokens, 0);
  current.CC76_widening_assign(previous, &tokens);
  ok &= check_token_result(current, widened, tokens, 0);
  return precondition && previous == saved_previous && ok;
}

/*! @verifies PPL-SPEC-001035 Checks two delayed lower escapes and subsequent widening. */
bool
lower_escape_two_token_budget() {
  const Variable A(0);
  TBox current(1), previous(1);
  current.add_constraint(A >= -3);
  current.add_constraint(A <= 0);
  previous.add_constraint(A >= -2);
  previous.add_constraint(A <= 0);
  const TBox saved_previous(previous);
  Rational_Box delayed(1);
  delayed.add_constraint(A >= -3);
  delayed.add_constraint(A <= 0);
  Rational_Box widened(1);
  widened.add_constraint(A <= 0);
  unsigned tokens = 2;
  const bool precondition = current.contains(previous);
  current.CC76_widening_assign(previous, &tokens);
  bool ok = check_token_result(current, delayed, tokens, 1);
  current.CC76_widening_assign(previous, &tokens);
  ok &= check_token_result(current, delayed, tokens, 0);
  current.CC76_widening_assign(previous, &tokens);
  ok &= check_token_result(current, widened, tokens, 0);
  return precondition && previous == saved_previous && ok;
}

/*! @verifies PPL-SPEC-001035 Checks that simultaneous losses on several axes spend one token. */
bool
opposing_axes_share_one_token() {
  const Variable A(0), B(1), C(2);
  TBox current(3), previous(3);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 3);
  current.add_constraint(B >= -3);
  current.add_constraint(B <= 0);
  current.add_constraint(C == 2);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 2);
  previous.add_constraint(B >= -2);
  previous.add_constraint(B <= 0);
  previous.add_constraint(C == 2);
  const TBox saved_previous(previous);
  const Rational_Box delayed(current);
  Rational_Box widened(3);
  widened.add_constraint(A >= 0);
  widened.add_constraint(B <= 0);
  widened.add_constraint(C == 2);
  unsigned tokens = 1;
  const bool precondition = current.contains(previous);
  current.CC76_widening_assign(previous, &tokens);
  bool ok = check_token_result(current, delayed, tokens, 0);
  current.CC76_widening_assign(previous, &tokens);
  ok &= check_token_result(current, widened, tokens, 0);
  return precondition && previous == saved_previous && ok;
}

/*! @verifies PPL-SPEC-001035 Checks that exact threshold growth and stable calls preserve tokens. */
bool
exact_stop_point_growth_keeps_budget() {
  const Variable A(0), B(1);
  TBox current(2), previous(2);
  current.add_constraint(A >= -2);
  current.add_constraint(A <= 2);
  current.add_constraint(B == 1);
  previous.add_constraint(A >= -1);
  previous.add_constraint(A <= 1);
  previous.add_constraint(B == 1);
  const TBox saved_previous(previous);
  const Rational_Box expected(current);
  unsigned tokens = 3;
  const bool precondition = current.contains(previous);
  current.CC76_widening_assign(previous, &tokens);
  bool ok = check_token_result(current, expected, tokens, 3);
  // A stable call also costs no token, through the public alias.
  const TBox stable(current);
  current.widening_assign(stable, &tokens);
  ok &= check_token_result(current, expected, tokens, 3);
  return precondition && previous == saved_previous && ok;
}

/*! @verifies PPL-SPEC-001035 Checks an ascending join history with delayed precision loss. */
bool
stable_iteration_then_join_escape() {
  const Variable A(0);
  TBox current(1), previous(1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(2*A <= 1);
  unsigned tokens = 1;
  const Rational_Box initial(current);
  const bool first_precondition = current.contains(previous);
  current.CC76_widening_assign(previous, &tokens);
  bool ok = check_token_result(current, initial, tokens, 1);
  const TBox stable(current);
  TBox next(1);
  next.add_constraint(A >= 0);
  next.add_constraint(A <= 3);
  current.upper_bound_assign(next);
  Rational_Box delayed(1);
  delayed.add_constraint(A >= 0);
  delayed.add_constraint(A <= 3);
  Rational_Box widened(1);
  widened.add_constraint(A >= 0);
  const bool next_precondition = current.contains(stable);
  current.widening_assign(stable, &tokens);
  ok &= check_token_result(current, delayed, tokens, 0);
  current.widening_assign(stable, &tokens);
  ok &= check_token_result(current, widened, tokens, 0);
  return first_precondition && next_precondition && ok;
}

/*! @verifies PPL-SPEC-001035 Checks exact empty-donor and universe calls without token consumption. */
bool
empty_donor_and_universe_do_not_spend() {
  const Variable A(0), B(1);
  TBox current(2);
  current.add_constraint(A >= -3);
  current.add_constraint(A <= 3);
  current.add_constraint(B == 1);
  const Rational_Box expected(current);
  const TBox empty(2, EMPTY);
  unsigned tokens = 2;
  const bool precondition = current.contains(empty);
  current.CC76_widening_assign(empty, &tokens);
  bool ok = check_token_result(current, expected, tokens, 2);
  TBox universe(2);
  const TBox bounded(current);
  const Rational_Box all(2);
  const bool universe_precondition = universe.contains(bounded);
  universe.CC76_widening_assign(bounded, &tokens);
  ok &= check_token_result(universe, all, tokens, 2);
  return precondition && universe_precondition && ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(cc76_widening_retains_next_default_stop_point);
  DO_TEST(default_widening_matches_cc76_stop_point_behavior);
  DO_TEST(empty_stop_point_range_drops_unstable_endpoint);
  DO_TEST(upper_escape_delay_then_widen);
  DO_TEST(lower_escape_two_token_budget);
  DO_TEST(opposing_axes_share_one_token);
  DO_TEST(exact_stop_point_growth_keeps_budget);
  DO_TEST(stable_iteration_then_join_escape);
  DO_TEST(empty_donor_and_universe_do_not_spend);
END_MAIN
