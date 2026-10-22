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
#include <initializer_list>
#include <vector>
#include <array>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>

namespace {

using namespace Parma_Polyhedra_Library::IO_Operators;

bool
same_affine_value_and_dimension(const Linear_Expression& x,
                                const Linear_Expression& y) {
  if (x.space_dimension() != y.space_dimension()
      || x.inhomogeneous_term() != y.inhomogeneous_term())
    return false;
  for (dimension_type i = 0; i != x.space_dimension(); ++i) {
    if (x.coefficient(Variable(i)) != y.coefficient(Variable(i)))
      return false;
  }
  return true;
}

// Test operator-=(Linear_Expression& e1, const Linear_Expression& e2):
// in this case the dimension of e2 is strictly greater than
// the dimension of e1.
/*! @verifies PPL-SPEC-000077 Checks subtraction with dimension extension. */
bool
subtract_higher_dimensional_expression() {
  Variable A(0);
  Variable B(1);

  Linear_Expression e1 = A;
  Linear_Expression e2 = B;
  e1 -= e2;

  Linear_Expression known_result = A - B;

  bool ok = same_affine_value_and_dimension(e1, known_result);

  nout << "*** known_result ***" << endl
       << known_result << endl;

  return ok;
}

/*! @verifies PPL-SPEC-000077 Checks exact affine values of addition overloads. */
bool
variable_and_expression_addition_overloads_agree() {
  Variable A(15);
  Variable B(0);

  Linear_Expression e1 = A;
  Linear_Expression e2 = B;

  Linear_Expression known_result1 = e1 + e2;

  bool ok1 = same_affine_value_and_dimension(A + B, known_result1)
    && same_affine_value_and_dimension(B + A, known_result1)
    && same_affine_value_and_dimension(Linear_Expression(A) + B, known_result1)
    && same_affine_value_and_dimension(B + Linear_Expression(A), known_result1)
    && same_affine_value_and_dimension(A + Linear_Expression(B), known_result1)
    && same_affine_value_and_dimension(Linear_Expression(B) + A, known_result1)
    && same_affine_value_and_dimension(Linear_Expression(B) + Linear_Expression(A), known_result1);

  nout << "*** known_result1 ***" << endl
       << known_result1 << endl;

  Linear_Expression known_result2 = e1 + e1;

  bool ok2 = same_affine_value_and_dimension(A + A, known_result2)
    && same_affine_value_and_dimension(A + A, known_result2)
    && same_affine_value_and_dimension(Linear_Expression(A) + A, known_result2)
    && same_affine_value_and_dimension(A + Linear_Expression(A), known_result2)
    && same_affine_value_and_dimension(A + Linear_Expression(A), known_result2)
    && same_affine_value_and_dimension(Linear_Expression(A) + A, known_result2)
    && same_affine_value_and_dimension(Linear_Expression(A) + Linear_Expression(A), known_result2);

  nout << "*** known_result2 ***" << endl
       << known_result2 << endl;

  return ok1 && ok2;
}

/*! @verifies PPL-SPEC-000077 Checks exact affine values of subtraction overloads. */
bool
variable_and_expression_subtraction_overloads_agree() {
  Variable A(15);
  Variable B(10);

  Linear_Expression e1 = A;
  Linear_Expression e2 = B;

  Linear_Expression known_result1 = e1 - e2;

  bool ok1 = same_affine_value_and_dimension(A - B, known_result1)
    && same_affine_value_and_dimension(Linear_Expression(A) - B, known_result1)
    && same_affine_value_and_dimension(A - Linear_Expression(B), known_result1)
    && same_affine_value_and_dimension(Linear_Expression(A) - Linear_Expression(B), known_result1);

  nout << "*** known_result1 ***" << endl
       << known_result1 << endl;

  Linear_Expression known_result2 = e2 - e1;

  bool ok2 = same_affine_value_and_dimension(B - A, known_result2)
    && same_affine_value_and_dimension(Linear_Expression(B) - A, known_result2)
    && same_affine_value_and_dimension(B - Linear_Expression(A), known_result2)
    && same_affine_value_and_dimension(Linear_Expression(B) - Linear_Expression(A), known_result2);

  nout << "*** known_result2 ***" << endl
       << known_result2 << endl;

  Linear_Expression known_result3 = e1 - e1;

  bool ok3 = same_affine_value_and_dimension(A - A, known_result3)
    && same_affine_value_and_dimension(Linear_Expression(A) - A, known_result3)
    && same_affine_value_and_dimension(A - Linear_Expression(A), known_result3)
    && same_affine_value_and_dimension(Linear_Expression(A) - Linear_Expression(A), known_result3);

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


bool
mixed_expression_accumulation_and_cancellation() {
  const Expression_Coefficients input = {{2, 0, -3, 0, 0, 0, 0}};
  const Expression_Coefficients source = {{-1, 4, 0, 0, 5, -2, 0}};
  for (Representation x_rep : {DENSE, SPARSE}) {
    for (Representation y_rep : {DENSE, SPARSE}) {
      for (int factor : {0, 2, -3}) {
        Linear_Expression x
          = literal_expression(input, 7, factor == 0 ? 6 : 3, x_rep);
        const Linear_Expression y = literal_expression(source, -2, 6, y_rep);
        Expression_Coefficients expected = input;
        for (std::size_t i = 0; i < expected.size(); ++i)
          expected[i] += factor * source[i];
        add_mul_assign(x, Coefficient(factor), y);
        // The zero-factor control starts with equal dimensions, avoiding any
        // assumption about dimension growth when no coefficient is changed.
        if (!has_literal_coefficients(x, expected, 7-2*factor, 6, x_rep)
            || !has_literal_coefficients(y, source, -2, 6, y_rep))
          return false;
        sub_mul_assign(x, Coefficient(factor), y);
        if (!has_literal_coefficients(x, input, 7, 6, x_rep)
            || !has_literal_coefficients(y, source, -2, 6, y_rep))
          return false;
      }
    }
  }
  return true;
}

// Eliminating a variable determines the remaining linear form up to a
// nonzero scale. Cross-products check that meaning without prescribing the
// implementation's choice of integral normalization factors.
bool
has_proportional_coefficients(const Linear_Expression& actual,
                             const Expression_Coefficients& expected,
                             int constant, dimension_type dimension) {
  if (!actual.OK() || actual.space_dimension() != dimension)
    return false;
  dimension_type pivot = 0;
  while (pivot < dimension && expected[pivot] == 0)
    ++pivot;
  if (pivot == dimension || actual.coefficient(Variable(pivot)) == 0)
    return false;
  const Coefficient scale_n = actual.coefficient(Variable(pivot));
  const Coefficient scale_d = expected[pivot];
  for (dimension_type i = 0; i < dimension; ++i) {
    if (actual.coefficient(Variable(i)) * scale_d != expected[i] * scale_n)
      return false;
  }
  return actual.inhomogeneous_term() * scale_d == constant * scale_n;
}

bool
mixed_expression_variable_elimination() {
  for (Representation x_rep : {DENSE, SPARSE}) {
    for (Representation y_rep : {DENSE, SPARSE}) {
      for (int sign : {-1, 1}) {
        const Expression_Coefficients input = {{6*sign, -2, 5, 0, 0, 0, 0}};
        const Expression_Coefficients source = {{4, 2, -1, 0, 0, 0, 0}};
        Linear_Expression x = literal_expression(input, 7, 3, x_rep);
        const Linear_Expression y = literal_expression(source, 3, 3, y_rep);
        x.linear_combine(y, Variable(0));
        const Expression_Coefficients expected
          = {{0, -4-6*sign, 10+3*sign, 0, 0, 0, 0}};
        if (x.coefficient(Variable(0)) != 0
            || !has_proportional_coefficients(x, expected, 14-9*sign, 3)
            || x.representation() != x_rep
            || !has_literal_coefficients(y, source, 3, 3, y_rep))
          return false;
      }
    }
  }
  return true;
}

bool
expression_trivial_cycles_and_swaps() {
  const Expression_Coefficients input = {{3, 0, -2, 0, 5, 0, 0}};
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression x = literal_expression(input, -7, 5, rep);
    x.permute_space_dimensions({});
    x.permute_space_dimensions({Variable(2)});
    if (!has_literal_coefficients(x, input, -7, 5, rep))
      return false;
    x.permute_space_dimensions({Variable(0), Variable(4)});
    if (!has_literal_coefficients(x, {{5, 0, -2, 0, 3, 0, 0}}, -7, 5, rep))
      return false;
    x.swap_space_dimensions(Variable(0), Variable(4));
    x.swap_space_dimensions(Variable(1), Variable(1));
    if (!has_literal_coefficients(x, input, -7, 5, rep))
      return false;
  }
  return true;
}

bool
expression_long_cycles_through_zeroes() {
  const Expression_Coefficients input = {{3, 0, -2, 0, 5, 0, 0}};
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression x = literal_expression(input, -7, 5, rep);
    const std::vector<Variable> cycle
      = {Variable(0), Variable(1), Variable(2), Variable(3)};
    x.permute_space_dimensions(cycle);
    if (!has_literal_coefficients(x, {{0, 3, 0, -2, 5, 0, 0}}, -7, 5, rep))
      return false;
    for (unsigned i = 0; i < 3; ++i)
      x.permute_space_dimensions(cycle);
    if (!has_literal_coefficients(x, input, -7, 5, rep))
      return false;
    x.permute_space_dimensions({Variable(4), Variable(1), Variable(2)});
    if (!has_literal_coefficients(x, {{3, 5, 0, 0, -2, 0, 0}}, -7, 5, rep))
      return false;
  }
  return true;
}

bool
expression_dimension_compaction_and_shift() {
  const Expression_Coefficients input = {{2, 0, -3, 4, 0, 5, -6}};
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression x = literal_expression(input, 11, 7, rep);
    Variables_Set removed;
    removed.insert(Variable(1));
    removed.insert(Variable(4));
    removed.insert(Variable(6));
    x.remove_space_dimensions(removed);
    if (!has_literal_coefficients(x, {{2, -3, 4, 5, 0, 0, 0}}, 11, 4, rep))
      return false;
    x.shift_space_dimensions(Variable(1), 2);
    if (!has_literal_coefficients(x, {{2, 0, 0, -3, 4, 5, 0}}, 11, 6, rep))
      return false;
    Variables_Set inserted;
    inserted.insert(Variable(1));
    inserted.insert(Variable(2));
    x.remove_space_dimensions(inserted);
    if (!has_literal_coefficients(x, {{2, -3, 4, 5, 0, 0, 0}}, 11, 4, rep))
      return false;
  }
  return true;
}

bool
expression_sized_copy_and_representation_history() {
  const Expression_Coefficients input = {{2, 0, -3, 0, 0, 5, 0}};
  for (Representation rep : {DENSE, SPARSE}) {
    const Representation other = rep == DENSE ? SPARSE : DENSE;
    const Linear_Expression source = literal_expression(input, -9, 6, rep);
    Linear_Expression x(source, 3, other);
    if (!has_literal_coefficients(x, {{2, 0, -3, 0, 0, 0, 0}}, -9, 3, other))
      return false;
    x.set_space_dimension(7);
    x.set_representation(rep);
    if (!has_literal_coefficients(x, {{2, 0, -3, 0, 0, 0, 0}}, -9, 7, rep))
      return false;
    Linear_Expression grown(source, 7, other);
    if (!has_literal_coefficients(grown, input, -9, 7, other)
        || !has_literal_coefficients(source, input, -9, 6, rep))
      return false;
    grown.set_space_dimension(0);
    if (!has_literal_coefficients(grown, {}, -9, 0, other))
      return false;
    grown.set_space_dimension(4);
    if (!has_literal_coefficients(grown, {}, -9, 4, other))
      return false;
  }
  return true;
}

bool
expression_nonzero_iterator_boundaries() {
  const Expression_Coefficients input = {{0, 3, 0, -2, 0, 0, 5}};
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression x = literal_expression(input, 8, 7, rep);
    const Linear_Expression& view = x;
    for (dimension_type key = 0; key < 7; ++key) {
      const dimension_type expected = key <= 1 ? 1 : key <= 3 ? 3 : 6;
      const auto i = view.lower_bound(Variable(key));
      if (i == view.end() || i.variable().id() != expected
          || *i != input[expected])
        return false;
    }
    auto i = view.begin();
    for (dimension_type expected : {1, 3, 6}) {
      if (i == view.end() || i.variable().id() != expected
          || *i != input[expected])
        return false;
      ++i;
    }
    if (i != view.end())
      return false;
    x.set_coefficient(Variable(3), Coefficient(0));
    x.set_space_dimension(6);
    const auto last = view.lower_bound(Variable(2));
    if (last != view.end()
        || !has_literal_coefficients(x, {{0, 3, 0, 0, 0, 0, 0}}, 8, 6, rep))
      return false;
    x.set_coefficient(Variable(1), Coefficient(0));
    if (view.begin() != view.end())
      return false;
  }
  return true;
}

bool
expression_gcd_sign_and_zero_history() {
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression x
      = literal_expression({{0, -6, 0, 9, 0, 0, 0}}, 15, 4, rep);
    x.normalize();
    if (!has_literal_coefficients(x, {{0, -2, 0, 3, 0, 0, 0}}, 5, 4, rep))
      return false;
    x.sign_normalize();
    if (!has_literal_coefficients(x, {{0, 2, 0, -3, 0, 0, 0}}, -5, 4, rep))
      return false;
    Variables_Set holes;
    holes.insert(Variable(0));
    holes.insert(Variable(2));
    if (!x.all_zeroes(holes) || x.is_zero()
        || x.all_homogeneous_terms_are_zero())
      return false;
    Linear_Expression constant(Coefficient(-12), rep);
    constant.set_space_dimension(4);
    constant.normalize();
    constant.sign_normalize();
    if (!has_literal_coefficients(constant, {}, -1, 4, rep)
        || !constant.all_homogeneous_terms_are_zero() || constant.is_zero())
      return false;
    constant.set_inhomogeneous_term(Coefficient(0));
    constant.normalize();
    constant.sign_normalize();
    if (!has_literal_coefficients(constant, {}, 0, 4, rep) || !constant.is_zero())
      return false;
  }
  return true;
}

bool
expression_cross_representation_swap_history() {
  const Expression_Coefficients left = {{2, 0, -3, 0, 0, 0, 0}};
  const Expression_Coefficients right = {{0, 4, 0, 0, 5, 0, 0}};
  for (Representation rep : {DENSE, SPARSE}) {
    const Representation other = rep == DENSE ? SPARSE : DENSE;
    Linear_Expression x = literal_expression(left, 7, 3, rep);
    Linear_Expression y = literal_expression(right, -2, 5, other);
    swap(x, y);
    if (!has_literal_coefficients(x, right, -2, 5, other)
        || !has_literal_coefficients(y, left, 7, 3, rep))
      return false;
    x.set_coefficient(Variable(4), Coefficient(0));
    swap(x, y);
    if (!has_literal_coefficients(x, left, 7, 3, rep)
        || !has_literal_coefficients(y, {{0, 4, 0, 0, 0, 0, 0}}, -2, 5, other))
      return false;
  }
  return true;
}


bool
expression_variable_accumulation_and_growth() {
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression x
      = literal_expression({{2, 0, 0, 0, 0, 0, 0}}, 7, 2, rep);
    // Each factor is an independent coefficient, never borrowed from x.
    add_mul_assign(x, Coefficient(3), Variable(5));
    if (!has_literal_coefficients(x, {{2, 0, 0, 0, 0, 3, 0}}, 7, 6, rep))
      return false;
    sub_mul_assign(x, Coefficient(3), Variable(5));
    if (!has_literal_coefficients(x, {{2, 0, 0, 0, 0, 0, 0}}, 7, 6, rep))
      return false;
    sub_mul_assign(x, Coefficient(-4), Variable(6));
    if (!has_literal_coefficients(x, {{2, 0, 0, 0, 0, 0, 4}}, 7, 7, rep))
      return false;
    add_mul_assign(x, Coefficient(-2), Variable(0));
    if (!has_literal_coefficients(x, {{0, 0, 0, 0, 0, 0, 4}}, 7, 7, rep))
      return false;
    // Zero factors operate on existing dimensions; they must preserve all
    // values without assuming a dimension convention for a zero update.
    add_mul_assign(x, Coefficient(0), Variable(4));
    sub_mul_assign(x, Coefficient(0), Variable(4));
    if (!has_literal_coefficients(x, {{0, 0, 0, 0, 0, 0, 4}}, 7, 7, rep))
      return false;
    add_mul_assign(x, Coefficient(-4), Variable(6));
    add_mul_assign(x, Coefficient(2), Variable(2));
    sub_mul_assign(x, Coefficient(2), Variable(2));
    if (!has_literal_coefficients(x, {}, 7, 7, rep)
        || !x.all_homogeneous_terms_are_zero() || x.is_zero())
      return false;
  }
  return true;
}

// The four literal products below are 2, 22, 0 and -22:
// c0*d + cA*gA + cB*gB.  Epsilon is not part of that sum.
bool
reduced_constraint_generator_assignments() {
  const Variable A(0), B(1);
  struct Case {
    int a, b, constant, x, y, divisor, expected;
  };
  const Case cases[] = {
    {1, 0, 0, 2, 0, 1, 2},
    {3, -2, 5, 2, -3, 2, 22},
    {3, 2, 0, 2, -3, 1, 0},
    {-3, 2, -5, 2, -3, 2, -22}
  };
  for (const Case& k : cases) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (Representation gr : {DENSE, SPARSE}) {
        const Linear_Expression ce(k.a*A + k.b*B + k.constant, cr);
        Constraint nnc = ce > 0;
        Constraint closed = ce >= 0;
        nnc.set_representation(cr);
        closed.set_representation(cr);
        const Linear_Expression ge(k.x*A + k.y*B, gr);
        Generator closure = closure_point(ge, k.divisor);
        Generator p = point(ge, k.divisor);
        closure.set_representation(gr);
        p.set_representation(gr);
        const Constraint old_nnc(nnc), old_closed(closed);
        const Generator old_closure(closure), old_p(p);
        Coefficient result(999);
        Scalar_Products::reduced_assign(result, nnc, closure);
        if (result != k.expected)
          return false;
        Scalar_Products::reduced_assign(result, closure, nnc);
        if (result != k.expected)
          return false;
        // Only the first operand must have an epsilon coordinate.
        Scalar_Products::reduced_assign(result, nnc, p);
        if (result != k.expected)
          return false;
        Scalar_Products::reduced_assign(result, closure, closed);
        if (result != k.expected
            || nnc != old_nnc || closed != old_closed
            || !closure.is_equal_to(old_closure) || !p.is_equal_to(old_p)
            || nnc.representation() != cr || closed.representation() != cr
            || closure.representation() != gr || p.representation() != gr
            || !nnc.OK() || !closed.OK() || !closure.OK() || !p.OK())
          return false;
      }
    }
  }
  return true;
}

bool
reduced_generator_constraint_signs() {
  const Variable A(0), B(1);
  struct Case {
    int a, b, constant, x, y, divisor, expected_sign;
  };
  // These signs follow from the literal products 2, 22, 0 and -22.
  const Case cases[] = {
    {1, 0, 0, 2, 0, 1, 1},
    {3, -2, 5, 2, -3, 2, 1},
    {3, 2, 0, 2, -3, 1, 0},
    {-3, 2, -5, 2, -3, 2, -1}
  };
  for (const Case& k : cases) {
    for (Representation gr : {DENSE, SPARSE}) {
      for (Representation cr : {DENSE, SPARSE}) {
        Generator g = closure_point(Linear_Expression(k.x*A + k.y*B, gr),
                                    k.divisor);
        g.set_representation(gr);
        const Generator old_g(g);
        const Linear_Expression ce(k.a*A + k.b*B + k.constant, cr);
        for (bool strict : {false, true}) {
          Constraint c = strict ? ce > 0 : ce >= 0;
          c.set_representation(cr);
          const Constraint old_c(c);
          if (Scalar_Products::reduced_sign(g, c) != k.expected_sign
              || c != old_c || !g.is_equal_to(old_g)
              || c.representation() != cr || g.representation() != gr
              || !c.OK() || !g.OK())
            return false;
        }
      }
    }
  }
  return true;
}

bool
grid_reduced_visible_coordinates() {
  const Variable A(0), B(1), C(2);
  struct Case {
    int b, c, expected;
  };
  // (3,5).(1,-2)=-7; (3,5).(1,0)=3; (3,5).(1,2)=13.
  // The third visible coordinate contributes 7*11=77, when present.
  const Case cases[] = {
    {-2, 0, -7}, {0, 0, 3}, {2, 0, 13},
    {-2, 11, 70}, {0, 11, 80}, {2, 11, 90}
  };
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        Linear_Expression ge(3*A + 5*B, gr);
        Linear_Expression ce(A + k.b*B, cr);
        if (k.c != 0) {
          ge += 7*C;
          ce += k.c*C;
        }
        Grid_Generator g = grid_line(ge);
        Congruence c = (ce %= 0);
        g.set_representation(gr);
        c.set_representation(cr);
        const Grid_Generator old_g(g);
        const Congruence old_c(c);
        Coefficient result(999);
        Scalar_Products::reduced_assign(result, g, c);
        if (result != k.expected || !g.is_equal_to(old_g) || c != old_c
            || g.representation() != gr || c.representation() != cr
            || !g.OK() || !c.OK())
          return false;
      }
    }
  }
  return true;
}

bool
grid_reduced_divisor_and_inhomogeneous_terms() {
  const Variable A(0), B(1), C(2);
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (bool is_point : {false, true}) {
        Grid_Generator g = is_point
          ? grid_point(Linear_Expression(3*A + 5*B, gr), 2)
          : parameter(Linear_Expression(3*A + 5*B, gr), 2);
        g.set_representation(gr);
        const Grid_Generator old_g(g);
        for (bool extra_dimension : {false, true}) {
          Linear_Expression ce(A + 2*B + 7, cr);
          if (extra_dimension)
            ce += 11*C;
          Congruence c = (ce %= 0);
          c.set_representation(cr);
          const Congruence old_c(c);
          Coefficient result(999);
          Scalar_Products::reduced_assign(result, g, c);
          // A point has constant coefficient 2: 2*7+3*1+5*2=27.
          // A parameter has constant coefficient zero: 0*7+3*1+5*2=13.
          // Its hidden divisor 2 never pairs with the extra C coefficient.
          const int expected = is_point ? 27 : 13;
          if (result != expected || !g.is_equal_to(old_g) || c != old_c
              || g.divisor() != 2 || g.coefficient(A) != 3
              || g.coefficient(B) != 5 || c.inhomogeneous_term() != 7
              || g.representation() != gr || c.representation() != cr
              || !g.OK() || !c.OK())
            return false;
        }
      }
    }
  }
  return true;
}

bool
grid_reduced_zero_dimensional_constant() {
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (bool is_point : {false, true}) {
        Grid_Generator g = is_point
          ? grid_point(Linear_Expression(Coefficient(0), gr), 2)
          : parameter(Linear_Expression(Coefficient(0), gr), 2);
        g.set_representation(gr);
        Congruence c = (Linear_Expression(Coefficient(7), cr) %= 0);
        c.set_representation(cr);
        const Grid_Generator old_g(g);
        const Congruence old_c(c);
        Coefficient result(999);
        Scalar_Products::reduced_assign(result, g, c);
        // The origin point is normalized to constant coefficient 1,
        // so its product is 1*7.  The zero parameter has constant zero;
        // its hidden divisor 2 must not enter the product.
        const int expected = is_point ? 7 : 0;
        const int divisor = is_point ? 1 : 2;
        if (result != expected || g.divisor() != divisor
            || g.space_dimension() != 0 || c.space_dimension() != 0
            || c.inhomogeneous_term() != 7
            || !g.is_equal_to(old_g) || c != old_c
            || g.representation() != gr || c.representation() != cr
            || !g.OK() || !c.OK())
          return false;
      }
    }
  }
  return true;
}

// The homogeneous product omits the constant and any hidden divisor.
// These literals are 3*2-2*(-3)=12, 3*2+2*(-3)=0 and -3*2+2*(-3)=-12.
bool
homogeneous_grid_congruence_products() {
  const Variable A(0), B(1), C(2);
  struct Case { int a, b, expected; };
  const Case cases[] = {{3, -2, 12}, {3, 2, 0}, {-3, 2, -12}};
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        for (bool is_point : {false, true}) {
          Grid_Generator g = is_point
            ? grid_point(Linear_Expression(2*A - 3*B, gr), 5)
            : parameter(Linear_Expression(2*A - 3*B, gr), 5);
          g.set_representation(gr);
          Congruence c = (Linear_Expression(k.a*A + k.b*B + 7 + 11*C, cr)
                          %= 0);
          c.set_representation(cr);
          const Grid_Generator old_g(g);
          const Congruence old_c(c);
          Coefficient result(999);
          Scalar_Products::homogeneous_assign(result, g, c);
          if (result != k.expected || !g.is_equal_to(old_g) || c != old_c
              || g.representation() != gr || c.representation() != cr
              || !g.OK() || !c.OK())
            return false;
        }
      }
    }
  }
  return true;
}

bool
homogeneous_grid_constraint_products_and_signs() {
  const Variable A(0), B(1), C(2);
  struct Case { int a, b, expected, expected_sign; };
  const Case cases[] = {{3, -2, 12, 1}, {3, 2, 0, 0}, {-3, 2, -12, -1}};
  for (Representation gr : {DENSE, SPARSE}) {
    for (Representation cr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        Grid_Generator g = grid_point(Linear_Expression(2*A - 3*B, gr), 5);
        g.set_representation(gr);
        const Grid_Generator old_g(g);
        const Linear_Expression ce(k.a*A + k.b*B + 7 + 11*C, cr);
        for (bool strict : {false, true}) {
          Constraint c = strict ? ce > 0 : ce >= 0;
          c.set_representation(cr);
          const Constraint old_c(c);
          Coefficient result(999);
          Scalar_Products::homogeneous_assign(result, g, c);
          if (result != k.expected
              || Scalar_Products::homogeneous_sign(g, c) != k.expected_sign
              || !g.is_equal_to(old_g) || c != old_c
              || g.representation() != gr || c.representation() != cr
              || !g.OK() || !c.OK())
            return false;
        }
      }
    }
  }
  return true;
}

bool
topology_adjusted_scalar_product_signs() {
  const Variable A(0), B(1);
  struct Case { int a, b, constant, expected; };
  const Case cases[] = {{3, -2, 5, 1}, {3, 2, 0, 0}, {-3, 2, -5, -1}};
  for (Representation cr : {DENSE, SPARSE}) {
    for (Representation gr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        const Linear_Expression ce(k.a*A + k.b*B + k.constant, cr);
        for (bool strict : {false, true}) {
          Constraint c = strict ? ce > 0 : ce >= 0;
          c.set_representation(cr);
          const Constraint old_c(c);
          for (bool closure : {false, true}) {
            Generator g = closure
              ? closure_point(Linear_Expression(2*A - 3*B, gr), 2)
              : point(Linear_Expression(2*A - 3*B, gr), 2);
            g.set_representation(gr);
            const Generator old_g(g);
            const Topology_Adjusted_Scalar_Product_Sign c_sign(c), g_sign(g);
            if (c_sign(c, g) != k.expected || g_sign(g, c) != k.expected
                || c != old_c || !g.is_equal_to(old_g)
                || c.representation() != cr || g.representation() != gr
                || !c.OK() || !g.OK())
              return false;
          }
        }
      }
    }
  }
  // A Generator_System containing a closure point gives its point NNC
  // topology as well.  The topology-adjusted product discards epsilon,
  // so the point at A=1 satisfies A>0 with positive reduced product.
  for (Representation rep : {DENSE, SPARSE}) {
    Generator_System gs;
    gs.insert(closure_point(Linear_Expression(A, rep)));
    gs.insert(point(Linear_Expression(A, rep)));
    const Constraint c = Linear_Expression(A, rep) > 0;
    bool found_point = false;
    for (const Generator& g : gs) {
      if (g.is_point()) {
        const Topology_Adjusted_Scalar_Product_Sign c_sign(c), g_sign(g);
        const Constraint old_c(c);
        const Generator old_g(g);
        Coefficient full(999), reduced(999);
        Scalar_Products::assign(full, c, g);
        if (full != 0 || c_sign(c, g) != 1 || g_sign(g, c) != 1
            || g.coefficient(A) != 1 || g.divisor() != 1)
          return false;
        // Both rows have nonzero epsilon: its product is -1.  Each typed
        // reduced overload must omit it and retain the literal product 1.
        Scalar_Products::reduced_assign(reduced, c, g);
        if (reduced != 1)
          return false;
        Scalar_Products::reduced_assign(reduced, g, c);
        if (reduced != 1 || Scalar_Products::reduced_sign(c, g) != 1
            || Scalar_Products::reduced_sign(g, c) != 1
            || c != old_c || !g.is_equal_to(old_g))
          return false;
        found_point = true;
      }
    }
    if (!found_point || !gs.OK() || !c.OK())
      return false;
  }
  return true;
}

bool
full_expression_scalar_products_and_ranges() {
  const Variable A(0), B(1), C(2);
  struct Case { int a, b, constant, expected, homogeneous; };
  const Case cases[] = {
    {3, -2, 5, 22, 12}, {3, 2, 0, 0, 0}, {-3, 2, -5, -22, -12}
  };
  for (Representation xr : {DENSE, SPARSE}) {
    for (Representation yr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        const Linear_Expression x(k.a*A + k.b*B + k.constant, xr);
        const Linear_Expression y(2*A - 3*B + 2 + 11*C, yr);
        const Linear_Expression old_x(x), old_y(y);
        Coefficient result(999);
        Scalar_Products::assign(result, x, y);
        if (result != k.expected)
          return false;
        Scalar_Products::homogeneous_assign(result, x, y);
        if (result != k.homogeneous
            || Scalar_Products::homogeneous_sign(x, y)
                 != (k.homogeneous > 0 ? 1 : k.homogeneous < 0 ? -1 : 0)
            || Scalar_Products::sign(x, y)
                 != (k.expected > 0 ? 1 : k.expected < 0 ? -1 : 0)
            || x.representation() != xr || y.representation() != yr
            || !x.is_equal_to(old_x) || !y.is_equal_to(old_y)
            || !x.OK() || !y.OK())
          return false;
      }
#ifdef PPL_GMP_INTEGERS
      // With N=2^65, the product (N,-1).(N,1) is 2^130-1.
      const Coefficient n("36893488147419103232");
      const Linear_Expression x(n*A - B, xr), y(n*A + B, yr);
      Coefficient result(999);
      Scalar_Products::assign(result, x, y);
      if (result != Coefficient("1361129467683753853853498429727072845823"))
        return false;
#endif // defined(PPL_GMP_INTEGERS)
    }
  }
  return true;
}

bool
full_constraint_grid_products() {
  const Variable A(0), B(1);
  struct Case { int a, b, constant, expected; };
  // The Grid point is (2,-3)/2: its homogeneous row is (2,2,-3,0).
  const Case cases[] = {{3, -2, 5, 22}, {3, 2, 0, 0}, {-3, 2, -5, -22}};
  for (Representation cr : {DENSE, SPARSE}) {
    for (Representation gr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        Constraint c = Linear_Expression(k.a*A + k.b*B + k.constant, cr) >= 0;
        c.set_representation(cr);
        Grid_Generator g = grid_point(Linear_Expression(2*A - 3*B, gr), 2);
        g.set_representation(gr);
        const Constraint old_c(c);
        const Grid_Generator old_g(g);
        Coefficient result(999);
        Scalar_Products::assign(result, c, g);
        if (result != k.expected
            || Scalar_Products::sign(c, g)
                 != (k.expected > 0 ? 1 : k.expected < 0 ? -1 : 0)
            || c != old_c || !g.is_equal_to(old_g)
            || c.representation() != cr || g.representation() != gr
            || !c.OK() || !g.OK())
          return false;
      }
    }
  }
  return true;
}

bool
homogeneous_expression_generator_products() {
  const Variable A(0), B(1), C(2);
  struct Case { int a, b, expected; };
  const Case cases[] = {{3, -2, 12}, {3, 2, 0}, {-3, 2, -12}};
  for (Representation er : {DENSE, SPARSE}) {
    for (Representation gr : {DENSE, SPARSE}) {
      for (const Case& k : cases) {
        const Linear_Expression e(k.a*A + k.b*B + 7, er);
        const Linear_Expression old_e(e);
        for (bool closure : {false, true}) {
          Generator g = closure
            ? closure_point(Linear_Expression(2*A - 3*B + 11*C, gr), 5)
            : point(Linear_Expression(2*A - 3*B + 11*C, gr), 5);
          g.set_representation(gr);
          const Generator old_g(g);
          Coefficient result(999);
          Scalar_Products::homogeneous_assign(result, e, g);
          if (result != k.expected
              || Scalar_Products::homogeneous_sign(e, g)
                   != (k.expected > 0 ? 1 : k.expected < 0 ? -1 : 0)
              || !e.is_equal_to(old_e) || !g.is_equal_to(old_g)
              || e.representation() != er || g.representation() != gr
              || !e.OK() || !g.OK())
            return false;
        }
      }
    }
  }
  return true;
}

// Implementation coefficient indices include the constant in slot zero.
// All expected ranges below were tabulated from the literal coefficient rows.
template <typename Row>
Linear_Expression_Impl<Row>
expression_impl_row(std::initializer_list<int> coefficients) {
  Linear_Expression_Impl<Row> result;
  result.set_space_dimension(coefficients.size() - 1);
  dimension_type index = 0;
  for (int coefficient : coefficients)
    result.set(index++, Coefficient(coefficient));
  return result;
}

template <typename Row>
bool
expression_impl_has_row(const Linear_Expression_Impl<Row>& expression,
                        std::initializer_list<int> coefficients) {
  if (!expression.OK() || expression.space_dimension() + 1 != coefficients.size())
    return false;
  dimension_type index = 0;
  for (int coefficient : coefficients) {
    if (expression.get(index++) != coefficient)
      return false;
  }
  return true;
}

template <typename Row>
bool
expression_export_has_row(const Row& row,
                          std::initializer_list<int> coefficients) {
  if (!row.OK() || row.size() != coefficients.size())
    return false;
  dimension_type index = 0;
  for (int coefficient : coefficients) {
    if (row.get(index++) != coefficient)
      return false;
  }
  return true;
}

template <typename Row>
bool
internal_zero_ranges() {
  const auto x = expression_impl_row<Row>({11, 0, -6, 0, 9, 0, 0, -3});
  const Linear_Expression_Interface& view = x;
  struct Case {
    dimension_type first, last, zeroes, first_nonzero, last_nonzero;
    bool all_zero;
  };
  const Case cases[] = {
    {0, 8, 4, 0, 7, false}, {1, 7, 4, 2, 4, false},
    {1, 2, 1, 2, 2, true}, {3, 7, 3, 4, 4, false},
    {5, 7, 2, 7, 7, true}, {7, 8, 0, 7, 7, false},
    {2, 2, 0, 2, 2, true}, {0, 0, 0, 0, 0, true}
  };
  for (const Case& k : cases) {
    if (view.all_zeroes(k.first, k.last) != k.all_zero
        || view.num_zeroes(k.first, k.last) != k.zeroes
        || view.first_nonzero(k.first, k.last) != k.first_nonzero
        || view.last_nonzero(k.first, k.last) != k.last_nonzero)
      return false;
  }
  return view.last_nonzero() == 7 && x.OK();
}

bool
expression_internal_zero_ranges() {
  return internal_zero_ranges<Dense_Row>() && internal_zero_ranges<Sparse_Row>();
}

template <typename Row>
bool
internal_constant_ranges() {
  for (int constant : {0, -5}) {
    const auto x = expression_impl_row<Row>({constant});
    const Linear_Expression_Interface& view = x;
    const bool zero = constant == 0;
    if (view.space_dimension() != 0 || view.all_zeroes(0, 1) != zero
        || view.num_zeroes(0, 1) != (zero ? 1U : 0U)
        || view.first_nonzero(0, 1) != (zero ? 1U : 0U)
        || view.last_nonzero(0, 1) != (zero ? 1U : 0U)
        || !view.all_homogeneous_terms_are_zero()
        || !view.all_zeroes(0, 0) || !view.all_zeroes(1, 1)
        || view.num_zeroes(1, 1) != 0 || !view.OK())
      return false;
  }
  return true;
}

bool
expression_internal_constant_ranges() {
  return internal_constant_ranges<Dense_Row>()
    && internal_constant_ranges<Sparse_Row>();
}

template <typename Row>
bool
internal_except_support_masks() {
  const auto x = expression_impl_row<Row>({0, 0, -6, 0, 9, 0, 0, -3});
  const Linear_Expression_Interface& view = x;
  struct Case {
    std::initializer_list<dimension_type> ignored;
    dimension_type first, last;
    bool expected;
  };
  // The only nonzero homogeneous coefficients are those of B, D and G.
  const Case cases[] = {
    {{}, 0, 8, false}, {{1, 3, 6}, 0, 8, true},
    {{1, 3}, 0, 8, false}, {{0, 1, 3, 4, 5, 6}, 0, 8, true},
    {{1, 3}, 0, 7, true}, {{3, 6}, 3, 8, true},
    {{}, 2, 3, false}, {{}, 1, 2, true},
    {{}, 3, 3, true}, {{}, 0, 0, true}
  };
  for (const Case& k : cases) {
    Variables_Set ignored;
    for (dimension_type i : k.ignored)
      ignored.insert(Variable(i));
    if (view.all_zeroes_except(ignored, k.first, k.last) != k.expected)
      return false;
  }
  return x.OK();
}

bool
expression_internal_except_support_masks() {
  return internal_except_support_masks<Dense_Row>()
    && internal_except_support_masks<Sparse_Row>();
}

template <typename Row>
bool
internal_except_constant_boundary() {
  const auto x = expression_impl_row<Row>({11, 0, -6, 0, 9, 0, 0, -3});
  const Linear_Expression_Interface& view = x;
  Variables_Set all_variables;
  for (dimension_type i = 0; i != 7; ++i)
    all_variables.insert(Variable(i));
  Variables_Set no_variables;
  // Ignoring every variable never ignores the distinct constant slot.
  return !view.all_zeroes_except(all_variables, 0, 8)
    && !view.all_zeroes_except(all_variables, 0, 1)
    && view.all_zeroes_except(all_variables, 1, 8)
    && !view.all_zeroes_except(no_variables, 1, 8)
    && view.all_zeroes_except(no_variables, 1, 2)
    && view.all_zeroes_except(no_variables, 1, 1) && view.OK();
}

bool
expression_internal_except_constant_boundary() {
  return internal_except_constant_boundary<Dense_Row>()
    && internal_except_constant_boundary<Sparse_Row>();
}

template <typename Row>
bool
internal_range_gcd() {
  const auto x = expression_impl_row<Row>({12, 0, -18, 0, 30, 0, -7});
  const Linear_Expression_Interface& view = x;
  struct Case { dimension_type first, last; int expected; };
  const Case cases[] = {
    {0, 6, 6}, {0, 1, 12}, {2, 5, 6}, {2, 3, 18},
    {4, 5, 30}, {1, 2, 0}, {5, 6, 0}, {3, 3, 0},
    {0, 7, 1}, {6, 7, 7}
  };
  for (const Case& k : cases) {
    if (view.gcd(k.first, k.last) != k.expected)
      return false;
  }
  return view.OK();
}

bool
expression_internal_range_gcd() {
  return internal_range_gcd<Dense_Row>() && internal_range_gcd<Sparse_Row>();
}

template <typename Row>
bool
internal_range_scaling_history() {
  auto x = expression_impl_row<Row>({12, 0, -18, 0, 30, 0});
  Linear_Expression_Interface& view = x;
  const Coefficient minus_two(-2), minus_three(-3), zero(0);
  view.mul_assign(minus_two, 1, 5);
  if (!expression_impl_has_row(x, {12, 0, 36, 0, -60, 0}))
    return false;
  view.exact_div_assign(minus_three, 2, 5);
  if (!expression_impl_has_row(x, {12, 0, -12, 0, 20, 0}))
    return false;
  view.mul_assign(zero, 2, 3);
  if (!expression_impl_has_row(x, {12, 0, 0, 0, 20, 0}))
    return false;
  // Empty updates preserve the constant and the nonempty suffix.
  view.mul_assign(zero, 0, 0);
  view.exact_div_assign(minus_two, 4, 4);
  return expression_impl_has_row(x, {12, 0, 0, 0, 20, 0});
}

bool
expression_internal_range_scaling_history() {
  return internal_range_scaling_history<Dense_Row>()
    && internal_range_scaling_history<Sparse_Row>();
}

template <typename Left_Row, typename Right_Row>
bool
internal_dot_product_ranges() {
  const auto x = expression_impl_row<Left_Row>({5, 2, 0, -3, 0, 4, 0, 0});
  const auto y = expression_impl_row<Right_Row>({-2, 7, 11, 0, -5, -1, 0, 6});
  const Linear_Expression_Interface& dispatched_y = y;
  const Linear_Expression_Interface& view = x;
  struct Case { dimension_type first, last; int product, sign; };
  // Slot products are (-10,14,0,0,0,-4,0,0), including cancellation.
  const Case cases[] = {
    {0, 8, 0, 0}, {0, 1, -10, -1}, {1, 8, 10, 1},
    {0, 2, 4, 1}, {5, 8, -4, -1}, {2, 5, 0, 0},
    {4, 4, 0, 0}, {0, 0, 0, 0}
  };
  for (const Case& k : cases) {
    Coefficient direct(999), dispatched(999);
    x.scalar_product_assign(direct, y, k.first, k.last);
    view.scalar_product_assign(dispatched, dispatched_y, k.first, k.last);
    if (direct != k.product || dispatched != k.product
        || x.scalar_product_sign(y, k.first, k.last) != k.sign
        || view.scalar_product_sign(dispatched_y, k.first, k.last) != k.sign)
      return false;
  }
  return x.OK() && y.OK();
}

bool
expression_internal_dot_product_ranges() {
  return internal_dot_product_ranges<Dense_Row, Dense_Row>()
    && internal_dot_product_ranges<Dense_Row, Sparse_Row>()
    && internal_dot_product_ranges<Sparse_Row, Dense_Row>()
    && internal_dot_product_ranges<Sparse_Row, Sparse_Row>();
}

template <typename Left_Row, typename Right_Row>
bool
internal_disjoint_dot_support() {
  const auto x = expression_impl_row<Left_Row>({0, 2, 0, -3, 0, 4, 0, 0});
  auto y = expression_impl_row<Right_Row>({7, 0, 11, 0, -5, 0, 0, 6});
  const Linear_Expression_Interface& view = x;
  const Linear_Expression_Interface& dispatched_y = y;
  Coefficient result(999);
  view.scalar_product_assign(result, dispatched_y, 0, 8);
  if (result != 0 || view.scalar_product_sign(dispatched_y, 0, 8) != 0)
    return false;
  // A single newly shared coefficient changes the exact product to -6.
  y.set(1, Coefficient(-3));
  view.scalar_product_assign(result, dispatched_y, 0, 8);
  if (result != -6 || view.scalar_product_sign(dispatched_y, 0, 8) != -1)
    return false;
  y.set(1, Coefficient(5));
  view.scalar_product_assign(result, dispatched_y, 0, 8);
  return result == 10 && view.scalar_product_sign(dispatched_y, 0, 8) == 1
    && x.OK() && y.OK();
}

bool
expression_internal_disjoint_dot_support() {
  return internal_disjoint_dot_support<Dense_Row, Dense_Row>()
    && internal_disjoint_dot_support<Dense_Row, Sparse_Row>()
    && internal_disjoint_dot_support<Sparse_Row, Dense_Row>()
    && internal_disjoint_dot_support<Sparse_Row, Sparse_Row>();
}

template <typename Row>
bool
internal_exported_row_ownership() {
  auto x = expression_impl_row<Row>({11, 0, -3, 0, 6, 0, 0, 5});
  const Linear_Expression_Interface& view = x;
  Dense_Row dense(2);
  Sparse_Row sparse(11);
  dense[0] = 101;
  sparse[10] = 202;
  view.get_row(dense);
  view.get_row(sparse);
  if (!expression_export_has_row(dense, {11, 0, -3, 0, 6, 0, 0, 5})
      || !expression_export_has_row(sparse, {11, 0, -3, 0, 6, 0, 0, 5}))
    return false;
  dense[2] = 13;
  sparse[4] = -7;
  x.set(7, Coefficient(-2));
  // Both exported rows own their coefficients independently of the source.
  return expression_impl_has_row(x, {11, 0, -3, 0, 6, 0, 0, -2})
    && expression_export_has_row(dense, {11, 0, 13, 0, 6, 0, 0, 5})
    && expression_export_has_row(sparse, {11, 0, -3, 0, -7, 0, 0, 5});
}

bool
expression_internal_exported_row_ownership() {
  return internal_exported_row_ownership<Dense_Row>()
    && internal_exported_row_ownership<Sparse_Row>();
}

template <typename Row>
bool
internal_exported_row_dimensions() {
  auto x = expression_impl_row<Row>({0, 0, 0, 0});
  const Linear_Expression_Interface& view = x;
  Dense_Row dense(9);
  Sparse_Row sparse(9);
  dense[8] = 101;
  sparse[8] = 202;
  view.get_row(dense);
  view.get_row(sparse);
  if (!expression_export_has_row(dense, {0, 0, 0, 0})
      || !expression_export_has_row(sparse, {0, 0, 0, 0}))
    return false;
  x.set_space_dimension(0);
  x.set(0, Coefficient(-5));
  view.get_row(dense);
  view.get_row(sparse);
  if (!expression_export_has_row(dense, {-5})
      || !expression_export_has_row(sparse, {-5}))
    return false;
  x.set_space_dimension(3);
  view.get_row(dense);
  view.get_row(sparse);
  return expression_export_has_row(dense, {-5, 0, 0, 0})
    && expression_export_has_row(sparse, {-5, 0, 0, 0}) && x.OK();
}

bool
expression_internal_exported_row_dimensions() {
  return internal_exported_row_dimensions<Dense_Row>()
    && internal_exported_row_dimensions<Sparse_Row>();
}

using Expression_Iterator = Linear_Expression_Interface::const_iterator_interface;

template <typename Row>
bool
internal_reverse_iterators() {
  const auto x = expression_impl_row<Row>({13, 0, 3, 0, -2, 0, 0, 5, 0});
  const Linear_Expression_Interface& view = x;
  std::unique_ptr<Expression_Iterator> begin(view.begin()), cursor(view.end());
  struct Entry { dimension_type variable; int coefficient; };
  const Entry reverse[] = {{6, 5}, {3, -2}, {1, 3}};
  for (const Entry& k : reverse) {
    --*cursor;
    if (cursor->variable().id() != k.variable || **cursor != k.coefficient
        || cursor->index() != k.variable + 1)
      return false;
  }
  // Stop at begin(): no operation tries to enter the constant coefficient.
  return *cursor == *begin && view.OK();
}

bool
expression_internal_reverse_iterators() {
  return internal_reverse_iterators<Dense_Row>()
    && internal_reverse_iterators<Sparse_Row>();
}

template <typename Row>
bool
internal_iterator_lower_bounds_and_clones() {
  const auto x = expression_impl_row<Row>({13, 0, 3, 0, -2, 0, 0, 5, 0});
  const Linear_Expression_Interface& view = x;
  std::unique_ptr<Expression_Iterator> cursor(view.lower_bound(Variable(2)));
  if (cursor->variable().id() != 3 || **cursor != -2)
    return false;
  std::unique_ptr<Expression_Iterator> clone(cursor->clone());
  --*cursor;
  if (cursor->variable().id() != 1 || **cursor != 3
      || clone->variable().id() != 3 || **clone != -2)
    return false;
  ++*clone;
  if (clone->variable().id() != 6 || **clone != 5)
    return false;
  ++*clone;
  std::unique_ptr<Expression_Iterator> end(view.end());
  if (!(*clone == *end))
    return false;
  --*clone;
  std::unique_ptr<Expression_Iterator> at_last(view.lower_bound(Variable(5)));
  std::unique_ptr<Expression_Iterator> after_last(view.lower_bound(Variable(7)));
  return *clone == *at_last && *after_last == *end && view.OK();
}

bool
expression_internal_iterator_lower_bounds_and_clones() {
  return internal_iterator_lower_bounds_and_clones<Dense_Row>()
    && internal_iterator_lower_bounds_and_clones<Sparse_Row>();
}

bool
expression_public_reverse_iterator_copies() {
  for (Representation rep : {DENSE, SPARSE}) {
    const Linear_Expression x
      = literal_expression({{0, 3, 0, -2, 0, 0, 5}}, 13, 7, rep);
    auto cursor = x.end();
    --cursor;
    auto copy(cursor);
    if (cursor.variable().id() != 6 || *cursor != 5)
      return false;
    --cursor;
    if (cursor.variable().id() != 3 || *cursor != -2
        || copy.variable().id() != 6 || *copy != 5)
      return false;
    copy = cursor;
    --copy;
    if (copy != x.begin() || copy.variable().id() != 1 || *copy != 3
        || cursor.variable().id() != 3 || *cursor != -2)
      return false;
    ++copy;
    if (copy != cursor || !x.OK())
      return false;
  }
  return true;
}

template <typename Row>
bool
empty_except_ranges_ignore_all_coefficients() {
  for (int constant : {0, 11, -11}) {
    for (dimension_type dimension : {dimension_type(0), dimension_type(3)}) {
      Linear_Expression_Impl<Row> expression{Coefficient(constant)};
      expression.set_space_dimension(dimension);
      Variables_Set all_variables;
      for (dimension_type i = 0; i != dimension; ++i) {
        expression.set(i + 1, Coefficient(3));
        all_variables.insert(Variable(i));
      }
      const Linear_Expression_Interface& view = expression;
      const Variables_Set no_variables;
      const std::array<const Variables_Set*, 2> ignored_sets = {{
        &no_variables, &all_variables}};
      for (const Variables_Set* ignored : ignored_sets) {
        // A universal predicate has no counterexample in any empty range,
        // including [0,0) when the separate constant slot is nonzero.
        for (dimension_type at = 0; at <= dimension + 1; ++at) {
          if (!view.all_zeroes_except(*ignored, at, at))
            return false;
        }
        // The adjacent nonempty range does include the constant slot.
        if (view.all_zeroes_except(*ignored, 0, 1) != (constant == 0))
          return false;
      }
      if (!expression.OK())
        return false;
    }
  }
  return true;
}

bool
dense_empty_except_ranges() {
  return empty_except_ranges_ignore_all_coefficients<Dense_Row>();
}

bool
sparse_empty_except_ranges() {
  return empty_except_ranges_ignore_all_coefficients<Sparse_Row>();
}

bool
transparent_adapter_filters_literal_indices(Representation rep) {
  const Linear_Expression expression
    = literal_expression({{0, -2, 0, 7}}, 5, 4, rep);
  const Expression_Adapter_Transparent<Linear_Expression> adapter(expression);
  // These are raw coefficient indices: zero is the constant, and variable
  // A occupies index one. Only indices one and three have zero coefficients.
  const std::array<std::set<dimension_type>, 5> inputs = {{
    {}, {0}, {1, 3}, {0, 2, 4}, {0, 1, 2, 3, 4}}};
  const std::array<std::set<dimension_type>, 5> expected = {{
    {}, {}, {1, 3}, {}, {1, 3}}};
  for (std::size_t i = 0; i != inputs.size(); ++i) {
    auto filtered = inputs[i];
    adapter.has_a_free_dimension_helper(filtered);
    if (filtered != expected[i])
      return false;
    // Reapplying the filter is idempotent and cannot insert absent indices.
    adapter.has_a_free_dimension_helper(filtered);
    if (filtered != expected[i] || expression.inhomogeneous_term() != 5
        || expression.coefficient(Variable(1)) != -2
        || expression.coefficient(Variable(3)) != 7)
      return false;
  }
  return expression.OK();
}

bool
dense_transparent_adapter_free_indices() {
  return transparent_adapter_filters_literal_indices(DENSE);
}

bool
sparse_transparent_adapter_free_indices() {
  return transparent_adapter_filters_literal_indices(SPARSE);
}

bool
transparent_adapter_borrows_without_sharing_copies(Representation rep) {
  Linear_Expression donor
    = literal_expression({{0, -2, 0, 7}}, 5, 4, rep);
  const Linear_Expression copy(donor);
  const Expression_Adapter_Transparent<Linear_Expression> borrowed(donor);
  const Expression_Adapter_Transparent<Linear_Expression> independent(copy);
  donor.set_inhomogeneous_term(0);
  donor.set_coefficient(Variable(0), 9);
  donor.set_coefficient(Variable(1), 0);
  donor.set_coefficient(Variable(3), 0);
  std::set<dimension_type> donor_indices = {0, 1, 2, 3, 4};
  std::set<dimension_type> copy_indices(donor_indices);
  borrowed.has_a_free_dimension_helper(donor_indices);
  independent.has_a_free_dimension_helper(copy_indices);
  const std::set<dimension_type> expected_donor = {0, 2, 3, 4};
  const std::set<dimension_type> expected_copy = {1, 3};
  return donor_indices == expected_donor && copy_indices == expected_copy
    && borrowed.inhomogeneous_term() == 0
    && borrowed.coefficient(Variable(0)) == 9
    && independent.inhomogeneous_term() == 5
    && independent.coefficient(Variable(1)) == -2
    && independent.coefficient(Variable(3)) == 7
    && donor.OK() && copy.OK();
}

bool
dense_transparent_adapter_borrowed_history() {
  return transparent_adapter_borrows_without_sharing_copies(DENSE);
}

bool
sparse_transparent_adapter_borrowed_history() {
  return transparent_adapter_borrows_without_sharing_copies(SPARSE);
}


// Public expression views use bare coefficient slot zero for the constant.
// These oracles operate on literal small integer vectors, independently of
// the adapted expression's query implementation and storage representation.
using Adapter_Literal_Row = std::vector<int>;

Linear_Expression
adapter_literal_expression(const Adapter_Literal_Row& row, Representation rep) {
  Linear_Expression result(Coefficient(row.at(0)), rep);
  result.set_space_dimension(row.size() - 1);
  for (dimension_type i = 1; i != row.size(); ++i)
    result.set_coefficient(Variable(i - 1), Coefficient(row.at(i)));
  return result;
}

int
adapter_literal_gcd(int a, int b) {
  if (a < 0) a = -a;
  if (b < 0) b = -b;
  while (b != 0) {
    const int remainder = a % b;
    a = b;
    b = remainder;
  }
  return a;
}

template <typename Adapter>
bool
adapter_matches_literal_queries(const Adapter& view,
                                 const Adapter_Literal_Row& row,
                                 Representation rep) {
  const dimension_type size = row.size();
  if (view.space_dimension() + 1 != size || view.representation() != rep
      || view.inhomogeneous_term() != row.at(0))
    return false;
  bool zero = true, homogeneous_zero = true;
  dimension_type last = 0;
  for (dimension_type i = 0; i != size; ++i) {
    if (view.get(i) != row.at(i)) return false;
    if (row.at(i) != 0) {
      zero = false;
      last = i;
      if (i != 0) homogeneous_zero = false;
    }
    if (i != 0 && (view.get(Variable(i - 1)) != row.at(i)
                  || view.coefficient(Variable(i - 1)) != row.at(i)))
      return false;
  }
  if (view.is_zero() != zero
      || view.all_homogeneous_terms_are_zero() != homogeneous_zero
      || view.last_nonzero() != last)
    return false;
  for (dimension_type first = 0; first <= size; ++first) {
    for (dimension_type end = first; end <= size; ++end) {
      dimension_type zeroes = 0, first_nonzero = end, last_nonzero = end;
      int gcd = 0;
      for (dimension_type i = first; i != end; ++i) {
        if (row.at(i) == 0) ++zeroes;
        else {
          if (first_nonzero == end) first_nonzero = i;
          last_nonzero = i;
          gcd = adapter_literal_gcd(gcd, row.at(i));
        }
      }
      if (view.all_zeroes(first, end) != (zeroes == end - first)
          || view.num_zeroes(first, end) != zeroes
          || view.gcd(first, end) != gcd
          || view.first_nonzero(first, end) != first_nonzero
          || view.last_nonzero(first, end) != last_nonzero)
        return false;
      // Alternate variable masks include/exclude real nonzero support.
      for (unsigned parity : {0U, 1U}) {
        Variables_Set ignored;
        bool all_unignored_zero = true;
        for (dimension_type i = 1; i != size; ++i)
          if ((i - 1) % 2 == parity) ignored.insert(Variable(i - 1));
        for (dimension_type i = first; i != end; ++i)
          if ((i == 0 || (i - 1) % 2 != parity) && row.at(i) != 0)
            all_unignored_zero = false;
        if (view.all_zeroes_except(ignored, first, end) != all_unignored_zero)
          return false;
      }
    }
  }
  Variables_Set zeros, nonzeros;
  for (dimension_type i = 1; i != size; ++i)
    (row.at(i) == 0 ? zeros : nonzeros).insert(Variable(i - 1));
  return view.all_zeroes(zeros)
    && view.all_zeroes(nonzeros) == homogeneous_zero;
}

template <typename Adapter>
bool
adapter_exports_literal_copies(const Adapter& view,
                               const Adapter_Literal_Row& row) {
  Dense_Row dense(9);
  Sparse_Row sparse(9);
  dense[8] = 97;
  sparse[8] = -97;
  view.get_row(dense);
  view.get_row(sparse);
  if (!dense.OK() || !sparse.OK() || dense.size() != row.size()
      || sparse.size() != row.size()) return false;
  for (dimension_type i = 0; i != row.size(); ++i)
    if (dense.get(i) != row.at(i) || sparse.get(i) != row.at(i)) return false;
  dense[0] += 11;
  sparse[0] -= 11;
  return view.inhomogeneous_term() == row.at(0);
}

template <typename Adapter>
bool
adapter_matches_literal_comparisons(const Adapter& view,
                                    const Adapter_Literal_Row& row,
                                    Representation other_rep) {
  const Linear_Expression same = adapter_literal_expression(row, other_rep);
  Linear_Expression different(same);
  different.set_coefficient(Variable(0), same.coefficient(Variable(0)) + 1);
  if (!view.is_equal_to(same) || view.is_equal_to(different)) return false;
  Adapter_Literal_Row scaled(row);
  for (int& value : scaled) value *= -2;
  const Linear_Expression twice = adapter_literal_expression(scaled, other_rep);
  const dimension_type size = row.size();
  for (dimension_type first = 0; first <= size; ++first) {
    for (dimension_type end = first; end <= size; ++end) {
      const bool different_slot_is_present = first <= 1 && 1 < end;
      if (!view.is_equal_to(same, first, end)
          || view.is_equal_to(different, first, end)
               == different_slot_is_present
          || !view.is_equal_to(twice, Coefficient(-2), Coefficient(1), first, end)
          || !view.is_equal_to(different, Coefficient(0), Coefficient(0), first, end))
        return false;
    }
  }
  Linear_Expression larger(same);
  larger.set_space_dimension(size);
  return !view.is_equal_to(larger);
}

bool
transparent_adapter_literal_ranges(Representation rep) {
  for (const Adapter_Literal_Row& row : {
         Adapter_Literal_Row{0}, {13}, {0, 0, 0, 0},
         {18, 0, -12, 0, 30, 0}, {0, -6, 0, 15, 0, -21}}) {
    const Linear_Expression raw = adapter_literal_expression(row, rep);
    const Expression_Adapter_Transparent<Linear_Expression> view(raw);
    if (!adapter_matches_literal_queries(view, row, rep) || !raw.OK())
      return false;
  }
  return true;
}

bool
transparent_adapter_literal_comparisons(Representation rep) {
  const Adapter_Literal_Row row = {18, 0, -12, 0, 30, 0};
  const Linear_Expression raw = adapter_literal_expression(row, rep);
  const Expression_Adapter_Transparent<Linear_Expression> view(raw);
  for (Representation other : {DENSE, SPARSE}) {
    if (!adapter_matches_literal_comparisons(view, row, other)) return false;
    Linear_Expression overlap = adapter_literal_expression({0, 7, 0, 5, 0, 3}, other);
    for (dimension_type first = 0; first <= 5; ++first)
      for (dimension_type end = first; end <= 5; ++end)
        if (view.have_a_common_variable(overlap, Variable(first), Variable(end)))
          return false;
    overlap.set_coefficient(Variable(1), 4);
    for (dimension_type first = 0; first <= 5; ++first)
      for (dimension_type end = first; end <= 5; ++end)
        if (view.have_a_common_variable(overlap, Variable(first), Variable(end))
            != (first <= 1 && 1 < end)) return false;
  }
  return raw.OK();
}

bool
transparent_adapter_live_rows(Representation rep) {
  Linear_Expression raw = adapter_literal_expression({18, 0, -12, 0, 30, 0}, rep);
  const Expression_Adapter_Transparent<Linear_Expression> view(raw);
  const Linear_Expression owned(view);
  if (!adapter_exports_literal_copies(view, {18, 0, -12, 0, 30, 0})) return false;
  raw.set_inhomogeneous_term(-7);
  raw.set_coefficient(Variable(1), 0);
  raw.set_coefficient(Variable(4), 9);
  if (!adapter_matches_literal_queries(view, {-7, 0, 0, 0, 30, 9}, rep)
      || !adapter_exports_literal_copies(view, {-7, 0, 0, 0, 30, 9})) return false;
  raw.set_space_dimension(0);
  if (!adapter_matches_literal_queries(view, {-7}, rep)
      || !adapter_exports_literal_copies(view, {-7})) return false;
  raw.set_space_dimension(3);
  return adapter_matches_literal_queries(view, {-7, 0, 0, 0}, rep)
    && adapter_exports_literal_copies(view, {-7, 0, 0, 0})
    && owned.is_equal_to(adapter_literal_expression({18, 0, -12, 0, 30, 0}, rep))
    && raw.OK() && owned.OK();
}

bool
hidden_inhomogeneous_literal_ranges(Representation rep) {
  for (const Adapter_Literal_Row& row : {
         Adapter_Literal_Row{0}, {13}, {18, 0, 0, 0},
         {18, 0, -12, 0, 30, 0}, {-7, -6, 0, 15, 0, -21}}) {
    const Linear_Expression raw = adapter_literal_expression(row, rep);
    const Expression_Hide_Inhomo<Linear_Expression> view(raw);
    Adapter_Literal_Row expected(row);
    expected.at(0) = 0;
    if (!adapter_matches_literal_queries(view, expected, rep) || !raw.OK())
      return false;
  }
  const Linear_Expression raw = adapter_literal_expression({18, 0, -12, 0, 30, 0}, rep);
  const Expression_Hide_Inhomo<Linear_Expression> view(raw);
  for (Representation other : {DENSE, SPARSE})
    if (!adapter_matches_literal_comparisons(view, {0, 0, -12, 0, 30, 0}, other)
        || view.is_equal_to(raw)) return false;
  return raw.OK();
}

bool
hidden_inhomogeneous_filters_and_rows(Representation rep) {
  Linear_Expression raw = adapter_literal_expression({18, 0, -12, 0, 30, 0}, rep);
  const Expression_Hide_Inhomo<Linear_Expression> view(raw);
  const std::array<std::set<dimension_type>, 4> inputs = {{
    {}, {0, 2, 4}, {1, 2, 3, 4, 5}, {0, 1, 2, 3, 4, 5}}};
  const std::array<std::set<dimension_type>, 4> expected = {{
    {}, {0}, {1, 3, 5}, {0, 1, 3, 5}}};
  for (std::size_t i = 0; i != inputs.size(); ++i) {
    auto selected = inputs.at(i);
    view.has_a_free_dimension_helper(selected);
    if (selected != expected.at(i)) return false;
  }
  const Linear_Expression owned(view);
  if (!adapter_exports_literal_copies(view, {0, 0, -12, 0, 30, 0})) return false;
  raw.set_inhomogeneous_term(-99);
  raw.set_coefficient(Variable(1), 0);
  raw.set_coefficient(Variable(4), 27);
  return adapter_matches_literal_queries(view, {0, 0, 0, 0, 30, 27}, rep)
    && adapter_exports_literal_copies(view, {0, 0, 0, 0, 30, 27})
    && owned.is_equal_to(adapter_literal_expression({0, 0, -12, 0, 30, 0}, rep))
    && raw.inhomogeneous_term() == -99 && raw.OK() && owned.OK();
}

bool
hidden_last_literal_rows(Representation rep) {
  for (bool hide : {false, true}) {
    for (const Adapter_Literal_Row& row : {
           Adapter_Literal_Row{0, -17, 17}, {13, 0},
           {18, 0, -12, 0, 30, 17}, {0, 0, -12, 0, 0, -17}}) {
      const Linear_Expression raw = adapter_literal_expression(row, rep);
      const Expression_Hide_Last<Linear_Expression> view(raw, hide);
      Adapter_Literal_Row expected(row);
      if (hide) expected.pop_back();
      if (!adapter_matches_literal_queries(view, expected, rep)
          || !adapter_exports_literal_copies(view, expected) || !raw.OK()) return false;
      if (expected.size() > 1)
        for (Representation other : {DENSE, SPARSE})
          if (!adapter_matches_literal_comparisons(view, expected, other)) return false;
    }
  }
  return true;
}

bool
hidden_last_borrowed_dimensions(Representation rep) {
  Linear_Expression raw = adapter_literal_expression({18, 0, -12, 0, 30, 17}, rep);
  const Expression_Hide_Last<Linear_Expression> view(raw, true);
  raw.set_coefficient(Variable(4), -99);
  if (!adapter_matches_literal_queries(view, {18, 0, -12, 0, 30}, rep)) return false;
  raw.set_space_dimension(7);
  // The formerly hidden slot becomes a visible variable after dimension growth.
  if (!adapter_matches_literal_queries(view, {18, 0, -12, 0, 30, -99, 0}, rep)
      || !adapter_exports_literal_copies(view, {18, 0, -12, 0, 30, -99, 0})) return false;
  raw.set_space_dimension(1);
  if (!adapter_matches_literal_queries(view, {18}, rep)) return false;
  raw.set_inhomogeneous_term(0);
  // The separate held control reviews the zero-row no-argument last index.
  // These zero-range queries have their own documented end sentinel.
  return view.is_zero() && view.all_homogeneous_terms_are_zero()
    && view.all_zeroes(0, 1) && view.num_zeroes(0, 1) == 1
    && view.gcd(0, 1) == 0 && view.first_nonzero(0, 1) == 1
    && view.last_nonzero(0, 1) == 1
    && adapter_exports_literal_copies(view, {0}) && raw.OK();
}

bool
composed_generator_views_literal_payloads(Representation rep) {
  const Variable A(0), B(1), C(2);
  Linear_Expression numerator(6*A - 9*C);
  numerator.set_representation(rep);
  const Generator p = point(numerator, 5, rep);
  const Grid_Generator gp = grid_point(numerator, 5, rep);
  const Grid_Generator step = parameter(numerator, 5, rep);
  const Adapter_Literal_Row expected = {0, 6, 0, -9};
  for (Representation other : {DENSE, SPARSE}) {
    if (!adapter_matches_literal_queries(p.expression(), expected, rep)
        || !adapter_matches_literal_queries(gp.expression(), expected, rep)
        || !adapter_matches_literal_queries(step.expression(), expected, rep)
        || !adapter_matches_literal_comparisons(p.expression(), expected, other)
        || !adapter_matches_literal_comparisons(gp.expression(), expected, other)
        || !adapter_matches_literal_comparisons(step.expression(), expected, other)) return false;
  }
  return adapter_exports_literal_copies(p.expression(), expected)
    && adapter_exports_literal_copies(gp.expression(), expected)
    && adapter_exports_literal_copies(step.expression(), expected)
    && p.divisor() == 5 && gp.divisor() == 5 && step.divisor() == 5
    && p.coefficient(B) == 0 && p.OK() && gp.OK() && step.OK();
}

#define ADAPTER_LITERAL_GROUPS(prefix, rep) \
bool prefix##_transparent_adapter_literal_ranges() { return transparent_adapter_literal_ranges(rep); } \
bool prefix##_transparent_adapter_literal_comparisons() { return transparent_adapter_literal_comparisons(rep); } \
bool prefix##_transparent_adapter_live_rows() { return transparent_adapter_live_rows(rep); } \
bool prefix##_hidden_inhomogeneous_literal_ranges() { return hidden_inhomogeneous_literal_ranges(rep); } \
bool prefix##_hidden_inhomogeneous_filters_and_rows() { return hidden_inhomogeneous_filters_and_rows(rep); } \
bool prefix##_hidden_last_literal_rows() { return hidden_last_literal_rows(rep); } \
bool prefix##_hidden_last_borrowed_dimensions() { return hidden_last_borrowed_dimensions(rep); } \
bool prefix##_composed_generator_views_literal_payloads() { return composed_generator_views_literal_payloads(rep); }

ADAPTER_LITERAL_GROUPS(dense, DENSE)
ADAPTER_LITERAL_GROUPS(sparse, SPARSE)
#undef ADAPTER_LITERAL_GROUPS

bool
inherited_representation_sized_copies(Representation rep) {
  const Expression_Coefficients input = {{2, 0, -3, 0, 0, 5, 0}};
  const Linear_Expression source = literal_expression(input, -9, 6, rep);
  // Restriction keeps the constant and the selected prefix; extension appends
  // zero coefficients. Neither operation changes the source or its storage.
  const Linear_Expression prefix(source, dimension_type(3));
  const Linear_Expression constant(source, dimension_type(0));
  const Linear_Expression extended(source, dimension_type(7));
  return has_literal_coefficients(prefix, {{2, 0, -3, 0, 0, 0, 0}}, -9, 3, rep)
    && has_literal_coefficients(constant, {}, -9, 0, rep)
    && has_literal_coefficients(extended, input, -9, 7, rep)
    && has_literal_coefficients(source, input, -9, 6, rep);
}

bool
adapter_copies_extend_with_zeroes(Representation rep) {
  const Expression_Coefficients input = {{2, 0, -3, 0, 0, 5, 0}};
  const Linear_Expression source = literal_expression(input, -9, 6, rep);
  const Expression_Adapter_Transparent<Linear_Expression> full(source);
  const Expression_Hide_Last<Linear_Expression> prefix(source, true);
  const Linear_Expression grown_full(full, dimension_type(7));
  const Linear_Expression grown_prefix(prefix, dimension_type(7));
  // Hiding the final variable removes its coefficient before zero extension:
  // the old nonzero final slot must not reappear in the expanded copy.
  return has_literal_coefficients(grown_full, input, -9, 7, rep)
    && has_literal_coefficients(grown_prefix, {{2, 0, -3, 0, 0, 0, 0}}, -9, 7, rep)
    && has_literal_coefficients(source, input, -9, 6, rep);
}

bool
oversized_variable_binary_operation(bool subtract) {
  const Variable small(0);
  const Variable large(Linear_Expression::max_space_dimension());
  // Variable can name this coordinate, but a Linear_Expression cannot hold
  // it. Both operand orders must reject it before trying a huge allocation.
  for (bool reverse : {false, true}) {
    try {
      const Variable left = reverse ? large : small;
      const Variable right = reverse ? small : large;
      const Linear_Expression result = subtract ? left - right : left + right;
      (void) result;
      return false;
    }
    catch (const std::length_error&) {
    }
  }
  return small.id() == 0
    && large.space_dimension() == Linear_Expression::max_space_dimension() + 1;
}

bool
oversized_variable_accumulation_preserves_destination(Representation rep,
                                                     bool subtract) {
  const Expression_Coefficients input = {{2, 0, -3, 0, 0, 5, 0}};
  Linear_Expression destination = literal_expression(input, -9, 6, rep);
  const Variable large(Variable::max_space_dimension() - 1);
  for (int factor : {0, -3, 2}) {
    try {
      if (subtract)
        sub_mul_assign(destination, Coefficient(factor), large);
      else
        add_mul_assign(destination, Coefficient(factor), large);
      return false;
    }
    catch (const std::length_error&) {
    }
    // A zero multiplier still has the same dimension requirement. Failure
    // preserves every coefficient, the dimension and the representation.
    if (!has_literal_coefficients(destination, input, -9, 6, rep))
      return false;
  }
  return true;
}

template <typename Left_Row, typename Right_Row>
bool
scaled_equality_unmatched_suffixes() {
  const auto x = expression_impl_row<Left_Row>({6, 0, 3, 0, 0, 9});
  const auto y = expression_impl_row<Right_Row>({-4, 0, -2, 0, 0, 0});
  const Linear_Expression_Interface& left = x;
  const Linear_Expression_Interface& right = y;
  // 2*x == -3*y on the first five slots, but 18 != 0 at the final
  // slot. Check both orientations, including empty and suffix-only ranges.
  for (dimension_type first = 0; first <= 6; ++first) {
    for (dimension_type end = first; end <= 6; ++end) {
      const bool equal = !(first <= 5 && 5 < end);
      if (left.is_equal_to(right, Coefficient(2), Coefficient(-3), first, end)
            != equal
          || right.is_equal_to(left, Coefficient(-3), Coefficient(2), first, end)
               != equal)
        return false;
    }
  }
  return expression_impl_has_row(x, {6, 0, 3, 0, 0, 9})
    && expression_impl_has_row(y, {-4, 0, -2, 0, 0, 0});
}

bool
literal_pretty_print_with_zero_gaps(Representation rep) {
  struct Case {
    Expression_Coefficients coefficients;
    int constant;
    const char* text;
  };
  const Case cases[] = {
    {{{2, 0, -3, 0, 0, 5, 0}}, -9, "2*A - 3*C + 5*F - 9"},
    {{{-1, 0, 1, 0, 0, 0, 0}}, 7, "-A + C + 7"},
    {{{0, 0, 0, 0, 0, 0, 0}}, 0, "0"},
    {{{0, 0, 0, 0, 0, 0, 0}}, -11, "-11"}
  };
  for (const Case& c : cases) {
    const Linear_Expression expression
      = literal_expression(c.coefficients, c.constant, 7, rep);
    std::ostringstream out;
    out << expression;
    if (out.str() != c.text
        || !has_literal_coefficients(expression, c.coefficients,
                                     c.constant, 7, rep))
      return false;
  }
  return true;
}

#define EXPRESSION_BOUNDARY_GROUPS(prefix, rep) \
bool prefix##_inherited_representation_sized_copies() { return inherited_representation_sized_copies(rep); } \
bool prefix##_adapter_copies_extend_with_zeroes() { return adapter_copies_extend_with_zeroes(rep); } \
bool prefix##_oversized_variable_addition_preserves_destination() { return oversized_variable_accumulation_preserves_destination(rep, false); } \
bool prefix##_oversized_variable_subtraction_preserves_destination() { return oversized_variable_accumulation_preserves_destination(rep, true); } \
bool prefix##_literal_pretty_print_with_zero_gaps() { return literal_pretty_print_with_zero_gaps(rep); }

EXPRESSION_BOUNDARY_GROUPS(dense, DENSE)
EXPRESSION_BOUNDARY_GROUPS(sparse, SPARSE)
#undef EXPRESSION_BOUNDARY_GROUPS

bool oversized_variable_sum_rejects_both_orders() { return oversized_variable_binary_operation(false); }
bool oversized_variable_difference_rejects_both_orders() { return oversized_variable_binary_operation(true); }
bool dense_dense_scaled_equality_unmatched_suffixes() { return scaled_equality_unmatched_suffixes<Dense_Row, Dense_Row>(); }
bool dense_sparse_scaled_equality_unmatched_suffixes() { return scaled_equality_unmatched_suffixes<Dense_Row, Sparse_Row>(); }
bool sparse_dense_scaled_equality_unmatched_suffixes() { return scaled_equality_unmatched_suffixes<Sparse_Row, Dense_Row>(); }
bool sparse_sparse_scaled_equality_unmatched_suffixes() { return scaled_equality_unmatched_suffixes<Sparse_Row, Sparse_Row>(); }

} // namespace

BEGIN_MAIN
  DO_TEST(subtract_higher_dimensional_expression);
  DO_TEST(variable_and_expression_addition_overloads_agree);
  DO_TEST(variable_and_expression_subtraction_overloads_agree);
  DO_TEST(linear_combination_coefficients);
  DO_TEST(linear_expression_ordering);
  DO_TEST(linear_combination_destination_tails);
  DO_TEST(linear_expression_self_assignments);
  DO_TEST(owned_scalar_arithmetic);
  DO_TEST(distinct_source_scalar_combination);
  DO_TEST(mixed_expression_accumulation_and_cancellation);
  DO_TEST(mixed_expression_variable_elimination);
  DO_TEST(expression_trivial_cycles_and_swaps);
  DO_TEST(expression_long_cycles_through_zeroes);
  DO_TEST(expression_dimension_compaction_and_shift);
  DO_TEST(expression_sized_copy_and_representation_history);
  DO_TEST(expression_nonzero_iterator_boundaries);
  DO_TEST(expression_gcd_sign_and_zero_history);
  DO_TEST(expression_cross_representation_swap_history);
  DO_TEST(expression_variable_accumulation_and_growth);
  DO_TEST(reduced_constraint_generator_assignments);
  DO_TEST(reduced_generator_constraint_signs);
  DO_TEST(grid_reduced_visible_coordinates);
  DO_TEST(grid_reduced_divisor_and_inhomogeneous_terms);
  DO_TEST(grid_reduced_zero_dimensional_constant);
  DO_TEST(homogeneous_grid_congruence_products);
  DO_TEST(homogeneous_grid_constraint_products_and_signs);
  DO_TEST(topology_adjusted_scalar_product_signs);
  DO_TEST(full_expression_scalar_products_and_ranges);
  DO_TEST(full_constraint_grid_products);
  DO_TEST(homogeneous_expression_generator_products);
  DO_TEST(expression_internal_zero_ranges);
  DO_TEST(expression_internal_constant_ranges);
  DO_TEST(expression_internal_except_support_masks);
  DO_TEST(expression_internal_except_constant_boundary);
  DO_TEST(expression_internal_range_gcd);
  DO_TEST(expression_internal_range_scaling_history);
  DO_TEST(expression_internal_dot_product_ranges);
  DO_TEST(expression_internal_disjoint_dot_support);
  DO_TEST(expression_internal_exported_row_ownership);
  DO_TEST(expression_internal_exported_row_dimensions);
  DO_TEST(expression_internal_reverse_iterators);
  DO_TEST(expression_internal_iterator_lower_bounds_and_clones);
  DO_TEST(expression_public_reverse_iterator_copies);
  DO_TEST(dense_empty_except_ranges);
  DO_TEST(sparse_empty_except_ranges);
  DO_TEST(dense_transparent_adapter_free_indices);
  DO_TEST(sparse_transparent_adapter_free_indices);
  DO_TEST(dense_transparent_adapter_borrowed_history);
  DO_TEST(sparse_transparent_adapter_borrowed_history);
  DO_TEST(dense_transparent_adapter_literal_ranges);
  DO_TEST(dense_transparent_adapter_literal_comparisons);
  DO_TEST(dense_transparent_adapter_live_rows);
  DO_TEST(dense_hidden_inhomogeneous_literal_ranges);
  DO_TEST(dense_hidden_inhomogeneous_filters_and_rows);
  DO_TEST(dense_hidden_last_literal_rows);
  DO_TEST(dense_hidden_last_borrowed_dimensions);
  DO_TEST(dense_composed_generator_views_literal_payloads);
  DO_TEST(sparse_transparent_adapter_literal_ranges);
  DO_TEST(sparse_transparent_adapter_literal_comparisons);
  DO_TEST(sparse_transparent_adapter_live_rows);
  DO_TEST(sparse_hidden_inhomogeneous_literal_ranges);
  DO_TEST(sparse_hidden_inhomogeneous_filters_and_rows);
  DO_TEST(sparse_hidden_last_literal_rows);
  DO_TEST(sparse_hidden_last_borrowed_dimensions);
  DO_TEST(sparse_composed_generator_views_literal_payloads);
  DO_TEST(dense_inherited_representation_sized_copies);
  DO_TEST(sparse_inherited_representation_sized_copies);
  DO_TEST(dense_adapter_copies_extend_with_zeroes);
  DO_TEST(sparse_adapter_copies_extend_with_zeroes);
  DO_TEST(oversized_variable_sum_rejects_both_orders);
  DO_TEST(oversized_variable_difference_rejects_both_orders);
  DO_TEST(dense_oversized_variable_addition_preserves_destination);
  DO_TEST(sparse_oversized_variable_addition_preserves_destination);
  DO_TEST(dense_oversized_variable_subtraction_preserves_destination);
  DO_TEST(sparse_oversized_variable_subtraction_preserves_destination);
  DO_TEST(dense_dense_scaled_equality_unmatched_suffixes);
  DO_TEST(dense_sparse_scaled_equality_unmatched_suffixes);
  DO_TEST(sparse_dense_scaled_equality_unmatched_suffixes);
  DO_TEST(sparse_sparse_scaled_equality_unmatched_suffixes);
  DO_TEST(dense_literal_pretty_print_with_zero_gaps);
  DO_TEST(sparse_literal_pretty_print_with_zero_gaps);
END_MAIN
