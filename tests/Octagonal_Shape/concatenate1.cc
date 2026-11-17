/* Test Octagonal_Shape::concatenate_assign().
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
#include <cfenv>
#include <cstdint>
#include <utility>

namespace {

/*!
  @verifies PPL-SPEC-001181
*/
bool
concatenation_shifts_difference_constraints_to_the_appended_coordinates() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);
  Variable x6(5);
  Variable x7(6);
  Variable x8(7);
  Variable x9(8);

  TOctagonal_Shape oc1(6);
  oc1.add_constraint(x2 - x3 <= 0);
  oc1.add_constraint(x3 <= 2);
  oc1.add_constraint(x6 - x5 <= 2);
  oc1.add_constraint(x5 <= 3);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(x2 - x3 <= 2);
  oc2.add_constraint(x3 <= 7);

  print_constraints(oc2, "*** oc2 ***");

  oc1.concatenate_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(9);
  known_result.add_constraint(x2 - x3 <= 0);
  known_result.add_constraint(x3 <= 2);
  known_result.add_constraint(x6 - x5 <= 2);
  known_result.add_constraint(x5 <= 3);
  known_result.add_constraint(x8 - x9 <= 2);
  known_result.add_constraint(x9 <= 7);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.concatenate_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001181
*/
bool
empty_zero_dimensional_left_operand_makes_concatenation_empty() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x <= 3);
  oc1.add_constraint(x - y <= 4);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(0, EMPTY);

  print_constraints(oc2, "*** oc2 ***");

  oc2.concatenate_assign(oc1);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc2) == known_result);

  print_constraints(oc2, "*** oc2.concatenate_assign(oc1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001181
*/
bool
empty_zero_dimensional_right_operand_makes_concatenation_empty() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(0, EMPTY);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x <= 3);
  oc2.add_constraint(x - y <= 4);

  print_constraints(oc2, "*** oc2 ***");

  oc2.concatenate_assign(oc1);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc2) == known_result);

  print_constraints(oc2, "*** oc2.concatenate_assign(oc1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001181
*/
bool
concatenation_shifts_sum_constraints_to_the_appended_coordinates() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);
  Variable x6(5);
  Variable x7(6);
  Variable x8(7);
  Variable x9(8);

  TOctagonal_Shape oc1(6);
  oc1.add_constraint(x2 + x3 <= 1);
  oc1.add_constraint(x3 <= 2);
  oc1.add_constraint(x6 - x5 <= 2);
  oc1.add_constraint(x5 <= 3);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(x2 + x3 <= 77);
  oc2.add_constraint(x3 <= 7);

  print_constraints(oc2, "*** oc2 ***");

  oc1.concatenate_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(9);
  known_result.add_constraint(x2 + x3 <= 1);
  known_result.add_constraint(x3 <= 2);
  known_result.add_constraint(x6 - x5 <= 2);
  known_result.add_constraint(x5 <= 3);
  known_result.add_constraint(x8 + x9 <= 77);
  known_result.add_constraint(x9 <= 7);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.concatenate_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001181
*/
bool
zero_dimensional_universe_is_a_right_concatenation_identity() {
  TOctagonal_Shape oc1(4);
  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(0);
  print_constraints(oc2, "*** oc2 ***");

  oc1.concatenate_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(4);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.concatenate_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001181
*/
bool
zero_dimensional_universe_is_a_left_concatenation_identity() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc1(4);
  oc1.add_constraint(A - B <= 0);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(0);

  print_constraints(oc2, "*** oc2 ***");

  oc2.concatenate_assign(oc1);

  Octagonal_Shape<mpq_class> known_result(oc1);

  bool ok = (Octagonal_Shape<mpq_class>(oc2) == known_result);

  print_constraints(oc2, "*** oc2.concatenate_assign(oc1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001181
*/
bool
concatenating_two_zero_dimensional_empty_octagons_is_empty() {
  TOctagonal_Shape oc1(0, EMPTY);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(0, EMPTY);

  print_constraints(oc2, "*** oc2 ***");

  oc1.concatenate_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(0, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  return ok;
}

/*!
  @verifies PPL-SPEC-001181
*/
bool
concatenation_preserves_distinct_unary_and_difference_bounds() {
  Variable x1(0);
  Variable x2(1);
  Variable x3(2);
  Variable x4(3);
  Variable x5(4);
  Variable x6(5);
  Variable x7(6);
  Variable x8(7);
  Variable x9(8);

  TOctagonal_Shape oc1(6);
  oc1.add_constraint(x2 - x3 <= 1);
  oc1.add_constraint(x3 <= 12);
  oc1.add_constraint(x6 - x5 <= 2);
  oc1.add_constraint(x5 <= 23);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3);
  oc2.add_constraint(x2 - x3 <= 2);
  oc2.add_constraint(x3 <= 8);

  print_constraints(oc2, "*** oc2 ***");

  oc1.concatenate_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(9);
  known_result.add_constraint(x2 - x3 <= 1);
  known_result.add_constraint(x3 <= 12);
  known_result.add_constraint(x6 - x5 <= 2);
  known_result.add_constraint(x5 <= 23);
  known_result.add_constraint(x8 - x9 <= 2);
  known_result.add_constraint(x9 <= 8);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.concatenate_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001181
*/
template <class Shape>
bool empty_product_profile() {
  for (const auto dimensions : {std::pair<unsigned, unsigned>{0, 1}, {1, 1},
                                {1, 2}, {2, 1}}) {
    for (bool left_empty : {false, true}) {
      Shape left(dimensions.first, left_empty ? EMPTY : UNIVERSE);
      if (!left_empty && dimensions.first != 0)
        left.add_constraint(2*Variable(0) == 1);
      const Shape right(dimensions.second, EMPTY), saved_right(right);
      left.concatenate_assign(right);
      if (!left.OK() || left.space_dimension() !=
                            dimensions.first + dimensions.second ||
          !left.is_empty() || !right.OK() || right != saved_right)
        return false;
    }
  }
  for (unsigned dimension : {0U, 1U, 2U}) {
    Shape empty(dimension, EMPTY);
    empty.concatenate_assign(empty);
    if (!empty.OK() || empty.space_dimension() != 2*dimension ||
        !empty.is_empty())
      return false;
  }
  for (bool right_empty : {false, true}) {
    Shape left(1, UNIVERSE);
    left.add_constraint(2*Variable(0) == 1);
    const Shape saved_left(left), right(0, right_empty ? EMPTY : UNIVERSE);
    left.concatenate_assign(right);
    if (!left.OK() || left.space_dimension() != 1 ||
        (right_empty ? !left.is_empty() : left != saved_left) ||
        right.space_dimension() != 0 || right.is_empty() != right_empty)
      return false;
  }
  Shape left(0, EMPTY), right(2, UNIVERSE);
  right.add_constraint(Variable(0)-Variable(1) <= 1);
  const Shape saved_right(right);
  left.concatenate_assign(right);
  return left.OK() && left.space_dimension() == 2 && left.is_empty() &&
         right.OK() && right == saved_right;
}

/*!
  @verifies PPL-SPEC-001181
*/
template <class Shape>
bool independent_product_profile() {
  Shape left(2, UNIVERSE), right(1, UNIVERSE);
  left.add_constraint(Variable(0)-Variable(1) <= 1);
  left.add_constraint(Variable(1) >= -1);
  left.add_constraint(Variable(0) <= 2);
  right.add_constraint(2*Variable(0) == 1);
  const Shape saved_left(left), saved_right(right);
  C_Polyhedron expected(3, UNIVERSE);
  expected.add_constraint(Variable(0)-Variable(1) <= 1);
  expected.add_constraint(Variable(1) >= -1);
  expected.add_constraint(Variable(0) <= 2);
  expected.add_constraint(2*Variable(2) == 1);
  left.concatenate_assign(right);
  if (!left.OK() || left.space_dimension() != 3 || right != saved_right ||
      C_Polyhedron(left.constraints()) != expected)
    return false;
  Shape third(1, UNIVERSE);
  third.add_constraint(Variable(0) == -1);
  left.concatenate_assign(third);
  expected.add_space_dimensions_and_embed(1);
  expected.add_constraint(Variable(3) == -1);
  if (!left.OK() || left.space_dimension() != 4 ||
      C_Polyhedron(left.constraints()) != expected ||
      third.space_dimension() != 1 ||
      C_Polyhedron(third.constraints()) !=
          C_Polyhedron(Constraint_System(Variable(0) == -1)))
    return false;
  Shape self(saved_left);
  self.concatenate_assign(self);
  C_Polyhedron expected_self(4, UNIVERSE);
  for (unsigned offset : {0U, 2U}) {
    expected_self.add_constraint(Variable(offset)-Variable(offset+1) <= 1);
    expected_self.add_constraint(Variable(offset+1) >= -1);
    expected_self.add_constraint(Variable(offset) <= 2);
  }
  if (!self.OK() || self.space_dimension() != 4 ||
      C_Polyhedron(self.constraints()) != expected_self)
    return false;
  Shape zero(0, UNIVERSE);
  zero.concatenate_assign(saved_left);
  return zero.OK() && zero.space_dimension() == 2 && zero == saved_left &&
         saved_right.OK() && right == saved_right;
}

/*!
  @verifies PPL-SPEC-001181
*/
template <bool Empty> bool product_profiles() {
  const auto check = []<class Shape>() {
    if constexpr (Empty)
      return empty_product_profile<Shape>();
    else
      return independent_product_profile<Shape>();
  };
  if (!check.template operator()<TOctagonal_Shape>() ||
      !check.template operator()<Octagonal_Shape<mpq_class>>() ||
      !check.template operator()<Octagonal_Shape<mpz_class>>() ||
      !check.template operator()<Octagonal_Shape<int>>() ||
      !check.template operator()<Octagonal_Shape<std::int8_t>>())
    return false;
#if PPL_SUPPORTED_FLOAT
  if (!check.template operator()<Octagonal_Shape<float>>())
    return false;
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!check.template operator()<Octagonal_Shape<double>>())
    return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!check.template operator()<Octagonal_Shape<long double>>())
    return false;
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-001181
*/
template <bool Empty> bool product_environment() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const int incoming = std::fegetround();
  struct Restore {
    int mode;
    ~Restore() { std::fesetround(mode); }
  } restore{incoming};
  if (incoming == -1 || std::fesetround(FE_UPWARD) != 0)
    return false;
  return product_profiles<Empty>() && std::fegetround() == FE_UPWARD;
#else
  return product_profiles<Empty>();
#endif
}

/*! @verifies PPL-SPEC-001181 Checks empty Cartesian factors in positive and
    zero dimensions, both source positions, self aliases and source values. */
bool cartesian_empty_operands_keep_sum_dimension() {
  return product_environment<true>();
}

/*! @verifies PPL-SPEC-001181 Checks independent ordered coordinate blocks,
    half-integral real factors, repeated products, self products and identities. */
bool cartesian_products_keep_independent_coordinate_blocks() {
  return product_environment<false>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(concatenation_shifts_difference_constraints_to_the_appended_coordinates);
  DO_TEST(empty_zero_dimensional_left_operand_makes_concatenation_empty);
  DO_TEST(empty_zero_dimensional_right_operand_makes_concatenation_empty);
  DO_TEST(concatenation_shifts_sum_constraints_to_the_appended_coordinates);
  DO_TEST(zero_dimensional_universe_is_a_right_concatenation_identity);
  DO_TEST(zero_dimensional_universe_is_a_left_concatenation_identity);
  DO_TEST(concatenating_two_zero_dimensional_empty_octagons_is_empty);
  DO_TEST(concatenation_preserves_distinct_unary_and_difference_bounds);
  DO_TEST(cartesian_empty_operands_keep_sum_dimension);
  DO_TEST(cartesian_products_keep_independent_coordinate_blocks);
END_MAIN
