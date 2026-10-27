/* Test Polyhedron::is_disjoint_from(const Polyhedron& y).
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
 * @verifies PPL-SPEC-001331
 */
bool
orthogonal_displaced_segments_are_disjoint() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(B == 0);
  ph1.add_constraint(A >= 1);
  ph1.add_constraint(A <= 2);

  C_Polyhedron ph2(2);
  ph2.add_constraint(A == 0);
  ph2.add_constraint(B >= 1);
  ph2.add_constraint(B <= 2);

  bool ok = ph1.is_disjoint_from(ph2);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

C_Polyhedron
half_strip(const Generator& p, const Linear_Expression& e) {
  assert(p.is_point());

  Linear_Expression e1(p.expression());
  e1 += 3*Variable(0);

  Generator_System gs;
  gs.insert(p);
  gs.insert(ray(e));
  gs.insert(point(e1, p.divisor()));
  C_Polyhedron ph(gs);
  return ph;
}

/*!
 * @verifies PPL-SPEC-001331
 */
bool
closed_half_strip_intersects_sloping_cone() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1 = half_strip(point(A + B), B);

  C_Polyhedron ph2(2, EMPTY);
  ph2.add_generator(point(2*A + B));
  ph2.add_generator(point(4*A + 3*B));
  ph2.add_generator(ray(A - B));

  bool disjoint = ph1.is_disjoint_from(ph2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  return !disjoint;
}

/*!
 * @verifies PPL-SPEC-001331
 */
bool
offset_closed_half_strips_touch() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1 = half_strip(point(A + B), B);
  C_Polyhedron ph2 = half_strip(point(4*A + B), B);

  bool disjoint = ph1.is_disjoint_from(ph2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  return !disjoint;
}

/*!
 * @verifies PPL-SPEC-001331
 */
bool
opposite_closed_half_strips_share_boundary() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1 = half_strip(point(A + B), B);
  C_Polyhedron ph2 = half_strip(point(A + B), -B);

  bool disjoint = ph1.is_disjoint_from(ph2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  return !disjoint;
}

/*!
 * @verifies PPL-SPEC-001331
 */
bool
closed_half_strip_meets_cone_at_origin() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1 = half_strip(point(), B);

  C_Polyhedron ph2(2, EMPTY);
  ph2.add_generator(point(2*A - 2*B));
  ph2.add_generator(point(-2*A + 2*B));
  ph2.add_generator(ray(-A - B));

  bool disjoint = ph1.is_disjoint_from(ph2);

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  return !disjoint;
}

} // namespace

BEGIN_MAIN
  DO_TEST(orthogonal_displaced_segments_are_disjoint);
  DO_TEST(closed_half_strip_intersects_sloping_cone);
  DO_TEST(offset_closed_half_strips_touch);
  DO_TEST(opposite_closed_half_strips_share_boundary);
  DO_TEST(closed_half_strip_meets_cone_at_origin);
END_MAIN
