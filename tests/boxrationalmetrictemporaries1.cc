/* Test Box endpoint metrics with caller-owned exact rational temporaries.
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
#include <array>

namespace {

/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
using Metric_Number = Checked_Number<mpq_class, Extended_Number_Policy>;

/*!
  \brief Restore irrational precision after rational box distance controls.
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
class Precision_Guard {
public:
  /*!
    \brief Restore irrational precision after rational box distance controls.
    @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055
  */
  Precision_Guard() : saved(irrational_precision()) {
    set_irrational_precision(16);
  }

  /*!
    \brief Restore irrational precision after rational box distance controls.
    @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055
  */
  ~Precision_Guard() {
    set_irrational_precision(saved);
  }

private:
  unsigned saved;
};

// These overloads permit caller-supplied temporaries. Raw mpq_class
// temporaries have the same type as the Rational_Box endpoints, so the
// computation can borrow the endpoints while retaining separate workspaces.
/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
bool
metric(unsigned norm, Metric_Number& result, const Rational_Box& x,
       const Rational_Box& y, Rounding_Dir dir, mpq_class& running,
       mpq_class& first, mpq_class& second) {
  if (norm == 0) {
    return rectilinear_distance_assign(result, x, y, dir, running, first,
                                       second);
  }
  if (norm == 1) {
    return euclidean_distance_assign(result, x, y, dir, running, first,
                                     second);
  }
  return l_infinity_distance_assign(result, x, y, dir, running, first,
                                    second);
}

// Box metrics compare the vectors of numerical lower and upper endpoints.
// The expected norms below come from literal endpoint differences; they
// are not derived by another library distance computation.
/*!
  @verifies PPL-SPEC-001052
  @verifies PPL-SPEC-001053
  @verifies PPL-SPEC-001054
  @verifies PPL-SPEC-001055
*/
bool
finite_metrics(const Rational_Box& x, const Rational_Box& y,
               const mpq_class& l1, const mpq_class& l2,
               const mpq_class& linfinity) {
  const Precision_Guard precision;
  const Rational_Box saved_x(x), saved_y(y);
  const std::array<mpq_class, 3> expected = {{l1, l2, linfinity}};
  mpq_class running(17), first(-19), second(23);
  Metric_Number result(31, ROUND_NOT_NEEDED);
  for (bool reverse : {false, true}) {
    const Rational_Box& left = reverse ? y : x;
    const Rational_Box& right = reverse ? x : y;
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
      for (unsigned norm = 0; norm != 3; ++norm) {
        if (!metric(norm, result, left, right, dir, running, first, second) ||
            infinity_sign(result) != 0 || is_not_a_number(result) ||
            result.raw_value() != expected[norm]) {
          nout << "metric=" << norm << ", reverse=" << reverse
               << ", direction=" << dir << ", value=" << result << '\n';
          return false;
        }
      }
    }
  }
  return x.OK() && y.OK() && x == saved_x && y == saved_y;
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
integer_endpoints_form_a_three_four_five_triangle() {
  const Variable A(0);
  Rational_Box x(1), y(1);
  x.add_constraint(A >= 0);
  x.add_constraint(A <= 3);
  y.add_constraint(A >= 3);
  y.add_constraint(A <= 7);
  // Endpoint differences are 3 and 4.
  return finite_metrics(x, y, 7, 5, 4);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
exact_dyadic_metrics_keep_a_shared_rational_frame() {
  const Variable A(0), B(1);
  Rational_Box x(2), y(2);
  x.add_constraint(A >= -2);
  x.add_constraint(A <= -1);
  y.add_constraint(4 * A >= -5);
  y.add_constraint(A <= 0);
  for (Rational_Box* box : {&x, &y}) {
    box->add_constraint(2 * B >= 1);
    box->add_constraint(2 * B <= 3);
  }
  // Endpoint differences are 3/4, 1, 0, 0; the root is exactly 5/4.
  return finite_metrics(x, y, mpq_class(7, 4), mpq_class(5, 4), 1);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
multiple_coordinates_form_a_three_four_twelve_thirteen_norm() {
  const Variable A(0), B(1);
  Rational_Box x(2), y(2);
  x.add_constraint(A >= 0);
  x.add_constraint(A <= 3);
  x.add_constraint(B >= 0);
  x.add_constraint(B <= 12);
  y.add_constraint(A >= 3);
  y.add_constraint(A <= 7);
  y.add_constraint(B == 12);
  // Differences 3, 4, 12, 0 have square sum 169.
  return finite_metrics(x, y, 19, 13, 12);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
negative_endpoints_keep_symmetric_metrics_and_owned_sources() {
  const Variable A(0);
  Rational_Box x(1), y(1);
  x.add_constraint(A >= -7);
  x.add_constraint(A <= -3);
  y.add_constraint(A >= -3);
  y.add_constraint(A <= 0);
  const Rational_Box saved_x(x), saved_y(y);
  if (!finite_metrics(x, y, 7, 5, 4)) {
    return false;
  }
  x.add_constraint(A <= -4);
  return saved_x != x && saved_y == y &&
         finite_metrics(saved_x, saved_y, 7, 5, 4);
}

/*! @verifies PPL-SPEC-001052
    @verifies PPL-SPEC-001053
    @verifies PPL-SPEC-001054
    @verifies PPL-SPEC-001055 */
bool
matching_unbounded_faces_leave_only_the_finite_endpoint_difference() {
  const Variable A(0);
  Rational_Box x(2), y(2);
  x.add_constraint(A <= 1);
  y.add_constraint(A <= 6);
  // Both lower faces and the other coordinate are identically unbounded.
  return finite_metrics(x, y, 5, 5, 5);
}

/*! @verifies PPL-SPEC-001055 */
bool
reused_rational_workspaces_handle_infinity_empty_and_rejected_dimensions() {
  const Variable A(0);
  Rational_Box bounded(1), unbounded(1), empty(1, EMPTY), zero(0);
  bounded.add_constraint(A >= 0);
  bounded.add_constraint(A <= 1);
  const Rational_Box saved_bounded(bounded), saved_unbounded(unbounded);
  mpq_class running(17), first(-19), second(23);
  Metric_Number result(31, ROUND_NOT_NEEDED);
  for (unsigned norm = 0; norm != 3; ++norm) {
    for (Rounding_Dir dir : {ROUND_DOWN, ROUND_UP}) {
      if (!metric(norm, result, bounded, unbounded, dir, running, first,
                  second) ||
          !is_plus_infinity(result) ||
          !metric(norm, result, empty, bounded, dir, running, first,
                  second) ||
          !is_plus_infinity(result) ||
          !metric(norm, result, empty, empty, dir, running, first, second) ||
          infinity_sign(result) != 0 || is_not_a_number(result) ||
          result.raw_value() != 0 ||
          !metric(norm, result, zero, zero, dir, running, first, second) ||
          infinity_sign(result) != 0 || is_not_a_number(result) ||
          result.raw_value() != 0) {
        return false;
      }
      if (metric(norm, result, zero, bounded, dir, running, first, second)) {
        return false;
      }
      // A later valid call must replace the result using the same
      // separate workspaces.
      if (!metric(norm, result, bounded, bounded, dir, running, first,
                  second) ||
          infinity_sign(result) != 0 || is_not_a_number(result) ||
          result.raw_value() != 0) {
        return false;
      }
    }
  }
  return bounded.OK() && unbounded.OK() && empty.OK() && zero.OK() &&
         bounded == saved_bounded && unbounded == saved_unbounded;
}

} // namespace

BEGIN_MAIN
DO_TEST(integer_endpoints_form_a_three_four_five_triangle);
DO_TEST(exact_dyadic_metrics_keep_a_shared_rational_frame);
DO_TEST(multiple_coordinates_form_a_three_four_twelve_thirteen_norm);
DO_TEST(negative_endpoints_keep_symmetric_metrics_and_owned_sources);
DO_TEST(matching_unbounded_faces_leave_only_the_finite_endpoint_difference);
DO_TEST(
  reused_rational_workspaces_handle_infinity_empty_and_rejected_dimensions);
END_MAIN
