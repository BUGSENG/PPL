/* Typed divisibility and independent integer PIP cut oracles.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>. */

#include "ppl_test.hh"
#include "PIP_Divisibility.hh"
#include "pip_test_oracle.hh"

#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001489
*/
bool
expect(const Coefficient& numerator, const Coefficient& divisor,
       bool expected) {
  const Coefficient saved_numerator = numerator;
  const Coefficient saved_divisor = divisor;
  const bool result
    = PIP_Implementation::coefficient_is_divisible(numerator, divisor);
  if (result != expected || numerator != saved_numerator
      || divisor != saved_divisor) {
    nout << "divisibility mismatch: " << numerator << " / " << divisor
         << ", expected " << expected << '\n';
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001489 */
bool
signed_small_values_and_positive_divisors_match_integer_oracle() {
  // All configured coefficient types can represent these operands. The
  // native int oracle cannot overflow: its divisor is always positive.
  for (int n = -128; n <= 127; ++n) {
    for (int d = 1; d <= 127; ++d) {
      if (!expect(Coefficient(n), Coefficient(d), n % d == 0)) {
        return false;
      }
    }
  }
  return true;
}

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
/*! @verifies PPL-SPEC-001489 */
bool
bounded_extrema_preserve_typed_remainder_semantics() {
  typedef typename std::remove_cv<typename std::remove_reference<
    decltype(raw_value(std::declval<const Coefficient&>()))>::type>::type Raw;
  const Raw low = std::numeric_limits<Raw>::min();
  const Raw high = std::numeric_limits<Raw>::max();
  const Coefficient minimum(low), maximum(high);
  for (int d : {1, 2, 3, 7, 127}) {
    if (!expect(minimum, Coefficient(d), low % d == 0)
        || !expect(maximum, Coefficient(d), high % d == 0)) {
      return false;
    }
  }
  return expect(Coefficient(0), maximum, true)
    && expect(maximum, maximum, true)
    && expect(minimum, maximum, low % high == 0);
}
#endif

#ifdef PPL_GMP_INTEGERS
/*! @verifies PPL-SPEC-001489 */
bool
multilimb_exact_products_and_near_multiples() {
  Coefficient power = 1;
  power <<= 193;
  const Coefficient divisors[] = {Coefficient(1), power,
                                  Coefficient(power+17), Coefficient(6*power)};
  Coefficient quotient = 1;
  quotient <<= 257;
  quotient += 9;
  for (const Coefficient& divisor : divisors) {
    const Coefficient multiple = divisor * quotient;
    if (!expect(Coefficient(0), divisor, true)
        || !expect(multiple, divisor, true)
        || !expect(Coefficient(-multiple), divisor, true)) {
      return false;
    }
    if (divisor > 1
        && (!expect(Coefficient(multiple+1), divisor, false)
            || !expect(Coefficient(-multiple-1), divisor, false)
            || !expect(Coefficient(multiple-1), divisor, false)
            || !expect(Coefficient(-multiple+1), divisor, false)
            || !expect(Coefficient(17), divisor, false)
            || !expect(Coefficient(-17), divisor, false))) {
      return false;
    }
  }
  // A large common factor alone is insufficient for divisibility.
  return expect(Coefficient(10*power), Coefficient(6*power), false)
    && expect(Coefficient(-10*power), Coefficient(6*power), false);
}
#endif

/*!
  @verifies PPL-SPEC-001489
*/
bool
matches(PIP_Problem& problem, const std::vector<Coefficient>& expected,
        bool feasible) {
  const PIP_Problem_Status status = problem.solve();
  if (!problem.OK()
      || status != (feasible ? OPTIMIZED_PIP_PROBLEM
                            : UNFEASIBLE_PIP_PROBLEM)) {
    return false;
  }
  const PIP_Tree tree = problem.solution();
  if (!feasible) {
    return tree == nullptr;
  }
  std::vector<Variable> unknowns;
  for (dimension_type i = 0; i != expected.size(); ++i) {
    unknowns.emplace_back(i);
  }
  std::vector<Coefficient> answer(expected.size());
  return tree != nullptr && tree->OK()
    && PIP_Test_Oracle::evaluate(tree, std::vector<Coefficient>(expected.size()),
                                 Variables_Set(), unknowns, answer)
    && answer == expected;
}

/*! @verifies PPL-SPEC-001489 */
bool
integer_cuts_match_complete_bounded_enumeration() {
  const Variable x(1), y(3);
  for (auto storage : {DENSE, SPARSE}) {
    for (bool reverse : {false, true}) {
      for (int k : {-1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}) {
        bool feasible = false;
        std::vector<Coefficient> expected(5);
        for (int xv = 0; xv <= 2 && !feasible; ++xv) {
          for (int yv = 0; yv <= 2; ++yv) {
            if (2*xv+3*yv >= k && xv-yv > -2 && xv+yv <= 3) {
              expected.at(x.id()) = xv;
              expected.at(y.id()) = yv;
              feasible = true;
              break;
            }
          }
        }
        const std::vector<Constraint> input
          = {2*x+3*y >= k, x-y > -2, x+y <= 3, x <= 2, y <= 2};
        for (auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                              PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                              PIP_Problem::CUTTING_STRATEGY_ALL}) {
          for (auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                             PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
            Constraint_System rows(storage);
            rows.set_space_dimension(5);
            for (std::size_t i = 0; i != input.size(); ++i) {
              rows.insert(input.at(reverse ? input.size()-1-i : i));
            }
            PIP_Problem problem(5, rows.begin(), rows.end(), Variables_Set());
            problem.set_control_parameter(cutting);
            problem.set_control_parameter(pivot);
            if (!matches(problem, expected, feasible)) {
              nout << "cut oracle mismatch: threshold=" << k
                   << ", storage=" << storage << ", reverse=" << reverse
                   << '\n';
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

#ifdef PPL_GMP_INTEGERS
/*! @verifies PPL-SPEC-001489 */
bool
multilimb_fractional_intervals_have_literal_integer_answers() {
  const Variable x(1), y(3);
  Coefficient m = 1;
  m <<= 193;
  m += 17;
  for (auto storage : {DENSE, SPARSE}) {
    for (int upper : {8, 9}) {
      for (auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                            PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                            PIP_Problem::CUTTING_STRATEGY_ALL}) {
        Constraint_System rows(storage);
        rows.insert(m*x+(m+3)*y >= 4*m+7);
        rows.insert(m*x+(m+3)*y <= 4*m+upper);
        rows.insert(x <= 6);
        rows.insert(y <= 6);
        PIP_Problem problem(5, rows.begin(), rows.end(), Variables_Set());
        problem.set_control_parameter(cutting);
        // Since m>18 and x,y are in[0,6], these rows force x+y=4.
        // Therefore 7<=3*y<=upper: upper8 is impossible; upper9 gives y3,x1.
        if (!matches(problem, {0, 1, 0, 3, 0}, upper == 9)) {
          return false;
        }
      }
    }
  }
  return true;
}
#endif

} // namespace

BEGIN_MAIN
DO_TEST(signed_small_values_and_positive_divisors_match_integer_oracle);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
DO_TEST(bounded_extrema_preserve_typed_remainder_semantics);
#endif
#ifdef PPL_GMP_INTEGERS
DO_TEST(multilimb_exact_products_and_near_multiples);
#endif
DO_TEST(integer_cuts_match_complete_bounded_enumeration);
#ifdef PPL_GMP_INTEGERS
DO_TEST(multilimb_fractional_intervals_have_literal_integer_answers);
#endif
END_MAIN
