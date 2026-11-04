/* Public-tree integer solution evaluator for PIP regression tests.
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

#ifndef PPL_TEST_PIP_ORACLE_HH
#define PPL_TEST_PIP_ORACLE_HH 1

#include "ppl_test.hh"
#include <stdexcept>
#include <vector>

namespace PIP_Test_Oracle {
using namespace Parma_Polyhedra_Library;

inline Coefficient
affine_value(const Linear_Expression& expression,
             const std::vector<Coefficient>& values,
             dimension_type original_dimension,
             const Variables_Set& original_parameters) {
  Coefficient result = expression.inhomogeneous_term();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    if (*i == 0) {
      continue;
    }
    const dimension_type id = i.variable().id();
    if (id < original_dimension && !original_parameters.count(id)) {
      throw std::runtime_error("unknown in a parametric solution expression");
    }
    result += *i * values.at(id);
  }
  return result;
}

// Evaluate the public mathematical tree, independently of tableau storage,
// pivot maps, branch shape and artificial-parameter numbering along the path.
inline bool
evaluate(const PIP_Tree_Node* node, std::vector<Coefficient> values,
         const Variables_Set& original_parameters,
         const std::vector<Variable>& unknowns,
         std::vector<Coefficient>& answer,
         dimension_type original_dimension) {
  if (node == nullptr) {
    return false;
  }
  for (auto i = node->art_parameter_begin(), end = node->art_parameter_end();
       i != end; ++i) {
    const Coefficient numerator
      = affine_value(*i, values, original_dimension, original_parameters);
    const Coefficient& denominator = i->denominator();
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
      = affine_value(Linear_Expression(constraint.expression()), values,
                     original_dimension, original_parameters);
    if (constraint.is_equality() ? value != 0
        : constraint.is_strict_inequality() ? value <= 0 : value < 0) {
      guard = false;
      break;
    }
  }
  if (const auto* decision = node->as_decision()) {
    return evaluate(decision->child_node(guard), values, original_parameters,
                    unknowns, answer, original_dimension);
  }
  const auto* solution = node->as_solution();
  if (!guard || solution == nullptr) {
    return false;
  }
  answer.clear();
  for (const Variable variable : unknowns) {
    answer.push_back(affine_value(solution->parametric_values(variable), values,
                                  original_dimension, original_parameters));
  }
  return true;
}

inline bool
evaluate(const PIP_Tree_Node* node, std::vector<Coefficient> original_values,
         const Variables_Set& original_parameters,
         const std::vector<Variable>& unknowns,
         std::vector<Coefficient>& answer) {
  const dimension_type dim = original_values.size();
  return evaluate(node, original_values, original_parameters, unknowns,
                  answer, dim);
}

// All standard integer cut strategies and both pivot choices, with both
// input row representations and both insertion orders.
template <typename Test>
inline bool
for_all_modes(Test test) {
  for (auto storage : {DENSE, SPARSE}) {
    for (bool reverse : {false, true}) {
      for (auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                           PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                           PIP_Problem::CUTTING_STRATEGY_ALL}) {
        for (auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                           PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
          if (!test(storage, reverse, cutting, pivot)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

} // namespace PIP_Test_Oracle
#endif
