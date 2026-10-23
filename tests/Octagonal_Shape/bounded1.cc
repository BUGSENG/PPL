/* Test Octagonal_Shape::is_bounded().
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
    @verifies PPL-SPEC-001155
*/
bool
unary_halfspace_is_unbounded() {
  Variable x(0);

  // This is a non-bounded OS.
  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= 0);

  print_constraints(oct, "*** oct ***");

  return !oct.is_bounded();
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
square_is_bounded() {
  Variable x(0);
  Variable y(1);

  // This is a bounded OS (it is a square);
  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= 2);
  oct.add_constraint(y >= 2);
  oct.add_constraint(x <= 4);
  oct.add_constraint(y <= 4);

  print_constraints(oct, "*** oct ***");

  return oct.is_bounded();
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
zero_dimensional_universe_is_bounded() {
  // This is a universal, zero-dimensional OS.
  TOctagonal_Shape oct;

  print_constraints(oct, "*** oct ***");

  return oct.is_bounded();
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
inconsistent_zero_dimensional_octagon_is_bounded() {
  // This is an empty, zero-dimensional OS.
  TOctagonal_Shape oct;
  oct.add_constraint(Linear_Expression(-3) >= 0);

  print_constraints(oct, "*** oct ***");

  return oct.is_bounded();
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
positive_dimensional_empty_octagon_is_bounded() {
  // This is an empty OS.
  TOctagonal_Shape oct(4, EMPTY);

  print_constraints(oct, "*** oct ***");

  return oct.is_bounded();
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
bounded_sum_and_difference_form_a_bounded_diamond() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x + y >= 2);
  oct.add_constraint(x - y >= 2);
  oct.add_constraint(x + y <= 4);
  oct.add_constraint(x - y <= 4);

  print_constraints(oct, "*** oct ***");

  return oct.is_bounded();
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
unary_and_sum_bounds_imply_boundedness() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(x >= 0);
  oct.add_constraint(x + y >= 2);
  oct.add_constraint(x <= 1);
  oct.add_constraint(x + y <= 4);

  print_constraints(oct, "*** oct ***");

  return oct.is_bounded();
}



} // namespace

BEGIN_MAIN
  DO_TEST(unary_halfspace_is_unbounded);
  DO_TEST(square_is_bounded);
  DO_TEST(zero_dimensional_universe_is_bounded);
  DO_TEST(inconsistent_zero_dimensional_octagon_is_bounded);
  DO_TEST(positive_dimensional_empty_octagon_is_bounded);
  DO_TEST(bounded_sum_and_difference_form_a_bounded_diamond);
  DO_TEST(unary_and_sum_bounds_imply_boundedness);
END_MAIN
