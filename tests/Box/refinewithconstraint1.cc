/* Test Box::refine_with_constraint(const Constraint&).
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

#include <array>

namespace {

/*!
  @verifies PPL-SPEC-001018
*/
bool
successive_relational_refinements_derive_strict_fractional_bounds() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.refine_with_constraint(A >= 0);

  print_constraints(box, "*** box.refine_with_constraint(A >= 0) ***");

  box.refine_with_constraint(B >= A);

  print_constraints(box, "*** box.refine_with_constraint(B >= A) ***");

  box.refine_with_constraint(11*A < 127);

  print_constraints(box, "*** box.refine_with_constraint(11*A < 127) ***");

  box.refine_with_constraint(7*A - 15*B > 8);

  print_constraints(box, "*** box.refine_with_constraint(7*A - 15*B > 8) ***");

  box.refine_with_constraint(3*B > 2*A);

  print_constraints(box, "*** box.refine_with_constraint(3*B > 2*A) ***");

  box.refine_with_constraint(A == B);

  print_constraints(box, "*** box.refine_with_constraint(A == B) ***");

  Rational_Interval expected;
  mpq_class lower(8, 7);
  mpq_class upper(267, 55);
  expected.build(i_constraint(GREATER_THAN, lower),
                 i_constraint(LESS_THAN, upper));
  Rational_Box known_result(2);
  known_result.set_interval(A, expected);
  known_result.set_interval(B, expected);

  bool ok = check_result(box, known_result, "2.33e-6", "1.55e-6", "1.10e-6");

  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001018
*/
bool
relational_lower_bound_uses_other_axis_minimum() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(B >= -2);
  box.add_constraint(B <= 4);

  print_constraints(box, "*** box ***");

  box.refine_with_constraint(A - 2*B >= 0);

  Rational_Box known_result(2);
  known_result.add_constraint(A >= -4);
  known_result.add_constraint(B >= -2);
  known_result.add_constraint(B <= 4);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.refine_with_constraint(A - 2*B >= 0) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001018
*/
bool
equality_refinement_fixes_coordinate() {
  Variable A(0);

  Constraint_System cs;

  TBox box(1);
  print_constraints(box, "*** box ***");

  Constraint c(A == 1);
  print_constraint(c, "*** c ***");

  box.refine_with_constraint(c);

  Rational_Box known_result(1);
  known_result.add_constraint(A == 1);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.refine_with_constraint(c) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001018
*/
bool
inconsistent_constant_constraint_makes_box_empty() {
  Variable A(0);

  TBox box(1);
  print_constraints(box, "*** box ***");

  Constraint c(Linear_Expression(1) <= 0);
  print_constraint(c, "*** c ***");

  box.refine_with_constraint(c);

  Rational_Box known_result(1, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.refine_with_constraint(c) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001018
*/
bool
rational_equality_boundaries() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);

  // The canonical rational policy retains exact open endpoints and infinity.
  Rational_Box seed(3);
  seed.add_constraint(B > 0);
  seed.add_constraint(3*C >= 1);
  seed.add_constraint(3*C < 5);
  Rational_Box bounded(seed);
  bounded.add_constraint(2*B <= 3);

  const Constraint positive_equality(3*A - 2*B + C == 1);
  Rational_Box positive(bounded);
  positive.refine_with_constraint(positive_equality);
  Rational_Box positive_expected(bounded);
  positive_expected.add_constraint(9*A > -2);
  positive_expected.add_constraint(9*A <= 11);

  // A = (1 + 2*B - C)/3 has infimum -2/9, excluded by the open
  // contributor endpoints, and maximum 11/9 at B=3/2, C=1/3.
  // Every B,C in the input has an A witness, so neither interval changes.
  Rational_Reference::Polyhedron positive_relation(3);
  positive_relation.add_constraints(bounded.constraints());
  positive_relation.add_constraint(positive_equality);
  Coefficient num;
  Coefficient den;
  bool attained;
  if (!positive.OK() || positive.space_dimension() != 3
      || positive != positive_expected
      || !positive_relation.minimize(A, num, den, attained)
      || den <= 0 || 9*num != -2*den || attained
      || !positive_relation.maximize(A, num, den, attained)
      || den <= 0 || 9*num != 11*den || !attained)
    return false;
  print_constraints(positive, "*** positive rational equality ***");

  const Constraint negative_equality(-3*A + 2*B - C == 1);
  Rational_Box negative(seed);
  negative.refine_with_constraint(negative_equality);
  Rational_Box negative_expected(seed);
  negative_expected.add_constraint(9*A > -8);

  // A = (2*B - C - 1)/3 has excluded infimum -8/9; its upper
  // bound is infinite because B has no upper bound. B and C are unchanged.
  Rational_Reference::Polyhedron negative_relation(3);
  negative_relation.add_constraints(seed.constraints());
  negative_relation.add_constraint(negative_equality);
  if (!negative.OK() || negative.space_dimension() != 3
      || negative != negative_expected
      || !negative_relation.minimize(A, num, den, attained)
      || den <= 0 || 9*num != -8*den || attained
      || negative_relation.maximize(A, num, den, attained))
    return false;
  print_constraints(negative, "*** negative rational equality ***");

  // Pinning A to the excluded lower endpoint makes the first relation empty.
  Rational_Box excluded(bounded);
  excluded.add_constraint(9*A == -2);
  excluded.refine_with_constraint(positive_equality);
  positive_relation.add_constraint(9*A == -2);
  const bool ok = excluded.OK() && excluded.space_dimension() == 3
    && excluded.is_empty() && positive_relation.is_empty();
  print_constraints(excluded, "*** excluded rational endpoint ***");
  return ok;
}


/*!
  @verifies PPL-SPEC-001018
*/
bool
rational_strict_mixed_sign_propagation() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  Rational_Box initial(3);
  initial.add_constraint(B > -1);
  initial.add_constraint(B <= 2);
  initial.add_constraint(C >= 0);
  initial.add_constraint(C < 3);
  const Rational_Box input(initial);
  const Rational_Box saved_input(input);

  // The maximum of 4 + 2*B - 3*C is 8, attained at B=2,C=0.
  // A is unrestricted, so every original B,C has an A witness: only
  // A can tighten. Strictness excludes the endpoint; reflection reverses it.
  const std::array<Constraint, 4> refinements = {{
    5*A - 2*B + 3*C < 4, 5*A - 2*B + 3*C <= 4,
    -5*A - 2*B + 3*C < 4, -5*A - 2*B + 3*C <= 4
  }};
  const std::array<Constraint, 4> endpoints = {{
    5*A < 8, 5*A <= 8, 5*A > -8, 5*A >= -8
  }};
  for (unsigned case_id = 0; case_id != 4; ++case_id) {
    Rational_Box actual(input);
    actual.refine_with_constraint(refinements[case_id]);
    Rational_Box expected(input);
    expected.add_constraint(endpoints[case_id]);
    Rational_Reference::Polyhedron relation(3);
    relation.add_constraint(B > -1);
    relation.add_constraint(B <= 2);
    relation.add_constraint(C >= 0);
    relation.add_constraint(C < 3);
    relation.add_constraint(refinements[case_id]);
    Coefficient num;
    Coefficient den;
    bool attained;
    const bool reflected = case_id >= 2;
    const bool bounded = reflected
      ? relation.minimize(A, num, den, attained)
      : relation.maximize(A, num, den, attained);
    if (!actual.OK() || actual.space_dimension() != 3
        || actual != expected || !bounded || den <= 0
        || 5*num != (reflected ? -8 : 8)*den
        || attained != (case_id % 2 == 1)
        || (reflected ? relation.maximize(A, num, den, attained)
                      : relation.minimize(A, num, den, attained)))
      return false;
    nout << "rational mixed-sign propagation: case=" << case_id << "\n";
  }

  // Without an upper B bound, 4 + 2*B - 3*C has no finite maximum.
  // All three coordinate projections retain their original intervals.
  Rational_Box unbounded(3);
  unbounded.add_constraint(B > -1);
  unbounded.add_constraint(C >= 0);
  unbounded.add_constraint(C < 3);
  const Rational_Box unbounded_expected(unbounded);
  unbounded.refine_with_constraint(refinements[0]);
  Rational_Reference::Polyhedron unbounded_relation(3);
  unbounded_relation.add_constraint(B > -1);
  unbounded_relation.add_constraint(C >= 0);
  unbounded_relation.add_constraint(C < 3);
  unbounded_relation.add_constraint(refinements[0]);
  Coefficient num;
  Coefficient den;
  bool attained;
  if (!unbounded.OK() || unbounded.space_dimension() != 3
      || unbounded != unbounded_expected
      || unbounded_relation.maximize(A, num, den, attained)
      || unbounded_relation.minimize(A, num, den, attained)
      || input != saved_input || !input.OK())
    return false;
  nout << "rational mixed-sign propagation: case=4\n";
  return true;
}

/*!
  @verifies PPL-SPEC-001018
*/
bool
negative_equality_coefficient_with_zero_upper_endpoint(bool open_upper) {
  const Variable A(0), B(1), C(2);
  Rational_Box input(3);
  input.add_constraint(A >= 0);
  input.add_constraint(A <= 2);
  input.add_constraint(B >= -10);
  input.add_constraint(B <= 10);
  input.add_constraint(C >= -2);
  input.add_constraint(open_upper ? C < 0 : C <= 0);
  const Rational_Box saved(input);
  const Constraint equality(A - B - C == 3);
  Rational_Reference::Polyhedron relation(input);
  relation.add_constraint(equality);

  // B=A-C-3 ranges from -3 to 1. Its lower endpoint is attained exactly
  // when C=0 is admitted; the other coordinate projections are unchanged.
  Rational_Box expected(input);
  expected.add_constraint(open_upper ? B > -3 : B >= -3);
  expected.add_constraint(B <= 1);
  input.refine_with_constraint(equality);
  Coefficient numerator, denominator;
  bool attained;
  if (!input.OK() || input != expected
      || !relation.minimize(B, numerator, denominator, attained)
      || numerator != -3*denominator || attained == open_upper
      || !relation.maximize(B, numerator, denominator, attained)
      || numerator != denominator || !attained) {
    nout << "zero upper endpoint, open=" << open_upper << '\n';
    print_constraints(input, "*** computed propagation ***");
    print_constraints(expected, "*** literal propagation ***");
    return false;
  }
  Rational_Box changed(input);
  changed.add_constraint(B == 0);
  return changed.OK() && !changed.is_empty() && saved != changed
    && input == expected
    && saved.minimize(B, numerator, denominator, attained)
    && numerator == -10*denominator && attained
    && saved.maximize(B, numerator, denominator, attained)
    && numerator == 10*denominator && attained;
}

/*!
  @verifies PPL-SPEC-001018
*/
bool negative_equality_uses_closed_zero_upper_endpoint() {
  return negative_equality_coefficient_with_zero_upper_endpoint(false);
}

/*!
  @verifies PPL-SPEC-001018
*/
bool negative_equality_retains_open_zero_upper_endpoint() {
  return negative_equality_coefficient_with_zero_upper_endpoint(true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(successive_relational_refinements_derive_strict_fractional_bounds);
  DO_TEST(relational_lower_bound_uses_other_axis_minimum);
  DO_TEST(equality_refinement_fixes_coordinate);
  DO_TEST(inconsistent_constant_constraint_makes_box_empty);
  DO_TEST(rational_equality_boundaries);
  DO_TEST(rational_strict_mixed_sign_propagation);
  DO_TEST(negative_equality_uses_closed_zero_upper_endpoint);
  DO_TEST(negative_equality_retains_open_zero_upper_endpoint);
END_MAIN
