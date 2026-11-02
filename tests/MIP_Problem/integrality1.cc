/* Test exact MIP integrality and branching contracts.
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
#include <cstdint>
#include <limits>
#include <type_traits>
#include <vector>

bool test_coordinate_is_integral(Coefficient_traits::const_reference,
                                 Coefficient_traits::const_reference);

namespace {

mpz_class
integer(const Coefficient& value) {
  mpz_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

/*! @verifies PPL-SPEC-001651 */
bool
positive_divisors_match_exact_quotients() {
  std::vector<mpz_class> numerators = {0, 1, -1, 2, -2, 3, -3, 7, -7};
  std::vector<mpz_class> divisors = {1, 2, 3, 5, 7};
#ifdef PPL_GMP_INTEGERS
  const mpz_class maximum = (mpz_class(1) << 200) + 17;
  const mpz_class minimum = -maximum;
#else
  using Raw = std::remove_cvref_t<decltype(raw_value(Coefficient(0)))>;
  mpz_class maximum, minimum;
  assign_r(maximum, std::numeric_limits<Raw>::max(), ROUND_NOT_NEEDED);
  assign_r(minimum, std::numeric_limits<Raw>::lowest(), ROUND_NOT_NEEDED);
#endif
  numerators.insert(numerators.end(),
                    {minimum, minimum + 1, maximum - 1, maximum});
  divisors.insert(divisors.end(), {maximum - 1, maximum});
  std::uint64_t state = 0x94285862716ULL;
  for (unsigned i = 0; i != 1000; ++i) {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    mpz_class value;
    assign_r(value, state, ROUND_NOT_NEEDED);
    value %= maximum;
    numerators.push_back((i & 1) ? mpz_class(-value) : value);
  }
  for (const mpz_class& n : numerators) {
    for (const mpz_class& d : divisors) {
      Coefficient numerator, divisor;
      assign_r(numerator, n, ROUND_NOT_NEEDED);
      assign_r(divisor, d, ROUND_NOT_NEEDED);
      const mpz_class quotient = n / d;
      if (test_coordinate_is_integral(numerator, divisor) != (quotient * d == n)
          || integer(numerator) != n || integer(divisor) != d) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001475
    @verifies PPL-SPEC-001476
    @verifies PPL-SPEC-001478
    @verifies PPL-SPEC-001479
    @verifies PPL-SPEC-001651 */
bool
fractional_relaxations_match_integer_enumeration() {
  const Variable x(0), y(1);
  for (unsigned model = 0; model != 4; ++model) {
    for (Optimization_Mode mode : {MINIMIZATION, MAXIMIZATION}) {
      MIP_Problem problem(2);
      problem.add_constraint(x >= -2);
      problem.add_constraint(x <= 2);
      problem.add_constraint(y >= -2);
      problem.add_constraint(y <= 2);
      if (model == 0) {
        problem.add_constraint(2*x <= 3);
        problem.add_constraint(2*y >= -3);
      } else if (model == 1) {
        problem.add_constraint(2*x >= 1);
        problem.add_constraint(2*y >= 1);
      } else if (model == 2) {
        problem.add_constraint(2*x == 1);
      } else {
        problem.add_constraint(2*x + 2*y >= 1);
      }
      problem.add_to_integer_space_dimensions(Variables_Set(x, y));
      problem.set_objective_function(2*x + y);
      problem.set_optimization_mode(mode);
      bool feasible = false;
      int optimum = 0;
      for (int a = -2; a <= 2; ++a) {
        for (int b = -2; b <= 2; ++b) {
          const bool admitted = model == 0 ? 2*a <= 3 && 2*b >= -3
                                : model == 1 ? 2*a >= 1 && 2*b >= 1
                                : model == 2 ? 2*a == 1 : 2*a + 2*b >= 1;
          const int cost = 2*a + b;
          if (admitted && (!feasible || (mode == MAXIMIZATION
                                         ? cost > optimum : cost < optimum))) {
            optimum = cost;
          }
          feasible = feasible || admitted;
        }
      }
      MIP_Problem feasibility(problem);
      if (feasibility.is_satisfiable() != feasible || !feasibility.OK()
          || (problem.solve() != UNFEASIBLE_MIP_PROBLEM) != feasible
          || !problem.OK()) {
        return false;
      }
      if (feasible) {
        Coefficient numerator, divisor;
        problem.optimal_value(numerator, divisor);
        if (integer(numerator) != optimum * integer(divisor)) {
          return false;
        }
        const Generator& point = problem.optimizing_point();
        const mpz_class d = integer(point.divisor());
        for (Variable v : {x, y}) {
          if (integer(point.coefficient(v)) % d != 0) {
            return false;
          }
        }
      }
    }
  }
  // An integral x with a nonintegral continuous y retains divisor two,
  // so successful full candidate scans must not rely on divisor == 1.
  for (Optimization_Mode mode : {MINIMIZATION, MAXIMIZATION}) {
    MIP_Problem mixed(2);
    mixed.add_constraint(x >= -2);
    mixed.add_constraint(x <= 2);
    mixed.add_constraint(2*y == 1);
    mixed.add_to_integer_space_dimensions(Variables_Set(x));
    mixed.set_objective_function(2*x + y);
    mixed.set_optimization_mode(mode);
    if (!mixed.is_satisfiable() || !mixed.OK()
        || mixed.solve() != OPTIMIZED_MIP_PROBLEM || !mixed.OK()) {
      return false;
    }
    Coefficient numerator, divisor;
    mixed.optimal_value(numerator, divisor);
    const mpq_class expected = mode == MAXIMIZATION ? mpq_class(9, 2)
                                                    : mpq_class(-7, 2);
    if (mpq_class(integer(numerator)) / mpq_class(integer(divisor)) != expected) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(positive_divisors_match_exact_quotients);
  DO_TEST(fractional_relaxations_match_integer_enumeration);
END_MAIN
