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

namespace {

bool
test01() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // BD_Shape::relation_with(c):
    // it is illegal to use a constraint that is
    // dimensional incompatible with the BDS.
    Poly_Con_Relation rel = bds.relation_with(C - B <= 2);
    (void) rel;
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

bool
test02() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A >= 1);

  Poly_Con_Relation rel = bds.relation_with(A - 2*B <= 2);
  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();
  print_constraints(bds, "*** bds ***");

  return rel == known_result;
}

bool
test03() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // BD_Shape::relation_with(c):
    // it is illegal to use a generator that is
    // dimensional incompatible with the BDS.
    Poly_Gen_Relation rel = bds.relation_with(ray(C));
    (void) rel;
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

bool
test04() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == -1);

  Poly_Con_Relation rel = bds.relation_with(A == 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test05() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == -1);

  Poly_Con_Relation rel = bds.relation_with(A >= 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test06() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == -1);

  Poly_Con_Relation rel = bds.relation_with(A <= -2);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A <= -2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test07() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == -1);

  Poly_Con_Relation rel = bds.relation_with(A == -1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included() &&
    Poly_Con_Relation::saturates();

  return rel == known_result;
}

bool
test08() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B == 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test09() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B >= 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test10() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B <= -2);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A <= -2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test11() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B == -1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included() &&
    Poly_Con_Relation::saturates();

  return rel == known_result;
}

bool
test12() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B == -2);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test13() {
  // A 1D empty BDS that is not in minimal form and the point is the origin.
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A <= 0);
  bds.add_constraint(A >= 1);

  Generator g = point();
  Poly_Gen_Relation rel = bds.relation_with(g);

  print_constraints(bds, "*** bds ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test14() {
  // A single point does not subsume another (different) point.
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == 1);

  Generator g = point();
  Poly_Gen_Relation rel = bds.relation_with(g);

  print_constraints(bds, "*** bds ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test15() {
  // A single point does not subsume another (different) point.
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == 1);

  Generator g = point(3*A, 2);
  Poly_Gen_Relation rel = bds.relation_with(g);

  print_constraints(bds, "*** bds ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

bool
test16() {
  // A single point does not subsume another (different) point.
  Variable A(0);

  BD_Shape<mpz_class> bds(1);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 1);

  Constraint c(2*A == 1);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test17() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 1);

  Constraint c(Linear_Expression(1) == 0);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

bool
test18() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 1);

  Congruence cg((A %= 0) / 0);
  Poly_Con_Relation rel = bds.relation_with(cg);

  print_constraints(bds, "--- bds ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test19() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B >= 0);
  bds.add_constraint(B <= 2);
  bds.add_constraint(A - B <= 1);

  Congruence cg((A + 3*B %= 1) / 10);
  Poly_Con_Relation rel = bds.relation_with(cg);

  print_constraints(bds, "--- bds ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "bds.relation_with((A + 3*B %= 1)/10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

bool
test20() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B >= 0);
  bds.add_constraint(B <= 2);
  bds.add_constraint(A - B <= 1);

  Congruence cg((A + 3*B %= 10) / 11);
  Poly_Con_Relation rel = bds.relation_with(cg);

  print_constraints(bds, "--- bds ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "bds.relation_with((A + 3*B %= 1)/10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}


// The bounds and expected relations below are exact. Use only linear
// optimization on the reference polyhedron, not its congruence query.
bool
check_congruence_interval(int lower, int upper, unsigned denominator,
                          int scale, int residue, unsigned modulus,
                          const Poly_Con_Relation& expected,
                          bool difference = false) {
  const Variable A(0), B(1);
  const Linear_Expression term
    = difference ? Linear_Expression(A-B) : Linear_Expression(A);
  Constraint_System cs;
  cs.insert(denominator*term >= lower);
  cs.insert(denominator*term <= upper);
  const C_Polyhedron reference(cs);
  TBD_Shape actual(cs);
  const Congruence cg = (scale*term %= residue) / modulus;
  const Poly_Con_Relation result = actual.relation_with(cg);
  Coefficient ln, ld, un, ud;
  bool minimum = false, maximum = false;
  const bool reference_ok = reference.minimize(term, ln, ld, minimum)
    && reference.maximize(term, un, ud, maximum) && minimum && maximum
    && ln*denominator == lower*ld && un*denominator == upper*ud
    && C_Polyhedron(actual.constraints()) == reference;
  using namespace IO_Operators;
  nout << "interval=[" << lower << ',' << upper << "]/" << denominator
       << ", scale=" << scale << ", residue=" << residue
       << ", modulus=" << modulus << ", difference=" << difference
       << ", relation=" << result << ", expected=" << expected
       << ", reference_ok=" << reference_ok << '\n';
  return reference_ok && result == expected && actual.OK();
}

bool
test21() {
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  bool ok = true;
  for (int value = -3; value <= 3; value += 3) {
    // Inclusion on negative, zero and positive lattice hyperplanes, for
    // unary points and lines with a fixed difference.
    ok = check_congruence_interval(value, value, 1, 1, 0, 3,
                                    included) && ok;
    ok = check_congruence_interval(value, value, 1, -2, 0, 6,
                                    included, true) && ok;
  }
  ok = check_congruence_interval(-2, -2, 1, 2, 2, 6, included) && ok;
  ok = check_congruence_interval(4, 4, 1, 1, 1, 3, included) && ok;
  return ok;
}

bool
test22() {
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    // [3,4] touches a multiple of 3; [4,5] lies between two multiples.
    const int touching_lower = sign < 0 ? -4 : 3;
    const int touching_upper = sign < 0 ? -3 : 4;
    const int gap_lower = sign < 0 ? -5 : 4;
    const int gap_upper = sign < 0 ? -4 : 5;
    ok = check_congruence_interval(touching_lower, touching_upper, 1,
                                    1, 0, 3, intersects) && ok;
    ok = check_congruence_interval(gap_lower, gap_upper, 1,
                                    1, 0, 3, disjoint) && ok;
    ok = check_congruence_interval(sign, sign, 1,
                                    1, 0, 3, disjoint) && ok;
  }
  ok = check_congruence_interval(-1, 1, 1, 1, 0, 3, intersects) && ok;
  if (!std::numeric_limits<TBD_Shape::coefficient_type>::is_integer) {
    // These half-integral bounds are represented exactly.
    ok = check_congruence_interval(-1, 1, 2, 1, 0, 1, intersects) && ok;
    ok = check_congruence_interval(1, 1, 2, 1, 0, 1, disjoint) && ok;
    ok = check_congruence_interval(1, 1, 2, 2, 1, 3,
                                    Poly_Con_Relation::is_included()
                                    && Poly_Con_Relation::saturates()) && ok;
  }
  return ok;
}

bool
test23() {
  const Variable A(0), B(1);
  const Congruence cg = (A %= 0) / 3;
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  bool ok = TBD_Shape(1).relation_with(cg) == intersects;
  for (dimension_type dim = 0; dim <= 1; ++dim) {
    const TBD_Shape universe(dim), empty(dim, EMPTY);
    const Congruence tautology = (Linear_Expression(0) %= 0) / 3;
    const Congruence inconsistent = (Linear_Expression(0) %= 1) / 3;
    ok = universe.relation_with(tautology) == included && ok;
    ok = universe.relation_with(inconsistent) == disjoint && ok;
    ok = empty.relation_with(tautology) == (included && disjoint) && ok;
  }
  TBD_Shape shape(1);
  shape.add_constraint(A >= 1);
  ok = shape.relation_with(cg) == intersects && ok;
  shape.add_constraint(A <= 0);
  ok = shape.relation_with(cg) == (included && disjoint) && ok;
  TBD_Shape point_shape(1);
  point_shape.add_constraint(A == 0);
  ok = point_shape.relation_with((A %= 0) / 0) == included && ok;
  try {
    point_shape.relation_with((B %= 0) / 3);
    return false;
  }
  catch (const std::invalid_argument&) {
  }
  return ok;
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
  DO_TEST(test22);
  DO_TEST(test23);
END_MAIN
