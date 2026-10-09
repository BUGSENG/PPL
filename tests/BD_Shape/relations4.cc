/* Test BD_Shape::relation_with().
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
#include <array>

namespace {

bool
test01() {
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

bool
test02() {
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

bool
test03() {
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

bool
test04() {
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

bool
test05() {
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

bool
test06() {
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

bool
test07() {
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

bool
test08() {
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

bool
test09() {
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

bool
  test10() {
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

bool
test11() {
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

bool
test12() {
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

bool
test13() {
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

bool
test14() {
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

bool
test15() {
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

bool
test16() {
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

bool
test17() {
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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
  DO_TEST(test10);
  DO_TEST(test11);
  DO_TEST(test12);
  DO_TEST(test13);
  DO_TEST(test14);
  DO_TEST(test15);
  DO_TEST(test16);
  DO_TEST(test17);
  DO_TEST(proper_congruence_functional_relations);
  DO_TEST(correlated_polygon_boundary_relations);
  DO_TEST(wedge_and_strip_generator_relations);
END_MAIN
