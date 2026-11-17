/* Test Polyhedron::relation_with(g) and Polyhedron::relation_with(c).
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
#include <initializer_list>

using namespace IO_Operators;

namespace {

/*!
 * @verifies PPL-SPEC-001333
 */
bool
cone_subsumes_interior_ray() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(2*x - y >= 0);
  cs.insert(y >= 0);
  C_Polyhedron ph(cs);
  print_constraints(ph, "*** ph ***");

  Generator g = ray(x + y);
  print_generator(g, "*** g ***");

  Poly_Gen_Relation rel = ph.relation_with(g);

  Poly_Gen_Relation known_rel = Poly_Gen_Relation::subsumes();
  bool ok = (rel == known_rel);

  nout << "ph.relation_with(r(A + B)) == " << rel << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001333
 */
bool
empty_does_not_subsume_point() {
  Variable x(0);

  C_Polyhedron ph(2, EMPTY);
  print_constraints(ph, "*** ph ***");

  Generator g = point(x);
  print_generator(g, "*** g ***");

  Poly_Gen_Relation rel = ph.relation_with(g);

  Poly_Gen_Relation known_rel = Poly_Gen_Relation::nothing();
  bool ok = (rel == known_rel);

  nout << "ph.relation_with(v(A)) == " << rel << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001333
 */
bool
zero_dimensional_universe_subsumes_origin() {
  C_Polyhedron ph;
  print_constraints(ph, "*** ph ***");

  Generator g = point();
  print_generator(g, "*** g ***");

  Poly_Gen_Relation rel = ph.relation_with(g);

  Poly_Gen_Relation known_rel = Poly_Gen_Relation::subsumes();
  bool ok = (rel == known_rel);

  nout << "ph.relation_with(v()) == " << rel << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001333
 */
bool
halfplane_subsumes_interior_point() {
  Variable x(0);
  Variable y(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(y));
  gs.insert(line(x));
  C_Polyhedron ph(gs);
  print_generators(ph, "*** ph ***");

  Generator g = point(x + y);
  print_generator(g, "*** g ***");

  Poly_Gen_Relation rel = ph.relation_with(g);

  Poly_Gen_Relation known_rel = Poly_Gen_Relation::subsumes();
  bool ok = (rel == known_rel);

  nout << "ph.relation_with(v(A + B)) == " << rel << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
singleton_is_included_in_positive_halfspace() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(1*A + 1*B));
  C_Polyhedron ph(gs);
  print_generators(ph, "*** ph ***");

  Poly_Con_Relation rel = ph.relation_with(A >= 0);

  Poly_Con_Relation known_rel = Poly_Con_Relation::is_included();
  bool ok = (rel == known_rel);

  nout << "ph.relation_with(A >= 0) == " << rel << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
empty_relation_saturates_every_constraint() {
  Variable y(1);

  C_Polyhedron ph(2, EMPTY);
  print_generators(ph, "*** ph ***");

  Constraint c(y >= 0);
  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = ph.relation_with(c);

  Poly_Con_Relation known_rel = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::is_disjoint();
  bool ok = (rel == known_rel);

  nout << "ph.relation_with(c) == " << rel << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
zero_dimensional_scalar_constraint_relations() {
  Poly_Con_Relation rel = Poly_Con_Relation::nothing();
  Poly_Con_Relation known_result = Poly_Con_Relation::nothing();

  C_Polyhedron ph;
  print_generators(ph, "*** ph ***");

  // A false inequality constraint.
  Constraint c_false1(Linear_Expression(-1) >= 0);
  print_constraint(c_false1, "*** c_false1 ***");

  rel = ph.relation_with(c_false1);

  nout << "ph.relation_with(c_false1) == " << rel << endl;

  known_result = Poly_Con_Relation::is_disjoint();
  bool ok = (rel == known_result);

  // A false equality constraint.
  Constraint c_false2(Linear_Expression(5) == -2);
  print_constraint(c_false2, "*** c_false2 ***");

  rel = ph.relation_with(c_false2);

  nout << "ph.relation_with(c_false2) == " << rel << endl;

  known_result = Poly_Con_Relation::is_disjoint();
  bool ok1 = (rel == known_result);

  // A saturated inequality.
  Constraint c_saturated1(Linear_Expression(3) >= 3);
  print_constraint(c_saturated1, "*** c_saturated1 ***");

  rel = ph.relation_with(c_saturated1);

  nout << "ph.relation_with(c_saturated1) == " << rel << endl;

  known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();
  bool ok2 = (rel == known_result);

  // A saturated equality.
  Constraint c_saturated2(Linear_Expression(1) == 1);
  print_constraint(c_saturated2, "*** c_saturated2 ***");

  rel = ph.relation_with(c_saturated2);

  nout << "ph.relation_with(c_saturated2) == " << rel << endl;

  known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();
  bool ok3 = (rel == known_result);

  // A satisfied inequality which is not saturated.
  Constraint c_satisfied(Linear_Expression(7) >= 5);
  print_constraint(c_satisfied, "*** c_satisfied ***");

  rel = ph.relation_with(c_satisfied);

  nout << "ph.relation_with(c_satisfied) == " << rel << endl;

  known_result = Poly_Con_Relation::is_included();
  bool ok4 = (rel == known_result);

  return ok && ok1 && ok2 && ok3 && ok4;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
affine_equality_disjoint_from_separated_halfspaces() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x + y >= 1);
  cs.insert(y >= 5);

  C_Polyhedron ph(cs);

  print_generators(ph, "*** ph ***");

  // An equality constraint non-intersecting the polyhedron.
  Constraint c(y == -1);

  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = ph.relation_with(c);

  nout << "ph.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();
  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
zero_strict_scalar_relation_saturates_boundary() {
  // The zero-dim universe polyhedron.
  C_Polyhedron ph;
  Poly_Con_Relation rel = ph.relation_with(Linear_Expression(0) > 0);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(0 > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
false_strict_scalar_relation_is_disjoint() {
  // The zero-dim universe polyhedron.
  C_Polyhedron ph;
  Poly_Con_Relation rel = ph.relation_with(Linear_Expression(0) > 1);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(0 > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
true_strict_scalar_relation_is_included() {
  // The zero-dim universe polyhedron.
  C_Polyhedron ph;
  Poly_Con_Relation rel = ph.relation_with(Linear_Expression(1) > 0);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(1 > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
empty_relation_with_strict_halfspace() {
  // An empty polyhedron.
  C_Polyhedron ph(1);
  ph.add_constraint(Linear_Expression(0) >= 1);
  Variable A(0);
  Poly_Con_Relation rel = ph.relation_with(A > 0);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(A > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
affine_hyperplane_saturates_excluded_strict_boundary() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A + B == 3);
  C_Polyhedron ph(cs);

  Poly_Con_Relation rel = ph.relation_with(A + B > 3);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(A + B > 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
closed_halfspace_is_disjoint_from_opposite_strict_halfspace() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A + B <= 3);
  C_Polyhedron ph(cs);

  Poly_Con_Relation rel = ph.relation_with(A + B > 3);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(A + B > 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
bounded_triangle_is_included_in_loose_strict_halfspace() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A + B <= 3);
  C_Polyhedron ph(cs);

  Poly_Con_Relation rel = ph.relation_with(A + 2*B < 10);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(A + 2*B < 10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
triangle_strictly_intersects_boundary_cut() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A + B <= 3);
  C_Polyhedron ph(cs);

  Poly_Con_Relation rel = ph.relation_with(A + B > 1);

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(A + B > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001333
 */
bool
affine_line_does_not_subsume_off_line_point() {
  Variable A(0);

  C_Polyhedron ph(2);
  ph.add_constraint(A == 0);

  Poly_Gen_Relation rel = ph.relation_with(point(2*A));

  print_generators(ph, "*** ph ***");
  nout << "ph.relation_with(point(2*A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001332
 */
bool
segment_saturates_orthogonal_equality() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point(A + 0*B));
  gs.insert(point(3*A));
  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");

  Poly_Con_Relation rel = ph.relation_with(B == 0);

  Poly_Con_Relation known_rel = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  bool ok = (rel == known_rel);

  nout << "ph.relation_with(B == 0) == " << rel << endl;

  return ok;
}

/*!
 * @verifies PPL-SPEC-001333
 */
bool
halfspace_does_not_subsume_negative_ray() {
  Variable A(0);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);

  Poly_Gen_Relation rel = ph.relation_with(ray(-A));

  print_constraints(ph, "*** ph ***");
  nout << "ph.relation_with(ray(-A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();
  return rel == known_result;
}

/*!
 * @verifies PPL-SPEC-001333
 */
bool
halfspace_does_not_subsume_crossing_line() {
  Variable A(0);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);

  Poly_Gen_Relation rel = ph.relation_with(line(A));

  print_constraints(ph, "*** ph ***");
  nout << "ph.relation_with(line(A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();
  return rel == known_result;
}

/*!
  @verifies PPL-SPEC-001332
*/
template <typename Polyhedron_Type>
bool
literal_generator_relation(Polyhedron_Type& polyhedron,
                           const Constraint& constraint,
                           const Poly_Con_Relation& expected) {
  // Query first: do not materialize the constraint representation as part of
  // the oracle for this generator-first relation.
  const Poly_Con_Relation actual = polyhedron.relation_with(constraint);
  const bool ok = actual == expected && polyhedron.OK();
  if (!ok)
    nout << "generator relation mismatch: " << constraint
         << ", expected=" << expected << ", actual=" << actual << endl;
  return ok;
}

/*!
  @verifies PPL-SPEC-001332
*/
bool
generator_negative_ray_closed_cuts() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(0*A + 0*B));
  generators.insert(point(2*A + 0*B));
  generators.insert(ray(-A + B));
  C_Polyhedron polyhedron(generators);
  // (A,B)=(u-t,t), 0<=u<=2, t>=0.
  bool ok = literal_generator_relation(
    polyhedron, A <= 1, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A >= 0, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, B >= 0, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, B == 0, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A + B <= 2, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, A + B == 1, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A + B > 2, Poly_Con_Relation::is_disjoint());
  return ok;
}

/*!
  @verifies PPL-SPEC-001332
*/
bool
opposing_generator_rays_affine_span() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(A + 2*B, 3));
  generators.insert(ray(A - B));
  generators.insert(ray(-A + B));
  C_Polyhedron polyhedron(generators);
  // The opposing rays give the whole affine line A+B=1.
  bool ok = literal_generator_relation(
    polyhedron, 3*A + 3*B == 3,
    Poly_Con_Relation::saturates() && Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, A == 0, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A >= 1, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, B < 0, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A + B < 1,
    Poly_Con_Relation::saturates() && Poly_Con_Relation::is_disjoint());
  ok &= literal_generator_relation(
    polyhedron, A + B <= 1,
    Poly_Con_Relation::saturates() && Poly_Con_Relation::is_included());
  return ok;
}

/*!
  @verifies PPL-SPEC-001332
*/
bool
generator_line_and_ray_halfplane() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(2*A - B));
  generators.insert(line(B));
  generators.insert(ray(-A + 0*B));
  C_Polyhedron polyhedron(generators);
  // A=2-t with t>=0; the line makes B arbitrary.
  bool ok = literal_generator_relation(
    polyhedron, A > 2, Poly_Con_Relation::is_disjoint());
  ok &= literal_generator_relation(
    polyhedron, A <= 2, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, A == 2, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A + B == 0, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A < 3, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, A == 3, Poly_Con_Relation::is_disjoint());
  return ok;
}

/*!
  @verifies PPL-SPEC-001332
*/
bool
nnc_open_rational_segment_relations() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(closure_point(A - 2*B, 3));
  generators.insert(closure_point(5*A + 6*B, 3));
  generators.insert(point(3*A + 2*B, 3));
  NNC_Polyhedron polyhedron(generators);
  // 1/3<A<5/3 and B=2A-4/3; both extreme points are unattained.
  bool ok = literal_generator_relation(
    polyhedron, 3*A > 1, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, 3*A >= 1, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, 3*A < 5, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, 3*A >= 5, Poly_Con_Relation::is_disjoint());
  ok &= literal_generator_relation(
    polyhedron, 3*A == 1, Poly_Con_Relation::is_disjoint());
  ok &= literal_generator_relation(
    polyhedron, 3*B - 6*A == -4,
    Poly_Con_Relation::saturates() && Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, 3*B > -2, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, B < 2, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, 3*B >= 6, Poly_Con_Relation::is_disjoint());
  return ok;
}

/*!
  @verifies PPL-SPEC-001332
*/
bool
nnc_half_closed_rational_segment_relations() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(point(A - 2*B, 3));
  generators.insert(closure_point(5*A + 6*B, 3));
  generators.insert(point(3*A + 2*B, 3));
  NNC_Polyhedron polyhedron(generators);
  // The lower endpoint is now attained: 1/3<=A<5/3.
  bool ok = literal_generator_relation(
    polyhedron, 3*A > 1, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, 3*A >= 1, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, 3*A >= 5, Poly_Con_Relation::is_disjoint());
  ok &= literal_generator_relation(
    polyhedron, 3*A <= 1, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, 3*A < 1, Poly_Con_Relation::is_disjoint());
  ok &= literal_generator_relation(
    polyhedron, 3*A == 1, Poly_Con_Relation::strictly_intersects());
  return ok;
}

/*!
  @verifies PPL-SPEC-001332
*/
bool
nnc_open_halfline_with_orthogonal_line() {
  const Variable A(0), B(1);
  bool ok = true;
  for (const int sign : {-1, 1}) {
    Generator_System generators;
    generators.insert(closure_point(0*A + 0*B));
    generators.insert(point(sign*A + 0*B));
    generators.insert(line(B));
    generators.insert(ray(sign*A + 0*B));
    NNC_Polyhedron polyhedron(generators);
    // sign*A>0 with B free: the zero endpoint is not a point.
    ok &= literal_generator_relation(
      polyhedron, sign*A > 0, Poly_Con_Relation::is_included());
    ok &= literal_generator_relation(
      polyhedron, sign*A >= 0, Poly_Con_Relation::is_included());
    ok &= literal_generator_relation(
      polyhedron, sign*A == 0, Poly_Con_Relation::is_disjoint());
    ok &= literal_generator_relation(
      polyhedron, sign*A <= 0, Poly_Con_Relation::is_disjoint());
    ok &= literal_generator_relation(
      polyhedron, sign*A < 1, Poly_Con_Relation::strictly_intersects());
    ok &= literal_generator_relation(
      polyhedron, A + B > 0, Poly_Con_Relation::strictly_intersects());
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001332
*/
bool
pending_generator_enlargement_relations() {
  const Variable A(0), B(1);
  Generator_System generators;
  generators.insert(closure_point(0*A + 0*B));
  generators.insert(closure_point(2*A + 0*B));
  generators.insert(point(A + 0*B));
  NNC_Polyhedron polyhedron(generators);
  bool ok = literal_generator_relation(
    polyhedron, A > 0, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, A < 2, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, B == 0,
    Poly_Con_Relation::saturates() && Poly_Con_Relation::is_included());
  // Materialize constraints, then deliberately invalidate that cache.
  polyhedron.minimized_constraints();
  polyhedron.add_generator(point(0*A + 0*B));
  ok &= literal_generator_relation(
    polyhedron, A > 0, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A == 0, Poly_Con_Relation::strictly_intersects());
  polyhedron.add_generator(ray(-A + 0*B));
  ok &= literal_generator_relation(
    polyhedron, A < 0, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A == -1, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A >= 2, Poly_Con_Relation::is_disjoint());
  return ok;
}

/*!
  @verifies PPL-SPEC-001332
*/
bool
generator_cut_and_dimension_relation_history() {
  const Variable A(0), B(1), C(2);
  Generator_System generators;
  generators.insert(point(0*A + 0*B));
  generators.insert(point(2*A + 0*B));
  generators.insert(ray(-A + B));
  C_Polyhedron polyhedron(generators);
  bool ok = literal_generator_relation(
    polyhedron, A <= 1, Poly_Con_Relation::strictly_intersects());
  polyhedron.add_constraint(A >= 1);
  ok &= literal_generator_relation(
    polyhedron, A >= 1, Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, A == 0, Poly_Con_Relation::is_disjoint());
  ok &= literal_generator_relation(
    polyhedron, A + B > 2, Poly_Con_Relation::is_disjoint());
  ok &= literal_generator_relation(
    polyhedron, A + B == 2, Poly_Con_Relation::strictly_intersects());
  C_Polyhedron literal_triangle(2);
  literal_triangle.add_constraint(A >= 1);
  literal_triangle.add_constraint(B >= 0);
  literal_triangle.add_constraint(A + B <= 2);
  ok &= polyhedron == literal_triangle;
  polyhedron.add_space_dimensions_and_project(1);
  ok &= literal_generator_relation(
    polyhedron, C > 0,
    Poly_Con_Relation::saturates() && Poly_Con_Relation::is_disjoint());
  ok &= literal_generator_relation(
    polyhedron, C == 0,
    Poly_Con_Relation::saturates() && Poly_Con_Relation::is_included());
  polyhedron.remove_space_dimensions(Variables_Set(B));
  // Old C is the new coordinate B, and projection leaves 1<=A<=2.
  ok &= literal_generator_relation(
    polyhedron, B == 0,
    Poly_Con_Relation::saturates() && Poly_Con_Relation::is_included());
  ok &= literal_generator_relation(
    polyhedron, A < 2, Poly_Con_Relation::strictly_intersects());
  ok &= literal_generator_relation(
    polyhedron, A <= 2, Poly_Con_Relation::is_included());
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(cone_subsumes_interior_ray);
  DO_TEST(empty_does_not_subsume_point);
  DO_TEST(zero_dimensional_universe_subsumes_origin);
  DO_TEST(halfplane_subsumes_interior_point);
  DO_TEST(singleton_is_included_in_positive_halfspace);
  DO_TEST(empty_relation_saturates_every_constraint);
  DO_TEST(zero_dimensional_scalar_constraint_relations);
  DO_TEST(affine_equality_disjoint_from_separated_halfspaces);
  DO_TEST(zero_strict_scalar_relation_saturates_boundary);
  DO_TEST(false_strict_scalar_relation_is_disjoint);
  DO_TEST(true_strict_scalar_relation_is_included);
  DO_TEST(empty_relation_with_strict_halfspace);
  DO_TEST(affine_hyperplane_saturates_excluded_strict_boundary);
  DO_TEST(closed_halfspace_is_disjoint_from_opposite_strict_halfspace);
  DO_TEST(bounded_triangle_is_included_in_loose_strict_halfspace);
  DO_TEST(triangle_strictly_intersects_boundary_cut);
  DO_TEST(affine_line_does_not_subsume_off_line_point);
  DO_TEST(segment_saturates_orthogonal_equality);
  DO_TEST(halfspace_does_not_subsume_negative_ray);
  DO_TEST(halfspace_does_not_subsume_crossing_line);
  DO_TEST(generator_negative_ray_closed_cuts);
  DO_TEST(opposing_generator_rays_affine_span);
  DO_TEST(generator_line_and_ray_halfplane);
  DO_TEST(nnc_open_rational_segment_relations);
  DO_TEST(nnc_half_closed_rational_segment_relations);
  DO_TEST(nnc_open_halfline_with_orthogonal_line);
  DO_TEST(pending_generator_enlargement_relations);
  DO_TEST(generator_cut_and_dimension_relation_history);
END_MAIN
