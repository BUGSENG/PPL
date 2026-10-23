/* Test Octagonal_Shape::is_discrete().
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
one_difference_equality_leaves_a_nondiscrete_plane() {
  Variable x(0);
  Variable y(1);

  TOctagonal_Shape oct(3);

  oct.add_constraint(x <= 2);
  oct.add_constraint(x - y == 3);
  oct.add_constraint(y <= 2);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return !ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
two_independent_difference_equalities_leave_a_nondiscrete_set() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);

  oct.add_constraint(A <= 5);
  oct.add_constraint(A - B == 3);
  oct.add_constraint(C <= 2);
  oct.add_constraint(E - D == 2);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return !ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
fixing_one_linked_coordinate_still_leaves_continuous_freedom() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);

  oct.add_constraint(A == 5);
  oct.add_constraint(A - B == 3);
  oct.add_constraint(C <= 2);
  oct.add_constraint(E - D == 2);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return !ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
implicitly_fixed_point_is_discrete() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 3);
  oct.add_constraint(B - A <= -5);
  oct.add_constraint(-B <= 2);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
empty_octagon_is_discrete() {
  TOctagonal_Shape oct(2, EMPTY);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
positive_dimensional_universe_is_not_discrete() {
  TOctagonal_Shape oct(2);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return !ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
nonadjacent_equality_leaves_continuous_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable D(3);

  TOctagonal_Shape oct(4);
  oct.add_constraint(A <= 1);
  oct.add_constraint(A - D == 8);
  oct.add_constraint(B <= 7);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return !ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
two_fixed_coordinates_and_a_difference_leave_continuous_freedom() {
  Variable A(0);
  Variable B(1);
  Variable D(3);
  Variable E(4);

  TOctagonal_Shape oct(5);
  oct.add_constraint(A == 1);
  oct.add_constraint(E == 1);
  oct.add_constraint(A - D == 8);
  oct.add_constraint(B <= 7);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return !ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
explicit_fixed_point_is_discrete() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 0);
  oct.add_constraint(B == 2);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return ok;
}

/*!
    @verifies PPL-SPEC-001155
*/
bool
inconsistent_bounds_are_discrete() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(7);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B == 2);
  oct.add_constraint(B - A <= -6);

  print_constraints(oct, "*** oct ***");

  bool ok = oct.is_discrete();

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(one_difference_equality_leaves_a_nondiscrete_plane);
  DO_TEST(two_independent_difference_equalities_leave_a_nondiscrete_set);
  DO_TEST(fixing_one_linked_coordinate_still_leaves_continuous_freedom);
  DO_TEST(implicitly_fixed_point_is_discrete);
  DO_TEST(empty_octagon_is_discrete);
  DO_TEST(positive_dimensional_universe_is_not_discrete);
  DO_TEST(nonadjacent_equality_leaves_continuous_coordinates);
  DO_TEST(two_fixed_coordinates_and_a_difference_leave_continuous_freedom);
  DO_TEST(explicit_fixed_point_is_discrete);
  DO_TEST(inconsistent_bounds_are_discrete);
END_MAIN
