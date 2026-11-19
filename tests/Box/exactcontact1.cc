/* Test exact Box unions at open and closed contact points.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"

namespace {

/*!
  \brief Check exact box union decisions against literal contact geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000978
*/
bool
contact_matrix() {
  for (dimension_type axis : {0U, 1U, 2U}) {
    for (bool left_open : {false, true}) {
      for (bool right_open : {false, true}) {
        for (bool reverse : {false, true}) {
          const Variable v(axis), fixed((axis + 1) % 3);
          TBox left(3), right(3), expected(3);
          left.add_constraint(v >= -2);
          left.add_constraint(left_open ? v < 0 : v <= 0);
          right.add_constraint(right_open ? v > 0 : v >= 0);
          right.add_constraint(v <= 3);
          for (TBox* box : {&left, &right, &expected}) {
            box->add_constraint(fixed == 1);
          }
          expected.add_constraint(v >= -2);
          expected.add_constraint(v <= 3);
          TBox actual(reverse ? right : left);
          const TBox before(actual), other(reverse ? left : right),
            saved_other(other);
          const bool exact = actual.upper_bound_assign_if_exact(other);
          const bool should_be_exact = !left_open || !right_open;
          nout << axis << left_open << right_open << reverse << ':' << exact
               << std::endl;
          if (exact != should_be_exact || other != saved_other ||
              (exact ? actual != expected : actual != before)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check exact box union decisions against literal contact geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000978
*/
bool
singleton_bridge() {
  const Variable A(0), B(1);
  TBox negative(3), positive(3), contact(3), expected(3);
  negative.add_constraint(A < 0);
  positive.add_constraint(A > 0);
  contact.add_constraint(A == 0);
  for (TBox* box : {&negative, &positive, &contact, &expected}) {
    box->add_constraint(B == 2);
  }
  const TBox before(negative);
  if (negative.upper_bound_assign_if_exact(positive) || negative != before) {
    return false;
  }
  if (!negative.upper_bound_assign_if_exact(contact)) {
    return false;
  }
  TBox closed_tail(3);
  closed_tail.add_constraint(A <= 0);
  closed_tail.add_constraint(B == 2);
  return negative == closed_tail &&
         negative.upper_bound_assign_if_exact(positive) &&
         negative == expected && negative.OK();
}

/*!
  \brief Check exact box union decisions against literal contact geometry.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000978
*/
bool
crossed_products_reject_exactness() {
  const Variable A(0), B(1);
  TBox left(2), right(2);
  left.add_constraint(A >= -2);
  left.add_constraint(A <= 0);
  left.add_constraint(B >= 0);
  left.add_constraint(B <= 2);
  right.add_constraint(A >= 0);
  right.add_constraint(A <= 3);
  right.add_constraint(B >= 0);
  right.add_constraint(B <= 1);
  const TBox before(left);
  // Hull point (2,2) is in neither input, so the union is not a Box.
  return !left.upper_bound_assign_if_exact(right) && left == before;
}
} // namespace

BEGIN_MAIN
DO_TEST(contact_matrix);
DO_TEST(singleton_bridge);
DO_TEST(crossed_products_reject_exactness);
END_MAIN
