/* Test Polyhedron::generalized_affine_image().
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
 * @verifies PPL-SPEC-001348
 */
bool
relational_lower_image_of_bounded_polygon() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B <= 5);
  ph.add_constraint(A <= B);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(B, GREATER_OR_EQUAL, A+2);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(2*B));
  known_result.add_generator(point(4*A + 6*B));
  known_result.add_generator(ray(B));

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image(B, GREATER_OR_EQUAL, A+2)"
                   " ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 */
bool
negative_denominator_lower_image() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 4);
  ph.add_constraint(B <= 5);
  ph.add_constraint(A <= B);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(B, GREATER_OR_EQUAL, A+2, -2);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(-B));
  known_result.add_generator(point(4*A - 3*B));
  known_result.add_generator(ray(B));

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image(B, GREATER_OR_EQUAL,"
                   " A+2, -2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 */
bool
negative_denominator_self_referential_upper_image() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(2*A <= 3);
  ph.add_constraint(7*A >= 2);
  ph.add_constraint(3*B >= 1);
  ph.add_constraint(2*A >= B);

  print_generators(ph, "*** ph ***");

  ph.generalized_affine_image(B, LESS_OR_EQUAL, A-B+2, -3);

  C_Polyhedron known_result(2, EMPTY);
  known_result.add_generator(point(9*A - B, 6));
  known_result.add_generator(point(2*A - 4*B, 7));
  known_result.add_generator(ray(-B));

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image(B, LESS_OR_EQUAL,"
                   " A-B+2, -3) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 */
bool
generalized_equality_image_matches_affine_image() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A - B >= 0);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(ph);

  ph.generalized_affine_image(A, EQUAL, A + 2);

  known_result.affine_image(A, A + 2);

  bool ok = (ph == known_result);

  print_generators(ph,
                   "*** after ph.generalized_affine_image"
                   "(A, EQUAL, A + 2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
expression_image_forgets_left_side_variables() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point(A + B));
  ph.add_generator(point(3*A + B));
  ph.add_generator(point(A + 3*B));
  ph.add_generator(point(3*A + 3*B));

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(2);
  known_result.add_constraint(A + B >= 1);

  ph.generalized_affine_image(A + B, GREATER_OR_EQUAL, 2*A - B + 2);

  bool ok = (ph == known_result);

  print_generators(ph,
                   "*** after ph.generalized_affine_image"
                   "(A + B, GREATER_OR_EQUAL, 2*A - B + 2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 */
bool
generalized_variable_image_preserves_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  ph1.generalized_affine_image(A, LESS_OR_EQUAL, B + 1);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.generalized_affine_image"
                    "(A, LESS_OR_EQUAL, B + 1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
generalized_expression_image_preserves_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  ph1.generalized_affine_image(A + B, GREATER_OR_EQUAL, A + B + 1);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.generalized_affine_image"
                    "(A + B, GREATER_OR_EQUAL, A + B + 1) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001348
 */
bool
latent_empty_variable_image_remains_empty() {
  Variable A(0);

  C_Polyhedron ph(1);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= -2);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(A, GREATER_OR_EQUAL, A+2);

  C_Polyhedron known_result(1, EMPTY);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image(A, GREATER_OR_EQUAL, A+2)"
                   " ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001350
 */
bool
latent_empty_expression_image_remains_empty() {
  Variable A(0);

  C_Polyhedron ph(1);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= -2);

  print_constraints(ph, "*** ph ***");

  ph.generalized_affine_image(A+1, GREATER_OR_EQUAL, A+2);

  C_Polyhedron known_result(1, EMPTY);

  bool ok = (ph == known_result);

  print_generators(ph, "*** ph after "
                   "ph.generalized_affine_image"
                   "(A+1, GREATER_OR_EQUAL, A+2)"
                   " ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(relational_lower_image_of_bounded_polygon);
  DO_TEST(negative_denominator_lower_image);
  DO_TEST_F8(negative_denominator_self_referential_upper_image);
  DO_TEST(generalized_equality_image_matches_affine_image);
  DO_TEST(expression_image_forgets_left_side_variables);
  DO_TEST(generalized_variable_image_preserves_empty);
  DO_TEST(generalized_expression_image_preserves_empty);
  DO_TEST(latent_empty_variable_image_remains_empty);
  DO_TEST(latent_empty_expression_image_remains_empty);
END_MAIN
