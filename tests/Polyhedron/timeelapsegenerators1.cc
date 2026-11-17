/* Test generator-based polyhedral time elapse.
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
#include <sstream>
#include <string>

namespace {

/*!
  @verifies PPL-SPEC-001360
*/
std::string dump_rates(const Generator_System &rates) {
  std::ostringstream out;
  rates.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001360
*/
template <typename P>
bool same_time_elapse(const P &initial, const Generator_System &rates) {
  P actual(initial);
  P expected(initial);
  P rate_polyhedron(rates);
  expected.time_elapse_assign(rate_polyhedron);
  const std::string before = dump_rates(rates);
  actual.time_elapse_assign(rates);
  return actual == expected && actual.OK() && before == dump_rates(rates);
}

/*! @verifies PPL-SPEC-001360 */
bool generator_rates_have_literal_rate_cones() {
  Variable x(0), y(1);
  C_Polyhedron initial(2, EMPTY);
  initial.add_generator(point(0 * y));
  Generator_System rates;
  rates.insert(point(x + y));
  rates.insert(point(0 * y));
  rates.insert(ray(x));
  if (!same_time_elapse(initial, rates))
    return false;
  C_Polyhedron actual(initial);
  actual.time_elapse_assign(rates);
  C_Polyhedron expected(2);
  expected.add_constraint(x >= y);
  expected.add_constraint(y >= 0);
  if (actual != expected)
    return false;
  rates.insert(line(y));
  actual = initial;
  actual.time_elapse_assign(rates);
  C_Polyhedron halfspace(2);
  halfspace.add_constraint(x >= 0);
  return actual == halfspace && same_time_elapse(initial, rates);
}

/*! @verifies PPL-SPEC-001360 */
bool generator_rates_preserve_nnc_and_unpaired_points() {
  Variable x(0), y(1);
  Generator_System rates;
  rates.insert(point(x + y, 2));
  rates.insert(closure_point(0 * y));
  rates.insert(closure_point(x));
  rates.insert(closure_point(y));
  NNC_Polyhedron initial(2, EMPTY);
  initial.add_generator(point(0 * y));
  NNC_Polyhedron actual(initial);
  actual.time_elapse_assign(rates);
  NNC_Polyhedron expected(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(y >= 0);
  return actual == expected && same_time_elapse(initial, rates);
}

/*! @verifies PPL-SPEC-001360 */
bool generator_rates_handle_empty_zero_and_cache_states() {
  Variable x(0), y(1);
  Generator_System rates(point(x + y));
  Generator_System empty;
  empty.set_space_dimension(2);
  Generator_System zero(point(0 * y));
  C_Polyhedron initial(2);
  initial.add_constraint(x >= 0);
  initial.add_constraint(x <= 1);
  initial.add_constraint(y == 0);
  if (!same_time_elapse(initial, empty) || !same_time_elapse(initial, zero) ||
      !same_time_elapse(C_Polyhedron(2, EMPTY), rates))
    return false;
  C_Polyhedron pending(initial);
  (void)pending.generators();
  pending.add_constraint(x <= 0);
  if (!same_time_elapse(pending, rates))
    return false;
  pending.add_constraint(x >= 1);
  if (!same_time_elapse(pending, rates))
    return false;
  Constraint_System cs;
  cs.insert(x >= 1);
  cs.insert(x <= 0);
  cs.set_space_dimension(2);
  if (!same_time_elapse(C_Polyhedron(cs), rates))
    return false;
  cs.clear();
  cs.insert(x >= 0);
  cs.set_space_dimension(2);
  if (!same_time_elapse(C_Polyhedron(cs), rates))
    return false;
  C_Polyhedron generated(2, EMPTY);
  generated.add_generator(point(0 * y));
  generated.add_generator(point(x));
  if (!same_time_elapse(generated, rates))
    return false;
  NNC_Polyhedron nnc(generated);
  nnc.add_generator(point(y));
  if (!same_time_elapse(nnc, rates))
    return false;
  for (bool nonempty : {false, true}) {
    Generator_System r;
    if (nonempty)
      r.insert(point());
    if (!same_time_elapse(C_Polyhedron(0), r) ||
        !same_time_elapse(NNC_Polyhedron(0), r))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001360 */
bool generator_rates_accept_borrowed_receiver_generators() {
  Variable x(0), y(1);
  Generator_System gs;
  gs.insert(point(x));
  gs.insert(point(y));
  C_Polyhedron actual(gs), expected(actual);
  expected.time_elapse_assign(expected);
  actual.time_elapse_assign(actual.generators());
  if (actual != expected)
    return false;
  actual = C_Polyhedron(gs);
  actual.add_generator(point(x + y));
  expected = actual;
  expected.time_elapse_assign(expected);
  actual.time_elapse_assign(actual.generators());
  if (actual != expected)
    return false;
  gs.insert(closure_point(0 * y));
  NNC_Polyhedron nactual(gs), nexpected(nactual);
  nexpected.time_elapse_assign(nexpected);
  nactual.time_elapse_assign(nactual.generators());
  return nactual == nexpected && nactual.OK();
}

/*! @verifies PPL-SPEC-001360 */
bool generator_rates_validate_before_receiver_updates() {
  Variable x(0), y(1);
  Generator_System wrong_dimension(point(x));
  Generator_System missing_point(ray(x));
  missing_point.set_space_dimension(2);
  Generator_System closure;
  closure.insert(point(x + y));
  closure.insert(closure_point(0 * y));
  for (bool empty : {false, true}) {
    C_Polyhedron initial(2, empty ? EMPTY : UNIVERSE);
    for (const auto &rates : {wrong_dimension, missing_point, closure}) {
      C_Polyhedron actual(initial);
      bool rejected = false;
      try {
        actual.time_elapse_assign(rates);
      } catch (const std::invalid_argument &) {
        rejected = true;
      }
      if (!rejected || actual != initial)
        return false;
    }
  }
  Generator_System zero_dim_closure;
  zero_dim_closure.insert(point());
  zero_dim_closure.insert(closure_point());
  C_Polyhedron zero;
  try {
    zero.time_elapse_assign(zero_dim_closure);
  } catch (const std::invalid_argument &) {
    return zero == C_Polyhedron(0);
  }
  return false;
}

/*! @verifies PPL-SPEC-001360 */
bool powerset_time_elapse_selects_polyhedron_operands() {
  Variable x(0);
  C_Polyhedron initial(1, EMPTY);
  initial.add_generator(point());
  C_Polyhedron rates(1, EMPTY);
  rates.add_generator(point(x));
  C_Polyhedron expected(1);
  expected.add_constraint(x >= 0);
  Pointset_Powerset<C_Polyhedron> p(initial);
  p.time_elapse_assign(Pointset_Powerset<C_Polyhedron>(rates));
  if (!p.geometrically_equals(Pointset_Powerset<C_Polyhedron>(expected)))
    return false;
  Pointset_Powerset<NNC_Polyhedron> n{NNC_Polyhedron(initial)};
  n.time_elapse_assign(
      Pointset_Powerset<NNC_Polyhedron>{NNC_Polyhedron(rates)});
  if (!n.geometrically_equals(
          Pointset_Powerset<NNC_Polyhedron>{NNC_Polyhedron(expected)}))
    return false;
  using Inner = Pointset_Powerset<C_Polyhedron>;
  Pointset_Powerset<Inner> nested{Inner(initial)};
  nested.time_elapse_assign(Pointset_Powerset<Inner>{Inner(rates)});
  return nested.size() == 1 &&
         nested.begin()->pointset().geometrically_equals(Inner(expected));
}

} // namespace

BEGIN_MAIN
DO_TEST(generator_rates_have_literal_rate_cones);
DO_TEST(generator_rates_preserve_nnc_and_unpaired_points);
DO_TEST(generator_rates_handle_empty_zero_and_cache_states);
DO_TEST(generator_rates_accept_borrowed_receiver_generators);
DO_TEST(generator_rates_validate_before_receiver_updates);
DO_TEST(powerset_time_elapse_selects_polyhedron_operands);
END_MAIN
