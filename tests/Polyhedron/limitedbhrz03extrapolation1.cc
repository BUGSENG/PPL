/* Test Polyhedron::limited_BHRZ03_extrapolation_assign().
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

/*!
 * @verifies PPL-SPEC-001369
 */
static bool
limited_bhrz_extrapolation_keeps_selected_finite_facets() {
  Variable A(0);
  Variable B(1);

  Generator_System gs1;
  gs1.insert(point());
  gs1.insert(point(A + B));
  gs1.insert(point(A));
  C_Polyhedron ph1(gs1);

  Generator_System gs2;
  gs2.insert(point());
  gs2.insert(point(2*A));
  gs2.insert(point(2*A + 2*B));
  C_Polyhedron ph2(gs2);

  Constraint_System cs;
  cs.insert(A <= 5);
  cs.insert(B <= 4);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");
  print_constraints(cs, "*** cs ***");

  ph2.limited_BHRZ03_extrapolation_assign(ph1, cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A - B >= 0);
  known_result.add_constraint(B <= 4);
  known_result.add_constraint(A <= 5);

  bool ok = (ph2 == known_result) ? true : false;

  print_constraints(ph2, "*** after ph2.limited_BHRZ03_widening(ph1, cs) ***");

  return ok;
}


namespace {

// The mandatory oracle is the current set inside the returned enclosure,
// itself inside the independently specified valid-limit envelope.
/*!
 * @verifies PPL-SPEC-001369
 */
template <typename PH>
bool
check_limited_enclosure(PH& current, const PH& previous,
                        const Constraint_System& limits,
                        const PH& literal_current, const PH& envelope,
                        unsigned* tokens = nullptr) {
  const PH saved_current(current);
  const PH saved_previous(previous);
  current.limited_BHRZ03_extrapolation_assign(previous, limits, tokens);
  const bool ok = saved_current == literal_current
    && current.contains(literal_current) && envelope.contains(current)
    && previous == saved_previous
    && current.space_dimension() == literal_current.space_dimension()
    && current.OK() && previous.OK();
  if (!ok) {
    print_constraints(current, "*** limited BHRZ03 actual ***");
    print_constraints(literal_current, "*** literal current set ***");
    print_constraints(envelope, "*** valid-limit envelope ***");
  }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001369
 */
bool
marked_empty_previous_retains_dyadic_strip() {
  const Variable A(0), B(1);
  C_Polyhedron current(2);
  current.add_constraint(A >= -1);
  current.add_constraint(2*A <= 3);
  current.add_constraint(2*B == 1);
  const C_Polyhedron literal(current);
  const C_Polyhedron previous(2, EMPTY);
  Constraint_System limits;
  limits.insert(A <= 5);
  // This cut excludes part of current, but an empty previous set is an
  // identity case even when the proposed limits are not all satisfied.
  limits.insert(A <= 0);
  current.limited_BHRZ03_extrapolation_assign(previous, limits);
  return current == literal && previous.is_empty()
    && current.OK() && previous.OK();
}

/*!
 * @verifies PPL-SPEC-001369
 */
bool
latent_empty_previous_retains_pending_frame() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron previous(3);
  previous.add_constraint(2*A >= 3);
  previous.add_constraint(2*A <= 1);
  // Do not inspect previous before the extrapolation: its contradictory
  // constraints are still pending, although its represented set is empty.
  C_Polyhedron current(3);
  current.add_constraint(A >= -1);
  current.add_constraint(2*A <= 3);
  current.add_constraint(B >= 2);
  current.add_constraint(B <= 3);
  current.add_constraint(3*C == 1);
  const C_Polyhedron literal(current);
  Constraint_System limits;
  limits.insert(A <= 5);
  limits.insert(B <= 4);
  current.limited_BHRZ03_extrapolation_assign(previous, limits);
  return current == literal && previous.is_empty()
    && current.OK() && previous.OK();
}

/*!
 * @verifies PPL-SPEC-001369
 */
bool
marked_empty_current_accepts_latent_empty_previous() {
  const Variable A(0);
  C_Polyhedron current(2, EMPTY);
  C_Polyhedron previous(2);
  previous.add_constraint(2*A >= 3);
  previous.add_constraint(2*A <= 1);
  Constraint_System limits;
  limits.insert(A <= 5);
  // Both represented sets are empty, so previous is contained in current.
  current.limited_BHRZ03_extrapolation_assign(previous, limits);
  return current.space_dimension() == 2 && current.is_empty()
    && previous.is_empty() && current.OK() && previous.OK();
}

/*!
 * @verifies PPL-SPEC-001369
 */
bool
zero_dimension_nonempty_limit_identity() {
  Constraint_System limits;
  limits.insert(Linear_Expression(0) >= 0);
  C_Polyhedron current(0);
  const C_Polyhedron previous(0);
  current.limited_BHRZ03_extrapolation_assign(previous, limits);
  bool ok = current.space_dimension() == 0 && !current.is_empty()
    && current == previous && current.OK();
  const C_Polyhedron empty_previous(0, EMPTY);
  current.limited_BHRZ03_extrapolation_assign(empty_previous, limits);
  ok = current == previous && current.OK() && ok;
  C_Polyhedron empty_current(0, EMPTY);
  empty_current.limited_BHRZ03_extrapolation_assign(empty_previous, limits);
  return empty_current.space_dimension() == 0 && empty_current.is_empty()
    && empty_current.OK() && previous.OK() && empty_previous.OK() && ok;
}

/*!
  @verifies PPL-SPEC-001369
*/
bool
closed_selected_and_rejected_limits() {
  const Variable A(0), B(1);
  C_Polyhedron previous(2);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  previous.add_constraint(2*B == 1);
  C_Polyhedron current(2);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 2);
  current.add_constraint(2*B == 1);
  const C_Polyhedron literal(current);
  Constraint_System limits;
  limits.insert(A >= -1);
  limits.insert(A <= 5);
  limits.insert(2*B == 1);
  limits.insert(A <= 1);
  C_Polyhedron envelope(2);
  envelope.add_constraint(A >= -1);
  envelope.add_constraint(A <= 5);
  envelope.add_constraint(2*B == 1);
  C_Polyhedron endpoint(2, EMPTY);
  endpoint.add_generator(point(4*A + B, 2));
  return check_limited_enclosure(current, previous, limits, literal, envelope)
    && !endpoint.is_empty() && current.contains(endpoint);
}

/*!
  @verifies PPL-SPEC-001369
*/
bool
strict_selected_and_rejected_limits() {
  const Variable A(0), B(1);
  NNC_Polyhedron previous(2);
  previous.add_constraint(A > 0);
  previous.add_constraint(A <= 1);
  previous.add_constraint(2*B == 1);
  NNC_Polyhedron current(2);
  current.add_constraint(A > 0);
  current.add_constraint(A <= 2);
  current.add_constraint(2*B == 1);
  const NNC_Polyhedron literal(current);
  Constraint_System limits;
  limits.insert(A > 0);
  limits.insert(A < 5);
  limits.insert(2*B == 1);
  // The attained endpoint A=2 makes this strict cut ineligible.
  limits.insert(A < 2);
  NNC_Polyhedron envelope(2);
  envelope.add_constraint(A > 0);
  envelope.add_constraint(A < 5);
  envelope.add_constraint(2*B == 1);
  NNC_Polyhedron endpoint(2, EMPTY);
  endpoint.add_generator(point(4*A + B, 2));
  NNC_Polyhedron excluded_zero(2, EMPTY);
  excluded_zero.add_generator(point(B, 2));
  return check_limited_enclosure(current, previous, limits, literal, envelope)
    && !endpoint.is_empty() && current.contains(endpoint)
    && !excluded_zero.is_empty() && current.is_disjoint_from(excluded_zero);
}

/*!
  @verifies PPL-SPEC-001369
*/
bool
unbounded_dyadic_frame_limits() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron previous(3);
  previous.add_constraint(A >= 0);
  previous.add_constraint(3*B - 3*A == 1);
  previous.add_constraint(C == -2);
  C_Polyhedron current(3);
  current.add_constraint(A >= -1);
  current.add_constraint(3*B - 3*A == 1);
  current.add_constraint(C == -2);
  const C_Polyhedron literal(current);
  Constraint_System limits;
  limits.insert(A >= -3);
  limits.insert(3*B - 3*A == 1);
  limits.insert(C == -2);
  limits.insert(A <= 2);
  C_Polyhedron envelope(3);
  envelope.add_constraint(A >= -3);
  envelope.add_constraint(3*B - 3*A == 1);
  envelope.add_constraint(C == -2);
  C_Polyhedron beyond_cut(3, EMPTY);
  beyond_cut.add_generator(point(9*A + 10*B - 6*C, 3));
  return check_limited_enclosure(current, previous, limits, literal, envelope)
    && !beyond_cut.is_empty() && current.contains(beyond_cut);
}

/*!
  @verifies PPL-SPEC-001369
*/
bool
tokens_preserve_state_then_apply_limits() {
  const Variable A(0), B(1);
  C_Polyhedron previous(2);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  previous.add_constraint(2*B == 1);
  C_Polyhedron current(2);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 2);
  current.add_constraint(2*B == 1);
  const C_Polyhedron literal(current);
  Constraint_System limits;
  limits.insert(A >= -1);
  limits.insert(A <= 5);
  limits.insert(2*B == 1);
  limits.insert(A <= 1);
  C_Polyhedron envelope(2);
  envelope.add_constraint(A >= -1);
  envelope.add_constraint(A <= 5);
  envelope.add_constraint(2*B == 1);
  unsigned tokens = 2;
  bool ok = check_limited_enclosure(current, previous, limits, literal,
                                    envelope, &tokens)
    && current == literal && tokens >= 1 && tokens <= 2;
  const unsigned remaining = tokens;
  ok = check_limited_enclosure(current, previous, limits, literal,
                               envelope, &tokens)
    && current == literal && tokens <= remaining
    && remaining - tokens <= 1 && ok;
  tokens = 0;
  return check_limited_enclosure(current, previous, limits, literal,
                                 envelope, &tokens)
    && tokens == 0 && ok;
}

/*!
  @verifies PPL-SPEC-001369
*/
bool
generator_and_constraint_cache_enclosures() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron previous(3);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 1);
  previous.add_constraint(3*B - 3*A == 1);
  previous.add_constraint(2*C == 1);
  C_Polyhedron literal(3);
  literal.add_constraint(A >= 0);
  literal.add_constraint(A <= 2);
  literal.add_constraint(3*B - 3*A == 1);
  literal.add_constraint(2*C == 1);
  Generator_System generators;
  generators.insert(point(2*B + 3*C, 6));
  generators.insert(point(12*A + 14*B + 3*C, 6));
  C_Polyhedron from_generators(generators);
  C_Polyhedron from_constraints(literal);
  Constraint_System limits;
  limits.insert(A >= -1);
  limits.insert(A <= 5);
  limits.insert(3*B - 3*A == 1);
  limits.insert(2*C == 1);
  limits.insert(A <= 1);
  C_Polyhedron envelope(3);
  envelope.add_constraint(A >= -1);
  envelope.add_constraint(A <= 5);
  envelope.add_constraint(3*B - 3*A == 1);
  envelope.add_constraint(2*C == 1);
  // Each representation history has the same literal input and the same
  // mandatory enclosure, without demanding a representation-specific basis.
  return check_limited_enclosure(from_generators, previous, limits,
                                 literal, envelope)
    && check_limited_enclosure(from_constraints, previous, limits,
                               literal, envelope);
}

} // namespace


namespace {

/*!
  @verifies PPL-SPEC-001369
*/
std::string
contracts_limitedbhrz03extrapolation1_limit_text(const Constraint_System& limits) {
  std::ostringstream text;
  limits.ascii_dump(text);
  return text.str();
}

/*!
  @verifies PPL-SPEC-001369
*/
template <typename PH>
PH
contracts_limitedbhrz03extrapolation1_interval(int lower_n, int upper_n, int denominator = 1) {
  const Variable A(0);
  PH result(1);
  result.add_constraint(denominator*A >= lower_n);
  result.add_constraint(denominator*A <= upper_n);
  return result;
}

/*!
 * @verifies PPL-SPEC-001369
 */
template <typename PH, typename OLD>
bool
contracts_limitedbhrz03extrapolation1_rejected_without_set_changes(PH& current, const OLD& old,
                                const Constraint_System& limits) {
  const PH before(current);
  const OLD old_before(old);
  const std::string text = contracts_limitedbhrz03extrapolation1_limit_text(limits);
  unsigned tokens = 5;
  bool caught = false;
  try { current.limited_BHRZ03_extrapolation_assign(old,limits,&tokens); }
  catch (const std::invalid_argument&) { caught = true; }
  return caught && current == before && old == old_before && tokens == 5
    && contracts_limitedbhrz03extrapolation1_limit_text(limits) == text && current.OK() && old.OK();
}

/*!
 * @verifies PPL-SPEC-001369
 */
bool
contracts_limitedbhrz03extrapolation1_empty_limits_use_the_literal_interval_widening_and_token_history() {
  const Variable A(0);
  const Constraint_System limits;
  for (unsigned initial : {0U,1U,2U}) {
    C_Polyhedron current = contracts_limitedbhrz03extrapolation1_interval<C_Polyhedron>(0,2);
    const C_Polyhedron old = contracts_limitedbhrz03extrapolation1_interval<C_Polyhedron>(0,1);
    unsigned tokens = initial;
    for (unsigned step = 0; step != initial+1; ++step) {
      const unsigned before = tokens;
      current.limited_BHRZ03_extrapolation_assign(old,limits,&tokens);
      C_Polyhedron expected(1);
      expected.add_constraint(A >= 0);
      if (false || before != 0)
        expected.add_constraint(A <= 2);
      if (current != expected || old != contracts_limitedbhrz03extrapolation1_interval<C_Polyhedron>(0,1)
          || tokens != (before != 0 ? before-1 : 0) || !current.OK())
        return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001369
 */
bool
contracts_limitedbhrz03extrapolation1_topology_and_strict_limit_contracts_preserve_rejected_inputs() {
  const Variable A(0);
  Constraint_System limits;
  limits.insert(A <= 4);
#ifndef DERIVED_TEST
  // Both directions have compatible literal sets, but different topologies.
  C_Polyhedron closed = contracts_limitedbhrz03extrapolation1_interval<C_Polyhedron>(0,2);
  const NNC_Polyhedron open_old = contracts_limitedbhrz03extrapolation1_interval<NNC_Polyhedron>(0,1);
  if (!contracts_limitedbhrz03extrapolation1_rejected_without_set_changes(closed,open_old,limits))
    return false;
  NNC_Polyhedron open = contracts_limitedbhrz03extrapolation1_interval<NNC_Polyhedron>(0,2);
  const C_Polyhedron closed_old = contracts_limitedbhrz03extrapolation1_interval<C_Polyhedron>(0,1);
  if (!contracts_limitedbhrz03extrapolation1_rejected_without_set_changes(open,closed_old,limits))
    return false;
  Constraint_System strict_limits;
  strict_limits.insert(A < 4);
  if (!contracts_limitedbhrz03extrapolation1_rejected_without_set_changes(closed,closed_old,strict_limits))
    return false;
  // A valid operation after each rejected topology/limit request remains safe.
  closed.limited_BHRZ03_extrapolation_assign(closed_old,limits);
  C_Polyhedron expected(1);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= (false ? 2 : 4));
  if (closed != expected)
    return false;
#endif // !defined(DERIVED_TEST)
  // NNC accepts strict limits. A stable closed interval is still unchanged.
  NNC_Polyhedron current = contracts_limitedbhrz03extrapolation1_interval<NNC_Polyhedron>(0,2);
  const NNC_Polyhedron old(current);
  Constraint_System accepted;
  accepted.insert(A < 4);
  accepted.insert(A > -2);
  unsigned tokens = 3;
  const std::string before = contracts_limitedbhrz03extrapolation1_limit_text(accepted);
  current.limited_BHRZ03_extrapolation_assign(old,accepted,&tokens);
  return current == contracts_limitedbhrz03extrapolation1_interval<NNC_Polyhedron>(0,2) && current == old
    && tokens == 3 && contracts_limitedbhrz03extrapolation1_limit_text(accepted) == before && current.OK();
}

/*!
 * @verifies PPL-SPEC-001369
 */
bool
contracts_limitedbhrz03extrapolation1_dimension_contracts_precede_empty_shortcuts_and_allow_recovery() {
  for (dimension_type dim : {0U,1U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      C_Polyhedron current(dim,kind);
      const C_Polyhedron old(dim,EMPTY), wrong(dim+1,EMPTY);
      Constraint_System compatible;
      compatible.insert(Linear_Expression(1) >= 0);
      if (!contracts_limitedbhrz03extrapolation1_rejected_without_set_changes(current,wrong,compatible))
        return false;
      Constraint_System oversized;
      oversized.insert(Variable(dim) >= 0);
      if (!contracts_limitedbhrz03extrapolation1_rejected_without_set_changes(current,old,oversized))
        return false;
      unsigned tokens = 5;
      current.limited_BHRZ03_extrapolation_assign(old,compatible,&tokens);
      if (current != C_Polyhedron(dim,kind) || old != C_Polyhedron(dim,EMPTY)
          || tokens != 5 || !current.OK())
        return false;
    }
  return true;
}

/*!
 * @verifies PPL-SPEC-001369
 */
bool
contracts_limitedbhrz03extrapolation1_marked_and_latent_empty_histories_keep_literal_sets() {
  const Variable A(0), B(1);
  Constraint_System limits;
  limits.insert(B <= 4);
  C_Polyhedron marked(2,EMPTY);
  C_Polyhedron latent_old(2);
  latent_old.add_constraint(A >= 2);
  latent_old.add_constraint(A <= 1);
  unsigned tokens = 4;
  marked.limited_BHRZ03_extrapolation_assign(latent_old,limits,&tokens);
  if (!marked.is_empty() || !latent_old.is_empty() || tokens != 4)
    return false;
  C_Polyhedron latent_current(2);
  latent_current.add_constraint(A >= 2);
  latent_current.add_constraint(A <= 1);
  C_Polyhedron second_latent_old(2);
  second_latent_old.add_constraint(B >= 3);
  second_latent_old.add_constraint(B <= 2);
  latent_current.limited_BHRZ03_extrapolation_assign(second_latent_old,limits,&tokens);
  if (!latent_current.is_empty() || !second_latent_old.is_empty() || tokens != 4)
    return false;
  C_Polyhedron current(2);
  current.add_constraint(2*A >= -3);
  current.add_constraint(2*A <= 5);
  current.add_constraint(B == 1);
  C_Polyhedron third_latent_old(2);
  third_latent_old.add_constraint(A == 0);
  third_latent_old.add_constraint(A == 1);
  current.limited_BHRZ03_extrapolation_assign(third_latent_old,limits,&tokens);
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
    zero.limited_BHRZ03_extrapolation_assign(zero_old,constant_limits,&tokens);
    if (zero != C_Polyhedron(0,kind) || tokens != 4)
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001369
 */
bool
contracts_limitedbhrz03extrapolation1_generator_only_affine_rank_growth_obeys_literal_simplex_limits() {
  const Variable A(0), B(1);
  for (bool use_generators : {false,true}) {
    Generator_System vertices;
    vertices.insert(point());
    vertices.insert(point(A));
    vertices.insert(point(B));
    C_Polyhedron current(vertices);
    if (!use_generators) {
      C_Polyhedron constraints(2);
      constraints.add_constraint(A >= 0);
      constraints.add_constraint(B >= 0);
      constraints.add_constraint(A+B <= 1);
      current = constraints;
    }
    Generator_System origin;
    origin.insert(point(0*A+0*B));
    const C_Polyhedron old(origin);
    Constraint_System limits;
    limits.insert(A+B <= 4);
    limits.insert(A <= -1);
    limits.insert(B == 1);
    const std::string text = contracts_limitedbhrz03extrapolation1_limit_text(limits);
    // Do not query either operand before the operation: preserve the real
    // generator-only versus constraint-only representation histories.
    current.limited_BHRZ03_extrapolation_assign(old,limits);
    C_Polyhedron literal_current(2);
    literal_current.add_constraint(A >= 0);
    literal_current.add_constraint(B >= 0);
    literal_current.add_constraint(A+B <= 1);
    C_Polyhedron envelope(2);
    envelope.add_constraint(A >= 0);
    envelope.add_constraint(B >= 0);
    envelope.add_constraint(A+B <= 4);
    if (!current.contains(literal_current) || !envelope.contains(current)
        || contracts_limitedbhrz03extrapolation1_limit_text(limits) != text || !current.OK()
        || old != C_Polyhedron(origin))
      return false;
    // H79 retains exactly the two facets through the old origin. BHRZ03
    // can retain the more precise current simplex after affine-rank growth.
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(limited_bhrz_extrapolation_keeps_selected_finite_facets);
  DO_TEST(marked_empty_previous_retains_dyadic_strip);
  DO_TEST(latent_empty_previous_retains_pending_frame);
  DO_TEST(marked_empty_current_accepts_latent_empty_previous);
  DO_TEST(zero_dimension_nonempty_limit_identity);
  DO_TEST(closed_selected_and_rejected_limits);
  DO_TEST(strict_selected_and_rejected_limits);
  DO_TEST(unbounded_dyadic_frame_limits);
  DO_TEST(tokens_preserve_state_then_apply_limits);
  DO_TEST(generator_and_constraint_cache_enclosures);
  DO_TEST(contracts_limitedbhrz03extrapolation1_empty_limits_use_the_literal_interval_widening_and_token_history);
  DO_TEST(contracts_limitedbhrz03extrapolation1_topology_and_strict_limit_contracts_preserve_rejected_inputs);
  DO_TEST(contracts_limitedbhrz03extrapolation1_dimension_contracts_precede_empty_shortcuts_and_allow_recovery);
  DO_TEST(contracts_limitedbhrz03extrapolation1_marked_and_latent_empty_histories_keep_literal_sets);
  DO_TEST(contracts_limitedbhrz03extrapolation1_generator_only_affine_rank_growth_obeys_literal_simplex_limits);
END_MAIN
