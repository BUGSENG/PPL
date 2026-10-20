/* Test Octagonal_Shape::BHMZ05_widening_assign().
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
widening_keeps_stable_difference_bound() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x <= 1);
  oc1.add_constraint(x - y <= 2);
  oc1.add_constraint(y - x <= 7);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x - y <= 2);
  oc2.add_constraint(-x <= 3);
  oc2.add_constraint(x <= 0);
  oc2.add_constraint(y - x <= 2);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x - y <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
zero_dimensional_widening_ignores_empty_history() {
  TOctagonal_Shape oc1;
  TOctagonal_Shape oc2(0, EMPTY);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result;

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
widening_drops_unstable_axis_lower_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(A >= 1);
  oc1.add_constraint(B >= 0);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(A >= 0);
  oc2.add_constraint(B >= 0);
  oc2.add_constraint(A - B >= 2);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
widening_retains_stable_equality_class() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oc1(5);
  oc1.add_constraint(A >= 0);
  oc1.add_constraint(B >= 0);
  oc1.add_constraint(C >= 1);
  oc1.add_constraint(D >= 0);
  oc1.add_constraint(E >= 0);
  oc1.add_constraint(C - D <= 76);
  oc1.add_constraint(C - E <= 76);
  oc1.add_constraint(E - D == 0);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(5);
  oc2.add_constraint(A >= 0);
  oc2.add_constraint(B >= 0);
  oc2.add_constraint(C >= 1);
  oc2.add_constraint(D >= 0);
  oc2.add_constraint(E >= 0);
  oc2.add_constraint(C - D <= 75);
  oc2.add_constraint(C - E <= 75);
  oc2.add_constraint(E - D == 0);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(5);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 1);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(E - D == 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
widening_drops_growing_unary_bounds_after_reduction() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oc1(4);
  oc1.add_constraint(A >= 0);
  oc1.add_constraint(B >= 0);
  oc1.add_constraint(B <= 39);
  oc1.add_constraint(C >= 0);
  oc1.add_constraint(C <= 40);
  oc1.add_constraint(D >= 0);
  oc1.add_constraint(D <= 40);
  oc1.add_constraint(B - A <= 39);
  oc1.add_constraint(C - A <= 40);
  oc1.add_constraint(D - A <= 40);
  oc1.add_constraint(B - C <= 0);
  oc1.add_constraint(C - B <= 1);
  oc1.add_constraint(B - D <= 0);
  oc1.add_constraint(D - B <= 2);
  oc1.add_constraint(C - D <= 0);
  oc1.add_constraint(D - C <= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(4);
  oc2.add_constraint(A >= 0);
  oc2.add_constraint(B >= 0);
  oc2.add_constraint(B <= 38);
  oc2.add_constraint(C >= 0);
  oc2.add_constraint(C <= 39);
  oc2.add_constraint(D >= 0);
  oc2.add_constraint(D <= 40);
  oc2.add_constraint(B - A <= 38);
  oc2.add_constraint(C - A <= 39);
  oc2.add_constraint(D - A <= 40);
  oc2.add_constraint(B - C <= 0);
  oc2.add_constraint(C - B <= 1);
  oc2.add_constraint(B - D <= 0);
  oc2.add_constraint(D - B <= 2);
  oc2.add_constraint(C - D <= 0);
  oc2.add_constraint(D - C <= 1);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(B - C <= 0);
  known_result.add_constraint(C - B <= 1);
  known_result.add_constraint(C - D <= 0);
  known_result.add_constraint(D - C <= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
widening_retains_stable_mixed_sum_and_difference_facets() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oc1(4);
  oc1.add_constraint(B <= 1);
  oc1.add_constraint(C <= 7);
  oc1.add_constraint(D >= 0);
  oc1.add_constraint(A + B <= 10);
  oc1.add_constraint(C - A <= 10);
  oc1.add_constraint(D - A <= 10);
  oc1.add_constraint(B - C <= 0);
  oc1.add_constraint(C - B <= 1);
  oc1.add_constraint(B - D <= 0);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(4);
  oc2.add_constraint(B <= 1);
  oc2.add_constraint(C <= 7);
  oc2.add_constraint(D >= 0);
  oc2.add_constraint(A + B <= 9);
  oc2.add_constraint(C - A <= 9);
  oc2.add_constraint(D - A <= 10);
  oc2.add_constraint(B - C <= 0);
  oc2.add_constraint(C - B <= 1);
  oc2.add_constraint(B - D <= 0);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(C <= 7);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(D - A <= 10);
  known_result.add_constraint(B - C <= 0);
  known_result.add_constraint(C - B <= 1);
  known_result.add_constraint(B - D <= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
widening_keeps_only_stable_sum_lower_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oc1(5);
  oc1.add_constraint(A + B >= 9);
  oc1.add_constraint(B + C >= 11);
  oc1.add_constraint(C + D >= 12);
  oc1.add_constraint(D + E >= 5);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(5);
  oc2.add_constraint(A + B >= 10);
  oc2.add_constraint(B + C >= 11);
  oc2.add_constraint(C + D >= 12);
  oc2.add_constraint(D + E >= 13);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(5);
  known_result.add_constraint(B + C >= 11);
  known_result.add_constraint(C + D >= 12);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
widening_preserves_zero_cycle_and_independent_difference() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oc1(5);
  oc1.add_constraint(A - B <= 2);
  oc1.add_constraint(B - C <= 0);
  oc1.add_constraint(C - A <= -2);
  oc1.add_constraint(A - D <= 2);
  oc1.add_constraint(E - D <= 3);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(5);
  oc2.add_constraint(A - B <= 2);
  oc2.add_constraint(B - C <= 0);
  oc2.add_constraint(C - A <= -2);
  oc2.add_constraint(B - A <= 3);
  oc2.add_constraint(A - D <= 1);
  oc2.add_constraint(E - D <= 3);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(5);
  known_result.add_constraint(A - B <= 2);
  known_result.add_constraint(B - C <= 0);
  known_result.add_constraint(C - A <= -2);
  known_result.add_constraint(E - D <= 3);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
hidden_empty_previous_shape_preserves_current_octagon() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oc1(5);
  oc1.add_constraint(A - B <= 2);
  oc1.add_constraint(B - C <= 0);
  oc1.add_constraint(C - A <= -2);
  oc1.add_constraint(A - D <= 2);
  oc1.add_constraint(E - D <= 3);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(5);
  oc2.add_constraint(A - B <= 2);
  oc2.add_constraint(B - A <= -7);
  oc2.add_constraint(C - A == -2);
  oc2.add_constraint(A - D <= 1);
  oc2.add_constraint(E - D <= 3);

  print_constraints(oc2, "*** oc2 ***");

  Octagonal_Shape<mpq_class> known_result(oc1);

  oc1.BHMZ05_widening_assign(oc2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
widening_drops_only_growing_coordinate_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oc1(5);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(B <= 0);
  oc1.add_constraint(C <= -2);
  oc1.add_constraint(D <= 2);
  oc1.add_constraint(E <= 3);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(5);
  oc2.add_constraint(A <= 2);
  oc2.add_constraint(B <= -7);
  oc2.add_constraint(C <= -2);
  oc2.add_constraint(D <= 2);
  oc2.add_constraint(E <= 3);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(5);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(C <= -2);
  known_result.add_constraint(D <= 2);
  known_result.add_constraint(E <= 3);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
widening_retains_stable_sum_with_fixed_upper_bounds() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oc1(5);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(A + C <= -1);
  oc1.add_constraint(A + D <= 1);
  oc1.add_constraint(B <= 0);
  oc1.add_constraint(C <= -3);
  oc1.add_constraint(D <= 2);
  oc1.add_constraint(E <= 4);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(5);
  oc2.add_constraint(A <= 2);
  oc2.add_constraint(A + D <= 1);
  oc2.add_constraint(B <= -1);
  oc2.add_constraint(C <= -3);
  oc2.add_constraint(D <= 2);
  oc2.add_constraint(E <= 3);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(5);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(A + D <= 1);
  known_result.add_constraint(C <= -3);
  known_result.add_constraint(D <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
widening_hidden_empty_receiver_with_empty_history() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc1(3);
  oc1.add_constraint(A <= 2);
  oc1.add_constraint(C - A <= -1);
  oc1.add_constraint(B <= 0);
  oc1.add_constraint(C >= 2);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(3, EMPTY);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
affine_dimension_growth_preserves_current_triangle() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(x <= 1);
  cs1.insert(y == 0);
  TOctagonal_Shape oct1(cs1);

  print_constraints(oct1, "*** oct1 ***");

  Constraint_System cs2;
  cs2.insert(x <= 1);
  cs2.insert(y >= 0);
  cs2.insert(y - x <= 0);
  TOctagonal_Shape oct2(cs2);


  print_constraints(oct2, "*** oct2 ***");

  oct2.BHMZ05_widening_assign(oct1);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y - x <= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result);

  print_constraints(oct2, "*** oct2.BHMZ05_widening_assign(oct1) ***");

  return ok;
}

bool
reject_widening_between_different_dimensions() {
  TOctagonal_Shape oc1(5);
  TOctagonal_Shape oc2(10);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::BHMZ05_widening_assign(oc2): it is illegal to apply
    // this method to two polyhedra that are not dimensional
    // compatible.
    oc2.BHMZ05_widening_assign(oc1);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

bool
delay_token_preserves_unstable_axis_bound() {
  Variable A(0);
  Variable B(1);

  unsigned tokens = 6;

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(A >= 1);
  oc1.add_constraint(B >= 0);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(A >= 0);
  oc2.add_constraint(B >= 0);
  oc2.add_constraint(A - B >= 2);

  print_constraints(oc2, "*** oc2 ***");

  oc1.BHMZ05_widening_assign(oc2, &tokens);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A >= 1);

#undef TOKENS
#define TOKENS 5

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result)
    && (tokens == TOKENS);

  nout << "tokens: before " << TOKENS << ", after " << tokens <<
    endl;

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
exhausted_tokens_perform_difference_widening() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(x <= 1);
  oc1.add_constraint(x - y <= 2);
  oc1.add_constraint(y - x <= 7);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(x - y <= 2);
  oc2.add_constraint(-x <= 3);
  oc2.add_constraint(x <= 0);
  oc2.add_constraint(y - x <= 2);

  print_constraints(oc2, "*** oc2 ***");

#undef TOKENS
#define TOKENS 0

  unsigned tokens = TOKENS;

  oc1.BHMZ05_widening_assign(oc2, &tokens);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x - y <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result)
    && (tokens == TOKENS);

  nout << "tokens: before " << TOKENS << ", after " << tokens <<
    endl;

  print_constraints(oc1, "*** oc1.BHMZ05_widening_assign(oc2) ***");

  return ok;
}

bool
affine_dimension_growth_does_not_consume_delay_tokens() {
  Variable x(0);
  Variable y(1);

  unsigned tokens = 6;

  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(x <= 1);
  cs1.insert(y == 0);
  TOctagonal_Shape oct1(cs1);

  print_constraints(oct1, "*** oct1 ***");

  Constraint_System cs2;
  cs2.insert(x <= 1);
  cs2.insert(y >= 0);
  cs2.insert(y - x <= 0);
  TOctagonal_Shape oct2(cs2);

  print_constraints(oct2, "*** oct2 ***");

  oct2.BHMZ05_widening_assign(oct1, &tokens);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y - x <= 0);

#undef TOKENS
#define TOKENS 6

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result)
    && (tokens == TOKENS);

  nout << "tokens: before " << TOKENS << ", after " << tokens <<
    endl;

  print_constraints(oct2, "*** oct2.BHMZ05_widening_assign(oct1) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(widening_keeps_stable_difference_bound);
  DO_TEST(zero_dimensional_widening_ignores_empty_history);
  DO_TEST(widening_drops_unstable_axis_lower_bound);
  DO_TEST(widening_retains_stable_equality_class);
  DO_TEST(widening_drops_growing_unary_bounds_after_reduction);
  DO_TEST(widening_retains_stable_mixed_sum_and_difference_facets);
  DO_TEST(widening_keeps_only_stable_sum_lower_bounds);
  DO_TEST(widening_preserves_zero_cycle_and_independent_difference);
  DO_TEST(hidden_empty_previous_shape_preserves_current_octagon);
  DO_TEST(widening_drops_only_growing_coordinate_bound);
  DO_TEST(widening_retains_stable_sum_with_fixed_upper_bounds);
  DO_TEST(widening_hidden_empty_receiver_with_empty_history);
  DO_TEST(affine_dimension_growth_preserves_current_triangle);
  DO_TEST(reject_widening_between_different_dimensions);
  DO_TEST(delay_token_preserves_unstable_axis_bound);
  DO_TEST(exhausted_tokens_perform_difference_widening);
  DO_TEST(affine_dimension_growth_does_not_consume_delay_tokens);
END_MAIN


