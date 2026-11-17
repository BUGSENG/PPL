/* Test Octagonal_Shape::CC76_extrapolation_assign().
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

namespace {

/*!
  @verifies PPL-SPEC-001214
*/
bool
extrapolation_keeps_difference_bound_and_default_stop_point() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(x <= 1);
  oct1.add_constraint(x - y <= 2);
  oct1.add_constraint(y - x <= 7);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(x - y <= 2);
  oct2.add_constraint(-x <= 3);
  oct2.add_constraint(x <= 0);
  oct2.add_constraint(y - x <= 2);

  print_constraints(oct2, "*** oct2 ***");

  oct1.CC76_extrapolation_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(x - y <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.CC76_extrapolation_assign(oct2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
default_stop_point_preserves_nonnegative_sum_bound() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(B >= 0);
  oc1.add_constraint(A + B >= 0);
  oc1.add_constraint(A - B <= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(2);
  oc2.add_constraint(B >= 0);
  oc2.add_constraint(A + B >= 2);
  oc2.add_constraint(A - B <= 1);

  print_constraints(oc2, "*** oc2 ***");

  oc1.CC76_extrapolation_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A + B >= 0);
  known_result.add_constraint(A - B <= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_extrapolation_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
extrapolation_drops_growing_axis_and_preserves_implied_sum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oc1(4);
  oc1.add_constraint(A >= 0);
  oc1.add_constraint(A <= 3);
  oc1.add_constraint(B >= 0);
  oc1.add_constraint(A + B >= 0);
  oc1.add_constraint(A + C >= 0);
  oc1.add_constraint(A - D <= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(4);
  oc2.add_constraint(A >= 1);
  oc2.add_constraint(A <= 2);
  oc2.add_constraint(B >= 0);
  oc2.add_constraint(C >= 0);
  oc2.add_constraint(A + B >= 2);
  oc2.add_constraint(A + C >= 3);
  oc2.add_constraint(A - D <= 1);

  print_constraints(oc2, "*** oc2 ***");

  oc1.CC76_extrapolation_assign(oc2);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(D >= -1);
  known_result.add_constraint(A + C >= 0);
  known_result.add_constraint(A - D <= 1);
  known_result.add_constraint(C + D >= -1);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.CC76_extrapolation_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
zero_dimensional_extrapolation_ignores_empty_history() {
  TOctagonal_Shape oct1(0);
  TOctagonal_Shape oct2(0, EMPTY);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  oct1.CC76_extrapolation_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(0);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.CC76_extrapolation_assign(oct2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
extrapolation_of_empty_octagons_is_empty() {
  TOctagonal_Shape oct1(2, EMPTY);
  TOctagonal_Shape oct2(2, EMPTY);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  oct1.CC76_extrapolation_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.CC76_extrapolation_assign(oct2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
hidden_empty_history_preserves_current_strip() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A - B >= -2);
  oct1.add_constraint(B - A >= 1);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A - B >= 2);
  oct2.add_constraint(B - A >= 1);

  print_constraints(oct2, "*** oct2 ***");

  oct1.CC76_extrapolation_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A - B >= -2);
  known_result.add_constraint(B - A >= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.CC76_extrapolation_assign(oct2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
expanding_bound_beyond_stop_points_is_dropped() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(A <= 2);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(A <= 1);
  oct2.add_constraint(B == -1);

  print_constraints(oct2, "*** oct2 ***");

  oct1.CC76_extrapolation_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.CC76_extrapolation_assign(oct2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
default_stop_point_relaxes_lower_bound_and_keeps_difference() {
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct1(3);
  oct1.add_constraint(C <= 4);
  oct1.add_constraint(B >= 2);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(3);
  oct2.add_constraint(C <= 3);
  oct2.add_constraint(B >= 3);

  print_constraints(oct2, "*** oct2 ***");

  oct1.CC76_extrapolation_assign(oct2);

  Octagonal_Shape<mpq_class> known_result(3);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(C - B <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.CC76_extrapolation_assign(oct2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001215
*/
bool
explicit_stop_points_preserve_selected_upper_bound() {
  typedef TOctagonal_Shape::coefficient_type_base ctb;
  ctb stop_points[] = { ctb(-2), ctb(-1), ctb(0), ctb(1), ctb(2) };

  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct1(2);
  oct1.add_constraint(x <= 1);
  oct1.add_constraint(x - y <= 2);
  oct1.add_constraint(y - x <= 7);

  print_constraints(oct1, "*** oct1 ***");

  TOctagonal_Shape oct2(2);
  oct2.add_constraint(x - y <= 2);
  oct2.add_constraint(-x <= 3);
  oct2.add_constraint(x <= 0);
  oct2.add_constraint(y - x <= 2);

  print_constraints(oct2, "*** oct2 ***");

  oct1.CC76_extrapolation_assign(oct2,
                                 stop_points,
                                 stop_points
                                 + sizeof(stop_points)/sizeof(stop_points[0]));

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(x - y <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oct1) == known_result);

  print_constraints(oct1, "*** oct1.CC76_extrapolation_assign(oct2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
reject_extrapolation_between_different_dimensions() {
  TOctagonal_Shape oc1(5);
  TOctagonal_Shape oc2(10);

  try {
    // This is an invalid use of the method
    // Octagonal_Shape::CC76_extrapolation_assign(oc2): it is illegal
    // to apply this method to two polyhedra that are not dimensional
    // compatible.
    oc2.CC76_extrapolation_assign(oc1);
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

/*!
  @verifies PPL-SPEC-001214
*/
bool
delay_token_preserves_expanding_lower_bound() {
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

  oc1.CC76_extrapolation_assign(oc2, &tokens);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A >= 1);

#undef TOKENS
#define TOKENS 6

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result)
    && (tokens == TOKENS);

  nout << "tokens: before " << TOKENS << ", after " << tokens << endl;

  print_constraints(oc1, "*** oc1.CC76_extrapolation_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
exhausted_tokens_keep_default_stop_point() {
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

  oc1.CC76_extrapolation_assign(oc2, &tokens);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x - y <= 2);
  known_result.add_constraint(x <= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result)
    && (tokens == TOKENS);

  nout << "tokens: before " << TOKENS << ", after " << tokens << endl;

  print_constraints(oc1, "*** oc1.CC76_extrapolation_assign(oc2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
affine_dimension_growth_preserves_tokens_and_triangle() {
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

  unsigned tokens = 6;

  print_constraints(oct2, "*** oct2 ***");

  oct2.CC76_extrapolation_assign(oct1, &tokens);

#undef TOKENS
#define TOKENS 6

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y - x <= 0);

  bool ok = (Octagonal_Shape<mpq_class>(oct2) == known_result)
    && (tokens == TOKENS);

  nout << "tokens: before " << TOKENS << ", after " << tokens << endl;

  print_constraints(oct2, "*** oct2.CC76_extrapolation_assign(oct1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001214
*/
bool
delay_token_retains_growing_axis_upper_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TOctagonal_Shape oc1(4);
  oc1.add_constraint(A >= 0);
  oc1.add_constraint(A <= 3);
  oc1.add_constraint(B >= 0);
  oc1.add_constraint(A + B >= 0);
  oc1.add_constraint(A + C >= 0);
  oc1.add_constraint(A - D <= 1);

  print_constraints(oc1, "*** oc1 ***");

  TOctagonal_Shape oc2(4);
  oc2.add_constraint(A >= 1);
  oc2.add_constraint(A <= 2);
  oc2.add_constraint(B >= 0);
  oc2.add_constraint(C >= 0);
  oc2.add_constraint(A + B >= 2);
  oc2.add_constraint(A + C >= 3);
  oc2.add_constraint(A - D <= 1);

  print_constraints(oc2, "*** oc2 ***");

  unsigned tokens = 6;

  oc1.CC76_extrapolation_assign(oc2, &tokens);

#undef TOKENS
#define TOKENS 5

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 3);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A + C >= 0);
  known_result.add_constraint(A - D <= 1);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result)
    && (tokens == TOKENS);

  nout << "tokens: before " << TOKENS << ", after " << tokens << endl;

  print_constraints(oc1, "*** oc1.CC76_extrapolation_assign(oc2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(extrapolation_keeps_difference_bound_and_default_stop_point);
  DO_TEST(default_stop_point_preserves_nonnegative_sum_bound);
  DO_TEST(extrapolation_drops_growing_axis_and_preserves_implied_sum);
  DO_TEST(zero_dimensional_extrapolation_ignores_empty_history);
  DO_TEST(extrapolation_of_empty_octagons_is_empty);
  DO_TEST(hidden_empty_history_preserves_current_strip);
  DO_TEST(expanding_bound_beyond_stop_points_is_dropped);
  DO_TEST(default_stop_point_relaxes_lower_bound_and_keeps_difference);
  DO_TEST(explicit_stop_points_preserve_selected_upper_bound);
  DO_TEST(reject_extrapolation_between_different_dimensions);
  DO_TEST(delay_token_preserves_expanding_lower_bound);
  DO_TEST(exhausted_tokens_keep_default_stop_point);
  DO_TEST(affine_dimension_growth_preserves_tokens_and_triangle);
  DO_TEST(delay_token_retains_growing_axis_upper_bound);
END_MAIN
