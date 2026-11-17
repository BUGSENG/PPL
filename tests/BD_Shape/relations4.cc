/* Test BD_Shape::relation_with().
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
#include <array>

namespace {

/*! @verifies PPL-SPEC-001067 */
bool
positive_coordinate_sum_excludes_negative_upper_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A - B <= 3);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B <= -1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
positive_coordinate_sum_implies_nonnegative_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A - B <= 3);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B >= 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
positive_coordinate_sum_excludes_zero_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A - B <= 3);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B == 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
signed_coordinate_sum_crosses_zero_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= -1);
  cs.insert(B >= 0);
  cs.insert(A - B <= 3);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B == 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
mixed_weight_objective_crosses_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 2);
  cs.insert(B <= 3);
  cs.insert(A - B >= -2);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(B - 4*A >= 1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(B - 4*A >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
positive_weight_objective_crosses_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 2);
  cs.insert(B <= 3);
  cs.insert(A - B >= -2);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(B + 4*A == 5);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(B + 4*A == 5) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
weighted_upper_bounds_exclude_strict_external_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 2);
  cs.insert(B <= 3);
  cs.insert(A - B >= -2);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(B + 4*A > 14);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(B + 4*A > 14) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
weighted_upper_bounds_exclude_closed_external_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 2);
  cs.insert(B <= 3);
  cs.insert(A - B >= -2);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(B + 4*A >= 15);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(B + 4*A >= 15) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
rectangle_sum_implies_strictly_weaker_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 2);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B >= 1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
  @verifies PPL-SPEC-001067
*/
bool
  rectangle_sum_excludes_smaller_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 2);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B == 1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B == 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
rectangle_sum_implies_attained_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 1);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B >= 1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
singleton_sum_saturates_closed_boundary() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 3);
  cs.insert(B <= 3);
  cs.insert(B >= 3);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B >= 6);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B >= 6) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
rectangle_corner_touches_sum_lower_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 1);
  cs.insert(B <= 3);
  cs.insert(B >= 1);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B >= 6);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B >= 6) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
rectangle_sum_excludes_larger_lower_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 1);
  cs.insert(B <= 3);
  cs.insert(B >= 1);

  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A + B >= 8);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A + B >= 8) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
fixed_difference_objective_saturates_excluded_strict_boundary() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs;
  cs.insert(A - B == 3);
  cs.insert(B == 1);
  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(A - 2*B > 2);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A - 2*B > 2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint()
    && Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
upper_bounded_objective_excludes_strictly_larger_threshold() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A - B <= 3);
  cs.insert(A <= 1);
  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(2*A - B > 4);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(2*A - B > 4) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
lower_bounded_objective_excludes_strictly_smaller_threshold() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A - B >= 3);
  cs.insert(A >= 1);
  TBD_Shape bds(cs);

  Poly_Con_Relation rel = bds.relation_with(2*A - B < 4);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(2*A - B < 4) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}


/*! @verifies PPL-SPEC-001068 */
bool
proper_congruence_functional_relations() {
  const Variable A(0);
  const Variable B(1);
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  Constraint_System segment_constraints(A - B == 1);
  segment_constraints.insert(B >= 0);
  segment_constraints.insert(B <= 2);
  TBD_Shape segment(segment_constraints);
  const TBD_Shape saved_segment(segment);
  Generator_System endpoints;
  endpoints.insert(point(A));
  endpoints.insert(point(3*A + 2*B));
  const C_Polyhedron literal_segment(endpoints);
  if (segment.space_dimension() != 2 || !segment.OK()
      || C_Polyhedron(segment) != literal_segment)
    return false;

  // A-B is fixed at 1. On this literal segment, 2*A-B = B+2
  // takes every value in [2,4], including 3 but no value in 1+5*Z.
  const std::array<Congruence, 4> queries = {{
    (A - B %= 1) / 2, (A - B %= 0) / 2,
    (2*A - B %= 0) / 3, (2*A - B %= 1) / 5
  }};
  const std::array<Poly_Con_Relation, 4> expected = {{
    included, disjoint, intersects, disjoint
  }};
  for (unsigned i = 0; i != 4; ++i) {
    const Poly_Con_Relation result = segment.relation_with(queries[i]);
    using namespace IO_Operators;
    nout << "BD congruence segment: case=" << i
         << ", relation=" << result << ", expected=" << expected[i] << '\n';
    if (result != expected[i] || segment.space_dimension() != 2
        || !segment.OK() || segment != saved_segment
        || C_Polyhedron(segment) != literal_segment)
      return false;
  }

  Constraint_System strip_constraints(A - B >= 1);
  strip_constraints.insert(A - B <= 3);
  TBD_Shape strip(strip_constraints);
  const TBD_Shape saved_strip(strip);
  Generator_System strip_generators;
  strip_generators.insert(point(A));
  strip_generators.insert(point(3*A));
  strip_generators.insert(line(A + B));
  const C_Polyhedron literal_strip(strip_generators);
  if (strip.space_dimension() != 2 || !strip.OK()
      || C_Polyhedron(strip) != literal_strip)
    return false;
  // The exact image [1,3] misses 4*Z and meets 1+4*Z only at its
  // lower endpoint; the rest of the strip is noncongruent.
  const std::array<Congruence, 2> strip_queries = {{
    (A - B %= 0) / 4, (A - B %= 1) / 4
  }};
  const std::array<Poly_Con_Relation, 2> strip_expected = {{ disjoint, intersects }};
  for (unsigned i = 0; i != 2; ++i) {
    const Poly_Con_Relation result = strip.relation_with(strip_queries[i]);
    using namespace IO_Operators;
    nout << "BD congruence strip: case=" << i
         << ", relation=" << result
         << ", expected=" << strip_expected[i] << '\n';
    if (result != strip_expected[i] || strip.space_dimension() != 2
        || !strip.OK() || strip != saved_strip
        || C_Polyhedron(strip) != literal_strip)
      return false;
  }
  return true;
}


/*! @verifies PPL-SPEC-001067 */
bool
correlated_polygon_boundary_relations() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System bounds(B >= 0);
  bounds.insert(A >= B);
  bounds.insert(A <= 2);
  bounds.insert(A - B <= 1);
  TBD_Shape shape(bounds);
  const TBD_Shape saved_shape(shape);
  Generator_System vertices;
  vertices.insert(point(0*A + 0*B));
  vertices.insert(point(A));
  vertices.insert(point(2*A + B));
  vertices.insert(point(2*A + 2*B));
  const C_Polyhedron literal_polygon(vertices);
  if (shape.space_dimension() != 2 || !shape.OK()
      || C_Polyhedron(shape) != literal_polygon)
    return false;

  // Values of 2*A-B at the four vertices are 0, 2, 3 and 2.
  // Both extrema are attained, so a strict endpoint inequality
  // excludes a genuine face without excluding the entire polygon.
  const Linear_Expression expression = 2*A - B;
  const std::array<Constraint, 6> queries = {{
    expression >= 0, expression > 0, expression <= 3,
    expression < 3, expression > 3, expression == 3
  }};
  const std::array<Poly_Con_Relation, 6> expected = {{
    Poly_Con_Relation::is_included(),
    Poly_Con_Relation::strictly_intersects(),
    Poly_Con_Relation::is_included(),
    Poly_Con_Relation::strictly_intersects(),
    Poly_Con_Relation::is_disjoint(),
    Poly_Con_Relation::strictly_intersects()
  }};
  for (unsigned i = 0; i != 6; ++i) {
    const Poly_Con_Relation result = shape.relation_with(queries[i]);
    using namespace IO_Operators;
    nout << "BD polygon boundary: case=" << i
         << ", relation=" << result << ", expected=" << expected[i] << '\n';
    if (result != expected[i] || shape.space_dimension() != 2
        || !shape.OK() || shape != saved_shape
        || C_Polyhedron(shape) != literal_polygon)
      return false;
  }
  return true;
}


/*! @verifies PPL-SPEC-001069 */
bool
wedge_and_strip_generator_relations() {
  const Variable A(0);
  const Variable B(1);
  Constraint_System bounds(B >= 0);
  bounds.insert(A - B >= 0);
  bounds.insert(A - B <= 1);
  TBD_Shape wedge(bounds);
  const TBD_Shape saved_wedge(wedge);
  Generator_System generators;
  generators.insert(point(0*A + 0*B));
  generators.insert(point(A));
  generators.insert(ray(A + B));
  const C_Polyhedron literal_wedge(generators);
  if (wedge.space_dimension() != 2 || !wedge.OK()
      || C_Polyhedron(wedge) != literal_wedge)
    return false;

  // Points satisfy B>=0 and 0<=A-B<=1. Recession directions must
  // satisfy dB>=0 and dA=dB; a line also needs the opposite direction.
  const std::array<Generator, 7> queries = {{
    point(0*A + 0*B), point(2*A + B), point(B),
    ray(A + B), ray(A), ray(B), line(A + B)
  }};
  const std::array<Poly_Gen_Relation, 7> expected = {{
    Poly_Gen_Relation::subsumes(), Poly_Gen_Relation::subsumes(),
    Poly_Gen_Relation::nothing(), Poly_Gen_Relation::subsumes(),
    Poly_Gen_Relation::nothing(), Poly_Gen_Relation::nothing(),
    Poly_Gen_Relation::nothing()
  }};
  for (unsigned i = 0; i != 7; ++i) {
    const Poly_Gen_Relation result = wedge.relation_with(queries[i]);
    using namespace IO_Operators;
    nout << "BD wedge generator: case=" << i
         << ", relation=" << result << ", expected=" << expected[i] << '\n';
    if (result != expected[i] || wedge.space_dimension() != 2
        || !wedge.OK() || wedge != saved_wedge
        || C_Polyhedron(wedge) != literal_wedge)
      return false;
  }

  Constraint_System strip_bounds(A - B >= 0);
  strip_bounds.insert(A - B <= 1);
  TBD_Shape strip(strip_bounds);
  const TBD_Shape saved_strip(strip);
  Generator_System strip_generators;
  strip_generators.insert(point(0*A + 0*B));
  strip_generators.insert(point(A));
  strip_generators.insert(line(A + B));
  const C_Polyhedron literal_strip(strip_generators);
  if (strip.space_dimension() != 2 || !strip.OK()
      || C_Polyhedron(strip) != literal_strip)
    return false;
  const Poly_Gen_Relation result = strip.relation_with(line(A + B));
  using namespace IO_Operators;
  nout << "BD strip generator: case=0, relation=" << result
       << ", expected=" << Poly_Gen_Relation::subsumes() << '\n';
  return result == Poly_Gen_Relation::subsumes()
    && strip.space_dimension() == 2 && strip.OK()
    && strip == saved_strip && C_Polyhedron(strip) == literal_strip;
}


/*!
  @verifies PPL-SPEC-001069
*/
bool literal_generator_relation(const TBD_Shape& source,
                                 const Generator& generator, bool included) {
  const Generator saved(generator);
  const Poly_Gen_Relation expected = included ? Poly_Gen_Relation::subsumes()
                                             : Poly_Gen_Relation::nothing();
  return source.relation_with(generator) == expected
    && generator.is_equivalent_to(saved) && generator.OK();
}
/*!
  @verifies PPL-SPEC-001069
*/
bool coupled_equalities_require_every_generator_to_preserve_both_invariants() {
  const Variable A(0), B(1), C(2), D(3);
  TBD_Shape source(4);
  source.add_constraint(A - B == 2);
  source.add_constraint(C - A == 3);
  const TBD_Shape saved(source);
  return literal_generator_relation(source, point(2*A + 5*C), true)
    && literal_generator_relation(source, closure_point(2*A + 5*C), true)
    && literal_generator_relation(source, point(2*A + 4*C), false)
    && literal_generator_relation(source, point(2*A + B + 5*C), false)
    && literal_generator_relation(source, ray(A + B + C), true)
    && literal_generator_relation(source, line(-3*(A + B + C)), true)
    && literal_generator_relation(source, ray(A + B), false)
    && literal_generator_relation(source, line(A + B), false)
    && literal_generator_relation(source, line(D), true)
    && literal_generator_relation(source, ray(-D), true)
    && source == saved;
}
/*!
  @verifies PPL-SPEC-001069
*/
bool bounded_box_faces_accept_only_free_axis_recession_generators() {
  const Variable A(0), B(1), C(2), D(3);
  TBD_Shape source(4);
  source.add_constraint(A >= -2); source.add_constraint(A <= 3);
  source.add_constraint(B >= 1); source.add_constraint(B <= 4);
  return literal_generator_relation(source, point(2*B), true)
    && literal_generator_relation(source, point(-2*A + B), true)
    && literal_generator_relation(source, closure_point(3*A + 4*B), true)
    && literal_generator_relation(source, point(-3*A + 2*B), false)
    && literal_generator_relation(source, point(4*A + 2*B), false)
    && literal_generator_relation(source, point(), false)
    && literal_generator_relation(source, ray(A), false)
    && literal_generator_relation(source, ray(-A), false)
    && literal_generator_relation(source, line(B), false)
    && literal_generator_relation(source, line(C - D), true)
    && literal_generator_relation(source, ray(-C + D), true);
}
/*!
  @verifies PPL-SPEC-001069
*/
bool signed_wedge_tangent_cone_separates_rays_from_lines() {
  const Variable A(0), B(1), C(2), D(3);
  TBD_Shape source(4);
  source.add_constraint(A >= -2); source.add_constraint(B <= 3);
  source.add_constraint(C - A == 2);
  // The literal recession cone has a>=0,b<=0,c=+1*a,D free;
  // its lineality space has a=b=c=0, with only D free.
  return literal_generator_relation(source, point(-2*A + 3*B), true)
    && literal_generator_relation(source, point(3*A - B + 5*C), true)
    && literal_generator_relation(source, point(A - B + 2*C), false)
    && literal_generator_relation(source, ray(A + C), true)
    && literal_generator_relation(source, ray(-B), true)
    && literal_generator_relation(source, ray(D), true)
    && literal_generator_relation(source, ray(-(A + C)), false)
    && literal_generator_relation(source, ray(B), false)
    && literal_generator_relation(source, ray(A), false)
    && literal_generator_relation(source, line(A + C), false)
    && literal_generator_relation(source, line(B), false)
    && literal_generator_relation(source, line(D), true);
}
/*!
  @verifies PPL-SPEC-001069
*/
bool large_rational_generators_compare_exactly_against_integer_affine_faces() {
  const Variable A(0), B(1);
  const unsigned int exponent = std::numeric_limits<Coefficient>::is_bounded
    ? std::min(100, std::numeric_limits<Coefficient>::digits - 3) : 100;
  Coefficient divisor(1);
  mul_2exp_assign(divisor, divisor, exponent);
  divisor += 1;
  const Coefficient numerator_a = 2*divisor + 3;
  TBD_Shape source(4);
  source.add_constraint(A - B == 2);
  // The first point satisfies the literal equation exactly. Increasing A's
  // numerator by1 changes that equation by1/divisor, even in native target
  // instances whose stored integer face itself is exactly representable.
  const Linear_Expression exact(numerator_a*A + 3*B);
  const Linear_Expression outside((numerator_a + 1)*A + 3*B);
  const Generator positive = point(exact, divisor);
  const Generator negative = closure_point(-exact, -divisor);
  return literal_generator_relation(source, positive, true)
    && literal_generator_relation(source, negative, true)
    && literal_generator_relation(source, point(outside, divisor), false)
    && literal_generator_relation(source, closure_point(outside, divisor), false)
    && literal_generator_relation(source, ray(A + B), true)
    && literal_generator_relation(source, line(-7*(A + B)), true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(positive_coordinate_sum_excludes_negative_upper_halfspace);
  DO_TEST(positive_coordinate_sum_implies_nonnegative_halfspace);
  DO_TEST(positive_coordinate_sum_excludes_zero_equality);
  DO_TEST(signed_coordinate_sum_crosses_zero_equality);
  DO_TEST(mixed_weight_objective_crosses_halfspace);
  DO_TEST(positive_weight_objective_crosses_equality);
  DO_TEST(weighted_upper_bounds_exclude_strict_external_halfspace);
  DO_TEST(weighted_upper_bounds_exclude_closed_external_halfspace);
  DO_TEST(rectangle_sum_implies_strictly_weaker_lower_bound);
  DO_TEST(rectangle_sum_excludes_smaller_equality);
  DO_TEST(rectangle_sum_implies_attained_lower_bound);
  DO_TEST(singleton_sum_saturates_closed_boundary);
  DO_TEST(rectangle_corner_touches_sum_lower_halfspace);
  DO_TEST(rectangle_sum_excludes_larger_lower_halfspace);
  DO_TEST(fixed_difference_objective_saturates_excluded_strict_boundary);
  DO_TEST(upper_bounded_objective_excludes_strictly_larger_threshold);
  DO_TEST(lower_bounded_objective_excludes_strictly_smaller_threshold);
  DO_TEST(proper_congruence_functional_relations);
  DO_TEST(correlated_polygon_boundary_relations);
  DO_TEST(wedge_and_strip_generator_relations);
  DO_TEST(coupled_equalities_require_every_generator_to_preserve_both_invariants);
  DO_TEST(bounded_box_faces_accept_only_free_axis_recession_generators);
  DO_TEST(signed_wedge_tangent_cone_separates_rays_from_lines);
  DO_TEST(large_rational_generators_compare_exactly_against_integer_affine_faces);
END_MAIN
