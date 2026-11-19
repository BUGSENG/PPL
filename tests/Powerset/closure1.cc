/* Test Pointset_Powerset<PH>::topological_closure_assign().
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

// Powerset of C polyhedra: topological_closure_assign().

/*!
 * @verifies PPL-SPEC-001424
 */
bool
closure_relaxes_strict_powerset_halfspace() {
  Variable x(0);
  Pointset_Powerset<NNC_Polyhedron> ps(1);
  Constraint_System cs;
  cs.clear();
  cs.insert(x > 5);
  cs.insert(x > 8);
  ps.add_constraints(cs);

  ps.topological_closure_assign();

  bool ok = ps.OK();

  Pointset_Powerset<NNC_Polyhedron> known_ps(1);
  cs.clear();
  cs.insert(x >= 5);
  cs.insert(x >= 8);
  known_ps.add_constraints(cs);

  ok = ok && ps.contains(known_ps);

  return ok;
}


/*!
  @verifies PPL-SPEC-001401
  @verifies PPL-SPEC-001424
*/
template <typename Shape>
bool
closures_merge_boundary_disjuncts() {
  const Variable x(0);
  for (bool reduced : {false, true}) {
    Shape interval(1, UNIVERSE), endpoint(1, UNIVERSE);
    interval.add_constraint(x > 0);
    interval.add_constraint(x < 1);
    endpoint.add_constraint(x == 0);
    Pointset_Powerset<Shape> value(1, EMPTY);
    value.add_disjunct(interval);
    value.add_disjunct(endpoint);
    if (reduced) {
      value.omega_reduce();
    }
    const Pointset_Powerset<Shape> source(value);
    value.topological_closure_assign();
    value.omega_reduce();
    if (value.size() != 1 || !value.OK() || source.is_topologically_closed()) {
      return false;
    }
    Shape expected(1, UNIVERSE);
    expected.add_constraint(x >= 0);
    expected.add_constraint(x <= 1);
    const Shape& actual = value.begin()->pointset();
    if (!actual.contains(expected) || !expected.contains(actual)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001424 */
bool
closure_reestablishes_reduction_after_boundary_merging() {
  return closures_merge_boundary_disjuncts<NNC_Polyhedron>()
    && closures_merge_boundary_disjuncts<Rational_Box>();
}

/*!
  @verifies PPL-SPEC-001424
*/
template <typename Shape>
bool
closed_powerset_retains_values() {
  const Variable x(0);
  Shape first(1, UNIVERSE), second(1, UNIVERSE);
  first.add_constraint(x == 0);
  second.add_constraint(x == 2);
  Pointset_Powerset<Shape> value(1, EMPTY);
  value.add_disjunct(first);
  value.add_disjunct(second);
  value.omega_reduce();
  const Pointset_Powerset<Shape> source(value);
  value.topological_closure_assign();
  return value.size() == 2 && value.OK()
    && value.geometrically_equals(source);
}

/* @verifies PPL-SPEC-001424 */
struct Closed_Interval_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_open = false;
};
/*!
  @verifies PPL-SPEC-001424
*/
using Closed_Interval = Interval<mpq_class,
  Interval_Info_Bitset<unsigned, Closed_Interval_Policy>>;

/*! @verifies PPL-SPEC-001424 */
bool
closure_preserves_closed_domain_values_and_shared_sources() {
  bool passed = closed_powerset_retains_values<C_Polyhedron>()
    && closed_powerset_retains_values<Grid>()
    && closed_powerset_retains_values<BD_Shape<mpq_class>>()
    && closed_powerset_retains_values<Octagonal_Shape<mpq_class>>()
    && closed_powerset_retains_values<Box<Closed_Interval>>();
#if PPL_SUPPORTED_DOUBLE
  passed = closed_powerset_retains_values<BD_Shape<double>>()
    && closed_powerset_retains_values<Octagonal_Shape<double>>() && passed;
#endif
  return passed;
}

/*! @verifies PPL-SPEC-001424 */
bool
closure_handles_empty_and_zero_dimensional_collections() {
  Pointset_Powerset<NNC_Polyhedron> empty(1, EMPTY);
  empty.topological_closure_assign();
  empty.omega_reduce();
  Pointset_Powerset<NNC_Polyhedron> zero(0, UNIVERSE);
  zero.topological_closure_assign();
  zero.omega_reduce();
  return empty.is_empty() && empty.space_dimension() == 1 && empty.OK()
    && zero.is_universe() && zero.space_dimension() == 0 && zero.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(closure_relaxes_strict_powerset_halfspace);
  DO_TEST(closure_reestablishes_reduction_after_boundary_merging);
  DO_TEST(closure_preserves_closed_domain_values_and_shared_sources);
  DO_TEST(closure_handles_empty_and_zero_dimensional_collections);
END_MAIN
