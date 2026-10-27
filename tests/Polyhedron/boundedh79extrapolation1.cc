/* Test Polyhedron::bounded_H79_extrapolation_assign().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

/*!
 * @verifies PPL-SPEC-001368
 */
bool
bounded_h79_extrapolation_retains_selected_bounds() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(x-3 >= 0);
  ph1.add_constraint(x-3 <= 1);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(y <= 1);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2);
  ph2.add_constraint(2*x-5 >= 0);
  ph2.add_constraint(x-3 <= 1);
  ph2.add_constraint(2*y+3 >= 0);
  ph2.add_constraint(2*y-5 <= 0);

  print_constraints(ph2, "*** ph2 ***");

  Constraint_System cs;
  cs.insert(x >= y);

  print_constraints(cs, "*** cs ***");

  ph2.bounded_H79_extrapolation_assign(ph1, cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(x >= 2);
  known_result.add_constraint(x <= 4);
  known_result.add_constraint(y >= -2);
  known_result.add_constraint(x >= y);

  bool ok = (ph2 == known_result);

  print_constraints(ph2,
                    "*** after ph2.bounded_H79_extrapolation_assign(ph1, cs) "
                    "***");

  return ok;
}

} // namespace


namespace {

std::string
contracts_boundedh79extrapolation1_limit_text(const Constraint_System& limits) {
  std::ostringstream text;
  limits.ascii_dump(text);
  return text.str();
}

template <typename PH>
PH
contracts_boundedh79extrapolation1_interval(int lower_n, int upper_n, int denominator = 1) {
  const Variable A(0);
  PH result(1);
  result.add_constraint(denominator*A >= lower_n);
  result.add_constraint(denominator*A <= upper_n);
  return result;
}

template <typename PH, typename OLD>
/*!
 * @verifies PPL-SPEC-001368
 */
bool
contracts_boundedh79extrapolation1_rejected_without_set_changes(PH& current, const OLD& old,
                                const Constraint_System& limits) {
  const PH before(current);
  const OLD old_before(old);
  const std::string text = contracts_boundedh79extrapolation1_limit_text(limits);
  unsigned tokens = 5;
  bool caught = false;
  try { current.bounded_H79_extrapolation_assign(old,limits,&tokens); }
  catch (const std::invalid_argument&) { caught = true; }
  return caught && current == before && old == old_before && tokens == 5
    && contracts_boundedh79extrapolation1_limit_text(limits) == text && current.OK() && old.OK();
}

/*!
 * @verifies PPL-SPEC-001368
 */
bool
contracts_boundedh79extrapolation1_empty_limits_use_the_literal_interval_widening_and_token_history() {
  const Variable A(0);
  const Constraint_System limits;
  for (unsigned initial : {0U,1U,2U}) {
    C_Polyhedron current = contracts_boundedh79extrapolation1_interval<C_Polyhedron>(0,2);
    const C_Polyhedron old = contracts_boundedh79extrapolation1_interval<C_Polyhedron>(0,1);
    unsigned tokens = initial;
    for (unsigned step = 0; step != initial+1; ++step) {
      const unsigned before = tokens;
      current.bounded_H79_extrapolation_assign(old,limits,&tokens);
      C_Polyhedron expected(1);
      expected.add_constraint(A >= 0);
      if (true || before != 0)
        expected.add_constraint(A <= 2);
      if (current != expected || old != contracts_boundedh79extrapolation1_interval<C_Polyhedron>(0,1)
          || tokens != (before != 0 ? before-1 : 0) || !current.OK())
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001368
 */
bool
contracts_boundedh79extrapolation1_topology_and_strict_limit_contracts_preserve_rejected_inputs() {
  const Variable A(0);
  Constraint_System limits;
  limits.insert(A <= 4);
#ifndef DERIVED_TEST
  // Both directions have compatible literal sets, but different topologies.
  C_Polyhedron closed = contracts_boundedh79extrapolation1_interval<C_Polyhedron>(0,2);
  const NNC_Polyhedron open_old = contracts_boundedh79extrapolation1_interval<NNC_Polyhedron>(0,1);
  if (!contracts_boundedh79extrapolation1_rejected_without_set_changes(closed,open_old,limits))
    return false;
  NNC_Polyhedron open = contracts_boundedh79extrapolation1_interval<NNC_Polyhedron>(0,2);
  const C_Polyhedron closed_old = contracts_boundedh79extrapolation1_interval<C_Polyhedron>(0,1);
  if (!contracts_boundedh79extrapolation1_rejected_without_set_changes(open,closed_old,limits))
    return false;
  Constraint_System strict_limits;
  strict_limits.insert(A < 4);
  if (!contracts_boundedh79extrapolation1_rejected_without_set_changes(closed,closed_old,strict_limits))
    return false;
  // A valid operation after each rejected topology/limit request remains safe.
  closed.bounded_H79_extrapolation_assign(closed_old,limits);
  C_Polyhedron expected(1);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= (true ? 2 : 4));
  if (closed != expected)
    return false;
#endif // !defined(DERIVED_TEST)
  // NNC accepts strict limits. A stable closed interval is still unchanged.
  NNC_Polyhedron current = contracts_boundedh79extrapolation1_interval<NNC_Polyhedron>(0,2);
  const NNC_Polyhedron old(current);
  Constraint_System accepted;
  accepted.insert(A < 4);
  accepted.insert(A > -2);
  unsigned tokens = 3;
  const std::string before = contracts_boundedh79extrapolation1_limit_text(accepted);
  current.bounded_H79_extrapolation_assign(old,accepted,&tokens);
  return current == contracts_boundedh79extrapolation1_interval<NNC_Polyhedron>(0,2) && current == old
    && tokens == 3 && contracts_boundedh79extrapolation1_limit_text(accepted) == before && current.OK();
}

/*!
 * @verifies PPL-SPEC-001368
 */
bool
contracts_boundedh79extrapolation1_dimension_contracts_precede_empty_shortcuts_and_allow_recovery() {
  for (dimension_type dim : {0U,1U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      C_Polyhedron current(dim,kind);
      const C_Polyhedron old(dim,EMPTY), wrong(dim+1,EMPTY);
      Constraint_System compatible;
      compatible.insert(Linear_Expression(1) >= 0);
      if (!contracts_boundedh79extrapolation1_rejected_without_set_changes(current,wrong,compatible))
        return false;
      Constraint_System oversized;
      oversized.insert(Variable(dim) >= 0);
      if (!contracts_boundedh79extrapolation1_rejected_without_set_changes(current,old,oversized))
        return false;
      unsigned tokens = 5;
      current.bounded_H79_extrapolation_assign(old,compatible,&tokens);
      if (current != C_Polyhedron(dim,kind) || old != C_Polyhedron(dim,EMPTY)
          || tokens != 5 || !current.OK())
        return false;
    }
  return true;
}

/*!
 * @verifies PPL-SPEC-001368
 */
bool
contracts_boundedh79extrapolation1_marked_and_latent_empty_histories_keep_literal_sets() {
  const Variable A(0), B(1);
  Constraint_System limits;
  limits.insert(B <= 4);
  C_Polyhedron marked(2,EMPTY);
  C_Polyhedron latent_old(2);
  latent_old.add_constraint(A >= 2);
  latent_old.add_constraint(A <= 1);
  unsigned tokens = 4;
  marked.bounded_H79_extrapolation_assign(latent_old,limits,&tokens);
  if (!marked.is_empty() || !latent_old.is_empty() || tokens != 4)
    return false;
  C_Polyhedron latent_current(2);
  latent_current.add_constraint(A >= 2);
  latent_current.add_constraint(A <= 1);
  C_Polyhedron second_latent_old(2);
  second_latent_old.add_constraint(B >= 3);
  second_latent_old.add_constraint(B <= 2);
  latent_current.bounded_H79_extrapolation_assign(second_latent_old,limits,&tokens);
  if (!latent_current.is_empty() || !second_latent_old.is_empty() || tokens != 4)
    return false;
  C_Polyhedron current(2);
  current.add_constraint(2*A >= -3);
  current.add_constraint(2*A <= 5);
  current.add_constraint(B == 1);
  C_Polyhedron third_latent_old(2);
  third_latent_old.add_constraint(A == 0);
  third_latent_old.add_constraint(A == 1);
  current.bounded_H79_extrapolation_assign(third_latent_old,limits,&tokens);
  C_Polyhedron expected(2);
  expected.add_constraint(2*A >= -3);
  expected.add_constraint(2*A <= 5);
  expected.add_constraint(B == 1);
  if (current != expected || !third_latent_old.is_empty() || tokens != 4)
    return false;
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    C_Polyhedron zero(0,kind);
    const C_Polyhedron zero_old(0,EMPTY);
    Constraint_System constant_limits;
    constant_limits.insert(Linear_Expression(2) >= 1);
    zero.bounded_H79_extrapolation_assign(zero_old,constant_limits,&tokens);
    if (zero != C_Polyhedron(0,kind) || tokens != 4)
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001368
 */
bool
contracts_boundedh79extrapolation1_bounded_dyadic_growth_obeys_independent_stop_points_and_limits() {
  const Variable A(0), B(1), C(2);
  // CC76's fixed stop points are -2,-1,0,1,2: [-1/2,3/2] grows
  // beyond [0,1] to [-1,2], while [-3,-5/2] growing below -11/4
  // has no lower stop and retains only its unchanged upper endpoint.
  for (unsigned initial : {0U,1U,2U}) {
    C_Polyhedron current = contracts_boundedh79extrapolation1_interval<C_Polyhedron>(-1,3,2);
    const C_Polyhedron old = contracts_boundedh79extrapolation1_interval<C_Polyhedron>(0,1);
    Constraint_System limits;
    limits.insert(A >= -3);
    limits.insert(A <= 3);
    unsigned tokens = initial;
    const std::string text = contracts_boundedh79extrapolation1_limit_text(limits);
    for (unsigned step = 0; step != initial+1; ++step) {
      const unsigned before = tokens;
      current.bounded_H79_extrapolation_assign(old,limits,&tokens);
      const C_Polyhedron expected = before != 0
        ? contracts_boundedh79extrapolation1_interval<C_Polyhedron>(-1,3,2)
        : contracts_boundedh79extrapolation1_interval<C_Polyhedron>(-1,2);
      if (current != expected || tokens != (before != 0 ? before-1 : 0)
          || old != contracts_boundedh79extrapolation1_interval<C_Polyhedron>(0,1)
          || contracts_boundedh79extrapolation1_limit_text(limits) != text || !current.OK())
        return false;
    }
  }
  C_Polyhedron current(3), old(3);
  current.add_constraint(2*A >= -1);
  current.add_constraint(2*A <= 3);
  current.add_constraint(B >= -3);
  current.add_constraint(2*B <= -5);
  current.add_constraint(C == 7);
  old.add_constraint(A >= 0);
  old.add_constraint(A <= 1);
  old.add_constraint(4*B >= -11);
  old.add_constraint(2*B <= -5);
  old.add_constraint(C == 7);
  const C_Polyhedron literal_current(current), literal_old(old);
  Constraint_System limits;
  limits.insert(A+B <= -1);
  limits.insert(A+B <= -2);
  const std::string text = contracts_boundedh79extrapolation1_limit_text(limits);
  current.bounded_H79_extrapolation_assign(old,limits);
  C_Polyhedron envelope(3);
  envelope.add_constraint(A >= -1);
  envelope.add_constraint(A <= 2);
  envelope.add_constraint(2*B <= -5);
  envelope.add_constraint(C == 7);
  envelope.add_constraint(A+B <= -1);
  return current.contains(literal_current) && envelope.contains(current)
    && (!true || current == envelope) && old == literal_old
    && contracts_boundedh79extrapolation1_limit_text(limits) == text && current.OK();
}

} // namespace

BEGIN_MAIN
// Note: bounded_h79_extrapolation_retains_selected_bounds() only overflows on NNC polyhedra
// (with 8-bit coefficients and assertions turned on).
#ifdef DERIVED_TEST
  DO_TEST_F8A(bounded_h79_extrapolation_retains_selected_bounds);
#else
  DO_TEST(bounded_h79_extrapolation_retains_selected_bounds);
#endif
  DO_TEST(contracts_boundedh79extrapolation1_empty_limits_use_the_literal_interval_widening_and_token_history);
  DO_TEST(contracts_boundedh79extrapolation1_topology_and_strict_limit_contracts_preserve_rejected_inputs);
  DO_TEST(contracts_boundedh79extrapolation1_dimension_contracts_precede_empty_shortcuts_and_allow_recovery);
  DO_TEST(contracts_boundedh79extrapolation1_marked_and_latent_empty_histories_keep_literal_sets);
  DO_TEST(contracts_boundedh79extrapolation1_bounded_dyadic_growth_obeys_independent_stop_points_and_limits);
END_MAIN
