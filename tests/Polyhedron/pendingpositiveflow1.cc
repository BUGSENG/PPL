/* Test positive time elapse after pending-generator histories.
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

/* @verifies PPL-SPEC-001361 */
void
pending_segment(NNC_Polyhedron& value, Representation representation,
                int lower, int upper) {
  const Variable A(0);
  value.add_generator(point(lower * A, 1, representation));
  (void)value.minimized_constraints();
  value.add_generator(point(upper * A, 1, representation));
}

/*!
  \brief Check zero rate preserves the closed pending segment.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool
zero_rate_preserves_the_closed_pending_segment() {
  const Variable A(0);
  for (Representation representation : {DENSE, SPARSE}) {
    NNC_Polyhedron value(1, EMPTY);
    pending_segment(value, representation, 0, 1);
    NNC_Polyhedron rates(1, EMPTY);
    rates.add_generator(point(0 * A, 1, representation));
    NNC_Polyhedron expected(1);
    expected.add_constraint(A >= 0);
    expected.add_constraint(A <= 1);
    NNC_Polyhedron expected_rates(1);
    expected_rates.add_constraint(A == 0);
    if (!value.OK() || !rates.OK()) {
      return false;
    }
    // p+t*0=p for every t>0, including both original endpoints.
    value.positive_time_elapse_assign(rates);
    if (!value.OK() || !rates.OK() || value != expected ||
        rates != expected_rates) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check positive rate produces an open lower ray.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool
positive_rate_produces_an_open_lower_ray() {
  const Variable A(0);
  for (Representation representation : {DENSE, SPARSE}) {
    NNC_Polyhedron value(1, EMPTY);
    pending_segment(value, representation, 0, 1);
    NNC_Polyhedron rates(1, EMPTY);
    rates.add_generator(point(2 * A, 1, representation));
    NNC_Polyhedron expected(1);
    expected.add_constraint(A > 0);
    NNC_Polyhedron expected_rates(1);
    expected_rates.add_constraint(A == 2);
    // [0,1]+t*2 over t>0 is exactly (0,+infinity).
    value.positive_time_elapse_assign(rates);
    if (!value.OK() || !rates.OK() || value != expected ||
        rates != expected_rates) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check negative rate produces an open upper ray.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool
negative_rate_produces_an_open_upper_ray() {
  const Variable A(0);
  for (Representation representation : {DENSE, SPARSE}) {
    NNC_Polyhedron value(1, EMPTY);
    pending_segment(value, representation, 0, 1);
    NNC_Polyhedron rates(1, EMPTY);
    rates.add_generator(point(-3 * A, 1, representation));
    NNC_Polyhedron expected(1);
    expected.add_constraint(A < 1);
    NNC_Polyhedron expected_rates(1);
    expected_rates.add_constraint(A == -3);
    // [0,1]-3*t over t>0 is exactly (-infinity,1).
    value.positive_time_elapse_assign(rates);
    if (!value.OK() || !rates.OK() || value != expected ||
        rates != expected_rates) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check pending rates of both signs produce the whole line.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001361
*/
bool
pending_rates_of_both_signs_produce_the_whole_line() {
  const Variable A(0);
  for (Representation representation : {DENSE, SPARSE}) {
    NNC_Polyhedron value(1, EMPTY);
    pending_segment(value, representation, 0, 1);
    NNC_Polyhedron rates(1, EMPTY);
    pending_segment(rates, representation, -1, 1);
    NNC_Polyhedron expected_rates(1);
    expected_rates.add_constraint(A >= -1);
    expected_rates.add_constraint(A <= 1);
    const NNC_Polyhedron expected(1);
    // A positive or negative rate reaches either side; zero retains P.
    value.positive_time_elapse_assign(rates);
    if (!value.OK() || !rates.OK() || value != expected ||
        rates != expected_rates) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(zero_rate_preserves_the_closed_pending_segment);
DO_TEST(positive_rate_produces_an_open_lower_ray);
DO_TEST(negative_rate_produces_an_open_upper_ray);
DO_TEST(pending_rates_of_both_signs_produce_the_whole_line);
END_MAIN
