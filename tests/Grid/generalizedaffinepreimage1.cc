/* Test Grid::generalized_affine_preimage(var, ...).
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

// Simplest expression.
bool
test01() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence(B %= 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 0 ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 2);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 2) ***");

  return ok;
}

// Simple expression, including positive modulus.
bool
test02() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence((B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1) ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 3);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, Linear_Expression::zero(), 1, 3) ***");

  return ok;
}

// Simple expression, including negative modulus.
bool
test03() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence((B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, A + 1, 1, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-A));
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, A + 1, 1, 0) ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    known_gr.add_grid_generator(grid_point());

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, A + 1, 1, -7);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, A + 1, 1, -7) ***");

  return ok;
}

// Simple expression, with denominator.
bool
test04() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence((A + B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, A + 1, 2, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-3*A));
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, A + 1, 2, 0) ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    known_gr.add_grid_generator(grid_point(-A));

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, A + 1, 2, 3);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, A + 1, 2, 3) ***");

  return ok;
}

// Negative denominator.
bool
test05() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence((A - B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2 = gr1;

  // Equality expression.
  gr1.generalized_affine_preimage(B, EQUAL, A + 2, -2, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-2*A));
  known_gr.add_grid_generator(grid_point(2*A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.generalized_affine_preimage(B, EQUAL, A + 2, -2, 0) ***");

  if (ok) {
    print_congruences(gr2, "*** gr2 ***");

    known_gr.add_grid_generator(grid_point());

    // Congruence expression.
    gr2.generalized_affine_preimage(B, EQUAL, A + 2, -2, 1);
    ok = (gr2 == known_gr);
  }

  print_congruences(gr2, "*** gr2.generalized_affine_preimage(B, EQUAL, A + 2, -2, 1) ***");

  return ok;
}

// Expression of many variables.
bool
test06() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((B %= 0) / 3);
  gr.add_congruence((A - 2*C %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A - C + 2, 1, 5);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(2*A));
  known_gr.add_grid_generator(grid_point(2*A + 3*B));
  known_gr.add_grid_generator(grid_line(3*A + C));
  known_gr.add_grid_generator(grid_point(4*A));  // Original modulus.
  known_gr.add_grid_generator(grid_point(7*A));  // Transformation modulus.

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A - C + 2, 1, 5) ***");

  return ok;
}

// Equality expression.
bool
test07() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((B %= 0) / 3);
  gr.add_congruence((A - 2*C %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A - C + 2, 1, 0);

  Grid known_gr = Grid(3);
  known_gr.add_congruence((B %= 0) / 3);
  known_gr.add_congruence((A - 2*C %= 0) / 2);

  known_gr.affine_preimage(A, A - C + 2);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A - C + 2, 1, 0) ***");

  return ok;
}

// Empty grid.
bool
test08() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(5, EMPTY);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A - 2*C + 3, 4, 7);

  Grid known_gr(5, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A - 2*C + 3, 4, 7) ***");

  return ok;
}

// Empty with congruences.
bool
test09() {
  Variable A(0);

  Grid gr(1);
  gr.add_constraint(A == 0);
  gr.add_constraint(A == 3);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A + 2, 1, 1);

  Grid known_gr(1, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A + 2, 1, 1) ***");

  return ok;
}

// Universe.
bool
test10() {
  Variable A(0);

  Grid gr(1);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A, EQUAL, A + 2, 1, 1);

  Grid known_gr(1);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A, EQUAL, A + 2, 1, 1) ***");

  return ok;
}

// Zero denominator.
bool
test11() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  try {
    gr.generalized_affine_preimage(B, EQUAL, A + 2, 0);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Expression of a greater space dimension than the grid.
bool
test12() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  try {
    gr.generalized_affine_preimage(B, EQUAL, D + 2, 1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Variable of a greater space dimension than the grid.
bool
test13() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  try {
    gr.generalized_affine_preimage(D, EQUAL, A + 2, 1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Expression with a 0 modulus, where the variable occurs in
// the expression.
bool
test14() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  // Equality expression.
  gr.generalized_affine_preimage(B, EQUAL, A + B, 1, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(parameter(2*B));
  known_gr.add_grid_generator(parameter(A + B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(B, EQUAL, A + B, 1, 0) ***");

  return ok;
}

// Expression with a negative modulus, where the variable occurs in
// the expression.
bool
test15() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(B, EQUAL, A + B, 1, -7);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(parameter(2*B));
  known_gr.add_grid_generator(parameter(A + B));
  known_gr.add_grid_generator(parameter(B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(B, EQUAL, A + B, 1, -7) ***");

  return ok;
}

// Test similar to test01 in
// tests/Polyhedron/generalizedaffinepreimage2.cc
bool
test16() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(A + B));
  gr.add_grid_generator(grid_point(2*A));
  gr.add_grid_generator(grid_point(2*A + 2*B));
  gr.add_grid_generator(grid_point(3*A + B));

  Grid known_gr(gr);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(B, EQUAL, B+2, 1, 5);

  // A longer way of computing the generalized affine preimage below.
  known_gr.add_space_dimensions_and_embed(1);
  known_gr.add_congruence((B %= C+2) / 5);
  Variables_Set vset;
  vset.insert(B);
  known_gr.remove_space_dimensions(vset);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A + 2*B, EQUAL, A - B, 3) ***");

  return ok;
}


// The right hand side has lower dimension than the overwritten variable.
// C' = (A - 1)/2 modulo 3 and C' = 1 require A = 3 modulo 6.
bool
test17() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(3*A + 5*B));
  known_gr.add_grid_generator(parameter(6*A));
  known_gr.add_grid_generator(grid_line(C));

  for (int sign = -1; sign <= 1; sign += 2) {
    Grid gr(3);
    gr.add_constraint(B == 5);
    gr.add_constraint(C == 1);
    gr.generalized_affine_preimage(C, EQUAL, A - 1, 2, sign*3);
    print_congruences(gr, "*** lower-dimensional modular preimage ***");
    if (gr != known_gr || gr.space_dimension() != 3) {
      return false;
    }
  }
  return true;
}

// The input is nonempty, but C' = A/2 modulo 1 is incompatible with
// an even A and C' = 1/2.  Forgetting C must not make the result nonempty.
bool
test18() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 0) / 2);
  gr.add_constraint(B == 5);
  gr.add_constraint(2*C == 1);
  if (gr.is_empty()) {
    return false;
  }

  gr.generalized_affine_preimage(C, EQUAL, A, 2, -1);
  Grid known_gr(3, EMPTY);
  print_congruences(gr, "*** incompatible modular preimage ***");
  return gr == known_gr && gr.space_dimension() == 3;
}

// The target is absent from a right hand side of greater dimension.
// With D = 7, C' = (A + D - 1)/2 modulo 3 and C' = 1
// require A = -4 modulo 6; B and D keep their fixed values.
bool
test19() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid known_gr(4, EMPTY);
  known_gr.add_grid_generator(grid_point(-4*A + 5*B + 7*D));
  known_gr.add_grid_generator(parameter(6*A));
  known_gr.add_grid_generator(grid_line(C));

  for (int sign = -1; sign <= 1; sign += 2) {
    Grid gr(4);
    gr.add_constraint(B == 5);
    gr.add_constraint(C == 1);
    gr.add_constraint(D == 7);
    gr.generalized_affine_preimage(C, EQUAL, A + D - 1, 2, sign*3);
    print_congruences(gr, "*** absent target in larger modular preimage ***");
    if (gr != known_gr || gr.space_dimension() != 4) {
      return false;
    }
  }
  return true;
}


template <typename Operation>
bool
grid_transform_rejection_preserves_input(const Grid& original,
                                        Operation operation) {
  Grid actual(original);
  bool caught = false;
  try { operation(actual); }
  catch (const std::invalid_argument&) { caught = true; }
  return caught && actual.OK() && actual == original;
}

bool
grid_preimage_rejects_bad_variable_and_expression_contracts() {
  for (dimension_type dim : {0U, 2U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Grid original(dim, kind);
      Linear_Expression oversized(1);
      oversized.set_space_dimension(dim+1);
      if (!grid_transform_rejection_preserves_input(original, [](Grid& x) {
            x.generalized_affine_preimage(Variable(0), EQUAL, Linear_Expression(1), 0);
          })
          || !grid_transform_rejection_preserves_input(original,
                 [dim](Grid& x) {
                   x.generalized_affine_preimage(Variable(dim), EQUAL, Linear_Expression(1));
                 })
          || !grid_transform_rejection_preserves_input(original,
                 [&oversized](Grid& x) {
                   x.generalized_affine_preimage(oversized, EQUAL, Linear_Expression(1));
                 })
          || !grid_transform_rejection_preserves_input(original,
                 [&oversized](Grid& x) {
                   x.generalized_affine_preimage(Linear_Expression(1), EQUAL, oversized);
                 })
          || !grid_transform_rejection_preserves_input(original,
                 [](Grid& x) {
                   x.generalized_affine_preimage(Linear_Expression(0), NOT_EQUAL,
                            Linear_Expression(0));
                 }))
        return false;
      if (dim != 0
          && (!grid_transform_rejection_preserves_input(original,
                 [&oversized](Grid& x) {
                   x.generalized_affine_preimage(Variable(0), EQUAL, oversized);
                 })
              || !grid_transform_rejection_preserves_input(original,
                 [](Grid& x) {
                   x.generalized_affine_preimage(Variable(0), NOT_EQUAL, Linear_Expression(1));
                 })))
        return false;
      Grid valid(original);
      valid.add_space_dimensions_and_embed(1);
      valid.generalized_affine_preimage(Variable(0), EQUAL, 2*Variable(0)+1);
      if (!valid.OK() || valid != Grid(dim+1, kind))
        return false;
    }
  }
  return true;
}

bool
grid_preimage_rejects_modulated_inequalities_on_nonempty_inputs() {
  const Variable A(0), B(1);
  Grid original(2);
  original.add_congruence((A == 2) / 0);
  original.add_congruence((B == 1) / 0);
  for (Relation_Symbol symbol :
       {LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
    for (int modulus : {-3, 3}) {
      if (!grid_transform_rejection_preserves_input(original,
            [=](Grid& x) { x.generalized_affine_preimage(A, symbol, B+1, 1, modulus); })
          || !grid_transform_rejection_preserves_input(original,
            [=](Grid& x) { x.generalized_affine_preimage(2*A, symbol, B+1, modulus); }))
        return false;
    }
  }
  Grid valid(original);
  valid.generalized_affine_preimage(A, EQUAL, A+1);
  Grid literal(2);
  literal.add_congruence((A == 1) / 0);
  literal.add_congruence((B == 1) / 0);
  return valid.OK() && valid == literal;
}

bool
grid_preimage_has_literal_integer_periods_and_rational_singletons() {
  const Variable A(0), B(1);
  for (int d : {-1, 1}) {
    for (int modulus : {-3, 0, 3}) {
      Grid actual(2);
      actual.add_congruence((A == 2) / 0);
      actual.add_congruence((B == 1) / 0);
      actual.generalized_affine_preimage(A, EQUAL, A+2*B+3, d, modulus);
      Grid_Generator_System rows;
      // 2=(A+5)/d modulo modulus: A=2d-5+d*modulus*k.
      rows.insert(grid_point((2*d-5)*A+B));
      if (modulus != 0) rows.insert(parameter(modulus*A));
      Grid literal(rows);
      if (!actual.OK() || actual != literal)
        return false;
    }
  }
  for (int d : {-2, 2}) {
    Grid actual(2);
    actual.add_congruence((A == 2) / 0);
    actual.add_congruence((B == 1) / 0);
    actual.generalized_affine_preimage(A, EQUAL, 2*A+B, d, 0);
    Grid_Generator_System rows;
    rows.insert(grid_point((2*d-1)*A+2*B, 2));
    Grid literal(rows);
    if (!actual.OK() || actual != literal)
      return false;
  }
  return true;
}

bool
grid_preimage_handles_noninvertible_and_inequality_relations() {
  const Variable A(0), B(1);
  for (int modulus : {-3, 0, 3}) {
    Grid actual(2);
    actual.add_congruence((A == 2) / 0);
    actual.add_congruence((B == 1) / 0);
    actual.generalized_affine_preimage(A, EQUAL, B+4, 1, modulus);
    Grid literal(2, modulus == 0 ? EMPTY : UNIVERSE);
    if (modulus != 0) literal.add_congruence((B == 1) / 0);
    if (!actual.OK() || actual != literal)
      return false;
  }
  for (Relation_Symbol symbol :
       {LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
    Grid actual(2);
    actual.add_congruence((A == 2) / 0);
    actual.add_congruence((B == 1) / 0);
    actual.generalized_affine_preimage(A, symbol, A+B);
    Grid literal(2);
    literal.add_congruence((B == 1) / 0);
    if (!actual.OK() || actual != literal)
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
  DO_TEST(grid_preimage_rejects_bad_variable_and_expression_contracts);
  DO_TEST(grid_preimage_rejects_modulated_inequalities_on_nonempty_inputs);
  DO_TEST(grid_preimage_has_literal_integer_periods_and_rational_singletons);
  DO_TEST(grid_preimage_handles_noninvertible_and_inequality_relations);
END_MAIN
