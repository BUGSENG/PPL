/* Test OctagonalShape::bounds_from_below() and
   Octagonal_Shape::bounds_from_above().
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

/*!
    @verifies PPL-SPEC-001160
*/
bool
constant_and_empty_set_queries_are_bounded() {
  Variable A(0);

  TOctagonal_Shape oct1;
  TOctagonal_Shape oct2(2, EMPTY);

  print_constraints(oct1, "*** oct1 ***");
  print_constraints(oct2, "*** oct2 ***");

  bool ok = oct1.bounds_from_above(Linear_Expression(3))
    && oct2.bounds_from_below(A);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
nonnegative_sum_is_only_lower_bounded() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 1);
  oct.add_constraint(B >= 1);

  print_constraints(oct, "*** oct ***");

  bool ok = !oct.bounds_from_above(A + B) &&
    oct.bounds_from_below(A + B);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
nonpositive_difference_is_only_upper_bounded() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 0);
  oct.add_constraint(B >= 0);
  oct.add_constraint(A - B <= 0);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.bounds_from_above(A - B) &&
    !oct.bounds_from_below(A - B);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
unary_plus_difference_expression_is_only_upper_bounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A <= 0);
  oct.add_constraint(B - C <= 0);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.bounds_from_above(A + B - C)
    && !oct.bounds_from_below(A + B - C);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
weighted_sum_of_differences_is_only_upper_bounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);
  oct.add_constraint(A <= 0);
  oct.add_constraint(B - C <= 0);
  oct.add_constraint(E - D <= 0);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.bounds_from_above(A + B - C + 2*E - 2*D)
    && !oct.bounds_from_below(A + B - C + 2*E - 2*D);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
weighted_sum_of_differences_is_only_lower_bounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B - C >= 0);
  oct.add_constraint(E - D >= 0);

  print_constraints(oct, "*** oct ***");

  bool ok = !oct.bounds_from_above(A + B - C + 2*E - 2*D)
    && oct.bounds_from_below(A + B - C + 2*E - 2*D);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
inconsistent_difference_bounds_make_every_expression_bounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B - C >= 0);
  oct.add_constraint(B - C <= -1);
  oct.add_constraint(E - D >= 0);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.bounds_from_above(A + B - C + 2*E - 2*D)
    && oct.bounds_from_below(A + B - C + 2*E - 2*D);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
constant_expression_is_bounded_both_ways() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B - C >= 0);
  oct.add_constraint(E - D >= 0);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.bounds_from_above(Linear_Expression(3))
    && oct.bounds_from_below(Linear_Expression(3));

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
lower_bound_query_rejects_an_out_of_space_expression() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::bounds_from_below(expr): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the OS.
    oct.bounds_from_below(z);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
upper_bound_query_rejects_an_out_of_space_expression() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // Octagonal_Shape::bounds_from_below(expr): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the OS.
    oct.bounds_from_above(z);
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
universe_difference_is_unbounded_both_ways() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);

  print_constraints(oct, "*** oct ***");

  bool ok = !oct.bounds_from_above(A - B) &&
    !oct.bounds_from_below(A - B);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
universe_sum_is_unbounded_both_ways() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);

  print_constraints(oct, "*** oct ***");

  bool ok = !oct.bounds_from_above(A + B) &&
    !oct.bounds_from_below(A + B);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
universe_three_coordinate_sum_is_unbounded_both_ways() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);

  print_constraints(oct, "*** oct ***");

  bool ok = !oct.bounds_from_above(A + B + C) &&
    !oct.bounds_from_below(A + B + C);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
universe_negative_three_coordinate_sum_is_unbounded_both_ways() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);

  print_constraints(oct, "*** oct ***");

  bool ok = !oct.bounds_from_above(-A - B - C) &&
    !oct.bounds_from_below(-A - B - C);

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(constant_and_empty_set_queries_are_bounded);
  DO_TEST(nonnegative_sum_is_only_lower_bounded);
  DO_TEST(nonpositive_difference_is_only_upper_bounded);
  DO_TEST(unary_plus_difference_expression_is_only_upper_bounded);
  DO_TEST(weighted_sum_of_differences_is_only_upper_bounded);
  DO_TEST(weighted_sum_of_differences_is_only_lower_bounded);
  DO_TEST(inconsistent_difference_bounds_make_every_expression_bounded);
  DO_TEST(constant_expression_is_bounded_both_ways);
  DO_TEST(lower_bound_query_rejects_an_out_of_space_expression);
  DO_TEST(upper_bound_query_rejects_an_out_of_space_expression);
  DO_TEST(universe_difference_is_unbounded_both_ways);
  DO_TEST(universe_sum_is_unbounded_both_ways);
  DO_TEST(universe_three_coordinate_sum_is_unbounded_both_ways);
  DO_TEST(universe_negative_three_coordinate_sum_is_unbounded_both_ways);
END_MAIN
