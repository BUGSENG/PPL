/* Testing Linear_Expression.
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

using namespace Parma_Polyhedra_Library::IO_Operators;

#define EQUIVALENT(le1, le2) (((le1) == 0) == ((le2) == 0))

// Test operator-=(Linear_Expression& e1, const Linear_Expression& e2):
// in this case the dimension of e2 is strictly greater than
// the dimension of e1.
bool
test01() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1 = A;
  Linear_Expression e2 = B;
  e1 -= e2;

  Linear_Expression known_result = A - B;

  bool ok = EQUIVALENT(e1, known_result);

  nout << "*** known_result ***" << endl
       << known_result << endl;

  return ok;
}

bool
test02() {
  Variable A(15);
  Variable B(0);

  Linear_Expression e1 = A;
  Linear_Expression e2 = B;

  Linear_Expression known_result1 = e1 + e2;

  bool ok1 = EQUIVALENT(A + B, known_result1)
    && EQUIVALENT(B + A, known_result1)
    && EQUIVALENT(Linear_Expression(A) + B, known_result1)
    && EQUIVALENT(B + Linear_Expression(A), known_result1)
    && EQUIVALENT(A + Linear_Expression(B), known_result1)
    && EQUIVALENT(Linear_Expression(B) + A, known_result1)
    && EQUIVALENT(Linear_Expression(B) + Linear_Expression(A), known_result1);

  nout << "*** known_result1 ***" << endl
       << known_result1 << endl;

  Linear_Expression known_result2 = e1 + e1;

  bool ok2 = EQUIVALENT(A + A, known_result2)
    && EQUIVALENT(A + A, known_result2)
    && EQUIVALENT(Linear_Expression(A) + A, known_result2)
    && EQUIVALENT(A + Linear_Expression(A), known_result2)
    && EQUIVALENT(A + Linear_Expression(A), known_result2)
    && EQUIVALENT(Linear_Expression(A) + A, known_result2)
    && EQUIVALENT(Linear_Expression(A) + Linear_Expression(A), known_result2);

  nout << "*** known_result2 ***" << endl
       << known_result2 << endl;

  return ok1 && ok2;
}

bool
test03() {
  Variable A(15);
  Variable B(10);

  Linear_Expression e1 = A;
  Linear_Expression e2 = B;

  Linear_Expression known_result1 = e1 - e2;

  bool ok1 = EQUIVALENT(A - B, known_result1)
    && EQUIVALENT(Linear_Expression(A) - B, known_result1)
    && EQUIVALENT(A - Linear_Expression(B), known_result1)
    && EQUIVALENT(Linear_Expression(A) - Linear_Expression(B), known_result1);

  nout << "*** known_result1 ***" << endl
       << known_result1 << endl;

  Linear_Expression known_result2 = e2 - e1;

  bool ok2 = EQUIVALENT(B - A, known_result2)
    && EQUIVALENT(Linear_Expression(B) - A, known_result2)
    && EQUIVALENT(B - Linear_Expression(A), known_result2)
    && EQUIVALENT(Linear_Expression(B) - Linear_Expression(A), known_result2);

  nout << "*** known_result2 ***" << endl
       << known_result2 << endl;

  Linear_Expression known_result3 = e1 - e1;

  bool ok3 = EQUIVALENT(A - A, known_result3)
    && EQUIVALENT(Linear_Expression(A) - A, known_result3)
    && EQUIVALENT(A - Linear_Expression(A), known_result3)
    && EQUIVALENT(Linear_Expression(A) - Linear_Expression(A), known_result3);

  nout << "*** known_result3 ***" << endl
       << known_result3 << endl;

  return ok1 && ok2 && ok3;
}


using Expression_Coefficients = std::array<int, 7>;

Linear_Expression
literal_expression(const Expression_Coefficients& coefficients,
                   int constant, dimension_type dimension, Representation r) {
  Linear_Expression result(Coefficient(constant), r);
  result.set_space_dimension(dimension);
  for (dimension_type i = 0; i < dimension; ++i) {
    result.set_coefficient(Variable(i), Coefficient(coefficients[i]));
  }
  return result;
}

bool
has_literal_coefficients(const Linear_Expression& expression,
                         const Expression_Coefficients& coefficients,
                         int constant, dimension_type dimension,
                         Representation r) {
  if (!expression.OK() || expression.space_dimension() != dimension
      || expression.representation() != r
      || expression.inhomogeneous_term() != constant) {
    return false;
  }
  for (dimension_type i = 0; i < dimension; ++i) {
    if (expression.coefficient(Variable(i)) != coefficients[i]) {
      return false;
    }
  }
  return true;
}

bool
linear_combination_coefficients() {
  // Zero terms, cancellation and scaling have literal coefficient oracles.
  // The gaps distinguish stored sparse coefficients from dense zero slots.
  const Expression_Coefficients x_coefficients = {{2, 0, -3, 0, 4, 0, 0}};
  const Expression_Coefficients y_coefficients = {{0, 5, 0, -2, 0, 0, 7}};
  struct Case {
    Representation x_representation;
    Representation y_representation;
    int x_multiplier;
    int y_multiplier;
    Expression_Coefficients expected;
    int constant;
  };
  const std::array<Case, 7> cases = {{
    {DENSE, DENSE, 0, 0, {{0, 0, 0, 0, 0, 0, 0}}, 0},
    {DENSE, SPARSE, 0, -2, {{0, -10, 0, 4, 0, 0, -14}}, -6},
    {SPARSE, DENSE, -3, 0, {{-6, 0, 9, 0, -12, 0, 0}}, 15},
    {SPARSE, SPARSE, 2, -3, {{4, -15, -6, 6, 8, 0, -21}}, -19},
    {DENSE, DENSE, 2, -3, {{4, -15, -6, 6, 8, 0, -21}}, -19},
    {DENSE, SPARSE, 2, -3, {{4, -15, -6, 6, 8, 0, -21}}, -19},
    {SPARSE, DENSE, 2, -3, {{4, -15, -6, 6, 8, 0, -21}}, -19}
  }};
  bool ok = true;
  unsigned index = 0;
  for (const Case& c : cases) {
    // The destination grows from dimension 5 to the source's dimension 7.
    Linear_Expression x
      = literal_expression(x_coefficients, -5, 5, c.x_representation);
    const Linear_Expression y
      = literal_expression(y_coefficients, 3, 7, c.y_representation);
    x.linear_combine_lax(y, Coefficient(c.x_multiplier),
                        Coefficient(c.y_multiplier));
    const bool geometry
      = has_literal_coefficients(x, c.expected, c.constant, 7,
                                 c.x_representation);
    const bool preserved
      = has_literal_coefficients(y, y_coefficients, 3, 7,
                                 c.y_representation);
    nout << "linear combination: case=" << index++
         << " alias=0 coefficients=" << geometry
         << " preserved=" << preserved << endl;
    ok &= geometry && preserved;
  }
  return ok;
}

bool
linear_expression_ordering() {
  struct Case {
    Expression_Coefficients x;
    Expression_Coefficients y;
    int x_constant;
    int y_constant;
    dimension_type x_dimension;
    dimension_type y_dimension;
    Representation x_representation;
    Representation y_representation;
    int expected;
  };
  // Homogeneous coefficients are compared from Variable(0) upward, before
  // the constant. A homogeneous difference has magnitude 2, a constant
  // difference magnitude 1. Trailing zero dimensions do not affect this order.
  const std::array<Case, 9> cases = {{
    {{{2, 0, -3, 0, 0, 0, 0}}, {{2, 0, -3, 0, 0, 0, 0}},
      7, 7, 3, 3, DENSE, DENSE, 0},
    {{{2, 0, -3, 0, 0, 0, 0}}, {{2, 0, -3, 0, 0, 0, 0}},
      7, 7, 3, 3, DENSE, SPARSE, 0},
    {{{2, 0, -3, 0, 0, 0, 0}}, {{2, 0, -3, 0, 0, 0, 0}},
      7, 7, 3, 3, SPARSE, DENSE, 0},
    {{{2, 0, -3, 0, 0, 0, 0}}, {{2, 0, -3, 0, 0, 0, 0}},
      7, 7, 3, 3, SPARSE, SPARSE, 0},
    {{{0, 0, -3, 0, 0, 0, 0}}, {{-1, 0, -3, 0, 0, 0, 0}},
      -9, 9, 3, 3, SPARSE, DENSE, 2},
    {{{2, 0, -3, 0, 0, 0, 0}}, {{2, 0, -2, 0, 0, 0, 0}},
      9, -9, 3, 3, DENSE, SPARSE, -2},
    {{{2, 0, 0, 0, 0, 0, 0}}, {{2, 0, 0, 0, 0, -4, 0}},
      -9, 9, 1, 6, SPARSE, DENSE, 2},
    {{{2, 0, -3, 0, 0, 0, 0}}, {{2, 0, -3, 0, 0, 0, 0}},
      7, 7, 3, 6, DENSE, SPARSE, 0},
    {{{2, 0, -3, 0, 0, 0, 0}}, {{2, 0, -3, 0, 0, 0, 0}},
      8, 7, 5, 5, SPARSE, DENSE, 1}
  }};
  bool ok = true;
  unsigned index = 0;
  for (const Case& c : cases) {
    const Linear_Expression x
      = literal_expression(c.x, c.x_constant, c.x_dimension,
                           c.x_representation);
    const Linear_Expression y
      = literal_expression(c.y, c.y_constant, c.y_dimension,
                           c.y_representation);
    const bool ordered
      = compare(x, y) == c.expected && compare(y, x) == -c.expected
        && compare(x, x) == 0 && compare(y, y) == 0;
    // Equality includes the stored dimension; its positive controls use
    // equally sized expressions in each of the four representation pairs.
    const bool equal = c.expected == 0 && c.x_dimension == c.y_dimension;
    const bool equality
      = x.is_equal_to(y) == equal && y.is_equal_to(x) == equal;
    const bool preserved
      = has_literal_coefficients(x, c.x, c.x_constant, c.x_dimension,
                                 c.x_representation)
        && has_literal_coefficients(y, c.y, c.y_constant, c.y_dimension,
                                    c.y_representation);
    nout << "linear expression ordering: case=" << index++
         << " ordered=" << ordered << " equality=" << equality
         << " preserved=" << preserved << endl;
    ok &= ordered && equality && preserved;
  }
  return ok;
}

bool
linear_combination_destination_tails() {
  struct Case {
    Expression_Coefficients x;
    int x_constant;
    dimension_type x_dimension;
    Expression_Coefficients y;
    int y_constant;
    dimension_type y_dimension;
    int c1;
    int c2;
    Expression_Coefficients expected;
    int constant;
  };
  const std::array<Case, 3> cases = {{
    // The existing implementation left A unscaled in this minimal example.
    {{{1, 0, 0, 0, 0, 0, 0}}, 0, 1,
      {{0, 0, 0, 0, 0, 0, 0}}, 3, 0, 2, 1,
      {{2, 0, 0, 0, 0, 0, 0}}, 3},
    // Scale a shared prefix and every destination-only coefficient.
    {{{2, 0, -3, 0, 4, 0, 7}}, -5, 7,
      {{1, 0, 0, 0, 0, 0, 0}}, 3, 1, -2, 3,
      {{-1, 0, 6, 0, -8, 0, -14}}, 19},
    // A zero multiplier also clears the destination-only tail.
    {{{2, 0, -3, 0, 4, 0, 7}}, -5, 7,
      {{0, 0, 0, 0, 0, 0, 0}}, 3, 0, 0, -2,
      {{0, 0, 0, 0, 0, 0, 0}}, -6}
  }};
  const std::array<Representation, 2> representations = {{DENSE, SPARSE}};
  bool ok = true;
  unsigned index = 0;
  for (const Case& c : cases) {
    for (Representation x_representation : representations) {
      for (Representation y_representation : representations) {
        for (unsigned method = (c.c1 == 0 || c.c2 == 0 ? 1 : 0);
             method < 2; ++method) {
          Linear_Expression x
            = literal_expression(c.x, c.x_constant, c.x_dimension,
                                 x_representation);
          const Linear_Expression y
            = literal_expression(c.y, c.y_constant, c.y_dimension,
                                 y_representation);
          if (method == 0) {
            x.linear_combine(y, Coefficient(c.c1), Coefficient(c.c2));
          }
          else {
            x.linear_combine_lax(y, Coefficient(c.c1), Coefficient(c.c2));
          }
          const bool geometry
            = has_literal_coefficients(x, c.expected, c.constant,
                                       c.x_dimension, x_representation);
          const bool preserved
            = has_literal_coefficients(y, c.y, c.y_constant, c.y_dimension,
                                       y_representation);
          nout << "linear combination destination tail: case=" << index++
               << " lax=" << method << " coefficients=" << geometry
               << " preserved=" << preserved << endl;
          ok &= geometry && preserved;
        }
      }
    }
  }
  return ok;
}

bool
linear_expression_self_assignments() {
  const Expression_Coefficients input = {{2, 0, -3, 4, 0, 0, 0}};
  const std::array<Representation, 2> representations = {{DENSE, SPARSE}};
  bool ok = true;
  for (Representation r : representations) {
    Linear_Expression x = literal_expression(input, 5, 4, r);
    x += x;
    const bool added
      = has_literal_coefficients(x, {{4, 0, -6, 8, 0, 0, 0}}, 10, 4, r);
    nout << "linear expression self assignment: operation=+= coefficients="
         << added << endl;
    ok &= added;

    x = literal_expression(input, 5, 4, r);
    x -= x;
    const bool subtracted
      = has_literal_coefficients(x, {{0, 0, 0, 0, 0, 0, 0}}, 0, 4, r);
    nout << "linear expression self assignment: operation=-= coefficients="
         << subtracted << endl;
    ok &= subtracted;
  }
  return ok;
}

bool
owned_scalar_arithmetic() {
  const std::array<Representation, 2> representations = {{DENSE, SPARSE}};
  const Expression_Coefficients input = {{2, 3, 0, 0, 0, 0, 0}};
  const Expression_Coefficients source = {{1, 1, 0, 0, 0, 0, 0}};
  bool ok = true;
  for (Representation r : representations) {
    for (unsigned method = 0; method < 2; ++method) {
      Linear_Expression x = literal_expression(input, 1, 2, r);
      const Linear_Expression y = literal_expression(source, 1, 2, r);
      // A Coefficient object owns its value even when initialized from an
      // accessor. A const_reference would still be borrowed on some backends.
      const Coefficient c1(x.coefficient(Variable(0)));
      const Coefficient c2(x.inhomogeneous_term());
      if (method == 0) {
        x.linear_combine(y, c1, c2);
      }
      else {
        x.linear_combine_lax(y, c1, c2);
      }
      const bool geometry
        = has_literal_coefficients(x, {{5, 7, 0, 0, 0, 0, 0}}, 3, 2, r);
      const bool preserved = has_literal_coefficients(y, source, 1, 2, r);
      nout << "owned scalar arithmetic: operation=combine lax=" << method
           << " coefficients=" << geometry << " preserved=" << preserved
           << endl;
      ok &= geometry && preserved;
    }

    Linear_Expression x = literal_expression(input, 2, 2, r);
    const Coefficient multiplier(x.coefficient(Variable(0)));
    x *= multiplier;
    const bool multiplied
      = has_literal_coefficients(x, {{4, 6, 0, 0, 0, 0, 0}}, 4, 2, r);
    nout << "owned scalar arithmetic: operation=multiply coefficients="
         << multiplied << endl;
    ok &= multiplied;

    x = literal_expression({{2, 4, 0, 0, 0, 0, 0}}, 6, 2, r);
    const Coefficient divisor(x.coefficient(Variable(0)));
    x /= divisor;
    const bool divided
      = has_literal_coefficients(x, {{1, 2, 0, 0, 0, 0, 0}}, 3, 2, r);
    nout << "owned scalar arithmetic: operation=exact-divide coefficients="
         << divided << endl;
    ok &= divided;
  }
  return ok;
}

bool
distinct_source_scalar_combination() {
  const Expression_Coefficients input = {{2, 0, -3, 0, 0, 0, 0}};
  const Expression_Coefficients source = {{3, 1, 0, 0, 0, 0, 2}};
  const std::array<Representation, 2> representations = {{DENSE, SPARSE}};
  bool ok = true;
  for (Representation x_representation : representations) {
    const Representation y_representation
      = (x_representation == DENSE ? SPARSE : DENSE);
    for (unsigned method = 0; method < 2; ++method) {
      Linear_Expression x
        = literal_expression(input, 1, 3, x_representation);
      const Linear_Expression y
        = literal_expression(source, 2, 7, y_representation);
      // Borrowing from a distinct source is valid: mutating and growing x
      // neither modifies y nor invalidates references into it.
      Coefficient_traits::const_reference c2 = y.coefficient(Variable(0));
      if (method == 0) {
        x.linear_combine(y, Coefficient(2), c2);
      }
      else {
        x.linear_combine_lax(y, Coefficient(2), c2);
      }
      const bool geometry
        = has_literal_coefficients(x, {{13, 3, -6, 0, 0, 0, 6}}, 8, 7,
                                   x_representation);
      const bool preserved
        = has_literal_coefficients(y, source, 2, 7, y_representation);
      nout << "distinct source scalar combination: lax=" << method
           << " coefficients=" << geometry << " preserved=" << preserved
           << endl;
      ok &= geometry && preserved;
    }
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(linear_combination_coefficients);
  DO_TEST(linear_expression_ordering);
  DO_TEST(linear_combination_destination_tails);
  DO_TEST(linear_expression_self_assignments);
  DO_TEST(owned_scalar_arithmetic);
  DO_TEST(distinct_source_scalar_combination);
END_MAIN
