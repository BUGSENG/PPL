/* Test exact NNC hulls at shared faces.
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

bool
subsumes(const NNC_Polyhedron& ph, const Generator& g) {
  return ph.relation_with(g).implies(Poly_Gen_Relation::subsumes());
}

bool
omitted_witness(const NNC_Polyhedron& left, const NNC_Polyhedron& right,
                const NNC_Polyhedron& hull, const Generator& g) {
  return subsumes(hull, g) && !subsumes(left, g) && !subsumes(right, g);
}

bool
check_pair(const NNC_Polyhedron& left, const NNC_Polyhedron& right,
           bool exact, const NNC_Polyhedron& literal_hull) {
  const NNC_Polyhedron saved_left(left), saved_right(right);
  NNC_Polyhedron forward(left), backward(right), ordinary(left);
  const bool forward_exact = forward.upper_bound_assign_if_exact(right);
  const bool backward_exact = backward.upper_bound_assign_if_exact(left);
  ordinary.upper_bound_assign(right);
  const bool ok = forward_exact == exact && backward_exact == exact
    && ordinary == literal_hull
    && forward == (exact ? literal_hull : saved_left)
    && backward == (exact ? literal_hull : saved_right)
    && left == saved_left && right == saved_right
    && forward.OK() && backward.OK() && ordinary.OK()
    && left.OK() && right.OK() && literal_hull.OK();
  if (!ok) {
    print_constraints(forward, "*** forward exact-hull result ***");
    print_constraints(backward, "*** backward exact-hull result ***");
    print_constraints(ordinary, "*** ordinary hull ***");
    print_constraints(literal_hull, "*** independent literal hull ***");
  }
  return ok;
}

NNC_Polyhedron
upper_triangle() {
  const Variable A(0), B(1);
  NNC_Polyhedron ph(2, UNIVERSE);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A + B <= 2);
  return ph;
}

bool
partial_shared_closed_edge_is_inexact() {
  const Variable A(0), B(1);
  const NNC_Polyhedron left = upper_triangle();
  NNC_Polyhedron right(2, UNIVERSE);
  right.add_constraint(A >= 0);
  right.add_constraint(B <= 0);
  right.add_constraint(A - B <= 1);
  NNC_Polyhedron hull(2, UNIVERSE);
  hull.add_constraint(A >= 0);
  hull.add_constraint(A + B <= 2);
  hull.add_constraint(A - 2*B <= 2);
  // (1,-1/2) is the midpoint of (2,0) and (0,-1), but belongs
  // to neither triangle. The literal triangle has precisely those
  // two points and (0,2) as its vertices.
  const Generator gap = point(2*A - B, 2);
  return omitted_witness(left, right, hull, gap)
    && check_pair(left, right, false, hull);
}

bool
full_shared_closed_edge_is_exact() {
  const Variable A(0), B(1);
  const NNC_Polyhedron left = upper_triangle();
  NNC_Polyhedron right(2, UNIVERSE);
  right.add_constraint(A >= 0);
  right.add_constraint(B <= 0);
  right.add_constraint(A - B <= 2);
  NNC_Polyhedron hull(2, UNIVERSE);
  hull.add_constraint(A >= 0);
  hull.add_constraint(A + B <= 2);
  hull.add_constraint(A - B <= 2);
  // Partitioning this literal triangle by the sign of B gives exactly
  // the two operands, including their common closed edge.
  return check_pair(left, right, true, hull);
}

bool
vertex_touching_triangles_are_inexact() {
  const Variable A(0), B(1);
  NNC_Polyhedron left(2, UNIVERSE), right(2, UNIVERSE);
  left.add_constraint(A >= 0);
  left.add_constraint(B >= 0);
  left.add_constraint(A + B <= 1);
  right.add_constraint(A <= 0);
  right.add_constraint(B <= 0);
  right.add_constraint(A + B >= -1);
  NNC_Polyhedron hull(2, UNIVERSE);
  hull.add_constraint(A + B >= -1);
  hull.add_constraint(A + B <= 1);
  hull.add_constraint(A - B >= -1);
  hull.add_constraint(A - B <= 1);
  // The four signed coordinate unit vectors generate this diamond.
  // Their midpoint (1/2,-1/2) lies in neither operand.
  return omitted_witness(left, right, hull, point(A - B, 2))
    && check_pair(left, right, false, hull);
}

NNC_Polyhedron
cube(bool left, bool include_middle) {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron ph(3, UNIVERSE);
  ph.add_constraint(A >= (left ? 0 : 1));
  ph.add_constraint(A <= (left ? 1 : 2));
  if (!include_middle)
    ph.add_constraint(left ? A < 1 : A > 1);
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 1);
  ph.add_constraint(C >= 0);
  ph.add_constraint(C <= 1);
  return ph;
}

NNC_Polyhedron
literal_double_cube() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron ph(3, UNIVERSE);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 2);
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 1);
  ph.add_constraint(C >= 0);
  ph.add_constraint(C <= 1);
  return ph;
}

bool
cube_split_supplies_the_complete_middle_face() {
  // A <= 1 or A > 1 partitions the literal rectangular prism.
  return check_pair(cube(true, true), cube(false, false), true,
                    literal_double_cube());
}

bool
cube_split_omits_the_middle_face() {
  const Variable A(0), B(1), C(2);
  const NNC_Polyhedron left = cube(true, false);
  const NNC_Polyhedron right = cube(false, false);
  const NNC_Polyhedron hull = literal_double_cube();
  // The missing (1,1/2,1/2) lies halfway between the interior points
  // (1/2,1/2,1/2) and (3/2,1/2,1/2).
  return omitted_witness(left, right, hull, point(2*A + B + C, 2))
    && check_pair(left, right, false, hull);
}

NNC_Polyhedron
open_facet_tetrahedron() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron ph(3, UNIVERSE);
  ph.add_constraint(A > 0);
  ph.add_constraint(B >= 0);
  ph.add_constraint(C >= 0);
  ph.add_constraint(A + B + C <= 1);
  return ph;
}

NNC_Polyhedron
literal_closed_tetrahedron() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron ph(3, UNIVERSE);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);
  ph.add_constraint(C >= 0);
  ph.add_constraint(A + B + C <= 1);
  return ph;
}

bool
complete_facet_closes_the_tetrahedron() {
  const Variable A(0);
  NNC_Polyhedron facet = literal_closed_tetrahedron();
  facet.add_constraint(A == 0);
  return check_pair(open_facet_tetrahedron(), facet, true,
                    literal_closed_tetrahedron());
}

bool
facet_edge_does_not_close_the_tetrahedron_exactly() {
  const Variable A(0), B(1), C(2);
  const NNC_Polyhedron left = open_facet_tetrahedron();
  NNC_Polyhedron edge(3, UNIVERSE);
  edge.add_constraint(A == 0);
  edge.add_constraint(C == 0);
  edge.add_constraint(B >= 0);
  edge.add_constraint(B <= 1);
  NNC_Polyhedron hull = literal_closed_tetrahedron();
  hull.add_constraint(C < 1);
  // The included vertices are 0,A,B; C is a closure vertex. Thus the
  // least NNC hull is the literal tetrahedron minus the C vertex.
  // Its facet point (0,1/3,1/3) is absent from the operands.
  return omitted_witness(left, edge, hull, point(B + C, 3))
    && check_pair(left, edge, false, hull);
}

bool
facet_interior_point_does_not_complete_the_facet() {
  const Variable A(0), B(1), C(2);
  const NNC_Polyhedron left = open_facet_tetrahedron();
  NNC_Polyhedron one_point(3, EMPTY);
  one_point.add_generator(point(B + C, 3));
  NNC_Polyhedron hull = literal_closed_tetrahedron();
  hull.add_constraint(A + B > 0);
  hull.add_constraint(A + C > 0);
  hull.add_constraint(B + C < 1);
  // On A=0 these three strict inequalities select the relative
  // interior of the missing facet; the lone supplied point cannot
  // supply its other points, such as (0,1/4,1/4).
  return omitted_witness(left, one_point, hull, point(B + C, 4))
    && check_pair(left, one_point, false, hull);
}

} // namespace

BEGIN_MAIN
  DO_TEST(partial_shared_closed_edge_is_inexact);
  DO_TEST(full_shared_closed_edge_is_exact);
  DO_TEST(vertex_touching_triangles_are_inexact);
  DO_TEST(cube_split_supplies_the_complete_middle_face);
  DO_TEST(cube_split_omits_the_middle_face);
  DO_TEST(complete_facet_closes_the_tetrahedron);
  DO_TEST(facet_edge_does_not_close_the_tetrahedron_exactly);
  DO_TEST(facet_interior_point_does_not_complete_the_facet);
END_MAIN
