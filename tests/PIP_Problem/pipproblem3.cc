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
#include <algorithm>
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


// All PIP variables and parameters are nonnegative. Each model has an
// independently derived lexicographic solution built from scalar ceilings.
// No solution-tree shape or particular artificial parameter is prescribed.
enum class Ceiling_Model {
  SIMPLE_LATER,
  SIMPLE_FIRST,
  EQUAL_SUPPORT_DEPTH,
  SHARED_RESIDUE,
  COUPLED_SECOND,
  TRIANGULAR_THIRD,
  EQUALITY_RESIDUES,
  BOUNDED_COUPLED
};

int
nonnegative_ceiling(int numerator, int denominator) {
  return numerator <= 0 ? 0 : (numerator + denominator - 1)/denominator;
}

bool
check_parametric_ceiling_model(Ceiling_Model model) {
  const bool third = model == Ceiling_Model::TRIANGULAR_THIRD;
  const Variable A(0), B(1), C(2);
  const Variable P(third ? 3 : 2), Q(third ? 4 : 3);
  Constraint_System constraints;
  switch (model) {
  case Ceiling_Model::SIMPLE_LATER:
    constraints.insert(3*A >= P + Q);
    constraints.insert(2*B >= P);
    break;
  case Ceiling_Model::SIMPLE_FIRST:
    constraints.insert(2*A >= P);
    constraints.insert(3*B >= P + Q);
    break;
  case Ceiling_Model::EQUAL_SUPPORT_DEPTH:
    constraints.insert(3*A >= P);
    constraints.insert(5*B >= 2*P + 1);
    break;
  case Ceiling_Model::SHARED_RESIDUE:
    constraints.insert(3*A >= P);
    constraints.insert(3*B >= P + 3*Q);
    break;
  case Ceiling_Model::COUPLED_SECOND:
    constraints.insert(3*A >= P + Q);
    constraints.insert(2*B + A >= P);
    break;
  case Ceiling_Model::TRIANGULAR_THIRD:
    constraints.insert(3*A >= P + Q + 1);
    constraints.insert(5*B >= 2*P + A);
    constraints.insert(4*C + A >= Q + 2*B);
    break;
  case Ceiling_Model::EQUALITY_RESIDUES:
    constraints.insert(3*A == P + Q);
    constraints.insert(2*B == P + 1);
    break;
  case Ceiling_Model::BOUNDED_COUPLED:
    constraints.insert(3*A >= P + Q);
    constraints.insert(A <= P);
    constraints.insert(2*B + A >= P);
    constraints.insert(B <= Q);
    break;
  }
  bool ok = true;
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (const auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                             PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      const dimension_type dimension = third ? 5 : 4;
      const Variables_Set parameters(P, Q);
      PIP_Problem problem(dimension, constraints.begin(), constraints.end(),
                          parameters);
      problem.set_control_parameter(cutting);
      problem.set_control_parameter(pivot);
      if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK())
        return false;
      for (int p = 0; p <= 11; ++p) {
        for (int q = 0; q <= 11; ++q) {
          int first = 0, second = 0, last = 0;
          bool feasible = true;
          switch (model) {
          case Ceiling_Model::SIMPLE_LATER:
            first = nonnegative_ceiling(p + q, 3);
            second = nonnegative_ceiling(p, 2);
            break;
          case Ceiling_Model::SIMPLE_FIRST:
            first = nonnegative_ceiling(p, 2);
            second = nonnegative_ceiling(p + q, 3);
            break;
          case Ceiling_Model::EQUAL_SUPPORT_DEPTH:
            first = nonnegative_ceiling(p, 3);
            second = nonnegative_ceiling(2*p + 1, 5);
            break;
          case Ceiling_Model::SHARED_RESIDUE:
            first = nonnegative_ceiling(p, 3);
            second = first + q;
            break;
          case Ceiling_Model::COUPLED_SECOND:
            first = nonnegative_ceiling(p + q, 3);
            second = nonnegative_ceiling(p - first, 2);
            break;
          case Ceiling_Model::TRIANGULAR_THIRD:
            first = nonnegative_ceiling(p + q + 1, 3);
            second = nonnegative_ceiling(2*p + first, 5);
            last = nonnegative_ceiling(q + 2*second - first, 4);
            break;
          case Ceiling_Model::EQUALITY_RESIDUES:
            feasible = (p + q)%3 == 0 && (p + 1)%2 == 0;
            first = (p + q)/3;
            second = (p + 1)/2;
            break;
          case Ceiling_Model::BOUNDED_COUPLED:
            // B<=Q is possible exactly when A>=P-2Q. Its lower bound
            // therefore participates in choosing the first variable.
            first = std::max(nonnegative_ceiling(p + q, 3), p - 2*q);
            second = nonnegative_ceiling(p - first, 2);
            feasible = first <= p && second <= q;
            break;
          }
          const bool matches = third
            ? check_history_values(problem, {0, 0, 0, p, q}, {A, B, C},
                                    {first, second, last}, feasible)
            : check_history_values(problem, {0, 0, p, q}, {A, B},
                                    {first, second}, feasible);
          if (!matches) {
            nout << "PIP ceiling model=" << static_cast<int>(model)
                 << " cutting=" << cutting << " pivot=" << pivot
                 << " p=" << p << " q=" << q << std::endl;
          }
          ok = matches && ok;
        }
      }
      ok = problem.space_dimension() == dimension
        && problem.parameter_space_dimensions() == parameters
        && problem.get_control_parameter(PIP_Problem::CUTTING_STRATEGY) == cutting
        && problem.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY) == pivot
        && problem.OK() && ok;
    }
  }
  return ok;
}

bool
parametric_ceiling_simpler_support_later() {
  return check_parametric_ceiling_model(Ceiling_Model::SIMPLE_LATER);
}

bool
parametric_ceiling_simpler_support_first() {
  return check_parametric_ceiling_model(Ceiling_Model::SIMPLE_FIRST);
}

bool
parametric_ceiling_equal_support_different_depths() {
  return check_parametric_ceiling_model(Ceiling_Model::EQUAL_SUPPORT_DEPTH);
}

bool
parametric_ceiling_shared_residue_parameters() {
  return check_parametric_ceiling_model(Ceiling_Model::SHARED_RESIDUE);
}

bool
parametric_ceiling_coupled_second_variable() {
  return check_parametric_ceiling_model(Ceiling_Model::COUPLED_SECOND);
}

bool
parametric_ceiling_triangular_three_variables() {
  return check_parametric_ceiling_model(Ceiling_Model::TRIANGULAR_THIRD);
}

bool
parametric_ceiling_equality_residue_guards() {
  return check_parametric_ceiling_model(Ceiling_Model::EQUALITY_RESIDUES);
}

bool
parametric_ceiling_bounded_coupled_guards() {
  return check_parametric_ceiling_model(Ceiling_Model::BOUNDED_COUPLED);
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
  DO_TEST(parametric_ceiling_simpler_support_later);
  DO_TEST(parametric_ceiling_simpler_support_first);
  DO_TEST(parametric_ceiling_equal_support_different_depths);
  DO_TEST(parametric_ceiling_shared_residue_parameters);
  DO_TEST(parametric_ceiling_coupled_second_variable);
  DO_TEST(parametric_ceiling_triangular_three_variables);
  DO_TEST(parametric_ceiling_equality_residue_guards);
  DO_TEST(parametric_ceiling_bounded_coupled_guards);
END_MAIN
