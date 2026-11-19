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
#include <ranges>
#include <initializer_list>
#include <sstream>
#include <array>
#include <vector>

#include <memory>
#include <type_traits>
#include <utility>

namespace {

template <typename T>
concept Has_Artificial_Parameter_Begin = requires(T&& value) {
  std::forward<T>(value).art_parameter_begin();
};
template <typename T>
concept Has_Artificial_Parameter_End = requires(T&& value) {
  std::forward<T>(value).art_parameter_end();
};
template <typename T>
concept Has_Parametric_Value = requires(T&& value) {
  std::forward<T>(value).parametric_values(Variable(0));
};
template <typename T>
concept Has_Child_Node = requires(T&& value) {
  std::forward<T>(value).child_node(true);
};

template <typename T>
constexpr bool artificial_parameters_require_lvalues =
  Has_Artificial_Parameter_Begin<T&> && Has_Artificial_Parameter_Begin<const T&>
  && Has_Artificial_Parameter_End<T&> && Has_Artificial_Parameter_End<const T&>
  && !Has_Artificial_Parameter_Begin<T> && !Has_Artificial_Parameter_Begin<const T>
  && !Has_Artificial_Parameter_End<T> && !Has_Artificial_Parameter_End<const T>;

/*! @verifies PPL-SPEC-001497
    @verifies PPL-SPEC-001503
    @verifies PPL-SPEC-001504 Checks lvalue admission and rvalue rejection for
    node-owned iterators, expressions and child pointers.
*/
bool
node_owned_borrows_require_lvalues() {
  static_assert(artificial_parameters_require_lvalues<PIP_Tree_Node>);
  static_assert(artificial_parameters_require_lvalues<PIP_Solution_Node>);
  static_assert(artificial_parameters_require_lvalues<PIP_Decision_Node>);
  static_assert(Has_Parametric_Value<PIP_Solution_Node&>);
  static_assert(Has_Parametric_Value<const PIP_Solution_Node&>);
  static_assert(!Has_Parametric_Value<PIP_Solution_Node>);
  static_assert(!Has_Parametric_Value<const PIP_Solution_Node>);
  static_assert(Has_Child_Node<PIP_Decision_Node&>);
  static_assert(Has_Child_Node<const PIP_Decision_Node&>);
  static_assert(!Has_Child_Node<PIP_Decision_Node>);
  static_assert(!Has_Child_Node<const PIP_Decision_Node>);
  static_assert(std::is_same_v<decltype(std::declval<PIP_Decision_Node&>()
                                       .child_node(true)), PIP_Tree_Node*>);
  static_assert(std::is_same_v<decltype(std::declval<const PIP_Decision_Node&>()
                                       .child_node(true)), const PIP_Tree_Node*>);
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
solve_coupled_parameter_equality_problem() {
  Variable X1(0);
  Variable X2(1);
  Variable I0(2);
  Variable J0(3);
  Variable N(4);
  Variables_Set params(I0, N);

  Constraint_System cs;
  cs.insert(-X1 + N - 1 >= 0);
  cs.insert(X1 - X2 >= 0);
  cs.insert(X1 + I0 == N);
  cs.insert(X2 + J0 - N - 1 >= 0);
  cs.insert(I0 >= 1);
  cs.insert(N >= 1);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  return ok;
}

/*!
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001497
  @verifies PPL-SPEC-001503
  @verifies PPL-SPEC-001504
*/
bool
solution_tree_matches_piecewise_lexicographic_oracle() {
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System problem_constraints;
  problem_constraints.insert(3*j >= -2*i+8);
  problem_constraints.insert(j <= 4*i - 4);
  problem_constraints.insert(j <= m);
  //problem_constraints.insert(j >= 0);
  problem_constraints.insert(i <= n);

  PIP_Problem pip(problem_constraints.space_dimension(),
                  problem_constraints.begin(), problem_constraints.end(),
                  params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);

    // Programmatically check the expected solution.
    const PIP_Decision_Node* root = solution->as_decision();
    if (root == nullptr) {
      return false;
    }
    {
      // Check the root node.
      if (root->art_parameter_count() != 0) {
        return false;
      }
      const Constraint_System& cs = root->constraints();
      if (std::distance(cs.begin(), cs.end()) != 1) {
        return false;
      }
      const Constraint& c = *cs.begin();
      if (!(c.is_inequality()
            && c.coefficient(n) == 1
            && c.coefficient(m) == 0
            && c.inhomogeneous_term() == -2)) {
        return false;
      }
    }
    if (root->child_node(true) == nullptr || root->child_node(false) != nullptr) {
      return false;
    }
    const PIP_Decision_Node* t_child = root->child_node(true)->as_decision();
    if (t_child == nullptr) {
      return false;
    }
    {
      // Check t_child node context.
      if (t_child->art_parameter_count() != 0) {
        return false;
      }
      const Constraint_System& cs = t_child->constraints();
      if (std::distance(cs.begin(), cs.end()) != 1) {
        return false;
      }
      const Constraint& c = *cs.begin();
      if (!(c.is_inequality()
            && c.coefficient(n) == 0
            && c.coefficient(m) == 1
            && c.inhomogeneous_term() == -2)) {
        return false;
      }
      // Dummy print of (non-root) tree node to increase code coverage.
      using namespace IO_Operators;
      nout << "\nPrinting the root's true child subtree:\n";
      nout << (*t_child) << endl;
    }
    if (t_child->child_node(true) == nullptr || t_child->child_node(false) == nullptr) {
      return false;
    }
    const PIP_Solution_Node* t_t_child
      = t_child->child_node(true)->as_solution();
    if (t_t_child == nullptr) {
      return false;
    }
    {
      // Check t_t_child node.
      if (t_t_child->art_parameter_count() != 0) {
        return false;
      }
      const Constraint_System& cs = t_t_child->constraints();
      if (std::distance(cs.begin(), cs.end()) != 0) {
        return false;
      }
      const Linear_Expression& v_i = t_t_child->parametric_values(i);
      if (!(v_i.coefficient(n) == 0
            && v_i.coefficient(m) == 0
            && v_i.inhomogeneous_term() == 2)) {
        return false;
      }
      const Linear_Expression& v_j = t_t_child->parametric_values(j);
      if (!(v_j.coefficient(n) == 0
            && v_j.coefficient(m) == 0
            && v_j.inhomogeneous_term() == 2)) {
        return false;
      }
    }
    const PIP_Solution_Node* t_f_child
      = t_child->child_node(false)->as_solution();
    if (t_f_child == nullptr) {
      return false;
    }
    {
      // Check t_f_child node.
      // Check artificial parameter.
      if (t_f_child->art_parameter_count() != 1) {
        return false;
      }
      const PIP_Tree_Node::Artificial_Parameter& ap
        = *(t_f_child->art_parameter_begin());
      if (!(ap.coefficient(n) == 0
            && ap.coefficient(m) == 1
            && ap.denominator() == 2)) {
        return false;
      }
      // Check context.
      const Constraint_System& cs = t_f_child->constraints();
      if (std::distance(cs.begin(), cs.end()) != 1) {
        return false;
      }
      const Constraint& c = *cs.begin();
      if (!(c.is_inequality()
            && c.coefficient(n) == 2
            && c.coefficient(m) == 3
            && c.inhomogeneous_term() == -8)) {
        return false;
      }
      // Check parametric values.
      Variable art_p(4);
      const Linear_Expression& v_i = t_f_child->parametric_values(i);
      if (!(v_i.coefficient(n) == 0
            && v_i.coefficient(m) == -1
            && v_i.coefficient(art_p) == -1
            && v_i.inhomogeneous_term() == 4)) {
        return false;
      }
      const Linear_Expression& v_j = t_f_child->parametric_values(j);
      if (!(v_j.coefficient(n) == 0
            && v_j.coefficient(m) == 1
            && v_j.coefficient(art_p) == 0
            && v_j.inhomogeneous_term() == 0)) {
        return false;
      }
    }
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
solve_parameterized_coupled_equality() {
  Variable i(0);
  Variable j(1);
  Variable k(2);
  Variable m(3);
  Variable n(4);
  Variables_Set params(k, n);

  Constraint_System cs;
  cs.insert(i <= m);
  cs.insert(j <= n);
  cs.insert(2*i+j == 2*m+n-k);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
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
copy_solved_tree_owns_independent_nodes() {
  Variable i(0);
  Variable j(1);
  Variable k(2);
  Variable m(3);
  Variable n(4);
  Variables_Set params(k, n);

  Constraint_System cs;
  cs.insert(i <= m);
  cs.insert(j <= n);
  cs.insert(2*i+j == 2*m+n-k);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  // Test copy constructor.
  {
    PIP_Problem pip_copy = pip;
    // Here we call the destructor of pip_copy
    // and we also destroy the (copied) solution tree of pip_copy.
    const PIP_Tree solution = pip_copy.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
parameter_context_lower_bound_simplifies_solution() {
  Variable i(0);
  Variable j(1);
  Variable m(2);
  Variable n(3);
  Variables_Set params(m, n);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(i <= n);
  cs.insert(j <= m);
  cs.insert(n >= 3);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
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
add_odd_equality_with_even_coefficients_is_infeasible() {
  Variable i(0);
  Variable n(1);
  Variables_Set params(n);

  Constraint_System cs;
  cs.insert(4*i + 2*n == 1);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == UNFEASIBLE_PIP_PROBLEM);
  if (ok)
    pip.print_solution(nout);

  return ok;
}

/*!
  @verifies PPL-SPEC-001488
*/
bool
incremental_constraint_addition_reoptimizes_tree() {
  Variable i(0);
  Variable j(1);
  Variable m(2);
  Variable n(3);
  Variables_Set params(m, n);

  PIP_Problem pip(4);
  pip.add_to_parameter_space_dimensions(params);

  pip.add_constraint(3*j >= -2*i+8);
  pip.add_constraint(j <= 4*i - 4);
  pip.add_constraint(i <= n);
  pip.add_constraint(n >= 3);
  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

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
max_column_strategy_solves_then_clear_resets_problem() {
  Variable i(0);
  Variable j(1);
  Variable m(2);
  Variable n(3);
  Variables_Set params(m, n);

  PIP_Problem pip(4);
  pip.add_to_parameter_space_dimensions(params);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(i <= n);
  cs.insert(n >= 3);
  cs.insert(j <= m);

  pip.add_constraints(cs);

  pip.set_control_parameter(PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN);

  bool ok = pip.is_satisfiable();
  if (ok) {
    const PIP_Tree solution = pip.optimizing_solution();
    ok &= solution->OK();
    pip.print_solution(nout);
    pip.clear();
  }

  return ok;
}

/*!
  @verifies PPL-SPEC-001491
*/
bool
deepest_cut_strategy_preserves_piecewise_solution() {
  // Same problem as solution_tree_matches_piecewise_lexicographic_oracle, but using CUTTING_STRATEGY_DEEPEST.
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  //cs.insert(j >= 0);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);
  pip.set_control_parameter(PIP_Problem::CUTTING_STRATEGY_DEEPEST);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  return ok;
}

/*!
  @verifies PPL-SPEC-001491
*/
bool
all_cuts_strategy_preserves_piecewise_solution() {
  // Same problem as solution_tree_matches_piecewise_lexicographic_oracle, but using CUTTING_STRATEGY_ALL.
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  //cs.insert(j >= 0);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);
  pip.set_control_parameter(PIP_Problem::CUTTING_STRATEGY_ALL);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  return ok;
}

/*!
  @verifies PPL-SPEC-001484
*/
bool
zero_dimensional_problem_has_trivial_solution() {
  // 0-dimension trivial PIP problem.
  PIP_Problem pip;

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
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
parameter_only_problem_has_trivial_solution() {
  // Trivial PIP problem, but with 4 parameters.
  PIP_Problem pip;
  pip.add_space_dimensions_and_embed(0, 4);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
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
variable_only_problem_has_trivial_solution() {
  // Trivial PIP problem with 4 variables.
  PIP_Problem pip;
  pip.add_space_dimensions_and_embed(4, 0);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001484
*/
bool
free_variables_and_parameters_have_trivial_solution() {
  // Trivial PIP problem with 4 variables and 4 parameters.
  PIP_Problem pip;
  pip.add_space_dimensions_and_embed(4, 4);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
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
scalar_tautology_preserves_trivial_solution() {
  PIP_Problem pip;
  // Adding trivial satisfiable constraint.
  pip.add_constraint(Linear_Expression(5) == 5);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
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
scalar_contradiction_has_no_solution() {
  PIP_Problem pip;
  // Adding trivial unsatisfiable constraint.
  pip.add_constraint(Linear_Expression(0) == 1);
  bool ok = (pip.solve() == UNFEASIBLE_PIP_PROBLEM);
  if (pip.solution() != nullptr) {
    pip.print_solution(nout);
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
inconsistent_parameter_interval_has_no_solution() {
  PIP_Problem pip;
  pip.add_space_dimensions_and_embed(0, 1);
  // Adding unsatisfiable context constraints.
  Variable n(0);
  pip.add_constraint(n <= 5);
  pip.add_constraint(n >= 10);
  bool ok = (pip.solve() == UNFEASIBLE_PIP_PROBLEM);
  if (pip.solution() != nullptr) {
    pip.print_solution(nout);
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
inconsistent_parameter_equalities_have_no_solution() {
  PIP_Problem pip;
  pip.add_space_dimensions_and_embed(0, 2);
  // Adding unsatisfiable context constraints.
  Variable n(0);
  Variable m(1);
  pip.add_constraint(n == 2);
  pip.add_constraint(m == 2);
  pip.add_constraint(n + m == 3);
  bool ok = (pip.solve() == UNFEASIBLE_PIP_PROBLEM);
  if (pip.solution() != nullptr) {
    pip.print_solution(nout);
  }
  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
incremental_parameter_bound_makes_problem_infeasible() {
  // Same problem as solution_tree_matches_piecewise_lexicographic_oracle, but incrementally adding a parameter constraint
  // making the problem unfeasible.
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  pip.add_constraint(n <= 1);
  ok &= (pip.solve() == UNFEASIBLE_PIP_PROBLEM);

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
incremental_lower_parameter_bound_simplifies_tree() {
  // Same problem as solution_tree_matches_piecewise_lexicographic_oracle, but incrementally adding a parameter constraint
  // making the solution tree simpler.
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  pip.add_constraint(7*m >= 12);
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
incremental_upper_parameter_bound_simplifies_tree() {
  // Same problem as solution_tree_matches_piecewise_lexicographic_oracle, but incrementally adding a parameter constraint
  // making the solution tree simpler.
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  pip.add_constraint(7*m < 12);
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
incremental_combined_parameter_bounds_make_infeasible() {
  // Same problem as solution_tree_matches_piecewise_lexicographic_oracle, but incrementally adding two parameter constraints
  // making the problem infeasible.
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  pip.add_constraint(7*m < 12);
  pip.add_constraint(2*n + 3*m < 8);
  ok &= (pip.solve() == UNFEASIBLE_PIP_PROBLEM);

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
incremental_parameter_cut_removes_decision_level() {
  // Same problem as solution_tree_matches_piecewise_lexicographic_oracle, but incrementally adding a parameter constraint
  // removing one level in the decision tree.
  Variable i(0);
  Variable j(1);
  Variable n(2);
  Variable m(3);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  pip.add_constraint(7*n >= 10);
  ok &= (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  return ok;
}

/*!
  @verifies PPL-SPEC-001492
*/
bool
big_parameter_supports_negative_lexicographic_minimum() {
  // Minimization problem, using the big parameter trick to allow the
  // variables to be negative.
  Variable x(0);
  Variable y(1);
  Variable p(2);
  Variable M(3);
  Variables_Set params(p, M);

  Constraint_System cs;
  cs.insert(y - M >= -2*x + 2*M - 4);     // y >= -2*x - 4
  cs.insert(2*y - 2*M <= x - M + 2*p);    // 2*y <= x + 2*p

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);
  pip.set_big_parameter_dimension(3);     // M is the big parameter

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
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
substituted_variables_support_lexicographic_maximum() {
  // Lexicographical maximization, using variable substitution.
  Variable x(0);
  Variable y(1);
  Variable p(2);
  Variable M(3);
  Variables_Set params(p, M);

  Constraint_System cs;
  cs.insert(M - y >= 2*M - 2*x - 4);      // y >= 2*x - 4
  cs.insert(M - y <= -M + x + p);         // y <= -x + p

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);
  pip.set_big_parameter_dimension(3);     // M is the big parameter

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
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
solution_node_preserves_two_context_constraints() {
  // Problem generating a solution node with two context constraints.
  Variable x(0);
  Variable y(1);
  Variable p(2);
  Variable q(3);
  Variables_Set params(p, q);

  Constraint_System cs;
  cs.insert(x + p <= 2);
  cs.insert(y + q <= 1);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  if (ok) {
    const PIP_Tree solution = pip.solution();
    ok &= solution->OK();
    pip.print_solution(nout);
  }

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001491
  @verifies PPL-SPEC-001499
  @verifies PPL-SPEC-001504
*/
Coefficient
evaluate_pip_expression(const Linear_Expression& expression,
                        const std::vector<Coefficient>& values) {
  Coefficient result = expression.inhomogeneous_term();
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    result += *i * values.at(i.variable().id());
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001491
*/
template <std::size_t Num_Variables>
bool
evaluate_pip_tree(const PIP_Tree_Node* node, std::vector<Coefficient> values,
                  std::array<Coefficient, Num_Variables>& answer) {
  if (node == nullptr) {
    return false;
  }
  // Artificial parameters follow the original dimensions and those introduced
  // by ancestors.  Their positive denominators specify mathematical floors.
  for (auto& parameter :
       std::ranges::subrange(node->art_parameter_begin(),
                             node->art_parameter_end())) {
    const Coefficient numerator = evaluate_pip_expression(parameter, values);
    const Coefficient& denominator = parameter.denominator();
    Coefficient quotient = numerator / denominator;
    if (numerator < 0 && numerator % denominator != 0) {
      --quotient;
    }
    values.push_back(quotient);
  }
  bool guard = true;
  const Constraint_System& constraints = node->constraints();
  for (auto& element : constraints) {
    const Coefficient value
      = evaluate_pip_expression(Linear_Expression(element.expression()),
                                values);
    if (element.is_equality() ? value != 0
                        : (element.is_strict_inequality()
                           ? value <= 0 : value < 0)) {
      guard = false;
      break;
    }
  }
  if (const PIP_Decision_Node* decision = node->as_decision()) {
    return evaluate_pip_tree(decision->child_node(guard), values, answer);
  }
  if (!guard) {
    return false;
  }
  const PIP_Solution_Node* solution = node->as_solution();
  if (solution == nullptr) {
    throw std::runtime_error("unknown PIP node kind");
  }
  for (dimension_type i = 0; i != Num_Variables; ++i) {
    answer.at(i)
      = evaluate_pip_expression(solution->parametric_values(Variable(i)), values);
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
check_pivot_strategies(bool reverse) {
  const Variable x(0), y(1), p(2), q(3);
  const std::array<Constraint, 3> rows
    = {{2*x + y >= p, x + 2*y >= q, x + y <= 6}};
  for (bool maximum : {false, true}) {
    PIP_Problem problem(4);
    problem.add_to_parameter_space_dimensions(Variables_Set(p, q));
    problem.set_control_parameter(
      maximum ? PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN
              : PIP_Problem::PIVOT_ROW_STRATEGY_FIRST);
    if (reverse) {
      for (const auto& row : std::views::reverse(rows)) {
        problem.add_constraint(row);
      }
    }
    else {
      for (const Constraint& row : rows) {
        problem.add_constraint(row);
      }
    }
    problem.add_constraint(p <= 12);
    problem.add_constraint(q <= 12);
    if (problem.solve() != OPTIMIZED_PIP_PROBLEM
        || problem.solution() == nullptr || !problem.solution()->OK()) {
      return false;
    }
    int feasible_count = 0;
    int infeasible_count = 0;
    for (int pv = 0; pv <= 12; ++pv) {
      for (int qv = 0; qv <= 12; ++qv) {
        bool expected = false;
        int expected_x = 0, expected_y = 0;
        // PIP variables are nonnegative integers.  Thus x+y <= 6 makes
        // this enumeration complete; its order selects the lexical minimum.
        for (int xv = 0; xv <= 6 && !expected; ++xv) {
          for (int yv = 0; yv <= 6 - xv; ++yv) {
            if (2*xv + yv >= pv && xv + 2*yv >= qv) {
              expected = true;
              expected_x = xv;
              expected_y = yv;
              break;
            }
          }
        }
        if (expected) {
          ++feasible_count;
        }
        else {
          ++infeasible_count;
        }
        std::vector<Coefficient> values(4);
        values.at(p.id()) = pv;
        values.at(q.id()) = qv;
        std::array<Coefficient, 2> answer;
        const bool feasible
          = evaluate_pip_tree(problem.solution(), values, answer);
        if (feasible != expected
            || (feasible
                && (answer[0] != expected_x || answer[1] != expected_y))) {
          nout << "pivot mismatch: reverse " << reverse << ", maximum "
               << maximum << ", p " << pv << ", q " << qv
               << ", expected " << expected << " (" << expected_x << ','
               << expected_y << "), got " << feasible << " (" << answer[0]
               << ',' << answer[1] << ')' << endl;
          return false;
        }
      }
    }
    nout << "pivot oracle: reverse " << reverse << ", maximum " << maximum
         << ", feasible " << feasible_count << ", infeasible "
         << infeasible_count << endl;
    if (feasible_count == 0 || infeasible_count == 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001491
*/
bool
pivot_strategies_agree_for_original_constraint_order() {
  return check_pivot_strategies(false);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
pivot_strategies_agree_for_reversed_constraint_order() {
  return check_pivot_strategies(true);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
check_sparse_pivot_rows(int offset, int parameter_min) {
  const Variable w(0), x(1), y(2), p(3), q(4);
  for (bool reverse : {false, true}) {
    for (bool maximum : {false, true}) {
      PIP_Problem problem(5);
      problem.add_to_parameter_space_dimensions(Variables_Set(p, q));
      problem.set_control_parameter(
        maximum ? PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN
                : PIP_Problem::PIVOT_ROW_STRATEGY_FIRST);
      // The independent leading row and disjoint parameter supports exercise
      // sparse pivot comparisons with zero factors and exhausted iterators.
      problem.add_constraint(w <= 1);
      if (reverse) {
        problem.add_constraint(y >= q + offset);
        problem.add_constraint(x >= p + offset);
      }
      else {
        problem.add_constraint(x >= p + offset);
        problem.add_constraint(y >= q + offset);
      }
      problem.add_constraint(x + y <= 6);
      if (parameter_min != 0) {
        problem.add_constraint(p >= parameter_min);
        problem.add_constraint(q >= parameter_min);
      }
      problem.add_constraint(p <= 3);
      problem.add_constraint(q <= 3);
      nout << "sparse pivot solve: offset " << offset << ", reverse "
           << reverse << ", maximum " << maximum << endl;
      if (problem.solve() != OPTIMIZED_PIP_PROBLEM
          || problem.solution() == nullptr || !problem.solution()->OK()) {
        return false;
      }
      int feasible_count = 0;
      int infeasible_count = 0;
      for (int pv = parameter_min; pv <= 3; ++pv) {
        for (int qv = parameter_min; qv <= 3; ++qv) {
          bool expected = false;
          std::array<Coefficient, 3> expected_answer;
          // All variables are nonnegative.  The bounds w<=1 and x+y<=6
          // make the lexical enumeration complete, including infeasibility.
          for (int wv = 0; wv <= 1 && !expected; ++wv) {
            for (int xv = 0; xv <= 6 && !expected; ++xv) {
              for (int yv = 0; yv <= 6 - xv; ++yv) {
                if (xv >= pv + offset && yv >= qv + offset) {
                  expected = true;
                  expected_answer = {{wv, xv, yv}};
                  break;
                }
              }
            }
          }
          if (expected) {
            ++feasible_count;
          }
          else {
            ++infeasible_count;
          }
          std::vector<Coefficient> values(5);
          values.at(p.id()) = pv;
          values.at(q.id()) = qv;
          std::array<Coefficient, 3> answer;
          const bool feasible
            = evaluate_pip_tree(problem.solution(), values, answer);
          if (feasible != expected || (feasible && answer != expected_answer)) {
            nout << "sparse pivot mismatch: p " << pv << ", q " << qv
                 << ", expected " << expected << ", got " << feasible
                 << endl;
            return false;
          }
        }
      }
      nout << "sparse pivot oracle: offset " << offset << ", reverse "
           << reverse << ", maximum " << maximum << ", feasible "
           << feasible_count << ", infeasible " << infeasible_count << endl;
      if (feasible_count != (offset == 1 ? 13 : 9)
          || infeasible_count != (offset == 1 ? 3 : 0)) {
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
sparse_pivot_row_comparison_with_left_trailing_zero() {
  return check_sparse_pivot_rows(1, 0);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
sparse_pivot_row_comparison_with_right_trailing_zero() {
  return check_sparse_pivot_rows(0, 1);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
bounded_two_parameter_model_matches_lexicographic_enumeration() {
  const Variable x(0), y(1), p(2), q(3);
  for (bool maximum : {false, true}) {
    PIP_Problem problem(4);
    problem.add_to_parameter_space_dimensions(Variables_Set(p, q));
    problem.set_control_parameter(
      maximum ? PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN
              : PIP_Problem::PIVOT_ROW_STRATEGY_FIRST);
    problem.add_constraint(x >= q);
    problem.add_constraint(x + y >= p);
    problem.add_constraint(x + y <= 6);
    problem.add_constraint(p >= 1);
    problem.add_constraint(q >= 1);
    problem.add_constraint(p <= 3);
    problem.add_constraint(q <= 3);
    if (problem.solve() != OPTIMIZED_PIP_PROBLEM
        || problem.solution() == nullptr || !problem.solution()->OK()) {
      return false;
    }
    if (maximum) {
      // The row-first comparison encounters q in the x>=q row before p
      // in the x+y>=p row.  It chooses the x+y>=p pivot first, producing
      // the p-q>=0 guard.  A column-first comparison reverses this guard,
      // although both trees describe the same optimal solutions.
      const PIP_Decision_Node* root = problem.solution()->as_decision();
      if (root == nullptr || root->art_parameter_count() != 0) {
        return false;
      }
      const Constraint_System& guards = root->constraints();
      if (std::distance(guards.begin(), guards.end()) != 1) {
        return false;
      }
      const Constraint& guard = *guards.begin();
      if (!guard.is_inequality() || guard.coefficient(p) != 1
          || guard.coefficient(q) != -1 || guard.inhomogeneous_term() != 0) {
        print_constraints(guards, "*** unexpected pivot-priority guard ***");
        return false;
      }
    }
    for (int pv = 1; pv <= 3; ++pv) {
      for (int qv = 1; qv <= 3; ++qv) {
        bool expected = false;
        std::array<Coefficient, 2> expected_answer;
        // Nonnegativity and x+y<=6 bound this complete lexical enumeration.
        for (int xv = 0; xv <= 6 && !expected; ++xv) {
          for (int yv = 0; yv <= 6 - xv; ++yv) {
            if (xv >= qv && xv + yv >= pv) {
              expected = true;
              expected_answer = {{xv, yv}};
              break;
            }
          }
        }
        std::vector<Coefficient> values(4);
        values.at(p.id()) = pv;
        values.at(q.id()) = qv;
        std::array<Coefficient, 2> answer;
        if (!expected || !evaluate_pip_tree(problem.solution(), values, answer)
            || answer != expected_answer) {
          return false;
        }
      }
    }
    nout << "pivot-priority oracle: maximum " << maximum
         << ", checked 9" << endl;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
template <typename Predicate>
bool
check_bounded_pivot_model(const std::array<Constraint, 3>& inequalities,
                          const Predicate& satisfies, int expected_feasible) {
  const Variable x(0), y(1), z(2), p(3), q(4);
  const std::array<Constraint, 4> rows
    = {{inequalities[0], inequalities[1], inequalities[2], x + y + z <= 5}};
  for (bool reverse : {false, true}) {
    for (bool maximum : {false, true}) {
      PIP_Problem problem(5);
      problem.add_to_parameter_space_dimensions(Variables_Set(p, q));
      problem.set_control_parameter(
        maximum ? PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN
                : PIP_Problem::PIVOT_ROW_STRATEGY_FIRST);
      if (reverse) {
        for (const auto& row : std::views::reverse(rows)) {
          problem.add_constraint(row);
        }
      }
      else {
        for (const Constraint& row : rows) {
          problem.add_constraint(row);
        }
      }
      problem.add_constraint(p >= 1);
      problem.add_constraint(p <= 4);
      problem.add_constraint(q >= 1);
      problem.add_constraint(q <= 4);
      if (problem.solve() != OPTIMIZED_PIP_PROBLEM
          || problem.solution() == nullptr || !problem.solution()->OK()) {
        return false;
      }
      int feasible_count = 0;
      for (int pv = 1; pv <= 4; ++pv) {
        for (int qv = 1; qv <= 4; ++qv) {
          bool expected = false;
          std::array<Coefficient, 3> expected_answer;
          // Nonnegative integer variables and x+y+z<=5 make this lexical
          // enumeration complete.  The predicate uses ordinary arithmetic,
          // independently of the solver's constraints and pivot choices.
          for (int xv = 0; xv <= 5 && !expected; ++xv) {
            for (int yv = 0; yv <= 5 - xv && !expected; ++yv) {
              for (int zv = 0; zv <= 5 - xv - yv; ++zv) {
                if (satisfies(xv, yv, zv, pv, qv)) {
                  expected = true;
                  expected_answer = {{xv, yv, zv}};
                  break;
                }
              }
            }
          }
          feasible_count += expected;
          std::vector<Coefficient> values(5);
          values.at(p.id()) = pv;
          values.at(q.id()) = qv;
          std::array<Coefficient, 3> answer;
          const bool feasible
            = evaluate_pip_tree(problem.solution(), values, answer);
          if (feasible != expected || (feasible && answer != expected_answer)) {
            nout << "bounded pivot mismatch: reverse " << reverse
                 << ", maximum " << maximum << ", p " << pv << ", q " << qv
                 << ", expected " << expected << ", got " << feasible << endl;
            return false;
          }
        }
      }
      nout << "bounded pivot oracle: reverse " << reverse << ", maximum "
           << maximum << ", feasible " << feasible_count << ", infeasible "
           << 16 - feasible_count << endl;
      if (feasible_count != expected_feasible) {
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
proportional_pivot_rows_handle_integer_rounding() {
  const Variable x(0), y(1), p(3), q(4);
  // Proportional rows give equal pivot ratios, including odd p where the
  // integer optimum requires rounding up.
  return check_bounded_pivot_model(
    {{2*x >= p, 4*x >= 2*p, y >= q}},
    [](int xv, int yv, int, int pv, int qv) {
      return 2*xv >= pv && 4*xv >= 2*pv && yv >= qv;
    }, 14);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
independent_pivot_columns_compare_parameter_bounds() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  // Independent lower bounds compare distinct columns after a pivot.
  return check_bounded_pivot_model(
    {{x >= p, y >= q, z >= p + q}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return xv >= pv && yv >= qv && zv >= pv + qv;
    }, 1);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
overlapping_pivot_columns_compare_implicit_zero() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  // Overlapping columns and parameter supports exercise a trailing zero
  // entry during the sparse parameter comparison.
  return check_bounded_pivot_model(
    {{x + y >= p, x + z >= q, y + z >= p + q}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return xv + yv >= pv && xv + zv >= qv && yv + zv >= pv + qv;
    }, 10);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
nonbasic_row_comparisons_preserve_shared_column() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  // The shared x column and distinct constants exercise comparisons through
  // nonbasic rows.  Every parameter pair in this family is feasible.
  return check_bounded_pivot_model(
    {{x >= p, x + y >= q, x + z >= q + 1}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return xv >= pv && xv + yv >= qv && xv + zv >= qv + 1;
    }, 16);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
cancelled_parameter_coefficient_compares_with_sparse_zero() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  // Coupled lower bounds compare a cancelled parameter coefficient against
  // an implicit sparse zero, then continue past a zero ratio.
  return check_bounded_pivot_model(
    {{x - y - z >= p, y >= q, z >= p}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return xv - yv - zv >= pv && yv >= qv && zv >= pv;
    }, 1);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
reconstructed_pivot_row_has_equal_ratios() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  // Only the first row initially needs a pivot.  Substituting x=p+y+z
  // makes the other rows y-z>=p+q-4 and z-y>=p+q-4.  Comparing their
  // pivots gives equal ratios in the reconstructed row for x.
  return check_bounded_pivot_model(
    {{x - y - z >= p, -x + 2*y >= q - 4, -x + 2*z >= q - 4}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return xv - yv - zv >= pv && -xv + 2*yv >= qv - 4
        && -xv + 2*zv >= qv - 4;
    }, 6);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
reconstructed_pivot_row_has_distinct_ratios() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  // Changing the last coefficient breaks the ratio equality, while both
  // competing columns still occur in the reconstructed row for x.
  return check_bounded_pivot_model(
    {{x - y - z >= p, -x + 2*y >= q - 4, -x + 3*z >= q - 4}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return xv - yv - zv >= pv && -xv + 2*yv >= qv - 4
        && -xv + 3*zv >= qv - 4;
    }, 6);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
reconstructed_pivot_row_has_one_nonzero_competing_entry() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  // After x=p+y, the reconstructed x row contains the y column but not
  // the z column.  The two insertion orders exercise both orientations
  // of a column comparison with only one nonzero reconstructed entry.
  return check_bounded_pivot_model(
    {{x - y >= p, -x + 2*y >= q - 4, -x + 2*z >= q - 4}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return xv - yv >= pv && -xv + 2*yv >= qv - 4
        && -xv + 2*zv >= qv - 4;
    }, 8);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
nonunit_pivot_preserves_rescaled_parameter_coefficients() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  // The nonunit x pivot has a constant and two parameter coefficients.
  // Eliminating x from the next row can rescale the tableau while its
  // parameter columns are still being updated.  Subsequent products must
  // observe the scaled coefficient instead of an earlier value snapshot.
  return check_bounded_pivot_model(
    {{2*x >= p + q + 1, x + y >= p + q - 1, z >= 1}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return 2*xv >= pv + qv + 1 && xv + yv >= pv + qv - 1 && zv >= 1;
    }, 10);
}


// Evaluate public solution-tree expressions, without depending on the number
// or position of decisions, cuts, or artificial parameters in the tree.
/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
check_residue_pair(PIP_Problem& problem, int nv, int mv,
                   int expected_x, int expected_y,
                   bool expected_feasible = true) {
  const PIP_Tree tree = problem.optimizing_solution();
  if (!problem.OK() || (tree != nullptr && !tree->OK())) {
    return false;
  }
  std::vector<Coefficient> values(problem.space_dimension());
  values.at(2) = nv;
  if (values.size() == 4) {
    values.at(3) = mv;
  }
  std::array<Coefficient, 2> answer = {{0, 0}};
  const bool feasible = evaluate_pip_tree(tree, values, answer);
  if (feasible != expected_feasible
      || (feasible
          && (answer.at(0) != expected_x || answer.at(1) != expected_y))) {
    nout << "residue oracle: n=" << nv << ", m=" << mv
         << ", expected " << expected_feasible << " (" << expected_x
         << ',' << expected_y << "), got " << feasible;
    if (feasible) {
      nout << " (" << answer.at(0) << ',' << answer.at(1) << ')';
    }
    nout << endl;
    return false;
  }
  return true;
}

/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
int
nonnegative_ceiling(int numerator, int denominator) {
  return numerator <= 0 ? 0 : (numerator + denominator - 1) / denominator;
}

/*!
  \brief Check shared ceiling residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
shared_ceiling_residues() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x >= n);
  problem.add_constraint(3*y >= n);
  bool ok = true;
  for (int nv = 0; nv <= 12; ++nv) {
    const int ceiling = (nv + 2) / 3;
    ok &= check_residue_pair(problem, nv, 0, ceiling, ceiling);
  }
  return ok;
}

/*!
  \brief Check shifted ceiling residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
shifted_ceiling_residues() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x >= n + 1);
  problem.add_constraint(3*y >= n + 4);
  bool ok = true;
  for (int nv = 0; nv <= 12; ++nv) {
    const int first = (nv + 3) / 3;
    ok &= check_residue_pair(problem, nv, 0, first, first + 1);
  }
  return ok;
}

/*!
  \brief Check zero constant divisibility.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
zero_constant_divisibility() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x == n);
  problem.add_constraint(3*y >= n);
  bool ok = true;
  for (int nv = 0; nv <= 12; ++nv) {
    ok &= check_residue_pair(problem, nv, 0, nv / 3, nv / 3,
                             nv % 3 == 0);
  }
  return ok;
}

/*!
  \brief Check lexical parity equation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
lexical_parity_equation() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x + 2*y == n);
  bool ok = true;
  for (int nv = 0; nv <= 18; ++nv) {
    // An even n admits x=0; an odd n requires the smallest odd x=1.
    // The sole nonnegative integer exception is n=1.
    const int first = nv % 2;
    ok &= check_residue_pair(problem, nv, 0, first, (nv - 3*first) / 2,
                             nv != 1);
  }
  return ok;
}

/*!
  \brief Check lexical three residue equation.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
lexical_three_residue_equation() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(2*x + 3*y == n);
  bool ok = true;
  for (int nv = 0; nv <= 18; ++nv) {
    // 2*x == n (mod 3): the least residue is (2*n) mod 3.
    const int first = (2*nv) % 3;
    ok &= check_residue_pair(problem, nv, 0, first, (nv - 2*first) / 3,
                             nv != 1);
  }
  return ok;
}

/*!
  \brief Check chained exact residues.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
chained_exact_residues() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(2*x == n);
  problem.add_constraint(3*y == x);
  bool ok = true;
  for (int nv = 0; nv <= 18; ++nv) {
    ok &= check_residue_pair(problem, nv, 0, nv / 2, nv / 6,
                             nv % 6 == 0);
  }
  return ok;
}

/*!
  \brief Check capped donor lexical choice.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
capped_donor_lexical_choice() {
  const Variable x(0), y(1), n(2), m(3);
  PIP_Problem problem(4);
  problem.add_to_parameter_space_dimensions(Variables_Set(n, m));
  problem.add_constraint(2*x + 3*y >= n);
  problem.add_constraint(y <= m);
  bool ok = true;
  for (int nv = 0; nv <= 18; ++nv) {
    for (int mv = 0; mv <= 5; ++mv) {
      // Minimizing x first uses the largest permitted donor y=m.
      // Having fixed x, minimize y subject to the remaining lower bound.
      const int first = nonnegative_ceiling(nv - 3*mv, 2);
      const int second = nonnegative_ceiling(nv - 2*first, 3);
      ok &= check_residue_pair(problem, nv, mv, first, second);
    }
  }
  return ok;
}

/*!
  \brief Check shifted zero solution regions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
shifted_zero_solution_regions() {
  const Variable x(0), y(1), n(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(n));
  problem.add_constraint(3*x >= n - 4);
  problem.add_constraint(3*y >= n - 1);
  bool ok = true;
  for (int nv = 0; nv <= 12; ++nv) {
    ok &= check_residue_pair(problem, nv, 0,
                             nonnegative_ceiling(nv - 4, 3),
                             nonnegative_ceiling(nv - 1, 3));
  }
  return ok;
}

/*!
  \brief Check capped donor cut strategies.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
capped_donor_cut_strategies() {
  const Variable x(0), y(1), n(2), m(3);
  bool ok = true;
  for (const auto strategy : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                              PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                              PIP_Problem::CUTTING_STRATEGY_ALL}) {
    PIP_Problem problem(4);
    problem.add_to_parameter_space_dimensions(Variables_Set(n, m));
    problem.set_control_parameter(strategy);
    problem.add_constraint(2*x + 3*y >= n + 1);
    problem.add_constraint(y <= m);
    for (int nv = 0; nv <= 12; ++nv) {
      for (int mv = 0; mv <= 3; ++mv) {
        const int first = nonnegative_ceiling(nv + 1 - 3*mv, 2);
        const int second = nonnegative_ceiling(nv + 1 - 2*first, 3);
        ok &= check_residue_pair(problem, nv, mv, first, second);
      }
    }
  }
  return ok;
}


/*!
  \brief Check artificial parameter assignment preserves normalized ratio.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001500
*/
bool
artificial_parameter_assignment_preserves_normalized_ratio() {
  typedef PIP_Tree_Node::Artificial_Parameter Parameter;
  const Variable p(0), q(1);
  Parameter donor(12*p - 18*q + 30, -6);
  Parameter target(p + 1, 7);
  Parameter& assigned = (target = donor);
  if (&assigned != &target || target.denominator() != 1
      || target.space_dimension() != 2
      || target.coefficient(p) != -2 || target.coefficient(q) != 3
      || target.inhomogeneous_term() != -5 || !target.OK()) {
    return false;
  }
  donor = Parameter(5*p - q + 2, 3);
  const Parameter& alias = target;
  target = alias;
  return donor.denominator() == 3 && donor.coefficient(p) == 5
    && target.denominator() == 1 && target.coefficient(p) == -2
    && target.coefficient(q) == 3 && target.inhomogeneous_term() == -5
    && donor.OK() && target.OK();
}

/*!
  \brief Check artificial parameter large assignment retains owned numerator.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001500
*/
bool
artificial_parameter_large_assignment_retains_owned_numerator() {
  typedef PIP_Tree_Node::Artificial_Parameter Parameter;
  const Variable p(0);
  Coefficient large = 1;
#ifdef PPL_GMP_INTEGERS
  large <<= 4096;
  large += 3;
#else // !defined(PPL_GMP_INTEGERS)
  large = 31;
#endif // !defined(PPL_GMP_INTEGERS)
  Parameter donor(large*p - 2*large, 7);
  Parameter target;
  target = donor;
  donor = Parameter();
  if (target.denominator() != 7 || target.coefficient(p) != large
      || target.inhomogeneous_term() != -2*large || !target.OK()
      || donor.denominator() != 1 || donor.inhomogeneous_term() != 0) {
    return false;
  }
  target = donor;
  return target.space_dimension() == 0 && target.denominator() == 1
    && target.inhomogeneous_term() == 0 && target.OK() && donor.OK();
}

/*!
  @verifies PPL-SPEC-001499
  @verifies PPL-SPEC-001504
*/
bool
owned_decision_clone_borrows_mutable_branches() {
  const Variable x(0), p(1);
  PIP_Problem owner(2);
  owner.add_to_parameter_space_dimensions(Variables_Set(p));
  owner.add_constraint(x + p >= 3);
  if (owner.solve() != OPTIMIZED_PIP_PROBLEM) {
    return false;
  }
  // The clone owns its children, but retains owner as the problem context.
  // Declare it after owner so destruction preserves that context's lifetime.
  std::unique_ptr<PIP_Tree_Node> clone(owner.solution()->clone());
  PIP_Decision_Node* decision = dynamic_cast<PIP_Decision_Node*>(clone.get());
  if (decision == nullptr || !clone->OK()) {
    return false;
  }
  PIP_Tree_Node* true_branch = decision->child_node(true);
  PIP_Tree_Node* false_branch = decision->child_node(false);
  if (true_branch == nullptr || false_branch == nullptr
      || true_branch == false_branch || !true_branch->OK()
      || !false_branch->OK()) {
    return false;
  }
  const PIP_Decision_Node& const_decision = *decision;
  if (true_branch != const_decision.child_node(true)
      || false_branch != const_decision.child_node(false)) {
    return false;
  }
  for (int parameter = 0; parameter <= 6; ++parameter) {
    // Nonnegativity is implicit in PIP.  The first feasible integer is exact.
    int least = 0;
    while (least + parameter < 3) {
      ++least;
    }
    const std::vector<Coefficient> values = {Coefficient(0),
                                            Coefficient(parameter)};
    std::array<Coefficient, 1> answer;
    if (!evaluate_pip_tree(clone.get(), values, answer)
        || answer[0] != least) {
      return false;
    }
  }
  clone.reset();
  std::array<Coefficient, 1> answer;
  const std::vector<Coefficient> values = {Coefficient(0), Coefficient(2)};
  return owner.OK() && evaluate_pip_tree(owner.solution(), values, answer)
    && answer[0] == 1;
}


// Independent finite integer models: PIP variables are nonnegative and the
// simplex bound x+y+z<=6 makes the lexical enumeration complete (84 tuples).
// Each parameter pair in [0,5]^2 is checked for all three cutting strategies,
// both pivot priorities and three insertion orders; no tree layout is assumed.
/*!
  @verifies PPL-SPEC-001489
*/
template <typename Predicate>
bool
check_bounded_integer_model_strategies(
    const std::array<Constraint, 3>& model_rows,
    const Predicate& satisfies, unsigned expected_feasible_pairs,
    unsigned maximum_parameter_sum = 10) {
  const Variable x(0), y(1), z(2), p(3), q(4);
  const std::array<Constraint, 4> rows
    = {{model_rows.at(0), model_rows.at(1), model_rows.at(2), x+y+z <= 6}};
  for (auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                       PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                       PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (bool maximum : {false, true}) {
      for (unsigned ordering : {0U, 1U, 2U}) {
        PIP_Problem problem(5);
        problem.add_to_parameter_space_dimensions(Variables_Set(p, q));
        problem.set_control_parameter(cutting);
        problem.set_control_parameter(
          maximum ? PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN
                  : PIP_Problem::PIVOT_ROW_STRATEGY_FIRST);
        for (std::size_t i = 0; i != rows.size(); ++i) {
          const std::size_t position = ordering == 1
            ? rows.size()-1-i : (i+(ordering == 2 ? 1U : 0U)) % rows.size();
          problem.add_constraint(rows.at(position));
        }
        problem.add_constraint(p <= 5);
        problem.add_constraint(q <= 5);
        if (problem.solve() != OPTIMIZED_PIP_PROBLEM
            || problem.solution() == nullptr || !problem.OK()
            || !problem.solution()->OK())
          return false;
        unsigned feasible_pairs = 0;
        for (int pv = 0; pv <= 5; ++pv) {
          for (int qv = 0; qv <= 5; ++qv) {
            if (static_cast<unsigned>(pv+qv) > maximum_parameter_sum) {
              // The symbolic tree is defined only inside the initial context.
              // Prove an outside-context assignment infeasible through the
              // public problem interface, rather than evaluating that tree.
              PIP_Problem fixed(problem);
              fixed.add_constraint(p == pv);
              fixed.add_constraint(q == qv);
              if (fixed.solve() != UNFEASIBLE_PIP_PROBLEM
                  || fixed.solution() != nullptr || !fixed.OK())
                return false;
              continue;
            }
            bool expected = false;
            std::array<Coefficient, 3> expected_answer = {{0, 0, 0}};
            for (int xv = 0; xv <= 6 && !expected; ++xv) {
              for (int yv = 0; yv <= 6-xv && !expected; ++yv) {
                for (int zv = 0; zv <= 6-xv-yv; ++zv) {
                  if (satisfies(xv, yv, zv, pv, qv)) {
                    expected = true;
                    expected_answer = {{xv, yv, zv}};
                    break;
                  }
                }
              }
            }
            feasible_pairs += expected ? 1U : 0U;
            std::vector<Coefficient> values(5);
            values.at(p.id()) = pv;
            values.at(q.id()) = qv;
            std::array<Coefficient, 3> answer = {{0, 0, 0}};
            const bool feasible
              = evaluate_pip_tree(problem.solution(), values, answer);
            if (feasible != expected || (feasible && answer != expected_answer)) {
              nout << "bounded model: cutting " << cutting << ", maximum "
                   << maximum << ", ordering " << ordering << ", p=" << pv
                   << ", q=" << qv << ", expected feasible=" << expected
                   << ", got=" << feasible << endl;
              return false;
            }
          }
        }
        if (feasible_pairs != expected_feasible_pairs)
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
bounded_pip_mixed_signed_rows() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  return check_bounded_integer_model_strategies(
    {{2*x-y+z >= p-q, -x+3*y-z >= 2*q-p, x+y-2*z >= p+q-4}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return 2*xv-yv+zv >= pv-qv && -xv+3*yv-zv >= 2*qv-pv
        && xv+yv-2*zv >= pv+qv-4;
    }, 36);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
bounded_pip_coupled_exact_residues() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  return check_bounded_integer_model_strategies(
    {{2*x+3*y == p+2*q, 3*y+2*z == 2*p+q, x-z >= q-p-1}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return 2*xv+3*yv == pv+2*qv && 3*yv+2*zv == 2*pv+qv
        && xv-zv >= qv-pv-1;
    }, 15);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
bounded_pip_opposing_nonunit_pivots() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  return check_bounded_integer_model_strategies(
    {{3*x-y+2*z >= 2*p-q+1, -2*x+4*y-z >= q-p-2,
      -x-y+3*z >= p+q-3}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return 3*xv-yv+2*zv >= 2*pv-qv+1 && -2*xv+4*yv-zv >= qv-pv-2
        && -xv-yv+3*zv >= pv+qv-3;
    }, 36);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
bounded_pip_redundant_mixed_support_rows() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  return check_bounded_integer_model_strategies(
    {{3*x+2*y-z >= p+q, 6*x+4*y-2*z >= 2*p+2*q, -x+y+z >= q-p}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return 3*xv+2*yv-zv >= pv+qv && 6*xv+4*yv-2*zv >= 2*pv+2*qv
        && -xv+yv+zv >= qv-pv;
    }, 36);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
bounded_pip_parameter_only_infeasibility() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  return check_bounded_integer_model_strategies(
    {{p+q <= 3, 2*x-y+z >= p-2*q, -x+2*y+z >= 2*p+q-1}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return pv+qv <= 3 && 2*xv-yv+zv >= pv-2*qv
        && -xv+2*yv+zv >= 2*pv+qv-1;
    }, 10, 3);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
bounded_pip_chained_signed_equalities() {
  const Variable x(0), y(1), z(2), p(3), q(4);
  return check_bounded_integer_model_strategies(
    {{x-y == p-q, 2*y-z == q-1, x+z >= p+q-2}},
    [](int xv, int yv, int zv, int pv, int qv) {
      return xv-yv == pv-qv && 2*yv-zv == qv-1 && xv+zv >= pv+qv-2;
    }, 22);
}


// Strict integral parameter rows have an exact lattice meaning.  The symbolic
// tree is queried only inside its initial context; other parameter assignments
// are checked through a separate fixed public problem.  Enumerating x+y<=6
// is complete, so the expected lexical answer is independent of PIP's pivots.
/*!
  @verifies PPL-SPEC-001489
*/
template <typename Context, typename Model>
bool
check_strict_parameter_model(const std::vector<Constraint>& context,
                             const std::array<Constraint, 2>& model_rows,
                             const Context& allowed_context,
                             const Model& satisfies,
                             unsigned expected_feasible_pairs) {
  const Variable x(0), y(1), p(2), q(3);
  std::vector<Constraint> rows(context);
  rows.push_back(model_rows.at(0));
  rows.push_back(model_rows.at(1));
  rows.push_back(x+y <= 6);
  rows.push_back(p <= 4);
  rows.push_back(q <= 4);
  for (auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                       PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                       PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (bool maximum : {false, true}) {
      for (bool reverse : {false, true}) {
        PIP_Problem problem(4);
        problem.add_to_parameter_space_dimensions(Variables_Set(p, q));
        problem.set_control_parameter(cutting);
        problem.set_control_parameter(
          maximum ? PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN
                  : PIP_Problem::PIVOT_ROW_STRATEGY_FIRST);
        for (std::size_t i = 0; i != rows.size(); ++i)
          problem.add_constraint(rows.at(reverse ? rows.size()-1-i : i));
        const auto status = problem.solve();
        if (!problem.OK()
            || (expected_feasible_pairs == 0
                ? status != UNFEASIBLE_PIP_PROBLEM || problem.solution() != nullptr
                : status != OPTIMIZED_PIP_PROBLEM || problem.solution() == nullptr
                  || !problem.solution()->OK()))
          return false;
        unsigned feasible_pairs = 0;
        for (int pv = 0; pv <= 4; ++pv) {
          for (int qv = 0; qv <= 4; ++qv) {
            if (!allowed_context(pv, qv)) {
              PIP_Problem fixed(problem);
              fixed.add_constraint(p == pv);
              fixed.add_constraint(q == qv);
              if (fixed.solve() != UNFEASIBLE_PIP_PROBLEM
                  || fixed.solution() != nullptr || !fixed.OK())
                return false;
              continue;
            }
            bool expected = false;
            std::array<Coefficient, 2> expected_answer = {{0, 0}};
            for (int xv = 0; xv <= 6 && !expected; ++xv) {
              for (int yv = 0; yv <= 6-xv; ++yv) {
                if (satisfies(xv, yv, pv, qv)) {
                  expected = true;
                  expected_answer = {{xv, yv}};
                  break;
                }
              }
            }
            feasible_pairs += expected ? 1U : 0U;
            std::vector<Coefficient> values(4);
            values.at(p.id()) = pv;
            values.at(q.id()) = qv;
            std::array<Coefficient, 2> answer = {{0, 0}};
            const bool feasible
              = evaluate_pip_tree(problem.solution(), values, answer);
            if (feasible != expected || (feasible && answer != expected_answer)) {
              nout << "strict parameter model p=" << pv << ", q=" << qv
                   << ", expected feasible=" << expected << ", got="
                   << feasible << endl;
              return false;
            }
          }
        }
        if (feasible_pairs != expected_feasible_pairs)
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
strict_parameter_positive_difference() {
  const Variable x(0), y(1), p(2), q(3);
  return check_strict_parameter_model(
    {p > q}, {{x >= p-q, y >= q}},
    [](int pv, int qv) { return pv > qv; },
    [](int xv, int yv, int pv, int qv) { return xv >= pv-qv && yv >= qv; },
    10);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
strict_parameter_negative_difference() {
  const Variable x(0), y(1), p(2), q(3);
  return check_strict_parameter_model(
    {-p+q > 0}, {{x >= q-p, y >= p}},
    [](int pv, int qv) { return qv > pv; },
    [](int xv, int yv, int pv, int qv) { return xv >= qv-pv && yv >= pv; },
    10);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
strict_parameter_positive_sum() {
  const Variable x(0), y(1), p(2), q(3);
  return check_strict_parameter_model(
    {p+q > 0}, {{x >= p, y >= q}},
    [](int pv, int qv) { return pv+qv > 0; },
    [](int xv, int yv, int pv, int qv) { return xv >= pv && yv >= qv; },
    21);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
strict_parameter_conjunctive_positive_axes() {
  const Variable x(0), y(1), p(2), q(3);
  return check_strict_parameter_model(
    {p > 0, q > 0}, {{x >= p, y >= q}},
    [](int pv, int qv) { return pv > 0 && qv > 0; },
    [](int xv, int yv, int pv, int qv) { return xv >= pv && yv >= qv; },
    13);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
strict_parameter_shifted_integer_cell() {
  const Variable x(0), y(1), p(2), q(3);
  return check_strict_parameter_model(
    {p-q > -1}, {{x >= p-q, y >= q}},
    [](int pv, int qv) { return pv-qv > -1; },
    [](int xv, int yv, int pv, int qv) { return xv >= pv-qv && yv >= qv; },
    15);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
strict_parameter_negative_sum_upper_cut() {
  const Variable x(0), y(1), p(2), q(3);
  return check_strict_parameter_model(
    {-p-q > -5}, {{x >= p, y >= q}},
    [](int pv, int qv) { return pv+qv < 5; },
    [](int xv, int yv, int pv, int qv) { return xv >= pv && yv >= qv; },
    15);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
strict_parameter_opposed_context_is_infeasible() {
  const Variable x(0), y(1), p(2), q(3);
  return check_strict_parameter_model(
    {p > q, q > p}, {{x >= 0, y >= 0}},
    [](int pv, int qv) { return pv > qv && qv > pv; },
    [](int, int, int, int) { return true; }, 0);
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
strict_parameter_false_constant_is_infeasible() {
  const Variable x(0), y(1), p(2);
  return check_strict_parameter_model(
    {0*p > 0}, {{x >= 0, y >= 0}},
    [](int, int) { return false; },
    [](int, int, int, int) { return true; }, 0);
}

// y=0 gives max(0,2-p)<=x<=3-2*p. The exact feasible integer
// parameter fiber is {0,1}, with lexicographic solution (2-p,0).
/*!
  @verifies PPL-SPEC-001489
*/
bool
restored_false_context_keeps_lexical_solution() {
  const Variable x(0), y(1), p(2);
  PIP_Problem problem(3);
  problem.add_to_parameter_space_dimensions(Variables_Set(p));
  problem.add_constraint(x+p >= 2);
  problem.add_constraint(-x+y-2*p >= -3);
  problem.add_constraint(y <= 0);
  if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK()
      || problem.solution() == nullptr || !problem.solution()->OK())
    return false;
  for (int parameter = 0; parameter != 5; ++parameter) {
    std::vector<Coefficient> values(3);
    values.at(p.id()) = parameter;
    std::array<Coefficient, 2> answer = {{0, 0}};
    const bool feasible = evaluate_pip_tree(problem.solution(), values, answer);
    if (feasible != (parameter <= 1)
        || (feasible && (answer.at(0) != 2-parameter || answer.at(1) != 0))) {
      nout << "false-context restoration p=" << parameter
           << ", feasible=" << feasible << '\n';
      return false;
    }
  }
  return problem.OK();
}

// These are formula checks on public trees, with no assumed number, shape,
// numbering or reuse of artificial parameters. The old tree is solved before
// the second row is added, unlike the simultaneous shared-ceiling controls.
/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
check_incremental_ceiling_phase(PIP_Problem& problem, unsigned model,
                                bool pending_applied) {
  for (const int n : {0, 1, 2, 3, 4, 5, 8}) {
    for (const int m : {0, 1, 2, 4}) {
      if (model < 2 && m != 0)
        continue;
      const int numerator = model == 1 ? n + 1 : model == 2 ? n + m : n;
      const int x = (numerator + 2) / 3;
      const int y = pending_applied ? x + (model == 1 ? 1 : 0) : 0;
      const bool feasible = !pending_applied || model != 3 || y <= m;
      if (!check_residue_pair(problem, n, m, x, y, feasible))
        return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001503 */
bool
check_incremental_ceiling_history(unsigned model) {
  const Variable x(0), y(1), n(2), m(3);
  const dimension_type dimension = model < 2 ? 3 : 4;
  Variables_Set parameters(n);
  if (dimension == 4)
    parameters.insert(m);
  const Linear_Expression numerator
    = model == 1 ? Linear_Expression(n + 1)
    : model == 2 ? Linear_Expression(n + m) : Linear_Expression(n);
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    Constraint_System rows;
    rows.insert(3*x >= numerator);
    PIP_Problem incremental(dimension, rows.begin(), rows.end(), parameters);
    incremental.set_control_parameter(cutting);
    if (!check_incremental_ceiling_phase(incremental, model, false))
      return false;
    const PIP_Problem solved_input(incremental);
    const Constraint pending(3*y >= numerator + (model == 1 ? 3 : 0));
    rows.insert(pending);
    incremental.add_constraint(pending);
    if (model == 3) {
      rows.insert(y <= m);
      incremental.add_constraint(y <= m);
    }
    PIP_Problem fresh(dimension, rows.begin(), rows.end(), parameters);
    fresh.set_control_parameter(cutting);
    if (!check_incremental_ceiling_phase(incremental, model, true)
        || !check_incremental_ceiling_phase(fresh, model, true))
      return false;
    // A public independent copy of the solved first phase retains y=0.
    PIP_Problem unchanged_input(solved_input);
    if (!check_incremental_ceiling_phase(unchanged_input, model, false)
        || !incremental.OK() || !fresh.OK() || !solved_input.OK())
      return false;
  }
  return true;
}

/*!
  \brief Check incremental matching ceiling retains the first solution
  family.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_matching_ceiling_retains_the_first_solution_family() {
  return check_incremental_ceiling_history(0);
}

/*!
  \brief Check incremental integer shift preserves the fractional ceiling
  family.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_integer_shift_preserves_the_fractional_ceiling_family() {
  return check_incremental_ceiling_history(1);
}

/*!
  \brief Check incremental shared ceiling uses two original parameters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_shared_ceiling_uses_two_original_parameters() {
  return check_incremental_ceiling_history(2);
}

/*!
  \brief Check incremental ceiling cap preserves exact feasible parameter
  regions.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_ceiling_cap_preserves_exact_feasible_parameter_regions() {
  return check_incremental_ceiling_history(3);
}

/*!
  \brief Check noncoprime coin equation has the literal gcd and residue
  guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
noncoprime_coin_equation_has_the_literal_gcd_and_residue_guards() {
  const Variable x(0), y(1), n(2);
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    PIP_Problem problem(3);
    problem.add_to_parameter_space_dimensions(Variables_Set(n));
    problem.set_control_parameter(cutting);
    problem.add_constraint(4*x + 6*y == n);
    for (int nv = 0; nv != 19; ++nv) {
      // n must be even; then 2*x+3*y=n/2 and x==(2*(n/2)) mod3.
      const int half = nv / 2;
      const int first = (2*half) % 3;
      const int second = (half - 2*first) / 3;
      const bool feasible = nv % 2 == 0 && 2*first <= half;
      if (!check_residue_pair(problem, nv, 0, first, second, feasible))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check capped coin equality uses the least admissible congruence
  class.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
capped_coin_equality_uses_the_least_admissible_congruence_class() {
  const Variable x(0), y(1), n(2), m(3);
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    PIP_Problem problem(4);
    problem.add_to_parameter_space_dimensions(Variables_Set(n, m));
    problem.set_control_parameter(cutting);
    problem.add_constraint(5*x + 3*y == n);
    problem.add_constraint(y <= m);
    for (int nv : {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 14, 17}) {
      for (int mv : {0, 1, 2, 3, 5, 7}) {
        const int residue = (2*nv) % 3;
        const int lower = nonnegative_ceiling(nv - 3*mv, 5);
        const int first = residue
          + 3*nonnegative_ceiling(lower - residue, 3);
        const int second = (nv - 5*first) / 3;
        if (!check_residue_pair(problem, nv, mv, first, second,
                                5*first <= nv))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check incremental nonsingular equalities have literal cone and
  modulus guards.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
bool
incremental_nonsingular_equalities_have_literal_cone_and_modulus_guards() {
  const Variable x(0), y(1), n(2), m(3);
  for (const auto cutting : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                             PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                             PIP_Problem::CUTTING_STRATEGY_ALL}) {
    PIP_Problem problem(4);
    problem.add_to_parameter_space_dimensions(Variables_Set(n, m));
    problem.set_control_parameter(cutting);
    problem.add_constraint(2*x + y == n);
    for (int nv : {0, 1, 2, 3, 4, 5, 7, 8})
      if (!check_residue_pair(problem, nv, 0, 0, nv))
        return false;
    PIP_Problem first_phase(problem);
    problem.add_constraint(x + 2*y == m);
    for (int nv : {0, 1, 2, 3, 4, 5, 7, 8}) {
      for (int mv : {0, 1, 2, 3, 4, 5, 7, 8}) {
        // Invert the determinant-three matrix [[2,1],[1,2]].
        const int three_x = 2*nv - mv;
        const int three_y = 2*mv - nv;
        const bool feasible = three_x >= 0 && three_y >= 0
          && three_x % 3 == 0 && three_y % 3 == 0;
        if (!check_residue_pair(problem, nv, mv, three_x / 3,
                                three_y / 3, feasible)
            || !check_residue_pair(first_phase, nv, mv, 0, nv))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check artificial parameter padding is an explicit value dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001500
*/
bool
artificial_parameter_padding_is_an_explicit_value_dimension() {
  using Parameter = PIP_Tree_Node::Artificial_Parameter;
  const Variable n(0);
  const Parameter minimal(2*n + 1, 3);
  Linear_Expression padded_expression(2*n + 1);
  padded_expression.set_space_dimension(6);
  const Parameter padded(padded_expression, 3);
  if (!minimal.OK() || !padded.OK() || minimal == padded
      || minimal.space_dimension() != 1 || padded.space_dimension() != 6
      || minimal.denominator() != padded.denominator()
      || minimal.coefficient(n) != padded.coefficient(n)
      || minimal.inhomogeneous_term() != padded.inhomogeneous_term())
    return false;
  std::ostringstream output;
  padded.ascii_dump(output);
  std::istringstream input(output.str());
  Parameter restored;
  return restored.ascii_load(input) && restored.OK() && restored == padded
    && restored != minimal && restored.space_dimension() == 6;
}

} // namespace

BEGIN_MAIN
  DO_TEST(node_owned_borrows_require_lvalues);
  DO_TEST(solve_coupled_parameter_equality_problem);
  DO_TEST(solution_tree_matches_piecewise_lexicographic_oracle);
  DO_TEST(solve_parameterized_coupled_equality);
  DO_TEST(copy_solved_tree_owns_independent_nodes);
  DO_TEST(parameter_context_lower_bound_simplifies_solution);
  DO_TEST(add_odd_equality_with_even_coefficients_is_infeasible);
  DO_TEST(incremental_constraint_addition_reoptimizes_tree);
  DO_TEST(max_column_strategy_solves_then_clear_resets_problem);
  DO_TEST(deepest_cut_strategy_preserves_piecewise_solution);
  DO_TEST(all_cuts_strategy_preserves_piecewise_solution);
  DO_TEST(zero_dimensional_problem_has_trivial_solution);
  DO_TEST(parameter_only_problem_has_trivial_solution);
  DO_TEST(variable_only_problem_has_trivial_solution);
  DO_TEST(free_variables_and_parameters_have_trivial_solution);
  DO_TEST(scalar_tautology_preserves_trivial_solution);
  DO_TEST(scalar_contradiction_has_no_solution);
  DO_TEST(inconsistent_parameter_interval_has_no_solution);
  DO_TEST(inconsistent_parameter_equalities_have_no_solution);
  DO_TEST(incremental_parameter_bound_makes_problem_infeasible);
  DO_TEST(incremental_lower_parameter_bound_simplifies_tree);
  DO_TEST(incremental_upper_parameter_bound_simplifies_tree);
  DO_TEST(incremental_combined_parameter_bounds_make_infeasible);
  DO_TEST(incremental_parameter_cut_removes_decision_level);
  DO_TEST(big_parameter_supports_negative_lexicographic_minimum);
  DO_TEST(substituted_variables_support_lexicographic_maximum);
  DO_TEST(solution_node_preserves_two_context_constraints);
  DO_TEST(pivot_strategies_agree_for_original_constraint_order);
  DO_TEST(pivot_strategies_agree_for_reversed_constraint_order);
  DO_TEST(sparse_pivot_row_comparison_with_left_trailing_zero);
  DO_TEST(sparse_pivot_row_comparison_with_right_trailing_zero);
  DO_TEST(bounded_two_parameter_model_matches_lexicographic_enumeration);
  DO_TEST(proportional_pivot_rows_handle_integer_rounding);
  DO_TEST(independent_pivot_columns_compare_parameter_bounds);
  DO_TEST(overlapping_pivot_columns_compare_implicit_zero);
  DO_TEST(nonbasic_row_comparisons_preserve_shared_column);
  DO_TEST(cancelled_parameter_coefficient_compares_with_sparse_zero);
  DO_TEST(reconstructed_pivot_row_has_equal_ratios);
  DO_TEST(reconstructed_pivot_row_has_distinct_ratios);
  DO_TEST(reconstructed_pivot_row_has_one_nonzero_competing_entry);
  DO_TEST(nonunit_pivot_preserves_rescaled_parameter_coefficients);
  DO_TEST(shared_ceiling_residues);
  DO_TEST(shifted_ceiling_residues);
  DO_TEST(zero_constant_divisibility);
  DO_TEST(lexical_parity_equation);
  DO_TEST(lexical_three_residue_equation);
  DO_TEST(chained_exact_residues);
  DO_TEST(capped_donor_lexical_choice);
  DO_TEST(shifted_zero_solution_regions);
  DO_TEST(capped_donor_cut_strategies);
  DO_TEST(artificial_parameter_assignment_preserves_normalized_ratio);
  DO_TEST(artificial_parameter_large_assignment_retains_owned_numerator);
  DO_TEST(owned_decision_clone_borrows_mutable_branches);
  DO_TEST(bounded_pip_mixed_signed_rows);
  DO_TEST(bounded_pip_coupled_exact_residues);
  DO_TEST(bounded_pip_opposing_nonunit_pivots);
  DO_TEST(bounded_pip_redundant_mixed_support_rows);
  DO_TEST(bounded_pip_parameter_only_infeasibility);
  DO_TEST(bounded_pip_chained_signed_equalities);
  DO_TEST(strict_parameter_positive_difference);
  DO_TEST(strict_parameter_negative_difference);
  DO_TEST(strict_parameter_positive_sum);
  DO_TEST(strict_parameter_conjunctive_positive_axes);
  DO_TEST(strict_parameter_shifted_integer_cell);
  DO_TEST(strict_parameter_negative_sum_upper_cut);
  DO_TEST(strict_parameter_opposed_context_is_infeasible);
  DO_TEST(strict_parameter_false_constant_is_infeasible);
  DO_TEST(restored_false_context_keeps_lexical_solution);
  DO_TEST(incremental_matching_ceiling_retains_the_first_solution_family);
  DO_TEST(incremental_integer_shift_preserves_the_fractional_ceiling_family);
  DO_TEST(incremental_shared_ceiling_uses_two_original_parameters);
  DO_TEST(incremental_ceiling_cap_preserves_exact_feasible_parameter_regions);
  DO_TEST(noncoprime_coin_equation_has_the_literal_gcd_and_residue_guards);
  DO_TEST(capped_coin_equality_uses_the_least_admissible_congruence_class);
  DO_TEST(incremental_nonsingular_equalities_have_literal_cone_and_modulus_guards);
  DO_TEST(artificial_parameter_padding_is_an_explicit_value_dimension);
END_MAIN
