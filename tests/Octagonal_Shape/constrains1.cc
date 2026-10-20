/* Test Octagonal_Shape::constrains().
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

bool
constrained_coordinates_follow_tautologies_equalities_and_unary_bounds() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape bds(2);
  bds.add_constraint(0*A == 0);

  bool ok = true;

  TEST_PREDICATE_FALSE(bds.constrains(A));
  TEST_PREDICATE_FALSE(bds.constrains(B));

  bds.add_constraint(0*A == 1);

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  bds = TOctagonal_Shape(2);
  bds.add_constraint(A == B);

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  bds = TOctagonal_Shape(2);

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

bool
explicitly_empty_octagon_constrains_every_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape bds(3, EMPTY);

  bool ok = true;

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));
  TEST_PREDICATE_TRUE(bds.constrains(C));

  return ok;
}

bool
constrains_rejects_a_coordinate_outside_the_space() {
  Variable A(0);

  TOctagonal_Shape bds(0);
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

bool
repeated_unary_bounds_leave_other_coordinates_free() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape bds(2);
  bds.add_constraint(B >= 0);
  bds.add_constraint(B >= 7);

  bool ok = true;

  TEST_PREDICATE_FALSE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  return ok;
}

bool
unconstraining_preserves_implied_bounds_on_other_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape bds(3);
  bds.add_constraint(A == 0);
  bds.add_constraint(B == 0);
  bds.add_constraint(A + C == 0);
  bds.unconstrain(A);

  bool ok = true;

  TEST_PREDICATE_FALSE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));
  TEST_PREDICATE_TRUE(bds.constrains(C));

  return ok;
}

bool
difference_constraint_makes_the_second_coordinate_constrained() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape bds(2);
  bds.add_constraint(A >= 0);

  bool ok = true;

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_FALSE(bds.constrains(B));

  bds.add_constraint(B >= A);

  TEST_PREDICATE_TRUE(bds.constrains(A));
  TEST_PREDICATE_TRUE(bds.constrains(B));

  return ok;
}

bool
positive_difference_conflict_constrains_even_unmentioned_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape bds(3);
  bds.add_constraint(A >= B+1);
  bds.add_constraint(A <= B);

  bool ok = true;

  TEST_PREDICATE_TRUE(bds.constrains(C));
  TEST_PREDICATE_TRUE(bds.constrains(B));
  TEST_PREDICATE_TRUE(bds.constrains(A));

  return ok;
}

bool
negative_difference_conflict_constrains_even_unmentioned_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape bds(3);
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
  DO_TEST(constrained_coordinates_follow_tautologies_equalities_and_unary_bounds);
  DO_TEST(explicitly_empty_octagon_constrains_every_coordinate);
  DO_TEST(constrains_rejects_a_coordinate_outside_the_space);
  DO_TEST(repeated_unary_bounds_leave_other_coordinates_free);
  DO_TEST(unconstraining_preserves_implied_bounds_on_other_coordinates);
  DO_TEST(difference_constraint_makes_the_second_coordinate_constrained);
  DO_TEST(positive_difference_conflict_constrains_even_unmentioned_coordinates);
  DO_TEST(negative_difference_conflict_constrains_even_unmentioned_coordinates);
END_MAIN
