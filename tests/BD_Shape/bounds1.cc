/* Test BD_Shape::bounds_from_below() and BD_Shape::bounds_from_above().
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
  @verifies PPL-SPEC-001070
*/
bool
constants_and_empty_shapes_are_bounded_in_requested_directions() {
  Variable A(0);

  TBD_Shape bds1;
  TBD_Shape bds2(2, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bool ok = bds1.bounds_from_above(Linear_Expression(3))
    && bds2.bounds_from_below(A);

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
nonnegative_sum_is_only_lower_bounded() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 1);
  bds.add_constraint(B >= 1);

  print_constraints(bds, "*** bds ***");

  bool ok = !bds.bounds_from_above(A + B) && bds.bounds_from_below(A + B);

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
nonpositive_difference_is_only_upper_bounded() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A <= 0);
  bds.add_constraint(B >= 0);
  bds.add_constraint(A - B <= 0);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.bounds_from_above(A - B) && !bds.bounds_from_below(A - B);

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
unary_and_difference_sum_is_upper_bounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A <= 0);
  bds.add_constraint(B - C <= 0);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.bounds_from_above(A + B - C)
    && !bds.bounds_from_below(A + B - C);

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
weighted_difference_sum_is_upper_bounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A <= 0);
  bds.add_constraint(B - C <= 0);
  bds.add_constraint(E - D <= 0);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.bounds_from_above(A + B - C + 2*E - 2*D)
    && !bds.bounds_from_below(A + B - C + 2*E - 2*D);

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
weighted_difference_sum_is_lower_bounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B - C >= 0);
  bds.add_constraint(E - D >= 0);

  print_constraints(bds, "*** bds ***");

  bool ok = !bds.bounds_from_above(A + B - C + 2*E - 2*D)
    && bds.bounds_from_below(A + B - C + 2*E - 2*D);

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
inconsistent_difference_bounds_make_every_expression_bounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B - C >= 0);
  bds.add_constraint(B - C <= -1);
  bds.add_constraint(E - D >= 0);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.bounds_from_above(A + B - C + 2*E - 2*D)
    && bds.bounds_from_below(A + B - C + 2*E - 2*D);

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
constant_expression_is_bounded_both_ways() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBD_Shape bds(5);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B - C >= 0);
  bds.add_constraint(E - D >= 0);

  print_constraints(bds, "*** bds ***");

  bool ok = bds.bounds_from_above(Linear_Expression(3))
    && bds.bounds_from_below(Linear_Expression(3));

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
reject_lower_bound_query_for_out_of_space_expression() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::bounds_from_below(expr): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the BDS.
    bds.bounds_from_below(z);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
reject_upper_bound_query_for_out_of_space_expression() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(2);
  bds.add_constraint(x >= y);

  try {
    // This is an incorrect use of the method
    // BD_Shape::bounds_from_below(expr): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the BDS.
    bds.bounds_from_above(z);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
universe_difference_is_unbounded_both_ways() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);

  print_constraints(bds, "*** bds ***");

  bool ok = !bds.bounds_from_above(A - B) && !bds.bounds_from_below(A - B);

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
universe_sum_is_unbounded_both_ways() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);

  print_constraints(bds, "*** bds ***");

  bool ok = !bds.bounds_from_above(A + B) && !bds.bounds_from_below(A + B);

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(constants_and_empty_shapes_are_bounded_in_requested_directions);
  DO_TEST(nonnegative_sum_is_only_lower_bounded);
  DO_TEST(nonpositive_difference_is_only_upper_bounded);
  DO_TEST(unary_and_difference_sum_is_upper_bounded);
  DO_TEST(weighted_difference_sum_is_upper_bounded);
  DO_TEST(weighted_difference_sum_is_lower_bounded);
  DO_TEST(inconsistent_difference_bounds_make_every_expression_bounded);
  DO_TEST(constant_expression_is_bounded_both_ways);
  DO_TEST(reject_lower_bound_query_for_out_of_space_expression);
  DO_TEST(reject_upper_bound_query_for_out_of_space_expression);
  DO_TEST(universe_difference_is_unbounded_both_ways);
  DO_TEST(universe_sum_is_unbounded_both_ways);
END_MAIN
