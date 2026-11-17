/* Test Box::affine_dimension().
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
  @verifies PPL-SPEC-000956
*/
bool
upper_bounded_coordinates_preserve_full_affine_dimension() {
  Variable x(0);
  Variable y(1);

  TBox box(3);

  box.add_constraint(x <= 2);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension of `box' is "
       << affine_dim
       << endl;

  bool ok = (affine_dim == 3);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
free_axes_and_one_sided_bounds_preserve_full_rank() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);

  box.add_constraint(A <= 5);
  box.add_constraint(C <= 2);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension is "
       << affine_dim
       << endl;

  bool ok = (affine_dim == 5);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
fixed_coordinate_reduces_affine_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);

  box.add_constraint(A == 5);
  box.add_constraint(C <= 2);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension is "
       << affine_dim
       << endl;

  bool ok = (affine_dim == 4);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
opposing_bounds_fix_one_coordinate() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A <= 3);
  box.add_constraint(-B <= 2);
  box.add_constraint(B <= -2);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension is "
       << affine_dim
       << endl;

  bool ok = (affine_dim == 1);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
empty_box_has_zero_affine_dimension() {
  TBox box(2, EMPTY);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension is "
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
universe_has_full_affine_dimension() {
  TBox box(2);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension is "
       << affine_dim
       << endl;

  bool ok = (affine_dim == 2);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
fully_fixed_coordinates_have_zero_affine_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBox box(4);
  box.add_constraint(A <= 1);
  box.add_constraint(A >= 1);
  box.add_constraint(B == 0);
  box.add_constraint(C == 7);
  box.add_constraint(D <= 9);
  box.add_constraint(-D <= -9);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension is "
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
two_fixed_axes_leave_three_affine_dimensions() {
  Variable A(0);
  Variable B(1);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A == 1);
  box.add_constraint(E == 1);
  box.add_constraint(B <= 7);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension is "
       << affine_dim
       << endl;

  bool ok = (affine_dim == 3);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
two_dimensional_singleton_has_zero_affine_dimension() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 0);
  box.add_constraint(B == 2);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension is "
       << affine_dim
       << endl;

  bool ok = (affine_dim == 0);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
high_dimensional_empty_box_has_zero_affine_dimension() {
  Variable A(0);
  Variable B(1);

  TBox box(7, EMPTY);

  print_constraints(box, "*** box ***");

  dimension_type affine_dim = box.affine_dimension();

  nout << endl
       << "The affine dimension is "
       << affine_dim
       << endl;

   bool ok = (affine_dim == 0);

  return ok;
}

/*!
  @verifies PPL-SPEC-000956
*/
bool
zero_dimensional_universe_has_zero_affine_dimension() {
  TBox box(0, UNIVERSE);

  const dimension_type affine_dim = box.affine_dimension();

  print_constraints(box, "*** box ***");

  return affine_dim == 0;
}

} // namespace

BEGIN_MAIN
  DO_TEST(upper_bounded_coordinates_preserve_full_affine_dimension);
  DO_TEST(free_axes_and_one_sided_bounds_preserve_full_rank);
  DO_TEST(fixed_coordinate_reduces_affine_dimension);
  DO_TEST(opposing_bounds_fix_one_coordinate);
  DO_TEST(empty_box_has_zero_affine_dimension);
  DO_TEST(universe_has_full_affine_dimension);
  DO_TEST(fully_fixed_coordinates_have_zero_affine_dimension);
  DO_TEST(two_fixed_axes_leave_three_affine_dimensions);
  DO_TEST(two_dimensional_singleton_has_zero_affine_dimension);
  DO_TEST(high_dimensional_empty_box_has_zero_affine_dimension);
  DO_TEST(zero_dimensional_universe_has_zero_affine_dimension);
END_MAIN


