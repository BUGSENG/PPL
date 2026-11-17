/* Test Box::add_space_dimensions_and_embed():
   we add two variables to a Box.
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
  @verifies PPL-SPEC-000962
*/
bool
constrain_new_axis_after_embedding() {
  Variable x(0);
  //Variable y(1);
  Variable z(2);

  TBox box(2);
  box.add_constraint(x <= 2);

  print_constraints(box, "*** box ***");

  box.add_space_dimensions_and_embed(2);
  box.add_constraint(z <= 2);

  Rational_Box known_result(4);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(z <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.add_space_dimensions_and_embed(2) "
                    "and box.add_constraint(z <= 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
embed_empty_shapes_to_same_dimension() {
  TBox box1(0, EMPTY);
  TBox box2(1, EMPTY);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.add_space_dimensions_and_embed(2);
  box2.add_space_dimensions_and_embed(1);

  bool ok = (box1 == box2);

  print_constraints(box1, "*** box1.add_space_dimensions_and_embed(2) ***");
  print_constraints(box2, "*** box2.add_space_dimensions_and_embed(1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
embed_zero_dimensional_universe() {
  TBox box(0, UNIVERSE);

  print_constraints(box, "*** box ***");

  box.add_space_dimensions_and_embed(3);

  Rational_Box known_result(3, UNIVERSE);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.add_space_dimension_and_embed(3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
zero_dimensional_projection_creates_origin() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBox box(0);

  print_constraints(box, "*** box ***");

  box.add_space_dimensions_and_project(4);

  Rational_Box known_result(4);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C == 0);
  known_result.add_constraint(D == 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.add_space_dimensions_and_project(4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
projecting_no_dimensions_preserves_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);

  Rational_Box known_result(box);

  print_constraints(box, "*** box ***");

  box.add_space_dimensions_and_project(0);

  print_constraints(box, "*** box.add_space_dimensions_and_project(0) ***");

  bool ok = check_result(box, known_result);

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
project_new_coordinates_of_universe_to_zero() {
  //Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBox box(1);

  print_constraints(box, "*** box ***");

  box.add_space_dimensions_and_project(3);

  Rational_Box known_result(4);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C == 0);
  known_result.add_constraint(D == 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.add_space_dimensions_and_project(3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
embed_after_removing_higher_dimensions() {
  TBox box(10, UNIVERSE);

  box.remove_higher_space_dimensions(5);
  box.add_space_dimensions_and_embed(6);

  return box == TBox(11, UNIVERSE);
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
project_new_coordinates_preserves_existing_bound() {
  Variable x(0);
  //Variable y(1);
  Variable z(2);
  Variable w(3);

  TBox box(2);
  box.add_constraint(x <= 2);

  print_constraints(box, "*** box ***");

  box.add_space_dimensions_and_project(2);

  Rational_Box known_result(4);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(w == 0);
  known_result.add_constraint(z == 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.add_space_dimensions_and_project(2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
project_empty_shapes_to_same_dimension() {
  TBox box1(0, EMPTY);
  TBox box2(1, EMPTY);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.add_space_dimensions_and_project(2);
  box2.add_space_dimensions_and_project(1);

  bool ok = (box1 == box2);

  print_constraints(box1, "*** box1.add_space_dimensions_and_project(2) ***");
  print_constraints(box2, "*** box2.add_space_dimensions_and_project(1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
project_empty_zero_dimensional_shape() {
  TBox box(0, EMPTY);

  print_constraints(box, "*** box ***");

  box.add_space_dimensions_and_project(3);

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.add_space_dimension_and_project(3) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
projected_new_coordinates_are_all_zero() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBox box(0);

  print_constraints(box, "*** box ***");

  box.add_space_dimensions_and_project(4);

  Rational_Box known_result(4);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C == 0);
  known_result.add_constraint(D == 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.add_space_dimensions_and_project(4) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
adding_no_dimensions_preserves_interval() {
  Variable A(0);

  TBox box1(2);
  box1.add_constraint(A >= 0);
  box1.add_constraint(A <= 2);

  TBox box2(box1);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box1.add_space_dimensions_and_project(0);
  box1.add_space_dimensions_and_embed(0);

  bool ok = (box1 == box2);

  print_constraints(box1, "*** box1.add_space_dimensions_and_project(0) ***");
  print_constraints(box2, "*** box2.add_space_dimensions_and_embed(0) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000962
*/
bool
embed_reduced_shape_and_constrain_new_axis() {
  Variable x(0);
  //Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x <= 2);

  TBox box(cs);

  print_constraints(box, "*** box ***");

  box.minimized_constraints();
  box.add_space_dimensions_and_embed(3);
  box.add_constraint(z <= 2);

  Rational_Box known_result(4);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(z <= 2);

  bool ok = check_result(box, known_result) ;

  print_constraints(box,
                    "*** box.add_space_dimensions_and_embed(2) "
                    "and box.add_constraint(z <= 2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(constrain_new_axis_after_embedding);
  DO_TEST(embed_empty_shapes_to_same_dimension);
  DO_TEST(embed_zero_dimensional_universe);
  DO_TEST(zero_dimensional_projection_creates_origin);
  DO_TEST(projecting_no_dimensions_preserves_constraints);
  DO_TEST(project_new_coordinates_of_universe_to_zero);
  DO_TEST(embed_after_removing_higher_dimensions);
  DO_TEST(project_new_coordinates_preserves_existing_bound);
  DO_TEST(project_empty_shapes_to_same_dimension);
  DO_TEST(project_empty_zero_dimensional_shape);
  DO_TEST(projected_new_coordinates_are_all_zero);
  DO_TEST(adding_no_dimensions_preserves_interval);
  DO_TEST(embed_reduced_shape_and_constrain_new_axis);
END_MAIN
