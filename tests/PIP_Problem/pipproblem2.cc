/* Test the PIP_Problem class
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
#include <array>
#include <vector>
#include <sstream>
#include <stdexcept>

namespace {

/*!
  @verifies PPL-SPEC-001486
  @verifies PPL-SPEC-001487
*/
bool
embedding_appends_variables_and_parameters() {
  Variable A(0);
  Variable B(1);
  Variable P(2);
  Variable Q(3);
  Variables_Set params(P, Q);

  Constraint_System cs;
  cs.insert(A + B >= 0);
  cs.insert(A - B <= P);
  cs.insert(3*A - 2*B == 5*Q);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.space_dimension() == 4);

  pip.add_space_dimensions_and_embed(2, 2);
  ok &= (pip.space_dimension() == 8);
  params.insert(Variable(6));
  params.insert(Variable(7));
  ok &= (pip.parameter_space_dimensions() == params);

  for (const auto& constraint :
       std::ranges::subrange(pip.constraints_begin(),
                             pip.constraints_end()))
    print_constraint(constraint);

  return ok;
}

/*!
  \brief Check swap exchanges parameter sets.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001485
*/
bool
swap_exchanges_parameter_sets() {
  PIP_Problem pip_1(2);
  PIP_Problem pip_2(2);
  pip_2 = pip_1;

  Variables_Set params(Variable(1));
  pip_2.add_to_parameter_space_dimensions(params);

  swap(pip_1, pip_2);

  bool ok = (pip_1.space_dimension() == 2
             && pip_2.space_dimension() == 2
             && pip_1.parameter_space_dimensions() == params
             && pip_2.parameter_space_dimensions() == Variables_Set());

  return ok;
}

/*!
  @verifies PPL-SPEC-001491
*/
bool
cutting_strategy_is_copied_with_problem() {
  PIP_Problem pip;
  PIP_Problem::Control_Parameter_Value cp;

  cp = pip.get_control_parameter(PIP_Problem::CUTTING_STRATEGY);
  bool ok = (cp == PIP_Problem::CUTTING_STRATEGY_FIRST);

  pip.set_control_parameter(PIP_Problem::CUTTING_STRATEGY_DEEPEST);
  cp = pip.get_control_parameter(PIP_Problem::CUTTING_STRATEGY);
  ok &= (cp == PIP_Problem::CUTTING_STRATEGY_DEEPEST);

  PIP_Problem pip_copy(pip);
  cp = pip_copy.get_control_parameter(PIP_Problem::CUTTING_STRATEGY);
  ok &= (cp == PIP_Problem::CUTTING_STRATEGY_DEEPEST);

  return ok;
}

/*!
  @verifies PPL-SPEC-001492
*/
bool
big_parameter_dimension_can_change_between_parameters() {
  PIP_Problem pip(6);
  Variables_Set params(Variable(3), Variable(5));
  pip.add_to_parameter_space_dimensions(params);

  bool ok = (pip.get_big_parameter_dimension() == not_a_dimension());

  pip.set_big_parameter_dimension(3);
  ok &= (pip.get_big_parameter_dimension() == 3);

  pip.set_big_parameter_dimension(5);
  ok &= (pip.get_big_parameter_dimension() == 5);

  using namespace IO_Operators;
  nout << pip;

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
repeated_solve_preserves_optimized_status() {
  PIP_Problem pip(1);
  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  // Solving again a problem already optimized.
  ok &= (pip.solve() == OPTIMIZED_PIP_PROBLEM);

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
repeated_solve_preserves_infeasible_status() {
  Variable X(0);
  PIP_Problem pip(1);
  pip.add_constraint(X == -X);
  pip.add_constraint(X >= 1);

  bool ok = (pip.solve() == UNFEASIBLE_PIP_PROBLEM);
  // Solving again a problem already detected to be unfeasible.
  ok &= (pip.solve() == UNFEASIBLE_PIP_PROBLEM);

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
new_constraint_invalidates_optimized_status() {
  Variable X(0);
  PIP_Problem pip(1);
  pip.add_constraint(X == -X);
  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);

  // Incrementally adding a constraint.
  pip.add_constraint(X >= 1);
  // Solving a problem that was optimized and now is unfeasible.
  ok &= (pip.solve() == UNFEASIBLE_PIP_PROBLEM);

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
strict_parameter_constraint_is_accepted_at_construction() {
  Variable X(0);
  Variable Y(1);
  Variable Z(2);

  Constraint_System cs;
  cs.insert(X == 2);
  cs.insert(Y < 1);
  cs.insert(Z == 7);

  Variables_Set params(Y, Z);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
strict_parameter_constraint_is_accepted_incrementally() {
  Variable X(0);
  Variable Y(1);
  Variable Z(2);

  PIP_Problem pip(3);
  pip.add_constraint(X == 2);
  pip.add_constraint(Y < 1);
  pip.add_constraint(Z == 7);

  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
lower_bound_problem_is_satisfiable() {
  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 5);

  PIP_Problem pip1(3, cs.begin(), cs.end(), Variables_Set());
  bool ok = (pip1.solve() == OPTIMIZED_PIP_PROBLEM);

  return ok;
}

/*!
  \brief Check solution accessor populates solution tree.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001490
*/
bool
solution_accessor_populates_solution_tree() {
  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 5);

  PIP_Problem pip1(3, cs.begin(), cs.end(), Variables_Set());
  bool ok = (pip1.solution() != nullptr);

  return ok;
}

/*!
  \brief Check optimizing solution accessor populates solution tree.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001490
*/
bool
optimizing_solution_accessor_populates_solution_tree() {
  Variable A(0);
  Constraint_System cs;
  cs.insert(A >= 5);

  PIP_Problem pip1(3, cs.begin(), cs.end(), Variables_Set());
  bool ok = (pip1.optimizing_solution() != nullptr);

  return ok;
}

/*!
  \brief Check decision node downcasts distinguish solution nodes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001503
  @verifies PPL-SPEC-001504
*/
bool
decision_node_downcasts_distinguish_solution_nodes() {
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

  PIP_Tree pip_tree = pip.solution();
  const PIP_Solution_Node* sol_node = pip_tree->as_solution();
  const PIP_Decision_Node* dec_node = pip_tree->as_decision();
  bool ok = (sol_node == nullptr && dec_node != nullptr);

  return ok;
}

/*!
  @verifies PPL-SPEC-001500
  @verifies PPL-SPEC-001501
*/
bool
artificial_parameter_equality_swap_and_memory_queries() {
  // Some unit testing on inner class Artificial_Parameter.
  typedef PIP_Tree_Node::Artificial_Parameter Art_Param;

  Variable A(0);

  Art_Param ap0;
  Art_Param ap1(3*A + 8, -5);
  Art_Param ap2(ap1);

  bool ok = ap0.OK() && ap1.OK() && ap2.OK();

  ok &= (ap0 != ap1) && (ap1 == ap2);
  ok &= (ap0.denominator() == 1) && (ap1.denominator() == 5);

  swap(ap0, ap2);
  ok &= (ap0 == ap1) && (ap2.denominator() == 1);

  using namespace IO_Operators;
  nout << ap1 << endl;

  ok &= (ap1.external_memory_in_bytes() < ap1.total_memory_in_bytes());

  // Difference found in space dimension.
  ok &= (ap1 != ap2);
  // Difference found in denominator.
  Art_Param ap3(3*A + 8, -6);
  ok &= (ap1 != ap3);
  // Difference found in inhomogeneous term.
  Art_Param ap4(3*A + 7, -5);
  ok &= (ap1 != ap4);
  // Difference found in A's coefficient.
  Art_Param ap5(2*A + 8, -5);
  ok &= (ap1 != ap5);

  return ok;
}

/*!
  @verifies PPL-SPEC-001489
*/
bool
zero_dimension_embedding_keeps_cached_solution() {
  PIP_Problem pip;
  bool ok = (pip.solve() == OPTIMIZED_PIP_PROBLEM);
  // Adding no space dimension at all is a no-op:
  // it does not invalidate the solution computed before.
  pip.add_space_dimensions_and_embed(0, 0);
  // This would throw an exception if the solution was invalidated.
  pip.print_solution(nout);
  return ok;
}

/*!
  \brief Check unusual dimension order preserves parametric values.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001487
  @verifies PPL-SPEC-001503
*/
bool
unusual_dimension_order_preserves_parametric_values() {
  // NOTE: adopting a strange dimension ordering to increase code coverage.
  Variable i(2);
  Variable j(3);
  Variable n(0);
  Variable m(1);
  Variables_Set params(n, m);

  Constraint_System cs;
  cs.insert(3*j >= -2*i+8);
  cs.insert(j <= 4*i - 4);
  cs.insert(j <= m);
  cs.insert(i <= n);

  PIP_Problem pip(cs.space_dimension(), cs.begin(), cs.end(), params);
  (void) pip.solve();

  const PIP_Decision_Node* root = pip.solution()->as_decision();
  const PIP_Decision_Node* t_child = root->child_node(true)->as_decision();
  const PIP_Solution_Node* t_t_child = t_child->child_node(true)->as_solution();
  const Linear_Expression& v_i = t_t_child->parametric_values(i);
  bool ok = v_i.coefficient(n) == 0
    && v_i.coefficient(m) == 0
    && v_i.inhomogeneous_term() == 2;
  return ok;
}


#if PPL_GMP_INTEGERS

// In each model x and y lie in [-4,4] (or y in [0,4]).
// Their bounded original optimum is stable under the documented substitutions
// for sufficiently large M. Only formal eventual returned values are tested.
// Translation preserves each minimized coordinate; reflection reverses it.
/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
Linear_Expression
big_original_coordinate(const Variable& variable, const Variable& big,
                        int direction) {
  if (direction == 0)
    return Linear_Expression(variable);
  return direction > 0 ? Linear_Expression(variable - big)
                       : Linear_Expression(big - variable);
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
bool
big_literal_feasible(int model, int x, int y, int p, int stage) {
  if (x < -4 || x > 4 || y < (model == 6 ? 0 : -4) || y > 4
      || (stage >= 1 && x < 0) || (stage >= 2 && x >= 0))
    return false;
  switch (model) {
  case 0: return x >= p - 3 && y >= 2 - p;
  case 1: return x + y >= p - 4 && 2*x - y >= -3;
  case 2: return 2*x + 3*y == p - 4 && x - y <= 1;
  case 3: return x + y <= p + 1 && 2*x - y <= 3;
  case 4: return x + 2*y >= p - 2 && 3*x - y <= 4 && y <= p - 1;
  case 5: return 2*x + y <= p && x - 2*y >= -3;
  case 6: return x + 2*y >= p && 2*x - y >= -2;
  case 7: return 2*x + 4*y == p - 3 && x + y >= -2;
  default: return false;
  }
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
bool
big_literal_optimum(int model, int p, int x_direction, int y_direction,
                    int stage, std::array<int, 2>& best) {
  bool found = false;
  // These 81 (or 45) integer pairs are the complete finite feasible domain,
  // not candidates selected from the PIP result.
  for (int x = -4; x <= 4; ++x) {
    for (int y = model == 6 ? 0 : -4; y <= 4; ++y) {
      if (!big_literal_feasible(model, x, y, p, stage))
        continue;
      if (!found
          || (x_direction < 0 ? x > best[0] : x < best[0])
          || (x == best[0]
              && (y_direction < 0 ? y > best[1] : y < best[1]))) {
        best = {{x, y}};
        found = true;
      }
    }
  }
  return found;
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
Constraint_System
big_model_rows(int model, int x_direction, int y_direction,
               bool interleaved, bool reverse) {
  const Variable X(interleaved ? 1 : 0);
  const Variable Y(interleaved ? 3 : 1);
  const Variable P(2);
  const Variable M(interleaved ? 0 : 3);
  const Linear_Expression x = big_original_coordinate(X, M, x_direction);
  const Linear_Expression y = big_original_coordinate(Y, M, y_direction);
  std::vector<Constraint> rows;
  rows.push_back(P <= 5);
  rows.push_back(x >= -4);
  rows.push_back(x <= 4);
  rows.push_back(y >= (model == 6 ? 0 : -4));
  rows.push_back(y <= 4);
  switch (model) {
  case 0:
    rows.push_back(x >= P - 3);
    rows.push_back(y >= 2 - P);
    break;
  case 1:
    rows.push_back(x + y >= P - 4);
    rows.push_back(2*x - y >= -3);
    break;
  case 2:
    rows.push_back(2*x + 3*y == P - 4);
    rows.push_back(x - y <= 1);
    break;
  case 3:
    rows.push_back(x + y <= P + 1);
    rows.push_back(2*x - y <= 3);
    break;
  case 4:
    rows.push_back(x + 2*y >= P - 2);
    rows.push_back(3*x - y <= 4);
    rows.push_back(y <= P - 1);
    break;
  case 5:
    rows.push_back(2*x + y <= P);
    rows.push_back(x - 2*y >= -3);
    break;
  case 6:
    rows.push_back(x + 2*y >= P);
    rows.push_back(2*x - y >= -2);
    break;
  case 7:
    rows.push_back(2*x + 4*y == P - 3);
    rows.push_back(x + y >= -2);
    break;
  }
  Constraint_System result;
  if (reverse) {
    for (const auto& row : std::views::reverse(rows))
      result.insert(row);
  }
  else {
    for (const Constraint& row : rows)
      result.insert(row);
  }
  return result;
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
PIP_Problem
big_model_problem(int model, int x_direction, int y_direction,
                  bool interleaved = false, bool reverse = false) {
  const Variable P(2);
  const Variable M(interleaved ? 0 : 3);
  Variables_Set parameters;
  parameters.insert(P);
  parameters.insert(M);
  const Constraint_System rows
    = big_model_rows(model, x_direction, y_direction, interleaved, reverse);
  PIP_Problem result(4, rows.begin(), rows.end(), parameters);
  result.set_big_parameter_dimension(M.id());
  return result;
}


/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
struct Big_Affine {
  mpz_class slope;
  mpz_class constant;

  /* @verifies PPL-SPEC-001492
     @verifies PPL-SPEC-001496
     @verifies PPL-SPEC-001503 */
  Big_Affine(const mpz_class& a = 0, const mpz_class& b = 0)
    : slope(a), constant(b) {
  }
};

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
enum Big_Guard_Relation { BIG_EQUAL, BIG_NONSTRICT, BIG_STRICT };

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
Big_Affine
big_refine_affine(const Big_Affine& value,
                  const mpz_class& factor, const mpz_class& residue) {
  return Big_Affine(value.slope*factor,
                    value.slope*residue + value.constant);
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
mpz_class
big_floor_refinement_factor(const Big_Affine& numerator,
                             const mpz_class& denominator) {
  if (denominator <= 0)
    throw std::logic_error("formal oracle: nonpositive denominator");
  mpz_class common;
  mpz_gcd(common.get_mpz_t(), numerator.slope.get_mpz_t(),
          denominator.get_mpz_t());
  return mpz_class(denominator / common);
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
Big_Affine
big_affine_floor_divisible(const Big_Affine& numerator,
                           const mpz_class& denominator) {
  if (denominator <= 0 || numerator.slope % denominator != 0)
    throw std::logic_error("formal oracle: indivisible floor slope");
  Big_Affine result;
  mpz_divexact(result.slope.get_mpz_t(), numerator.slope.get_mpz_t(),
               denominator.get_mpz_t());
  mpz_fdiv_q(result.constant.get_mpz_t(), numerator.constant.get_mpz_t(),
              denominator.get_mpz_t());
  return result;
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
bool
big_eventual_guard(const Big_Affine& value, Big_Guard_Relation relation) {
  const int leading = value.slope == 0
    ? mpz_sgn(value.constant.get_mpz_t())
    : mpz_sgn(value.slope.get_mpz_t());
  if (relation == BIG_EQUAL)
    return leading == 0;
  return relation == BIG_STRICT ? leading > 0 : leading >= 0;
}


/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
struct Big_Oracle_Stats {
  unsigned long states = 0;
  unsigned long leaf_progressions = 0;
  unsigned long split_classes = 0;
  mpz_class max_modulus = 1;
};

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
Big_Affine
big_expression_value(const Linear_Expression& expression,
                     const std::vector<Big_Affine>& values,
                     const Variable& X, const Variable& Y) {
  Big_Affine result(0, expression.inhomogeneous_term());
  for (auto i = expression.begin(), end = expression.end(); i != end; ++i) {
    // Returned guards, values and artificial numerators may use parameters
    // only. Never silently substitute zero for an original unknown.
    if (*i != 0 && (i.variable().id() == X.id() || i.variable().id() == Y.id()))
      throw std::logic_error("formal oracle: nonparameter coefficient");
    const Big_Affine& value = values.at(i.variable().id());
    result.slope += *i * value.slope;
    result.constant += *i * value.constant;
  }
  return result;
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
bool
big_oracle_enter(Big_Oracle_Stats& stats,
                  const std::vector<Big_Affine>& values, const Variable& M) {
  const unsigned long capacity = 200000;
  if (stats.states >= capacity) {
    nout << "*** formal oracle capacity exhausted; no solver-defect claim ***"
         << endl;
    return false;
  }
  ++stats.states;
  if (values.at(M.id()).slope > stats.max_modulus)
    stats.max_modulus = values.at(M.id()).slope;
  return true;
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
bool big_tree_values(const PIP_Tree_Node* node,
                     std::vector<Big_Affine> values,
                     const Variable& X, const Variable& Y, const Variable& M,
                     int x_direction, int y_direction,
                     bool expected_feasible, const std::array<int, 2>& expected,
                     Big_Oracle_Stats& stats);

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
bool
big_node_after_artificials(const PIP_Tree_Node* node,
                           const std::vector<Big_Affine>& values,
                           const Variable& X, const Variable& Y,
                           const Variable& M, int x_direction, int y_direction,
                           bool expected_feasible,
                           const std::array<int, 2>& expected,
                           Big_Oracle_Stats& stats) {
  bool guard = true;
  const Constraint_System& constraints = node->constraints();
  for (auto& element : constraints) {
    const Big_Affine value
      = big_expression_value(Linear_Expression(element.expression()),
                             values, X, Y);
    const Big_Guard_Relation relation = element.is_equality() ? BIG_EQUAL
      : (element.is_strict_inequality() ? BIG_STRICT : BIG_NONSTRICT);
    if (!big_eventual_guard(value, relation)) {
      guard = false;
      break;
    }
  }
  if (const PIP_Decision_Node* decision = node->as_decision())
    return big_tree_values(decision->child_node(guard), values, X, Y, M,
                            x_direction, y_direction,
                            expected_feasible, expected, stats);
  ++stats.leaf_progressions;
  if (!guard)
    return !expected_feasible;
  const PIP_Solution_Node* solution = node->as_solution();
  if (solution == nullptr || !expected_feasible)
    return false;
  Big_Affine x = big_expression_value(solution->parametric_values(X), values, X, Y);
  Big_Affine y = big_expression_value(solution->parametric_values(Y), values, X, Y);
  const Big_Affine& big = values.at(M.id());
  if (x_direction > 0) {
    x.slope -= big.slope;
    x.constant -= big.constant;
  }
  else if (x_direction < 0) {
    x.slope = big.slope - x.slope;
    x.constant = big.constant - x.constant;
  }
  if (y_direction > 0) {
    y.slope -= big.slope;
    y.constant -= big.constant;
  }
  else if (y_direction < 0) {
    y.slope = big.slope - y.slope;
    y.constant = big.constant - y.constant;
  }
  if (x.slope != 0 || y.slope != 0
      || x.constant != expected[0] || y.constant != expected[1]) {
    nout << "*** formal big-parameter value mismatch: x="
         << x.slope << "*k+" << x.constant << ", y="
         << y.slope << "*k+" << y.constant << " ***" << endl;
    return false;
  }
  return true;
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
bool
big_expand_artificials(
    const PIP_Tree_Node* node,
    PIP_Tree_Node::Artificial_Parameter_Sequence::const_iterator i,
    const std::vector<Big_Affine>& values,
    const Variable& X, const Variable& Y, const Variable& M,
    int x_direction, int y_direction,
    bool expected_feasible, const std::array<int, 2>& expected,
    Big_Oracle_Stats& stats) {
  if (!big_oracle_enter(stats, values, M))
    return false;
  if (i == node->art_parameter_end())
    return big_node_after_artificials(
      node, values, X, Y, M, x_direction, y_direction,
      expected_feasible, expected, stats);
  const Big_Affine numerator = big_expression_value(*i, values, X, Y);
  const mpz_class denominator = i->denominator();
  const mpz_class factor
    = big_floor_refinement_factor(numerator, denominator);
  const auto next = ++i;
  const unsigned long remaining = 200000 - stats.states;
  if (factor > remaining) {
    nout << "*** formal oracle residue capacity exhausted; "
         << "no solver-defect claim ***" << endl;
    return false;
  }
  const unsigned long classes = factor.get_ui();
  for (unsigned long j = 0; j < classes; ++j) {
    // k = factor*t+j partitions every integer in the current progression.
    // Refine M, all original parameters and every previous artificial value.
    std::vector<Big_Affine> refined;
    for (const Big_Affine& value : values)
      refined.push_back(big_refine_affine(value, factor, mpz_class(j)));
    refined.push_back(big_affine_floor_divisible(
      big_refine_affine(numerator, factor, mpz_class(j)), denominator));
    stats.split_classes += classes > 1 ? 1 : 0;
    if (!big_expand_artificials(node, next, refined, X, Y, M,
                                x_direction, y_direction,
                                expected_feasible, expected, stats))
      return false;
  }
  return true;
}

bool
big_tree_values(const PIP_Tree_Node* node,
                 std::vector<Big_Affine> values,
                 const Variable& X, const Variable& Y, const Variable& M,
                 int x_direction, int y_direction,
                 bool expected_feasible, const std::array<int, 2>& expected,
                 Big_Oracle_Stats& stats) {
  if (!big_oracle_enter(stats, values, M))
    return false;
  if (node == nullptr) {
    ++stats.leaf_progressions;
    return !expected_feasible;
  }
  return big_expand_artificials(
    node, node->art_parameter_begin(), values, X, Y, M,
    x_direction, y_direction, expected_feasible, expected, stats);
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
bool
big_check_values(PIP_Problem& problem, int model,
                 int x_direction, int y_direction,
                 bool interleaved = false, int stage = 0) {
  const Variable X(interleaved ? 1 : 0);
  const Variable Y(interleaved ? 3 : 1);
  const Variable P(2);
  const Variable M(interleaved ? 0 : 3);
  if (problem.space_dimension() != 4
      || problem.get_big_parameter_dimension() != M.id())
    return false;
  const PIP_Tree tree = problem.optimizing_solution();
  if (!problem.OK() || (tree != nullptr && !tree->OK()))
    return false;
  // The contract makes M formal and arbitrarily big; no finite evaluation
  // threshold of the returned representation is assumed. On each progression
  // M=Q*k+r, floors are exact affine functions after complete residue splitting.
  // Guards use eventual sign, and every eventual solution must recover the
  // literal bounded optimum with zero slope. The finite set of parameter and
  // residue cases has a common eventual threshold, whose value is immaterial.
  Big_Oracle_Stats stats;
  for (int p = 0; p <= 5; ++p) {
    std::array<int, 2> expected = {{0, 0}};
    const bool feasible
      = big_literal_optimum(model, p, x_direction, y_direction, stage, expected);
    std::vector<Big_Affine> values(4);
    values.at(P.id()).constant = p;
    values.at(M.id()).slope = 1;
    if (!big_tree_values(tree, values, X, Y, M, x_direction, y_direction,
                         feasible, expected, stats)) {
      nout << "*** formal big-parameter model=" << model << ", p=" << p
           << ", stage=" << stage << " ***" << endl;
      return false;
    }
  }
  nout << "*** formal oracle states=" << stats.states
       << ", leaf_progressions=" << stats.leaf_progressions
       << ", split_classes=" << stats.split_classes
       << ", max_modulus=" << stats.max_modulus << " ***" << endl;
  return true;
}

/* @verifies PPL-SPEC-001492
   @verifies PPL-SPEC-001496
   @verifies PPL-SPEC-001503 */
bool
big_exercise_model(int model, int x_direction, int y_direction,
                   bool interleaved = false) {
  const std::array<PIP_Problem::Control_Parameter_Value, 3> cuts
    = {{PIP_Problem::CUTTING_STRATEGY_FIRST,
        PIP_Problem::CUTTING_STRATEGY_DEEPEST,
        PIP_Problem::CUTTING_STRATEGY_ALL}};
  const std::array<PIP_Problem::Control_Parameter_Value, 2> pivots
    = {{PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
        PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}};
  for (const auto cutting : cuts) {
    for (const auto pivot : pivots) {
      for (const bool reverse : std::array<bool, 2>{{false, true}}) {
        PIP_Problem problem = big_model_problem(
          model, x_direction, y_direction, interleaved, reverse);
        problem.set_control_parameter(cutting);
        problem.set_control_parameter(pivot);
        if (!big_check_values(problem, model, x_direction, y_direction,
                              interleaved))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check big parameter signed box lexical minimum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool big_parameter_signed_box_lexical_minimum() {
  return big_exercise_model(0, 1, 1);
}

/*!
  \brief Check big parameter coupled signed inequality minimum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool big_parameter_coupled_signed_inequality_minimum() {
  return big_exercise_model(1, 1, 1);
}

/*!
  \brief Check big parameter signed equality residue minimum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool big_parameter_signed_equality_residue_minimum() {
  return big_exercise_model(2, 1, 1);
}

/*!
  \brief Check big parameter reflection lexical maximum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool big_parameter_reflection_lexical_maximum() {
  return big_exercise_model(3, -1, -1);
}

/*!
  \brief Check big parameter mixed minimum then maximum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool big_parameter_mixed_minimum_then_maximum() {
  return big_exercise_model(4, 1, -1);
}

/*!
  \brief Check big parameter mixed maximum then minimum.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool big_parameter_mixed_maximum_then_minimum() {
  return big_exercise_model(5, -1, 1);
}

/*!
  \brief Check big parameter one signed one native coordinate.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool big_parameter_one_signed_one_native_coordinate() {
  return big_exercise_model(6, 1, 0);
}

/*!
  \brief Check big parameter parity contexts have literal empty cells.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool big_parameter_parity_contexts_have_literal_empty_cells() {
  return big_exercise_model(7, 1, 1);
}

/*!
  \brief Check big parameter interleaved dimensions preserve variable
  priority.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001492
  @verifies PPL-SPEC-001496
  @verifies PPL-SPEC-001503
*/
bool big_parameter_interleaved_dimensions_preserve_variable_priority() {
  return big_exercise_model(1, 1, 1, true)
    && big_exercise_model(7, 1, 1, true);
}

/*!
  \brief Check big parameter owned copy assignment and swap keep literal
  models.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001485
  @verifies PPL-SPEC-001492
*/
bool
big_parameter_owned_copy_assignment_and_swap_keep_literal_models() {
  PIP_Problem original = big_model_problem(1, 1, 1);
  if (!big_check_values(original, 1, 1, 1))
    return false;
  PIP_Problem copy(original);
  PIP_Problem assigned;
  assigned = original;
  if (!big_check_values(copy, 1, 1, 1)
      || !big_check_values(assigned, 1, 1, 1))
    return false;
  PIP_Problem reflected = big_model_problem(3, -1, -1, true);
  if (!big_check_values(reflected, 3, -1, -1, true))
    return false;
  swap(assigned, reflected);
  return big_check_values(assigned, 3, -1, -1, true)
    && big_check_values(reflected, 1, 1, 1)
    && big_check_values(original, 1, 1, 1);
}

/*!
  \brief Check big parameter incremental cuts refresh the owned tree.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001492
*/
bool
big_parameter_incremental_cuts_refresh_the_owned_tree() {
  PIP_Problem problem = big_model_problem(1, 1, 1);
  if (!big_check_values(problem, 1, 1, 1))
    return false;
  const Variable X(0);
  const Variable M(3);
  problem.add_constraint(X - M >= 0);
  if (!big_check_values(problem, 1, 1, 1, false, 1))
    return false;
  problem.add_constraint(X - M <= -1);
  return big_check_values(problem, 1, 1, 1, false, 2);
}

/*!
  \brief Check big parameter machine roundtrip retains owned symbolic optima.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001494
  @verifies PPL-SPEC-001492
*/
bool
big_parameter_machine_roundtrip_retains_owned_symbolic_optima() {
  PIP_Problem original = big_model_problem(2, 1, 1, true);
  if (!big_check_values(original, 2, 1, 1, true))
    return false;
  std::stringstream dump;
  original.ascii_dump(dump);
  PIP_Problem restored;
  if (!restored.ascii_load(dump))
    return false;
  return big_check_values(restored, 2, 1, 1, true)
    && big_check_values(original, 2, 1, 1, true);
}

#endif // PPL_GMP_INTEGERS

} // namespace

BEGIN_MAIN
  DO_TEST(embedding_appends_variables_and_parameters);
  DO_TEST(swap_exchanges_parameter_sets);
  DO_TEST(cutting_strategy_is_copied_with_problem);
  DO_TEST(big_parameter_dimension_can_change_between_parameters);
  DO_TEST(repeated_solve_preserves_optimized_status);
  DO_TEST(repeated_solve_preserves_infeasible_status);
  DO_TEST(new_constraint_invalidates_optimized_status);
  DO_TEST(strict_parameter_constraint_is_accepted_at_construction);
  DO_TEST(strict_parameter_constraint_is_accepted_incrementally);
  DO_TEST(lower_bound_problem_is_satisfiable);
  DO_TEST(solution_accessor_populates_solution_tree);
  DO_TEST(optimizing_solution_accessor_populates_solution_tree);
  DO_TEST(decision_node_downcasts_distinguish_solution_nodes);
  DO_TEST(artificial_parameter_equality_swap_and_memory_queries);
  DO_TEST(zero_dimension_embedding_keeps_cached_solution);
  DO_TEST(unusual_dimension_order_preserves_parametric_values);

#if PPL_GMP_INTEGERS
  DO_TEST(big_parameter_signed_box_lexical_minimum);
  DO_TEST(big_parameter_coupled_signed_inequality_minimum);
  DO_TEST(big_parameter_signed_equality_residue_minimum);
  DO_TEST(big_parameter_reflection_lexical_maximum);
  DO_TEST(big_parameter_mixed_minimum_then_maximum);
  DO_TEST(big_parameter_mixed_maximum_then_minimum);
  DO_TEST(big_parameter_one_signed_one_native_coordinate);
  DO_TEST(big_parameter_parity_contexts_have_literal_empty_cells);
  DO_TEST(big_parameter_interleaved_dimensions_preserve_variable_priority);
  DO_TEST(big_parameter_owned_copy_assignment_and_swap_keep_literal_models);
  DO_TEST(big_parameter_incremental_cuts_refresh_the_owned_tree);
  DO_TEST(big_parameter_machine_roundtrip_retains_owned_symbolic_optima);
#endif // PPL_GMP_INTEGERS
END_MAIN
