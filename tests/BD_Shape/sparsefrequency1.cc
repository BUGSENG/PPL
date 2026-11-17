/* Test sparse affine frequency queries on bounded-difference shapes.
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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <cstdint>

namespace {

/*!
  @verifies PPL-SPEC-001071
*/
bool
check_frequency(const TBD_Shape& shape, const Linear_Expression& expression,
                bool constant, const mpq_class& value) {
  Coefficient fn = 17, fd = 19, vn = 23, vd = 29;
  const bool result = shape.frequency(expression, fn, fd, vn, vd);
  if (result != constant) {
    return false;
  }
  if (!result) {
    return fn == 17 && fd == 19 && vn == 23 && vd == 29;
  }
  mpz_class numerator, denominator;
  assign_r(numerator, vn, ROUND_NOT_NEEDED);
  assign_r(denominator, vd, ROUND_NOT_NEEDED);
  mpq_class actual(numerator, denominator);
  return fn == 0 && fd == 1 && denominator > 0 && is_canonical(actual) &&
         actual == value;
}

/*! @verifies PPL-SPEC-001071 */
bool
zero_gaps_and_short_expressions_preserve_frequency() {
  const dimension_type dimension = 129;
  for (Representation representation : {DENSE, SPARSE}) {
    TBD_Shape shape(dimension);
    shape.add_constraint(Variable(0) == 1);
    shape.add_constraint(Variable(64) == -2);
    shape.add_constraint(Variable(128) == 3);
    Linear_Expression expression = Variable(0) + Variable(64) + Variable(128);
    expression.set_representation(representation);
    if (!check_frequency(shape, expression, true, mpq_class(2))) {
      return false;
    }
    expression = Linear_Expression(Coefficient(7), representation);
    if (!check_frequency(shape, expression, true, mpq_class(7))) {
      return false;
    }
    expression.set_space_dimension(dimension);
    if (!check_frequency(shape, expression, true, mpq_class(7))) {
      return false;
    }
    expression = Variable(0) + 2;
    expression.set_representation(representation);
    if (!check_frequency(shape, expression, true, mpq_class(3))) {
      return false;
    }
    // The highest coefficient is nonzero, and the lower ones cancel only
    // after successive substitutions using the fixed differences.
    TBD_Shape correlated(dimension);
    correlated.add_constraint(Variable(128) - Variable(64) == 2);
    correlated.add_constraint(Variable(64) - Variable(0) == 1);
    expression =
      Variable(128) - Variable(64) + Variable(64) - Variable(0) + 3;
    expression.set_representation(representation);
    if (!check_frequency(correlated, expression, true, mpq_class(6))) {
      return false;
    }
    expression = Variable(128) + Variable(64) - 2 * Variable(0);
    expression.set_representation(representation);
    if (!check_frequency(correlated, expression, true, mpq_class(4))) {
      return false;
    }
    expression += Variable(1);
    if (!check_frequency(correlated, expression, false, mpq_class(0))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001071 */
bool
equality_class_cancellations_match_independent_values() {
  std::uint32_t state = 178491;
  auto next = [&] {
    state = 1664525U * state + 1013904223U;
    return state;
  };
  for (Representation representation : {DENSE, SPARSE}) {
    for (dimension_type dimension :
         {dimension_type{2}, dimension_type{4}, dimension_type{8}}) {
      for (unsigned trial = 0; trial != 36; ++trial) {
        TBD_Shape shape(dimension);
        Linear_Expression expression(representation);
        expression.set_space_dimension(dimension);
        expression.set_inhomogeneous_term(3);
        int sums[3] = {0, 0, 0};
        mpq_class value = 3;
        for (dimension_type i = 0; i != dimension; ++i) {
          const unsigned group = i % 3;
          const int offset = int(i / 3);
          int coefficient = int(next() % 5) - 2;
          if (group != 0 && trial % 3 == 0 && i + 3 >= dimension) {
            coefficient = -sums[group];
          }
          expression.set_coefficient(Variable(i), Coefficient(coefficient));
          if (group == 0) {
            shape.add_constraint(Variable(i) == offset + 1);
            value += coefficient * (offset + 1);
          } else {
            if (i > group) {
              shape.add_constraint(Variable(i) - Variable(group) == offset);
            }
            sums[group] += coefficient;
            value += coefficient * offset;
          }
        }
        // Free class parameters contribute independently; their coefficients
        // must both vanish for this affine expression to be constant.
        const bool constant = sums[1] == 0 && sums[2] == 0;
        if (!check_frequency(shape, expression, constant, value)) {
          return false;
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(zero_gaps_and_short_expressions_preserve_frequency);
DO_TEST(equality_class_cancellations_match_independent_values);
END_MAIN
