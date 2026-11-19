/* Test the PIP_Problem class.
   Copyright (C) 2001-2010 Roberto Bagnara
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
#include "pip_test_oracle.hh"
#include <algorithm>
#include <array>
#include <vector>
#include <stdexcept>
#include <initializer_list>
#include <sstream>

namespace {

/*!
  @verifies PPL-SPEC-001489
*/
bool
append_parameters_after_solving_variable_problem() {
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

/*!
  @verifies PPL-SPEC-001489
*/
bool
append_alternating_variable_parameter_pairs() {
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

/*!
  @verifies PPL-SPEC-001489
*/
bool
extend_solved_problem_with_additional_bounded_variable() {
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

/*!
  @verifies PPL-SPEC-001489
*/
bool
inconsistent_variable_equalities_are_unsatisfiable() {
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


/*!
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001487
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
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
  std::vector<mpz_class> answer(variables.size());
  const bool feasible = PIP_Test_Oracle::evaluate(
    tree, values, problem.parameter_space_dimensions(),
    std::vector<Variable>(variables), answer);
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
      for (const mpz_class& value : answer) {
        nout << ' ' << value;
      }
    }
    nout << endl;
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001487
*/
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

/*!
  \brief Check incremental shared ceiling rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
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

/*!
  \brief Check incremental chained divisibility.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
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

/*!
  \brief Check appended parameter after ceiling cuts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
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

/*!
  \brief Check appended variable after ceiling cuts.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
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

/*!
  \brief Check context prunes residue branches.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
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

/*!
  \brief Check unsolved copy with independent cutoff.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001498
*/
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

/*!
  \brief Check solved copy with independent context.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001498
*/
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


/*!
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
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

/*!
  \brief Check assignment rebinds solved tree owners.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001498
*/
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

/*!
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001498
  @verifies PPL-SPEC-001499
*/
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
/*!
  @verifies PPL-SPEC-001489
*/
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

/*!
  @verifies PPL-SPEC-001489
*/
int
nonnegative_ceiling(int numerator, int denominator) {
  return numerator <= 0 ? 0 : (numerator + denominator - 1)/denominator;
}

/*!
  @verifies PPL-SPEC-001489
*/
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

/*!
  @verifies PPL-SPEC-001489
*/
bool
parametric_ceiling_simpler_support_later() {
  return check_parametric_ceiling_model(Ceiling_Model::SIMPLE_LATER);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
parametric_ceiling_simpler_support_first() {
  return check_parametric_ceiling_model(Ceiling_Model::SIMPLE_FIRST);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
parametric_ceiling_equal_support_different_depths() {
  return check_parametric_ceiling_model(Ceiling_Model::EQUAL_SUPPORT_DEPTH);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
parametric_ceiling_shared_residue_parameters() {
  return check_parametric_ceiling_model(Ceiling_Model::SHARED_RESIDUE);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
parametric_ceiling_coupled_second_variable() {
  return check_parametric_ceiling_model(Ceiling_Model::COUPLED_SECOND);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
parametric_ceiling_triangular_three_variables() {
  return check_parametric_ceiling_model(Ceiling_Model::TRIANGULAR_THIRD);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
parametric_ceiling_equality_residue_guards() {
  return check_parametric_ceiling_model(Ceiling_Model::EQUALITY_RESIDUES);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
parametric_ceiling_bounded_coupled_guards() {
  return check_parametric_ceiling_model(Ceiling_Model::BOUNDED_COUPLED);
}


// Each stage below is checked by complete enumeration of the nonnegative
// cube bounded by x+y+z<=8. The scalar predicate is independent of PPL's
// constraint representation, equality encoding and pivot strategy.
/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
enum class Equality_History {
  BASIC_AGGREGATE,
  REVERSED_ROWS,
  SPARSE_PARAMETERS,
  RESIDUE_PARAMETERS,
  APPENDED_VARIABLE,
  APPENDED_PARAMETER,
  BATCHED_EQUALITIES,
  INITIAL_EQUALITIES
};

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
equality_history_predicate(Equality_History model, int stage,
                           int x, int y, int z, int p, int q) {
  if (x + y + z > 8)
    return false;
  if (model == Equality_History::RESIDUE_PARAMETERS) {
    return 2*y == x + p
      && (stage < 1 || 3*x == q)
      && (stage < 2 || 2*z == p + 1)
      && (stage < 3 || x + y + z >= 6);
  }
  const bool parameters = model == Equality_History::SPARSE_PARAMETERS;
  if (y != x + (parameters ? p : 0) + 1)
    return false;
  switch (model) {
  case Equality_History::SPARSE_PARAMETERS:
    return (stage < 1 || 2*x == q)
      && (stage < 2 || z == p)
      && (stage < 3 || x + y + z >= p + q + 3);
  case Equality_History::APPENDED_VARIABLE:
    return (stage < 1 || z == 2)
      && (stage < 2 || x == 1)
      && (stage < 3 || x + y + z >= 6);
  case Equality_History::APPENDED_PARAMETER:
    return (stage < 1 || x == p)
      && (stage < 2 || z == 2)
      && (stage < 3 || x + y + z >= 6);
  case Equality_History::BATCHED_EQUALITIES:
    return (stage < 1 || (x == 1 && z == 2))
      && (stage < 3 || x + y + z >= 6);
  case Equality_History::INITIAL_EQUALITIES:
    return x + y == 3
      && (stage < 1 || z == 2)
      && (stage < 3 || x + y + z >= 6);
  default:
    return (stage < 1 || x == 1)
      && (stage < 2 || z == 2)
      && (stage < 3 || x + y + z >= 6);
  }
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
std::vector<Constraint>
equality_history_rows(Equality_History model, int stage,
                      const Variable& x, const Variable& y, const Variable& z,
                      const Variable& p, const Variable& q) {
  std::vector<Constraint> rows;
  if (stage == 0) {
    if (model == Equality_History::RESIDUE_PARAMETERS)
      rows.push_back(2*y == x + p);
    else if (model == Equality_History::SPARSE_PARAMETERS)
      rows.push_back(x - y + p + 1 == 0);
    else if (model == Equality_History::REVERSED_ROWS)
      rows.push_back(y - x - 1 == 0);
    else
      rows.push_back(x - y + 1 == 0);
    if (model == Equality_History::APPENDED_VARIABLE)
      rows.push_back(x + y <= 8);
    else
      rows.push_back(x + y + z <= 8);
    if (model == Equality_History::INITIAL_EQUALITIES)
      rows.push_back(x + y == 3);
  }
  else if (stage == 1) {
    switch (model) {
    case Equality_History::SPARSE_PARAMETERS:
      rows.push_back(2*x == q);
      break;
    case Equality_History::RESIDUE_PARAMETERS:
      rows.push_back(3*x == q);
      break;
    case Equality_History::APPENDED_VARIABLE:
      rows.push_back(x + y + z <= 8);
      rows.push_back(z == 2);
      break;
    case Equality_History::APPENDED_PARAMETER:
      rows.push_back(x == p);
      break;
    case Equality_History::BATCHED_EQUALITIES:
      rows.push_back(x == 1);
      rows.push_back(z == 2);
      break;
    case Equality_History::INITIAL_EQUALITIES:
      rows.push_back(z == 2);
      break;
    default:
      rows.push_back(model == Equality_History::REVERSED_ROWS
                     ? -x == -1 : x == 1);
      break;
    }
  }
  else if (stage == 2) {
    switch (model) {
    case Equality_History::SPARSE_PARAMETERS:
      rows.push_back(z == p);
      break;
    case Equality_History::RESIDUE_PARAMETERS:
      rows.push_back(2*z == p + 1);
      break;
    case Equality_History::APPENDED_VARIABLE:
      rows.push_back(x == 1);
      break;
    case Equality_History::BATCHED_EQUALITIES:
      // An already imposed equality is inserted again with the other sign.
      rows.push_back(y - x - 1 == 0);
      break;
    case Equality_History::INITIAL_EQUALITIES:
      // This equality follows from all three preceding equalities.
      rows.push_back(x + y + z == 5);
      break;
    default:
      rows.push_back(model == Equality_History::REVERSED_ROWS
                     ? -z == -2 : z == 2);
      break;
    }
  }
  else {
    rows.push_back(model == Equality_History::SPARSE_PARAMETERS
                   ? x + y + z >= p + q + 3 : x + y + z >= 6);
  }
  return rows;
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
check_equality_history_problem(PIP_Problem& problem, Equality_History model,
                               int stage, int p, int q,
                               const Variable& x, const Variable& y,
                               const Variable& z,
                               const Variables_Set& parameters) {
  bool expected_feasible = false;
  std::array<int, 3> expected = {{0, 0, 0}};
  for (int xv = 0; xv <= 8 && !expected_feasible; ++xv) {
    for (int yv = 0; yv <= 8 - xv && !expected_feasible; ++yv) {
      for (int zv = 0; zv <= 8 - xv - yv; ++zv) {
        // Before the third variable is appended the missing coordinate is
        // fixed at zero; afterwards the full three-variable oracle applies.
        if (model == Equality_History::APPENDED_VARIABLE && stage == 0
            && zv != 0)
          continue;
        if (equality_history_predicate(model, stage, xv, yv, zv, p, q)) {
          expected_feasible = true;
          expected = {{xv, yv, zv}};
          break;
        }
      }
    }
  }
  const PIP_Tree tree = problem.optimizing_solution();
  if (!problem.OK() || (tree != nullptr && !tree->OK()))
    return false;
  std::vector<Coefficient> values(problem.space_dimension());
  if (!parameters.empty()) {
    const dimension_type p_id
      = model == Equality_History::SPARSE_PARAMETERS ? 1 : 3;
    values[p_id] = p;
    if (model != Equality_History::APPENDED_PARAMETER) {
      const dimension_type q_id
        = model == Equality_History::SPARSE_PARAMETERS ? 7 : 4;
      values[q_id] = q;
    }
  }
  std::vector<Variable> variables;
  for (dimension_type i = 0; i < problem.space_dimension(); ++i) {
    if (parameters.count(i) == 0)
      variables.push_back(Variable(i));
  }
  std::vector<mpz_class> answer(variables.size());
  const bool feasible = PIP_Test_Oracle::evaluate(tree, values,
    problem.parameter_space_dimensions(), variables, answer);
  bool ok = feasible == expected_feasible;
  if (feasible) {
    for (size_t i = 0; i < variables.size(); ++i) {
      const Variable& variable = variables[i];
      // The sparse layout's unused variables occur between x, y and z.
      // They occur in no row, so their independent lexical minima are zero.
      const int value = variable.id() == x.id() ? expected[0]
        : variable.id() == y.id() ? expected[1]
        : variable.id() == z.id() ? expected[2] : 0;
      ok = answer[i] == value && ok;
    }
  }
  if (!ok) {
    nout << "equality history oracle: model=" << static_cast<int>(model)
         << " stage=" << stage << " p=" << p << " q=" << q
         << " expected feasible=" << expected_feasible << " ("
         << expected[0] << ',' << expected[1] << ',' << expected[2]
         << "), got feasible=" << feasible;
    for (const mpz_class& value : answer)
      nout << ' ' << value;
    nout << std::endl;
  }
  return ok;
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
check_incremental_equalities(Equality_History model) {
  const bool sparse = model == Equality_History::SPARSE_PARAMETERS;
  const bool residues = model == Equality_History::RESIDUE_PARAMETERS;
  const bool appended_parameter = model == Equality_History::APPENDED_PARAMETER;
  const Variable x(0), y(sparse ? 3 : 1), z(sparse ? 6 : 2);
  const Variable p(sparse ? 1 : 3), q(sparse ? 7 : 4);
  const dimension_type initial_dimension = sparse ? 8 : residues ? 5
    : model == Equality_History::APPENDED_VARIABLE ? 2 : 3;
  bool ok = true;
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (const auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                             PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      PIP_Problem incremental(initial_dimension);
      incremental.set_control_parameter(cutting);
      incremental.set_control_parameter(pivot);
      Variables_Set parameters;
      Constraint_System accumulated;
      if (sparse || residues) {
        // These parameters may be separated by ordinary variable dimensions.
        parameters.insert(p);
        parameters.insert(q);
        incremental.add_to_parameter_space_dimensions(parameters);
        accumulated.insert(p <= (residues ? 5 : 4));
        accumulated.insert(q <= (residues ? 6 : 4));
        incremental.add_constraints(accumulated);
      }
      for (int stage = 0; stage <= 3; ++stage) {
        if (stage == 1 && model == Equality_History::APPENDED_VARIABLE)
          incremental.add_space_dimensions_and_embed(1, 0);
        if (stage == 1 && appended_parameter) {
          incremental.add_space_dimensions_and_embed(0, 1);
          parameters.insert(p);
          const Constraint context = p <= 4;
          accumulated.insert(context);
          incremental.add_constraint(context);
        }
        const std::vector<Constraint> rows
          = equality_history_rows(model, stage, x, y, z, p, q);
        if (model == Equality_History::BATCHED_EQUALITIES) {
          Constraint_System batch;
          for (const Constraint& row : rows)
            batch.insert(row);
          incremental.add_constraints(batch);
        }
        else {
          for (const Constraint& row : rows)
            incremental.add_constraint(row);
        }
        for (const Constraint& row : rows)
          accumulated.insert(row);
        PIP_Problem fresh(incremental.space_dimension(), accumulated.begin(),
                          accumulated.end(), parameters);
        fresh.set_control_parameter(cutting);
        fresh.set_control_parameter(pivot);
        const int p_max = residues ? 5 : sparse || (appended_parameter && stage)
          ? 4 : 0;
        const int q_max = residues ? 6 : sparse ? 4 : 0;
        for (int pv = 0; pv <= p_max; ++pv) {
          for (int qv = 0; qv <= q_max; ++qv) {
            const bool incremental_ok = check_equality_history_problem(
              incremental, model, stage, pv, qv, x, y, z, parameters);
            const bool fresh_ok = check_equality_history_problem(
              fresh, model, stage, pv, qv, x, y, z, parameters);
            if (!incremental_ok || !fresh_ok) {
              nout << "equality history: cutting=" << cutting
                   << " pivot=" << pivot << " incremental=" << incremental_ok
                   << " fresh=" << fresh_ok << std::endl;
            }
            ok = incremental_ok && fresh_ok && ok;
          }
        }
        ok = incremental.space_dimension() == fresh.space_dimension()
          && incremental.parameter_space_dimensions() == parameters
          && fresh.parameter_space_dimensions() == parameters
          && incremental.get_control_parameter(PIP_Problem::CUTTING_STRATEGY)
             == cutting
          && incremental.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY)
             == pivot
          && incremental.OK() && fresh.OK() && ok;
      }
    }
  }
  return ok;
}

/*!
  \brief Check incremental equalities after initial pivot.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_equalities_after_initial_pivot() {
  return check_incremental_equalities(Equality_History::BASIC_AGGREGATE);
}

/*!
  \brief Check incremental equalities with reversed rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_equalities_with_reversed_rows() {
  return check_incremental_equalities(Equality_History::REVERSED_ROWS);
}

/*!
  \brief Check incremental equalities with sparse parameters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_equalities_with_sparse_parameters() {
  return check_incremental_equalities(Equality_History::SPARSE_PARAMETERS);
}

/*!
  \brief Check incremental equalities with parameter residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_equalities_with_parameter_residues() {
  return check_incremental_equalities(Equality_History::RESIDUE_PARAMETERS);
}

/*!
  \brief Check incremental equalities after appending variable.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_equalities_after_appending_variable() {
  return check_incremental_equalities(Equality_History::APPENDED_VARIABLE);
}

/*!
  \brief Check incremental equalities after appending parameter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_equalities_after_appending_parameter() {
  return check_incremental_equalities(Equality_History::APPENDED_PARAMETER);
}

/*!
  \brief Check incremental equalities inserted in one batch.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_equalities_inserted_in_one_batch() {
  return check_incremental_equalities(Equality_History::BATCHED_EQUALITIES);
}

/*!
  \brief Check incremental equalities with initial aggregate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_equalities_with_initial_aggregate() {
  return check_incremental_equalities(Equality_History::INITIAL_EQUALITIES);
}


// All unknowns are nonnegative and x+y+z<=9. Enumerating this finite
// simplex in x,y,z order proves both feasibility and lexical minimality;
// the scalar predicates below do not use PPL's row encoding or solver.
// Copies and machine roundtrips are checked against the same scalar oracle,
// and the original's pending cut is kept independent of its solved copy.
/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
enum class Bounded_Residue_Model {
  RECIPROCAL_LOWER, OPPOSING_SIGNS, PAIRED_EQUALITIES,
  SHARED_THIRDS, NESTED_THIRDS, COUPLED_UPPER,
  EQUALITY_AND_WINDOW, TRANSLATED_THIRDS, ADJACENT_FIFTHS,
  DIFFERENCE_REGIONS, DIOPHANTINE_PAIR, CANCELED_CONTEXT,
  REVERSED_BOUND, SIGNED_BOUND, BOUNDED_SLACK, REDUNDANT_ROW
};

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
bounded_residue_predicate(Bounded_Residue_Model model,
                          int x, int y, int z, int p, int q) {
  switch (model) {
  case Bounded_Residue_Model::RECIPROCAL_LOWER:
    return 3*x+y >= p+q && x+2*y >= p+1;
  case Bounded_Residue_Model::OPPOSING_SIGNS:
    return 3*x-y >= p-q && 2*y-x >= p+q-1;
  case Bounded_Residue_Model::PAIRED_EQUALITIES:
    return 2*x+y == p+1 && x+3*y == q+2;
  case Bounded_Residue_Model::SHARED_THIRDS:
    return 3*x >= 2*p+q && 3*y >= 5*p+q;
  case Bounded_Residue_Model::NESTED_THIRDS:
    return 3*x >= 2*p+q && 3*y >= 2*p+q+x;
  case Bounded_Residue_Model::COUPLED_UPPER:
    return 2*x+3*y >= p+q+1 && x+y <= p+1 && y <= q+1;
  case Bounded_Residue_Model::EQUALITY_AND_WINDOW:
    return x+2*y == p+q && 3*z >= p-y && 2*z <= q+1;
  case Bounded_Residue_Model::TRANSLATED_THIRDS:
    return 3*x >= 2*p+1 && 3*y >= 2*p+4 && 3*z >= 2*p+7;
  case Bounded_Residue_Model::ADJACENT_FIFTHS:
    return 5*x >= 3*p+q+1 && 5*y >= 3*p+q+2 && 5*z >= 3*p+q+3;
  case Bounded_Residue_Model::DIFFERENCE_REGIONS:
    return x >= p-q && y >= q-p && z >= x-y+1;
  case Bounded_Residue_Model::DIOPHANTINE_PAIR:
    return 2*x+3*y == p && 3*x+2*y == q;
  case Bounded_Residue_Model::CANCELED_CONTEXT:
    return x-y == p-q && 2*z >= p+q-x-y;
  case Bounded_Residue_Model::REVERSED_BOUND:
    return x+2*y >= p+q && x-y <= q-p && 3*z >= p-y;
  case Bounded_Residue_Model::SIGNED_BOUND:
    return 4*x-y >= 2*p-q && y+3*z <= p+q;
  case Bounded_Residue_Model::BOUNDED_SLACK:
    return x+2*y+3*z == p+q+3 && 2*x-y >= p-q && z <= 1;
  case Bounded_Residue_Model::REDUNDANT_ROW:
    return 2*x-y == p-q && 3*y+z >= p+q;
  }
  return false;
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
Constraint_System
bounded_residue_rows(Bounded_Residue_Model model) {
  const Variable x(0), y(1), z(2), p(3), q(4);
  Constraint_System rows;
  rows.insert(x+y+z <= 9);
  rows.insert(p <= 5);
  rows.insert(q <= 5);
  switch (model) {
  case Bounded_Residue_Model::RECIPROCAL_LOWER:
    rows.insert(3*x+y >= p+q); rows.insert(x+2*y >= p+1);
    break;
  case Bounded_Residue_Model::OPPOSING_SIGNS:
    rows.insert(3*x-y >= p-q); rows.insert(2*y-x >= p+q-1);
    break;
  case Bounded_Residue_Model::PAIRED_EQUALITIES:
    rows.insert(2*x+y == p+1); rows.insert(x+3*y == q+2);
    break;
  case Bounded_Residue_Model::SHARED_THIRDS:
    rows.insert(3*x >= 2*p+q); rows.insert(3*y >= 5*p+q);
    break;
  case Bounded_Residue_Model::NESTED_THIRDS:
    rows.insert(3*x >= 2*p+q); rows.insert(3*y >= 2*p+q+x);
    break;
  case Bounded_Residue_Model::COUPLED_UPPER:
    rows.insert(2*x+3*y >= p+q+1); rows.insert(x+y <= p+1);
    rows.insert(y <= q+1);
    break;
  case Bounded_Residue_Model::EQUALITY_AND_WINDOW:
    rows.insert(x+2*y == p+q); rows.insert(3*z >= p-y);
    rows.insert(2*z <= q+1);
    break;
  case Bounded_Residue_Model::TRANSLATED_THIRDS:
    rows.insert(3*x >= 2*p+1); rows.insert(3*y >= 2*p+4);
    rows.insert(3*z >= 2*p+7);
    break;
  case Bounded_Residue_Model::ADJACENT_FIFTHS:
    rows.insert(5*x >= 3*p+q+1); rows.insert(5*y >= 3*p+q+2);
    rows.insert(5*z >= 3*p+q+3);
    break;
  case Bounded_Residue_Model::DIFFERENCE_REGIONS:
    rows.insert(x >= p-q); rows.insert(y >= q-p); rows.insert(z >= x-y+1);
    break;
  case Bounded_Residue_Model::DIOPHANTINE_PAIR:
    rows.insert(2*x+3*y == p); rows.insert(3*x+2*y == q);
    break;
  case Bounded_Residue_Model::CANCELED_CONTEXT:
    rows.insert(x-y == p-q); rows.insert(2*z >= p+q-x-y);
    break;
  case Bounded_Residue_Model::REVERSED_BOUND:
    rows.insert(x+2*y >= p+q); rows.insert(x-y <= q-p);
    rows.insert(3*z >= p-y);
    break;
  case Bounded_Residue_Model::SIGNED_BOUND:
    rows.insert(4*x-y >= 2*p-q); rows.insert(y+3*z <= p+q);
    break;
  case Bounded_Residue_Model::BOUNDED_SLACK:
    rows.insert(x+2*y+3*z == p+q+3); rows.insert(2*x-y >= p-q);
    rows.insert(z <= 1);
    break;
  case Bounded_Residue_Model::REDUNDANT_ROW:
    rows.insert(2*x-y == p-q); rows.insert(3*y+z >= p+q);
    // Both signs and an integer multiple of the same equality are redundant.
    rows.insert(y-2*x == q-p); rows.insert(6*x-3*y == 3*p-3*q);
    break;
  }
  return rows;
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
check_bounded_residue_values(PIP_Problem& problem,
                             Bounded_Residue_Model model, bool cut) {
  for (int p = 0; p <= 5; ++p) {
    for (int q = 0; q <= 5; ++q) {
      bool found = false;
      std::array<int, 3> expected = {{0, 0, 0}};
      for (int x = 0; x <= 9 && !found; ++x) {
        for (int y = 0; y <= 9-x && !found; ++y) {
          for (int z = 0; z <= 9-x-y; ++z) {
            if (bounded_residue_predicate(model, x, y, z, p, q)
                && (!cut || 4*x+2*y+z <= p+q+7)) {
              found = true;
              expected = {{x, y, z}};
              break;
            }
          }
        }
      }
      if (!check_history_values(problem, {0, 0, 0, p, q},
                                {Variable(0), Variable(1), Variable(2)},
                                {expected[0], expected[1], expected[2]}, found)) {
        nout << "bounded residue model=" << static_cast<int>(model)
             << " p=" << p << " q=" << q << " cut=" << cut << std::endl;
        return false;
      }
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001488
   @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
check_bounded_residue_history(Bounded_Residue_Model model) {
  const Variable x(0), y(1), z(2), p(3), q(4);
  const Constraint_System rows = bounded_residue_rows(model);
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (const auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                             PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      PIP_Problem original(5, rows.begin(), rows.end(), Variables_Set(p, q));
      original.set_control_parameter(cutting);
      original.set_control_parameter(pivot);
      if (!check_bounded_residue_values(original, model, false))
        return false;
      PIP_Problem copy(original);
      original.add_constraint(4*x+2*y+z <= p+q+7);
      if (!check_bounded_residue_values(original, model, true)
          || !check_bounded_residue_values(copy, model, false))
        return false;
      std::stringstream dump;
      original.ascii_dump(dump);
      PIP_Problem restored;
      if (!restored.ascii_load(dump) || !restored.OK()
          || restored.parameter_space_dimensions() != Variables_Set(p, q)
          || restored.get_control_parameter(PIP_Problem::CUTTING_STRATEGY)
             != cutting
          || restored.get_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY)
             != pivot
          || !check_bounded_residue_values(restored, model, true))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check bounded reciprocal lower rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_reciprocal_lower_rows() {
  return check_bounded_residue_history(Bounded_Residue_Model::RECIPROCAL_LOWER);
}

/*!
  \brief Check bounded opposing signed rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_opposing_signed_rows() {
  return check_bounded_residue_history(Bounded_Residue_Model::OPPOSING_SIGNS);
}

/*!
  \brief Check bounded paired equality residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_paired_equality_residues() {
  return check_bounded_residue_history(Bounded_Residue_Model::PAIRED_EQUALITIES);
}

/*!
  \brief Check bounded shared third residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_shared_third_residues() {
  return check_bounded_residue_history(Bounded_Residue_Model::SHARED_THIRDS);
}

/*!
  \brief Check bounded nested third residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_nested_third_residues() {
  return check_bounded_residue_history(Bounded_Residue_Model::NESTED_THIRDS);
}

/*!
  \brief Check bounded coupled upper rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_coupled_upper_rows() {
  return check_bounded_residue_history(Bounded_Residue_Model::COUPLED_UPPER);
}

/*!
  \brief Check bounded equality and window rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_equality_and_window_rows() {
  return check_bounded_residue_history(Bounded_Residue_Model::EQUALITY_AND_WINDOW);
}

/*!
  \brief Check bounded translated third residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_translated_third_residues() {
  return check_bounded_residue_history(Bounded_Residue_Model::TRANSLATED_THIRDS);
}

/*!
  \brief Check bounded adjacent fifth residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_adjacent_fifth_residues() {
  return check_bounded_residue_history(Bounded_Residue_Model::ADJACENT_FIFTHS);
}

/*!
  \brief Check bounded piecewise difference regions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_piecewise_difference_regions() {
  return check_bounded_residue_history(Bounded_Residue_Model::DIFFERENCE_REGIONS);
}

/*!
  \brief Check bounded diophantine pair regions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_diophantine_pair_regions() {
  return check_bounded_residue_history(Bounded_Residue_Model::DIOPHANTINE_PAIR);
}

/*!
  \brief Check bounded canceled parameter context.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_canceled_parameter_context() {
  return check_bounded_residue_history(Bounded_Residue_Model::CANCELED_CONTEXT);
}

/*!
  \brief Check bounded reversed coupled rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_reversed_coupled_rows() {
  return check_bounded_residue_history(Bounded_Residue_Model::REVERSED_BOUND);
}

/*!
  \brief Check bounded signed and upper rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_signed_and_upper_rows() {
  return check_bounded_residue_history(Bounded_Residue_Model::SIGNED_BOUND);
}

/*!
  \brief Check bounded equality slack regions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_equality_slack_regions() {
  return check_bounded_residue_history(Bounded_Residue_Model::BOUNDED_SLACK);
}

/*!
  \brief Check bounded redundant signed equalities.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
bounded_redundant_signed_equalities() {
  return check_bounded_residue_history(Bounded_Residue_Model::REDUNDANT_ROW);
}

// All variables and parameters are nonnegative integers. The only active
// row is 2*A = rhs: odd rhs is impossible, while even rhs fixes A=rhs/2.
// Every other ordinary variable is unused and therefore has minimum zero.
/*!
  @verifies PPL-SPEC-001489
*/
bool
check_fixed_parity_problem(PIP_Problem& problem, int rhs) {
  const bool expected_feasible = rhs % 2 == 0;
  if (problem.solve() != (expected_feasible
                         ? OPTIMIZED_PIP_PROBLEM : UNFEASIBLE_PIP_PROBLEM)
      || problem.is_satisfiable() != expected_feasible || !problem.OK()) {
    return false;
  }
  const PIP_Tree tree = problem.optimizing_solution();
  if (!expected_feasible) {
    return tree == nullptr && problem.solution() == nullptr;
  }
  if (tree == nullptr || !tree->OK()) {
    return false;
  }
  const Variables_Set& parameters = problem.parameter_space_dimensions();
  std::vector<Variable> variables;
  for (dimension_type i = 0; i < problem.space_dimension(); ++i) {
    if (parameters.count(i) == 0) {
      variables.push_back(Variable(i));
    }
  }
  // Parameters are genuinely unused; three independent nonnegative
  // assignments must all give the same literal lexicographic minimum.
  for (const int value : {0, 2, 7}) {
    std::vector<Coefficient> input(problem.space_dimension(), Coefficient(0));
    for (const auto parameter : parameters) {
      input[parameter] = value;
    }
    std::vector<mpz_class> answer(variables.size());
    if (!PIP_Test_Oracle::evaluate(tree, input, parameters, variables, answer)
        || answer.empty() || answer[0] != rhs / 2) {
      return false;
    }
    for (std::size_t i = 1; i < answer.size(); ++i) {
      if (answer[i] != 0) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
cached_odd_and_even_parity_queries_preserve_solved_status() {
  const Variable A(0);
  for (int rhs = 0; rhs <= 7; ++rhs) {
    PIP_Problem problem(1);
    problem.add_constraint(2*A == rhs);
    // The first query performs lazy solving; the second uses its cache.
    if (problem.is_satisfiable() != (rhs % 2 == 0)
        || problem.is_satisfiable() != (rhs % 2 == 0)
        || !check_fixed_parity_problem(problem, rhs)
        || !check_fixed_parity_problem(problem, rhs)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
unused_appended_dimensions_preserve_odd_parity_infeasibility() {
  const Variable A(0);
  const std::array<std::array<unsigned, 2>, 3> additions = {{
    {{2, 0}}, {{0, 2}}, {{2, 2}}
  }};
  for (int rhs = 0; rhs <= 7; ++rhs) {
    for (const auto& added : additions) {
      PIP_Problem problem(1);
      problem.add_constraint(2*A == rhs);
      if (!check_fixed_parity_problem(problem, rhs)) {
        return false;
      }
      problem.add_space_dimensions_and_embed(added[0], added[1]);
      Variables_Set expected_parameters;
      for (unsigned i = 0; i < added[1]; ++i) {
        expected_parameters.insert(Variable(1 + added[0] + i));
      }
      if (problem.space_dimension() != 1 + added[0] + added[1]
          || problem.parameter_space_dimensions() != expected_parameters
          || !check_fixed_parity_problem(problem, rhs)) {
        return false;
      }
      // A no-op embedding must preserve both cached outcomes too.
      problem.add_space_dimensions_and_embed(0, 0);
      if (!check_fixed_parity_problem(problem, rhs)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
fresh_unused_parameter_promotion_preserves_odd_parity_infeasibility() {
  const Variable A(0), B(1), C(2);
  for (int rhs = 0; rhs <= 7; ++rhs) {
    PIP_Problem problem(1);
    problem.add_constraint(2*A == rhs);
    if (!check_fixed_parity_problem(problem, rhs)) {
      return false;
    }
    // B and C are appended after solving and have not been processed.
    // A remains an ordinary variable throughout this valid history.
    problem.add_space_dimensions_and_embed(2, 0);
    problem.add_to_parameter_space_dimensions(Variables_Set(B));
    problem.add_to_parameter_space_dimensions(Variables_Set(B));
    problem.add_to_parameter_space_dimensions(Variables_Set());
    problem.add_to_parameter_space_dimensions(Variables_Set(C));
    const Variables_Set expected_parameters(B, C);
    if (problem.parameter_space_dimensions() != expected_parameters
        || !check_fixed_parity_problem(problem, rhs)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
additional_compatible_rows_cannot_revive_odd_parity_problems() {
  const Variable A(0);
  for (int rhs = 0; rhs <= 7; ++rhs) {
    PIP_Problem problem(1);
    problem.add_constraint(2*A == rhs);
    if (!check_fixed_parity_problem(problem, rhs)) {
      return false;
    }
    problem.add_constraint(A >= 0);
    if (!check_fixed_parity_problem(problem, rhs)) {
      return false;
    }
    Constraint_System compatible;
    compatible.insert(A <= 8);
    compatible.insert(2*A >= 0);
    problem.add_constraints(compatible);
    if (!check_fixed_parity_problem(problem, rhs)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
copied_assigned_and_swapped_infeasibility_is_independent_of_clear() {
  const Variable A(0), B(1);
  for (const int odd : {1, 3, 7}) {
    PIP_Problem source(1);
    source.add_constraint(2*A == odd);
    if (!check_fixed_parity_problem(source, odd)) {
      return false;
    }
    PIP_Problem copied(source);
    PIP_Problem assigned(1);
    assigned.add_constraint(A == 2);
    if (!check_fixed_parity_problem(assigned, 4)) {
      return false;
    }
    assigned = source;
    copied.add_space_dimensions_and_embed(1, 0);
    copied.add_to_parameter_space_dimensions(Variables_Set(B));
    assigned.add_constraint(A <= 8);
    if (!check_fixed_parity_problem(copied, odd)
        || !check_fixed_parity_problem(assigned, odd)) {
      return false;
    }
    PIP_Problem feasible(1);
    feasible.add_constraint(2*A == 6);
    if (!check_fixed_parity_problem(feasible, 6)) {
      return false;
    }
    swap(assigned, feasible);
    if (!check_fixed_parity_problem(assigned, 6)
        || !check_fixed_parity_problem(feasible, odd)) {
      return false;
    }
    feasible.clear();
    feasible.add_space_dimensions_and_embed(1, 0);
    feasible.add_constraint(2*A == 4);
    if (!check_fixed_parity_problem(feasible, 4)
        || !check_fixed_parity_problem(source, odd)
        || !check_fixed_parity_problem(copied, odd)
        || !check_fixed_parity_problem(assigned, 6)) {
      return false;
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-001487 */
bool processed_parameter_reselection_preserves_solution() {
  const Variable x(0), y(1), z(2);
  PIP_Problem problem(2);
  const Variables_Set parameters(y);
  problem.add_to_parameter_space_dimensions(parameters);
  problem.add_to_parameter_space_dimensions(parameters);
  problem.add_constraint(x >= y);
  (void) problem.solve();
  std::ostringstream before;
  problem.ascii_dump(before);
  problem.add_to_parameter_space_dimensions(parameters);
  problem.add_to_parameter_space_dimensions(problem.parameter_space_dimensions());
  problem.add_to_parameter_space_dimensions(Variables_Set());
  std::ostringstream after;
  problem.ascii_dump(after);
  if (before.str() != after.str()) return false;
  problem.add_space_dimensions_and_embed(1, 0);
  problem.add_to_parameter_space_dimensions(Variables_Set(y, z));
  if (problem.parameter_space_dimensions() != Variables_Set(y, z)) return false;

  const Variable a(0), p(1), b(2), q(3), fresh(5);
  PIP_Problem multiple(4);
  multiple.add_to_parameter_space_dimensions(Variables_Set(p, q));
  multiple.add_constraint(a >= p); multiple.add_constraint(b >= q);
  (void) multiple.solve();
  multiple.add_to_parameter_space_dimensions(Variables_Set(p, q));
  multiple.add_space_dimensions_and_embed(2, 0);
  Variables_Set mixed(p, q); mixed.insert(fresh);
  multiple.add_to_parameter_space_dimensions(mixed);
  if (multiple.parameter_space_dimensions() != mixed) return false;

  PIP_Problem infeasible(1);
  infeasible.add_constraint(x < 0);
  if (infeasible.solve() != UNFEASIBLE_PIP_PROBLEM) return false;
  infeasible.add_space_dimensions_and_embed(1, 0);
  infeasible.add_to_parameter_space_dimensions(Variables_Set(y));
  return !infeasible.is_satisfiable();
}

/*! @verifies PPL-SPEC-001487 */
bool processed_decision_parameter_promotion_is_rejected() {
  const Variable x(0), y(1), outside(2);
  PIP_Problem invalid(2);
  invalid.add_constraint(x >= y);
  (void) invalid.solve();
  try { invalid.add_to_parameter_space_dimensions(Variables_Set(x)); }
  catch (const std::invalid_argument&) {
    PIP_Problem dimensioned(2);
    try { dimensioned.add_to_parameter_space_dimensions(Variables_Set(outside)); }
    catch (const std::invalid_argument&) { return true; }
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(append_parameters_after_solving_variable_problem);
  DO_TEST(append_alternating_variable_parameter_pairs);
  DO_TEST(extend_solved_problem_with_additional_bounded_variable);
  DO_TEST(inconsistent_variable_equalities_are_unsatisfiable);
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
  DO_TEST(incremental_equalities_after_initial_pivot);
  DO_TEST(incremental_equalities_with_reversed_rows);
  DO_TEST(incremental_equalities_with_sparse_parameters);
  DO_TEST(incremental_equalities_with_parameter_residues);
  DO_TEST(incremental_equalities_after_appending_variable);
  DO_TEST(incremental_equalities_after_appending_parameter);
  DO_TEST(incremental_equalities_inserted_in_one_batch);
  DO_TEST(incremental_equalities_with_initial_aggregate);
  DO_TEST(bounded_reciprocal_lower_rows);
  DO_TEST(bounded_opposing_signed_rows);
  DO_TEST(bounded_paired_equality_residues);
  DO_TEST(bounded_shared_third_residues);
  DO_TEST(bounded_nested_third_residues);
  DO_TEST(bounded_coupled_upper_rows);
  DO_TEST(bounded_equality_and_window_rows);
  DO_TEST(bounded_translated_third_residues);
  DO_TEST(bounded_adjacent_fifth_residues);
  DO_TEST(bounded_piecewise_difference_regions);
  DO_TEST(bounded_diophantine_pair_regions);
  DO_TEST(bounded_canceled_parameter_context);
  DO_TEST(bounded_reversed_coupled_rows);
  DO_TEST(bounded_signed_and_upper_rows);
  DO_TEST(bounded_equality_slack_regions);
  DO_TEST(bounded_redundant_signed_equalities);
  DO_TEST(cached_odd_and_even_parity_queries_preserve_solved_status);
  DO_TEST(unused_appended_dimensions_preserve_odd_parity_infeasibility);
  DO_TEST(fresh_unused_parameter_promotion_preserves_odd_parity_infeasibility);
  DO_TEST(additional_compatible_rows_cannot_revive_odd_parity_problems);
  DO_TEST(copied_assigned_and_swapped_infeasibility_is_independent_of_clear);
  DO_TEST(processed_parameter_reselection_preserves_solution);
  DO_TEST(processed_decision_parameter_promotion_is_rejected);
END_MAIN
