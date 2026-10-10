/* Test the PIP_Problem class.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
#include <vector>
#include <stdexcept>
#include <initializer_list>

namespace {

bool
test01() {
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);

  PIP_Problem pip;
  pip.add_space_dimensions_and_embed(2, 0);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);

  pip.add_constraints(cs);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (!ok)
    return ok;

  {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
    nout << endl;
  }

  pip.add_space_dimensions_and_embed(0, 2);
  pip.add_constraint(j <= m);
  pip.add_constraint(i <= n);

  ok &= (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }
  return ok;
}

bool
test02() {
  // NOTE_ changing the order of insertion of variables.
  Variable i(0);
  Variable n(1);
  Variable j(2);
  Variable m(3);

  PIP_Problem pip;
  pip.add_space_dimensions_and_embed(1, 1);

  Constraint_System cs;
  pip.add_constraint(i <= n);

  pip.add_constraints(cs);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (!ok)
    return ok;

  {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
    nout << endl;
  }

  pip.add_space_dimensions_and_embed(1, 1);
  pip.add_constraint(3*j >= -2*i+8);
  pip.add_constraint(j <= 4*i - 4);
  pip.add_constraint(j <= m);

  ok &= (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }
  return ok;
}

bool
test03() {
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);

  PIP_Problem pip;
  pip.add_space_dimensions_and_embed(2, 2);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  pip.add_constraint(j <= m);
  pip.add_constraint(i <= n);

  pip.add_constraints(cs);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (!ok)
    return ok;

  {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
    nout << endl;
  }

  Variable k(4);
  Variable p(5);
  pip.add_space_dimensions_and_embed(1, 1);
  pip.add_constraint(k <= i + p);
  pip.add_constraint(p <= n + 2);

  ok &= (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }
  return ok;
}

bool
test04() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A == B);
  cs.insert(A == -1);

  PIP_Problem pip(2);
  pip.add_constraints(cs);

  bool ok = !pip.is_satisfiable();

  return ok;
}


Coefficient
history_expression_value(const Linear_Expression& expression,
                         const std::vector<Coefficient>& values) {
  Coefficient result = expression.inhomogeneous_term();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    result += *i * values.at(i.variable().id());
  }
  return result;
}

bool
history_tree_values(const PIP_Tree_Node* node,
                    std::vector<Coefficient> values,
                    const std::vector<Variable>& variables,
                    std::vector<Coefficient>& answer) {
  if (node == nullptr) {
    return false;
  }
  for (auto i = node->art_parameter_begin(), end = node->art_parameter_end();
       i != end; ++i) {
    const Coefficient numerator = history_expression_value(*i, values);
    const Coefficient& denominator = i->denominator();
    Coefficient quotient = numerator / denominator;
    if (numerator < 0 && numerator % denominator != 0) {
      --quotient;
    }
    values.push_back(quotient);
  }
  bool guard = true;
  const Constraint_System& constraints = node->constraints();
  for (auto i = constraints.begin(), end = constraints.end(); i != end; ++i) {
    const Coefficient value
      = history_expression_value(Linear_Expression(i->expression()), values);
    if (i->is_equality() ? value != 0
                        : (i->is_strict_inequality() ? value <= 0 : value < 0)) {
      guard = false;
      break;
    }
  }
  if (const PIP_Decision_Node* decision = node->as_decision()) {
    return history_tree_values(decision->child_node(guard), values,
                               variables, answer);
  }
  if (!guard) {
    return false;
  }
  const PIP_Solution_Node* solution = node->as_solution();
  if (solution == nullptr) {
    throw std::runtime_error("unknown PIP node kind");
  }
  auto output = answer.begin();
  for (const Variable& variable : variables) {
    *output = history_expression_value(
      solution->parametric_values(variable), values);
    ++output;
  }
  return true;
}

bool
check_history_values(PIP_Problem& problem,
                     std::initializer_list<int> input,
                     std::initializer_list<Variable> variables,
                     std::initializer_list<int> expected,
                     bool expected_feasible = true) {
  // The parameter assignment must satisfy the problem's initial context.
  // The tree may omit guards already implied by that context.
  // The borrowed root and its expressions are used only during this call.
  // No view survives any subsequent constraint/dimension/problem mutation.
  const PIP_Tree tree = problem.optimizing_solution();
  if (!problem.OK() || (tree != nullptr && !tree->OK())
      || input.size() != problem.space_dimension()
      || variables.size() != expected.size()) {
    return false;
  }
  std::vector<Coefficient> values;
  for (const int value : input) {
    values.push_back(Coefficient(value));
  }
  std::vector<Coefficient> answer(variables.size());
  const bool feasible = history_tree_values(
    tree, values, std::vector<Variable>(variables), answer);
  bool ok = feasible == expected_feasible;
  if (feasible) {
    ok &= answer.size() == expected.size();
    auto i = answer.begin();
    for (const int value : expected) {
      if (i == answer.end() || *i != value) {
        ok = false;
        break;
      }
      ++i;
    }
  }
  if (!ok) {
    nout << "history oracle: expected feasible=" << expected_feasible
         << ", got " << feasible << ", input:";
    for (const int value : input) {
      nout << ' ' << value;
    }
    if (feasible) {
      nout << ", actual:";
      for (const Coefficient& value : answer) {
        nout << ' ' << value;
      }
    }
    nout << endl;
  }
  return ok;
}

bool
pending_variable_becomes_parameter() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(2);
  problem.add_constraint(3*x >= 1);
  problem.add_constraint(3*y >= 4);
  bool ok = check_history_values(problem, {0, 0}, {x, y}, {1, 2});
  // Only the newly appended, still unprocessed variable may become a
  // parameter. Processed variables are explicitly rejected by the API.
  problem.add_space_dimensions_and_embed(1, 0);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x >= n + 1);
  problem.add_constraint(3*y >= n + 4);
  for (int nv = 0; nv <= 12; ++nv) {
    const int first = (nv + 3) / 3;
    ok &= check_history_values(problem, {0, 0, nv}, {x, y},
                               {first, first + 1});
  }
  return ok;
}

bool
incremental_shared_ceiling_rows() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x >= n);
  bool ok = true;
  for (int nv = 0; nv <= 12; ++nv) {
    ok &= check_history_values(problem, {0, 0, nv}, {x, y},
                               {(nv + 2) / 3, 0});
  }
  problem.add_constraint(3*y >= n);
  for (int nv = 0; nv <= 12; ++nv) {
    const int ceiling = (nv + 2) / 3;
    ok &= check_history_values(problem, {0, 0, nv}, {x, y},
                               {ceiling, ceiling});
  }
  return ok;
}

bool
incremental_chained_divisibility() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(2*x == n);
  bool ok = true;
  for (int nv = 0; nv <= 18; ++nv) {
    ok &= check_history_values(problem, {0, 0, nv}, {x, y},
                               {nv / 2, 0}, nv % 2 == 0);
  }
  problem.add_constraint(3*y == x);
  for (int nv = 0; nv <= 18; ++nv) {
    ok &= check_history_values(problem, {0, 0, nv}, {x, y},
                               {nv / 2, nv / 6}, nv % 6 == 0);
  }
  return ok;
}

bool
appended_parameter_after_ceiling_cuts() {
  const Variable x(0), y(1), n(2), m(3);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x >= n + 1);
  problem.add_constraint(3*y >= n + 4);
  bool ok = check_history_values(problem, {0, 0, 5}, {x, y}, {2, 3});
  problem.add_space_dimensions_and_embed(0, 1);
  problem.add_constraint(3*y >= m + 4);
  for (int nv = 0; nv <= 6; ++nv) {
    for (int mv = 0; mv <= 6; ++mv) {
      const int first = (nv + 3) / 3;
      const int second = ((nv > mv ? nv : mv) + 6) / 3;
      ok &= check_history_values(problem, {0, 0, nv, mv}, {x, y},
                                 {first, second});
    }
  }
  return ok;
}

bool
appended_variable_after_ceiling_cuts() {
  const Variable x(0), y(1), n(2), z(3);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x >= n);
  problem.add_constraint(3*y >= n);
  bool ok = check_history_values(problem, {0, 0, 5}, {x, y}, {2, 2});
  problem.add_space_dimensions_and_embed(1, 0);
  problem.add_constraint(3*z >= x + y + 1);
  for (int nv = 0; nv <= 12; ++nv) {
    const int ceiling = (nv + 2) / 3;
    const int last = (2*ceiling + 3) / 3;
    ok &= check_history_values(problem, {0, 0, nv, 0}, {x, y, z},
                               {ceiling, ceiling, last});
  }
  return ok;
}

bool
context_prunes_residue_branches() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x + 2*y == n);
  bool ok = true;
  for (int nv = 0; nv <= 12; ++nv) {
    const int first = nv % 2;
    ok &= check_history_values(problem, {0, 0, nv}, {x, y},
                               {first, (nv - 3*first) / 2}, nv != 1);
  }
  problem.add_constraint(n >= 3);
  for (int nv = 3; nv <= 12; ++nv) {
    const int first = nv % 2;
    ok &= check_history_values(problem, {0, 0, nv}, {x, y},
                               {first, (nv - 3*first) / 2});
  }
  problem.add_constraint(n <= 8);
  for (int nv = 3; nv <= 8; ++nv) {
    const int first = nv % 2;
    ok &= check_history_values(problem, {0, 0, nv}, {x, y},
                               {first, (nv - 3*first) / 2});
  }
  return ok;
}

bool
unsolved_copy_with_independent_cutoff() {
  const Variable x(0), y(1), n(2);
  PIP_Problem original(3);
  original.add_to_parameter_space_dimensions(Variables_Set(n));
  original.add_constraint(3*x >= n + 1);
  original.add_constraint(3*y >= n + 4);
  PIP_Problem restricted(original);
  restricted.add_constraint(x <= 1);
  bool ok = true;
  for (int nv = 0; nv <= 8; ++nv) {
    const int first = (nv + 3) / 3;
    ok &= check_history_values(original, {0, 0, nv}, {x, y},
                               {first, first + 1});
    ok &= check_history_values(restricted, {0, 0, nv}, {x, y},
                               {first, first + 1}, nv <= 2);
  }
  return ok;
}

bool
solved_copy_with_independent_context() {
  const Variable x(0), y(1), n(2);
  PIP_Problem original(3);
  original.add_to_parameter_space_dimensions(Variables_Set(n));
  original.add_constraint(3*x + 2*y == n);
  bool ok = check_history_values(original, {0, 0, 5}, {x, y}, {1, 1});
  PIP_Problem snapshot(original);
  original.add_constraint(n >= 4);
  for (int nv = 0; nv <= 9; ++nv) {
    const int first = nv % 2;
    ok &= check_history_values(snapshot, {0, 0, nv}, {x, y},
                               {first, (nv - 3*first) / 2}, nv != 1);
    if (nv >= 4) {
      ok &= check_history_values(original, {0, 0, nv}, {x, y},
                                 {first, (nv - 3*first) / 2});
    }
  }
  return ok;
}


bool
assignment_swap_and_clear_history() {
  const Variable x(0), y(1), n(2);
  PIP_Problem source(3);
  source.add_to_parameter_space_dimensions(Variables_Set(n));
  source.add_constraint(2*x == n);
  source.add_constraint(3*y == x);
  bool ok = check_history_values(source, {0, 0, 6}, {x, y}, {3, 1});
  PIP_Problem assigned;
  assigned = source;
  PIP_Problem other(3);
  other.add_to_parameter_space_dimensions(Variables_Set(n));
  other.add_constraint(3*x >= n);
  other.add_constraint(3*y >= n);
  ok &= check_history_values(other, {0, 0, 5}, {x, y}, {2, 2});
  swap(assigned, other);
  for (int nv = 0; nv <= 12; ++nv) {
    const int ceiling = (nv + 2) / 3;
    ok &= check_history_values(assigned, {0, 0, nv}, {x, y},
                               {ceiling, ceiling});
    ok &= check_history_values(other, {0, 0, nv}, {x, y},
                               {nv / 2, nv / 6}, nv % 6 == 0);
    ok &= check_history_values(source, {0, 0, nv}, {x, y},
                               {nv / 2, nv / 6}, nv % 6 == 0);
  }
  other.clear();
  other.add_space_dimensions_and_embed(2, 1);
  other.add_constraint(3*x >= n + 1);
  other.add_constraint(3*y >= n + 4);
  for (int nv = 0; nv <= 12; ++nv) {
    const int first = (nv + 3) / 3;
    ok &= check_history_values(other, {0, 0, nv}, {x, y},
                               {first, first + 1});
  }
  return ok;
}

bool
assignment_rebinds_solved_tree_owners() {
  const Variable x(0), n(1);
  PIP_Problem source(2);
  source.add_to_parameter_space_dimensions(Variables_Set(n));
  source.add_constraint(2*x == n);
  bool ok = check_history_values(source, {0, 4}, {x}, {2});
  PIP_Problem copy(source);
  ok &= copy.OK();
  ok &= check_history_values(copy, {0, 4}, {x}, {2});

  PIP_Problem assigned(1);
  assigned.add_constraint(x >= 7);
  ok &= check_history_values(assigned, {0}, {x}, {7});
  assigned = source;
  // Check ownership before requesting a view that uses the stored owner.
  if (!assigned.OK()) {
    return false;
  }
  ok &= check_history_values(assigned, {0, 4}, {x}, {2});
  ok &= check_history_values(assigned, {0, 3}, {x}, {1}, false);
  ok &= check_history_values(source, {0, 4}, {x}, {2});

  const PIP_Problem& same_problem = assigned;
  assigned = same_problem;
  if (!assigned.OK()) {
    return false;
  }
  ok &= check_history_values(assigned, {0, 4}, {x}, {2});

  PIP_Problem unsolved(1);
  unsolved.add_constraint(x >= 5);
  assigned = unsolved;
  if (!assigned.OK()) {
    return false;
  }
  ok &= check_history_values(assigned, {0}, {x}, {5});
  return ok;
}

bool
swap_rebinds_distinct_solved_tree_owners() {
  const Variable x(0), y(1), p(2);
  PIP_Problem first(2);
  first.add_to_parameter_space_dimensions(Variables_Set(y));
  first.add_constraint(2*x == y);
  PIP_Problem second(3);
  second.add_to_parameter_space_dimensions(Variables_Set(p));
  second.add_constraint(x >= p + 1);
  second.add_constraint(y >= 2*x + 1);
  bool ok = check_history_values(first, {0, 4}, {x}, {2});
  ok &= check_history_values(second, {0, 0, 2}, {x, y}, {3, 7});

  swap(first, second);
  if (!first.OK() || !second.OK()) {
    return false;
  }
  ok &= first.space_dimension() == 3 && second.space_dimension() == 2;
  ok &= check_history_values(first, {0, 0, 2}, {x, y}, {3, 7});
  ok &= check_history_values(second, {0, 4}, {x}, {2});
  ok &= check_history_values(second, {0, 3}, {x}, {1}, false);

  swap(first, first);
  if (!first.OK()) {
    return false;
  }
  ok &= check_history_values(first, {0, 0, 2}, {x, y}, {3, 7});
  swap(first, second);
  if (!first.OK() || !second.OK()) {
    return false;
  }
  ok &= check_history_values(first, {0, 4}, {x}, {2});
  ok &= check_history_values(second, {0, 0, 2}, {x, y}, {3, 7});

  PIP_Problem unsolved(1);
  unsolved.add_constraint(x >= 9);
  swap(second, unsolved);
  if (!second.OK() || !unsolved.OK()) {
    return false;
  }
  ok &= check_history_values(second, {0}, {x}, {9});
  ok &= check_history_values(unsolved, {0, 0, 2}, {x, y}, {3, 7});
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST_F8(test01);
  DO_TEST_F8(test02);
  DO_TEST_F8(test03);
  DO_TEST(test04);
  DO_TEST(pending_variable_becomes_parameter);
  DO_TEST(incremental_shared_ceiling_rows);
  DO_TEST(incremental_chained_divisibility);
  DO_TEST(appended_parameter_after_ceiling_cuts);
  DO_TEST(appended_variable_after_ceiling_cuts);
  DO_TEST(context_prunes_residue_branches);
  DO_TEST(unsolved_copy_with_independent_cutoff);
  DO_TEST(solved_copy_with_independent_context);
  DO_TEST(assignment_swap_and_clear_history);
  DO_TEST(assignment_rebinds_solved_tree_owners);
  DO_TEST(swap_rebinds_distinct_solved_tree_owners);
END_MAIN
