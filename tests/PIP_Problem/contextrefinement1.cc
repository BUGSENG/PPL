/* Test incremental PIP contexts with local artificial parameters.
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
#include <algorithm>
#include <optional>
#include <ranges>

#include <array>
#include <stdexcept>
#include <vector>

namespace {

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489 */
enum class History {
  UPPER_HALF,
  LOWER_HALF,
  IMPLIED_ROWS
};

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489 */
Constraint_System
initial_rows() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  Constraint_System rows;
  for (const Variable variable : {x, y, z, p, q}) {
    rows.insert(variable >= 0);
    rows.insert(variable <= 6);
  }
  rows.insert(x + y + z <= 10);
  rows.insert(3 * x - y >= p - q + 1);
  rows.insert(2 * y + z >= p + q);
  rows.insert(x + z <= q + 3);
  return rows;
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489 */
Constraint
pending_row(History history, int stage) {
  const Variable p(3), q(4);
  if (history == History::UPPER_HALF) {
    return stage == 1 ? p <= q : stage == 2 ? p + q >= 4 : p >= q;
  }
  if (history == History::LOWER_HALF) {
    return stage == 1 ? p >= q : stage == 2 ? p + q <= 6 : p <= 4;
  }
  return stage == 1 ? p + q <= 12 : stage == 2 ? p <= 6 : 2 * p + q <= 12;
}

// These scalar predicates are independent of Constraint encoding and PIP.
// Every parameter and unknown is explicitly bounded in [0,6].
/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489 */
bool
in_context(History history, int stage, int p, int q) {
  if (history == History::UPPER_HALF) {
    return (stage < 1 || p <= q) && (stage < 2 || p + q >= 4) &&
           (stage < 3 || p >= q);
  }
  if (history == History::LOWER_HALF) {
    return (stage < 1 || p >= q) && (stage < 2 || p + q <= 6) &&
           (stage < 3 || p <= 4);
  }
  return (stage < 1 || p + q <= 12) && (stage < 2 || p <= 6) &&
         (stage < 3 || 2 * p + q <= 12);
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489 */
bool
admitted(int x, int y, int z, int p, int q) {
  return x + y + z <= 10 && 3 * x - y >= p - q + 1 && 2 * y + z >= p + q &&
         x + z <= q + 3;
}

/*!
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
Coefficient
value(const Linear_Expression& expression,
      const std::vector<Coefficient>& parameters) {
  Coefficient result = expression.inhomogeneous_term();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    result += *i * parameters.at(i.variable().id());
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
bool
tree_value(const PIP_Tree_Node* node, std::vector<Coefficient> parameters,
           std::array<Coefficient, 3>& answer) {
  if (node == nullptr) {
    return false;
  }
  for (auto& entry :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    const Coefficient numerator = value(entry, parameters);
    const Coefficient& denominator = entry.denominator();
    if (denominator <= 0) {
      throw std::runtime_error(
        "nonpositive artificial parameter denominator");
    }
    Coefficient quotient = numerator / denominator;
    if (numerator < 0 && numerator % denominator != 0) {
      --quotient;
    }
    parameters.push_back(quotient);
  }
  bool guard = true;
  for (const Constraint& constraint : node->constraints()) {
    const Coefficient evaluated =
      value(Linear_Expression(constraint.expression()), parameters);
    if (constraint.is_equality()            ? evaluated != 0
        : constraint.is_strict_inequality() ? evaluated <= 0
                                            : evaluated < 0) {
      guard = false;
      break;
    }
  }
  if (const PIP_Decision_Node* decision = node->as_decision()) {
    return tree_value(decision->child_node(guard), parameters, answer);
  }
  if (!guard) {
    return false;
  }
  const PIP_Solution_Node* solution = node->as_solution();
  if (solution == nullptr) {
    throw std::runtime_error("unknown PIP node kind");
  }
  for (std::size_t i = 0; i != answer.size(); ++i) {
    answer.at(i) =
      value(solution->parametric_values(Variable(i)), parameters);
  }
  return true;
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489 */
bool
compare_with_fresh_and_literal(PIP_Problem& incremental,
                               const Constraint_System& rows, History history,
                               int stage,
                               PIP_Problem::Control_Parameter_Value cutting,
                               PIP_Problem::Control_Parameter_Value pivot) {
  const Variable p(3), q(4);
  const Variables_Set parameters(p, q);
  PIP_Problem fresh(5, rows.begin(), rows.end(), parameters);
  fresh.set_control_parameter(cutting);
  fresh.set_control_parameter(pivot);
  // Tree views are borrowed from the still-live PIP_Problem objects.
  // No pointer is retained across the subsequent incremental mutation.
  const PIP_Tree cached_tree = incremental.optimizing_solution();
  const PIP_Tree fresh_tree = fresh.optimizing_solution();
  if (cached_tree == nullptr || fresh_tree == nullptr || !incremental.OK() ||
      !fresh.OK() || !cached_tree->OK() || !fresh_tree->OK()) {
    return false;
  }
  unsigned feasible_pairs = 0;
  for (int pv = 0; pv <= 6; ++pv) {
    for (int qv = 0; qv <= 6; ++qv) {
      if (!in_context(history, stage, pv, qv)) {
        // The symbolic trees may omit their initial context. Fix public
        // copies instead of querying a tree outside that context.
        PIP_Problem fixed_cached(incremental), fixed_fresh(fresh);
        for (PIP_Problem* fixed : {&fixed_cached, &fixed_fresh}) {
          fixed->add_constraint(p == pv);
          fixed->add_constraint(q == qv);
          if (fixed->solve() != UNFEASIBLE_PIP_PROBLEM ||
              fixed->solution() != nullptr || !fixed->OK()) {
            return false;
          }
        }
        continue;
      }
      bool expected_feasible = false;
      std::array<Coefficient, 3> expected = {{0, 0, 0}};
      for (int x = 0; x <= 6 && !expected_feasible; ++x) {
        for (int y = 0; y <= 6 && !expected_feasible; ++y) {
          for (int z = 0; z <= 6; ++z) {
            if (admitted(x, y, z, pv, qv)) {
              expected_feasible = true;
              expected = {{x, y, z}};
              break;
            }
          }
        }
      }
      std::vector<Coefficient> input(5);
      input.at(p.id()) = pv;
      input.at(q.id()) = qv;
      std::array<Coefficient, 3> cached_answer = {{0, 0, 0}};
      std::array<Coefficient, 3> fresh_answer = {{0, 0, 0}};
      const bool cached_feasible =
        tree_value(cached_tree, input, cached_answer);
      const bool fresh_feasible = tree_value(fresh_tree, input, fresh_answer);
      if (cached_feasible != expected_feasible ||
          fresh_feasible != expected_feasible ||
          (expected_feasible &&
           (cached_answer != expected || fresh_answer != expected))) {
        nout << "history=" << static_cast<int>(history) << " stage=" << stage
             << " p=" << pv << " q=" << qv
             << " expected=" << expected_feasible
             << " cached=" << cached_feasible << " fresh=" << fresh_feasible
             << std::endl;
        return false;
      }
      feasible_pairs += expected_feasible ? 1U : 0U;
    }
  }
  const std::array<std::array<unsigned, 4>, 3> expected_counts = {
    {{{48, 28, 22, 5}}, {{48, 27, 15, 13}}, {{48, 48, 48, 36}}}};
  nout << "history=" << static_cast<int>(history) << " stage=" << stage
       << " feasible parameter pairs=" << feasible_pairs << std::endl;
  return feasible_pairs ==
           expected_counts.at(static_cast<std::size_t>(history))
             .at(static_cast<std::size_t>(stage)) &&
         incremental.space_dimension() == 5 &&
         incremental.parameter_space_dimensions() == parameters &&
         incremental.get_control_parameter(PIP_Problem::CUTTING_STRATEGY) ==
           cutting &&
         incremental.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY) ==
           pivot &&
         incremental.OK();
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489 */
bool
check_history(History history) {
  const Variable p(3), q(4);
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (const auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                             PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      Constraint_System rows = initial_rows();
      PIP_Problem incremental(5, rows.begin(), rows.end(),
                              Variables_Set(p, q));
      incremental.set_control_parameter(cutting);
      incremental.set_control_parameter(pivot);
      for (int stage = 0; stage != 4; ++stage) {
        if (stage != 0) {
          const Constraint cut = pending_row(history, stage);
          rows.insert(cut);
          incremental.add_constraint(cut);
        }
        if (!compare_with_fresh_and_literal(incremental, rows, history, stage,
                                            cutting, pivot)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check pending parameter halfspaces preserve floor guard regions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
bool
pending_parameter_halfspaces_preserve_floor_guard_regions() {
  return check_history(History::UPPER_HALF);
}

/*!
  \brief Check pending opposite parameter context preserves floor regions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
bool
pending_opposite_parameter_context_preserves_floor_regions() {
  return check_history(History::LOWER_HALF);
}

/*!
  \brief Check implied pending parameter rows preserve nonredundant guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
bool
implied_pending_parameter_rows_preserve_nonredundant_guards() {
  return check_history(History::IMPLIED_ROWS);
}


/*! @verifies PPL-SPEC-001488
    @verifies PPL-SPEC-001489 */
bool
parameter_context_suffixes_preserve_strict_equalities_and_literal_optima() {
  const Variable x(0), y(1), z(2), p(3), q(4), r(7);
  Variables_Set parameters;
  for (const auto variable : {p, q, r}) {
    parameters.insert(variable);
  }
  for (auto storage : {DENSE, SPARSE}) {
    for (bool warm : {false, true}) {
      Constraint_System rows(storage);
      rows.set_space_dimension(8);
      rows.insert(x >= p);
      rows.insert(x <= p + 1);
      rows.insert(y == 0);
      rows.insert(z == 0);
      for (const auto variable : {p, q, r}) {
        rows.insert(variable >= 0);
        rows.insert(variable <= 3);
      }
      PIP_Problem problem(8, rows.begin(), rows.end(), parameters);
      if (warm) {
        problem.optimizing_solution();
      }
      Constraint_System pending(storage);
      pending.set_space_dimension(8);
      pending.insert(p == q);
      pending.insert(q > 0);
      problem.add_constraints(pending);
      for (int pv = 0; pv <= 3; ++pv) {
        for (int qv = 0; qv <= 3; ++qv) {
          for (int rv = 0; rv <= 3; ++rv) {
            PIP_Problem fixed(problem);
            fixed.add_constraint(p == pv);
            fixed.add_constraint(q == qv);
            fixed.add_constraint(r == rv);
            const bool admitted = pv == qv && qv > 0;
            const auto status = fixed.solve();
            if (!fixed.OK() || (status == OPTIMIZED_PIP_PROBLEM) != admitted) {
              return false;
            }
            if (!admitted) {
              if (fixed.solution() != nullptr) {
                return false;
              }
              continue;
            }
            std::vector<Coefficient> input(8);
            input[p.id()] = pv;
            input[q.id()] = qv;
            input[r.id()] = rv;
            std::array<Coefficient, 3> answer = {{0, 0, 0}};
            if (!tree_value(fixed.optimizing_solution(), input, answer)
                || answer != std::array<Coefficient, 3>{{pv, 0, 0}}) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  \brief Check two refinements of a solved model against exact optima.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
bool
appended_decision_rows_rebuild_the_retained_solution() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  const Variables_Set parameters(p, q);
  std::vector<Constraint> rows{
    3 * z <= 8, x - 3 * y + 2 * z + p >= 8,
    x - 2 * y - 3 * z - 2 * p - 3 * q >= -7,
  };
  PIP_Problem refined(5, rows.begin(), rows.end(), parameters);
  if (refined.solve() != OPTIMIZED_PIP_PROBLEM) {
    return false;
  }

  for (const int minimum_y : {0, 1}) {
    rows.push_back(minimum_y == 0 ? 3 * y + 2 * z - 2 * p - q == 2 : y >= 1);
    refined.add_constraint(rows.back());
    PIP_Problem fresh(5, rows.begin(), rows.end(), parameters);
    const PIP_Tree refined_tree = refined.optimizing_solution();
    const PIP_Tree fresh_tree = fresh.optimizing_solution();
    if (!refined_tree || !fresh_tree || !refined.OK() || !refined_tree->OK()
        || refined.optimizing_solution() != refined_tree) {
      return false;
    }
    for (int pv = 0; pv <= 7; ++pv) {
      for (int qv = 0; qv <= 7; ++qv) {
        std::optional<std::array<Coefficient, 3>> expected;
        const int rhs = 2 * pv + qv + 2;
        // The appended equality bounds y, and an original row bounds z.
        // For each pair, the other two rows give the least admissible x.
        for (int yv = minimum_y; 3 * yv <= rhs; ++yv) {
          for (int zv = 0; zv <= 2; ++zv) {
            if (3 * yv + 2 * zv == rhs) {
              const int xv = std::max({0, 8 + 3 * yv - 2 * zv - pv,
                                       -7 + 2 * yv + 3 * zv + 2 * pv + 3 * qv});
              const std::array<Coefficient, 3> candidate{{xv, yv, zv}};
              if (!expected || candidate < *expected) {
                expected = candidate;
              }
            }
          }
        }
        const std::vector<Coefficient> input{0, 0, 0, pv, qv};
        for (const PIP_Tree tree : {refined_tree, fresh_tree}) {
          std::array<Coefficient, 3> answer;
          if (tree_value(tree, input, answer) != expected.has_value()
              || (expected && answer != *expected)) {
            nout << "PIP refinement with minimum y=" << minimum_y
                 << " p=" << pv << " q=" << qv << " differs from the exact optimum\n";
            return false;
          }
        }
      }
    }
  }

  refined.add_constraint(p <= -1);
  if (refined.solve() != UNFEASIBLE_PIP_PROBLEM || !refined.OK()) {
    return false;
  }
  // A failed context check must preserve the processed decision dimensions.
  try {
    refined.add_to_parameter_space_dimensions(Variables_Set(x));
  }
  catch (const std::invalid_argument&) {
    return refined.solution() == nullptr;
  }
  return false;
}

} // namespace

BEGIN_MAIN
DO_TEST(pending_parameter_halfspaces_preserve_floor_guard_regions);
DO_TEST(pending_opposite_parameter_context_preserves_floor_regions);
DO_TEST(implied_pending_parameter_rows_preserve_nonredundant_guards);
  DO_TEST(parameter_context_suffixes_preserve_strict_equalities_and_literal_optima);
  DO_TEST(appended_decision_rows_rebuild_the_retained_solution);
END_MAIN
