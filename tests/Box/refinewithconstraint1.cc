/* Test Box::refine_with_constraint(const Constraint&).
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

bool
test01() {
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

  Rational_Box known_result(2);
  known_result.add_constraint(7*A > 8);
  known_result.add_constraint(55*A < 267);
  known_result.add_constraint(7*B > 8);
  known_result.add_constraint(55*B < 267);

  bool ok = check_result(box, known_result, "2.33e-6", "1.55e-6", "1.10e-6");

  print_constraints(known_result, "*** known_result ***");

  return ok;
}

bool
test02() {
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

bool
test03() {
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

bool
test04() {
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
  NNC_Polyhedron positive_relation(3);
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
  NNC_Polyhedron negative_relation(3);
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

} // namespace

BEGIN_MAIN
  DO_TEST_F8(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(rational_equality_boundaries);
END_MAIN
