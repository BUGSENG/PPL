/* Test Box::generalized_affine_image().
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

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(B, GREATER_THAN, A+2);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A <= 4);
  cs.insert(B > 2);

  Rational_Box known_result(cs);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image"
                    "(B, GREATER_THAN, A+2) ***");
  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(B >= 0);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  Rational_Box known_result(box);

  box.generalized_affine_image(A, EQUAL, A + 2);

  known_result.affine_image(A, A + 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image"
                    "(A, EQUAL, A + 2) ***");

  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);

  TBox box(2, EMPTY);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(A, LESS_THAN, B + 1);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image"
                    "(A, LESS_THAN, B + 1) ***");

  return ok;
}

bool
test04() {
  Variable x(0);
  Variable y(1);

  TBox box(3);

  box.add_constraint(x <= 5);
  box.add_constraint(y <= 2);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(x, GREATER_THAN, 2*x - 2, 2);

  Rational_Box known_result(3);
  known_result.add_constraint(y <= 2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image(x, "
                    "GREATER_THAN, 2*x - 2, 2) ***");

  return ok;
}

bool
test05() {
  Variable x(0);
  Variable y(1);

  TBox box(3);
  box.add_constraint(x >= 2);
  box.add_constraint(x <= 5);
  box.add_constraint(y >= 2);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(y, GREATER_THAN, 2*x - 2, -2);

  Rational_Box known_result(3);
  known_result.add_constraint(x >= 2);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(y > -4);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image(y, "
                    "GREATER_THAN, 2*x - 2, -2) ***");

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(A, LESS_THAN, Linear_Expression(1));

  Rational_Box known_result(2);
  known_result.add_constraint(A < 1);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image(A, "
                    "LESS_THAN, 1) ***");

  return ok;
}

bool
test07() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(A, GREATER_THAN, Linear_Expression(1));

  Rational_Box known_result(2);
  known_result.add_constraint(A > 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.generalized_affine_image(A, "
                        "GREATER_THAN, 1) ***");

  return ok;
}

bool
test08() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(A);
  Linear_Expression e2(A);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(e1, GREATER_THAN, e2);
  ph.generalized_affine_image(e1, GREATER_THAN, e2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(A, "
                    "GREATER_THAN, A) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(A, "
                    "GREATER_THAN, A) ***");

  return ok;
}

bool
test09() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);
  box.add_constraint(B >= 0);
  box.add_constraint(C >= -2);
  box.add_constraint(C <= 2);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(-B, LESS_THAN, Linear_Expression(1));
  ph.generalized_affine_image(-B, LESS_THAN, Linear_Expression(1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(-B, "
                    "LESS_THAN, 1) ***");
  print_constraints(Rational_Box(ph),
                    "*** ph.generalized_affine_image(-B, "
                    "LESS_THAN, 1) ***");

  return ok;
}

bool
test10() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(C);
  Linear_Expression e2(A + 1);

  TBox box(3);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 4);
  box.add_constraint(B <= 5);
  box.add_constraint(C <= 2);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(e1, LESS_THAN, e2);
  ph.generalized_affine_image(e1, LESS_THAN, e2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(C, "
                    "LESS_THAN, A + 1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(C, "
                    "LESS_THAN, A + 1) ***");

  return ok;
}

bool
test11() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A == 4);
  box.add_constraint(B <= 0);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(3*A + 2, GREATER_THAN, 2*A - 3);
  ph.generalized_affine_image(3*A + 2, GREATER_THAN, 2*A - 3);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(3*A + 2, "
                    "GREATER_THAN, 2*A - 3) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(3*A + 2, "
                    "GREATER_THAN, 2*A - 3) ***");

  return ok;
}

bool
test12() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(2*B + 3*A,
                              LESS_THAN, Linear_Expression(1));
  ph.generalized_affine_image(2*B + 3*A,
                              LESS_THAN, Linear_Expression(1));

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(3*A + 2*B, "
                    "LESS_THAN, 1) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(3*A + 2*B, "
                    "LESS_THAN, 1) ***");

  return ok;
}

bool
test13() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(Linear_Expression(-4),
                               LESS_THAN, A - 3*B + 2*C);
  ph.generalized_affine_image(Linear_Expression(-4),
                               LESS_THAN, A - 3*B + 2*C);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box,
                    "*** box.generalized_affine_image(-4, "
                    "LESS_THAN, A - 3*B + 2*C) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "-4, LESS_THAN, A - 3*B + 2*C) ***");

  return ok;
}

bool
test14() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);
  box.add_constraint(C <= 3);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(Linear_Expression(2),
                              GREATER_THAN, A - 3*B + 2*C);
  ph.generalized_affine_image(Linear_Expression(2),
                              GREATER_THAN, A - 3*B + 2*C);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(2, "
                    "GREATER_THAN, A - 3*B + 2*C) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "2, GREATER_THAN, A - 3*B + 2*C) ***");

  return ok;
}

bool
test15() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 0);
  box.add_constraint(B <= 1);
  box.add_constraint(B >= 2);
  box.add_constraint(C <= 3);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(-2*A - B - 1,
                              GREATER_THAN, 3*A + B + 4*C - 2);
  ph.generalized_affine_image(-2*A - B - 1,
                              GREATER_THAN, 3*A + B + 4*C - 2);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(-2*A - B - 1, "
                        "GREATER_THAN, 3*A + B + 4*C - 2) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image("
                    "-2*A - B - 1, GREATER_THAN, 3*A + B + 4*C - 2) ***");

  return ok;
}

bool
  test16() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);
  box.add_constraint(C <= 3);

  print_constraints(box, "*** box ***");

  NNC_Polyhedron ph(box);

  box.generalized_affine_image(-2*C + 3, GREATER_THAN, -3*B + 4);
  ph.generalized_affine_image(-2*C + 3, GREATER_THAN, -3*B + 4);

  bool ok = check_result(box, Rational_Box(ph));

  print_constraints(box, "*** box.generalized_affine_image(-2*C + 3, "
                        "GREATER_THAN, -3*B + 4) ***");
  print_constraints(Rational_Box(ph),
                    "*** Rational_Box(ph).generalized_affine_image(-2*C + 3, "
                        "GREATER_THAN, -3*B + 4) ***");

  return ok;
}

bool
test17() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);

  print_constraints(box, "*** box ***");

  box.generalized_affine_image(Linear_Expression(3),
                               GREATER_THAN,
                               Linear_Expression(4));

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box,
                    "*** box.generalized_affine_image(3, "
                    "GREATER_THAN, 4) ***");

  return ok;
}

bool
  test18() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(2);
  box.add_constraint(A >= 1);

  try {
    // This is an incorrect use of the method
    // Box::generalized_affine_image(): it is illegal
    // for either expression to have space dimension
    // greater than the box's space dimension.
    box.generalized_affine_image(B, EQUAL, C);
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
test19() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(2);
  box.add_constraint(A >= 1);

  try {
    // This is an incorrect use of the method
    // Box::generalized_affine_image(): it is illegal
    // for either expression to have space dimension
    // greater than the box's space dimension.
    box.generalized_affine_image(C + 1, GREATER_THAN, B);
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
test20() {
  Variable A(0);
  Variable B(1);
  Variable C(1);

  TBox box(2);
  box.add_constraint(A <= 1);
  box.add_constraint(B <= 1);

  try {
    // This is an incorrect use of the method
    // Box::generalized_affine_image(): it is illegal to apply it with
    // the denominator equal to zero.
    box.generalized_affine_image(C, GREATER_OR_EQUAL, B, 0);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

Constraint
multi_lhs_relation(const Linear_Expression& lhs, Relation_Symbol rel,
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

bool
check_multi_lhs_image(const TBox& input, const Linear_Expression& lhs,
                      Relation_Symbol rel, const Linear_Expression& rhs,
                      const Rational_Box& expected) {
  const dimension_type dim = input.space_dimension();
  NNC_Polyhedron exact(input);
  exact.add_space_dimensions_and_embed(dim);
  Linear_Expression new_lhs(lhs.inhomogeneous_term());
  Variables_Set old_variables;
  for (dimension_type i = 0; i < dim; ++i) {
    const Variable old_var(i), new_var(dim + i);
    old_variables.insert(old_var);
    const Coefficient& coefficient = lhs.coefficient(old_var);
    if (coefficient == 0) {
      exact.add_constraint(new_var == old_var);
    }
    else {
      new_lhs += coefficient * new_var;
    }
  }
  // Build the old/new relation explicitly, then project away the old state.
  // In particular, RHS occurrences of updated variables retain old values.
  exact.add_constraint(multi_lhs_relation(new_lhs, rel, rhs));
  exact.remove_space_dimensions(old_variables);
  const Rational_Box exact_hull(exact);
  TBox actual(input);
  actual.generalized_affine_image(lhs, rel, rhs);
  nout << "multiple-LHS image oracle: relation=" << rel
       << ", dimension=" << dim << '\n';
  print_constraints(actual, "*** actual image ***");
  print_constraints(expected, "*** expected interval hull ***");
  return exact_hull == expected
    && NNC_Polyhedron(actual) == NNC_Polyhedron(expected);
}

bool
test21() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A == 0);
  input.add_constraint(B == 0);
  input.add_constraint(C == 0);
  // The exact image is A+B+C=0.  Every coordinate can be arbitrary by
  // choosing another coordinate as its negative, so its box hull is universe.
  const Rational_Box expected(3);
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(A + B + C, representation);
    if (!check_multi_lhs_image(input, lhs, EQUAL, Linear_Expression(0),
                              expected)) {
      return false;
    }
  }
  return true;
}

bool
test22() {
  const Variable A(0), B(1), C(2), D(3), E(4), F(5), G(6), H(7);
  Constraint_System unchanged;
  unchanged.insert(B >= -2);
  unchanged.insert(B <= 3);
  unchanged.insert(D == 4);
  unchanged.insert(F <= 1);
  unchanged.insert(H == 9);
  TBox input(8);
  input.add_constraints(unchanged);
  input.add_constraint(A == 0);
  input.add_constraint(C == 1);
  input.add_constraint(E == 2);
  input.add_constraint(G == 3);
  // Four nonzero LHS coefficients overwrite A,C,E,G.  Any one of these
  // can take any value, since another can satisfy each relation; B,D,F,H
  // keep their old bounds.  The RHS deliberately overlaps the updated set.
  Rational_Box expected(8);
  expected.add_constraints(unchanged);
  const std::array<Relation_Symbol, 5> relations = {{
    LESS_THAN, LESS_OR_EQUAL, EQUAL, GREATER_OR_EQUAL, GREATER_THAN
  }};
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(A - 2*C + 3*E - G + 5, representation);
    const Linear_Expression rhs(2*A - C + G + B - 7, representation);
    for (Relation_Symbol rel : relations) {
      if (!check_multi_lhs_image(input, lhs, rel, rhs, expected)) {
        return false;
      }
    }
  }
  return true;
}


// The literal hulls below follow directly from 2*s*A'+1 rel 2*B.
// The existing doubled-state helper supplies a separate NNC projection oracle.
bool
open_expression_image_positive_equality() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= -4);
  input.add_constraint(A <= 4);
  input.add_constraint(B > 0);
  input.add_constraint(B < 1);
  input.add_constraint(C == 2);
  const TBox saved(input);
  Rational_Box expected(3);
  expected.add_constraint(2*A > -1);
  expected.add_constraint(2*A < 1);
  expected.add_constraint(B > 0);
  expected.add_constraint(B < 1);
  expected.add_constraint(C == 2);
  // A'=B-1/2, so both target endpoint values are unattained.
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(2*A + 1 + 0*C, representation);
    const Linear_Expression rhs(2*B + 0*C, representation);
    if (!check_multi_lhs_image(input, lhs, EQUAL, rhs, expected)) return false;
  }
  return input == saved && input.OK();
}

bool
open_expression_image_negative_equality() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= -4);
  input.add_constraint(A <= 4);
  input.add_constraint(B >= 0);
  input.add_constraint(B < 1);
  input.add_constraint(C == -2);
  const TBox saved(input);
  Rational_Box expected(3);
  expected.add_constraint(2*A > -1);
  expected.add_constraint(2*A <= 1);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B < 1);
  expected.add_constraint(C == -2);
  // A'=1/2-B: the open donor upper face becomes the open target lower face.
  for (Representation representation : {DENSE, SPARSE}) {
    const Linear_Expression lhs(-2*A + 1 + 0*C, representation);
    const Linear_Expression rhs(2*B + 0*C, representation);
    if (!check_multi_lhs_image(input, lhs, EQUAL, rhs, expected)) return false;
  }
  return input == saved && input.OK();
}

bool
open_expression_image_unattained_supremum() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= -4);
  input.add_constraint(A <= 4);
  input.add_constraint(B >= 0);
  input.add_constraint(B < 1);
  input.add_constraint(C == 3);
  const TBox saved(input);
  for (int sign : {-1, 1}) {
    Rational_Box expected(3);
    expected.add_constraint(B >= 0);
    expected.add_constraint(B < 1);
    expected.add_constraint(C == 3);
    expected.add_constraint(sign > 0 ? 2*A < 1 : 2*A > -1);
    // sup(2B)=2 is unattained. Both <= and < have the same strict hull face.
    for (Relation_Symbol rel : {LESS_OR_EQUAL, LESS_THAN}) {
      for (Representation representation : {DENSE, SPARSE}) {
        const Linear_Expression lhs(sign*2*A + 1 + 0*C, representation);
        const Linear_Expression rhs(2*B + 0*C, representation);
        if (!check_multi_lhs_image(input, lhs, rel, rhs, expected)) return false;
      }
    }
  }
  return input == saved && input.OK();
}

bool
open_expression_image_unattained_infimum() {
  const Variable A(0), B(1), C(2);
  TBox input(3);
  input.add_constraint(A >= -4);
  input.add_constraint(A <= 4);
  input.add_constraint(B > 0);
  input.add_constraint(B <= 1);
  input.add_constraint(C == -3);
  const TBox saved(input);
  for (int sign : {-1, 1}) {
    Rational_Box expected(3);
    expected.add_constraint(B > 0);
    expected.add_constraint(B <= 1);
    expected.add_constraint(C == -3);
    expected.add_constraint(sign > 0 ? 2*A > -1 : 2*A < 1);
    // inf(2B)=0 is unattained. Both >= and > have the same strict hull face.
    for (Relation_Symbol rel : {GREATER_OR_EQUAL, GREATER_THAN}) {
      for (Representation representation : {DENSE, SPARSE}) {
        const Linear_Expression lhs(sign*2*A + 1 + 0*C, representation);
        const Linear_Expression rhs(2*B + 0*C, representation);
        if (!check_multi_lhs_image(input, lhs, rel, rhs, expected)) return false;
      }
    }
  }
  return input == saved && input.OK();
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
  DO_TEST(open_expression_image_positive_equality);
  DO_TEST(open_expression_image_negative_equality);
  DO_TEST(open_expression_image_unattained_supremum);
  DO_TEST(open_expression_image_unattained_infimum);
END_MAIN
