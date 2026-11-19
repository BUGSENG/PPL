/* Test exact NNC hulls at shared faces.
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

/* @verifies PPL-SPEC-001342 */
template <typename Domain>
bool
subsumes(const Domain& ph, const Generator& g) {
  return ph.relation_with(g).implies(Poly_Gen_Relation::subsumes());
}

/* @verifies PPL-SPEC-001342 */
template <typename Domain>
bool
omitted_witness(const Domain& left, const Domain& right, const Domain& hull,
                const Generator& g) {
  return subsumes(hull, g) && !subsumes(left, g) && !subsumes(right, g);
}

/*!
 * @verifies PPL-SPEC-001342
 */
template <typename Domain>
bool
check_pair(const Domain& left, const Domain& right, bool exact,
           const Domain& literal_hull) {
  const Domain saved_left(left), saved_right(right);
  Domain forward(left), backward(right), ordinary(left);
  const bool forward_exact = forward.upper_bound_assign_if_exact(right);
  const bool backward_exact = backward.upper_bound_assign_if_exact(left);
  ordinary.upper_bound_assign(right);
  const bool ok = forward_exact == exact && backward_exact == exact &&
                  ordinary == literal_hull &&
                  forward == (exact ? literal_hull : saved_left) &&
                  backward == (exact ? literal_hull : saved_right) &&
                  left == saved_left && right == saved_right &&
                  forward.OK() && backward.OK() && ordinary.OK() &&
                  left.OK() && right.OK() && literal_hull.OK();
  if (!ok) {
    print_constraints(forward, "*** forward exact-hull result ***");
    print_constraints(backward, "*** backward exact-hull result ***");
    print_constraints(ordinary, "*** ordinary hull ***");
    print_constraints(literal_hull, "*** independent literal hull ***");
  }
  return ok;
}

/* @verifies PPL-SPEC-001342 */
NNC_Polyhedron
upper_triangle() {
  const Variable A(0), B(1);
  NNC_Polyhedron ph(2, UNIVERSE);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);
  ph.add_constraint(A + B <= 2);
  return ph;
}

/*!
  \brief Check partial shared closed edge is inexact.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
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
  hull.add_constraint(A - 2 * B <= 2);
  // (1,-1/2) is the midpoint of (2,0) and (0,-1), but belongs
  // to neither triangle. The literal triangle has precisely those
  // two points and (0,2) as its vertices.
  const Generator gap = point(2 * A - B, 2);
  return omitted_witness(left, right, hull, gap) &&
         check_pair(left, right, false, hull);
}

/*!
  \brief Check full shared closed edge is exact.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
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

/*!
  \brief Check vertex touching triangles are inexact.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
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
  return omitted_witness(left, right, hull, point(A - B, 2)) &&
         check_pair(left, right, false, hull);
}

/* @verifies PPL-SPEC-001342 */
NNC_Polyhedron
cube(bool left, bool include_middle) {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron ph(3, UNIVERSE);
  ph.add_constraint(A >= (left ? 0 : 1));
  ph.add_constraint(A <= (left ? 1 : 2));
  if (!include_middle) {
    ph.add_constraint(left ? A < 1 : A > 1);
  }
  ph.add_constraint(B >= 0);
  ph.add_constraint(B <= 1);
  ph.add_constraint(C >= 0);
  ph.add_constraint(C <= 1);
  return ph;
}

/* @verifies PPL-SPEC-001342 */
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

/*!
  \brief Check cube split supplies the complete middle face.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
cube_split_supplies_the_complete_middle_face() {
  // A <= 1 or A > 1 partitions the literal rectangular prism.
  return check_pair(cube(true, true), cube(false, false), true,
                    literal_double_cube());
}

/*!
  \brief Check cube split omits the middle face.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
cube_split_omits_the_middle_face() {
  const Variable A(0), B(1), C(2);
  const NNC_Polyhedron left = cube(true, false);
  const NNC_Polyhedron right = cube(false, false);
  const NNC_Polyhedron hull = literal_double_cube();
  // The missing (1,1/2,1/2) lies halfway between the interior points
  // (1/2,1/2,1/2) and (3/2,1/2,1/2).
  return omitted_witness(left, right, hull, point(2 * A + B + C, 2)) &&
         check_pair(left, right, false, hull);
}

/* @verifies PPL-SPEC-001342 */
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

/* @verifies PPL-SPEC-001342 */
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

/*!
  \brief Check complete facet closes the tetrahedron.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
complete_facet_closes_the_tetrahedron() {
  const Variable A(0);
  NNC_Polyhedron facet = literal_closed_tetrahedron();
  facet.add_constraint(A == 0);
  return check_pair(open_facet_tetrahedron(), facet, true,
                    literal_closed_tetrahedron());
}

/*!
  \brief Check facet edge does not close the tetrahedron exactly.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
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
  return omitted_witness(left, edge, hull, point(B + C, 3)) &&
         check_pair(left, edge, false, hull);
}

/*!
  \brief Check facet interior point does not complete the facet.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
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
  return omitted_witness(left, one_point, hull, point(B + C, 4)) &&
         check_pair(left, one_point, false, hull);
}

/*!
  \brief Check closed unbounded wedges partition the quadrant.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
closed_unbounded_wedges_partition_the_quadrant() {
  const Variable A(0), B(1);
  NNC_Polyhedron left(2), right(2), hull(2);
  left.add_constraint(A >= 0);
  left.add_constraint(B >= A);
  right.add_constraint(B >= 0);
  right.add_constraint(A >= B);
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  // Comparing A and B partitions the quadrant, including the seam.
  return check_pair(left, right, true, hull);
}

/*!
  \brief Check open unbounded wedges omit the positive diagonal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
open_unbounded_wedges_omit_the_positive_diagonal() {
  const Variable A(0), B(1);
  NNC_Polyhedron left(2), right(2), hull(2);
  left.add_constraint(A >= 0);
  left.add_constraint(B > A);
  right.add_constraint(B >= 0);
  right.add_constraint(A > B);
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  hull.add_constraint(A + B > 0);
  // Positive coordinate axes generate this hull; the origin is absent.
  // The midpoint (1,1) of (0,2) and (2,0) is missing from the union.
  return omitted_witness(left, right, hull, point(A + B)) &&
         check_pair(left, right, false, hull);
}

/*!
  \brief Check transverse affine planes have inexact universe hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
transverse_affine_planes_have_inexact_universe_hull() {
  const Variable A(0), B(1);
  NNC_Polyhedron left(3), right(3), hull(3);
  left.add_constraint(A == 0);
  right.add_constraint(B == 0);
  // Every (a,b,c) is the midpoint of (0,2b,2c) and (2a,0,0).
  // In particular (1,1,0) lies in the hull but in neither plane.
  return omitted_witness(left, right, hull, point(A + B)) &&
         check_pair(left, right, false, hull);
}

/*!
  \brief Check parallel one sided rays have inexact halfstrip hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
parallel_one_sided_rays_have_inexact_halfstrip_hull() {
  const Variable A(0), B(1);
  NNC_Polyhedron left(2), right(2), hull(2);
  left.add_constraint(A >= 0);
  left.add_constraint(B == 0);
  right.add_constraint(A >= 0);
  right.add_constraint(B == 1);
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  hull.add_constraint(B <= 1);
  // The hull has two endpoint vertices and the shared positive A ray.
  return omitted_witness(left, right, hull, point(B, 2)) &&
         check_pair(left, right, false, hull);
}

/*!
  \brief Check complete unbounded boundary ray makes the hull exact.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
complete_unbounded_boundary_ray_makes_the_hull_exact() {
  const Variable A(0), B(1);
  NNC_Polyhedron left(2), right(2), hull(2);
  left.add_constraint(A >= 0);
  left.add_constraint(B > 0);
  left.add_constraint(B <= 1);
  right.add_constraint(A >= 0);
  right.add_constraint(B == 0);
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  hull.add_constraint(B <= 1);
  // The bottom boundary ray completes the closed halfstrip.
  return check_pair(left, right, true, hull);
}

/*!
  \brief Check partial unbounded boundary ray is not an exact nnc hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
partial_unbounded_boundary_ray_is_not_an_exact_nnc_hull() {
  const Variable A(0), B(1);
  NNC_Polyhedron left(2), right(2), hull(2);
  left.add_constraint(A >= 0);
  left.add_constraint(B > 0);
  left.add_constraint(B <= 1);
  right.add_constraint(A >= 1);
  right.add_constraint(B == 0);
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  hull.add_constraint(B <= 1);
  hull.add_constraint(A + B > 0);
  // The union is convex, but no finite conjunction of strict/non-strict
  // linear inequalities retains precisely its partial bottom boundary.
  // A valid strict inequality has a nonnegative limit at the origin
  // and is positive at (1,0). Its A coefficient is nonnegative, so it
  // is positive at every (a,0) with a>0. Thus the hull adds (1/2,0).
  return omitted_witness(left, right, hull, point(A, 2)) &&
         check_pair(left, right, false, hull);
}

/*!
  \brief Check positive axis completes the punctured quadrant.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
positive_axis_completes_the_punctured_quadrant() {
  const Variable A(0), B(1);
  NNC_Polyhedron left(2), right(2), hull(2);
  left.add_constraint(A > 0);
  left.add_constraint(B >= 0);
  right.add_constraint(A == 0);
  right.add_constraint(B > 0);
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  hull.add_constraint(A + B > 0);
  // A>0 or A=0 partitions the nonzero quadrant, including its two rays.
  return check_pair(left, right, true, hull);
}

/*!
  \brief Check complementary relative halfplanes complete an affine plane.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
complementary_relative_halfplanes_complete_an_affine_plane() {
  const Variable A(0), B(1), C(2);
  NNC_Polyhedron left(3), right(3), hull(3);
  left.add_constraint(C == A + B);
  left.add_constraint(A - B <= 1);
  right.add_constraint(C == A + B);
  right.add_constraint(A - B > 1);
  hull.add_constraint(C == A + B);
  // A-B<=1 or A-B>1 partitions this rank-two affine subspace.
  return check_pair(left, right, true, hull);
}

/*!
  \brief Check quadrant and extending boundary ray have inexact halfplane
  hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
quadrant_and_extending_boundary_ray_have_inexact_halfplane_hull() {
  const Variable A(0), B(1);
  NNC_Polyhedron quadrant(2), boundary(2), hull(2);
  quadrant.add_constraint(A >= 0);
  quadrant.add_constraint(B >= 0);
  boundary.add_constraint(A <= 1);
  boundary.add_constraint(B == 0);
  hull.add_constraint(B >= 0);
  // (-1,1) is the midpoint of the included points (-2,0) and (0,2).
  // The opposite horizontal recession directions and the positive
  // vertical ray generate the complete upper halfplane as the hull.
  return subsumes(boundary, point(-2 * A)) &&
         subsumes(quadrant, point(2 * B)) &&
         omitted_witness(quadrant, boundary, hull, point(-A + B)) &&
         check_pair(quadrant, boundary, false, hull);
}

/*!
  \brief Check quadrant and boundary line have inexact halfplane hull.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
quadrant_and_boundary_line_have_inexact_halfplane_hull() {
  const Variable A(0), B(1);
  Generator_System quadrant_gs, boundary_gs;
  quadrant_gs.insert(point());
  quadrant_gs.insert(ray(A));
  quadrant_gs.insert(ray(B));
  boundary_gs.insert(point());
  boundary_gs.insert(line(A));
  boundary_gs.set_space_dimension(2);
  const NNC_Polyhedron quadrant(quadrant_gs), boundary(boundary_gs);
  NNC_Polyhedron hull(2);
  hull.add_constraint(B >= 0);
  // Adding the full horizontal line to the quadrant allows every A
  // at every nonnegative B. Their union still omits (-1,1).
  return subsumes(boundary, point(-2 * A)) &&
         subsumes(quadrant, point(2 * B)) &&
         omitted_witness(quadrant, boundary, hull, point(-A + B)) &&
         check_pair(quadrant, boundary, false, hull);
}

/*!
  \brief Check shared lineality preserves the missing recession wedge.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
shared_lineality_preserves_the_missing_recession_wedge() {
  const Variable A(0), B(1), C(2);
  Generator_System quadrant_gs, boundary_gs;
  quadrant_gs.insert(point());
  quadrant_gs.insert(ray(A));
  quadrant_gs.insert(ray(B));
  quadrant_gs.insert(line(C));
  boundary_gs.insert(point(A));
  boundary_gs.insert(ray(-A));
  boundary_gs.insert(line(C));
  const NNC_Polyhedron quadrant(quadrant_gs), boundary(boundary_gs);
  NNC_Polyhedron hull(3);
  hull.add_constraint(B >= 0);
  // This is the preceding two-dimensional union times a free C axis.
  // A shared line does not fill the missing (-1,1,3), although the hull
  // contains it as the midpoint of (-2,0,6) and (0,2,0).
  return subsumes(boundary, point(-2 * A + 6 * C)) &&
         subsumes(quadrant, point(2 * B)) &&
         omitted_witness(quadrant, boundary, hull, point(-A + B + 3 * C)) &&
         check_pair(quadrant, boundary, false, hull);
}

/*!
  \brief Check bounded boundary segment cannot complete an open quadrant.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
bounded_boundary_segment_cannot_complete_an_open_quadrant() {
  const Variable A(0), B(1);
  NNC_Polyhedron interior(2), segment(2), hull(2);
  interior.add_constraint(A > 0);
  interior.add_constraint(B >= 0);
  segment.add_constraint(A == 0);
  segment.add_constraint(B >= 0);
  segment.add_constraint(B <= 1);
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  // The union is convex: a combination using the interior has A>0,
  // and combinations entirely in the segment stay in that segment.
  // Nevertheless its least NNC hull is the closed quadrant. An inequality
  // valid on the open quadrant has nonnegative A and B coefficients;
  // validity at the origin makes its constant nonnegative too. It therefore
  // cannot exclude (0,2). A strict inequality also valid at the origin
  // has a positive constant, so cannot exclude that point either.
  return omitted_witness(interior, segment, hull, point(2 * B)) &&
         check_pair(interior, segment, false, hull);
}

/*!
  \brief Check boundary origin cannot complete an open quadrant.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
boundary_origin_cannot_complete_an_open_quadrant() {
  const Variable A(0), B(1);
  NNC_Polyhedron interior(2), origin(2, EMPTY), hull(2);
  interior.add_constraint(A > 0);
  interior.add_constraint(B >= 0);
  origin.add_generator(point());
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  // Even the single origin makes every valid strict inequality positive
  // there; no such inequality can cut off another positive point on the
  // vertical axis while retaining the whole open quadrant.
  return omitted_witness(interior, origin, hull, point(B)) &&
         check_pair(interior, origin, false, hull);
}

/*!
  \brief Check complete closed boundary ray completes the open quadrant.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
complete_closed_boundary_ray_completes_the_open_quadrant() {
  const Variable A(0), B(1);
  NNC_Polyhedron interior(2), boundary(2), hull(2);
  interior.add_constraint(A > 0);
  interior.add_constraint(B >= 0);
  boundary.add_constraint(A == 0);
  boundary.add_constraint(B >= 0);
  hull.add_constraint(A >= 0);
  hull.add_constraint(B >= 0);
  // A>0 and A=0 partition the entire closed quadrant, including its origin.
  return check_pair(interior, boundary, true, hull);
}

/*!
  \brief Check closed exact hull rejects an extending lower rank operand.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001342
*/
bool
closed_exact_hull_rejects_an_extending_lower_rank_operand() {
  const Variable A(0), B(1);
  C_Polyhedron quadrant(2), boundary_ray(2), boundary_line(2), hull(2);
  quadrant.add_constraint(A >= 0);
  quadrant.add_constraint(B >= 0);
  boundary_ray.add_constraint(A <= 1);
  boundary_ray.add_constraint(B == 0);
  boundary_line.add_constraint(B == 0);
  hull.add_constraint(B >= 0);
  // The full-dimensional operand has no equality; the second operand's
  // equality B=0 excludes the quadrant. The same midpoint disproves
  // convexity with either a leftward boundary ray or a whole line.
  return subsumes(quadrant, point(2 * B)) &&
         subsumes(boundary_ray, point(-2 * A)) &&
         subsumes(boundary_line, point(-2 * A)) &&
         omitted_witness(quadrant, boundary_ray, hull, point(-A + B)) &&
         omitted_witness(quadrant, boundary_line, hull, point(-A + B)) &&
         check_pair(quadrant, boundary_ray, false, hull) &&
         check_pair(quadrant, boundary_line, false, hull);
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
DO_TEST(closed_unbounded_wedges_partition_the_quadrant);
DO_TEST(open_unbounded_wedges_omit_the_positive_diagonal);
DO_TEST(transverse_affine_planes_have_inexact_universe_hull);
DO_TEST(parallel_one_sided_rays_have_inexact_halfstrip_hull);
DO_TEST(complete_unbounded_boundary_ray_makes_the_hull_exact);
DO_TEST(partial_unbounded_boundary_ray_is_not_an_exact_nnc_hull);
DO_TEST(positive_axis_completes_the_punctured_quadrant);
DO_TEST(complementary_relative_halfplanes_complete_an_affine_plane);
DO_TEST(quadrant_and_extending_boundary_ray_have_inexact_halfplane_hull);
DO_TEST(quadrant_and_boundary_line_have_inexact_halfplane_hull);
DO_TEST(shared_lineality_preserves_the_missing_recession_wedge);
DO_TEST(bounded_boundary_segment_cannot_complete_an_open_quadrant);
DO_TEST(boundary_origin_cannot_complete_an_open_quadrant);
DO_TEST(complete_closed_boundary_ray_completes_the_open_quadrant);
DO_TEST(closed_exact_hull_rejects_an_extending_lower_rank_operand);
END_MAIN
