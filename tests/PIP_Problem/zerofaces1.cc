/* Test PIP solutions on zero parameter boundaries.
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
#include <ranges>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
Coefficient
evaluate(const Linear_Expression& expression,
         const std::vector<Coefficient>& values) {
  Coefficient result = expression.inhomogeneous_term();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    result += *i * values.at(i.variable().id());
  }
  return result;
}

// Interpret integer floors and guards independently of tableau operations.
/*!
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool
answer(const PIP_Tree_Node* node, std::vector<Coefficient> values,
       Coefficient& result) {
  if (node == nullptr) {
    return false;
  }
  for (auto& parameter :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    const Coefficient numerator = evaluate(parameter, values);
    const Coefficient& denominator = parameter.denominator();
    if (denominator <= 0) {
      return false;
    }
    Coefficient quotient = numerator / denominator;
    if (numerator < 0 && numerator % denominator != 0) {
      --quotient;
    }
    values.push_back(quotient);
  }
  bool guard = true;
  for (const Constraint& c : node->constraints()) {
    const Coefficient value =
      evaluate(Linear_Expression(c.expression()), values);
    if (c.is_equality()            ? value != 0
        : c.is_strict_inequality() ? value <= 0
                                   : value < 0) {
      guard = false;
      break;
    }
  }
  if (const auto* decision = node->as_decision()) {
    return answer(decision->child_node(guard), values, result);
  }
  const auto* solution = node->as_solution();
  if (!guard || solution == nullptr) {
    return false;
  }
  result = evaluate(solution->parametric_values(Variable(0)), values);
  return true;
}

/*! @verifies PPL-SPEC-001483
    @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001490
    @verifies PPL-SPEC-001496
    @verifies PPL-SPEC-001503 */
bool
nonnegative_origin_is_a_feasible_parameter_boundary() {
  const Variable x(0), p(1);
  Constraint_System rows;
  rows.insert(x + 3 * p == 0);
  rows.insert(x >= 0);
  rows.insert(p >= 0);
  const C_Polyhedron exact(rows);
  MIP_Problem mip(2, rows.begin(), rows.end());
  PIP_Problem pip(2, rows.begin(), rows.end(), Variables_Set(p));
  if (exact.is_empty() || !mip.is_satisfiable() ||
      !exact.relation_with(x == 0).implies(
        Poly_Con_Relation::is_included()) ||
      !exact.relation_with(p == 0).implies(
        Poly_Con_Relation::is_included()) ||
      pip.solve() != OPTIMIZED_PIP_PROBLEM || !pip.is_satisfiable()) {
    return false;
  }
  Coefficient result = -1;
  return answer(pip.solution(), {0, 0}, result) && result == 0 &&
         !answer(pip.solution(), {0, 1}, result) && pip.OK();
}

/*! @verifies PPL-SPEC-001483
    @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001490
    @verifies PPL-SPEC-001492
    @verifies PPL-SPEC-001496
    @verifies PPL-SPEC-001503 */
bool
zero_faces_respect_context_and_big_parameters() {
  const Variable x(0), p(1), q(2);
  for (unsigned scenario = 0; scenario != 8; ++scenario) {
    Constraint_System rows;
    rows.insert(
      x + 3 * p +
        (scenario == 7 ? Linear_Expression(q) : Linear_Expression(0)) <=
      (scenario == 2 ? -1 : 0));
    if (scenario == 1) {
      rows.insert(p >= 1);
    }
    if (scenario == 3) {
      rows.insert(p == 0);
    }
    if (scenario == 6) {
      rows.insert(x >= 1);
    }
    if (scenario == 7) {
      rows.insert(q <= 4);
    }
    PIP_Problem problem(3, rows.begin(), rows.end(), Variables_Set(p, q));
    if (scenario == 4) {
      problem.set_big_parameter_dimension(p.id());
    }
    if (scenario == 5) {
      problem.set_big_parameter_dimension(q.id());
    }
    const bool feasible =
      scenario != 1 && scenario != 2 && scenario != 4 && scenario != 6;
    if ((problem.solve() == OPTIMIZED_PIP_PROBLEM) != feasible ||
        problem.is_satisfiable() != feasible || !problem.OK()) {
      return false;
    }
    if ((problem.solution() != nullptr) != feasible ||
        (problem.optimizing_solution() != nullptr) != feasible) {
      return false;
    }
    // When p is big, the finite feasible point x = p = 0 is outside the
    // sign assumptions. The q designation has no effect on this row.
    if (scenario == 4 || scenario == 5) {
      continue;
    }
    for (int pv = 0; pv <= 2; ++pv) {
      for (int qv = 0; qv <= 2; ++qv) {
        if ((scenario == 1 && pv == 0) || (scenario == 3 && pv != 0)) {
          continue;
        }
        const bool expected =
          feasible && pv == 0 && (scenario != 7 || qv == 0);
        Coefficient result = -1;
        const bool found = answer(
          problem.solution(), {0, Coefficient(pv), Coefficient(qv)}, result);
        if (found != expected || (found && result != 0)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001483
    @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001490
    @verifies PPL-SPEC-001496
    @verifies PPL-SPEC-001503 */
bool
parametric_equations_match_divisibility_and_nonnegativity() {
  const Variable x(0), p(1);
  unsigned checks = 0;
  for (int a = 1; a <= 8; ++a) {
    for (int b = -3; b <= 3; ++b) {
      for (int c = -3; c <= 3; ++c) {
        Constraint_System rows;
        rows.insert(a * x == b * p + c);
        rows.insert(p <= 12);
        PIP_Problem problem(2, rows.begin(), rows.end(), Variables_Set(p));
        const PIP_Problem_Status status = problem.solve();
        bool any_feasible = false;
        // Nonnegative x exists exactly when a divides the nonnegative RHS.
        for (int value = 0; value <= 12; ++value) {
          const int numerator = b * value + c;
          const bool feasible = numerator >= 0 && numerator % a == 0;
          any_feasible = any_feasible || feasible;
          for (bool optimizing : {false, true}) {
            Coefficient actual = -1;
            const bool found = answer(
              optimizing ? problem.optimizing_solution() : problem.solution(),
              {0, Coefficient(value)}, actual);
            if (found != feasible || (found && actual != numerator / a)) {
              nout << "a,b,c,p=" << a << ',' << b << ',' << c << ',' << value
                   << " expected=" << feasible << ',' << numerator / a
                   << " actual=" << found << ',' << actual << '\n';
              return false;
            }
          }
          ++checks;
        }
        if (status != (any_feasible ? OPTIMIZED_PIP_PROBLEM
                                    : UNFEASIBLE_PIP_PROBLEM) ||
            problem.is_satisfiable() != any_feasible || !problem.OK()) {
          return false;
        }
      }
    }
  }
  nout << "Exact equation parameter assignments: " << checks << '\n';
  return checks == 5096;
}

} // namespace

BEGIN_MAIN
DO_TEST(nonnegative_origin_is_a_feasible_parameter_boundary);
DO_TEST(zero_faces_respect_context_and_big_parameters);
DO_TEST(parametric_equations_match_divisibility_and_nonnegativity);
END_MAIN
