/* Test Polyhedron::is_universe().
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
 * @verifies PPL-SPEC-001329
 */
bool
unconstrained_positive_dimensional_polyhedron_is_universal() {
  C_Polyhedron ph(3);
  print_constraints(ph, "*** ph ***");

  bool universe = ph.is_universe();

  nout << "*** ph.is_universe() ***"
       << endl
       << (universe ? "true" : "false")
       << endl;

  return universe;
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
explicit_equality_and_bound_are_nonuniversal() {
  Variable x(0);
  Variable z(2);

  C_Polyhedron ph(3);
  ph.add_constraint(x >= z);
  ph.add_constraint(z == 3);

  print_constraints(ph, "*** ph ***");

  bool universe = ph.is_universe();

  nout << "*** ph.is_universe() ***"
       << endl
       << (universe ? "true" : "false")
       << endl;

  return !universe;
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
cached_segment_constraints_are_nonuniversal() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(2);
  ph.add_constraint(y == 0);
  ph.add_constraint(x >= 1);
  ph.add_constraint(x <= 3);

  Constraint_System cs = ph.constraints();
  print_constraints(ph, "*** ph ***");

  bool universe = ph.is_universe();

  nout << "*** ph.is_universe() ***"
       << endl
       << (universe ? "true" : "false")
       << endl;

  return !universe;
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
bounded_coordinate_cylinder_is_nonuniversal() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(3);
  ph.add_constraint(x >= 1);
  ph.add_constraint(y >= 1);
  ph.add_constraint(x <= 4);
  ph.add_constraint(y <= 4);

  Constraint_System cs = ph.constraints();
  print_constraints(ph, "*** ph ***");

  bool universe = ph.is_universe();

  nout << "*** ph.is_universe() ***"
       << endl
       << (universe ? "true" : "false")
       << endl;

  return !universe;
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
relational_halfspace_is_nonuniversal() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  C_Polyhedron ph(3);
  ph.add_constraint(x - y - z >= 0);

  print_constraints(ph, "*** ph ***");

  bool universe = ph.is_universe();

  nout << "*** ph.is_universe() ***"
       << endl
       << (universe ? "true" : "false")
       << endl;

  return !universe;
}

/*!
 * @verifies PPL-SPEC-001329
 */
bool
three_rays_span_universal_plane() {
  Variable x(0);
  Variable y(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(-x));
  gs.insert(ray(x + y));
  gs.insert(ray(x - y));

  C_Polyhedron ph(gs);
  print_generators(ph, "*** ph ***");

  bool universe = ph.is_universe();

  nout << "*** ph.is_universe() ***"
       << endl
       << (universe ? "true" : "false")
       << endl;

  return universe;
}

// Query each pending history before comparing or exporting its geometry.
/*!
 * @verifies PPL-SPEC-001329
 */
bool
check_universe_history(C_Polyhedron& actual, const C_Polyhedron& expected,
                       bool expected_universe, const char* label) {
  const bool universe = actual.is_universe();
  const bool geometry = actual == expected;
  const bool valid = actual.OK();
  nout << label << ": universe=" << universe << ", geometry=" << geometry
       << ", OK=" << valid << '\n';
  return universe == expected_universe && geometry && valid;
}

/*!
  @verifies PPL-SPEC-001329
*/
bool
pending_point_makes_nonuniversal_segment() {
  const Variable A(0), B(1);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  (void) ph.minimized_generators();
  ph.add_generator(point(A));

  // Two included endpoints generate the closed segment [0,1] x {0}.
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 1);
  expected.add_constraint(B == 0);
  return check_universe_history(ph, expected, false, "pending segment");
}

/*!
  @verifies PPL-SPEC-001329
*/
bool
pending_line_and_opposite_rays_complete_universe() {
  const Variable A(0), B(1);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  (void) ph.minimized_generators();
  ph.add_generator(line(A));

  C_Polyhedron expected_line(2);
  expected_line.add_constraint(B == 0);
  bool ok = check_universe_history(ph, expected_line, false, "pending line");

  // Complete each checkpoint before preparing the next pending extension.
  (void) ph.minimized_generators();
  ph.add_generator(ray(B));
  C_Polyhedron expected_half_plane(2);
  expected_half_plane.add_constraint(B >= 0);
  ok = check_universe_history(ph, expected_half_plane, false,
                              "pending half-plane") && ok;

  (void) ph.minimized_generators();
  ph.add_generator(ray(-B));
  const C_Polyhedron expected_universe(2);
  return check_universe_history(ph, expected_universe, true,
                                "opposite ray completes universe") && ok;
}

/*!
  @verifies PPL-SPEC-001329
*/
bool
redundant_pending_point_preserves_universe() {
  const Variable A(0), B(1);
  C_Polyhedron ph(2);
  (void) ph.minimized_generators();
  ph.add_generator(point(3*A + B));

  // A point cannot enlarge the span of the two existing coordinate lines.
  const C_Polyhedron expected(2);
  return check_universe_history(ph, expected, true, "universe, pending point");
}

/*!
  @verifies PPL-SPEC-001329
*/
bool
independent_diagonal_lines_complete_universe() {
  const Variable A(0), B(1);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  (void) ph.minimized_generators();
  ph.add_generator(line(A + B));
  ph.add_generator(line(2*A + 2*B));

  // Both lines have the same direction: their span is A == B.
  C_Polyhedron expected_line(2);
  expected_line.add_constraint(A == B);
  bool ok = check_universe_history(ph, expected_line, false,
                                   "dependent pending lines");

  (void) ph.minimized_generators();
  ph.add_generator(line(A - B));
  // The directions (1,1) and (1,-1) have nonzero determinant -2.
  const C_Polyhedron expected_universe(2);
  return check_universe_history(ph, expected_universe, true,
                                "independent non-axis lines") && ok;
}

/*!
  @verifies PPL-SPEC-001329
*/
bool
negative_diagonal_ray_completes_positive_cone_to_universe() {
  const Variable A(0), B(1);
  C_Polyhedron ph(2, EMPTY);
  ph.add_generator(point());
  (void) ph.minimized_generators();
  ph.add_generator(ray(A));
  ph.add_generator(ray(B));
  ph.add_generator(ray(A + B));

  // Three directions still generate only the nonnegative quadrant.
  C_Polyhedron expected_cone(2);
  expected_cone.add_constraint(A >= 0);
  expected_cone.add_constraint(B >= 0);
  bool ok = check_universe_history(ph, expected_cone, false,
                                   "proper three-ray cone");

  (void) ph.minimized_generators();
  ph.add_generator(ray(-A - B));
  // For any (a,b), choose t >= max(0,-a,-b):
  // (a,b) = (a+t)*(1,0) + (b+t)*(0,1) + t*(-1,-1).
  const C_Polyhedron expected_universe(2);
  return check_universe_history(ph, expected_universe, true,
                                "negative diagonal completes universe") && ok;
}

} // namespace


namespace {
/*!
 * @verifies PPL-SPEC-001329
 */
bool first_point_queries_a_minimized_generator_singleton_before_any_dual_materialization() {
  for (dimension_type dim : {1U,3U}) {
    Linear_Expression coordinates(0);
    for (dimension_type i=0;i<dim;++i)coordinates+=(i+1)*Variable(i);
    C_Polyhedron actual(dim,EMPTY);actual.add_generator(point(coordinates,2));
    // Keep this query first: comparisons and exports can materialize constraints.
    if (actual.is_universe())return false;
    C_Polyhedron expected(dim);
    for (dimension_type i=0;i<dim;++i)expected.add_constraint(2*Variable(i)==i+1);
    if (actual!=expected || !actual.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001329
 */
bool four_skew_rays_positively_span_the_literal_translated_three_dimensional_space() {
  const Variable A(0),B(1),C(2);
  for (bool reverse : {false,true}) {
    C_Polyhedron actual(3,EMPTY);actual.add_generator(point(A-3*B+4*C,2));
    actual.add_generator(ray(reverse ? B+C : A+B));
    actual.add_generator(ray(A+C));
    actual.add_generator(ray(reverse ? A+B : B+C));
    if (actual.is_universe())return false;
    C_Polyhedron cone(3);cone.add_constraint(A+B-C>=-3);
    cone.add_constraint(-A+B+C>=0);cone.add_constraint(A-B+C>=4);
    if (actual!=cone)return false;
    actual.add_generator(ray(-A-B-C));
    // u=(1,1,0),v=(0,1,1),w=(1,0,1) form a basis. Adding
    // -(u+v+w) makes every real basis combination a nonnegative one.
    if (!actual.is_universe() || actual!=C_Polyhedron(3) || !actual.OK())return false;
  }
  return true;
}
/*!
 * @verifies PPL-SPEC-001329
 */
bool a_plane_and_opposite_transverse_rays_have_literal_halfspace_and_universe_stages() {
  const Variable A(0),B(1),C(2);
  C_Polyhedron actual(3,EMPTY);actual.add_generator(point(A+2*B+3*C));
  actual.add_generator(line(A-B));actual.add_generator(line(B-C));
  if (actual.is_universe())return false;
  C_Polyhedron plane(3);plane.add_constraint(A+B+C==6);
  if (actual!=plane)return false;
  actual.add_generator(ray(A));
  if (actual.is_universe())return false;
  C_Polyhedron halfspace(3);halfspace.add_constraint(A+B+C>=6);
  if (actual!=halfspace)return false;
  actual.add_generator(ray(-A));
  return actual.is_universe() && actual==C_Polyhedron(3) && actual.OK();
}
/*!
 * @verifies PPL-SPEC-001329
 */
bool trivial_strict_cuts_have_literal_empty_or_universe_effects_in_every_ambient_dimension() {
  for (dimension_type dim : {0U,1U,3U}) for (int constant : {-1,0,1}) {
    C_Polyhedron actual(dim);actual.add_constraint(Linear_Expression(constant)>0);
    const bool expected_universe=constant>0;
    if (actual.is_universe()!=expected_universe
        || actual!=C_Polyhedron(dim,expected_universe ? UNIVERSE : EMPTY))return false;
    actual.add_generator(point());
    C_Polyhedron expected(dim);
    if (!expected_universe)
      for (dimension_type i=0;i<dim;++i)expected.add_constraint(Variable(i)==0);
    if (actual!=expected || !actual.OK())return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(unconstrained_positive_dimensional_polyhedron_is_universal);
  DO_TEST(explicit_equality_and_bound_are_nonuniversal);
  DO_TEST(cached_segment_constraints_are_nonuniversal);
  DO_TEST(bounded_coordinate_cylinder_is_nonuniversal);
  DO_TEST(relational_halfspace_is_nonuniversal);
  DO_TEST(three_rays_span_universal_plane);
  DO_TEST(pending_point_makes_nonuniversal_segment);
  DO_TEST(pending_line_and_opposite_rays_complete_universe);
  DO_TEST(redundant_pending_point_preserves_universe);
  DO_TEST(independent_diagonal_lines_complete_universe);
  DO_TEST(negative_diagonal_ray_completes_positive_cone_to_universe);
  DO_TEST(first_point_queries_a_minimized_generator_singleton_before_any_dual_materialization);
  DO_TEST(four_skew_rays_positively_span_the_literal_translated_three_dimensional_space);
  DO_TEST(a_plane_and_opposite_transverse_rays_have_literal_halfspace_and_universe_stages);
  DO_TEST(trivial_strict_cuts_have_literal_empty_or_universe_effects_in_every_ambient_dimension);
END_MAIN
