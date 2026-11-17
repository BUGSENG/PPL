/* Test NNC_Polyhedron::upper_bound_assign_if_exact().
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
 * @verifies PPL-SPEC-001342
 */
bool
exact_nnc_hull_adds_missing_interval_endpoint() {
  Variable x(0);

  NNC_Polyhedron ph1(1, UNIVERSE);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(x <= 1);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(1, UNIVERSE);
  ph2.add_constraint(x == 0);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(1, UNIVERSE);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 1);

  bool ok = ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_nnc_hull_with_isolated_boundary_point() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(x <= 2);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(y <= 2);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x >= 0);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(y == 1);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_nnc_hull_fills_missing_square_vertices() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x >= 0);
  ph1.add_constraint(x <= 2);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(y <= 2);
  ph1.add_constraint(x + y > 0);
  ph1.add_constraint(x + y < 4);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x == y);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(y >= 0);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(2, UNIVERSE);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y <= 2);

  bool ok = ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_nnc_hull_with_missing_cross_section() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x - y >= 0);
  ph1.add_constraint(x + y >= 0);
  ph1.add_constraint(4*x < 1);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x - y >= 0);
  ph2.add_constraint(x + y >= 0);
  ph2.add_constraint(4*x > 1);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_nnc_hull_open_square_and_isolated_side_point() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(y > 0);
  ph1.add_constraint(x < 2);
  ph1.add_constraint(y < 2);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x == 2);
  ph2.add_constraint(y == 1);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_nnc_hull_closes_entire_open_side() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(y > 0);
  ph1.add_constraint(x < 2);
  ph1.add_constraint(y < 2);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x == 2);
  ph2.add_constraint(y > 0);
  ph2.add_constraint(y < 2);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(2, UNIVERSE);
  known_result.add_constraint(x > 0);
  known_result.add_constraint(y > 0);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y < 2);

  bool ok = ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_nnc_hull_half_open_strip_and_single_point() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x >= 0);
  ph1.add_constraint(x < 2);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x == 2);
  ph2.add_constraint(y == 0);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_nnc_hull_rectangles_missing_shared_facet() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x >= 0);
  ph1.add_constraint(x < 1);
  ph1.add_constraint(y >= 0);
  ph1.add_constraint(y <= 2);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x > 1);
  ph2.add_constraint(x <= 2);
  ph2.add_constraint(y >= 0);
  ph2.add_constraint(y <= 2);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_nnc_hull_overlapping_half_open_generator_polygons() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point(0*x + 0*y));
  ph1.add_generator(point(0*x + 1*y));
  ph1.add_generator(closure_point(2*x + 2*y));
  ph1.add_generator(closure_point(3*x + 0*y));

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, EMPTY);
  ph2.add_generator(point(4*x + 0*y));
  ph2.add_generator(point(4*x + 1*y));
  ph2.add_generator(closure_point(2*x + 2*y));
  ph2.add_generator(closure_point(1*x + 0*y));

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(ph1);
  known_result.add_generator(point(0*x + 0*y));
  known_result.add_generator(point(0*x + 1*y));
  known_result.add_generator(point(4*x + 0*y));
  known_result.add_generator(point(4*x + 1*y));
  known_result.add_generator(closure_point(2*x + 2*y));

  bool ok = ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_nnc_hull_adjacent_open_rectangles() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(x < 1);
  ph1.add_constraint(y > 0);
  ph1.add_constraint(y < 2);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x > 1);
  ph2.add_constraint(x < 2);
  ph2.add_constraint(y > 0);
  ph2.add_constraint(y < 2);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_nnc_hull_with_included_shared_facet() {
  Variable x(0);
  Variable y(1);

  NNC_Polyhedron ph1(2, UNIVERSE);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(x < 1);
  ph1.add_constraint(y > 0);
  ph1.add_constraint(y < 2);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(2, UNIVERSE);
  ph2.add_constraint(x >= 1);
  ph2.add_constraint(x < 2);
  ph2.add_constraint(y > 0);
  ph2.add_constraint(y < 2);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(2, UNIVERSE);
  known_result.add_constraint(x > 0);
  known_result.add_constraint(x < 2);
  known_result.add_constraint(y > 0);
  known_result.add_constraint(y < 2);

  bool ok = ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
exact_nnc_hull_adjacent_open_boxes() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  NNC_Polyhedron ph1(3, UNIVERSE);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(x <= 1);
  ph1.add_constraint(y > 0);
  ph1.add_constraint(y < 2);
  ph1.add_constraint(z > 0);
  ph1.add_constraint(z < 2);

  print_constraints(ph1, "*** ph1 ***");

  NNC_Polyhedron ph2(3, UNIVERSE);
  ph2.add_constraint(x >= 1);
  ph2.add_constraint(x < 2);
  ph2.add_constraint(y > 0);
  ph2.add_constraint(y < 2);
  ph2.add_constraint(z > 0);
  ph2.add_constraint(z < 2);

  print_constraints(ph2, "*** ph2 ***");

  NNC_Polyhedron known_result(3, UNIVERSE);
  known_result.add_constraint(x > 0);
  known_result.add_constraint(x < 2);
  known_result.add_constraint(y > 0);
  known_result.add_constraint(y < 2);
  known_result.add_constraint(z > 0);
  known_result.add_constraint(z < 2);

  bool ok = ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001342
 */
bool
reject_exact_nnc_hull_with_partially_missing_boundary() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  NNC_Polyhedron ph1(3, UNIVERSE);
  ph1.add_constraint(x > 0);
  ph1.add_constraint(x <= 1);
  ph1.add_constraint(y > 0);
  ph1.add_constraint(y < 2);
  ph1.add_constraint(z > 0);
  ph1.add_constraint(z <= 2);
  ph1.add_constraint(x + z < 3);

  print_constraints(ph1, "*** ph1 ***");
  print_generators(ph1.minimized_generators(), "*** ph1 ***");

  NNC_Polyhedron ph2(3, UNIVERSE);
  ph2.add_constraint(x >= 1);
  ph2.add_constraint(x < 2);
  ph2.add_constraint(y > 0);
  ph2.add_constraint(y < 2);
  ph2.add_constraint(z > 0);
  ph2.add_constraint(z <= 2);
  ph1.add_constraint(x - z > -1);

  print_constraints(ph2, "*** ph2 ***");
  print_generators(ph2.minimized_generators(), "*** ph2 ***");

  NNC_Polyhedron known_result(ph1);

  bool ok = !ph1.upper_bound_assign_if_exact(ph2);
  ok &= (ph1 == known_result);

  print_constraints(ph1, "*** ph1.upper_bound_assign_if_exact(ph2) ***");

  return ok;
}


// The literal hull is independent of the exact-join decision.  A refused
// exact join must preserve the receiver and the const operand.
/*!
 * @verifies PPL-SPEC-001342
 */
bool
check_exact_join(const NNC_Polyhedron& left, const NNC_Polyhedron& right,
                 bool exact, const NNC_Polyhedron& literal_hull) {
  const NNC_Polyhedron saved_right(right);
  NNC_Polyhedron actual(left);
  const bool joined = actual.upper_bound_assign_if_exact(right);
  NNC_Polyhedron ordinary(left);
  ordinary.upper_bound_assign(right);
  bool ok = joined == exact && ordinary == literal_hull
    && actual == (exact ? literal_hull : left)
    && right == saved_right && actual.OK() && ordinary.OK() && right.OK();
  if (exact) {
    Pointset_Powerset<NNC_Polyhedron> union_set(left.space_dimension(), EMPTY);
    union_set.add_disjunct(left);
    union_set.add_disjunct(right);
    const Pointset_Powerset<NNC_Polyhedron> expected(literal_hull);
    ok = union_set.geometrically_equals(expected) && ok;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
exact_affine_boundary_line() {
  const Variable A(0), B(1);
  Generator_System interior_gs;
  interior_gs.insert(closure_point(A, 3));
  interior_gs.insert(point(4*A, 3));
  interior_gs.insert(ray(A));
  interior_gs.insert(line(2*A + 3*B));
  const NNC_Polyhedron interior(interior_gs);
  Generator_System boundary_gs;
  boundary_gs.insert(point(A, 3));
  boundary_gs.insert(line(2*A + 3*B));
  const NNC_Polyhedron boundary(boundary_gs);
  NNC_Polyhedron expected(2);
  expected.add_constraint(3*A - 2*B >= 1);
  // The complete affine boundary supplies every point missing from the
  // strict halfspace; test both equality-filtering orientations.
  return check_exact_join(interior, boundary, true, expected)
    && check_exact_join(boundary, interior, true, expected);
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
partial_affine_boundary_ray() {
  const Variable A(0), B(1);
  NNC_Polyhedron interior(2);
  interior.add_constraint(3*A - 2*B > 1);
  Generator_System boundary_gs;
  boundary_gs.insert(point(A, 3));
  boundary_gs.insert(ray(2*A + 3*B));
  const NNC_Polyhedron boundary(boundary_gs);
  NNC_Polyhedron expected(2);
  expected.add_constraint(3*A - 2*B >= 1);
  // A proper part of this unbounded facet cannot be selected by a finite
  // conjunction of ordinary strict/non-strict affine constraints.
  NNC_Polyhedron missing(2, EMPTY);
  missing.add_generator(point(-A - 3*B, 3));
  const bool witness = expected.contains(missing)
    && interior.is_disjoint_from(missing) && boundary.is_disjoint_from(missing);
  return witness && check_exact_join(interior, boundary, false, expected)
    && check_exact_join(boundary, interior, false, expected);
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
parallel_affine_lines_have_nonconvex_union() {
  const Variable A(0), B(1);
  Generator_System first_gs;
  first_gs.insert(point(0*A + 0*B));
  first_gs.insert(line(2*A + 3*B));
  const NNC_Polyhedron first(first_gs);
  Generator_System second_gs;
  second_gs.insert(point(2*A, 3));
  second_gs.insert(line(2*A + 3*B));
  const NNC_Polyhedron second(second_gs);
  NNC_Polyhedron expected(2);
  expected.add_constraint(3*A - 2*B >= 0);
  expected.add_constraint(3*A - 2*B <= 2);
  NNC_Polyhedron midpoint(2, EMPTY);
  midpoint.add_generator(point(A, 3));
  const bool witness = expected.contains(midpoint)
    && first.is_disjoint_from(midpoint) && second.is_disjoint_from(midpoint);
  return witness && check_exact_join(first, second, false, expected)
    && check_exact_join(second, first, false, expected);
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
opposite_oblique_halfspaces_cover_universe() {
  const Variable A(0), B(1);
  Generator_System positive_gs;
  positive_gs.insert(closure_point(A, 3));
  positive_gs.insert(point(4*A, 3));
  positive_gs.insert(ray(A));
  positive_gs.insert(line(2*A + 3*B));
  const NNC_Polyhedron positive(positive_gs);
  Generator_System negative_gs;
  negative_gs.insert(point(A, 3));
  negative_gs.insert(ray(-A));
  negative_gs.insert(line(2*A + 3*B));
  const NNC_Polyhedron negative(negative_gs);
  const NNC_Polyhedron expected(2);
  return check_exact_join(positive, negative, true, expected)
    && check_exact_join(negative, positive, true, expected);
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
punctured_affine_line_and_endpoint_repair() {
  const Variable A(0), B(1);
  Generator_System left_gs;
  left_gs.insert(closure_point(-B, 3));
  left_gs.insert(point(-2*A - 3*B, 3));
  left_gs.insert(ray(-A - B));
  NNC_Polyhedron left(left_gs);
  Generator_System right_gs;
  right_gs.insert(closure_point(-B, 3));
  right_gs.insert(point(A, 3));
  right_gs.insert(ray(A + B));
  const NNC_Polyhedron right(right_gs);
  NNC_Polyhedron expected(2);
  expected.add_constraint(3*A - 3*B == 1);
  NNC_Polyhedron omitted(2, EMPTY);
  omitted.add_generator(point(-B, 3));
  bool ok = expected.contains(omitted) && left.is_disjoint_from(omitted)
    && right.is_disjoint_from(omitted)
    && check_exact_join(left, right, false, expected)
    && check_exact_join(right, left, false, expected);
  left.add_generator(point(-B, 3));
  return check_exact_join(left, right, true, expected)
    && check_exact_join(right, left, true, expected) && ok;
}

/*!
  @verifies PPL-SPEC-001342
*/
bool
adjacent_sheared_slabs_with_shared_open_edges() {
  const Variable A(0), B(1);
  NNC_Polyhedron left_constraints(2);
  left_constraints.add_constraint(2*A - B > 0);
  left_constraints.add_constraint(2*A - B < 1);
  left_constraints.add_constraint(B > -1);
  left_constraints.add_constraint(B < 2);
  // The first operand comes back through its generator representation;
  // the other retains its constraint construction history.
  const NNC_Polyhedron left(left_constraints.generators());
  NNC_Polyhedron right(2);
  right.add_constraint(2*A - B >= 1);
  right.add_constraint(2*A - B < 3);
  right.add_constraint(B > -1);
  right.add_constraint(B < 2);
  NNC_Polyhedron expected(2);
  expected.add_constraint(2*A - B > 0);
  expected.add_constraint(2*A - B < 3);
  expected.add_constraint(B > -1);
  expected.add_constraint(B < 2);
  return check_exact_join(left, right, true, expected)
    && check_exact_join(right, left, true, expected);
}

} // namespace

BEGIN_MAIN
  DO_TEST(exact_nnc_hull_adds_missing_interval_endpoint);
  DO_TEST(reject_exact_nnc_hull_with_isolated_boundary_point);
  DO_TEST(exact_nnc_hull_fills_missing_square_vertices);
  DO_TEST(reject_exact_nnc_hull_with_missing_cross_section);
  DO_TEST(reject_exact_nnc_hull_open_square_and_isolated_side_point);
  DO_TEST(exact_nnc_hull_closes_entire_open_side);
  DO_TEST(reject_exact_nnc_hull_half_open_strip_and_single_point);
  DO_TEST(reject_exact_nnc_hull_rectangles_missing_shared_facet);
  DO_TEST(exact_nnc_hull_overlapping_half_open_generator_polygons);
  DO_TEST(reject_exact_nnc_hull_adjacent_open_rectangles);
  DO_TEST(exact_nnc_hull_with_included_shared_facet);
  DO_TEST(exact_nnc_hull_adjacent_open_boxes);
  DO_TEST(reject_exact_nnc_hull_with_partially_missing_boundary);
  DO_TEST(exact_affine_boundary_line);
  DO_TEST(partial_affine_boundary_ray);
  DO_TEST(parallel_affine_lines_have_nonconvex_union);
  DO_TEST(opposite_oblique_halfspaces_cover_universe);
  DO_TEST(punctured_affine_line_and_endpoint_repair);
  DO_TEST(adjacent_sheared_slabs_with_shared_open_edges);
END_MAIN
