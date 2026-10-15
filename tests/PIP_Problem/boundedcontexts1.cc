/* Exhaustive lexicographic oracles for bounded parametric integer models.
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
#include <stdexcept>
#include <vector>

namespace {

enum class Model {
  CAPACITATED_COVER, PRECEDENCE, OPPOSED_WINDOWS, DETERMINANT_SEVEN,
  DETERMINANT_ELEVEN, TWO_RESOURCES, DIOPHANTINE_CONTEXT,
  WINDOW_CONTEXT, STRICT_CONTEXT
};

bool in_context(Model model, int p, int q) {
  if (p < 0 || p > 6 || q < 0 || q > 6)
    return false;
  switch (model) {
  case Model::DIOPHANTINE_CONTEXT:
    return 2*p+3*q == 12;
  case Model::WINDOW_CONTEXT:
    return p <= 2*q+1;
  case Model::STRICT_CONTEXT:
    return p > q && p+q < 9;
  default:
    return true;
  }
}

// The scalar feasibility predicate does not evaluate a PPL row or solution.
// Explicit input bounds make 0..6 exhaustive for both parameters and unknowns.
bool admitted(Model model, int x, int y, int z, int p, int q) {
  if (x+y+z > 10)
    return false;
  switch (model) {
  case Model::CAPACITATED_COVER:
    return 2*x+3*y+z >= 2*p+q && x+y <= p+1 && z <= q;
  case Model::PRECEDENCE:
    return 2*x >= p && y >= x+q && z >= 2*y-p+1;
  case Model::OPPOSED_WINDOWS:
    return 3*x+2*y >= p+q+1 && x-y <= p-q && y-z >= q-p;
  case Model::DETERMINANT_SEVEN:
    return 3*x+2*y == p+q+2 && x+3*y == 2*p+q+1 && z >= x-y;
  case Model::DETERMINANT_ELEVEN:
    return 2*x+y+z == p+3 && x+3*y == q+2 && y+2*z == p+q+1;
  case Model::TWO_RESOURCES:
    return x+y == p && 2*y+z == q && z >= x-1;
  case Model::DIOPHANTINE_CONTEXT:
    return x+y+z >= p && 2*x-y >= q;
  case Model::WINDOW_CONTEXT:
    return 2*x+y >= p+q && y+3*z <= p+4 && x+z >= q;
  case Model::STRICT_CONTEXT:
    return x+2*y+z == p+q && x-z >= q && y <= p-q;
  }
  return false;
}

Constraint_System rows(Model model) {
  const Variable x(0), y(1), z(2), p(3), q(4);
  Constraint_System result;
  for (const Variable variable : {x, y, z, p, q}) {
    result.insert(variable >= 0);
    result.insert(variable <= 6);
  }
  result.insert(x+y+z <= 10);
  switch (model) {
  case Model::CAPACITATED_COVER:
    result.insert(2*x+3*y+z >= 2*p+q);
    result.insert(x+y <= p+1); result.insert(z <= q);
    break;
  case Model::PRECEDENCE:
    result.insert(2*x >= p); result.insert(y >= x+q);
    result.insert(z >= 2*y-p+1);
    break;
  case Model::OPPOSED_WINDOWS:
    result.insert(3*x+2*y >= p+q+1); result.insert(x-y <= p-q);
    result.insert(y-z >= q-p);
    break;
  case Model::DETERMINANT_SEVEN:
    result.insert(3*x+2*y == p+q+2);
    result.insert(x+3*y == 2*p+q+1); result.insert(z >= x-y);
    break;
  case Model::DETERMINANT_ELEVEN:
    result.insert(2*x+y+z == p+3); result.insert(x+3*y == q+2);
    result.insert(y+2*z == p+q+1);
    break;
  case Model::TWO_RESOURCES:
    result.insert(x+y == p); result.insert(2*y+z == q);
    result.insert(z >= x-1);
    break;
  case Model::DIOPHANTINE_CONTEXT:
    result.insert(2*p+3*q == 12);
    result.insert(x+y+z >= p); result.insert(2*x-y >= q);
    break;
  case Model::WINDOW_CONTEXT:
    result.insert(p <= 2*q+1);
    result.insert(2*x+y >= p+q); result.insert(y+3*z <= p+4);
    result.insert(x+z >= q);
    break;
  case Model::STRICT_CONTEXT:
    result.insert(p > q); result.insert(p+q < 9);
    result.insert(x+2*y+z == p+q); result.insert(x-z >= q);
    result.insert(y <= p-q);
    break;
  }
  return result;
}

Coefficient evaluate(const Linear_Expression& expression,
                       const std::vector<Coefficient>& values) {
  Coefficient result = expression.inhomogeneous_term();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i)
    result += *i * values.at(i.variable().id());
  return result;
}

// This follows the documented public tree contract. Artificial parameters
// are floors over exact integers, including negative numerators. No bounded
// native conversion is needed to evaluate expressions or compare answers.
bool evaluate_tree(const PIP_Tree_Node* node,
                     std::vector<Coefficient> values,
                     std::array<Coefficient, 3>& answer) {
  if (node == nullptr)
    return false;
  for (auto i = node->art_parameter_begin(), end = node->art_parameter_end();
       i != end; ++i) {
    const Coefficient numerator = evaluate(*i, values);
    const Coefficient& denominator = i->denominator();
    if (denominator <= 0)
      throw std::runtime_error("nonpositive artificial parameter denominator");
    Coefficient value = numerator/denominator;
    if (numerator < 0 && numerator%denominator != 0)
      --value;
    values.push_back(value);
  }
  bool guard = true;
  for (const Constraint& constraint : node->constraints()) {
    const Coefficient value = evaluate(Linear_Expression(constraint.expression()),
                                        values);
    if (constraint.is_equality() ? value != 0
        : constraint.is_strict_inequality() ? value <= 0 : value < 0) {
      guard = false;
      break;
    }
  }
  if (const PIP_Decision_Node* decision = node->as_decision())
    return evaluate_tree(decision->child_node(guard), values, answer);
  if (!guard)
    return false;
  const PIP_Solution_Node* solution = node->as_solution();
  if (solution == nullptr)
    throw std::runtime_error("unknown PIP node kind");
  for (std::size_t i = 0; i != answer.size(); ++i)
    answer.at(i) = evaluate(solution->parametric_values(Variable(i)), values);
  return true;
}

bool check_solution(PIP_Problem& problem, Model model) {
  const Variable p(3), q(4);
  const PIP_Tree tree = problem.optimizing_solution();
  if (!problem.OK() || (tree != nullptr && !tree->OK()))
    return false;
  unsigned feasible_pairs = 0;
  for (int pv = 0; pv <= 6; ++pv) {
    for (int qv = 0; qv <= 6; ++qv) {
      if (!in_context(model, pv, qv)) {
        // A symbolic tree may omit guards implied by its initial context.
        // Never evaluate it outside that context. Fix the public problem
        // instead, and demand the literal context contradiction be infeasible.
        PIP_Problem fixed(problem);
        fixed.add_constraint(p == pv);
        fixed.add_constraint(q == qv);
        if (fixed.solve() != UNFEASIBLE_PIP_PROBLEM
            || fixed.solution() != nullptr || !fixed.OK())
          return false;
        continue;
      }
      bool found = false;
      std::array<Coefficient, 3> expected = {{0, 0, 0}};
      for (int xv = 0; xv <= 6 && !found; ++xv) {
        for (int yv = 0; yv <= 6 && !found; ++yv) {
          for (int zv = 0; zv <= 6; ++zv) {
            if (admitted(model, xv, yv, zv, pv, qv)) {
              found = true;
              expected = {{xv, yv, zv}};
              break;
            }
          }
        }
      }
      std::vector<Coefficient> values(5);
      values.at(p.id()) = pv;
      values.at(q.id()) = qv;
      std::array<Coefficient, 3> actual = {{0, 0, 0}};
      const bool feasible = evaluate_tree(tree, values, actual);
      if (feasible != found || (feasible && actual != expected)) {
        nout << "model=" << static_cast<int>(model)
             << " p=" << pv << " q=" << qv << " expected feasible=" << found
             << " got=" << feasible << std::endl;
        return false;
      }
      feasible_pairs += found ? 1U : 0U;
    }
  }
  // Literal parameter-cell counts provide a second nonvacuity check. Every
  // context and every unknown tuple lies in the explicit finite cube.
  const std::array<unsigned, 9> counts = {{49, 16, 49, 7, 4, 33, 3, 40, 17}};
  const unsigned expected_count = counts.at(static_cast<std::size_t>(model));
  nout << "model=" << static_cast<int>(model)
       << " feasible parameter pairs=" << feasible_pairs << std::endl;
  return feasible_pairs == expected_count && problem.OK();
}

bool check_model(Model model) {
  const Variable p(3), q(4);
  const Constraint_System constraints = rows(model);
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (const auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                             PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      PIP_Problem problem(5, constraints.begin(), constraints.end(),
                            Variables_Set(p, q));
      problem.set_control_parameter(cutting);
      problem.set_control_parameter(pivot);
      if (!check_solution(problem, model))
        return false;
      if (problem.space_dimension() != 5
          || problem.parameter_space_dimensions() != Variables_Set(p, q)
          || problem.get_control_parameter(PIP_Problem::CUTTING_STRATEGY) != cutting
          || problem.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY) != pivot
          || !problem.OK())
        return false;
    }
  }
  return true;
}

bool capacitated_cover_lexicographic_optima() { return check_model(Model::CAPACITATED_COVER); }
bool serial_release_precedence_optima() { return check_model(Model::PRECEDENCE); }
bool opposing_start_window_optima() { return check_model(Model::OPPOSED_WINDOWS); }
bool determinant_seven_resource_residues() { return check_model(Model::DETERMINANT_SEVEN); }
bool determinant_eleven_resource_residues() { return check_model(Model::DETERMINANT_ELEVEN); }
bool two_resource_split_optima() { return check_model(Model::TWO_RESOURCES); }
bool diophantine_parameter_context_optima() { return check_model(Model::DIOPHANTINE_CONTEXT); }
bool parameter_window_capacity_optima() { return check_model(Model::WINDOW_CONTEXT); }
bool strict_lattice_context_optima() { return check_model(Model::STRICT_CONTEXT); }

} // namespace

BEGIN_MAIN
  DO_TEST(capacitated_cover_lexicographic_optima);
  DO_TEST(serial_release_precedence_optima);
  DO_TEST(opposing_start_window_optima);
  DO_TEST(determinant_seven_resource_residues);
  DO_TEST(determinant_eleven_resource_residues);
  DO_TEST(two_resource_split_optima);
  DO_TEST(diophantine_parameter_context_optima);
  DO_TEST(parameter_window_capacity_optima);
  DO_TEST(strict_lattice_context_optima);
END_MAIN
