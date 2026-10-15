/* Test Octagonal_Shape::relation_with(g): we verify that a generator
   is not subsumed by an empty octagon.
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
test01() {
  Variable x(0);

  TOctagonal_Shape oct(2, EMPTY);

  print_constraints(oct, "*** oct ***");

  Generator g = point(x);

  print_generator(g, "*** g ***");

  Poly_Gen_Relation rel = oct.relation_with(g);

  using namespace IO_Operators;
  nout << "oct.relation_with(v(A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test02() {
  TOctagonal_Shape oct;
  print_constraints(oct, "*** oct ***");

  Generator g = point();

  print_generator(g, "*** g ***");

  Poly_Gen_Relation rel = oct.relation_with(g);

  using namespace IO_Operators;
  nout << "oct.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::subsumes();

  return rel == known_result;
}

bool
test03() {
  Variable A(0);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 0);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(point(2*A));

  using namespace IO_Operators;
  nout << "oct.relation_with(point(2*A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A + B >= 0);
  oct.add_constraint(B >= 0);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel1 = oct.relation_with(point(B));

  using namespace IO_Operators;
  nout << "oct.relation_with(point(B)) == " << rel1 << endl;

  Poly_Gen_Relation rel2 = oct.relation_with(point(-B));

  nout << "oct.relation_with(point(-B)) == " << rel2 << endl;

  Poly_Gen_Relation known_result1 = Poly_Gen_Relation::subsumes();
  Poly_Gen_Relation known_result2 = Poly_Gen_Relation::nothing();

  return rel1 == known_result1 && rel2 == known_result2;
}

bool
test05() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B == 1);
  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(ray(-A));

  using namespace IO_Operators;
  nout << "oct.relation_with(ray(-A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test06() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 0);
  oct.add_constraint(B == 1);
  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(ray(-A));

  using namespace IO_Operators;
  nout << "oct.relation_with(ray(-A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::subsumes();

  return rel == known_result;
}

bool
test07() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 0);
  oct.add_constraint(B >= -1);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(line(A));

  using namespace IO_Operators;
  nout << "oct.relation_with(line(A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test08() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 0);
  oct.add_constraint(B >= -1);
  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(line(-A));

  using namespace IO_Operators;
  nout << "oct.relation_with(line(A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test09() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct  (2);
  oct.add_constraint(A <= 0);
  oct.add_constraint(B == 2);

  print_constraints(oct , "*** oct       ***");

  Poly_Gen_Relation rel = oct.relation_with(closure_point(A));

  using namespace IO_Operators;
  nout << "oct.relation_with(line(A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test10() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 2);
  oct.add_constraint(A + B <= 3);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(ray(A + B));

  using namespace IO_Operators;
  nout << "oct.relation_with(ray(A + B)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test11() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= 2);
  oct.add_constraint(A + B <= 3);
  oct.add_constraint(A - B >= 0);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(ray(-2*B));

  using namespace IO_Operators;
  nout << "oct.relation_with(ray(-2*B)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::subsumes();

  return rel == known_result;
}

bool
test12() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // Octagon::relation_with(g):
    // it is illegal to use a generator that is
    // dimensional incompatible with the OS.
    Poly_Gen_Relation rel = oc.relation_with(ray(C));
    (void) rel;
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

bool
test13() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A <= 2);
  oct.add_constraint(A + B <= 3);
  oct.add_constraint(A - B >= 0);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(line(-2*B));

  using namespace IO_Operators;
  nout << "oct.relation_with(line(-2*B)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test14() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A + B == 3);
  oct.add_constraint(A - B == 0);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(line(-2*B));

  using namespace IO_Operators;
  nout << "oct.relation_with(line(-2*B)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test15() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A - B == 0);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(line(2*B));

  using namespace IO_Operators;
  nout << "oct.relation_with(line(2*B)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test16() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A - B <= 0);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(point(A + 2*B));

  using namespace IO_Operators;
  nout << "oct.relation_with(point(A + 2*B)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::subsumes();

  return rel == known_result;
}

bool
test17() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A <= 0);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(point(A + 2*B));

  using namespace IO_Operators;
  nout << "oct.relation_with(point(A + 2*B)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test18() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B - A <= 0);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(line(B - 3*A + 5));

  using namespace IO_Operators;
  nout << "oct.relation_with(line(B - 3*A + 5)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test19() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(B <= 2);

  print_constraints(oct, "*** oct ***");

  Poly_Gen_Relation rel = oct.relation_with(line(2*B));

  using namespace IO_Operators;
  nout << "oct.relation_with(line(-2*B)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test20() {
  // A 1D empty shape that is not in minimal form and the point is the origin.
  Variable A(0);

  TOctagonal_Shape oct(1);
  oct.add_constraint(A <= 0);
  oct.add_constraint(A >= 1);

  Generator g = point();
  Poly_Gen_Relation rel = oct.relation_with(g);

  print_constraints(oct, "*** oct ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test21() {
  // A single point does not subsume another (different) point.
  Variable A(0);

  TOctagonal_Shape oct(1);
  oct.add_constraint(A == 1);

  Generator g = point();
  Poly_Gen_Relation rel = oct.relation_with(g);

  print_constraints(oct, "*** oct ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

// Exact mathematical support and recession tests for relational octagons.
// Point/closure-point coordinates are rational. Rays need n*d <= 0;
// lines need n*d == 0 for every defining inequality n*x <= c.
bool
check_relational_generator(const Constraint_System& cs,
                           const Generator& g, bool subsumed,
                           dimension_type space_dim) {
  TOctagonal_Shape actual(space_dim);
  actual.add_constraints(cs);
  C_Polyhedron reference(space_dim);
  reference.add_constraints(cs);
  const Poly_Gen_Relation expected = subsumed
    ? Poly_Gen_Relation::subsumes() : Poly_Gen_Relation::nothing();
  const Poly_Gen_Relation result = actual.relation_with(g);
  const bool geometry_ok
    = C_Polyhedron(actual.constraints()) == reference;
  using namespace IO_Operators;
  nout << "relational generator: " << g
       << ", result=" << result << ", expected=" << expected
       << ", geometry_ok=" << geometry_ok << '\n';
  return geometry_ok && result == expected
    && reference.relation_with(g) == expected && actual.OK();
}

bool
sum_equality_generators() {
  const Variable A(0), B(1), C(2);
  Constraint_System cs;
  cs.insert(A + B == 3);
  bool ok = true;
  // Nonzero equality offset must affect points but not recession directions.
  ok = check_relational_generator(cs, point(3*A), true, 3) && ok;
  ok = check_relational_generator(cs, point(A + 5*B, 2), true, 3) && ok;
  ok = check_relational_generator(cs, closure_point(3*B), true, 3) && ok;
  ok = check_relational_generator(cs, point(A + B), false, 3) && ok;
  ok = check_relational_generator(cs, point(3*A + B), false, 3) && ok;
  ok = check_relational_generator(cs, line(A - B), true, 3) && ok;
  ok = check_relational_generator(cs, ray(B - A), true, 3) && ok;
  ok = check_relational_generator(cs, line(A + B), false, 3) && ok;
  ok = check_relational_generator(cs, ray(A + B), false, 3) && ok;
  ok = check_relational_generator(cs, ray(-A - B), false, 3) && ok;
  ok = check_relational_generator(cs, line(C), true, 3) && ok;
  ok = check_relational_generator(cs, ray(-C), true, 3) && ok;
  return ok;
}

bool
oriented_halfspace_generators() {
  const Variable A(0), B(1);
  bool ok = true;
  for (int a = -1; a <= 1; a += 2) {
    for (int b = -1; b <= 1; b += 2) {
      const Linear_Expression normal = a*A + b*B;
      const Linear_Expression tangent = b*A - a*B;
      Constraint_System cs;
      cs.insert(normal <= 3);
      // normal*(normal/2) = 1; boundary, inside and outside are 3, 2, 4.
      ok = check_relational_generator(cs, point(3*normal, 2), true, 2) && ok;
      ok = check_relational_generator(cs, closure_point(3*normal, 2), true, 2) && ok;
      ok = check_relational_generator(cs, point(normal), true, 2) && ok;
      ok = check_relational_generator(cs, point(2*normal), false, 2) && ok;
      // The absent B coordinate is zero, so this boundary point has dimension 1.
      ok = check_relational_generator(cs, point(3*a*A), true, 2) && ok;
      ok = check_relational_generator(cs, line(tangent), true, 2) && ok;
      ok = check_relational_generator(cs, ray(tangent), true, 2) && ok;
      ok = check_relational_generator(cs, ray(-normal), true, 2) && ok;
      ok = check_relational_generator(cs, ray(normal), false, 2) && ok;
      ok = check_relational_generator(cs, line(normal), false, 2) && ok;
    }
  }
  return ok;
}

bool
sum_strip_generators() {
  const Variable A(0), B(1);
  Constraint_System cs;
  cs.insert(A + B >= 1);
  cs.insert(A + B <= 3);
  bool ok = true;
  ok = check_relational_generator(cs, point(A + B, 2), true, 2) && ok;
  ok = check_relational_generator(cs, point(3*A + 3*B, 2), true, 2) && ok;
  ok = check_relational_generator(cs, closure_point(A + B), true, 2) && ok;
  ok = check_relational_generator(cs, point(), false, 2) && ok;
  ok = check_relational_generator(cs, point(2*A + 2*B), false, 2) && ok;
  ok = check_relational_generator(cs, line(A - B), true, 2) && ok;
  ok = check_relational_generator(cs, ray(A - B), true, 2) && ok;
  ok = check_relational_generator(cs, ray(A + B), false, 2) && ok;
  ok = check_relational_generator(cs, ray(-A - B), false, 2) && ok;
  return ok;
}


bool literal_generator_relation(const TOctagonal_Shape& source,
                                 const Generator& generator, bool included) {
  const Generator saved(generator);
  const Poly_Gen_Relation expected = included ? Poly_Gen_Relation::subsumes()
                                             : Poly_Gen_Relation::nothing();
  return source.relation_with(generator) == expected
    && generator.is_equivalent_to(saved) && generator.OK();
}
bool coupled_equalities_require_every_generator_to_preserve_both_invariants() {
  const Variable A(0), B(1), C(2), D(3);
  TOctagonal_Shape source(4);
  source.add_constraint(A + B == 2);
  source.add_constraint(C - A == 3);
  const TOctagonal_Shape saved(source);
  return literal_generator_relation(source, point(2*A + 5*C), true)
    && literal_generator_relation(source, closure_point(2*A + 5*C), true)
    && literal_generator_relation(source, point(2*A + 4*C), false)
    && literal_generator_relation(source, point(2*A + B + 5*C), false)
    && literal_generator_relation(source, ray(A - B + C), true)
    && literal_generator_relation(source, line(-3*(A - B + C)), true)
    && literal_generator_relation(source, ray(A - B), false)
    && literal_generator_relation(source, line(A - B), false)
    && literal_generator_relation(source, line(D), true)
    && literal_generator_relation(source, ray(-D), true)
    && source == saved;
}
bool bounded_box_faces_accept_only_free_axis_recession_generators() {
  const Variable A(0), B(1), C(2), D(3);
  TOctagonal_Shape source(4);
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
bool signed_wedge_tangent_cone_separates_rays_from_lines() {
  const Variable A(0), B(1), C(2), D(3);
  TOctagonal_Shape source(4);
  source.add_constraint(A >= -2); source.add_constraint(B <= 3);
  source.add_constraint(C + A == 2);
  // The literal recession cone has a>=0,b<=0,c=-1*a,D free;
  // its lineality space has a=b=c=0, with only D free.
  return literal_generator_relation(source, point(-2*A + 3*B + 4*C), true)
    && literal_generator_relation(source, point(3*A - B - C), true)
    && literal_generator_relation(source, point(A - B + 2*C), false)
    && literal_generator_relation(source, ray(A - C), true)
    && literal_generator_relation(source, ray(-B), true)
    && literal_generator_relation(source, ray(D), true)
    && literal_generator_relation(source, ray(-(A - C)), false)
    && literal_generator_relation(source, ray(B), false)
    && literal_generator_relation(source, ray(A), false)
    && literal_generator_relation(source, line(A - C), false)
    && literal_generator_relation(source, line(B), false)
    && literal_generator_relation(source, line(D), true);
}
bool large_rational_generators_compare_exactly_against_integer_affine_faces() {
  const Variable A(0), B(1);
  Coefficient divisor(1); divisor <<= 100; divisor += 1;
  const Coefficient numerator_a = 2*divisor - 3;
  TOctagonal_Shape source(4);
  source.add_constraint(A + B == 2);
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
    && literal_generator_relation(source, ray(A - B), true)
    && literal_generator_relation(source, line(-7*(A - B)), true);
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
  DO_TEST(test18);
  DO_TEST(test19);
  DO_TEST(test20);
  DO_TEST(test21);
  DO_TEST(sum_equality_generators);
  DO_TEST(oriented_halfspace_generators);
  DO_TEST(sum_strip_generators);
  DO_TEST(coupled_equalities_require_every_generator_to_preserve_both_invariants);
  DO_TEST(bounded_box_faces_accept_only_free_axis_recession_generators);
  DO_TEST(signed_wedge_tangent_cone_separates_rays_from_lines);
  DO_TEST(large_rational_generators_compare_exactly_against_integer_affine_faces);
END_MAIN
