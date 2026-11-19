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
site: https://bugseng.com/ppl . */

#ifndef PPL_TEST_PIP_ORACLE_HH
#define PPL_TEST_PIP_ORACLE_HH 1

#include "ppl_test.hh"
#include <ranges>
#include <stdexcept>
#include <vector>

namespace PIP_Test_Oracle {
using namespace Parma_Polyhedra_Library;

// Tree expressions and artificial parameters may have working values beyond
// the library coefficient range. Keep the independent mathematical evaluator
// in GMP throughout, including floor division and branch predicates.
/* @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
inline mpz_class
affine_value(const Linear_Expression& expression,
             const std::vector<mpz_class>& values,
             dimension_type original_dimension,
             const Variables_Set& original_parameters) {
  mpz_class result;
  assign_r(result, expression.inhomogeneous_term(), ROUND_NOT_NEEDED);
  mpz_class coefficient;
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    if (*i == 0) continue;
    const dimension_type id = i.variable().id();
    if (id < original_dimension && !original_parameters.count(id))
      throw std::runtime_error("unknown in a parametric solution expression");
    assign_r(coefficient, *i, ROUND_NOT_NEEDED);
    result += coefficient * values.at(id);
  }
  return result;
}

/* @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
inline bool
evaluate_exact(const PIP_Tree_Node* node, std::vector<mpz_class> values,
                const Variables_Set& original_parameters,
                const std::vector<Variable>& unknowns,
                std::vector<mpz_class>& answer,
                dimension_type original_dimension) {
  if (node == nullptr) return false;
  for (auto& parameter :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    const mpz_class numerator
      = affine_value(parameter, values, original_dimension,
                     original_parameters);
    if (parameter.denominator() <= 0)
      throw std::runtime_error("nonpositive artificial denominator");
    mpz_class denominator, quotient;
    assign_r(denominator, parameter.denominator(), ROUND_NOT_NEEDED);
    mpz_fdiv_q(quotient.get_mpz_t(), numerator.get_mpz_t(),
                denominator.get_mpz_t());
    values.push_back(quotient);
  }
  bool guard = true;
  for (const Constraint& constraint : node->constraints()) {
    const mpz_class value
      = affine_value(Linear_Expression(constraint.expression()), values,
                     original_dimension, original_parameters);
    if (constraint.is_equality() ? value != 0
        : constraint.is_strict_inequality() ? value <= 0 : value < 0) {
      guard = false;
      break;
    }
  }
  if (const auto* decision = node->as_decision())
    return evaluate_exact(decision->child_node(guard), values,
                           original_parameters, unknowns, answer,
                           original_dimension);
  const auto* solution = node->as_solution();
  if (!guard || solution == nullptr) return false;
  answer.clear();
  for (const Variable variable : unknowns)
    answer.push_back(affine_value(solution->parametric_values(variable), values,
                                  original_dimension, original_parameters));
  return true;
}

// Retain the coefficient-answer interface where the requested results fit;
// callers can also request GMP answers without imposing that extra range.
/* @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
template <typename Answer>
inline bool
evaluate(const PIP_Tree_Node* node, std::vector<Coefficient> original_values,
         const Variables_Set& original_parameters,
         const std::vector<Variable>& unknowns,
         std::vector<Answer>& answer, dimension_type original_dimension) {
  std::vector<mpz_class> values(original_values.size());
  for (dimension_type i = 0; i < original_values.size(); ++i)
    assign_r(values[i], original_values[i], ROUND_NOT_NEEDED);
  std::vector<mpz_class> exact_answer;
  if (!evaluate_exact(node, values, original_parameters, unknowns,
                       exact_answer, original_dimension)) return false;
  answer.clear();
  for (const mpz_class& integer : exact_answer) {
    Answer value;
    assign_r(value, integer, ROUND_NOT_NEEDED);
    answer.push_back(value);
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001487
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
template <typename Answer>
inline bool
evaluate(const PIP_Tree_Node* node, std::vector<Coefficient> original_values,
         const Variables_Set& original_parameters,
         const std::vector<Variable>& unknowns,
         std::vector<Answer>& answer) {
  const dimension_type dim = original_values.size();
  return evaluate(node, original_values, original_parameters, unknowns,
                  answer, dim);
}

// All standard integer cut strategies and both pivot choices, with both
// input row representations and both insertion orders.
/*!
  @verifies PPL-SPEC-001489
*/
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
