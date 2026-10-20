/* Test Octagonal_Shape::concatenate_assign().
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
END_MAIN
