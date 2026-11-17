/* Exact oracles for ordinary initial and incremental PIP tableaux.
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
#include <limits>

#include <stdexcept>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
*/
Coefficient
evaluate(const Linear_Expression& expression,
         const std::vector<Coefficient>& values, dimension_type original_dim) {
  Coefficient value = expression.inhomogeneous_term();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    if (*i != 0 && i.variable().id() < original_dim) {
      throw std::runtime_error("unknown in an ordinary solution expression");
    }
    value += *i * values.at(i.variable().id());
  }
  return value;
}

// Interpret the public tree using exact mathematical floors, independently
// of tableau layout, pivots, basis maps and artificial-parameter numbering.
/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
*/
bool
evaluate_tree(const PIP_Tree_Node* node, std::vector<Coefficient> values,
              std::vector<Coefficient>& answer) {
  if (node == nullptr) {
    return false;
  }
  const dimension_type dim = answer.size();
  for (auto& parameter :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    const Coefficient numerator = evaluate(parameter, values, dim);
    const Coefficient& denominator = parameter.denominator();
    if (denominator <= 0) {
      throw std::runtime_error("nonpositive artificial denominator");
    }
    Coefficient quotient = numerator / denominator;
    if (numerator < 0 && numerator % denominator != 0) {
      --quotient;
    }
    values.push_back(quotient);
  }
  bool guard = true;
  for (const Constraint& constraint : node->constraints()) {
    const Coefficient value
      = evaluate(Linear_Expression(constraint.expression()), values, dim);
    if (constraint.is_equality() ? value != 0
        : constraint.is_strict_inequality() ? value <= 0 : value < 0) {
      guard = false;
      break;
    }
  }
  if (const PIP_Decision_Node* decision = node->as_decision()) {
    return evaluate_tree(decision->child_node(guard), values, answer);
  }
  const PIP_Solution_Node* solution = node->as_solution();
  if (!guard || solution == nullptr) {
    return false;
  }
  for (dimension_type i = 0; i != dim; ++i) {
    answer.at(i) = evaluate(solution->parametric_values(Variable(i)), values,
                            dim);
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
*/
bool
check(PIP_Problem& problem, const std::vector<Coefficient>& expected,
      bool feasible = true) {
  const auto status = problem.solve();
  if (!problem.OK()
      || status != (feasible ? OPTIMIZED_PIP_PROBLEM
                             : UNFEASIBLE_PIP_PROBLEM)) {
    return false;
  }
  const PIP_Tree tree = problem.solution();
  if (!feasible) {
    return tree == nullptr;
  }
  std::vector<Coefficient> answer(expected.size());
  return tree != nullptr && tree->OK()
         && evaluate_tree(tree, std::vector<Coefficient>(expected.size()),
                          answer)
         && answer == expected;
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001490 */
bool
initial_sparse_gaps_match_bounded_integer_oracle() {
  // Four unconstrained coordinates must remain zero. The two active
  // coordinates are separated by gaps, and equality/strict rows have signed
  // coefficients. Bounds make the scalar enumeration complete.
  const Variable x(1), y(4);
  for (auto storage : {DENSE, SPARSE}) {
    for (bool reverse : {false, true}) {
      for (int k = 0; k != 37; ++k) {
        const std::vector<Constraint> input
          = {2*x + 3*y == k, x-y > -3, x+2*y < 11, x <= 6, y <= 6};
        bool feasible = false;
        std::vector<Coefficient> expected(6);
        for (int xv = 0; xv <= 6 && !feasible; ++xv) {
          for (int yv = 0; yv <= 6; ++yv) {
            if (2*xv + 3*yv == k && xv-yv > -3 && xv+2*yv < 11) {
              expected.at(x.id()) = xv;
              expected.at(y.id()) = yv;
              feasible = true;
              break;
            }
          }
        }
        for (auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                              PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                              PIP_Problem::CUTTING_STRATEGY_ALL}) {
          for (auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                              PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
            Constraint_System rows(storage);
            rows.set_space_dimension(6);
            for (std::size_t i = 0; i != input.size(); ++i) {
              rows.insert(input.at(reverse ? input.size()-1-i : i));
            }
            PIP_Problem problem(6, rows.begin(), rows.end(), Variables_Set());
            problem.set_control_parameter(cutting);
            problem.set_control_parameter(pivot);
            if (!check(problem, expected, feasible)) {
              nout << "initial oracle: k=" << k << ", reverse=" << reverse
                   << ", storage=" << storage << '\n';
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001490 */
bool
initial_multilimb_equality_has_literal_optimum() {
  const Variable x(1), y(4);
  // Keep the multilimb case with GMP; bounded coefficients use x+2*y=5
  // in a smaller box. Both have the same unique nonnegative integral optimum.
  const bool bounded = std::numeric_limits<Coefficient>::is_bounded;
  const int bound = bounded ? 2 : 6;
  Coefficient m = 1;
  if (!bounded) {
    mul_2exp_assign(m, m, 160);
    m += 17;
  }
  for (auto storage : {DENSE, SPARSE}) {
    Constraint_System rows(storage);
    rows.insert(m*x + (m+1)*y == 3*m + 2);
    rows.insert(x <= bound);
    rows.insert(y <= bound);
    rows.insert(y-x > 0);
    PIP_Problem problem(6, rows.begin(), rows.end(), Variables_Set());
    // For the GMP scale, m*(x+y-3)=2-y forces y=2. In the small box,
    // x+2*y=5 also forces y=2 and x=1.
    if (!check(problem, {0, 1, 0, 0, 2, 0})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001490 */
bool
post_pivot_rows_and_new_dimensions_keep_literal_optima() {
  const Variable x(1), y(4), z(7);
  for (auto storage : {DENSE, SPARSE}) {
    Constraint_System rows(storage);
    rows.insert(2*x + y >= 5);
    rows.insert(x + y <= 5);
    PIP_Problem problem(6, rows.begin(), rows.end(), Variables_Set());
    if (!check(problem, {0, 0, 0, 0, 5, 0})) {
      return false;
    }
    const PIP_Problem original(problem);
    problem.add_constraint(x >= 1);
    if (!check(problem, {0, 1, 0, 0, 3, 0})) {
      return false;
    }
    problem.add_constraint(x + y == 4);
    if (!check(problem, {0, 1, 0, 0, 3, 0})) {
      return false;
    }
    problem.add_constraint(y <= 1);
    if (!check(problem, {0, 3, 0, 0, 1, 0})) {
      return false;
    }
    problem.add_space_dimensions_and_embed(2, 0);
    problem.add_constraint(z == y+1);
    if (!check(problem, {0, 3, 0, 0, 1, 0, 0, 2})) {
      return false;
    }
    PIP_Problem preserved(original);
    if (!check(preserved, {0, 0, 0, 0, 5, 0})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001490 */
bool
empty_and_constant_histories_remain_reoptimizable() {
  const Variable x(0), y(1);
  PIP_Problem problem;
  if (!check(problem, {})) {
    return false;
  }
  problem.add_space_dimensions_and_embed(2, 0);
  problem.add_constraint(Linear_Expression(1) > 0);
  if (!check(problem, {0, 0})) {
    return false;
  }
  problem.add_constraint(x-y > -1);
  problem.add_constraint(2*x + 3*y == 5);
  if (!check(problem, {1, 1})) {
    return false;
  }
  PIP_Problem preserved(problem);
  problem.add_constraint(x == 0);
  return check(problem, {0, 0}, false) && check(preserved, {1, 1});
}

} // namespace

BEGIN_MAIN
DO_TEST(initial_sparse_gaps_match_bounded_integer_oracle);
DO_TEST(initial_multilimb_equality_has_literal_optimum);
DO_TEST(post_pivot_rows_and_new_dimensions_keep_literal_optima);
DO_TEST(empty_and_constant_histories_remain_reoptimizable);
END_MAIN
