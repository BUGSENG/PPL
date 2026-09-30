/* Test BD_Shape::generalized_affine_image().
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

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A <= B);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(B, GREATER_OR_EQUAL, A+2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B - A >= 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image"
                        "(B, GREATER_OR_EQUAL, A+2) ***");

  return ok;
}

bool
test02() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(B >= 0);
  bds.add_constraint(A - B >= 0);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.generalized_affine_image(A, EQUAL, A + 2);

  known_result.affine_image(A, A + 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image"
                    "(A, EQUAL, A + 2) ***");

  return ok;
}

bool
test03() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2, EMPTY);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(A, LESS_OR_EQUAL, B + 1);

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image"
                    "(A, LESS_OR_EQUAL, B + 1) ***");

  return ok;
}

bool
test04() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);

  bds.add_constraint(x >= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(x, GREATER_OR_EQUAL, 2*x - 2, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x >= 1);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(- y <= 1);
  known_result.add_constraint(x - y >= -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(x, "
                        "GREATER_OR_EQUAL, 2*x - 2, 2) ***");

  return ok;
}

bool
test05() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(3);
  bds.add_constraint(x >= 2);
  bds.add_constraint(x - y <= 3);
  bds.add_constraint(y <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(y, GREATER_OR_EQUAL, 2*x - 2, 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(x >= 2);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(y >= x - 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(y, "
                        "GREATER_OR_EQUAL, 2*x - 2, 2) ***");

  return ok;
}

bool
test06() {
  Variable A(0);
  Variable B(1);
  Linear_Expression e1(A);
  Linear_Expression e2(A);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A <= B);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(e1, GREATER_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(A, "
                        "GREATER_OR_EQUAL, A) ***");

  return ok;
}

bool
test07() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A - B <= 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(A, GREATER_OR_EQUAL, Linear_Expression(1));

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A >= 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(A, "
                        "GREATER_OR_EQUAL, 1) ***");

  return ok;
}

bool
test08() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(A - B <= 0);
  bds.add_constraint(B - C == 2);
  bds.add_constraint(C - A <= -2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(-B, LESS_OR_EQUAL, Linear_Expression(1));

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(A - C == 2);
  known_result.add_constraint(C >= -2);
  known_result.add_constraint(C <= 2);
  known_result.add_constraint(B >= -1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(-B, "
                        "LESS_OR_EQUAL, 1) ***");

  return ok;
}

bool
test09() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Linear_Expression e1(C);
  Linear_Expression e2(A + 1);

  TBD_Shape bds(3);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);
  bds.add_constraint(C <= 2);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(e1, LESS_OR_EQUAL, e2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(B <= 5);
  known_result.add_constraint(C - A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(C, "
                        "LESS_OR_EQUAL, A + 1) ***");

  return ok;
}

bool
test10() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 4);
  bds.add_constraint(B <= 5);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(A, LESS_OR_EQUAL, Linear_Expression(1));

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(A <= 1);
  known_result.add_constraint(B <= 5);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(A, "
                        "LESS_OR_EQUAL, 1) ***");

  return ok;
}

bool
test11() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x == 4);
  bds.add_constraint(y <= 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(3*x + 2, LESS_OR_EQUAL, 2*x - 3);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y <= 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_image(3*x + 2, "
                    "LESS_OR_EQUAL, 2*x - 3) ***");

  return ok;
}

bool
test12() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x - y <= 7);
  bds.add_constraint(y >= 1);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.generalized_affine_image(Linear_Expression(6), EQUAL, 3*x - 4);

  known_result.add_constraint(3*x == 10);

  bool ok = check_result(bds, known_result, "3.98e-7", "2.39e-7", "1.59e-7");

  print_constraints(bds,
                    "*** bds.generalized_affine_image(6, EQUAL, 3*x - 4) ***");

  return ok;
}

bool
test13() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B >= 0);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(2*B + 3*A,
                               LESS_OR_EQUAL, Linear_Expression(1));

  BD_Shape<mpq_class> known_result(2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(3*A + 2*B, "
                         "LESS_OR_EQUAL, 1) ***");

  return ok;
}

bool
test14() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A == 0);
  bds.add_constraint(B >= 1);

  print_constraints(bds, "*** bds ***");

  BD_Shape<mpq_class> known_result(bds);

  bds.generalized_affine_image(-2*A + 5, EQUAL, -4*B);

  known_result.affine_image(A, 4*B + 5, 2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_image(-2*A + 5, "
                    "EQUAL, -4*B) ***");

  return ok;
}

bool
test15() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(A + 2*B - 5, GREATER_OR_EQUAL, 3*B);

  BD_Shape<mpq_class> known_result(2);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(A + 2*B - 5, "
                        "GREATER_OR_EQUAL, 3*B) ***");

  return ok;
}

bool
test16() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(2*B + C + 1, LESS_OR_EQUAL, A - 3*B + 2*C);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_image(2*B + C + 1, "
                    "LESS_OR_EQUAL, A - 3*B + 2*C) ***");

  return ok;
}

bool
test17() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(2*B + C + 1, GREATER_OR_EQUAL, A - 3*B + 2*C);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(2*B + C + 1, "
                        "GREATER_OR_EQUAL, A - 3*B + 2*C) ***");

  return ok;
}

bool
test18() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(-2*A - B - 1,
                              GREATER_OR_EQUAL, 3*A + B + 4*C - 2);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(C <= 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(-2*A - B - 1, "
                        "GREATER_OR_EQUAL, 3*A + B + 4*C - 2) ***");

  return ok;
}

bool
test19() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);
  bds.add_constraint(C - A <= 2);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(-2*C + 3, LESS_OR_EQUAL, -3*B + 4);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A - B == 0);
  known_result.add_constraint(B <= 1);
  known_result.add_constraint(A <= 1);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.generalized_affine_image(-2*C + 3, "
                        "LESS_OR_EQUAL, -3*B + 4) ***");

  return ok;
}

bool
test20() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A - B == 0);
  bds.add_constraint(B <= 1);

  print_constraints(bds, "*** bds ***");

  bds.generalized_affine_image(Linear_Expression(3),
                               GREATER_OR_EQUAL,
                               Linear_Expression(4));

  BD_Shape<mpq_class> known_result(3, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds,
                    "*** bds.generalized_affine_image(3, "
                    "GREATER_OR_EQUAL, 4) ***");

  return ok;
}

// Compute the exact relation image with a fresh coordinate, then optimize
// each unary/difference form independently to check the proposed BD hull.
// Copy before extracting constraints, so the oracle does not close the
// representation on which the tested operation runs.
bool
check_variable_image(const TBD_Shape& input, const Variable var,
                     const Relation_Symbol rel,
                     const Linear_Expression& expr, const int denominator,
                     const C_Polyhedron& expected,
                     const C_Polyhedron* envelope = nullptr) {
  using namespace IO_Operators;
  TBD_Shape result(input);
  const dimension_type dim = input.space_dimension();
  C_Polyhedron reference(dim);
  reference.add_constraints(input.constraints());
  reference.add_space_dimensions_and_embed(1);
  const Variable fresh(dim);
  if ((rel == LESS_OR_EQUAL) == (denominator > 0)) {
    reference.add_constraint(denominator*fresh <= expr);
  }
  else {
    reference.add_constraint(denominator*fresh >= expr);
  }
  Partial_Function swap;
  for (dimension_type i = 0; i < dim; ++i) {
    swap.insert(i, i == var.id() ? dim : i);
  }
  swap.insert(dim, var.id());
  reference.map_space_dimensions(swap);
  reference.remove_higher_space_dimensions(dim);

  C_Polyhedron hull(dim, reference.is_empty() ? EMPTY : UNIVERSE);
  if (!reference.is_empty()) {
    // Index dim denotes the constant zero, giving unary forms as well.
    for (dimension_type i = 0; i <= dim; ++i) {
      for (dimension_type j = 0; j <= dim; ++j) {
        if (i == j) {
          continue;
        }
        Linear_Expression form;
        if (i < dim) {
          form += Variable(i);
        }
        if (j < dim) {
          form -= Variable(j);
        }
        Coefficient numerator;
        Coefficient divisor;
        bool attained;
        if (reference.maximize(form, numerator, divisor, attained)) {
          hull.add_constraint(divisor*form <= numerator);
        }
      }
    }
  }

  result.generalized_affine_image(var, rel, expr, denominator);
  C_Polyhedron actual(dim);
  actual.add_constraints(result.constraints());
  const bool hull_ok = hull == expected;
  const bool sound = actual.contains(reference);
  const bool precise = envelope != nullptr
    ? envelope->contains(actual) : actual == expected;
  nout << "variable image: " << var
       << (rel == LESS_OR_EQUAL ? " <= (" : " >= (") << expr
       << ")/" << denominator << endl;
  if (!hull_ok || !sound || !precise) {
    nout << "hull_ok = " << hull_ok << ", sound = " << sound
         << ", precise = " << precise << endl;
    print_constraints(input, "*** input ***");
    print_constraints(reference, "*** exact relation image ***");
    print_constraints(hull, "*** independently optimized BD hull ***");
    print_constraints(expected, "*** expected BD hull ***");
    print_constraints(result, "*** computed image ***");
    if (envelope != nullptr) {
      print_constraints(*envelope, "*** precision envelope ***");
    }
    return false;
  }
  return true;
}

bool
test21() {
  const Variable v(0), w(1), z(2);
  struct Case {
    int coefficient;
    bool old_target;
  };
  const std::array<Case, 4> cases = {{{1, false}, {1, true},
                                    {-1, false}, {2, false}}};
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  const std::array<int, 2> denominators = {{1, -2}};
  for (const Case& c : cases) {
    for (const Relation_Symbol rel : relations) {
      for (const int d : denominators) {
        TBD_Shape input(3);
        input.add_constraint(z >= 0);
        input.add_constraint(z <= 2);
        if (!c.old_target && c.coefficient == 1) {
          input.minimized_constraints();
        }
        C_Polyhedron expected(3);
        expected.add_constraint(z >= 0);
        expected.add_constraint(z <= 2);
        // Only the slope +1 in the untouched free variable admits a
        // finite difference bound: max(2z+1)=5, min(2z+1)=1.
        // The other slopes make every target difference unbounded;
        // an overwritten free contributor disappears on projection.
        if (!c.old_target && c.coefficient == 1) {
          if (rel == LESS_OR_EQUAL) {
            expected.add_constraint(v - w <= 5);
          }
          else {
            expected.add_constraint(v - w >= 1);
          }
        }
        const Variable contributor = c.old_target ? v : w;
        const Linear_Expression expr
          = d*(c.coefficient*contributor + 2*z + 1);
        if (!check_variable_image(input, v, rel, expr, d, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

bool
test22() {
  const Variable v(0), x(1), y(2);
  const std::array<int, 2> signs = {{1, -1}};
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  for (const int sign : signs) {
    for (const Relation_Symbol rel : relations) {
      for (const int denominator_sign : signs) {
        TBD_Shape input(3);
        input.add_constraint(x >= 0);
        input.add_constraint(x <= 2);
        input.add_constraint(y >= 0);
        input.add_constraint(y <= 2);
        C_Polyhedron expected(3);
        expected.add_constraint(x >= 0);
        expected.add_constraint(x <= 2);
        expected.add_constraint(y >= 0);
        expected.add_constraint(y <= 2);
        // For f=(sign*x+3y+2)/2, extrema of f, f-x and f-y
        // occur at box corners.  All BD bounds are integral even
        // though the normalized coefficients include 1/2 and 3/2.
        if (rel == LESS_OR_EQUAL) {
          expected.add_constraint(v <= (sign > 0 ? 5 : 4));
          expected.add_constraint(v - x <= 4);
          expected.add_constraint(v - y <= (sign > 0 ? 3 : 2));
        }
        else {
          expected.add_constraint(v >= (sign > 0 ? 1 : 0));
          expected.add_constraint(x - v <= (sign > 0 ? 0 : 2));
          expected.add_constraint(y - v <= (sign > 0 ? -1 : 0));
        }
        const Linear_Expression expr
          = denominator_sign*(sign*x + 3*y + 2);
        if (!check_variable_image(input, v, rel, expr,
                                  2*denominator_sign, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

bool
test23() {
  const Variable v(0), a(1), b(2);
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  const std::array<bool, 2> minimize = {{false, true}};
  for (const Relation_Symbol rel : relations) {
    for (const bool reduced : minimize) {
      TBD_Shape input(3);
      input.add_constraint(a - b == 0);
      input.add_constraint(v - a <= 7);
      if (reduced) {
        input.minimized_constraints();
      }
      C_Polyhedron envelope(3);
      envelope.add_constraint(a - b == 0);
      C_Polyhedron expected(envelope);
      if (rel == LESS_OR_EQUAL) {
        expected.add_constraint(v <= 3);
      }
      else {
        expected.add_constraint(v >= 3);
      }
      // a-b is exactly zero although each contributor is unbounded.
      // The general approximation need not discover this cancellation;
      // require soundness and preservation of the untouched equality.
      if (!check_variable_image(input, v, rel, a - b + 3, 1,
                                expected, &envelope)) {
        return false;
      }
    }
  }
  return true;
}

bool
test24() {
  const Variable v(0), w(1), z(2);
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  const std::array<bool, 2> choices = {{false, true}};
  for (const Relation_Symbol rel : relations) {
    for (const bool needed_bound : choices) {
      for (const bool reduced : choices) {
        TBD_Shape input(3);
        input.add_constraint(w - z == 2);
        const bool lower_bound = (rel == LESS_OR_EQUAL) == needed_bound;
        if (lower_bound) {
          input.add_constraint(w >= 0);
        }
        else {
          input.add_constraint(w <= 2);
        }
        C_Polyhedron expected(3);
        expected.add_constraint(w - z == 2);
        expected.add_constraint(lower_bound ? w >= 0 : w <= 2);
        if (needed_bound) {
          // Reflection needs the opposite bound on w.  With only that
          // bound, all finite target differences follow by closure.
          expected.add_constraint(rel == LESS_OR_EQUAL ? v <= 1 : v >= -1);
        }
        if (reduced) {
          input.minimized_constraints();
        }
        if (!check_variable_image(input, v, rel, 2*w - 2, -2, expected)) {
          return false;
        }
      }
    }
  }
  return true;
}

bool
test25() {
  const Variable v(0), w(1), z(2);
  const std::array<Relation_Symbol, 2> relations
    = {{LESS_OR_EQUAL, GREATER_OR_EQUAL}};
  const std::array<bool, 2> minimize = {{false, true}};
  for (const Relation_Symbol rel : relations) {
    for (const bool reduced : minimize) {
      TBD_Shape input(3);
      input.add_constraint(v - w == 2);
      input.add_constraint(w - z == 3);
      input.add_constraint(z >= 0);
      input.add_constraint(z <= 2);
      if (reduced) {
        input.minimized_constraints();
      }
      C_Polyhedron expected(3);
      expected.add_constraint(w - z == 3);
      expected.add_constraint(z >= 0);
      expected.add_constraint(z <= 2);
      // The old target is w+2, so v' rel old(v)-1 is exactly
      // v' rel w+1.  Closure must retain the consequences through z.
      expected.add_constraint(rel == LESS_OR_EQUAL
                              ? v - w <= 1 : v - w >= 1);
      if (!check_variable_image(input, v, rel, -2*v + 2, -2, expected)) {
        return false;
      }
    }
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
  DO_TEST(test20);
  DO_TEST(test21);
  DO_TEST(test22);
  DO_TEST(test23);
  DO_TEST(test24);
  DO_TEST(test25);
END_MAIN
