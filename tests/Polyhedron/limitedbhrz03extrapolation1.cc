/* Test Polyhedron::limited_BHRZ03_extrapolation_assign().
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

static bool
test01() {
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

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(marked_empty_previous_retains_dyadic_strip);
  DO_TEST(latent_empty_previous_retains_pending_frame);
  DO_TEST(marked_empty_current_accepts_latent_empty_previous);
  DO_TEST(zero_dimension_nonempty_limit_identity);
  DO_TEST(closed_selected_and_rejected_limits);
  DO_TEST(strict_selected_and_rejected_limits);
  DO_TEST(unbounded_dyadic_frame_limits);
  DO_TEST(tokens_preserve_state_then_apply_limits);
  DO_TEST(generator_and_constraint_cache_enclosures);
END_MAIN
