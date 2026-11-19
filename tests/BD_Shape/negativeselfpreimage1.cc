/* Test bounded BD preimages with two negative self coefficients.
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
#include "rationalreference.hh"

namespace {

// Rename only the post target and eliminate it after adding the relation.
// This oracle uses rational constraint intersection/projection, independently
// of every BD affine transformer.
/*!
  @verifies PPL-SPEC-001118
*/
Rational_Reference::Polyhedron
project_transition(const Constraint_System& post, Variable target,
                   const Linear_Expression& lower,
                   const Linear_Expression& upper, int denominator) {
  const Variable after(4);
  Rational_Reference::Polyhedron relation(5);
  for (const Constraint& c : post) {
    Linear_Expression e(c.expression());
    const Coefficient a = c.coefficient(target);
    e -= a * target;
    e += a * after;
    relation.add_constraint(c.is_equality() ? e == 0 : e >= 0);
  }
  const Linear_Expression lhs = denominator * after;
  relation.add_constraint(denominator > 0 ? lhs >= lower : lhs <= lower);
  relation.add_constraint(denominator > 0 ? lhs <= upper : lhs >= upper);
  relation.remove_higher_space_dimensions(4);
  return relation;
}

/*! @verifies PPL-SPEC-001118 */
bool
negative_self_preimage(dimension_type target_id, int post_lower,
                       int post_upper, int denominator, bool closed_history) {
  const Variable target(target_id);
  const Variable donor((target_id + 1) % 4);
  const Variable frame1((target_id + 2) % 4);
  const Variable frame2((target_id + 3) % 4);
  Constraint_System frame;
  frame.insert(donor == 1);
  frame.insert(frame1 >= -4);
  frame.insert(frame1 <= 7);
  frame.insert(frame2 == 5);
  frame.insert(frame1 - frame2 <= 1);
  Constraint_System post(frame);
  post.insert(target >= post_lower);
  post.insert(target <= post_upper);
  TBD_Shape actual(4);
  actual.add_constraints(post);
  if (closed_history) {
    // Force a legitimate shortest-path-closed representation, then append
    // an entailed target row.  The second history retains pending closure.
    (void)actual.minimized_constraints();
    actual.add_constraint(target - donor <= post_upper - 1);
  }
  const Linear_Expression lower = denominator * (-2 * target + donor - 1);
  const Linear_Expression upper = denominator * (-target + donor + 4);
  const Linear_Expression saved_lower(lower), saved_upper(upper);
  const Coefficient divisor(denominator);

  // With donor=1, there exists p in [post_lower,post_upper] satisfying
  // -2*x <= p <= -x+5 iff -post_upper/2 <= x <= 5-post_lower.
  // The remaining lower<=upper condition x>=-5 is redundant here.
  Rational_Reference::Polyhedron literal(4);
  literal.add_constraints(frame);
  literal.add_constraint(2 * target >= -post_upper);
  literal.add_constraint(target <= 5 - post_lower);
  const Rational_Reference::Polyhedron projected =
    project_transition(post, target, lower, upper, denominator);
  Rational_Reference::Polyhedron envelope(4);
  envelope.add_constraints(frame);
  // Integer-bound incarnations must round a negative half downwards.
  envelope.add_constraint(target >= -(post_upper + 1) / 2);
  envelope.add_constraint(target <= 5 - post_lower);

  actual.bounded_affine_preimage(target, lower, upper, divisor);
  const Rational_Reference::Polyhedron result(actual);
  const bool oracle = projected == literal;
  const bool sound = result.contains(literal);
  const bool retained = envelope.contains(result);
  const bool preserved = lower.is_equal_to(saved_lower) &&
                         upper.is_equal_to(saved_upper) &&
                         divisor == denominator;
  const bool invariants = actual.space_dimension() == 4 && actual.OK();
  nout << "negative self preimage: target=" << target_id
       << " denominator=" << denominator << " oracle=" << oracle
       << " sound=" << sound << " frame/envelope=" << retained
       << " preserved=" << preserved << " invariants=" << invariants << '\n';
  if (!oracle || !sound || !retained) {
    print_constraints(result, "*** computed preimage ***");
    print_constraints(literal, "*** literal preimage ***");
    print_constraints(envelope, "*** outward native envelope ***");
  }
  return oracle && sound && retained && preserved && invariants;
}

/*!
  \brief Check first target negative self singleton.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001118
*/
bool
first_target_negative_self_singleton() {
  return negative_self_preimage(0, 3, 3, 1, false);
}

/*!
  \brief Check middle target negative denominator.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001118
*/
bool
middle_target_negative_denominator() {
  return negative_self_preimage(1, 3, 3, -1, false);
}

/*!
  \brief Check last target scaled negative self.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001118
*/
bool
last_target_scaled_negative_self() {
  return negative_self_preimage(3, 3, 3, 2, false);
}

/*!
  \brief Check first target closed negative self window.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001118
*/
bool
first_target_closed_negative_self_window() {
  return negative_self_preimage(0, 1, 3, -3, true);
}

/*!
  \brief Check middle target closed negative self window.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001118
*/
bool
middle_target_closed_negative_self_window() {
  return negative_self_preimage(1, 1, 3, 3, true);
}

/*!
  \brief Check last target closed negative post target.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001118
*/
bool
last_target_closed_negative_post_target() {
  return negative_self_preimage(3, -1, -1, -2, true);
}

} // namespace

BEGIN_MAIN
DO_TEST(first_target_negative_self_singleton);
DO_TEST(middle_target_negative_denominator);
DO_TEST(last_target_scaled_negative_self);
DO_TEST(first_target_closed_negative_self_window);
DO_TEST(middle_target_closed_negative_self_window);
DO_TEST(last_target_closed_negative_post_target);
END_MAIN
