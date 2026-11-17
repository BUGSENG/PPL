/* Test Pointset_Powerset<PH>::difference_assign().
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
#include <utility>
#include <initializer_list>

namespace {

// Powerset of C polyhedra: difference_assign().
/*!
 * @verifies PPL-SPEC-001411
 */
bool
universe_minus_unit_square_output_smoke() {
  Variable x(0);
  Variable y(1);
  Pointset_Powerset<C_Polyhedron> c_ps1(2, UNIVERSE);

  Pointset_Powerset<C_Polyhedron> c_ps2(2);
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(y >= 0);
  cs.insert(y <= 1);
  c_ps2.add_constraints(cs);

  using namespace IO_Operators;
  c_ps1.difference_assign(c_ps2);

  nout << c_ps1 << endl;

  return true;
}

// Powerset of C polyhedra: difference_assign().
/*!
 * @verifies PPL-SPEC-001411
 */
bool
repeated_unit_square_complement_output_smoke() {
  Variable x(0);
  Variable y(1);
  Pointset_Powerset<C_Polyhedron> c_ps1(2, UNIVERSE);

  Pointset_Powerset<C_Polyhedron> c_ps2(2);
  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  cs.insert(y >= 0);
  cs.insert(y <= 1);
  c_ps2.add_constraints(cs);

  using namespace IO_Operators;
  c_ps1.difference_assign(c_ps2);

  nout << c_ps1 << endl;

  return true;
}

// Creating a rectangle.
/*!
  @verifies PPL-SPEC-001411
*/
C_Polyhedron
aux_cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union(int lx, int ly, int dx, int dy) {
  Variable x(0);
  Variable y(1);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point((lx+0*dx)*x + (ly+0*dy)*y));
  ph.add_generator(point((lx+1*dx)*x + (ly+0*dy)*y));
  ph.add_generator(point((lx+1*dx)*x + (ly+1*dy)*y));
  ph.add_generator(point((lx+0*dx)*x + (ly+1*dy)*y));
  return ph;
}

// Powerset of C polyhedra: difference_assign(), meet_assign,
// upper_bound_assign() and pairwise_reduce().
/*!
 * @verifies PPL-SPEC-001411
 */
bool
cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union() {
  Pointset_Powerset<C_Polyhedron> cross(2, EMPTY);
  cross.add_disjunct(aux_cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union(0, 3, 9, 3));
  cross.add_disjunct(aux_cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union(3, 0, 3, 9));

  using namespace IO_Operators;
  nout << "cross = " << cross << endl;

  Pointset_Powerset<C_Polyhedron> squares(2, EMPTY);
  squares.add_disjunct(aux_cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union(1, 4, 1, 1));
  squares.add_disjunct(aux_cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union(4, 4, 1, 1));
  squares.add_disjunct(aux_cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union(7, 4, 1, 1));
  squares.add_disjunct(aux_cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union(4, 1, 1, 1));
  squares.add_disjunct(aux_cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union(4, 7, 1, 1));

  nout << "squares = " << squares << endl;

  Pointset_Powerset<C_Polyhedron> difference = cross;
  difference.difference_assign(squares);

  nout << "cross - squares = " << difference << endl;

  Pointset_Powerset<C_Polyhedron> intersection = difference;
  intersection.meet_assign(squares);

  nout << "(cross - squares) inters squares = " << intersection << endl;

  // When using Pointset_Powerset<NNC_Polyhedron>, intersection will be
  // empty.  When using Pointset_Powerset<C_Polyhedron>,
  // intersection will consist of objects of affine dimension at most 1.
  bool ok1 = true;
  for (const auto& disjunct : std::as_const(intersection))
    if (disjunct.pointset().affine_dimension() > 1) {
      nout << "intersection contains " << disjunct.pointset() << "," << endl
           << "which is of affine dimension greater than 1" << endl;
      ok1 = false;
    }

  Pointset_Powerset<C_Polyhedron> re_union = difference;
  re_union.upper_bound_assign(squares);

  nout << "(cross - squares) union squares = " << re_union << endl;
  re_union.pairwise_reduce();
  nout << "<Above union pairwise reduced>  = " << re_union << endl;

  bool ok2 = re_union.geometrically_equals(cross);

  if (!ok2)
    nout << "Union does not give back the original!" << endl;

  return ok1 && ok2;
}


/*!
  @verifies PPL-SPEC-001411
*/
using NNC_Powerset = Pointset_Powerset<NNC_Polyhedron>;

/*!
  @verifies PPL-SPEC-001411
*/
NNC_Polyhedron
literal_interval(int lower, int upper, int denominator,
                 bool open_lower = false, bool open_upper = false) {
  const Variable A(0);
  NNC_Polyhedron result(1);
  result.add_constraint(open_lower ? denominator*A > lower
                                  : denominator*A >= lower);
  result.add_constraint(open_upper ? denominator*A < upper
                                  : denominator*A <= upper);
  return result;
}

/*!
  @verifies PPL-SPEC-001411
*/
bool
check_nnc_difference(const NNC_Powerset& source, const NNC_Powerset& cuts,
                     const NNC_Powerset& expected) {
  const NNC_Powerset saved_cuts(cuts);
  NNC_Powerset actual(source);
  actual.difference_assign(cuts);
  NNC_Powerset restored(actual);
  restored.upper_bound_assign(cuts);
  restored.intersection_assign(source);
  return actual.geometrically_equals(expected)
    && actual.is_disjoint_from(cuts) && source.geometrically_covers(actual)
    && restored.geometrically_equals(source)
    && cuts.geometrically_equals(saved_cuts) && actual.OK() && cuts.OK();
}

/*!
  @verifies PPL-SPEC-001411
*/
bool
open_rational_cut_keeps_both_cut_endpoints() {
  const NNC_Powerset source(literal_interval(1, 7, 3));
  const NNC_Powerset cuts(literal_interval(2, 5, 3, true, true));
  NNC_Powerset expected(1, EMPTY);
  expected.add_disjunct(literal_interval(1, 2, 3));
  expected.add_disjunct(literal_interval(5, 7, 3));
  return check_nnc_difference(source, cuts, expected);
}

/*!
  @verifies PPL-SPEC-001411
*/
bool
closed_rational_cut_removes_both_cut_endpoints() {
  const NNC_Powerset source(literal_interval(1, 7, 3));
  const NNC_Powerset cuts(literal_interval(2, 5, 3));
  NNC_Powerset expected(1, EMPTY);
  expected.add_disjunct(literal_interval(1, 2, 3, false, true));
  expected.add_disjunct(literal_interval(5, 7, 3, true, false));
  return check_nnc_difference(source, cuts, expected);
}

/*!
  @verifies PPL-SPEC-001411
*/
bool
successive_overlapping_cuts_have_literal_residues() {
  const NNC_Powerset source(literal_interval(0, 5, 1));
  NNC_Powerset cuts(1, EMPTY);
  cuts.add_disjunct(literal_interval(1, 3, 1, true, true));
  cuts.add_disjunct(literal_interval(2, 4, 1));
  NNC_Powerset expected(1, EMPTY);
  expected.add_disjunct(literal_interval(0, 1, 1));
  expected.add_disjunct(literal_interval(4, 5, 1, true, false));
  return check_nnc_difference(source, cuts, expected);
}

/*!
  @verifies PPL-SPEC-001411
*/
bool
affine_hyperplane_cut_yields_two_strict_halfspaces() {
  const Variable A(0), B(1);
  const NNC_Powerset source(2);
  NNC_Polyhedron plane(2);
  plane.add_constraint(3*A - 2*B == 1);
  const NNC_Powerset cuts(plane);
  NNC_Polyhedron positive(2), negative(2);
  positive.add_constraint(3*A - 2*B > 1);
  negative.add_constraint(3*A - 2*B < 1);
  NNC_Powerset expected(2, EMPTY);
  expected.add_disjunct(positive);
  expected.add_disjunct(negative);
  return check_nnc_difference(source, cuts, expected);
}

/*!
  @verifies PPL-SPEC-001411
*/
bool
triangle_corner_cut_distinguishes_strictness() {
  const Variable A(0), B(1);
  Generator_System triangle_gs;
  triangle_gs.insert(point(0*A + 0*B));
  triangle_gs.insert(point(3*A));
  triangle_gs.insert(point(3*B));
  const NNC_Polyhedron triangle(triangle_gs);
  const NNC_Powerset source(triangle);
  NNC_Polyhedron closed_corner(2);
  closed_corner.add_constraint(A + B <= 1);
  NNC_Polyhedron open_corner(2);
  open_corner.add_constraint(A + B < 1);
  NNC_Polyhedron strict_band(2), closed_band(2);
  strict_band.add_constraint(A >= 0);
  strict_band.add_constraint(B >= 0);
  strict_band.add_constraint(A + B <= 3);
  strict_band.add_constraint(A + B > 1);
  closed_band.add_constraint(A >= 0);
  closed_band.add_constraint(B >= 0);
  closed_band.add_constraint(A + B <= 3);
  closed_band.add_constraint(A + B >= 1);
  return check_nnc_difference(source, NNC_Powerset(closed_corner),
                              NNC_Powerset(strict_band))
    && check_nnc_difference(source, NNC_Powerset(open_corner),
                            NNC_Powerset(closed_band));
}

/*!
 * @verifies PPL-SPEC-001411
 */
bool
closed_versus_nnc_removed_rectangle_edge() {
  const Variable A(0), B(1);
  C_Polyhedron square(2);
  square.add_constraint(A >= 0);
  square.add_constraint(A <= 1);
  square.add_constraint(B >= 0);
  square.add_constraint(B <= 1);
  C_Polyhedron edge(2);
  edge.add_constraint(A >= 0);
  edge.add_constraint(A <= 1);
  edge.add_constraint(B == 1);
  Pointset_Powerset<C_Polyhedron> closed_actual(square);
  const Pointset_Powerset<C_Polyhedron> closed_cut(edge), closed_expected(square);
  closed_actual.difference_assign(closed_cut);
  const bool closure_ok = closed_actual.geometrically_equals(closed_expected)
    && closed_actual.OK();
  NNC_Polyhedron nnc_expected(2);
  nnc_expected.add_constraint(A >= 0);
  nnc_expected.add_constraint(A <= 1);
  nnc_expected.add_constraint(B >= 0);
  nnc_expected.add_constraint(B < 1);
  return closure_ok
    && check_nnc_difference(NNC_Powerset(NNC_Polyhedron(square)),
                            NNC_Powerset(NNC_Polyhedron(edge)),
                            NNC_Powerset(nnc_expected));
}

/*!
  @verifies PPL-SPEC-001411
*/
bool
two_affine_segments_minus_common_open_strip() {
  const Variable A(0), B(1);
  NNC_Powerset source(2, EMPTY), expected(2, EMPTY);
  for (const int height : {-1, 1}) {
    NNC_Polyhedron segment(2);
    segment.add_constraint(A >= 0);
    segment.add_constraint(A <= 2);
    segment.add_constraint(2*B == height);
    source.add_disjunct(segment);
    NNC_Polyhedron left(2), right(2);
    left.add_constraint(A >= 0);
    left.add_constraint(2*A <= 1);
    left.add_constraint(2*B == height);
    right.add_constraint(2*A >= 3);
    right.add_constraint(A <= 2);
    right.add_constraint(2*B == height);
    expected.add_disjunct(left);
    expected.add_disjunct(right);
  }
  NNC_Polyhedron strip(2);
  strip.add_constraint(2*A > 1);
  strip.add_constraint(2*A < 3);
  return check_nnc_difference(source, NNC_Powerset(strip), expected);
}

// Removing the union of the coordinate axes from the plane leaves the
// four open quadrants. This requires successive equality partitions.
/*!
  @verifies PPL-SPEC-001411
*/
bool
two_equality_cuts_leave_four_strict_quadrants() {
  const Variable A(0), B(1);
  const NNC_Powerset source(2);
  NNC_Polyhedron horizontal(2), vertical(2);
  horizontal.add_constraint(B == 0);
  vertical.add_constraint(A == 0);
  NNC_Powerset cuts(horizontal);
  cuts.add_disjunct(vertical);
  NNC_Powerset expected(2, EMPTY);
  for (const int sa : {-1, 1}) {
    for (const int sb : {-1, 1}) {
      NNC_Polyhedron quadrant(2);
      quadrant.add_constraint(sa*A > 0);
      quadrant.add_constraint(sb*B > 0);
      expected.add_disjunct(quadrant);
    }
  }
  return check_nnc_difference(source, cuts, expected);
}

// A=B=C has codimension two. The first nonzero element of (A-B,B-C)
// gives a disjoint literal partition of its complement in three dimensions.
/*!
  @verifies PPL-SPEC-001411
*/
bool
diagonal_line_cut_has_literal_codimension_two_complement() {
  const Variable A(0), B(1), C(2);
  const NNC_Powerset source(3);
  NNC_Polyhedron diagonal(3);
  diagonal.add_constraint(A == B);
  diagonal.add_constraint(B == C);
  NNC_Powerset expected(3, EMPTY);
  for (const int sign : {-1, 1}) {
    NNC_Polyhedron first_nonzero(3), second_nonzero(3);
    first_nonzero.add_constraint(sign*(A - B) > 0);
    second_nonzero.add_constraint(A == B);
    second_nonzero.add_constraint(sign*(B - C) > 0);
    expected.add_disjunct(first_nonzero);
    expected.add_disjunct(second_nonzero);
  }
  return check_nnc_difference(source, NNC_Powerset(diagonal), expected);
}

// A closed vertical band removes its edges; an open horizontal band keeps
// its edges. The four rational corner rectangles therefore have mixed
// endpoint strictness, independent of the order of the cuts.
/*!
  @verifies PPL-SPEC-001411
*/
bool
mixed_open_and_closed_strips_leave_four_literal_corner_rectangles() {
  const Variable A(0), B(1);
  NNC_Polyhedron square(2);
  square.add_constraint(A >= 0);
  square.add_constraint(A <= 2);
  square.add_constraint(B >= 0);
  square.add_constraint(B <= 2);
  NNC_Polyhedron vertical(2), horizontal(2);
  vertical.add_constraint(2*A >= 1);
  vertical.add_constraint(2*A <= 3);
  horizontal.add_constraint(2*B > 1);
  horizontal.add_constraint(2*B < 3);
  NNC_Powerset expected(2, EMPTY);
  for (const bool right : {false, true}) {
    for (const bool upper : {false, true}) {
      NNC_Polyhedron corner(square);
      corner.add_constraint(right ? 2*A > 3 : 2*A < 1);
      corner.add_constraint(upper ? 2*B >= 3 : 2*B <= 1);
      expected.add_disjunct(corner);
    }
  }
  NNC_Powerset first_order(vertical), second_order(horizontal);
  first_order.add_disjunct(horizontal);
  second_order.add_disjunct(vertical);
  return check_nnc_difference(NNC_Powerset(square), first_order, expected)
    && check_nnc_difference(NNC_Powerset(square), second_order, expected);
}

// Each axis minus their common origin consists of two open rays. Unlike
// deleting an ambient hyperplane, this operation preserves affine dimension
// one in every resulting disjunct while removing the zero-dimensional join.
/*!
  @verifies PPL-SPEC-001411
*/
bool
crossed_lines_minus_their_common_point_leave_four_open_rays() {
  const Variable A(0), B(1);
  NNC_Polyhedron horizontal(2), vertical(2), origin(2);
  horizontal.add_constraint(B == 0);
  vertical.add_constraint(A == 0);
  origin.add_constraint(A == 0);
  origin.add_constraint(B == 0);
  NNC_Powerset source(horizontal);
  source.add_disjunct(vertical);
  NNC_Powerset expected(2, EMPTY);
  for (const int sign : {-1, 1}) {
    NNC_Polyhedron horizontal_ray(horizontal), vertical_ray(vertical);
    horizontal_ray.add_constraint(sign*A > 0);
    vertical_ray.add_constraint(sign*B > 0);
    expected.add_disjunct(horizontal_ray);
    expected.add_disjunct(vertical_ray);
  }
  return check_nnc_difference(source, NNC_Powerset(origin), expected);
}

} // namespace

BEGIN_MAIN
  DO_TEST(universe_minus_unit_square_output_smoke);
  DO_TEST(repeated_unit_square_complement_output_smoke);
  DO_TEST(cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union);
  DO_TEST(open_rational_cut_keeps_both_cut_endpoints);
  DO_TEST(closed_rational_cut_removes_both_cut_endpoints);
  DO_TEST(successive_overlapping_cuts_have_literal_residues);
  DO_TEST(affine_hyperplane_cut_yields_two_strict_halfspaces);
  DO_TEST(triangle_corner_cut_distinguishes_strictness);
  DO_TEST(closed_versus_nnc_removed_rectangle_edge);
  DO_TEST(two_affine_segments_minus_common_open_strip);
  DO_TEST(two_equality_cuts_leave_four_strict_quadrants);
  DO_TEST(diagonal_line_cut_has_literal_codimension_two_complement);
  DO_TEST(mixed_open_and_closed_strips_leave_four_literal_corner_rectangles);
  DO_TEST(crossed_lines_minus_their_common_point_leave_four_open_rays);
END_MAIN
