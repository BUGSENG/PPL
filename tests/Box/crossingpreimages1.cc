/* Test Box preimages of crossing affine endpoint functions.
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

/*!
  \brief Endpoints and the literal box hull are dyadic in every case.  A
    separate exact relation in (old A, frame B, output C) certifies that
    hull: the oracle never calls any Box preimage implementation.
  \param last Last position or endpoint in the reference case.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \param denominator Source divisor in the independent quotient comparison.
  \param post_bounds Exact expected endpoint constraints after the operation.
  \param literal_bounds Exact literal endpoint constraints.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
check_preimage(bool last, const Linear_Expression& lower,
               const Linear_Expression& upper, int denominator,
               const Constraint_System& post_bounds,
               const Constraint_System& literal_bounds) {
  const Variable A(last ? 1 : 0), B(last ? 0 : 1), C(2);
  TBox actual(2);
  actual.add_constraints(post_bounds);
  actual.add_constraint(B >= 0);
  actual.add_constraint(B <= 1);
  Rational_Reference::Polyhedron relation(3);
  relation.add_constraints(post_bounds);
  // The postcondition names the old slot A. Move that slot to C before
  // adding the relation, leaving A free for the pre-state coordinate.
  relation.affine_image(C, A);
  relation.unconstrain(A);
  relation.add_constraint(B >= 0);
  relation.add_constraint(B <= 1);
  if (denominator > 0) {
    relation.add_constraint(denominator * C >= lower);
    relation.add_constraint(denominator * C <= upper);
  } else {
    relation.add_constraint(denominator * C <= lower);
    relation.add_constraint(denominator * C >= upper);
  }
  relation.remove_higher_space_dimensions(2);
  Rational_Box literal(2);
  literal.add_constraints(literal_bounds);
  literal.add_constraint(B >= 0);
  literal.add_constraint(B <= 1);
  if (relation.box() != literal) {
    nout << "independent relation disagrees with literal hull\n";
    return false;
  }
  actual.bounded_affine_preimage(A, lower, upper, denominator);
  print_constraints(actual, "*** crossing-endpoint preimage ***");
  return actual.OK() && Rational_Box(actual) == literal;
}

/*!
  \brief Compare bounded affine box preimages with exact existential
    geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
increasing_endpoints_bound_both_sides() {
  const Variable A(0);
  Constraint_System post, expected;
  post.insert(A >= 2);
  post.insert(A <= 3);
  // [a,2a] intersects [2,3] iff 2a>=2, a<=3 and a<=2a.
  expected.insert(A >= 1);
  expected.insert(A <= 3);
  return check_preimage(false, A, 2 * A, 1, post, expected);
}

/*!
  \brief Compare bounded affine box preimages with exact existential
    geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
decreasing_endpoints_reverse_both_sides() {
  const Variable A(1);
  Constraint_System post, expected;
  post.insert(A >= 2);
  post.insert(A <= 3);
  // [-a,-2a] intersects [2,3] iff a<=-1, a>=-3 and a<=0.
  expected.insert(A >= -3);
  expected.insert(A <= -1);
  return check_preimage(true, -A, -2 * A, 1, post, expected);
}

/*!
  \brief Compare bounded affine box preimages with exact existential
    geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
crossing_dyadic_endpoints_have_a_literal_hull() {
  const Variable A(0);
  Constraint_System post, expected;
  post.insert(2 * A >= 1);
  post.insert(2 * A <= 3);
  // 4a+1>=1/2, 2a-1<=3/2, and 2a-1<=4a+1.
  expected.insert(8 * A >= -1);
  expected.insert(4 * A <= 5);
  return check_preimage(false, 2 * A - 1, 4 * A + 1, 1, post, expected);
}

/*!
  \brief Compare bounded affine box preimages with exact existential
    geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
shared_frame_coordinate_preserves_existential_residue() {
  const Variable A(1), B(0);
  Constraint_System post, expected;
  post.insert(A >= 2);
  post.insert(A <= 3);
  // With 0<=b<=1, choosing b=0 gives the largest feasible a=3,
  // and b=1 gives the smallest feasible a=1/2. Every b remains feasible.
  expected.insert(2 * A >= 1);
  expected.insert(A <= 3);
  return check_preimage(true, A + B, 2 * A + B, 1, post, expected);
}

/*!
  \brief Compare bounded affine box preimages with exact existential
    geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
negative_denominator_preserves_increasing_endpoints() {
  const Variable A(1);
  Constraint_System post, expected;
  post.insert(A >= 2);
  post.insert(A <= 3);
  expected.insert(A >= 1);
  expected.insert(A <= 3);
  return check_preimage(true, -2 * A, -4 * A, -2, post, expected);
}

/*!
  \brief Compare bounded affine box preimages with exact existential
    geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
negative_denominator_preserves_dyadic_crossing() {
  const Variable A(0);
  Constraint_System post, expected;
  post.insert(2 * A >= 1);
  post.insert(2 * A <= 3);
  expected.insert(8 * A >= -1);
  expected.insert(4 * A <= 5);
  return check_preimage(false, -4 * A + 2, -8 * A - 2, -2, post, expected);
}

/*!
  \brief Compare bounded affine box preimages with exact existential
    geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001028
*/
bool
finite_lower_endpoint_certifies_disjoint_upper_halfspaces() {
  const Variable A(0), B(1);
  TBox actual(2);
  actual.add_constraint(A >= 2);
  actual.add_constraint(A <= 3);
  actual.add_constraint(B >= -1);
  actual.add_constraint(B <= 1);
  Rational_Reference::Polyhedron literal(2);
  literal.add_constraint(A >= 2);
  literal.add_constraint(A <= 3);
  literal.add_constraint(B >= -1);
  literal.add_constraint(B <= 1);
  // Each queried halfspace lies strictly below the finite lower endpoint.
  // The exact polyhedral classifier is independent of Box's endpoint path.
  for (const Constraint& query : {A <= 1, 2 * A <= 3, A < 2}) {
    const Poly_Con_Relation relation = actual.relation_with(query);
    if (relation != literal.relation_with(query) ||
        !relation.implies(Poly_Con_Relation::is_disjoint())) {
      return false;
    }
  }
  return actual.OK();
}

} // namespace

BEGIN_MAIN
DO_TEST(increasing_endpoints_bound_both_sides);
DO_TEST(decreasing_endpoints_reverse_both_sides);
DO_TEST(crossing_dyadic_endpoints_have_a_literal_hull);
DO_TEST(shared_frame_coordinate_preserves_existential_residue);
DO_TEST(negative_denominator_preserves_increasing_endpoints);
DO_TEST(negative_denominator_preserves_dyadic_crossing);
DO_TEST(finite_lower_endpoint_certifies_disjoint_upper_halfspaces);
END_MAIN
