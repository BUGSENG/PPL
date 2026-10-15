/* Test Box::intersection_assign().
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
  Variable x(0);
  Variable y(1);

  TBox box1(3);
  box1.add_constraint(x <= 3);

  TBox box2(3);
  box2.add_constraint(-y <= -2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.intersection_assign(box2);

  Rational_Box known_result(3);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(-y <= -2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");

  return ok;
}

bool
test02() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box1(4);
  box1.add_constraint(x <= 3);

  TBox box2(4);
  box2.add_constraint(-y <= -2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.intersection_assign(box2);

  Rational_Box known_result(4);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(-y <= -2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");

  return ok;
}

bool
test03() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBox box1(3);
  box1.add_constraint(x <= 4);
  box1.add_constraint(-x <= -1);
  box1.add_constraint(y <= 3);
  box1.add_constraint(-y <= -1);

  TBox box2(3);
  box2.add_constraint(x <= 3);
  box2.add_constraint(-y <= 5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.intersection_assign(box2);

  Rational_Box known_result(3);
  known_result.add_constraint(x <= 3);
  known_result.add_constraint(-x <= -1);
  known_result.add_constraint(y <= 3);
  known_result.add_constraint(-y <= -1);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");

  return ok;
}

bool
test04() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBox box1(3);
  box1.add_constraint(x <= 4);
  box1.add_constraint(x >= 5);
  box1.add_constraint(y <= 3);
  box1.add_constraint(y >= 1);

  TBox box2(3);
  box2.add_constraint(x <= 3);
  box2.add_constraint(y >= -5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.intersection_assign(box2);

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");

  return ok;
}

bool
test05() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBox box1(3);
  box1.add_constraint(x <= 4);
  box1.add_constraint(x >= 5);
  box1.add_constraint(y <= 3);
  box1.add_constraint(y >= 1);

  TBox box2(3);
  box2.add_constraint(x <= 3);
  box2.add_constraint(y >= -5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box2.intersection_assign(box1);

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box2, known_result);

  print_constraints(box2, "*** box2.intersection_assign(box1) ***");

  return ok;
}

bool
test06() {
  TBox box1;
  TBox box2;

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.intersection_assign(box2);

  Rational_Box known_result;

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");

  return ok;
}

bool
test07() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBox box1(3);

  TBox box2(3);
  box2.add_constraint(x <= 3);
  box2.add_constraint(y >= -5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  Rational_Box known_result(box2);

  box1.intersection_assign(box2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");

  return ok;
}

bool
test08() {
  Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBox box1(3);
  TBox box2(3);
  box2.add_constraint(x <= 3);
  box2.add_constraint(y >= -5);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  Rational_Box known_result(box2);

  box1.intersection_assign(box2);

  bool ok = check_result(box1, known_result);

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");

  return ok;
}

bool
test09() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);

  TBox box2(3);

  try {
    // This is an invalid use of method
    // Box::intersection_assign(box2): it is illegal
    // to apply this method to two shapes having different dimensions.
    box1.intersection_assign(box2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

bool
test10() {
  TBox box1(7);
  TBox box2(15);

  try {
    // This is an invalid use of method
    // Box::intersection_assign(box2): it is illegal
    // to apply this method to two shapes having different dimensions.
    box1.intersection_assign(box2);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

bool
test11() {
  TBox box1(3, EMPTY);
  TBox box2(3);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.intersection_assign(box2);

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box1, known_result) ;

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");

  return ok;
}

bool
test12() {
  TBox box1(3);
  TBox box2(3, EMPTY);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.intersection_assign(box2);

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box1, known_result) ;

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");

  return ok;
}

bool
test13() {
  Variable x(0);

  TBox box1(1);
  box1.add_constraint(x > 0);
  box1.add_constraint(x <= 1);

  TBox box2(1);
  box2.add_constraint(x == 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  if (box1.is_empty())
    return false;

  box1.intersection_assign(box2);

  TBox known_result(1, EMPTY);

  bool ok = (known_result == box1) ;

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}

bool
test14() {
  Variable x(0);

  TBox box1(1);
  box1.add_constraint(x > 0);
  box1.add_constraint(x <= 1);

  TBox box2(1);
  box2.add_constraint(x == 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  if (box1.is_empty())
    return false;

  box1.intersection_assign(box2);
  bool non_empty = !box1.is_empty();

  TBox known_result(1, EMPTY);

  bool ok = (known_result == box1) && !non_empty;

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}
bool
test15() {
  Variable x(0);
  Variable y(1);

  TBox box1(2);
  box1.add_constraint(x >= 0);
  box1.add_constraint(x <= 2);
  box1.add_constraint(y <= 2);

  TBox box2(2);
  box2.add_constraint(x == 1);
  box2.add_constraint(y >= 1);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  if (box1.is_empty())
    return false;

  box1.intersection_assign(box2);
  bool non_empty = !box1.is_empty();

  TBox known_result(2);
  known_result.add_constraint(x == 1);
  known_result.add_constraint(y >= 1);
  known_result.add_constraint(y <= 2);

  bool ok = (known_result == box1) && non_empty;

  print_constraints(box1, "*** box1.intersection_assign(box2) ***");
  print_constraints(known_result, "*** known_result ***");

  return ok;
}



bool cartesian_meets_resolve_independent_open_endpoint_ties() {
  const Variable A(0), B(1), C(2);
  for (unsigned mask = 0; mask != 16; ++mask) {
    TBox left(3), right(3), literal(3);
    left.add_constraint(2*A >= -3);
    left.add_constraint((mask & 1U) != 0 ? 2*A < 5 : 2*A <= 5);
    left.add_constraint((mask & 4U) != 0 ? B > -1 : B >= -1);
    left.add_constraint(B <= 2);
    left.add_constraint(2*C == 1);
    right.add_constraint((mask & 2U) != 0 ? 2*A > 1 : 2*A >= 1);
    right.add_constraint(2*A <= 7);
    right.add_constraint((mask & 8U) != 0 ? B > -1 : B >= -1);
    right.add_constraint(B <= 4);
    right.add_constraint(2*C == 1);
    literal.add_constraint((mask & 2U) != 0 ? 2*A > 1 : 2*A >= 1);
    literal.add_constraint((mask & 1U) != 0 ? 2*A < 5 : 2*A <= 5);
    literal.add_constraint((mask & 12U) != 0 ? B > -1 : B >= -1);
    literal.add_constraint(B <= 2);
    literal.add_constraint(2*C == 1);
    const TBox right_before(right);
    left.intersection_assign(right);
    if (left != literal || !left.OK() || right != right_before)
      return false;
  }
  return true;
}

bool cartesian_contact_faces_exist_exactly_when_both_endpoints_are_attained() {
  const Variable A(0), B(1);
  for (bool left_open : {false, true}) {
    for (bool right_open : {false, true}) {
      TBox left(3), right(3), literal(3, EMPTY);
      left.add_constraint(A >= -2);
      left.add_constraint(left_open ? A < 1 : A <= 1);
      left.add_constraint(B >= -2);
      left.add_constraint(B <= 2);
      right.add_constraint(right_open ? A > 1 : A >= 1);
      right.add_constraint(A <= 4);
      right.add_constraint(B >= -1);
      right.add_constraint(B <= 1);
      if (!left_open && !right_open) {
        literal = TBox(3);
        literal.add_constraint(A == 1);
        literal.add_constraint(B >= -1);
        literal.add_constraint(B <= 1);
      }
      left.intersection_assign(right);
      if (left != literal || !left.OK())
        return false;
    }
  }
  return true;
}

bool cartesian_meets_preserve_deferred_empty_left_and_right_factors() {
  const Variable A(0), B(1);
  for (bool empty_left : {false, true}) {
    TBox left(3), right(3);
    left.add_constraint(B >= -3);
    right.add_constraint(B <= 3);
    if (empty_left) {
      left.add_constraint(A >= 2);
      left.add_constraint(A <= 1);
    }
    else {
      right.add_constraint(A > 2);
      right.add_constraint(A <= 2);
    }
    left.intersection_assign(right);
    if (!left.is_empty() || left.space_dimension() != 3 || !left.OK())
      return false;
  }

  for (bool empty_left : {false, true}) {
    TBox left(3), right(3);
    left.add_constraint(B >= -3);
    right.add_constraint(B <= 3);
    if (empty_left)
      left.set_interval(A, TBox::interval_type(EMPTY));
    else
      right.set_interval(A, TBox::interval_type(EMPTY));
    left.intersection_assign(right);
    if (!left.is_empty() || left.space_dimension() != 3 || !left.OK())
      return false;
  }
  return true;
}

bool cartesian_meet_results_remain_owned_under_commutation_and_replacement() {
  const Variable A(0), B(1), C(2);
  TBox saved(0), reversed(0);
  {
    TBox left(3), right(3);
    left.add_constraint(A >= -2);
    left.add_constraint(A <= 3);
    left.add_constraint(B > -1);
    right.add_constraint(A > 0);
    right.add_constraint(A <= 5);
    right.add_constraint(B < 2);
    right.add_constraint(2*C == 1);
    saved = left;
    reversed = right;
    saved.intersection_assign(right);
    reversed.intersection_assign(left);
    left = TBox(3, EMPTY);
    right = TBox(1);
  }
  TBox literal(3);
  literal.add_constraint(A > 0);
  literal.add_constraint(A <= 3);
  literal.add_constraint(B > -1);
  literal.add_constraint(B < 2);
  literal.add_constraint(2*C == 1);
  if (saved != literal || reversed != literal)
    return false;
  saved = TBox(0, EMPTY);
  return reversed == literal && reversed.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(cartesian_meets_resolve_independent_open_endpoint_ties);
  DO_TEST(cartesian_contact_faces_exist_exactly_when_both_endpoints_are_attained);
  DO_TEST(cartesian_meets_preserve_deferred_empty_left_and_right_factors);
  DO_TEST(cartesian_meet_results_remain_owned_under_commutation_and_replacement);
END_MAIN
