/* Test malformed values in authentic serialized PIP solution trees.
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
#include <sstream>
#include <string>
#include <vector>

namespace {

/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
enum class Model {
  CEILING,
  DIFFERENCE,
  RESIDUE
};
/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
enum class Field {
  TRUE_CHILD,
  FALSE_CHILD,
  BASIS,
  SIGN,
  CACHE
};

/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
PIP_Problem
make_problem(Model model) {
  const Variable x(0), y(1), p(2), q(3);
  Constraint_System rows;
  for (const Variable v : {x, y}) {
    rows.insert(v <= 6);
  }
  for (const Variable v : {p, q}) {
    rows.insert(v <= 4);
  }
  if (model == Model::CEILING) {
    rows.insert(2 * x >= p);
    rows.insert(y == q + 1);
  } else if (model == Model::DIFFERENCE) {
    rows.insert(x >= p - q);
    rows.insert(y >= q - p);
  } else {
    rows.insert(2 * x + y == p);
    rows.insert(y <= 1);
  }
  return PIP_Problem(4, rows.begin(), rows.end(), Variables_Set(p, q));
}

/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
Coefficient
evaluate(const Linear_Expression& e, const std::vector<Coefficient>& values) {
  Coefficient answer = e.inhomogeneous_term();
  for (auto i = e.begin(), end = e.end(); i != end; ++i) {
    answer += *i * values.at(i.variable().id());
  }
  return answer;
}

/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
bool
answer_at(const PIP_Tree_Node* node, std::vector<Coefficient> values,
          std::array<Coefficient, 2>& answer) {
  if (node == nullptr) {
    return false;
  }
  for (auto& parameter :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    const Coefficient n = evaluate(parameter, values);
    const Coefficient& d = parameter.denominator();
    if (d <= 0) {
      return false;
    }
    Coefficient quotient = n / d;
    if (n < 0 && n % d != 0) {
      --quotient;
    }
    values.push_back(quotient);
  }
  bool guard = true;
  for (const Constraint& c : node->constraints()) {
    const Coefficient v = evaluate(Linear_Expression(c.expression()), values);
    if (c.is_equality()            ? v != 0
        : c.is_strict_inequality() ? v <= 0
                                   : v < 0) {
      guard = false;
      break;
    }
  }
  if (const auto* decision = node->as_decision()) {
    return answer_at(decision->child_node(guard), values, answer);
  }
  const auto* solution = node->as_solution();
  if (!guard || solution == nullptr) {
    return false;
  }
  answer = {{evaluate(solution->parametric_values(Variable(0)), values),
             evaluate(solution->parametric_values(Variable(1)), values)}};
  return true;
}

// These formulas follow directly from nonnegative integrality: ceiling,
// positive/negative parts of p-q, and quotient/remainder on division by2.
// All25 parameter cells are in the explicit [0,4]^2 initial context.
/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
bool
literal_solution(PIP_Problem& problem, Model model) {
  if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK()) {
    return false;
  }
  const PIP_Tree tree = problem.optimizing_solution();
  if (tree == nullptr || !tree->OK()) {
    return false;
  }
  for (int p = 0; p <= 4; ++p) {
    for (int q = 0; q <= 4; ++q) {
      std::vector<Coefficient> values(4);
      values[2] = p;
      values[3] = q;
      std::array<Coefficient, 2> answer = {{0, 0}};
      const std::array<Coefficient, 2> expected =
        model == Model::CEILING
          ? std::array<Coefficient, 2>{{(p + 1) / 2, q + 1}}
        : model == Model::DIFFERENCE
          ? std::array<Coefficient, 2>{{p > q ? p - q : 0, q > p ? q - p : 0}}
          : std::array<Coefficient, 2>{{p / 2, p % 2}};
      if (!answer_at(tree, values, answer) || answer != expected) {
        return false;
      }
    }
  }
  // Borrowed tree views above are not retained across any owner mutation.
  return true;
}

/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
std::vector<std::string>
tokens(const std::string& text) {
  std::istringstream in(text);
  std::vector<std::string> result;
  for (std::string token; in >> token;) {
    result.push_back(token);
  }
  return result;
}

/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
std::string
text(const std::vector<std::string>& input) {
  std::string result;
  for (const auto& token : input) {
    result += token + " ";
  }
  return result;
}

/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
std::string
dump(const PIP_Problem& problem) {
  std::ostringstream out;
  problem.ascii_dump(out);
  return out.str();
}

/* @verifies PPL-SPEC-001494
   @verifies PPL-SPEC-001502 */
bool
reject_values(Field field) {
  std::size_t rejected_count = 0;
  for (const Model model :
       {Model::CEILING, Model::DIFFERENCE, Model::RESIDUE}) {
    PIP_Problem original = make_problem(model);
    if (original.solve() != OPTIMIZED_PIP_PROBLEM || !original.OK()) {
      return false;
    }
    // Both authentic cache histories are serialized: untouched and queried.
    for (unsigned history = 0; history != 2; ++history) {
      if (history != 0 && !literal_solution(original, model)) {
        return false;
      }
      const std::string valid = dump(original);
      PIP_Problem restored;
      std::istringstream control(valid + " frame_end");
      std::string suffix;
      if (!restored.ascii_load(control) || !restored.OK() ||
          !(control >> suffix) || suffix != "frame_end" ||
          !literal_solution(restored, model)) {
        return false;
      }
      const auto input = tokens(valid);
      const char* key = field == Field::TRUE_CHILD    ? "true_child:"
                        : field == Field::FALSE_CHILD ? "false_child:"
                        : field == Field::BASIS       ? "basis"
                        : field == Field::SIGN        ? "sign"
                                                      : "solution_valid";
      for (std::size_t i = 0; i + 1 < input.size(); ++i) {
        if (input[i] != key) {
          continue;
        }
        std::size_t first = i + 1, count = 1;
        if (field == Field::BASIS || field == Field::SIGN) {
          std::istringstream size(input.at(first));
          if (!(size >> count) || count > input.size() - first - 1) {
            return false;
          }
          ++first;
        }
        for (std::size_t j = 0; j != count; ++j) {
          auto malformed = input;
          malformed.at(first + j) = "NOT_A_VALID_VALUE";
          std::istringstream broken(text(malformed));
          PIP_Problem rejected;
          if (rejected.ascii_load(broken)) {
            return false;
          }
          // Rejection need not preserve the partial destination. Destroy it.
          ++rejected_count;
        }
      }
    }
  }
  nout << "Rejected " << rejected_count
       << " malformed authentic field values.\n";
  return rejected_count != 0;
}

/*!
  \brief Check pip unknown true child kinds are rejected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001502
*/
bool
pip_unknown_true_child_kinds_are_rejected() {
  return reject_values(Field::TRUE_CHILD);
}

/*!
  \brief Check pip unknown false child kinds are rejected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001502
*/
bool
pip_unknown_false_child_kinds_are_rejected() {
  return reject_values(Field::FALSE_CHILD);
}

/*!
  \brief Check pip nonboolean basis entries are rejected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001502
*/
bool
pip_nonboolean_basis_entries_are_rejected() {
  return reject_values(Field::BASIS);
}

/*!
  \brief Check pip unknown row signs are rejected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001502
*/
bool
pip_unknown_row_signs_are_rejected() {
  return reject_values(Field::SIGN);
}

/*!
  \brief Check pip nonboolean solution cache flags are rejected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001502
*/
bool
pip_nonboolean_solution_cache_flags_are_rejected() {
  return reject_values(Field::CACHE);
}
} // namespace

BEGIN_MAIN
DO_TEST(pip_unknown_true_child_kinds_are_rejected);
DO_TEST(pip_unknown_false_child_kinds_are_rejected);
DO_TEST(pip_nonboolean_basis_entries_are_rejected);
DO_TEST(pip_unknown_row_signs_are_rejected);
DO_TEST(pip_nonboolean_solution_cache_flags_are_rejected);
END_MAIN
