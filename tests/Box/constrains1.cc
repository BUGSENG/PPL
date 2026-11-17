/* Test Box::constrains().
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

#define TEST_PREDICATE_TRUE(pred)                 \
  do {                                            \
    if (!pred) {                                  \
      nout << "!" #pred << endl;                  \
      ok = false;                                 \
    }                                             \
  } while (false)

#define TEST_PREDICATE_FALSE(pred)                \
  do {                                            \
    if (pred) {                                   \
      nout << #pred << endl;                      \
      ok = false;                                 \
    }                                             \
  } while (false)

namespace {

/*!
  @verifies PPL-SPEC-000959
*/
bool
detect_constrained_axes_after_refinement() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(0*A == 0);

  bool ok = true;

  TEST_PREDICATE_FALSE(box.constrains(A));
  TEST_PREDICATE_FALSE(box.constrains(B));

  box.add_constraint(0*A == 1);

  TEST_PREDICATE_TRUE(box.constrains(A));
  TEST_PREDICATE_TRUE(box.constrains(B));

  box = TBox(2);
  box.add_constraint(A == 2);
  box.add_constraint(B == 4);

  TEST_PREDICATE_TRUE(box.constrains(A));
  TEST_PREDICATE_TRUE(box.constrains(B));

  box = TBox(2);

  TEST_PREDICATE_FALSE(box.constrains(A));
  TEST_PREDICATE_FALSE(box.constrains(B));

  box.add_constraint(A >= 1);

  TEST_PREDICATE_TRUE(box.constrains(A));
  TEST_PREDICATE_FALSE(box.constrains(B));

  box.add_constraint(B >= 2);

  TEST_PREDICATE_TRUE(box.constrains(A));
  TEST_PREDICATE_TRUE(box.constrains(B));

  box.add_constraint(A <= 2);

  TEST_PREDICATE_TRUE(box.constrains(A));
  TEST_PREDICATE_TRUE(box.constrains(B));

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
empty_box_constrains_every_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3, EMPTY);

  bool ok = true;

  TEST_PREDICATE_TRUE(box.constrains(A));
  TEST_PREDICATE_TRUE(box.constrains(B));
  TEST_PREDICATE_TRUE(box.constrains(C));

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
reject_axis_outside_zero_dimensional_box() {
  Variable A(0);

  TBox box(0);
  box.add_constraint(Linear_Expression::zero() == 1);

  try {
    (void) box.constrains(A);
  }
  catch (std::invalid_argument&) {
    return true;
  }
  catch (...) {
    return false;
  }

  return false;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
redundant_unary_bounds_constrain_only_their_axis() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(B >= 0);
  box.add_constraint(B >= 7);

  bool ok = true;

  TEST_PREDICATE_FALSE(box.constrains(A));
  TEST_PREDICATE_TRUE(box.constrains(B));

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
unconstraining_fixed_axis_removes_its_constraint() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 0);
  box.add_constraint(B == 0);
  box.unconstrain(A);

  bool ok = true;

  TEST_PREDICATE_FALSE(box.constrains(A));
  TEST_PREDICATE_TRUE(box.constrains(B));

  return ok;
}

/*!
  @verifies PPL-SPEC-000959
*/
bool
contradictory_coordinate_constrains_every_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(C >= 1);
  box.add_constraint(C <= 0);

  bool ok = true;

  TEST_PREDICATE_TRUE(box.constrains(C));
  TEST_PREDICATE_TRUE(box.constrains(B));
  TEST_PREDICATE_TRUE(box.constrains(A));

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(detect_constrained_axes_after_refinement);
  DO_TEST(empty_box_constrains_every_axis);
  DO_TEST(reject_axis_outside_zero_dimensional_box);
  DO_TEST(redundant_unary_bounds_constrain_only_their_axis);
  DO_TEST(unconstraining_fixed_axis_removes_its_constraint);
  DO_TEST(contradictory_coordinate_constrains_every_axis);
END_MAIN
