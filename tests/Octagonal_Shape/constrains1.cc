/* Test Octagonal_Shape::constrains().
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
    @verifies PPL-SPEC-001155
*/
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

/*!
    @verifies PPL-SPEC-001155
*/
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

/*!
    @verifies PPL-SPEC-001155
*/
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

/*!
    @verifies PPL-SPEC-001155
*/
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

/*!
    @verifies PPL-SPEC-001155
*/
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

/*!
    @verifies PPL-SPEC-001155
*/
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

/*!
    @verifies PPL-SPEC-001155
*/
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

/*!
    @verifies PPL-SPEC-001155
*/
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


// A proper signed binary halfspace restricts each named coordinate when
// the other is fixed. Unmentioned coordinates remain independent.
/*!
  @verifies PPL-SPEC-001155
*/
template <typename Raw>
bool
binary_coordinate_dependency_history(unsigned history) {
  for (dimension_type dimension : {dimension_type(3), dimension_type(5)}) {
    for (dimension_type low : {dimension_type(0), dimension - 2}) {
      const Variable A(low), B(dimension - 1);
      for (int first : {-1, 1}) {
        for (int second : {-1, 1}) {
          Octagonal_Shape<Raw> actual(dimension);
          actual.add_constraint(first*A + second*B <= 3);
          if (history == 2)
            actual.add_constraint(A == 0);
          if (history == 3) {
            actual.add_constraint(first*A + second*B >= 4);
            // Query a free coordinate first: the query must discover that
            // the entire shape is empty before caching its answer.
            for (dimension_type i = 0; i != dimension; ++i)
              if (i != A.id() && i != B.id()
                  && !actual.constrains(Variable(i)))
                return false;
          }
          if (history == 1 || history == 2)
            actual.unconstrain(A);
          for (dimension_type i = 0; i != dimension; ++i) {
            const bool expected = history == 3 || (history == 2 ? i == B.id()
              : history == 1 ? false : i == A.id() || i == B.id());
            if (actual.constrains(Variable(i)) != expected
                || actual.constrains(Variable(i)) != expected)
              return false;
          }
          if (history == 0) {
            Partial_Function swap;
            for (dimension_type i = 0; i != dimension; ++i)
              swap.insert(i, dimension - 1 - i);
            actual.map_space_dimensions(swap);
            for (dimension_type i = 0; i != dimension; ++i) {
              const bool expected = i == dimension - 1 - A.id()
                || i == dimension - 1 - B.id();
              if (actual.constrains(Variable(i)) != expected)
                return false;
            }
          }
          if (!actual.OK())
            return false;
          if (history == 3) {
            actual = Octagonal_Shape<Raw>(dimension);
            if (actual.is_empty())
              return false;
            for (dimension_type i = 0; i != dimension; ++i)
              if (actual.constrains(Variable(i)))
                return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001155
*/
bool binary_dependency_supported_types([[maybe_unused]] unsigned history) {
  bool ok = binary_coordinate_dependency_history<mpq_class>(history)
    && binary_coordinate_dependency_history<mpz_class>(history);
#if PPL_SUPPORTED_FLOAT
  ok = binary_coordinate_dependency_history<float>(history) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = binary_coordinate_dependency_history<double>(history) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = binary_coordinate_dependency_history<long double>(history) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
one_sided_binary_dependencies_follow_signed_coordinate_permutations() {
  return binary_dependency_supported_types(0);
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
forgetting_one_axis_of_a_single_binary_halfspace_frees_both_axes() {
  return binary_dependency_supported_types(1);
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
forgetting_a_fixed_axis_keeps_the_implied_bound_on_the_other_axis() {
  return binary_dependency_supported_types(2);
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
binary_conflicts_constrain_free_axes_until_assignment_restores_the_universe() {
  return binary_dependency_supported_types(3);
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
  DO_TEST(one_sided_binary_dependencies_follow_signed_coordinate_permutations);
  DO_TEST(forgetting_one_axis_of_a_single_binary_halfspace_frees_both_axes);
  DO_TEST(forgetting_a_fixed_axis_keeps_the_implied_bound_on_the_other_axis);
  DO_TEST(binary_conflicts_constrain_free_axes_until_assignment_restores_the_universe);
END_MAIN
