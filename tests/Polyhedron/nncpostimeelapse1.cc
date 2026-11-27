/* Test Polyhedron::positive_time_elapse_assign().
   Copyright (C)      2013 Marco Faella <marfaella@gmail.com>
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
#include <initializer_list>
#include <sstream>

namespace {

// Positive time elapse between: the origin and an open half-plane.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
positive_time_from_origin_with_open_halfplane() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(x == 0);
  ph1.add_constraint(y == 0);

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(x > 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  ph1.positive_time_elapse_assign(ph2);

  print_generators(ph1, "*** ph1_positive_time_elapse_assign(ph2) ***");

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(x>0);

  bool ok = (ph1 == known_result);

  return ok;
}

// Positive time elapse between: a square without a side and a half-strip.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
positive_time_from_half_open_square_with_half_strip() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(x <= 1);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(y <= 1);

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(x > 0);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(y < 0);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.positive_time_elapse_assign(ph2);

  print_generators(ph1, "*** ph1_positive_time_elapse_assign(ph2) ***");

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(x>0);
  known_result.add_constraint(y<1);

  bool ok = (ph1 == known_result);

  return ok;
}

// Positive time elapse between: a closed square and an unbounded C-polyhedron.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
positive_time_from_square_with_closed_rate_polyhedron() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(x >= 0);
  ph1.add_constraint(x <= 1);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(y <= 1);

  C_Polyhedron ph2(2);
  ph2.add_constraint(x >= 0);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(y <= 0);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.positive_time_elapse_assign(ph2);

  print_generators(ph1, "*** ph1_positive_time_elapse_assign(ph2) ***");

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(y <= 1);

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** ph1_positive_time_elapse_assign(ph2) ***");

  return ok;
}

// The same as positive_time_from_square_with_closed_rate_polyhedron, but with two NNC polyhedra.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
positive_time_from_square_with_nnc_rate_polyhedron() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(x >= 0);
  ph1.add_constraint(x <= 1);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(y <= 1);

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(x >= 0);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(y <= 0);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.positive_time_elapse_assign(ph2);

  print_generators(ph1, "*** ph1_positive_time_elapse_assign(ph2) ***");

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(y <= 1);

  bool ok = (ph1 == known_result);

  return ok;
}

// Positive time elapse between the universe and a point.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
positive_time_from_universe_with_point() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(x == 1);
  ph2.add_constraint(y == 1);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.positive_time_elapse_assign(ph2);

  print_generators(ph1, "*** ph1_positive_time_elapse_assign(ph2) ***");

  NNC_Polyhedron known_result(2);

  bool ok = (ph1 == known_result);

  return ok;
}

// Positive time elapse between a point and the universe.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
positive_time_from_point_with_universe() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(x == 1);
  ph1.add_constraint(y == 1);

  NNC_Polyhedron ph2(2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.positive_time_elapse_assign(ph2);

  print_generators(ph1, "*** ph1_positive_time_elapse_assign(ph2) ***");

  NNC_Polyhedron known_result(2);

  bool ok = (ph1 == known_result);
  return ok;
}

// Positive time elapse between two rational points with different
// denominators.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
positive_time_between_rational_points() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point(x+y,2));

  NNC_Polyhedron ph2(2, EMPTY);
  ph2.add_generator(point(x+y,3));

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  ph1.positive_time_elapse_assign(ph2);

  print_generators(ph1, "*** ph1_positive_time_elapse_assign(ph2) ***");

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(2*x > 1);
  known_result.add_constraint(x == y);

  bool ok = (ph1 == known_result);
  return ok;
}


// Positive time elapse between Polyhedra with two different dimensions.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
reject_positive_time_dimension_mismatch() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(1);
  ph1.add_constraint(x > 0);

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(x > 0);
  ph2.add_constraint(y > 1);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  bool known_result = false;

  try
  {
    ph1.positive_time_elapse_assign(ph2);
    print_generators(ph1, "*** ph1_positive_time_elapse_assign(ph2) ***");
  }
  catch (std::invalid_argument&)
  {
    known_result=true;
  }

  bool ok = (known_result == true);
  return ok;
}


// Positive time elapse between two zero-dimensional polyhedra where
// the second one is empty.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
zero_dimensional_empty_rate_absorbs_positive_time() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(0);

  NNC_Polyhedron ph2(0, EMPTY);

  ph1.positive_time_elapse_assign(ph2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(0, EMPTY);

  bool ok = (ph1 == known_result);
  return ok;
}

// Positive time elapse between a polyhedron and the empty polyhedron.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
empty_rate_absorbs_positive_time() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(y > 1);

  NNC_Polyhedron ph2(2, EMPTY);

  ph1.positive_time_elapse_assign(ph2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);
  return ok;
}

// Positive time elapse between the empty polyhedron and another polyhedron.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
empty_initial_state_absorbs_positive_time() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, EMPTY);

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(x > 0);
  ph2.add_constraint(y > 1);

  ph1.positive_time_elapse_assign(ph2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);
  return ok;
}

// Positive time elapse between an empty polyhedron with non-processed
// pending constraints and a normal polyhedron.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
latent_empty_initial_state_absorbs_positive_time() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  const int lower = 0, upper = 2;
#else
  const int lower = 255, upper = 257;
#endif
  ph1.add_constraint(x >= lower);
  ph1.add_constraint(x <= upper);
  ph1.add_constraint(y >= lower);
  ph1.add_constraint(y <= upper);

  Variables_Set vars(x, y);

  // Defines constraints of an empty polyhedron.
  Constraint_System cs;
  cs.insert(x > y);
  cs.insert(x < y);

  // Adding pending constraints.
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  // Keep the contradiction pending without requiring an unrepresentable
  // wrapping frequency. The positive-time operation is the subject here.
  ph1.add_constraints(cs);
#else
  ph1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs, 16, false);
#endif

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(x > 0);
  ph2.add_constraint(y > 1);

  ph1.positive_time_elapse_assign(ph2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);
  return ok;
}

// Positive time elapse between a normal polyhedron and an empty
// polyhedron with non-processed pending constraints.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
latent_empty_rate_absorbs_positive_time() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(y > 1);

  NNC_Polyhedron ph2(2);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS <= 16
  const int lower = 0, upper = 2;
#else
  const int lower = 255, upper = 257;
#endif
  ph2.add_constraint(x >= lower);
  ph2.add_constraint(x <= upper);
  ph2.add_constraint(y >= lower);
  ph2.add_constraint(y <= upper);

  Variables_Set vars(x, y);

  // Defines constraints of an EMPTY Polyhedron
  Constraint_System cs;
  cs.insert(x > y);
  cs.insert(x < y);

  // Adding pending constraints
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS <= 16
  // Keep the contradiction pending without requiring an unrepresentable
  // wrapping frequency. The positive-time operation is the subject here.
  // 16-bit coefficients also overflow when wrapping 8-bit values near 256.
  ph2.add_constraints(cs);
#else
  ph2.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs, 16, true);
#endif

  ph1.positive_time_elapse_assign(ph2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);
  return ok;
}


// Neither an inconsistent initial state nor inconsistent rates has a flow.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
latent_empty_positive_time_elapse() {
  Variable A(0);
  NNC_Polyhedron empty_initial(1, UNIVERSE);
  empty_initial.add_constraint(A > 0);
  empty_initial.add_constraint(A <= 0);
  NNC_Polyhedron rate(1, EMPTY);
  rate.add_generator(point(A));
  empty_initial.positive_time_elapse_assign(rate);

  NNC_Polyhedron initial(1, EMPTY);
  initial.add_generator(point(A, 3));
  NNC_Polyhedron empty_rate(1, UNIVERSE);
  empty_rate.add_constraint(A > 0);
  empty_rate.add_constraint(A <= 0);
  initial.positive_time_elapse_assign(empty_rate);
  const NNC_Polyhedron empty(1, EMPTY);
  return empty_initial == empty && initial == empty
    && empty_initial.OK() && initial.OK() && rate.OK() && empty_rate.OK();
}

// A zero velocity preserves an open rational segment, including its facets.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
zero_velocity_strict_segment() {
  Variable A(0), B(1);
  NNC_Polyhedron expected(2, UNIVERSE);
  expected.add_constraint(A == B);
  expected.add_constraint(3*A > 1);
  expected.add_constraint(3*A < 2);
  C_Polyhedron closed_zero(2, EMPTY);
  closed_zero.add_generator(point());
  NNC_Polyhedron open_topology_zero(2, EMPTY);
  open_topology_zero.add_generator(point());
  NNC_Polyhedron with_closed_rates(expected);
  with_closed_rates.positive_time_elapse_assign(closed_zero);
  NNC_Polyhedron with_nnc_rates(expected);
  with_nnc_rates.positive_time_elapse_assign(open_topology_zero);

  NNC_Polyhedron lower_endpoint(2, EMPTY);
  lower_endpoint.add_generator(point(A + B, 3));
  NNC_Polyhedron upper_endpoint(2, EMPTY);
  upper_endpoint.add_generator(point(2*A + 2*B, 3));
  return with_closed_rates == expected && with_nnc_rates == expected
    && !with_closed_rates.contains(lower_endpoint)
    && !with_closed_rates.contains(upper_endpoint)
    && with_closed_rates.OK() && with_nnc_rates.OK()
    && closed_zero.OK() && open_topology_zero.OK();
}

// Time is positive: the original point survives exactly when zero is a rate.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
zero_rate_controls_strict_endpoint() {
  Variable A(0);
  NNC_Polyhedron initial(1, EMPTY);
  initial.add_generator(point(A, 3));
  NNC_Polyhedron open_rates(1, UNIVERSE);
  open_rates.add_constraint(A > -1);
  open_rates.add_constraint(A < 0);
  NNC_Polyhedron zero_included_rates(1, UNIVERSE);
  zero_included_rates.add_constraint(A > -1);
  zero_included_rates.add_constraint(A <= 0);
  C_Polyhedron closed_rates(1, UNIVERSE);
  closed_rates.add_constraint(A >= -1);
  closed_rates.add_constraint(A <= 0);
  NNC_Polyhedron open_result(initial);
  open_result.positive_time_elapse_assign(open_rates);
  NNC_Polyhedron included_result(initial);
  included_result.positive_time_elapse_assign(zero_included_rates);
  NNC_Polyhedron closed_result(initial);
  closed_result.positive_time_elapse_assign(closed_rates);

  NNC_Polyhedron expected_open(1, UNIVERSE);
  expected_open.add_constraint(3*A < 1);
  NNC_Polyhedron expected_closed(1, UNIVERSE);
  expected_closed.add_constraint(3*A <= 1);
  return open_result == expected_open && included_result == expected_closed
    && closed_result == expected_closed && !open_result.contains(initial)
    && included_result.contains(initial) && closed_result.contains(initial)
    && open_result.OK() && included_result.OK() && closed_result.OK()
    && open_rates.OK() && zero_included_rates.OK() && closed_rates.OK();
}

// A velocity line preserves the initial point's transverse affine equation.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
line_velocity_affine_invariant() {
  Variable A(0), B(1);
  NNC_Polyhedron initial(2, EMPTY);
  initial.add_generator(point(3*A + 2*B, 6));
  C_Polyhedron closed_rates(2, EMPTY);
  closed_rates.add_generator(point());
  closed_rates.add_generator(line(A + B));
  NNC_Polyhedron nnc_rates(2, EMPTY);
  nnc_rates.add_generator(point());
  nnc_rates.add_generator(line(A + B));
  NNC_Polyhedron closed_result(initial);
  closed_result.positive_time_elapse_assign(closed_rates);
  NNC_Polyhedron nnc_result(initial);
  nnc_result.positive_time_elapse_assign(nnc_rates);
  NNC_Polyhedron expected(2, UNIVERSE);
  expected.add_constraint(6*A - 6*B == 1);
  return closed_result == expected && nnc_result == expected
    && closed_result.contains(initial) && nnc_result.contains(initial)
    && closed_result.OK() && nnc_result.OK()
    && closed_rates.OK() && nnc_rates.OK();
}


// C receivers compute the smallest closed approximation of positive flow.
/*!
 * @verifies PPL-SPEC-001361
 */
bool
closed_positive_time_elapse_boundaries() {
  Variable A(0), B(1);
  C_Polyhedron start(2, EMPTY);
  start.add_generator(point(3*A + 2*B, 6));
  C_Polyhedron velocity(2, EMPTY);
  velocity.add_generator(point(A + B));
  C_Polyhedron closed_ray(start);
  closed_ray.positive_time_elapse_assign(velocity);
  NNC_Polyhedron open_ray(start);
  open_ray.positive_time_elapse_assign(velocity);
  C_Polyhedron expected_closed_ray(2, UNIVERSE);
  expected_closed_ray.add_constraint(6*A - 6*B == 1);
  expected_closed_ray.add_constraint(2*A >= 1);
  NNC_Polyhedron expected_open_ray(2, UNIVERSE);
  expected_open_ray.add_constraint(6*A - 6*B == 1);
  expected_open_ray.add_constraint(2*A > 1);
  NNC_Polyhedron nnc_start(2, EMPTY);
  nnc_start.add_generator(point(3*A + 2*B, 6));
  if (closed_ray != expected_closed_ray || open_ray != expected_open_ray
      || !closed_ray.contains(start) || open_ray.contains(nnc_start)
      || !closed_ray.OK() || !open_ray.OK()) {
    return false;
  }

  C_Polyhedron origin(2, EMPTY);
  origin.add_generator(point());
  NNC_Polyhedron strict_rates(2, UNIVERSE);
  strict_rates.add_constraint(A > 0);
  strict_rates.add_constraint(B > 0);
  C_Polyhedron closed_quadrant(origin);
  closed_quadrant.positive_time_elapse_assign(strict_rates);
  NNC_Polyhedron open_quadrant(origin);
  open_quadrant.positive_time_elapse_assign(strict_rates);
  C_Polyhedron expected_closed_quadrant(2, UNIVERSE);
  expected_closed_quadrant.add_constraint(A >= 0);
  expected_closed_quadrant.add_constraint(B >= 0);
  NNC_Polyhedron expected_open_quadrant(2, UNIVERSE);
  expected_open_quadrant.add_constraint(A > 0);
  expected_open_quadrant.add_constraint(B > 0);
  C_Polyhedron axis_point(2, EMPTY);
  axis_point.add_generator(point(A));
  NNC_Polyhedron nnc_origin(2, EMPTY);
  nnc_origin.add_generator(point());
  NNC_Polyhedron nnc_axis_point(2, EMPTY);
  nnc_axis_point.add_generator(point(A));
  return closed_quadrant == expected_closed_quadrant
    && open_quadrant == expected_open_quadrant
    && closed_quadrant.contains(origin) && closed_quadrant.contains(axis_point)
    && !open_quadrant.contains(nnc_origin)
    && !open_quadrant.contains(nnc_axis_point)
    && closed_quadrant.OK() && open_quadrant.OK() && strict_rates.OK();
}

// The scalar oracle uses only endpoint order and the sign of the velocity.
// For t>0 a nonzero positive rate makes the lower endpoint strict unless
// zero is an admitted velocity; allowing t=0 retains the original endpoint.
/*!
  @verifies PPL-SPEC-001361
*/
struct Elapse_Interval {
  int lower;
  int upper;
  int denominator;
  bool lower_open;
  bool upper_open;
};

/*!
  @verifies PPL-SPEC-001361
*/
void
add_elapse_interval(NNC_Polyhedron& p, const Elapse_Interval& i) {
  const Variable A(0);
  p.add_constraint(i.lower_open ? i.denominator*A > i.lower
                               : i.denominator*A >= i.lower);
  p.add_constraint(i.upper_open ? i.denominator*A < i.upper
                               : i.denominator*A <= i.upper);
}

/*!
  @verifies PPL-SPEC-001361
*/
bool
restore_elapse_history(NNC_Polyhedron& p, unsigned history) {
  if (history == 1) {
    (void)p.minimized_generators();
  }
  else if (history == 2) {
    NNC_Polyhedron from_generators(p.generators());
    p.m_swap(from_generators);
  }
  else if (history == 3) {
    std::ostringstream out;
    p.ascii_dump(out);
    std::istringstream in(out.str());
    NNC_Polyhedron restored;
    if (!restored.ascii_load(in)) {
      return false;
    }
    p.m_swap(restored);
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001361
 */
bool
check_literal_elapse(const Elapse_Interval& initial,
                     const Elapse_Interval& velocity,
                     bool positive_time, unsigned history,
                     unsigned geometry) {
  const Variable A(0), B(1);
  const dimension_type dimension = geometry == 0 ? 1 : 2;
  NNC_Polyhedron state(dimension), rates(dimension);
  if (history == 4) {
    // Admit genuine pending rows after minimizing a larger, valid object.
    (void)state.minimized_generators();
    (void)rates.minimized_generators();
  }
  add_elapse_interval(state, initial);
  add_elapse_interval(rates, velocity);
  if (geometry != 0) {
    rates.add_constraint(B == 2*A);
    if (geometry == 2) {
      state.add_constraint(B == 2*A + 1);
    }
  }
  if (!restore_elapse_history(state, history)
      || !restore_elapse_history(rates, history)) {
    return false;
  }
  const NNC_Polyhedron original_rates(rates);
  NNC_Polyhedron expected(dimension);
  if (geometry == 2) {
    expected.add_constraint(B == 2*A + 1);
  }
  const bool zero_rate = velocity.lower == 0 && velocity.upper == 0;
  const bool includes_zero
    = (velocity.lower < 0 || (velocity.lower == 0 && !velocity.lower_open))
      && (velocity.upper > 0 || (velocity.upper == 0 && !velocity.upper_open));
  if (zero_rate) {
    add_elapse_interval(expected, initial);
  }
  else if (velocity.lower >= 0) {
    const bool strict = initial.lower_open || (positive_time && !includes_zero);
    expected.add_constraint(strict ? initial.denominator*A > initial.lower
                                   : initial.denominator*A >= initial.lower);
  }
  else if (velocity.upper <= 0) {
    const bool strict = initial.upper_open || (positive_time && !includes_zero);
    expected.add_constraint(strict ? initial.denominator*A < initial.upper
                                   : initial.denominator*A <= initial.upper);
  }
  // With both velocity signs, the scalar trajectory covers the whole line.
  if (positive_time) {
    state.positive_time_elapse_assign(rates);
  }
  else {
    state.time_elapse_assign(rates);
  }
  if (state != expected || rates != original_rates || !state.OK() || !rates.OK()) {
    nout << "elapse mismatch: positive=" << positive_time
         << " history=" << history << " geometry=" << geometry
         << " velocity=" << velocity.lower << '/' << velocity.denominator
         << ',' << velocity.upper << '/' << velocity.denominator
         << " initial-open=" << initial.lower_open << ',' << initial.upper_open
         << '\n';
    print_constraints(state, "computed");
    print_constraints(expected, "literal expected");
    return false;
  }
  return true;
}

/* @verifies PPL-SPEC-001361 */
bool
check_elapse_sign_family(unsigned family, bool positive_time,
                         unsigned geometry = 0) {
  const Elapse_Interval velocities[] = {
    {1, 3, 2, false, false}, {0, 3, 2, true, false},
    {0, 3, 2, false, true}, {1, 3, 2, true, true},
    {-3, -1, 2, false, false}, {-3, 0, 2, false, true},
    {-3, 0, 2, true, false}, {-3, -1, 2, true, true},
    {-2, 3, 2, false, false}, {-2, 3, 2, true, true},
    {0, 0, 1, false, false}
  };
  const unsigned begin[] = {0, 4, 8, 10};
  const unsigned end[] = {4, 8, 10, 11};
  for (unsigned i = begin[family]; i != end[family]; ++i) {
    for (unsigned endpoints = 0; endpoints != 4; ++endpoints) {
      const Elapse_Interval initial
        = {-3, 4, 2, (endpoints & 1) != 0, (endpoints & 2) != 0};
      for (unsigned history = 0; history != 5; ++history) {
        if (!check_literal_elapse(initial, velocities[i], positive_time,
                                 history, geometry)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check positive nonnegative rates preserve literal endpoint
  inclusion.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool positive_nonnegative_rates_preserve_literal_endpoint_inclusion() {
  return check_elapse_sign_family(0, true);
}

/*!
  \brief Check positive nonpositive rates preserve literal endpoint
  inclusion.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool positive_nonpositive_rates_preserve_literal_endpoint_inclusion() {
  return check_elapse_sign_family(1, true);
}

/*!
  \brief Check positive mixed rates cover the complete scalar line.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool positive_mixed_rates_cover_the_complete_scalar_line() {
  return check_elapse_sign_family(2, true);
}

/*!
  \brief Check positive zero rates retain each open or closed endpoint.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool positive_zero_rates_retain_each_open_or_closed_endpoint() {
  return check_elapse_sign_family(3, true);
}

/*!
  \brief Check ordinary nonnegative rates retain the zero time endpoint.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool ordinary_nonnegative_rates_retain_the_zero_time_endpoint() {
  return check_elapse_sign_family(0, false);
}

/*!
  \brief Check ordinary nonpositive rates retain the zero time endpoint.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool ordinary_nonpositive_rates_retain_the_zero_time_endpoint() {
  return check_elapse_sign_family(1, false);
}

/*!
  \brief Check ordinary mixed rates cover the complete scalar line.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool ordinary_mixed_rates_cover_the_complete_scalar_line() {
  return check_elapse_sign_family(2, false);
}

/*!
  \brief Check ordinary zero rates retain each open or closed endpoint.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool ordinary_zero_rates_retain_each_open_or_closed_endpoint() {
  return check_elapse_sign_family(3, false);
}

/*!
  \brief Check elapse preserves unrestricted transverse coordinates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool elapse_preserves_unrestricted_transverse_coordinates() {
  for (unsigned family = 0; family != 4; ++family) {
    if (!check_elapse_sign_family(family, false, 1)
        || !check_elapse_sign_family(family, true, 1)) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check elapse preserves the literal affine trajectory invariant.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool elapse_preserves_the_literal_affine_trajectory_invariant() {
  for (unsigned family = 0; family != 4; ++family) {
    if (!check_elapse_sign_family(family, false, 2)
        || !check_elapse_sign_family(family, true, 2)) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001361
 */
bool zero_dimensional_elapse_matches_all_empty_universe_pairs() {
  for (bool initial_empty : {false, true}) {
    for (bool rates_empty : {false, true}) {
      const NNC_Polyhedron rates(0, rates_empty ? EMPTY : UNIVERSE);
      const NNC_Polyhedron expected(0, initial_empty || rates_empty
                                      ? EMPTY : UNIVERSE);
      for (bool positive_time : {false, true}) {
        NNC_Polyhedron state(0, initial_empty ? EMPTY : UNIVERSE);
        if (positive_time) {
          state.positive_time_elapse_assign(rates);
        }
        else {
          state.time_elapse_assign(rates);
        }
        if (state != expected || !state.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001361
*/
NNC_Polyhedron
elapse_empty_history(unsigned history) {
  const Variable A(0);
  if (history == 0) {
    return NNC_Polyhedron(1, EMPTY);
  }
  NNC_Polyhedron p(1);
  p.add_constraint(A >= 0);
  p.add_constraint(A <= 1);
  if (history == 2) {
    (void)p.minimized_generators();
  }
  p.add_constraint(A >= 2);
  return p;
}

/*!
 * @verifies PPL-SPEC-001361
 */
bool elapse_recognizes_genuine_pending_empty_states_and_rates() {
  const Variable A(0);
  NNC_Polyhedron nonempty(1);
  nonempty.add_constraint(A == 1);
  for (unsigned history = 0; history != 3; ++history) {
    for (bool empty_state : {false, true}) {
      for (bool positive_time : {false, true}) {
        NNC_Polyhedron state = empty_state
          ? elapse_empty_history(history) : nonempty;
        const NNC_Polyhedron rates = empty_state
          ? nonempty : elapse_empty_history(history);
        if (positive_time) {
          state.positive_time_elapse_assign(rates);
        }
        else {
          state.time_elapse_assign(rates);
        }
        if (!state.is_empty() || !state.OK()) {
          nout << "empty elapse mismatch: history=" << history
               << " empty-state=" << empty_state
               << " positive=" << positive_time << '\n';
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace


BEGIN_MAIN
  DO_TEST(positive_time_from_origin_with_open_halfplane);
  DO_TEST(positive_time_from_half_open_square_with_half_strip);
  DO_TEST(positive_time_from_square_with_closed_rate_polyhedron);
  DO_TEST(positive_time_from_square_with_nnc_rate_polyhedron);
  DO_TEST(positive_time_from_universe_with_point);
  DO_TEST(positive_time_from_point_with_universe);
  DO_TEST(positive_time_between_rational_points);

  DO_TEST(reject_positive_time_dimension_mismatch);
  DO_TEST(zero_dimensional_empty_rate_absorbs_positive_time);
  DO_TEST(empty_rate_absorbs_positive_time);
  DO_TEST(empty_initial_state_absorbs_positive_time);
  DO_TEST(latent_empty_initial_state_absorbs_positive_time);
  DO_TEST(latent_empty_rate_absorbs_positive_time);
  DO_TEST(latent_empty_positive_time_elapse);
  DO_TEST(zero_velocity_strict_segment);
  DO_TEST(zero_rate_controls_strict_endpoint);
  DO_TEST(line_velocity_affine_invariant);
  DO_TEST(closed_positive_time_elapse_boundaries);
  DO_TEST(positive_nonnegative_rates_preserve_literal_endpoint_inclusion);
  DO_TEST(positive_nonpositive_rates_preserve_literal_endpoint_inclusion);
  DO_TEST(positive_mixed_rates_cover_the_complete_scalar_line);
  DO_TEST(positive_zero_rates_retain_each_open_or_closed_endpoint);
  DO_TEST(ordinary_nonnegative_rates_retain_the_zero_time_endpoint);
  DO_TEST(ordinary_nonpositive_rates_retain_the_zero_time_endpoint);
  DO_TEST(ordinary_mixed_rates_cover_the_complete_scalar_line);
  DO_TEST(ordinary_zero_rates_retain_each_open_or_closed_endpoint);
  DO_TEST(elapse_preserves_unrestricted_transverse_coordinates);
  DO_TEST(elapse_preserves_the_literal_affine_trajectory_invariant);
  DO_TEST(zero_dimensional_elapse_matches_all_empty_universe_pairs);
  DO_TEST(elapse_recognizes_genuine_pending_empty_states_and_rates);
END_MAIN
