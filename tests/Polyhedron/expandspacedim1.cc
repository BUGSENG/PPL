/* Test Polyhedron::expand_space_dimension().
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
#include <initializer_list>

namespace {

// Test with a universe polyhedron.
bool
test01() {
  Variable A(0);

  C_Polyhedron ph1(3);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 1);

  C_Polyhedron known_result(4);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(A, 1) ***");

  return ok;
}

// Test with an empty polyhedron.
bool
test02() {
  //  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(3, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(B, 1);

  C_Polyhedron known_result(4, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(B, 1) ***");

  return ok;
}

// Test trivial expansion.
bool
test03() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 0);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A + B <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(A, 0) ***");

  return ok;
}

// Test with given generators.
bool
test04() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point(A));
  ph1.add_generator(point(A + B));
  ph1.add_generator(point(B));

  print_generators(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 1);

  C_Polyhedron known_result(3, EMPTY);
  known_result.add_generator(point(A + C));
  known_result.add_generator(point(A + B));
  known_result.add_generator(point(A + B + C));
  known_result.add_generator(point(B));
  known_result.add_generator(point(B + C));

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after ph1.expand_space_dimension(A, 1) ***");

  return ok;
}

// Test with given constraints.
bool
test05() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 1);

  C_Polyhedron known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A + B <= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C + B <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(A, 1) ***");

  return ok;
}

// Test using constraints expanding 2 dimensions.
bool
test06() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 2);

  C_Polyhedron known_result(4);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A + B <= 2);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(C + B <= 2);
  known_result.add_constraint(D >= 0);
  known_result.add_constraint(D + B <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.expand_space_dimension(A, 2) ***");

  return ok;
}

// Test using constraints with equality constraint.
bool
test07() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  C_Polyhedron ph1(3);
  ph1.add_constraint(A <= 1);
  ph1.add_constraint(C == 1);
  ph1.add_constraint(A + B >= 1);
  ph1.add_constraint(B <= 1);

  print_constraints(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(A, 1);
  ph1.expand_space_dimension(C, 1);

  C_Polyhedron known_result(5);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(A + B >= 1);
  known_result.add_constraint(C == 1);
  known_result.add_constraint(E == 1);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(D <= 1);
  known_result.add_constraint(D + B >= 1);

  bool ok = (ph1 == known_result);

  print_constraints(ph1,
                    "*** after ph1.expand_space_dimension(A, 1);"
                    " ph1.expand_space_dimension(C, 1) ***");

  return ok;
}

// Test as given in [GopanDMDRS04] on page 519.
bool
test08() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point(A + 2*B));
  ph1.add_generator(point(A + 3*B));
  ph1.add_generator(point(A + 4*B));

  print_generators(ph1, "*** ph1 ***");

  ph1.expand_space_dimension(B, 1);

  C_Polyhedron known_result(3, EMPTY);
  known_result.add_generator(point(A + 2*B + 2*C));
  known_result.add_generator(point(A + 2*B + 3*C));
  known_result.add_generator(point(A + 2*B + 4*C));
  known_result.add_generator(point(A + 3*B + 2*C));
  known_result.add_generator(point(A + 3*B + 3*C));
  known_result.add_generator(point(A + 3*B + 4*C));
  known_result.add_generator(point(A + 4*B + 2*C));
  known_result.add_generator(point(A + 4*B + 3*C));
  known_result.add_generator(point(A + 4*B + 4*C));

  bool ok = (ph1 == known_result);

  print_generators(ph1, "*** after ph1.expand_space_dimension(A, 2) ***");

  return ok;
}



bool
expansion_pending_constraint_fiber() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron actual(2), expected(4);
  actual.add_constraint(A >= 0);
  actual.add_constraint(B >= 0);
  actual.add_constraint(A+B <= 3);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.add_constraint(A <= 1);
  actual.expand_space_dimension(A, 2);
  expected.add_constraint(B >= 0);
  for (Variable v : {A, C, D}) {
    expected.add_constraint(v >= 0);
    expected.add_constraint(v <= 1);
    expected.add_constraint(v+B <= 3);
  }
  return actual == expected && actual.OK();
}

bool
expansion_pending_generator_fiber() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System gs;
  gs.insert(point());
  gs.insert(point(2*A));
  gs.insert(point(2*B));
  C_Polyhedron actual(gs), expected(4);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.add_generator(point(4*A));
  actual.expand_space_dimension(A, 2);
  // The enlarged source triangle is A+2*B<=4. Each independent
  // copy has that same bound against B, with no constraint between copies.
  expected.add_constraint(B >= 0);
  for (Variable v : {A, C, D}) {
    expected.add_constraint(v >= 0);
    expected.add_constraint(v+2*B <= 4);
  }
  return actual == expected && actual.OK();
}

bool
expansion_free_line_coordinates() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System gs;
  gs.insert(point(2*B));
  gs.insert(line(A));
  C_Polyhedron actual(gs), expected(4);
  actual.expand_space_dimension(A, 2);
  expected.add_constraint(B == 2);
  // A,C,D remain independent lines, not a single shared line.
  Generator_System literal;
  literal.insert(point(2*B));
  literal.insert(line(A));
  literal.insert(line(C));
  literal.insert(line(D));
  return actual == expected && actual == C_Polyhedron(literal) && actual.OK();
}

bool
expansion_sequential_relational_copies() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron actual(2), expected(4);
  actual.add_constraint(A >= 0);
  actual.add_constraint(B >= 0);
  actual.add_constraint(A+B <= 2);
  actual.expand_space_dimension(A, 1);
  actual.minimized_generators();
  actual.expand_space_dimension(B, 1);
  for (Variable v : {A, B, C, D}) {
    expected.add_constraint(v >= 0);
  }
  for (Variable first : {A, C}) {
    for (Variable second : {B, D}) {
      expected.add_constraint(first+second <= 2);
    }
  }
  return actual == expected && actual.OK();
}

bool
expansion_affine_copy_then_project_original() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  C_Polyhedron actual(3);
  actual.add_constraint(A-B == 1);
  actual.add_constraint(B-C == 2);
  actual.add_constraint(C >= -1);
  actual.add_constraint(C <= 3);
  actual.minimized_generators();
  actual.expand_space_dimension(B, 2);
  actual.remove_space_dimensions(Variables_Set(B));
  // Old C,D,E now occupy B,C,D. Eliminating old B keeps A=oldC+3
  // and both copies equal to oldC+2.
  C_Polyhedron expected(4);
  expected.add_constraint(A-B == 3);
  expected.add_constraint(C-B == 2);
  expected.add_constraint(D-B == 2);
  expected.add_constraint(B >= -1);
  expected.add_constraint(B <= 3);
  return actual == expected && actual.OK();
}

bool
expansion_mixed_sign_equality() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron actual(2), expected(3);
  actual.add_constraint(A-B == 0);
  actual.expand_space_dimension(A, 1);
  // Independent substitution replaces A by C in the copied equality.
  expected.add_constraint(A-B == 0);
  expected.add_constraint(C-B == 0);
  return actual == expected && actual.OK();
}

bool
expansion_cached_affine_equality() {
  const Variable A(0), B(1), C(2), D(3);
  C_Polyhedron actual(2), expected(4);
  actual.add_constraint(3*A-2*B == 1);
  actual.add_constraint(B >= 0);
  actual.add_constraint(B <= 3);
  actual.minimized_constraints();
  actual.minimized_generators();
  actual.expand_space_dimension(A, 2);
  expected.add_constraint(3*A-2*B == 1);
  expected.add_constraint(3*C-2*B == 1);
  expected.add_constraint(3*D-2*B == 1);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 3);
  // Each copy is the same unique affine value (1+2*B)/3.
  return actual == expected && actual.OK();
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
  DO_TEST(expansion_pending_constraint_fiber);
  DO_TEST(expansion_pending_generator_fiber);
  DO_TEST(expansion_free_line_coordinates);
  DO_TEST(expansion_sequential_relational_copies);
  DO_TEST(expansion_affine_copy_then_project_original);
  DO_TEST(expansion_mixed_sign_equality);
  DO_TEST(expansion_cached_affine_equality);
END_MAIN
