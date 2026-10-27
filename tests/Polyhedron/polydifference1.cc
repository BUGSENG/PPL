/* Test Polyhedron::difference_assign().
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
 * @verifies PPL-SPEC-001343
 */
bool
triangle_difference_keeps_lower_trapezoid() {
  Variable x(0);
  Variable y(1);

  Generator_System gs1;
  gs1.insert(point(0*x + 0*y));
  gs1.insert(point(4*x + 0*y));
  gs1.insert(point(2*x + 2*y));

  C_Polyhedron ph1(gs1);

  print_generators(ph1, "*** ph1 ***");

  Generator_System gs2;
  gs2.insert(point(0*x + 3*y));
  gs2.insert(point(4*x + 3*y));
  gs2.insert(point(2*x + 1*y));

  C_Polyhedron ph2(gs2);

  print_generators(ph2, "*** ph2 ***");

  C_Polyhedron computed_result = ph1;

  computed_result.difference_assign(ph2);

  Generator_System gs_known_result;
  gs_known_result.insert(point());
  gs_known_result.insert(point(3*x + 3*y, 2));
  gs_known_result.insert(point(4*x));
  gs_known_result.insert(point(5*x + 3*y, 2));

  C_Polyhedron known_result(gs_known_result);

  C_Polyhedron ph3(2);
  ph3.add_constraint(2*y >= 3);

  known_result.difference_assign(ph3);

  bool ok = (computed_result == known_result);

  print_generators(computed_result, "*** after difference_assign ***");
  print_generators(known_result, "*** known_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
zero_dimensional_universe_minus_itself_is_empty() {
  C_Polyhedron ph1;
  C_Polyhedron ph2;

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  Constraint_System cs;
  cs.insert(Linear_Expression(-4) >= 0);
  C_Polyhedron known_result(cs);

  ph1.difference_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.difference_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
segment_minus_universe_is_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A <= 2);
  ph1.add_constraint(B == 0);

  C_Polyhedron ph2(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A <= 2);
  ph1.add_constraint(B >= 0);
  ph1.add_constraint(B <= 2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(2, EMPTY);

  ph1.difference_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.difference_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
closed_interval_minus_interior_point_keeps_convex_hull() {
  Variable A(0);

  C_Polyhedron ph1(1);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A <= 7);
  C_Polyhedron ph2(1);
  ph2.add_constraint(A == 5);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  ph1.difference_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.difference_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
empty_minus_diagonal_line_is_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);
  C_Polyhedron ph2(2);
  ph2.add_constraint(A == B);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  ph1.difference_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.difference_assign(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001343
 */
bool
affine_line_minus_empty_is_unchanged() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A + B == 0);
  C_Polyhedron ph2(2, EMPTY);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  C_Polyhedron known_result(ph1);

  ph1.difference_assign(ph2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.difference_assign(ph2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(triangle_difference_keeps_lower_trapezoid);
  DO_TEST(zero_dimensional_universe_minus_itself_is_empty);
  DO_TEST(segment_minus_universe_is_empty);
  DO_TEST(closed_interval_minus_interior_point_keeps_convex_hull);
  DO_TEST(empty_minus_diagonal_line_is_empty);
  DO_TEST(affine_line_minus_empty_is_unchanged);
END_MAIN
