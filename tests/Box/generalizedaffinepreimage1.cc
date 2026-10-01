/*Test Box::generalized_affine_preimage().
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
#include <limits>

namespace {

bool
test01() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(2*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, GREATER_OR_EQUAL,
                                  Linear_Expression(-1));
  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL,
                                 Linear_Expression(-1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -1) ***");

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(2*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, Linear_Expression(-1));
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, Linear_Expression(-1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -1) ***");

  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(4*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -B+1) ***");

  return ok;
}

bool
test04() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(4*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, B+1) ***");

  return ok;
}

bool
test05() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(2*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, 2*B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, 2*B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 2*B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 2*B+1) ***");

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(5*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -2*B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -2*B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -2*B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -2*B+1) ***");

  return ok;
}

bool
test07() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(5*A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, 3*A-2*B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, 3*A-2*B+1);

  bool ok = check_result(box, Rational_Box(ph),
                         "6.71e-8", "6.71e-8", "6.71e-8");

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, 3*A-2*B+1) ***");

  return ok;
}

bool
test08() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 5);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+1);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+1);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+1) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+1) ***");

  return ok;
}

bool
test09() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 0);
  box.add_constraint(2*C <= 1);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, 2) ***");

  return ok;
}

bool
test10() {
  // If the Coefficient type is not wide enough, do nothing.
  if (std::numeric_limits<Coefficient>::is_bounded
      && (std::numeric_limits<Coefficient>::min() > -203
          || std::numeric_limits<Coefficient>::max() < 629))
    return true;

  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 7);
  box.add_constraint(C >= 7);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, 3) ***");

  return ok;
}

bool
test11() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(4*A == 1);
  box.add_constraint(2*B >= 7);
  box.add_constraint(5*C <= 7);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B+7*C+1, -2) ***");

  return ok;
}

bool
test12() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B >= 7);
  box.add_constraint(C >= 0);
  box.add_constraint(C <= 1);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, -2);
  ph.generalized_affine_preimage(B, LESS_OR_EQUAL, -3*A-2*B-7*C+1, -2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, -3) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "LESS_OR_EQUAL, -3*A-2*B-7*C+1, -3) ***");

  return ok;
}

bool
test13() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(B <= 4);
  box.add_constraint(C <= 2);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, GREATER_OR_EQUAL, -3*A-2*B+C+1, -2);
  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, -3*A-2*B+C+1, -2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -3*A-2*B+C+1, -2) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, -3*A-2*B+C+1, -2) ***");

  return ok;
}

bool
test14() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(2*B <= 3);
  box.add_constraint(C <= 9);
  box.add_constraint(C >= 7);

  print_constraints(box, "*** box ***");
  C_Polyhedron ph(box);

  box.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-C+1, -3);
  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-C+1, -3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-C+1, -3) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-C+1, -3) ***");

  return ok;
}

bool
test15() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(2*B >= 7);
  box.add_constraint(C <= 7);
  box.add_constraint(5*C >= 7);

  print_constraints(box, "*** box ***");
  NNC_Polyhedron ph(box);

  box.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3);
  ph.generalized_affine_preimage(B, GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3) ***");
  print_constraints(ph,
                    "*** ph.generalized_affine_preimage(B, "
                    "GREATER_OR_EQUAL, 3*A-2*B-7*C+1, -3) ***");

  return ok;
}

Constraint
relation(const Linear_Expression& lhs, Relation_Symbol rel,
         const Linear_Expression& rhs) {
  switch (rel) {
  case LESS_THAN:
    return lhs < rhs;
  case LESS_OR_EQUAL:
    return lhs <= rhs;
  case GREATER_OR_EQUAL:
    return lhs >= rhs;
  case GREATER_THAN:
    return lhs > rhs;
  default:
    return lhs == rhs;
  }
}

// These cases have no updated variable in expr.  Keep its post-state
// coordinate while adding the relation, then project it away and leave
// the fresh old-state coordinate unconstrained.
bool
check_preimage(const TBox& input, Variable var, Relation_Symbol rel,
               const Linear_Expression& expr, int denominator,
               const NNC_Polyhedron& expected) {
  const dimension_type dim = input.space_dimension();
  NNC_Polyhedron exact(input);
  exact.add_space_dimensions_and_embed(1);
  if (denominator > 0) {
    exact.add_constraint(relation(denominator*var, rel, expr));
  }
  else {
    exact.add_constraint(relation(expr, rel, denominator*var));
  }
  Partial_Function swap;
  for (dimension_type i = 0; i < dim; ++i)
    swap.insert(i, i == var.id() ? dim : i);
  swap.insert(dim, var.id());
  exact.map_space_dimensions(swap);
  exact.remove_higher_space_dimensions(dim);

  TBox actual(input);
  actual.generalized_affine_preimage(var, rel, expr, denominator);
  const NNC_Polyhedron result(actual);
  nout << "noninvertible preimage: relation=" << rel
       << ", denominator=" << denominator << '\n';
  print_constraints(result, "*** result ***");
  print_constraints(expected, "*** expected ***");
  return exact == expected && result == expected;
}

bool
test16() {
  const Variable A(0), B(1), C(2);
  struct Case {
    Relation_Symbol rel;
    int denominator;
    int coefficient;
    int offset;
    bool open;
    Relation_Symbol expected_rel;
    int expected_numerator;
  };
  // A' ranges over [1/2, 3/2], or its open counterpart.  Substitute
  // the relevant endpoint in A' rel (coefficient*B + offset)/denominator;
  // the last two fields state the resulting bound on 2*B explicitly.
  const std::array<Case, 15> cases = {{
    {LESS_OR_EQUAL,     1,  1,  3, false, GREATER_OR_EQUAL, -5},
    {LESS_THAN,         1,  1, -3, false, GREATER_THAN,      7},
    {GREATER_OR_EQUAL,  1,  1, -3, false, LESS_OR_EQUAL,     9},
    {GREATER_THAN,      1,  1,  3, false, LESS_THAN,        -3},
    {LESS_OR_EQUAL,    -3, -1,  3, false, GREATER_OR_EQUAL,  9},
    {LESS_THAN,        -3, -1,  3, false, GREATER_THAN,      9},
    {GREATER_OR_EQUAL, -3, -1,  3, false, LESS_OR_EQUAL,    15},
    {GREATER_THAN,     -3, -1,  3, false, LESS_THAN,       15},
    {LESS_OR_EQUAL,     1,  1,  3, true,  GREATER_THAN,     -5},
    {GREATER_OR_EQUAL,  1,  1, -3, true,  LESS_THAN,         9},
    {LESS_OR_EQUAL,    -3, -1,  3, true,  GREATER_THAN,      9},
    {GREATER_OR_EQUAL, -3, -1,  3, true,  LESS_THAN,        15},
    {LESS_OR_EQUAL,     1,  1,  0, false, GREATER_OR_EQUAL,  1},
    {LESS_OR_EQUAL,     3,  1,  3, false, GREATER_OR_EQUAL, -3},
    {GREATER_OR_EQUAL,  3,  1, -3, false, LESS_OR_EQUAL,    15}
  }};
  for (const Case& c : cases) {
    TBox input(3);
    input.add_constraint(c.open ? 2*A > 1 : 2*A >= 1);
    input.add_constraint(c.open ? 2*A < 3 : 2*A <= 3);
    input.add_constraint(C == 2);
    NNC_Polyhedron expected(3);
    expected.add_constraint(C == 2);
    expected.add_constraint(relation(2*B, c.expected_rel,
                                     Linear_Expression(c.expected_numerator)));
    if (!check_preimage(input, A, c.rel, c.coefficient*B + c.offset,
                        c.denominator, expected))
      return false;
  }
  return true;
}

bool
test17() {
  const Variable A(0), B(1), C(2);
  const std::array<Relation_Symbol, 4> relations = {{
    LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN
  }};
  for (Relation_Symbol rel : relations) {
    for (int denominator : {-1, 1}) {
      TBox input(3);
      input.add_constraint(rel == LESS_THAN || rel == LESS_OR_EQUAL
                           ? A <= 1 : A >= 1);
      input.add_constraint(B >= -1);
      input.add_constraint(B <= 1);
      input.add_constraint(C == 2);
      // The relevant endpoint of A' is unbounded: every allowed B has
      // a suitable post-state A', regardless of the denominator sign.
      NNC_Polyhedron expected(3);
      expected.add_constraint(B >= -1);
      expected.add_constraint(B <= 1);
      expected.add_constraint(C == 2);
      if (!check_preimage(input, A, rel, B + 3, denominator, expected))
        return false;
    }
  }
  const TBox empty(3, EMPTY);
  const NNC_Polyhedron expected(3, EMPTY);
  return check_preimage(empty, A, LESS_OR_EQUAL, B + 3, 1, expected)
    && check_preimage(empty, A, GREATER_OR_EQUAL, B - 3, -1, expected);
}

bool
test18() {
  const Variable B(1);
  const std::array<Relation_Symbol, 4> relations = {{
    LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN
  }};
  TBox input(2);
  input.add_constraint(B == 1);
  for (Relation_Symbol rel : relations) {
    // The only post-state value is the constant RHS itself: strict
    // relations have empty preimages, and nonstrict relations forget B.
    const bool strict = rel == LESS_THAN || rel == GREATER_THAN;
    const NNC_Polyhedron expected(2, strict ? EMPTY : UNIVERSE);
    if (!check_preimage(input, B, rel, Linear_Expression(1), 1, expected))
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(test01);
DO_TEST(test02);
DO_TEST(test03);
DO_TEST(test04);
DO_TEST(test05);
DO_TEST_MAY_OVERFLOW_IF_INEXACT(test06, TBox);
DO_TEST_F8A_MAY_OVERFLOW_IF_INEXACT(test07, TBox);
DO_TEST(test08);
DO_TEST(test09);
DO_TEST(test10);
DO_TEST_F8_MAY_OVERFLOW_IF_INEXACT(test11, TBox);
DO_TEST(test12);
DO_TEST(test13);
DO_TEST(test14);
DO_TEST_F8_MAY_OVERFLOW_IF_INEXACT(test15, TBox);
DO_TEST(test16);
DO_TEST(test17);
DO_TEST(test18);
END_MAIN
