/* Test threshold-aware CC76 certificates and powerset stabilization.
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
#include <vector>
#include <algorithm>

namespace {

/*! @verifies PPL-SPEC-001647 */
bool
cc76_defaults_snapshots_and_order() {
  const Variable A(0);
  const Rational_Box scalar(0);
  const CC76_Certificate zero, scalar_certificate(scalar);
  Rational_Box bounded(1);
  bounded.add_constraint(A >= 0);
  bounded.add_constraint(A <= 1);
  const CC76_Certificate saved(bounded), copied(saved);
  Rational_Box universe(1);
  const CC76_Certificate top(universe);
  std::vector<CC76_Certificate> values = {top, saved, copied};
  std::sort(values.begin(), values.end(), CC76_Certificate::Compare());
  CC76_Certificate assigned;
  assigned = saved;
  if (zero.compare(scalar_certificate) != 0
      || saved.compare(copied) != 0 || assigned.compare(saved) != 0
      || saved.compare(top) != 1 || top.compare(saved) != -1
      || values.front().compare(saved) != 0
      || values.back().compare(top) != 0) {
    return false;
  }
  bounded.upper_bound_assign(universe);
  return bounded == universe && saved.compare(bounded) == 1
    && saved.compare(copied) == 0;
}

/*! @verifies PPL-SPEC-001647 */
bool
cc76_threshold_hits_certify_progress_that_facet_counts_miss() {
  const Variable A(0);
  Rational_Box old(1);
  old.add_constraint(A == 0);
  for (int limit = 1; limit <= 3; ++limit) {
    Rational_Box next(1);
    next.add_constraint(A >= 0);
    next.add_constraint(A <= limit);
    const CC76_Certificate before(old);
    next.CC76_widening_assign(old);
    Rational_Box expected(1);
    expected.add_constraint(A >= 0);
    if (limit <= 2) {
      expected.add_constraint(A <= limit);
    }
    if (next != expected || before.compare(next) != 1) {
      return false;
    }
    if (limit == 2 && H79_Certificate(old).compare(next) != 0) {
      return false;
    }
    old = next;
  }
  // Exercise loss of the lower bound through the negative stopping points.
  old = Rational_Box(1);
  old.add_constraint(A == 0);
  for (int limit = 1; limit <= 3; ++limit) {
    Rational_Box next(1);
    next.add_constraint(A >= -limit);
    next.add_constraint(A <= 0);
    const CC76_Certificate before(old);
    next.CC76_widening_assign(old);
    Rational_Box expected(1);
    expected.add_constraint(A <= 0);
    if (limit <= 2) {
      expected.add_constraint(A >= -limit);
    }
    if (next != expected || before.compare(next) != 1) {
      return false;
    }
    old = next;
  }
  return true;
}

/*! @verifies PPL-SPEC-001647 */
bool
cc76_open_endpoint_changes_and_noncertified_inclusions() {
  typedef Box<rt_r_oc> Open_Box;
  const Variable A(0);
  Open_Box small(1);
  small.add_constraint(A >= 0);
  small.add_constraint(4*A <= 1);
  Open_Box larger(1);
  larger.add_constraint(A >= 0);
  larger.add_constraint(2*A < 1);
  const CC76_Certificate saved(small);
  // Inclusion alone need not decrease the level: this also opens the upper
  // endpoint inside the same threshold cell. Widening must cross the cell.
  if (!larger.strictly_contains(small) || saved.compare(larger) != -1) {
    return false;
  }
  larger.CC76_widening_assign(small);
  Open_Box open_unit(1);
  open_unit.add_constraint(A >= 0);
  open_unit.add_constraint(A < 1);
  if (larger != open_unit || saved.compare(larger) != 1) {
    return false;
  }
  const CC76_Certificate open_certificate(open_unit);
  Open_Box closed_unit(1);
  closed_unit.add_constraint(A >= 0);
  closed_unit.add_constraint(A <= 1);
  closed_unit.CC76_widening_assign(open_unit);
  return closed_unit.strictly_contains(open_unit)
    && open_certificate.compare(closed_unit) == 1;
}

/*!
  @verifies PPL-SPEC-001647
*/
template <typename Interval>
bool
nested_endpoint_cases() {
  typedef Box<Interval> Open_Box;
  const Variable A(0);
  const int numerators[] = {-6, -4, -2, -1, 0, 1, 2, 4, 6};
  for (bool lower : {false, true}) {
    for (int old_value : numerators) {
      for (int new_value : numerators) {
        if (lower ? new_value > old_value : new_value < old_value) {
          continue;
        }
        for (bool old_open : {false, true}) {
          for (bool new_open : {false, true}) {
            Open_Box old(1), next(1);
            if (lower) {
              old.add_constraint(A <= 4);
              next.add_constraint(A <= 4);
              old.add_constraint(old_open ? 2*A > old_value : 2*A >= old_value);
              next.add_constraint(new_open ? 2*A > new_value : 2*A >= new_value);
            }
            else {
              old.add_constraint(A >= -4);
              next.add_constraint(A >= -4);
              old.add_constraint(old_open ? 2*A < old_value : 2*A <= old_value);
              next.add_constraint(new_open ? 2*A < new_value : 2*A <= new_value);
            }
            if (!next.contains(old)) {
              continue;
            }
            const CC76_Certificate before(old);
            const Open_Box input(next);
            next.CC76_widening_assign(old);
            if (!next.contains(input) || !next.contains(old)
                || before.compare(next) != (next == old ? 0 : 1)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001647 */
bool
cc76_every_nested_endpoint_case_has_a_strict_widened_rank_drop() {
  return nested_endpoint_cases<rt_r_oc>()
#if PPL_SUPPORTED_FLOAT
    && nested_endpoint_cases<fl_r_oc>()
#endif
#if PPL_SUPPORTED_DOUBLE
    && nested_endpoint_cases<db_r_oc>()
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    && nested_endpoint_cases<ld_r_oc>()
#endif
    ;
}

/*! @verifies PPL-SPEC-001647 */
bool
cc76_finite_carrier_limits_certify_progress() {
  typedef Interval_Info_Null<Floating_Real_Closed_Interval_Info_Policy> Info;
  typedef Box<Interval<int8_t, Info> > Finite_Box;
  const Variable A(0);
  for (bool lower : {false, true}) {
    Finite_Box old(1), next(1), expected(1);
    if (lower) {
      old.add_constraint(A >= -2);
      next.add_constraint(A >= -3);
      old.add_constraint(A <= 0);
      next.add_constraint(A <= 0);
      expected.add_constraint(A <= 0);
    }
    else {
      old.add_constraint(A <= 2);
      next.add_constraint(A <= 3);
      old.add_constraint(A >= 0);
      next.add_constraint(A >= 0);
      expected.add_constraint(A >= 0);
    }
    const CC76_Certificate before(old);
    next.CC76_widening_assign(old);
    if (next != expected || before.compare(next) != 1) {
      return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001428
 * @verifies PPL-SPEC-001647
 */
bool
cc76_powerset_stabilizes_while_the_ordinary_join_keeps_growing() {
  const Variable A(0), B(1);
  typedef Pointset_Powerset<Rational_Box> Powerset;
  typedef void (Rational_Box::*Widening)(const Rational_Box&, unsigned*);
  const Widening widening = &Rational_Box::CC76_widening_assign;
  Rational_Box ray(2);
  ray.add_constraint(A >= 0);
  ray.add_constraint(B == 0);
  Rational_Box point(2);
  point.add_constraint(A == 0);
  point.add_constraint(B == 1);
  Powerset current(2, EMPTY);
  current.add_disjunct(ray);
  current.add_disjunct(point);
  Powerset joined(current);
  for (int limit = 1; limit <= 8; ++limit) {
    Rational_Box strip(2);
    strip.add_constraint(A >= 0);
    strip.add_constraint(A <= limit);
    strip.add_constraint(B == 1);
    Powerset next(current);
    next.add_disjunct(strip);
    next.omega_reduce();
    current.omega_reduce();
    next.BHZ03_widening_assign<CC76_Certificate>(current,
                                                 widen_fun_ref(widening));
    if (!next.geometrically_covers(current)) {
      return false;
    }
    Powerset next_join(joined);
    next_join.add_disjunct(strip);
    if (joined.geometrically_covers(next_join)) {
      return false;
    }
    joined = next_join;
    if (current.geometrically_covers(next)) {
      Rational_Box upper_ray(ray);
      upper_ray.unconstrain(B);
      upper_ray.add_constraint(B == 1);
      Powerset all_inputs(2, EMPTY);
      all_inputs.add_disjunct(ray);
      all_inputs.add_disjunct(upper_ray);
      return next.geometrically_covers(all_inputs);
    }
    current = next;
  }
  return false;
}

/*! @verifies PPL-SPEC-001647 */
bool
cc76_empty_boxes_are_rejected() {
  for (dimension_type dimension : {0u, 1u}) {
    try {
      (void) CC76_Certificate(Rational_Box(dimension, EMPTY));
      return false;
    }
    catch (const std::invalid_argument&) {
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(cc76_defaults_snapshots_and_order);
  DO_TEST(cc76_threshold_hits_certify_progress_that_facet_counts_miss);
  DO_TEST(cc76_open_endpoint_changes_and_noncertified_inclusions);
  DO_TEST(cc76_every_nested_endpoint_case_has_a_strict_widened_rank_drop);
  DO_TEST(cc76_finite_carrier_limits_certify_progress);
  DO_TEST(cc76_powerset_stabilizes_while_the_ordinary_join_keeps_growing);
  DO_TEST(cc76_empty_boxes_are_rejected);
END_MAIN
