/* Bounded PIP shared-denominator pivots: exact literal solution families.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it under
terms of the GNU Affero General Public License as published by the Free
Software Foundation; version 3 only. The PPL is distributed WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
FOR A PARTICULAR PURPOSE. See COPYING or <https://www.gnu.org/licenses/>. */


#include "ppl_test.hh"
#include <ranges>
#include "pip_test_oracle.hh"
#include <sstream>

namespace {

// The equality matrix [[a,a+1],[a+1,a+2]] has determinant -1. Its unique
// solution for right-hand sides 2a+1,2a+3 is (1,1). For the corresponding
// lower bounds, lexicographic minimization gives x=0, y=2. Adding x<=0
// to the equalities is inconsistent. These are integer calculations,
// independent of pivot choice, tableau denominators and generated cuts.
/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool
check_family(Coefficient_traits::const_reference a, bool equality,
               bool impossible = false) {
  const Variable x(0), y(1);
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      const Linear_Expression lhs0(a*x + (a+1)*y);
      const Linear_Expression lhs1((a+1)*x + (a+2)*y);
      const Constraint first = equality ? lhs0 == 2*a+1 : lhs0 >= 2*a+1;
      const Constraint second = equality ? lhs1 == 2*a+3 : lhs1 >= 2*a+3;
      Constraint_System input(storage);
      if (reverse) { input.insert(second); input.insert(first); }
      else { input.insert(first); input.insert(second); }
      if (impossible) input.insert(x <= 0);
      std::ostringstream before;
      input.ascii_dump(before);
      PIP_Problem problem(2, input.begin(), input.end(), Variables_Set());
      problem.set_control_parameter(cutting);
      problem.set_control_parameter(pivot);
      const auto status = problem.solve();
      if (!problem.OK()
          || status != (impossible ? UNFEASIBLE_PIP_PROBLEM
                                    : OPTIMIZED_PIP_PROBLEM)) return false;
      std::ostringstream after;
      input.ascii_dump(after);
      if (before.str() != after.str()) return false;
      if (impossible) return problem.solution() == nullptr;
      std::vector<Coefficient> answer;
      return PIP_Test_Oracle::evaluate(problem.solution(),
               std::vector<Coefficient>(2), Variables_Set(), {x,y}, answer)
        && answer == std::vector<Coefficient>({Coefficient(equality ? 1 : 0),
                                              Coefficient(equality ? 1 : 2)});
    });
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001491 */
bool
unit_determinant_equalities_have_literal_integer_solution() {
  for (int a : {3,9,17,29})
    if (!check_family(Coefficient(a), true)) return false;
  return true;
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001491 */
bool
coupled_lower_bounds_have_literal_lexicographic_minimum() {
  for (int a : {3,9,17,29})
    if (!check_family(Coefficient(a), false)) return false;
  return true;
}

/*! @verifies PPL-SPEC-001489 Checks cancellation beyond a machine carrier. */
bool
wide_pivot_products_cancel_before_tableau_admission() {
  unsigned bits = 128;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  bits = PPL_COEFFICIENT_BITS;
#endif
  Coefficient a(1);
  for (unsigned i = 0; i < bits-4; ++i) a *= 2;
  return check_family(a, true) && check_family(a, false);
}

/*! @verifies PPL-SPEC-001489 */
bool
contradictory_bound_rejects_unique_positive_solution() {
  return check_family(Coefficient(3), true, true)
    && check_family(Coefficient(17), true, true);
}


/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001491 Checks exact comparison-only scores.
    Here (d-1)*(34*d-1)=202 exceeds signed int8 storage. */
bool
deep_cut_scores_preserve_literal_ceiling_solutions() {
  constexpr dimension_type count = 34;
  const Coefficient d(3);
  const Variable p(count);
  Variables_Set parameters;
  parameters.insert(p);
  std::vector<Variable> unknowns;
  for (dimension_type i = 0; i < count; ++i) unknowns.push_back(Variable(i));
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      Linear_Expression sum(storage);
      for (const Variable x : unknowns) sum += d*x;
      Constraint_System input(storage);
      if (reverse) { input.insert(p >= 0); input.insert(sum >= p); }
      else { input.insert(sum >= p); input.insert(p >= 0); }
      PIP_Problem problem(count+1, input.begin(), input.end(), parameters);
      problem.set_control_parameter(cutting);
      problem.set_control_parameter(pivot);
      if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK()) return false;
      for (int value : {0,1,2,3,4,5,6,7}) {
        std::vector<Coefficient> original(count+1, Coefficient(0));
        original[count] = value;
        std::vector<Coefficient> answer;
        std::vector<Coefficient> expected(count, Coefficient(0));
        expected.back() = (value+2)/3;
        if (!PIP_Test_Oracle::evaluate(problem.solution(), original,
               parameters, unknowns, answer) || answer != expected)
          return false;
      }
      return true;
    });
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001491 Exercises bound reuse through nonunit pivots,
    common-factor cancellation, cuts and subsequent unit pivots. */
bool
reused_pivot_bounds_preserve_independent_ceiling_solutions() {
  for (const dimension_type count : {2, 16, 32}) {
    const Variable p(count);
    Variables_Set parameters;
    parameters.insert(p);
    std::vector<Variable> unknowns;
    for (dimension_type i = 0; i < count; ++i)
      unknowns.push_back(Variable(i));
    for (const bool upper_bounds : {false, true}) {
      if (!PIP_Test_Oracle::for_all_modes(
        [&](auto storage, bool reverse, auto cutting, auto pivot) {
          std::vector<Constraint> rows;
          rows.push_back(p >= 0);
          for (const Variable x : unknowns) {
            rows.push_back(2*x >= p);
            if (upper_bounds) rows.push_back(3*x <= 2*p+3);
          }
          Constraint_System input(storage);
          if (reverse) {
            for (const auto& row : std::views::reverse(rows))
              input.insert(row);
          }
          else {
            for (const Constraint& row : rows) input.insert(row);
          }
          PIP_Problem problem(count+1, input.begin(), input.end(), parameters);
          problem.set_control_parameter(cutting);
          problem.set_control_parameter(pivot);
          if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK())
            return false;
          // Each independent lower bound has minimum ceil(p/2); the upper
          // bound is compatible for every nonnegative integer parameter.
          for (const int value : {0, 1, 2, 3, 4, 5, 6, 7}) {
            std::vector<Coefficient> original(count+1, Coefficient(0));
            original[count] = value;
            std::vector<Coefficient> answer;
            const std::vector<Coefficient> expected(count,
                                                    Coefficient((value+1)/2));
            if (!PIP_Test_Oracle::evaluate(problem.solution(), original,
                   parameters, unknowns, answer) || answer != expected)
              return false;
          }
          return true;
        })) return false;
    }
  }
  return true;
}

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
/*! @verifies PPL-SPEC-001491 Checks the exact score carrier's word boundary,
    deep copies and self multiplication against independent GMP integers. */
bool
working_score_products_exceed_one_machine_word() {
  Implementation::Exact_Arithmetic a(Coefficient(1));
  mpz_class power(1);
  for (unsigned i = 0; i < 40; ++i) {
    a.multiply(Coefficient(2));
    power *= 2;
  }
  Implementation::Exact_Arithmetic b(a);
  b.subtract(Implementation::Exact_Arithmetic(Coefficient(1)));
  Implementation::Exact_Arithmetic square(b);
  a.multiply(b);
  square.multiply(square);
  mpz_class product, squared;
  a.export_to(product);
  square.export_to(squared);
  return product == power*(power-1) && squared == (power-1)*(power-1)
    && a.compare(square) > 0;
}
#endif

} // namespace

BEGIN_MAIN
DO_TEST(unit_determinant_equalities_have_literal_integer_solution);
DO_TEST(coupled_lower_bounds_have_literal_lexicographic_minimum);
DO_TEST(wide_pivot_products_cancel_before_tableau_admission);
DO_TEST(contradictory_bound_rejects_unique_positive_solution);
DO_TEST(deep_cut_scores_preserve_literal_ceiling_solutions);
DO_TEST(reused_pivot_bounds_preserve_independent_ceiling_solutions);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
DO_TEST(working_score_products_exceed_one_machine_word);
#endif
END_MAIN
