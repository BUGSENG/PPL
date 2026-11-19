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
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include <ranges>

#include <array>
#include <stdexcept>
#include <vector>
#include <sstream>

namespace {

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001496
*/
enum class Model {
  CAPACITATED_COVER,
  PRECEDENCE,
  OPPOSED_WINDOWS,
  DETERMINANT_SEVEN,
  DETERMINANT_ELEVEN,
  TWO_RESOURCES,
  DIOPHANTINE_CONTEXT,
  WINDOW_CONTEXT,
  STRICT_CONTEXT
};

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001496
*/
bool
in_context(Model model, int p, int q) {
  if (p < 0 || p > 6 || q < 0 || q > 6) {
    return false;
  }
  switch (model) {
  case Model::DIOPHANTINE_CONTEXT:
    return 2 * p + 3 * q == 12;
  case Model::WINDOW_CONTEXT:
    return p <= 2 * q + 1;
  case Model::STRICT_CONTEXT:
    return p > q && p + q < 9;
  default:
    return true;
  }
}

// The scalar feasibility predicate does not evaluate a PPL row or solution.
// Explicit input bounds make 0..6 exhaustive for both parameters and
// unknowns.
/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001496
*/
bool
admitted(Model model, int x, int y, int z, int p, int q) {
  if (x + y + z > 10) {
    return false;
  }
  switch (model) {
  case Model::CAPACITATED_COVER:
    return 2 * x + 3 * y + z >= 2 * p + q && x + y <= p + 1 && z <= q;
  case Model::PRECEDENCE:
    return 2 * x >= p && y >= x + q && z >= 2 * y - p + 1;
  case Model::OPPOSED_WINDOWS:
    return 3 * x + 2 * y >= p + q + 1 && x - y <= p - q && y - z >= q - p;
  case Model::DETERMINANT_SEVEN:
    return 3 * x + 2 * y == p + q + 2 && x + 3 * y == 2 * p + q + 1 &&
           z >= x - y;
  case Model::DETERMINANT_ELEVEN:
    return 2 * x + y + z == p + 3 && x + 3 * y == q + 2 &&
           y + 2 * z == p + q + 1;
  case Model::TWO_RESOURCES:
    return x + y == p && 2 * y + z == q && z >= x - 1;
  case Model::DIOPHANTINE_CONTEXT:
    return x + y + z >= p && 2 * x - y >= q;
  case Model::WINDOW_CONTEXT:
    return 2 * x + y >= p + q && y + 3 * z <= p + 4 && x + z >= q;
  case Model::STRICT_CONTEXT:
    return x + 2 * y + z == p + q && x - z >= q && y <= p - q;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001496
*/
Constraint_System
rows(Model model) {
  const Variable x(0), y(1), z(2), p(3), q(4);
  Constraint_System result;
  for (const Variable variable : {x, y, z, p, q}) {
    result.insert(variable >= 0);
    result.insert(variable <= 6);
  }
  result.insert(x + y + z <= 10);
  switch (model) {
  case Model::CAPACITATED_COVER:
    result.insert(2 * x + 3 * y + z >= 2 * p + q);
    result.insert(x + y <= p + 1);
    result.insert(z <= q);
    break;
  case Model::PRECEDENCE:
    result.insert(2 * x >= p);
    result.insert(y >= x + q);
    result.insert(z >= 2 * y - p + 1);
    break;
  case Model::OPPOSED_WINDOWS:
    result.insert(3 * x + 2 * y >= p + q + 1);
    result.insert(x - y <= p - q);
    result.insert(y - z >= q - p);
    break;
  case Model::DETERMINANT_SEVEN:
    result.insert(3 * x + 2 * y == p + q + 2);
    result.insert(x + 3 * y == 2 * p + q + 1);
    result.insert(z >= x - y);
    break;
  case Model::DETERMINANT_ELEVEN:
    result.insert(2 * x + y + z == p + 3);
    result.insert(x + 3 * y == q + 2);
    result.insert(y + 2 * z == p + q + 1);
    break;
  case Model::TWO_RESOURCES:
    result.insert(x + y == p);
    result.insert(2 * y + z == q);
    result.insert(z >= x - 1);
    break;
  case Model::DIOPHANTINE_CONTEXT:
    result.insert(2 * p + 3 * q == 12);
    result.insert(x + y + z >= p);
    result.insert(2 * x - y >= q);
    break;
  case Model::WINDOW_CONTEXT:
    result.insert(p <= 2 * q + 1);
    result.insert(2 * x + y >= p + q);
    result.insert(y + 3 * z <= p + 4);
    result.insert(x + z >= q);
    break;
  case Model::STRICT_CONTEXT:
    result.insert(p > q);
    result.insert(p + q < 9);
    result.insert(x + 2 * y + z == p + q);
    result.insert(x - z >= q);
    result.insert(y <= p - q);
    break;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
Coefficient
evaluate(const Linear_Expression& expression,
         const std::vector<Coefficient>& values) {
  Coefficient result = expression.inhomogeneous_term();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    if (*i != 0 && i.variable().id() < 3) {
      throw std::runtime_error("unknown variable in a parameter expression");
    } else {
      result += *i * values.at(i.variable().id());
    }
  }
  return result;
}

// This follows the documented public tree contract. Artificial parameters
// are floors over exact integers, including negative numerators. No bounded
// native conversion is needed to evaluate expressions or compare answers.
/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool
evaluate_tree(const PIP_Tree_Node* node, std::vector<Coefficient> values,
              std::array<Coefficient, 3>& answer) {
  if (node == nullptr) {
    return false;
  }
  for (auto& entry :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    const Coefficient numerator = evaluate(entry, values);
    const Coefficient& denominator = entry.denominator();
    if (denominator <= 0) {
      throw std::runtime_error(
        "nonpositive artificial parameter denominator");
    }
    Coefficient value = numerator / denominator;
    if (numerator < 0 && numerator % denominator != 0) {
      --value;
    }
    values.push_back(value);
  }
  bool guard = true;
  for (const Constraint& constraint : node->constraints()) {
    const Coefficient value =
      evaluate(Linear_Expression(constraint.expression()), values);
    if (constraint.is_equality()            ? value != 0
        : constraint.is_strict_inequality() ? value <= 0
                                            : value < 0) {
      guard = false;
      break;
    }
  }
  if (const PIP_Decision_Node* decision = node->as_decision()) {
    return evaluate_tree(decision->child_node(guard), values, answer);
  }
  if (!guard) {
    return false;
  }
  const PIP_Solution_Node* solution = node->as_solution();
  if (solution == nullptr) {
    throw std::runtime_error("unknown PIP node kind");
  }
  for (std::size_t i = 0; i != answer.size(); ++i) {
    answer.at(i) = evaluate(solution->parametric_values(Variable(i)), values);
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001496
*/
bool
check_solution(PIP_Problem& problem, Model model) {
  const Variable p(3), q(4);
  const PIP_Tree tree = problem.optimizing_solution();
  if (!problem.OK() || (tree != nullptr && !tree->OK())) {
    return false;
  }
  unsigned feasible_pairs = 0;
  for (int pv = 0; pv <= 6; ++pv) {
    for (int qv = 0; qv <= 6; ++qv) {
      if (!in_context(model, pv, qv)) {
        // A symbolic tree may omit guards implied by its initial context.
        // Never evaluate it outside that context. Fix the public problem
        // instead, and demand the literal context contradiction be
        // infeasible.
        PIP_Problem fixed(problem);
        fixed.add_constraint(p == pv);
        fixed.add_constraint(q == qv);
        if (fixed.solve() != UNFEASIBLE_PIP_PROBLEM ||
            fixed.solution() != nullptr || !fixed.OK()) {
          return false;
        }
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
        nout << "model=" << static_cast<int>(model) << " p=" << pv
             << " q=" << qv << " expected feasible=" << found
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

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001496
*/
bool
check_model(Model model) {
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
      if (!check_solution(problem, model)) {
        return false;
      }
      if (problem.space_dimension() != 5 ||
          problem.parameter_space_dimensions() != Variables_Set(p, q) ||
          problem.get_control_parameter(PIP_Problem::CUTTING_STRATEGY) !=
            cutting ||
          problem.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY) !=
            pivot ||
          !problem.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check capacitated cover lexicographic optima.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
capacitated_cover_lexicographic_optima() {
  return check_model(Model::CAPACITATED_COVER);
}

/*!
  \brief Check serial release precedence optima.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
serial_release_precedence_optima() {
  return check_model(Model::PRECEDENCE);
}

/*!
  \brief Check opposing start window optima.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
opposing_start_window_optima() {
  return check_model(Model::OPPOSED_WINDOWS);
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001496
*/
bool
determinant_seven_resource_residues() {
  return check_model(Model::DETERMINANT_SEVEN);
}

/*!
  \brief Check determinant eleven resource residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
determinant_eleven_resource_residues() {
  return check_model(Model::DETERMINANT_ELEVEN);
}

/*!
  \brief Check two resource split optima.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
two_resource_split_optima() {
  return check_model(Model::TWO_RESOURCES);
}

/*!
  \brief Check diophantine parameter context optima.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
diophantine_parameter_context_optima() {
  return check_model(Model::DIOPHANTINE_CONTEXT);
}

/*!
  \brief Check parameter window capacity optima.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
parameter_window_capacity_optima() {
  return check_model(Model::WINDOW_CONTEXT);
}

/*!
  @verifies PPL-SPEC-001466
  @verifies PPL-SPEC-001483
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001496
*/
bool
strict_lattice_context_optima() {
  return check_model(Model::STRICT_CONTEXT);
}

/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
check_refined_solution(PIP_Problem& problem, Model model,
                       unsigned stage = 0) {
  const Variable p(3), q(4);
  const PIP_Tree tree = problem.optimizing_solution();
  if (!problem.OK() || (tree != nullptr && !tree->OK())) {
    return false;
  }
  unsigned feasible_pairs = 0;
  bool all_match = true;
  for (int pv = 0; pv <= 6; ++pv) {
    for (int qv = 0; qv <= 6; ++qv) {
      if (!in_context(model, pv, qv)) {
        // A symbolic tree may omit guards implied by its initial context.
        // Never evaluate it outside that context. Fix the public problem
        // instead, and demand the literal context contradiction be
        // infeasible.
        PIP_Problem fixed(problem);
        fixed.add_constraint(p == pv);
        fixed.add_constraint(q == qv);
        if (fixed.solve() != UNFEASIBLE_PIP_PROBLEM ||
            fixed.solution() != nullptr || !fixed.OK()) {
          return false;
        }
        continue;
      }
      bool found = false;
      std::array<Coefficient, 3> expected = {{0, 0, 0}};
      for (int xv = 0; xv <= 6 && !found; ++xv) {
        for (int yv = 0; yv <= 6 && !found; ++yv) {
          for (int zv = 0; zv <= 6; ++zv) {
            if (admitted(model, xv, yv, zv, pv, qv) &&
                (stage == 0 || xv + yv + zv <= pv + qv) &&
                (stage < 2 || 2 * xv + yv >= qv + 1) &&
                (stage < 3 || 2 * zv + yv <= pv + 3)) {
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
        nout << "model=" << static_cast<int>(model) << " p=" << pv
             << " q=" << qv << " expected feasible=" << found
             << " got=" << feasible << " actual=(" << actual[0] << ","
             << actual[1] << "," << actual[2] << ") expected=(" << expected[0]
             << "," << expected[1] << "," << expected[2] << ")" << std::endl;
        all_match = false;
      }
      feasible_pairs += found ? 1U : 0U;
    }
  }
  // Literal parameter-cell counts provide a second nonvacuity check. Every
  // context and every unknown tuple lies in the explicit finite cube.
  const std::array<unsigned, 9> counts = {{49, 16, 49, 7, 4, 33, 3, 40, 17}};
  const std::array<std::array<unsigned, 3>, 9> history_counts = {
    {{{49, 39, 37}},
     {{0, 0, 0}},
     {{48, 42, 40}},
     {{7, 3, 3}},
     {{3, 1, 1}},
     {{33, 17, 14}},
     {{3, 3, 3}},
     {{40, 39, 39}},
     {{17, 17, 17}}}};
  const unsigned expected_count =
    stage == 0
      ? counts.at(static_cast<std::size_t>(model))
      : history_counts.at(static_cast<std::size_t>(model)).at(stage - 1);
  nout << "model=" << static_cast<int>(model)
       << " feasible parameter pairs=" << feasible_pairs << std::endl;
  return all_match && feasible_pairs == expected_count && problem.OK();
}

// Bounds are literal and small, so the scalar nested loops exhaust all cells.
/*!
  \brief Check incremental quotient guards match all bounded parameter cells.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_quotient_guards_match_all_bounded_parameter_cells() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  const Constraint_System constraints = rows(Model::OPPOSED_WINDOWS);
  bool all_match = true;
  unsigned histories = 0;
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (const auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                             PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      PIP_Problem problem(5, constraints.begin(), constraints.end(),
                          Variables_Set(p, q));
      problem.set_control_parameter(cutting);
      problem.set_control_parameter(pivot);
      nout << "quotient history cutting=" << cutting << " pivot=" << pivot
           << '\n';
      for (unsigned stage = 0; stage != 4; ++stage) {
        if (stage == 1) {
          problem.add_constraint(x + y + z <= p + q);
        }
        if (stage == 2) {
          problem.add_constraint(2 * x + y >= q + 1);
        }
        if (stage == 3) {
          problem.add_constraint(2 * z + y <= p + 3);
        }
        if (!check_refined_solution(problem, Model::OPPOSED_WINDOWS, stage)) {
          all_match = false;
        }
      }
      ++histories;
    }
  }
  nout << "checked quotient histories=" << histories
       << " cells=" << histories * 4 * 49 << '\n';
  return all_match;
}

// The lower envelope is the literal function max(p,N-p). Restricting x
// against either affine piece retains only the appropriate side of the V.
/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
check_piecewise_guard_history(unsigned bound_kind) {
  const Variable x(0), y(1), z(2), p(3), q(4);
  bool all_match = true;
  unsigned cells = 0;
  for (const int n : {2, 3, 4, 5}) {
    for (const auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                             PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      Constraint_System cs;
      cs.insert(x >= 0);
      cs.insert(x <= n);
      cs.insert(y == 0);
      cs.insert(z == 0);
      cs.insert(p >= 0);
      cs.insert(p <= n);
      cs.insert(q == 0);
      cs.insert(x >= p);
      cs.insert(x >= n - p);
      PIP_Problem problem(5, cs.begin(), cs.end(), Variables_Set(p, q));
      problem.set_control_parameter(PIP_Problem::CUTTING_STRATEGY_FIRST);
      problem.set_control_parameter(pivot);
      for (unsigned stage = 0; stage != 2; ++stage) {
        if (stage == 1) {
          if (bound_kind == 0) {
            problem.add_constraint(x <= p);
          } else if (bound_kind == 1) {
            problem.add_constraint(x <= n - p);
          } else {
            problem.add_constraint(2 * x <= n + 1);
          }
        }
        problem.solve();
        if (!problem.OK()) {
          return false;
        }
        for (int pv = 0; pv <= n; ++pv) {
          const int lower = pv > n - pv ? pv : n - pv;
          const bool expected =
            stage == 0 || (bound_kind == 0   ? lower <= pv
                           : bound_kind == 1 ? lower <= n - pv
                                             : 2 * lower <= n + 1);
          std::vector<Coefficient> values(5);
          values[3] = pv;
          std::array<Coefficient, 3> answer = {{0, 0, 0}};
          const bool feasible =
            evaluate_tree(problem.optimizing_solution(), values, answer);
          if (feasible != expected ||
              (feasible &&
               (answer[0] != lower || answer[1] != 0 || answer[2] != 0))) {
            nout << "piecewise mismatch kind=" << bound_kind << " N=" << n
                 << " p=" << pv << " stage=" << stage
                 << " expected=" << expected << " actual=" << feasible
                 << " x=" << answer[0] << '\n';
            all_match = false;
          }
          ++cells;
        }
        std::stringstream dumped;
        problem.ascii_dump(dumped);
        PIP_Problem loaded;
        if (!loaded.ascii_load(dumped) || !loaded.OK()) {
          return false;
        }
        PIP_Problem copied(problem);
        for (int pv = 0; pv <= n; ++pv) {
          std::vector<Coefficient> values(5);
          values[3] = pv;
          std::array<Coefficient, 3> a = {{0, 0, 0}}, b = {{0, 0, 0}},
                                     c = {{0, 0, 0}};
          const bool f =
            evaluate_tree(problem.optimizing_solution(), values, a);
          const bool g =
            evaluate_tree(loaded.optimizing_solution(), values, b);
          const bool h =
            evaluate_tree(copied.optimizing_solution(), values, c);
          if (f != g || f != h || (f && (a != b || a != c))) {
            return false;
          }
        }
        // The next mutation also exercises a copied solved cache.
        if (stage == 0 && bound_kind == 0) {
          problem.m_swap(copied);
        }
      }
    }
  }
  nout << "piecewise kind=" << bound_kind << " direct cells=" << cells
       << " copied/loaded cells=" << 2 * cells << '\n';
  return all_match;
}

/*!
  \brief Check surviving increasing piece retains parameter guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
surviving_increasing_piece_retains_parameter_guard() {
  return check_piecewise_guard_history(0);
}

/*!
  \brief Check surviving decreasing piece retains complement guard.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
surviving_decreasing_piece_retains_complement_guard() {
  return check_piecewise_guard_history(1);
}

/*!
  \brief Check central integer cell retains both piecewise guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
central_integer_cell_retains_both_piecewise_guards() {
  return check_piecewise_guard_history(2);
}

/* @verifies PPL-SPEC-001498 */
bool
check_loaded_decision_parent_links(bool keep_upper_parameters) {
  const Variable x(0), y(1), z(2), p(3), q(4);
  Constraint_System constraints;
  constraints.insert(x >= 0);
  constraints.insert(x <= 4);
  constraints.insert(y == 0);
  constraints.insert(z == 0);
  constraints.insert(p >= 0);
  constraints.insert(p <= 2);
  constraints.insert(q == 0);
  constraints.insert(x >= p);
  constraints.insert(x >= 2 - p);
  PIP_Problem original(5, constraints.begin(), constraints.end(),
                       Variables_Set(p, q));
  if (original.solve() != OPTIMIZED_PIP_PROBLEM || !original.OK()) {
    return false;
  }
  std::stringstream stream;
  original.ascii_dump(stream);
  PIP_Problem loaded;
  if (!loaded.ascii_load(stream) || !loaded.OK()) {
    return false;
  }
  if (keep_upper_parameters) {
    loaded.add_constraint(p >= 1);
  } else {
    loaded.add_constraint(p <= 0);
  }
  if (loaded.solve() != OPTIMIZED_PIP_PROBLEM || !loaded.OK()) {
    return false;
  }
  // Evaluate only inside the new initial parameter context. A symbolic tree
  // may legitimately omit guards implied by that context.
  for (int value = 0; value <= 2; ++value) {
    if (keep_upper_parameters ? value < 1 : value > 0) {
      continue;
    }
    std::vector<Coefficient> values(5);
    values.at(p.id()) = value;
    std::array<Coefficient, 3> answer = {{0, 0, 0}};
    const int expected = value >= 1 ? value : 2 - value;
    if (!evaluate_tree(loaded.optimizing_solution(), values, answer) ||
        answer[0] != expected || answer[1] != 0 || answer[2] != 0) {
      return false;
    }
  }
  // The first refinement can leave a guarded unary decision. Restrict the
  // context once more so the guard is genuinely redundant and its child is
  // merged upward. This also tests backlinks when guard preservation is on.
  const int fixed_parameter = keep_upper_parameters ? 2 : 0;
  loaded.add_constraint(p == fixed_parameter);
  if (loaded.solve() != OPTIMIZED_PIP_PROBLEM || !loaded.OK()) {
    return false;
  }
  std::vector<Coefficient> values(5);
  values.at(p.id()) = fixed_parameter;
  std::array<Coefficient, 3> answer = {{0, 0, 0}};
  return evaluate_tree(loaded.optimizing_solution(), values, answer) &&
         answer[0] == 2 && answer[1] == 0 && answer[2] == 0;
}

/*!
  \brief Check loaded binary decision refines to increasing piece.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
loaded_binary_decision_refines_to_increasing_piece() {
  return check_loaded_decision_parent_links(true);
}

/*!
  \brief Check loaded binary decision refines to decreasing piece.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
loaded_binary_decision_refines_to_decreasing_piece() {
  return check_loaded_decision_parent_links(false);
}

/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
struct Scalar_Row {
  std::array<int, 5> coefficients;
  int constant;
  bool equality;
};

// Every variable is explicitly in [0,3]. The scalar predicate below exhausts
// every possible integer assignment without consulting a PPL expression.
/*!
 * @verifies PPL-SPEC-001466
 * @verifies PPL-SPEC-001483
 * @verifies PPL-SPEC-001489
 * @verifies PPL-SPEC-001490
 * @verifies PPL-SPEC-001491
 * @verifies PPL-SPEC-001496
 * @verifies PPL-SPEC-001503
 */
bool
check_bounded_sparse_models(unsigned coefficient_radius,
                            unsigned constant_radius) {
  unsigned state = 391827U;
  const auto next = [&]() {
    state = state * 1664525U + 1013904223U;
    return state >> 16;
  };
  unsigned checked_cells = 0, feasible_cells = 0, infeasible_cells = 0;
  const Variable p(3), q(4);
  for (unsigned model = 0; model != 128; ++model) {
    std::array<Scalar_Row, 4> scalar_rows;
    Constraint_System constraints;
    for (dimension_type i = 0; i != 5; ++i) {
      constraints.insert(Variable(i) >= 0);
      constraints.insert(Variable(i) <= 3);
    }
    for (unsigned index = 0; index != scalar_rows.size(); ++index) {
      Scalar_Row& row = scalar_rows[index];
      Linear_Expression expression;
      for (dimension_type i = 0; i != 5; ++i) {
        row.coefficients[i] = int(next() % (2 * coefficient_radius + 1)) -
                              int(coefficient_radius);
      }
      // Exclude extra parameter-only context rows: the complete context
      // for interpreting the symbolic tree is exactly [0,3]^2.
      if (row.coefficients[0] == 0 && row.coefficients[1] == 0 &&
          row.coefficients[2] == 0) {
        row.coefficients[index % 3] = 1;
      }
      row.constant =
        int(next() % (2 * constant_radius + 1)) - int(constant_radius);
      row.equality = model % 4 == 0 && index == 3;
      expression.set_inhomogeneous_term(Coefficient(row.constant));
      for (dimension_type i = 0; i != 5; ++i) {
        expression += row.coefficients[i] * Variable(i);
      }
      constraints.insert(row.equality ? expression == 0 : expression >= 0);
    }
    std::array<std::array<Coefficient, 3>, 16> expected;
    std::array<bool, 16> feasible{};
    for (int pv = 0; pv != 4; ++pv) {
      for (int qv = 0; qv != 4; ++qv) {
        const unsigned cell = 4 * pv + qv;
        for (int xv = 0; xv != 4 && !feasible[cell]; ++xv) {
          for (int yv = 0; yv != 4 && !feasible[cell]; ++yv) {
            for (int zv = 0; zv != 4; ++zv) {
              const std::array<int, 5> tuple{{xv, yv, zv, pv, qv}};
              bool admitted = true;
              for (const Scalar_Row& row : scalar_rows) {
                int value = row.constant;
                for (unsigned i = 0; i != tuple.size(); ++i) {
                  value += row.coefficients[i] * tuple[i];
                }
                admitted &= row.equality ? value == 0 : value >= 0;
              }
              if (admitted) {
                feasible[cell] = true;
                expected[cell] = {{xv, yv, zv}};
                break;
              }
            }
          }
        }
      }
    }
    for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                               PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                               PIP_Problem::CUTTING_STRATEGY_ALL}) {
      for (const auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                               PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
        PIP_Problem problem(5, constraints.begin(), constraints.end(),
                            Variables_Set(p, q));
        problem.set_control_parameter(cutting);
        problem.set_control_parameter(pivot);
        nout << "coefficient radius=" << coefficient_radius
             << " sparse model=" << model << " cutting=" << cutting
             << " pivot=" << pivot << std::endl;
        const PIP_Tree tree = problem.optimizing_solution();
        if (!problem.OK() || (tree != nullptr && !tree->OK())) {
          return false;
        }
        bool any_feasible = false;
        for (int pv = 0; pv != 4; ++pv) {
          for (int qv = 0; qv != 4; ++qv) {
            const unsigned cell = 4 * pv + qv;
            std::vector<Coefficient> values(5);
            values[p.id()] = pv;
            values[q.id()] = qv;
            std::array<Coefficient, 3> actual{{0, 0, 0}};
            const bool found = evaluate_tree(tree, values, actual);
            if (found != feasible[cell] ||
                (found && actual != expected[cell])) {
              nout << "coefficient radius=" << coefficient_radius
                   << " sparse model=" << model << " cutting=" << cutting
                   << " pivot=" << pivot << " p,q=" << pv << ',' << qv
                   << '\n';
              return false;
            }
            any_feasible |= found;
            feasible_cells += found ? 1U : 0U;
            infeasible_cells += found ? 0U : 1U;
            ++checked_cells;
          }
        }
        if (problem.is_satisfiable() != any_feasible ||
            (problem.solve() == OPTIMIZED_PIP_PROBLEM) != any_feasible) {
          return false;
        }
      }
    }
  }
  nout << "bounded sparse oracle cells=" << checked_cells
       << " feasible=" << feasible_cells << " infeasible=" << infeasible_cells
       << '\n';
  return checked_cells == 128 * 6 * 16 && feasible_cells != 0 &&
         infeasible_cells != 0;
}

/*! @verifies PPL-SPEC-001483
    @verifies PPL-SPEC-001491
    @verifies PPL-SPEC-001496 */
bool
bounded_sparse_models_match_exhaustive_lexicographic_answers() {
  return check_bounded_sparse_models(1, 2);
}

#ifdef PPL_GMP_INTEGERS
// These small input coefficients can still produce intermediates beyond
// 64 bits. Keep the wider matrix for unbounded arithmetic as well as the
// common matrix checked under every supported coefficient profile.
/*! @verifies PPL-SPEC-001483
    @verifies PPL-SPEC-001491
    @verifies PPL-SPEC-001496 */
bool
unbounded_sparse_models_match_exhaustive_lexicographic_answers() {
  return check_bounded_sparse_models(3, 4);
}
#endif // PPL_GMP_INTEGERS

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
DO_TEST(incremental_quotient_guards_match_all_bounded_parameter_cells);
DO_TEST(surviving_increasing_piece_retains_parameter_guard);
DO_TEST(surviving_decreasing_piece_retains_complement_guard);
DO_TEST(central_integer_cell_retains_both_piecewise_guards);
DO_TEST(loaded_binary_decision_refines_to_increasing_piece);
DO_TEST(loaded_binary_decision_refines_to_decreasing_piece);
DO_TEST(bounded_sparse_models_match_exhaustive_lexicographic_answers);
#ifdef PPL_GMP_INTEGERS
DO_TEST(unbounded_sparse_models_match_exhaustive_lexicographic_answers);
#endif // PPL_GMP_INTEGERS
END_MAIN
