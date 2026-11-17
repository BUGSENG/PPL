/* Test Polyhedron::bounded_BHRZ03_extrapolation_assign().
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

#define PROPAGATION_STEPS 1
#define NUMBER_OF_TOKENS 1

namespace {

/*!
  @verifies PPL-SPEC-001370
*/
void
aux_bounded_bhrz_loop_preserves_relational_invariant(std::ostream& s, const Variable v) {
  s << char('i' + v.id());
}

/*!
 * @verifies PPL-SPEC-001370
 */
bool
bounded_bhrz_loop_preserves_relational_invariant() {
  Variable::output_function_type* old_output_function
    = Variable::get_output_function();

  try {
    Variable::set_output_function(aux_bounded_bhrz_loop_preserves_relational_invariant);
    Variable i(0);
    Variable j(1);
    Variable k(2);

    C_Polyhedron ph(3);
    ph.add_constraint(i == 1);
    ph.add_constraint(j == 1);
    ph.add_constraint(0 <= k);
    ph.add_constraint(k <= 1);

    C_Polyhedron old_ph(3, EMPTY);

    // Propagation.
    for (int steps = 0; steps < PROPAGATION_STEPS; ++steps) {
      old_ph = ph;

      ph.affine_image(i, i+1);
      ph.affine_image(j, j+k);
      ph.affine_image(k, k-1);

      old_ph.upper_bound_assign(ph);

      ph = old_ph;
    }

    // Widening.
    Constraint_System up_to_constraints = ph.constraints();

    print_constraints(up_to_constraints, "*** up_to_constraints ***");

    unsigned tokens = NUMBER_OF_TOKENS;

    for (int step = 1; ; ++step) {

      nout << "\nAt step " << step << endl;
      print_constraints(ph);

      old_ph = ph;

      ph.affine_image(i, i+1);
      ph.affine_image(j, j+k);
      ph.affine_image(k, k-1);

      ph.upper_bound_assign(old_ph);
      if (old_ph.contains(ph))
        break;

      // Notice that neither the H79 nor the BHRZ03 limited
      // extrapolations (used as widenings here) allow to obtain the
      // desired postfixpoint for this example.  Both the H79 and the
      // BHRZ03 bounded extrapolation operators do achieve this result.
      ph.bounded_BHRZ03_extrapolation_assign(old_ph, up_to_constraints, &tokens);
    }

    C_Polyhedron known_result(3);
    known_result.add_constraint(-i - k >= -2);
    known_result.add_constraint(i - j + k >= 0);
    known_result.add_constraint(i - j + 2*k >= -1);
    known_result.add_constraint(i + k >= 1);
    known_result.add_constraint(i >= 1);
    known_result.add_constraint(i - j >= 0);

    bool ok = (ph == known_result);

    print_constraints(ph, "\nPostfixpoint");

    Variable::set_output_function(old_output_function);
    return ok;
  }
  catch (...) {
    Variable::set_output_function(old_output_function);
    throw;
  }
}

/*!
 * @verifies PPL-SPEC-001370
 */
bool bounded_bhrz_interval_growth_keeps_lower_bound() {
  Variable x(0);

  C_Polyhedron P1(1);
  P1.add_constraint(1 <= x);
  P1.add_constraint(x <= 2);

  C_Polyhedron P2(1);
  P2.add_constraint(0 <= x);
  P2.add_constraint(x <= 3);

  Constraint_System cs;

  print_constraints(P1, "*** P1 ***");
  print_constraints(P2, "*** P2 ***");
  print_constraints(cs, "*** cs ***");

  P2.bounded_BHRZ03_extrapolation_assign(P1, cs);

  C_Polyhedron known_result(1);
  known_result.add_constraint(0 <= x);

  bool ok = (P2 == known_result);

  print_constraints(P2,
                    "*** P2.bounded_BHRZ03_extrapolation_assign(P1, cs) ***");

  return ok;
}

} // namespace


namespace {

/*!
  @verifies PPL-SPEC-001370
*/
std::string
contracts_boundedbhrz03extrapolation1_limit_text(const Constraint_System& limits) {
  std::ostringstream text;
  limits.ascii_dump(text);
  return text.str();
}

/*!
  @verifies PPL-SPEC-001370
*/
template <typename PH>
PH
contracts_boundedbhrz03extrapolation1_interval(int lower_n, int upper_n, int denominator = 1) {
  const Variable A(0);
  PH result(1);
  result.add_constraint(denominator*A >= lower_n);
  result.add_constraint(denominator*A <= upper_n);
  return result;
}

/*!
 * @verifies PPL-SPEC-001370
 */
template <typename PH, typename OLD>
bool
contracts_boundedbhrz03extrapolation1_rejected_without_set_changes(PH& current, const OLD& old,
                                const Constraint_System& limits) {
  const PH before(current);
  const OLD old_before(old);
  const std::string text = contracts_boundedbhrz03extrapolation1_limit_text(limits);
  unsigned tokens = 5;
  bool caught = false;
  try { current.bounded_BHRZ03_extrapolation_assign(old,limits,&tokens); }
  catch (const std::invalid_argument&) { caught = true; }
  return caught && current == before && old == old_before && tokens == 5
    && contracts_boundedbhrz03extrapolation1_limit_text(limits) == text && current.OK() && old.OK();
}

/*!
 * @verifies PPL-SPEC-001370
 */
bool
contracts_boundedbhrz03extrapolation1_empty_limits_use_the_literal_interval_widening_and_token_history() {
  const Variable A(0);
  const Constraint_System limits;
  for (unsigned initial : {0U,1U,2U}) {
    C_Polyhedron current = contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(0,2);
    const C_Polyhedron old = contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(0,1);
    unsigned tokens = initial;
    for (unsigned step = 0; step != initial+1; ++step) {
      const unsigned before = tokens;
      current.bounded_BHRZ03_extrapolation_assign(old,limits,&tokens);
      C_Polyhedron expected(1);
      expected.add_constraint(A >= 0);
      if (true || before != 0)
        expected.add_constraint(A <= 2);
      if (current != expected || old != contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(0,1)
          || tokens != (before != 0 ? before-1 : 0) || !current.OK())
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001370
 */
bool
contracts_boundedbhrz03extrapolation1_topology_and_strict_limit_contracts_preserve_rejected_inputs() {
  const Variable A(0);
  Constraint_System limits;
  limits.insert(A <= 4);
#ifndef DERIVED_TEST
  // Both directions have compatible literal sets, but different topologies.
  C_Polyhedron closed = contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(0,2);
  const NNC_Polyhedron open_old = contracts_boundedbhrz03extrapolation1_interval<NNC_Polyhedron>(0,1);
  if (!contracts_boundedbhrz03extrapolation1_rejected_without_set_changes(closed,open_old,limits))
    return false;
  NNC_Polyhedron open = contracts_boundedbhrz03extrapolation1_interval<NNC_Polyhedron>(0,2);
  const C_Polyhedron closed_old = contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(0,1);
  if (!contracts_boundedbhrz03extrapolation1_rejected_without_set_changes(open,closed_old,limits))
    return false;
  Constraint_System strict_limits;
  strict_limits.insert(A < 4);
  if (!contracts_boundedbhrz03extrapolation1_rejected_without_set_changes(closed,closed_old,strict_limits))
    return false;
  // A valid operation after each rejected topology/limit request remains safe.
  closed.bounded_BHRZ03_extrapolation_assign(closed_old,limits);
  C_Polyhedron expected(1);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= (true ? 2 : 4));
  if (closed != expected)
    return false;
#endif // !defined(DERIVED_TEST)
  // NNC accepts strict limits. A stable closed interval is still unchanged.
  NNC_Polyhedron current = contracts_boundedbhrz03extrapolation1_interval<NNC_Polyhedron>(0,2);
  const NNC_Polyhedron old(current);
  Constraint_System accepted;
  accepted.insert(A < 4);
  accepted.insert(A > -2);
  unsigned tokens = 3;
  const std::string before = contracts_boundedbhrz03extrapolation1_limit_text(accepted);
  current.bounded_BHRZ03_extrapolation_assign(old,accepted,&tokens);
  return current == contracts_boundedbhrz03extrapolation1_interval<NNC_Polyhedron>(0,2) && current == old
    && tokens == 3 && contracts_boundedbhrz03extrapolation1_limit_text(accepted) == before && current.OK();
}

/*!
 * @verifies PPL-SPEC-001370
 */
bool
contracts_boundedbhrz03extrapolation1_dimension_contracts_precede_empty_shortcuts_and_allow_recovery() {
  for (dimension_type dim : {0U,1U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      C_Polyhedron current(dim,kind);
      const C_Polyhedron old(dim,EMPTY), wrong(dim+1,EMPTY);
      Constraint_System compatible;
      compatible.insert(Linear_Expression(1) >= 0);
      if (!contracts_boundedbhrz03extrapolation1_rejected_without_set_changes(current,wrong,compatible))
        return false;
      Constraint_System oversized;
      oversized.insert(Variable(dim) >= 0);
      if (!contracts_boundedbhrz03extrapolation1_rejected_without_set_changes(current,old,oversized))
        return false;
      unsigned tokens = 5;
      current.bounded_BHRZ03_extrapolation_assign(old,compatible,&tokens);
      if (current != C_Polyhedron(dim,kind) || old != C_Polyhedron(dim,EMPTY)
          || tokens != 5 || !current.OK())
        return false;
    }
  return true;
}

/*!
 * @verifies PPL-SPEC-001370
 */
bool
contracts_boundedbhrz03extrapolation1_marked_and_latent_empty_histories_keep_literal_sets() {
  const Variable A(0), B(1);
  Constraint_System limits;
  limits.insert(B <= 4);
  C_Polyhedron marked(2,EMPTY);
  C_Polyhedron latent_old(2);
  latent_old.add_constraint(A >= 2);
  latent_old.add_constraint(A <= 1);
  unsigned tokens = 4;
  marked.bounded_BHRZ03_extrapolation_assign(latent_old,limits,&tokens);
  if (!marked.is_empty() || !latent_old.is_empty() || tokens != 4)
    return false;
  C_Polyhedron latent_current(2);
  latent_current.add_constraint(A >= 2);
  latent_current.add_constraint(A <= 1);
  C_Polyhedron second_latent_old(2);
  second_latent_old.add_constraint(B >= 3);
  second_latent_old.add_constraint(B <= 2);
  latent_current.bounded_BHRZ03_extrapolation_assign(second_latent_old,limits,&tokens);
  if (!latent_current.is_empty() || !second_latent_old.is_empty() || tokens != 4)
    return false;
  C_Polyhedron current(2);
  current.add_constraint(2*A >= -3);
  current.add_constraint(2*A <= 5);
  current.add_constraint(B == 1);
  C_Polyhedron third_latent_old(2);
  third_latent_old.add_constraint(A == 0);
  third_latent_old.add_constraint(A == 1);
  current.bounded_BHRZ03_extrapolation_assign(third_latent_old,limits,&tokens);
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
    zero.bounded_BHRZ03_extrapolation_assign(zero_old,constant_limits,&tokens);
    if (zero != C_Polyhedron(0,kind) || tokens != 4)
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001370
 */
bool
contracts_boundedbhrz03extrapolation1_bounded_dyadic_growth_obeys_independent_stop_points_and_limits() {
  const Variable A(0), B(1), C(2);
  // CC76's fixed stop points are -2,-1,0,1,2: [-1/2,3/2] grows
  // beyond [0,1] to [-1,2], while [-3,-5/2] growing below -11/4
  // has no lower stop and retains only its unchanged upper endpoint.
  for (unsigned initial : {0U,1U,2U}) {
    C_Polyhedron current = contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(-1,3,2);
    const C_Polyhedron old = contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(0,1);
    Constraint_System limits;
    limits.insert(A >= -3);
    limits.insert(A <= 3);
    unsigned tokens = initial;
    const std::string text = contracts_boundedbhrz03extrapolation1_limit_text(limits);
    for (unsigned step = 0; step != initial+1; ++step) {
      const unsigned before = tokens;
      current.bounded_BHRZ03_extrapolation_assign(old,limits,&tokens);
      const C_Polyhedron expected = before != 0
        ? contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(-1,3,2)
        : contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(-1,2);
      if (current != expected || tokens != (before != 0 ? before-1 : 0)
          || old != contracts_boundedbhrz03extrapolation1_interval<C_Polyhedron>(0,1)
          || contracts_boundedbhrz03extrapolation1_limit_text(limits) != text || !current.OK())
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
  const std::string text = contracts_boundedbhrz03extrapolation1_limit_text(limits);
  current.bounded_BHRZ03_extrapolation_assign(old,limits);
  C_Polyhedron envelope(3);
  envelope.add_constraint(A >= -1);
  envelope.add_constraint(A <= 2);
  envelope.add_constraint(2*B <= -5);
  envelope.add_constraint(C == 7);
  envelope.add_constraint(A+B <= -1);
  return current.contains(literal_current) && envelope.contains(current)
    && (!false || current == envelope) && old == literal_old
    && contracts_boundedbhrz03extrapolation1_limit_text(limits) == text && current.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(bounded_bhrz_loop_preserves_relational_invariant);
  DO_TEST(bounded_bhrz_interval_growth_keeps_lower_bound);
  DO_TEST(contracts_boundedbhrz03extrapolation1_empty_limits_use_the_literal_interval_widening_and_token_history);
  DO_TEST(contracts_boundedbhrz03extrapolation1_topology_and_strict_limit_contracts_preserve_rejected_inputs);
  DO_TEST(contracts_boundedbhrz03extrapolation1_dimension_contracts_precede_empty_shortcuts_and_allow_recovery);
  DO_TEST(contracts_boundedbhrz03extrapolation1_marked_and_latent_empty_histories_keep_literal_sets);
  DO_TEST(contracts_boundedbhrz03extrapolation1_bounded_dyadic_growth_obeys_independent_stop_points_and_limits);
END_MAIN
