/* Test BD_Shape::CC76_extrapolation_assign().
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
#include <iterator>

namespace {

/*! @verifies PPL-SPEC-001121 Checks extrapolation keeps stable difference and default stop point. */
bool
extrapolation_keeps_stable_difference_and_default_stop_point() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(3);
  bds1.add_constraint(x <= 1);
  bds1.add_constraint(x - y <= 2);
  bds1.add_constraint(y - x <= 7);

  TBD_Shape bds2(3);
  bds2.add_constraint(x - y <= 2);
  bds2.add_constraint(-x <= 3);
  bds2.add_constraint(x <= 0);
  bds2.add_constraint(y - x <= 2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.CC76_extrapolation_assign(bds2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(x - y <= 2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.CC76_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks limited extrapolation preserves implied nonnegative bounds. */
bool
limited_extrapolation_preserves_implied_nonnegative_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds1(4);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 0);
  bds1.add_constraint(B <= 25);
  bds1.add_constraint(C >= 0);
  bds1.add_constraint(C <= 29);
  bds1.add_constraint(D >= 0);
  bds1.add_constraint(D <= 27);
  bds1.add_constraint(B - A <= 25);
  bds1.add_constraint(C - A <= 29);
  bds1.add_constraint(D - A <= 27);
  bds1.add_constraint(B - C <= 2);
  bds1.add_constraint(C - B <= 6);
  bds1.add_constraint(B - D <= 2);
  bds1.add_constraint(D - B <= 4);
  bds1.add_constraint(C - D <= 4);
  bds1.add_constraint(D - C <= 4);

  TBD_Shape bds2(4);
  bds2.add_constraint(A >= 0);
  bds2.add_constraint(B >= 0);
  bds2.add_constraint(B <= 26);
  bds2.add_constraint(C >= 3);
  bds2.add_constraint(C <= 29);
  bds2.add_constraint(D >= 2);
  bds2.add_constraint(D <= 28);
  bds2.add_constraint(B - A <= 26);
  bds2.add_constraint(C - A <= 29);
  bds2.add_constraint(D - A <= 28);
  bds2.add_constraint(B - C <= 0);
  bds2.add_constraint(C - B <= 6);
  bds2.add_constraint(B - D == 2);
  bds2.add_constraint(C - D <= 4);
  bds2.add_constraint(D - C <= 2);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 0);
  cs.insert(C >= 0);
  cs.insert(D >= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.upper_bound_assign(bds2);

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 26);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(B - A <= 26);
  known_result.add_constraint(B - C <= 2);
  known_result.add_constraint(B - D <= 2);
  known_result.add_constraint(C - D <= 4);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "bds1.limited_CC76_extrapolation_assign(bds2, cs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001121 Checks closed extrapolation drops growing unary bounds. */
bool
closed_extrapolation_drops_growing_unary_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds1(4);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(B >= 0);
  bds1.add_constraint(B <= 39);
  bds1.add_constraint(C >= 0);
  bds1.add_constraint(C <= 40);
  bds1.add_constraint(D >= 0);
  bds1.add_constraint(D <= 40);
  bds1.add_constraint(B - A <= 39);
  bds1.add_constraint(C - A <= 40);
  bds1.add_constraint(D - A <= 40);
  bds1.add_constraint(B - C <= 0);
  bds1.add_constraint(C - B <= 1);
  bds1.add_constraint(B - D <= 0);
  bds1.add_constraint(D - B <= 2);
  bds1.add_constraint(C - D <= 0);
  bds1.add_constraint(D - C <= 1);

  TBD_Shape bds2(4);
  bds2.add_constraint(A >= 0);
  bds2.add_constraint(B >= 0);
  bds2.add_constraint(B <= 38);
  bds2.add_constraint(C >= 0);
  bds2.add_constraint(C <= 39);
  bds2.add_constraint(D >= 0);
  bds2.add_constraint(D <= 40);
  bds2.add_constraint(B - A <= 38);
  bds2.add_constraint(C - A <= 39);
  bds2.add_constraint(D - A <= 40);
  bds2.add_constraint(B - C <= 0);
  bds2.add_constraint(C - B <= 1);
  bds2.add_constraint(B - D <= 0);
  bds2.add_constraint(D - B <= 2);
  bds2.add_constraint(C - D <= 0);
  bds2.add_constraint(D - C <= 1);

  // Force the closure of `bds1'.
  (void) (bds1 == bds2);

  BD_Shape<mpq_class> known_widening(4);
  known_widening.add_constraint(A >= 0);
  known_widening.add_constraint(B >= 0);
  known_widening.add_constraint(C >= 0);
  known_widening.add_constraint(D >= 0);
  known_widening.add_constraint(D <= 40);
  known_widening.add_constraint(D - A <= 40);
  known_widening.add_constraint(B - C <= 0);
  known_widening.add_constraint(C - B <= 1);
  known_widening.add_constraint(B - D <= 0);
  known_widening.add_constraint(D - B <= 2);
  known_widening.add_constraint(C - D <= 0);
  known_widening.add_constraint(D - C <= 1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.CC76_extrapolation_assign(bds2);

  print_constraints(bds1, "*** bds1.CC76_extrapolation_assign(bds2) ***");

  // Force the closure of `bds1'.
  (void) (bds1 == bds2);

  bool ok = (BD_Shape<mpq_class>(bds1) == known_widening);

  print_constraints(bds1, "*** bds1.closure_assign() ***");

  return ok;
}

/*! @verifies PPL-SPEC-001121 Checks default stop points preserve small expanding interval. */
bool
default_stop_points_preserve_small_expanding_interval() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A <= 0);
  bds1.add_constraint(B >= 0);
  bds1.add_constraint(B <= 2);
  bds1.add_constraint(B - A <= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(A <= 0);
  bds2.add_constraint(B >= 0);
  bds2.add_constraint(B <= 1);
  bds2.add_constraint(B - A <= 1);

  BD_Shape<mpq_class> known_result(bds1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.CC76_extrapolation_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.CC76_extrapolation_assign(bds2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001120
*/
TBD_Shape
make_growing_difference_strip(int i, Variable a, Variable b, Variable c) {
  TBD_Shape bds(3);
  if (i == 0) {
    bds.add_constraint(0 <= a-b);
    bds.add_constraint(     a-b <= 0);
    bds.add_constraint(-1 <= b-c);
    bds.add_constraint(      b-c <= 1);
  }
  else {
    bds.add_constraint(-i <= a-b);
    bds.add_constraint(      a-b <= i);
    bds.add_constraint(-1 <= b-c);
    bds.add_constraint(      b-c <= 1);
    bds.add_constraint(-i <= a-c);
    bds.add_constraint(      a-c <= i);
  }

  using namespace IO_Operators;
  nout << "*** n_" << i << " ***" << endl
       << bds << endl;

  // Force closure.
  (void) (bds == bds);
  return bds;
}

/*! @verifies PPL-SPEC-001120 Checks empty stop point extrapolation reclosed history stabilizes. */
bool
empty_stop_point_extrapolation_reclosed_history_stabilizes() {
  Variable a(0);
  Variable b(1);
  Variable c(2);
  unsigned i = 0;
  TBD_Shape m_i = make_growing_difference_strip(i, a, b, c);
  TBD_Shape m_i_next;
  while (i < 100) {

    using namespace IO_Operators;
    nout << "*** m_" << i << " ***" << endl
         << m_i << endl;

    m_i_next = make_growing_difference_strip(++i, a, b, c);
    TBD_Shape::coefficient_type_base* no_stop_points = nullptr;
    m_i_next.CC76_extrapolation_assign(m_i, no_stop_points, no_stop_points);
    m_i_next.upper_bound_assign(m_i);
    // Force closure.
    (void) (m_i_next == m_i_next);
    if (m_i == m_i_next) {

      nout << "*** m_" << i << " (fixpoint) ***" << endl
           << m_i << endl;

      return false;
    }
    m_i = m_i_next;
  }
  return true;
}

/*! @verifies PPL-SPEC-001121 Checks zero dimensional universe ignores empty history. */
bool
zero_dimensional_universe_ignores_empty_history() {
  TBD_Shape bds1(0);

  TBD_Shape bds2(0, EMPTY);

  BD_Shape<mpq_class> known_result(bds1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.CC76_extrapolation_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.CC76_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001121 Checks empty shapes extrapolate to empty shape. */
bool
empty_shapes_extrapolate_to_empty_shape() {
  TBD_Shape bds1(2, EMPTY);
  TBD_Shape bds2(2, EMPTY);
  BD_Shape<mpq_class> known_result(bds2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds2.CC76_extrapolation_assign(bds1);

  bool ok = check_result(bds2, known_result);

  print_constraints(bds2,
                    "*** bds2.CC76_extrapolation_assign(bds1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001121 Checks empty previous difference cycle preserves current shape. */
bool
empty_previous_difference_cycle_preserves_current_shape() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(A - B >= 2);
  bds1.add_constraint(B - C >= -1);
  bds1.add_constraint(C - A >= -3);

  TBD_Shape bds2(3);
  bds2.add_constraint(A - B >= 2);
  bds2.add_constraint(B - C >= 1);
  bds2.add_constraint(C - A >= 3);

  BD_Shape<mpq_class> known_result(bds1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.CC76_extrapolation_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.CC76_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001121 Checks default stop point preserves upper halfspace. */
bool
default_stop_point_preserves_upper_halfspace() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A <= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(A <= 1);
  bds2.add_constraint(B == -1);

  BD_Shape<mpq_class> known_result(bds1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.CC76_extrapolation_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.CC76_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001121 Checks extrapolation retains stable implied difference. */
bool
extrapolation_retains_stable_implied_difference() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(C <= 4);
  bds1.add_constraint(B >= 2);

  TBD_Shape bds2(3);
  bds2.add_constraint(C == 3);
  bds2.add_constraint(A - C >= 0);
  bds2.add_constraint(B - A >= 1);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= 2);
  known_result.add_constraint(C - B <= 2);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.CC76_extrapolation_assign(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.CC76_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001121 Checks reject extrapolation with smaller dimension. */
bool
reject_extrapolation_with_smaller_dimension() {
  TBD_Shape bds1(1);
  TBD_Shape bds2(2);

  try {
    // This is an invalid use of the method
    // BD_Shape::CC76_extrapolation_assign(bds): it is
    // illegal to apply this method to two polyhedra that are not
    // dimension-compatible.
    bds2.CC76_extrapolation_assign(bds1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001121 Checks reject extrapolation between large incompatible dimensions. */
bool
reject_extrapolation_between_large_incompatible_dimensions() {
  TBD_Shape bds1(5);
  TBD_Shape bds2(10);

  try {
    // This is an invalid use of the method
    // BD_Shape::CC76_widening_assign(bds2): it is illegal to apply
    // this method to two polyhedra that are not dimensional
    // compatible.
    bds2.CC76_extrapolation_assign(bds1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}


/*! @verifies PPL-SPEC-001120 Checks tokens delay extrapolation to next stop point. */
bool
tokens_delay_extrapolation_to_next_stop_point() {
  const Variable A(0), B(1);
  typedef TBD_Shape::coefficient_type_base Base;
  Base stop_points[] = { Base(0), Base(4), Base(8) };
  Base* const stop_end = std::end(stop_points);

  TBD_Shape previous(2);
  previous.add_constraint(A - B == 1);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  TBD_Shape current(2);
  current.add_constraint(A - B == 1);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 3);
  const C_Polyhedron before(current), old(previous);

  // Tokens delay the loss of precision, rather than changing the stop
  // points or the history supplied by the caller.
  unsigned tokens = 2;
  for (unsigned remaining : {1U, 0U}) {
    current.CC76_extrapolation_assign(previous, stop_points, stop_end, &tokens);
    if (tokens != remaining || !current.OK()
        || C_Polyhedron(current) != before)
      return false;
  }

  current.CC76_extrapolation_assign(previous, stop_points, stop_end, &tokens);
  C_Polyhedron expected(2);
  expected.add_constraint(A - B == 1);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 4);
  const C_Polyhedron after(current);
  print_constraints(current, "*** exhausted CC76 tokens ***");
  return tokens == 0 && current.OK() && after == expected
    && after.contains(before) && after.contains(old);
}

/*! @verifies PPL-SPEC-001120 Checks last stop point exhaustion drops only growing axis bound. */
bool
last_stop_point_exhaustion_drops_only_growing_axis_bound() {
  const Variable A(0), B(1);
  typedef TBD_Shape::coefficient_type_base Base;
  Base stop_points[] = { Base(0), Base(2), Base(4) };
  Base* const stop_end = std::end(stop_points);

  TBD_Shape previous(2);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  previous.add_constraint(B >= 0);
  previous.add_constraint(B <= 1);
  const C_Polyhedron old(previous);

  // An exact result must not consume a delay token.
  TBD_Shape unchanged(previous);
  unsigned tokens = 2;
  unchanged.CC76_extrapolation_assign(previous, stop_points, stop_end, &tokens);
  if (tokens != 2 || !unchanged.OK() || C_Polyhedron(unchanged) != old)
    return false;

  TBD_Shape current(2);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 3);
  current.add_constraint(B >= 0);
  current.add_constraint(B <= 5);
  const C_Polyhedron before(current);
  tokens = 0;
  current.CC76_extrapolation_assign(previous, stop_points, stop_end, &tokens);
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 4);
  expected.add_constraint(B >= 0);
  const C_Polyhedron after(current);
  // A reaches the next stop point. B has passed the last one, so its
  // upper bound is dropped while both stable lower bounds survive.
  print_constraints(current, "*** CC76 finite and exhausted stop points ***");
  return tokens == 0 && current.OK() && after == expected
    && after.contains(before) && after.contains(old);
}

} // namespace

BEGIN_MAIN
  DO_TEST(extrapolation_keeps_stable_difference_and_default_stop_point);
  DO_TEST(limited_extrapolation_preserves_implied_nonnegative_bounds);
  DO_TEST(closed_extrapolation_drops_growing_unary_bounds);
  DO_TEST(default_stop_points_preserve_small_expanding_interval);
  DO_TEST(empty_stop_point_extrapolation_reclosed_history_stabilizes);
  DO_TEST(zero_dimensional_universe_ignores_empty_history);
  DO_TEST(empty_shapes_extrapolate_to_empty_shape);
  DO_TEST(empty_previous_difference_cycle_preserves_current_shape);
  DO_TEST(default_stop_point_preserves_upper_halfspace);
  DO_TEST(extrapolation_retains_stable_implied_difference);
  DO_TEST(reject_extrapolation_with_smaller_dimension);
  DO_TEST(reject_extrapolation_between_large_incompatible_dimensions);
  DO_TEST(tokens_delay_extrapolation_to_next_stop_point);
  DO_TEST(last_stop_point_exhaustion_drops_only_growing_axis_bound);
END_MAIN
