/* Test Polyhedron::is_universe().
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
  C_Polyhedron ph(3);
  print_constraints(ph, "*** ph ***");

  bool universe = ph.is_universe();

  nout << "*** ph.is_universe() ***"
       << endl
       << (universe ? "true" : "false")
       << endl;

  return universe;
}

bool
test02() {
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

bool
test03() {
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

bool
test04() {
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

bool
test05() {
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

bool
test06() {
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

bool
test07() {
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

bool
test08() {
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

bool
test09() {
  const Variable A(0), B(1);
  C_Polyhedron ph(2);
  (void) ph.minimized_generators();
  ph.add_generator(point(3*A + B));

  // A point cannot enlarge the span of the two existing coordinate lines.
  const C_Polyhedron expected(2);
  return check_universe_history(ph, expected, true, "universe, pending point");
}

bool
test10() {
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

bool
test11() {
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
END_MAIN
