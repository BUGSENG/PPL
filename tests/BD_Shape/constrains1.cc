/* Test BD_Shape::constrains().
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

/*! @verifies PPL-SPEC-001065 */
bool
detect_constrained_axes_after_refinement() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(0*A == 0);

  bool ok = true;

  TEST_PREDICATE_FALSE(bds.constrains(A));
  TEST_PREDICATE_FALSE(bds.constrains(B));

  bds.add_constraint(0*A == 1);

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  bds = TBD_Shape(2);
  bds.add_constraint(A == B);

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  bds = TBD_Shape(2);

  TEST_PREDICATE_FALSE(bds.constrains(A));
  TEST_PREDICATE_FALSE(bds.constrains(B));

  bds.add_constraint(A >= 1);

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_FALSE(bds.constrains(B));

  bds.add_constraint(B >= 2);

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  bds.add_constraint(A <= B);

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
empty_shape_constrains_every_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3, EMPTY);

  bool ok = true;

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));
  TEST_PREDICATE_TRUE(bds.constrains(C));

  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
reject_axis_outside_zero_dimensional_shape() {
  Variable A(0);

  TBD_Shape bds(0);
  bds.add_constraint(Linear_Expression::zero() == 1);

  try {
    (void) bds.constrains(A);
  }
  catch (std::invalid_argument&) {
    return true;
  }
  catch (...) {
    return false;
  }

  return false;
}

/*! @verifies PPL-SPEC-001065 */
bool
redundant_unary_bounds_constrain_only_their_axis() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(B >= 0);
  bds.add_constraint(B >= 7);

  bool ok = true;

  TEST_PREDICATE_FALSE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
unconstraining_fixed_axis_removes_its_constraint() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A == 0);
  bds.add_constraint(B == 0);
  bds.unconstrain(A);

  bool ok = true;

  TEST_PREDICATE_FALSE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
difference_constraint_constrains_both_axes() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);

  bool ok = true;

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_FALSE(bds.constrains(B));

  bds.add_constraint(B >= A);

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
negative_difference_cycle_constrains_all_axes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A >= B+1);
  bds.add_constraint(A <= B);

  bool ok = true;

  TEST_PREDICATE_TRUE(bds.constrains(C));
  TEST_PREDICATE_TRUE(bds.constrains(B));
  TEST_PREDICATE_TRUE(bds.constrains(A));

  return ok;
}

/*! @verifies PPL-SPEC-001065 */
bool
contradictory_shifted_difference_constrains_all_axes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A >= B);
  bds.add_constraint(A <= B-1);

  bool ok = true;

  TEST_PREDICATE_TRUE(bds.constrains(C));
  TEST_PREDICATE_TRUE(bds.constrains(B));
  TEST_PREDICATE_TRUE(bds.constrains(A));

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(detect_constrained_axes_after_refinement);
  DO_TEST(empty_shape_constrains_every_axis);
  DO_TEST(reject_axis_outside_zero_dimensional_shape);
  DO_TEST(redundant_unary_bounds_constrain_only_their_axis);
  DO_TEST(unconstraining_fixed_axis_removes_its_constraint);
  DO_TEST(difference_constraint_constrains_both_axes);
  DO_TEST(negative_difference_cycle_constrains_all_axes);
  DO_TEST(contradictory_shifted_difference_constrains_all_axes);
END_MAIN
