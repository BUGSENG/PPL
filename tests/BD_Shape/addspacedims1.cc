/* Test BD_Shape::add_space_dimensions_and_embed():
   we add two variables to a BD_Shape.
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

/*! @verifies PPL-SPEC-001102 */
bool
constrain_new_axis_after_embedding() {
  Variable x(0);
  //Variable y(1);
  Variable z(2);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 2);

  print_constraints(bds, "*** bds ***");

  bds.add_space_dimensions_and_embed(2);
  bds.add_constraint(z <= 2);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(z <= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.add_space_dimensions_and_embed(2) "
                    "and bds.add_constraint(z <= 2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001102 */
bool
embed_empty_shapes_to_same_dimension() {
  TBD_Shape bds1(0, EMPTY);
  TBD_Shape bds2(1, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.add_space_dimensions_and_embed(2);
  bds2.add_space_dimensions_and_embed(1);

  bool ok = (bds1 == bds2);

  print_constraints(bds1, "*** bds1.add_space_dimensions_and_embed(2) ***");
  print_constraints(bds2, "*** bds2.add_space_dimensions_and_embed(1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001102 */
bool
embed_zero_dimensional_universe() {
  TBD_Shape bds(0, UNIVERSE);

  print_constraints(bds, "*** bds ***");

  bds.add_space_dimensions_and_embed(3);

  BD_Shape<mpq_class> known_result(3, UNIVERSE);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.add_space_dimension_and_embed(3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001103 */
bool
zero_dimensional_projection_creates_origin() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds(0);

  print_constraints(bds, "*** bds ***");

  bds.add_space_dimensions_and_project(4);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C == 0);
  known_result.add_constraint(D == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.add_space_dimensions_and_project(4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001103 */
bool
projecting_no_dimensions_preserves_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A == 1);
  bds.add_constraint(C - B >= 9);

  BD_Shape<mpq_class> known_result(bds);

  print_constraints(bds, "*** bds ***");

  bds.add_space_dimensions_and_project(0);

  print_constraints(bds, "*** bds.add_space_dimensions_and_project(0) ***");

  bool ok = check_result(bds, known_result);

  return ok;
}

/*! @verifies PPL-SPEC-001103 */
bool
project_new_coordinates_of_universe_to_zero() {
  //Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds(1);

  print_constraints(bds, "*** bds ***");

  bds.add_space_dimensions_and_project(3);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C == 0);
  known_result.add_constraint(D == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.add_space_dimensions_and_project(3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001102
    @verifies PPL-SPEC-001105 */
bool
embed_after_removing_higher_dimensions() {
  TBD_Shape bds(10, UNIVERSE);

  bds.remove_higher_space_dimensions(5);
  bds.add_space_dimensions_and_embed(6);

  return bds == TBD_Shape(11, UNIVERSE);
}

/*! @verifies PPL-SPEC-001103 */
bool
project_new_coordinates_preserves_existing_bound() {
  Variable x(0);
  //Variable y(1);
  Variable z(2);
  Variable w(3);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 2);

  print_constraints(bds, "*** bds ***");

  bds.add_space_dimensions_and_project(2);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(w == 0);
  known_result.add_constraint(z == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.add_space_dimensions_and_project(2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001103 */
bool
project_empty_shapes_to_same_dimension() {
  TBD_Shape bds1(0, EMPTY);
  TBD_Shape bds2(1, EMPTY);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.add_space_dimensions_and_project(2);
  bds2.add_space_dimensions_and_project(1);

  bool ok = (bds1 == bds2);

  print_constraints(bds1, "*** bds1.add_space_dimensions_and_project(2) ***");
  print_constraints(bds2, "*** bds2.add_space_dimensions_and_project(1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001103 */
bool
project_empty_zero_dimensional_shape() {
  TBD_Shape bds(0, EMPTY);

  print_constraints(bds, "*** bds ***");

  bds.add_space_dimensions_and_project(3);

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.add_space_dimension_and_project(3) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001103 */
bool
projected_new_coordinates_are_all_zero() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds(0);

  print_constraints(bds, "*** bds ***");

  bds.add_space_dimensions_and_project(4);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B == 0);
  known_result.add_constraint(C == 0);
  known_result.add_constraint(D == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.add_space_dimensions_and_project(4) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001102
    @verifies PPL-SPEC-001103 */
bool
adding_no_dimensions_preserves_interval() {
  Variable A(0);

  TBD_Shape bds1(2);
  bds1.add_constraint(A >= 0);
  bds1.add_constraint(A <= 2);

  TBD_Shape bds2(bds1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  bds1.add_space_dimensions_and_project(0);
  bds1.add_space_dimensions_and_embed(0);

  bool ok = (bds1 == bds2);

  print_constraints(bds1, "*** bds1.add_space_dimensions_and_project(0) ***");
  print_constraints(bds2, "*** bds2.add_space_dimensions_and_embed(0) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001102 */
bool
embed_reduced_shape_and_constrain_new_axis() {
  Variable x(0);
  //Variable y(1);
  Variable z(2);

  Constraint_System cs;
  cs.insert(x <= 2);

  TBD_Shape bds(cs);

  print_constraints(bds, "*** bds ***");

  bds.minimized_constraints();
  bds.add_space_dimensions_and_embed(3);
  bds.add_constraint(z <= 2);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(z <= 2);

  bool ok = check_result(bds, known_result) ;

  print_constraints(bds,
                    "*** bds.add_space_dimensions_and_embed(2) "
                    "and bds.add_constraint(z <= 2) ***");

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
