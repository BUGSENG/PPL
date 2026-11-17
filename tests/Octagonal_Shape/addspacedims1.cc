/* Test Octagonal_Shape::add_space_dimensions_and_embed() and
   Octagonal_Shape::add_space_dimensions_and_project().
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
  @verifies PPL-SPEC-001198
*/
bool
embedding_preserves_a_unary_bound_and_adds_free_coordinates() {
  Variable x(0);
//   Variable y(1);
//   Variable z(2);
  Variable w(3);

  TOctagonal_Shape oc(2);
  oc.add_constraint(x <= 2);

  print_constraints(oc, "*** oc ***");

  oc.add_space_dimensions_and_embed(2);
  oc.add_constraint(w <= 2);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(w <= 2);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc,
                    "*** oc.add_space_dimensions_and_embed(2) "
                    "and oc.add_constraint(w <= 2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001198
*/
bool
embedding_empty_spaces_preserves_emptiness() {
  TOctagonal_Shape oc1(0, EMPTY);
  TOctagonal_Shape oc2(1, EMPTY);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  oc1.add_space_dimensions_and_embed(2);
  oc2.add_space_dimensions_and_embed(1);

  bool ok = (oc1 == oc2);

  print_constraints(oc1, "*** oc1.add_space_dimensions_and_embed(2) ***");
  print_constraints(oc2, "*** oc2.add_space_dimensions_and_embed(1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001199
*/
bool
projection_adds_zero_coordinates_to_a_halfspace() {
  Variable x(0);
  //  Variable y(1);
  Variable z(2);
  Variable w(3);

  TOctagonal_Shape oc(2);
  oc.add_constraint(x <= 2);

  print_constraints(oc, "*** oc ***");

  oc.add_space_dimensions_and_project(2);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(w == 0);
  known_result.add_constraint(z == 0);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.add_space_dimensions_and_project(2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001199
*/
bool
projection_adds_zero_coordinates_to_a_bounded_box() {
  Variable x(0);
  Variable y(1);
  Variable z(2);
  Variable w(3);

  Constraint_System cs;
  cs.insert(x >= 2);
  cs.insert(y >= 2);
  cs.insert(x <= 6);
  cs.insert(y <= 6);

  TOctagonal_Shape oc(cs);

  print_constraints(oc, "*** oc ***");

  oc.add_space_dimensions_and_project(2);

  Octagonal_Shape<mpq_class> known_result(4);
  known_result.add_constraint(z == 0);
  known_result.add_constraint(w == 0);
  known_result.add_constraint(x >= 2);
  known_result.add_constraint(y >= 2);
  known_result.add_constraint(x <= 6);
  known_result.add_constraint(y <= 6);

  bool ok = (Octagonal_Shape<mpq_class>(oc) == known_result);

  print_constraints(oc, "*** oc.add_space_dimensions_and_project(2) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001198
  @verifies PPL-SPEC-001199
*/
bool
adding_no_coordinates_leaves_embedding_and_projection_equal() {
  Variable A(0);

  TOctagonal_Shape oc1(2);
  oc1.add_constraint(A >= 0);
  oc1.add_constraint(A <= 2);

  TOctagonal_Shape oc2(oc1);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  oc1.add_space_dimensions_and_embed(0);
  oc2.add_space_dimensions_and_project(0);

  bool ok = (oc1 == oc2);

  print_constraints(oc1, "*** oc1.add_space_dimensions_and_embed(0) ***");
  print_constraints(oc2, "*** oc2.add_space_dimensions_and_project(0) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001199
*/
bool
projecting_empty_spaces_preserves_emptiness() {
  TOctagonal_Shape oc1(0, EMPTY);
  TOctagonal_Shape oc2(1, EMPTY);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  oc1.add_space_dimensions_and_project(2);
  oc2.add_space_dimensions_and_project(1);

  bool ok = (oc1 == oc2);

  print_constraints(oc1, "*** oc1.add_space_dimensions_and_project(2) ***");
  print_constraints(oc2, "*** oc2.add_space_dimensions_and_project(1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001199
*/
bool
projecting_the_zero_dimensional_universe_creates_the_origin() {
  Variable A(0);

  TOctagonal_Shape oc1(0);
  TOctagonal_Shape oc2(1);
  oc2.add_constraint(A == 0);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  oc1.add_space_dimensions_and_project(2);
  oc2.add_space_dimensions_and_project(1);

  bool ok = (oc1 == oc2);

  print_constraints(oc1, "*** oc1.add_space_dimensions_and_project(2) ***");
  print_constraints(oc2, "*** oc2.add_space_dimensions_and_project(1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001199
*/
bool
successive_projections_preserve_old_free_coordinates() {
  //  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc1(1);
  TOctagonal_Shape oc2(2);
  oc2.add_constraint(B == 0);

  print_constraints(oc1, "*** oc1 ***");
  print_constraints(oc2, "*** oc2 ***");

  oc1.add_space_dimensions_and_project(2);
  oc2.add_space_dimensions_and_project(1);

  bool ok = (oc1 == oc2);

  print_constraints(oc1, "*** oc1.add_space_dimensions_and_project(2) ***");
  print_constraints(oc2, "*** oc2.add_space_dimensions_and_project(1) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(embedding_preserves_a_unary_bound_and_adds_free_coordinates);
  DO_TEST(embedding_empty_spaces_preserves_emptiness);
  DO_TEST(projection_adds_zero_coordinates_to_a_halfspace);
  DO_TEST(projection_adds_zero_coordinates_to_a_bounded_box);
  DO_TEST(adding_no_coordinates_leaves_embedding_and_projection_equal);
  DO_TEST(projecting_empty_spaces_preserves_emptiness);
  DO_TEST(projecting_the_zero_dimensional_universe_creates_the_origin);
  DO_TEST(successive_projections_preserve_old_free_coordinates);
END_MAIN
