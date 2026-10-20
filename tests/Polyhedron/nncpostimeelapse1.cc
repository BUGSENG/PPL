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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"

namespace {

// Positive time elapse between: the origin and an open half-plane.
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
bool
latent_empty_initial_state_absorbs_positive_time() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(x >= 255);
  ph1.add_constraint(x <= 257);
  ph1.add_constraint(y >= 255);
  ph1.add_constraint(y <= 257);

  Variables_Set vars(x, y);

  // Defines constraints of an empty polyhedron.
  Constraint_System cs;
  cs.insert(x > y);
  cs.insert(x < y);

  // Adding pending constraints.
  ph1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs, 16, false);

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
bool
latent_empty_rate_absorbs_positive_time() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(y > 1);

  NNC_Polyhedron ph2(2);
  ph2.add_constraint(x >= 255);
  ph2.add_constraint(x <= 257);
  ph2.add_constraint(y >= 255);
  ph2.add_constraint(y <= 257);

  Variables_Set vars(x, y);

  // Defines constraints of an EMPTY Polyhedron
  Constraint_System cs;
  cs.insert(x > y);
  cs.insert(x < y);

  // Adding pending constraints
  ph2.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs, 16, true);

  ph1.positive_time_elapse_assign(ph2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);
  return ok;
}


// Neither an inconsistent initial state nor inconsistent rates has a flow.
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
END_MAIN
