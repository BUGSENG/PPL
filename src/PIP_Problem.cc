/* PIP_Problem class implementation: non-inline functions.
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

#include "ppl-config.h"
#include "PIP_Problem_defs.hh"
#include "PIP_Tree_defs.hh"
#include <algorithm>
#include <utility>
#include <ranges>

namespace PPL = Parma_Polyhedra_Library;

/*! \brief Displays dimension, constraints, parameters and big-parameter selection.

  Return the supplied stream without solving the problem. Use the active
  descriptor/Variable formatter; partial output can remain on stream failure.
  This is a problem description, not its reloadable solver representation.

  \relates Parma_Polyhedra_Library::PIP_Problem
*/
std::ostream&
PPL::IO_Operators::operator<<(std::ostream& s, const PIP_Problem& pip) {
  s << "Space dimension: " << pip.space_dimension();
  s << "\nConstraints:";
  const auto constraints = std::ranges::subrange{
    pip.constraints_begin(), pip.constraints_end()};
  for (const auto& constraint : constraints) {
    s << "\n" << constraint;
  }
  s << "\nProblem parameters: " << pip.parameter_space_dimensions();
  if (pip.get_big_parameter_dimension() == not_a_dimension()) {
    s << "\nNo big-parameter set.\n";
  }
  else {
    s << "\nBig-parameter: " << Variable(pip.get_big_parameter_dimension());
  }
  s << "\n";
  return s;
}

PPL::PIP_Problem::PIP_Problem(const dimension_type dim)
  : external_space_dim(dim),
    internal_space_dim(0),
    status(PARTIALLY_SATISFIABLE),
    current_solution(nullptr),
    input_cs(),
    first_pending_constraint(0),
    parameters(),
    initial_context(),
    big_parameter_dimension(not_a_dimension()) {
  // Check for space dimension overflow.
  if (dim > max_space_dimension()) {
    throw std::length_error("PPL::PIP_Problem::PIP_Problem(dim):\n"
                            "dim exceeds the maximum allowed "
                            "space dimension.");
  }
  PPL_ASSERT(OK());
}

PPL::PIP_Problem::PIP_Problem(const PIP_Problem& y)
  : external_space_dim(y.external_space_dim),
    internal_space_dim(y.internal_space_dim),
    status(y.status),
    current_solution(nullptr),
    input_cs(y.input_cs),
    first_pending_constraint(y.first_pending_constraint),
    parameters(y.parameters),
    initial_context(y.initial_context),
    control_parameters(y.control_parameters),
    big_parameter_dimension(y.big_parameter_dimension) {
  if (y.current_solution != nullptr) {
    current_solution = y.current_solution->clone();
    current_solution->set_owner(this);
  }
  PPL_ASSERT(OK());
}

PPL::PIP_Problem::~PIP_Problem() {
  delete current_solution;
}

void
PPL::PIP_Problem::m_swap(PIP_Problem& y) noexcept {
  // Swap the complete problem state, then repair each solution tree's
  // non-owning backlink to its new problem owner.
  using std::swap;
  swap(external_space_dim, y.external_space_dim);
  swap(internal_space_dim, y.internal_space_dim);
  swap(status, y.status);
  swap(current_solution, y.current_solution);
  swap(input_cs, y.input_cs);
  swap(first_pending_constraint, y.first_pending_constraint);
  swap(parameters, y.parameters);
  swap(initial_context, y.initial_context);
  swap(control_parameters, y.control_parameters);
  swap(big_parameter_dimension, y.big_parameter_dimension);
  if (current_solution != nullptr) {
    current_solution->set_owner(this);
  }
  if (y.current_solution != nullptr) {
    y.current_solution->set_owner(&y);
  }
}

/* @satisfies PPL-SPEC-001491 */
void
PPL::PIP_Problem::control_parameters_init() {
  control_parameters = {CUTTING_STRATEGY_FIRST, PIVOT_ROW_STRATEGY_FIRST};
}

/*! Builds and solves the context including pending parameter constraints.
  @satisfies PPL-SPEC-001489
    @satisfies PPL-SPEC-001488
  */
PPL::PIP_Problem_Status
PPL::PIP_Problem::solve() const {
  switch (status) {

  case UNSATISFIABLE:
    PPL_ASSERT(OK());
    return UNFEASIBLE_PIP_PROBLEM;

  case OPTIMIZED:
    PPL_ASSERT(OK());
    return OPTIMIZED_PIP_PROBLEM;

  case PARTIALLY_SATISFIABLE:
    {
      if (current_solution != nullptr
          && first_pending_constraint < input_cs.size()) {
        // Rebuild after a constraint change without mutating the previous
        // solver state until the fresh solve completes.
        PIP_Problem rebuilt(external_space_dim, input_cs.begin(), input_cs.end(),
                            parameters);
        rebuilt.control_parameters = control_parameters;
        rebuilt.big_parameter_dimension = big_parameter_dimension;
        const PIP_Problem_Status outcome = rebuilt.solve();

        delete current_solution;
        current_solution = std::exchange(rebuilt.current_solution, nullptr);
        if (current_solution != nullptr) {
          current_solution->set_owner(this);
        }
        initial_context.m_swap(rebuilt.initial_context);
        // Infeasibility in the initial context can end a cold solve before
        // any tableau is built. Keep the previously processed prefix.
        internal_space_dim = std::max(internal_space_dim, rebuilt.internal_space_dim);
        first_pending_constraint
          = std::max(first_pending_constraint, rebuilt.first_pending_constraint);
        status = rebuilt.status;
        PPL_ASSERT(OK());
        return outcome;
      }

      // Allocate PIP solution tree root, if needed.
      if (current_solution == nullptr) {
        current_solution = new PIP_Solution_Node(this);
      }

      // Properly resize context matrix.
      const dimension_type new_num_cols = parameters.size() + 1;
      const dimension_type old_num_cols = initial_context.num_columns();
      if (old_num_cols < new_num_cols) {
        initial_context.add_zero_columns(new_num_cols - old_num_cols);
      }

      // Computed once for all (to be used inside loop).
      const Variables_Set::const_iterator param_begin = parameters.begin();
      const Variables_Set::const_iterator param_end = parameters.end();

      // This flag will be set if we insert a pending constraint
      // in the initial context.
      bool check_feasible_context = false;

      // Go through all pending constraints.
      for (const Constraint& c :
           std::ranges::subrange(nth_iter(input_cs, first_pending_constraint),
                                 input_cs.end())) {
        const dimension_type c_space_dim = c.space_dimension();
        PPL_ASSERT(external_space_dim >= c_space_dim);

        // Constraints having a non-zero variable coefficient
        // should not be inserted in context.
        if (!c.expression().all_zeroes_except(parameters, dimension_type{1}, c_space_dim + 1)) {
          continue;
        }

        check_feasible_context = true;

        initial_context.add_zero_rows(1);

        Row& row = initial_context[initial_context.num_rows()-1];

        {
          Row::iterator itr = row.end();

          if (c.inhomogeneous_term() != 0) {
            itr = row.insert(dimension_type{0}, c.inhomogeneous_term());
            // Adjust inhomogeneous term if strict.
            if (c.is_strict_inequality()) {
              --(*itr);
            }
          }
          else {
            // Adjust inhomogeneous term if strict.
            if (c.is_strict_inequality()) {
              itr = row.insert(dimension_type{0}, Coefficient{-1});
            }
          }
          dimension_type i = 1;

          // Stop before the zero suffix while retaining parameter ranks.
          const dimension_type last_nonzero = (c.representation() == SPARSE)
            ? c.expression().last_nonzero() : c_space_dim;
          // itr may still be end(), but it can still be used as hint.
          for (auto pi = param_begin;
               pi != param_end; ++pi, ++i) {
            if (*pi < last_nonzero) {
              Coefficient_traits::const_reference coeff_pi
                = c.coefficient(Variable(*pi));
              if (coeff_pi != 0) {
                itr = row.insert(itr, i, coeff_pi);
              }
            }
            else {
              break;
            }
          }
        }

        // If it is an equality, also insert its negation.
        if (c.is_equality()) {
          initial_context.add_zero_rows(1);

          // The reference `row' has been invalidated.

          Row& last_row = initial_context[initial_context.num_rows()-1];

          last_row = initial_context[initial_context.num_rows()-2];

          for (auto& coefficient : last_row) {
            neg_assign(coefficient);
          }
        }
      }

      if (check_feasible_context) {
        // Check for feasibility of initial context.
        Matrix<Row> ctx_copy(initial_context);
        if (!PIP_Solution_Node::compatibility_check(ctx_copy)) {
          // Problem found to be unfeasible.
          delete current_solution;
          current_solution = nullptr;
          status = UNSATISFIABLE;
          PPL_ASSERT(OK());
          return UNFEASIBLE_PIP_PROBLEM;
        }
      }

      // Update tableau and mark constraints as no longer pending.
      current_solution->update_tableau(*this,
                                       external_space_dim,
                                       first_pending_constraint,
                                       input_cs,
                                       parameters);
      internal_space_dim = external_space_dim;
      first_pending_constraint = input_cs.size();

      // Actually solve problem.
      current_solution = current_solution->solve(*this,
                                                 check_feasible_context,
                                                 initial_context,
                                                 parameters,
                                                 external_space_dim,
                                                 /*indent_level=*/ 0);
      // Update problem status.
      status = (current_solution != nullptr) ? OPTIMIZED : UNSATISFIABLE;

      PPL_ASSERT(OK());
      return (current_solution != nullptr)
        ? OPTIMIZED_PIP_PROBLEM
        : UNFEASIBLE_PIP_PROBLEM;
    } // End of handler for PARTIALLY_SATISFIABLE case.

  } // End of switch.

  // We should not be here!
  PPL_UNREACHABLE;
}

PPL::PIP_Tree
PPL::PIP_Problem::solution() const {
  if (status == PARTIALLY_SATISFIABLE) {
    (void) solve();
  }
  return current_solution;
}

PPL::PIP_Tree
PPL::PIP_Problem::optimizing_solution() const {
  if (status == PARTIALLY_SATISFIABLE) {
    (void) solve();
  }
  return current_solution;
}

bool
PPL::PIP_Problem::OK() const {
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif

  if (external_space_dim < internal_space_dim) {
#ifndef NDEBUG
      cerr << "The internal space dimension of the PIP_Problem is "
           << "greater than its external space dimension."
           << endl;
      ascii_dump(cerr);
#endif
      return false;
    }

  // Constraint system should be space dimension compatible.
  const dimension_type input_cs_num_rows = input_cs.size();
  for (dimension_type i = input_cs_num_rows; i-- > 0; ) {
    if (input_cs[i].space_dimension() > external_space_dim) {
#ifndef NDEBUG
      cerr << "The space dimension of the PIP_Problem is smaller than "
           << "the space dimension of one of its constraints."
           << endl;
      ascii_dump(cerr);
#endif
      return false;
    }
  }

  // Test validity of control parameter values.
  Control_Parameter_Value strategy = control_parameters[CUTTING_STRATEGY];
  if ((strategy != CUTTING_STRATEGY_FIRST)
      && (strategy != CUTTING_STRATEGY_DEEPEST)
      && (strategy != CUTTING_STRATEGY_ALL)) {
#ifndef NDEBUG
    cerr << "Invalid value for the CUTTING_STRATEGY control parameter."
         << endl;
    ascii_dump(cerr);
#endif
    return false;
  }

  strategy = control_parameters[PIVOT_ROW_STRATEGY];
  if ((strategy < PIVOT_ROW_STRATEGY_FIRST)
      || (strategy > PIVOT_ROW_STRATEGY_MAX_COLUMN)) {
#ifndef NDEBUG
    cerr << "Invalid value for the PIVOT_ROW_STRATEGY control parameter."
        << endl;
    ascii_dump(cerr);
#endif
    return false;
  }

  if ((big_parameter_dimension != not_a_dimension())
      && (parameters.count(big_parameter_dimension) == 0)) {
#ifndef NDEBUG
    cerr << "The big parameter is set, but it is not a parameter." << endl;
    ascii_dump(cerr);
#endif
    return false;
  }

  if (!parameters.OK()) {
    return false;
  }
  if (!initial_context.OK()) {
    return false;
  }

  if (current_solution != nullptr) {
    // Check well formedness of the solution tree.
    if (!current_solution->OK()) {
#ifndef NDEBUG
      cerr << "The computed solution tree is broken.\n";
      ascii_dump(cerr);
#endif
      return false;
    }
    // Check that all nodes in the solution tree belong to *this.
    if (!current_solution->check_ownership(this)) {
#ifndef NDEBUG
      cerr << "There are nodes in the solution tree "
           << "that are not owned by *this.\n";
      ascii_dump(cerr);
#endif
      return false;
    }
  }

  // All checks passed.
  return true;
}

void
PPL::PIP_Problem::ascii_dump(std::ostream& s) const {
  // Serialize original problem data together with the incremental solver
  // state, keeping the tableau, mappings and status needed for reloading.
  using namespace IO_Operators;
  s << "\nexternal_space_dim: " << external_space_dim << "\n";
  s << "\ninternal_space_dim: " << internal_space_dim << "\n";

  const dimension_type input_cs_size = input_cs.size();

  s << "\ninput_cs( " << input_cs_size << " )\n";
  for (dimension_type i = 0; i < input_cs_size; ++i) {
    input_cs[i].ascii_dump(s);
  }

  s << "\nfirst_pending_constraint: " <<  first_pending_constraint << "\n";

  s << "\nstatus: ";
  switch (status) {
  case UNSATISFIABLE:
    s << "UNSATISFIABLE";
    break;
  case OPTIMIZED:
    s << "OPTIMIZED";
    break;
  case PARTIALLY_SATISFIABLE:
    s << "PARTIALLY_SATISFIABLE";
    break;
  }
  s << "\n";

  s << "\nparameters";
  parameters.ascii_dump(s);

  s << "\ninitial_context\n";
  initial_context.ascii_dump(s);

  s << "\ncontrol_parameters\n";
  for (dimension_type i = 0; i < CONTROL_PARAMETER_NAME_SIZE; ++i) {
    const Control_Parameter_Value value = control_parameters[i];
    switch (value) {
    case CUTTING_STRATEGY_FIRST:
      s << "CUTTING_STRATEGY_FIRST";
      break;
    case CUTTING_STRATEGY_DEEPEST:
      s << "CUTTING_STRATEGY_DEEPEST";
      break;
    case CUTTING_STRATEGY_ALL:
      s << "CUTTING_STRATEGY_ALL";
      break;
    case PIVOT_ROW_STRATEGY_FIRST:
      s << "PIVOT_ROW_STRATEGY_FIRST";
      break;
    case PIVOT_ROW_STRATEGY_MAX_COLUMN:
      s << "PIVOT_ROW_STRATEGY_MAX_COLUMN";
      break;
    default:
      s << "Invalid control parameter value";
      break;
    }
    s << "\n";
  }

  s << "\nbig_parameter_dimension: " << big_parameter_dimension << "\n";

  s << "\ncurrent_solution: ";
  if (current_solution == nullptr) {
    s << "BOTTOM\n";
  }
  else if (const PIP_Decision_Node* const dec
             = current_solution->as_decision()) {
    s << "DECISION\n";
    dec->ascii_dump(s);
  }
  else {
    const PIP_Solution_Node* const sol = current_solution->as_solution();
    PPL_ASSERT(sol != nullptr);
    s << "SOLUTION\n";
    sol->ascii_dump(s);
  }
}

PPL_OUTPUT_DEFINITIONS(PIP_Problem)

bool
PPL::PIP_Problem::ascii_load(std::istream& s) {
  // Load the serialized solver fields in their written order. The state
  // is replaced incrementally; token and structural checks reject malformed
  // records without promising restoration of the previous problem.
  clear();
  std::string str;
  if (!(s >> str) || (str != "external_space_dim:")) {
    return false;
  }

  if (!Implementation::ascii_load_unsigned(s, external_space_dim)
      || (external_space_dim > max_space_dimension())) {
    return false;
  }

  if (!(s >> str) || (str != "internal_space_dim:")) {
    return false;
  }

  if (!Implementation::ascii_load_unsigned(s, internal_space_dim)
      || (internal_space_dim > external_space_dim)) {
    return false;
  }

  if (!(s >> str) || (str != "input_cs(")) {
    return false;
  }

  dimension_type input_cs_size{};

  if (!Implementation::ascii_load_unsigned(s, input_cs_size)
      || (input_cs_size > input_cs.max_size())) {
    return false;
  }

  if (!(s >> str) || (str != ")")) {
    return false;
  }

  Constraint c(Constraint::zero_dim_positivity());
  for (dimension_type i = 0; i < input_cs_size; ++i) {
    if (!c.ascii_load(s) || (c.space_dimension() > external_space_dim)) {
      return false;
    }
    input_cs.push_back(c);
  }

  if (!(s >> str) || (str != "first_pending_constraint:")) {
    return false;
  }

  if (!Implementation::ascii_load_unsigned(s, first_pending_constraint)
      || (first_pending_constraint > input_cs_size)) {
    return false;
  }

  for (dimension_type i = 0; i < first_pending_constraint; ++i) {
    if (input_cs[i].space_dimension() > internal_space_dim) {
      return false;
    }
  }

  if (!(s >> str) || (str != "status:")) {
    return false;
  }

  if (!(s >> str)) {
    return false;
  }

  if (str == "UNSATISFIABLE") {
    status = UNSATISFIABLE;
  }
  else if (str == "OPTIMIZED") {
    status = OPTIMIZED;
  }
  else if (str == "PARTIALLY_SATISFIABLE") {
    status = PARTIALLY_SATISFIABLE;
  }
  else {
    return false;
  }

  if (status == OPTIMIZED
      && (internal_space_dim != external_space_dim
          || first_pending_constraint != input_cs_size)) {
    return false;
  }

  if (!(s >> str) || (str != "parameters")) {
    return false;
  }

  if (!parameters.ascii_load(s)
      || (!parameters.empty() && (*parameters.rbegin() >= external_space_dim))) {
    return false;
  }

  if (!(s >> str) || (str != "initial_context")) {
    return false;
  }

  const dimension_type context_columns = parameters.size() + 1;
  if (!initial_context.ascii_load(s, initial_context.max_num_rows(),
                                 context_columns)
      || (initial_context.num_rows() != 0 && initial_context.num_columns() == 0)
      || (status == OPTIMIZED && initial_context.num_columns() != context_columns)) {
    return false;
  }

  if (!(s >> str) || (str != "control_parameters")) {
    return false;
  }

  for (dimension_type i = 0; i < CONTROL_PARAMETER_NAME_SIZE; ++i) {
    if (!(s >> str)) {
      return false;
    }
    Control_Parameter_Value value{};
    if (str == "CUTTING_STRATEGY_FIRST") {
      value = CUTTING_STRATEGY_FIRST;
    }
    else if (str == "CUTTING_STRATEGY_DEEPEST") {
      value = CUTTING_STRATEGY_DEEPEST;
    }
    else if (str == "CUTTING_STRATEGY_ALL") {
      value = CUTTING_STRATEGY_ALL;
    }
    else if (str == "PIVOT_ROW_STRATEGY_FIRST") {
      value = PIVOT_ROW_STRATEGY_FIRST;
    }
    else if (str == "PIVOT_ROW_STRATEGY_MAX_COLUMN") {
      value = PIVOT_ROW_STRATEGY_MAX_COLUMN;
    }
    else {
      return false;
    }
    if (((i == CUTTING_STRATEGY) && (value > CUTTING_STRATEGY_ALL))
        || ((i == PIVOT_ROW_STRATEGY) && (value < PIVOT_ROW_STRATEGY_FIRST))) {
      return false;
    }
    control_parameters[i] = value;
  }

  if (!(s >> str) || (str != "big_parameter_dimension:")) {
    return false;
  }
  if (!Implementation::ascii_load_unsigned(s, big_parameter_dimension)
      || ((big_parameter_dimension != not_a_dimension())
          && (parameters.count(big_parameter_dimension) == 0))) {
    return false;
  }

  // Release current_solution tree (if any).
  delete current_solution;
  current_solution = nullptr;
  // Load current_solution (if any).
  if (!(s >> str) || (str != "current_solution:")) {
    return false;
  }
  if (!(s >> str)) {
    return false;
  }
  if (str == "BOTTOM") {
    return status == UNSATISFIABLE
      || (status == PARTIALLY_SATISFIABLE && internal_space_dim == 0
          && first_pending_constraint == 0);
  }
  if (status == UNSATISFIABLE) {
    return false;
  }
  if (str == "DECISION") {
    PIP_Decision_Node* const dec = new PIP_Decision_Node(nullptr, nullptr, nullptr);
    current_solution = dec;
    if (!dec->ascii_load(s)) {
      return false;
    }
    dec->set_owner(this);
  }
  else if (str == "SOLUTION") {
    PIP_Solution_Node* const sol = new PIP_Solution_Node(nullptr);
    current_solution = sol;
    if (!sol->ascii_load(s)) {
      return false;
    }
    sol->set_owner(this);
  }
  else {
    // Unknown node kind.
    return false;
  }

  // The tree belongs to the processed dimensions, which can be a proper
  // prefix of the external dimensions while additions are pending.
  const auto processed_params = static_cast<dimension_type>(
      std::distance(parameters.begin(),
                    parameters.lower_bound(internal_space_dim)));
  const dimension_type decision_dims = internal_space_dim - processed_params;
  const auto uses_parameters = [&](const auto& expression, dimension_type end) {
    for (auto it = expression.begin(), finish = expression.end();
         it != finish; ++it) {
      const dimension_type index = it.variable().id();
      if (index >= end
          || (index < internal_space_dim && parameters.count(index) == 0)) {
        return false;
      }
    }
    return true;
  };
  const auto tree_matches_model = [&](const auto& check, const PIP_Tree_Node& node,
                                      dimension_type next_artificial) -> bool {
    // Definitions may use previous artificial parameters, but never themselves
    // or a parameter introduced farther down the tree.
    for (const auto& parameter : node.artificial_parameters) {
      if (next_artificial == max_space_dimension()
          || !uses_parameters(parameter, next_artificial)) {
        return false;
      }
      ++next_artificial;
    }
    for (const auto& guard : node.constraints_) {
      const auto expression = guard.expression();
      if (!uses_parameters(expression, next_artificial)) {
        return false;
      }
    }
    if (const auto* leaf = node.as_solution()) {
      const dimension_type expected
        = processed_params + (next_artificial - internal_space_dim) + 1;
      // An interrupted first solve may have constructed only the empty root.
      const bool pristine = status == PARTIALLY_SATISFIABLE
        && internal_space_dim == 0 && next_artificial == 0
        && leaf->tableau.t.num_rows() == 0 && leaf->tableau.t.num_columns() == 0;
      if (leaf->tableau.s.num_columns() != decision_dims
          || (!pristine && leaf->tableau.t.num_columns() != expected)) {
        return false;
      }
      if (leaf->solution_valid) {
        for (const auto& expression : leaf->solution) {
          if (!uses_parameters(expression, next_artificial)) {
            return false;
          }
        }
      }
      return true;
    }
    const auto* decision = node.as_decision();
    const auto* when_true = decision->child_node(true);
    const auto* when_false = decision->child_node(false);
    return when_true != nullptr && check(check, *when_true, next_artificial)
      && (when_false == nullptr || check(check, *when_false, next_artificial));
  };
  return tree_matches_model(tree_matches_model, *current_solution, internal_space_dim)
    && OK();
}

void
PPL::PIP_Problem::clear() {
  // Release the owned solution tree and restore the zero-dimensional
  // unsolved problem, including default controls and no selected parameters.
  external_space_dim = 0;
  internal_space_dim = 0;
  status = PARTIALLY_SATISFIABLE;
  if (current_solution != nullptr) {
    delete current_solution;
    current_solution = nullptr;
  }
  input_cs.clear();
  first_pending_constraint = 0;
  parameters.clear();
  initial_context.clear();
  control_parameters_init();
  big_parameter_dimension = not_a_dimension();
}

void
PPL::PIP_Problem
::add_space_dimensions_and_embed(const dimension_type m_vars,
                                 const dimension_type m_params) {
  // Adding no space dims at all is a no-op:
  // this avoids invalidating problem status (if it was optimized).
  if ((m_vars == 0) && (m_params == 0)) {
    return;
  }

  // The space dimension of the resulting PIP problem should not
  // overflow the maximum allowed space dimension.
  dimension_type available = max_space_dimension() - space_dimension();
  bool should_throw = (m_vars > available);
  if (!should_throw) {
    available -= m_vars;
    should_throw = (m_params > available);
  }
  if (should_throw) {
    throw std::length_error("PPL::PIP_Problem::"
                            "add_space_dimensions_and_embed(m_v, m_p):\n"
                            "adding m_v+m_p new space dimensions exceeds "
                            "the maximum allowed space dimension.");
  }
  // First add PIP variables ...
  external_space_dim += m_vars;
  // ... then add PIP parameters.
  for (dimension_type i = m_params; i-- > 0; ) {
    parameters.insert(Variable(external_space_dim));
    ++external_space_dim;
  }
  // Update problem status.
  if (status != UNSATISFIABLE) {
    status = PARTIALLY_SATISFIABLE;
  }
  PPL_ASSERT(OK());
}

void
PPL::PIP_Problem
::add_to_parameter_space_dimensions(const Variables_Set& p_vars) {
  if (p_vars.space_dimension() > external_space_dim) {
    throw std::invalid_argument("PPL::PIP_Problem::"
                                "add_to_parameter_space_dimension(p_vars):\n"
                                "*this and p_vars are dimension "
                                "incompatible.");
  }
  // Only the processed prefix can contain forbidden decision variables.
  auto first_unprocessed = p_vars.begin();
  const auto p_end = p_vars.end();
  for (; first_unprocessed != p_end
         && *first_unprocessed < internal_space_dim; ++first_unprocessed) {
    if (parameters.count(*first_unprocessed) == 0) {
      throw std::invalid_argument("PPL::PIP_Problem::"
                                  "add_to_parameter_space_dimension(p_vars):"
                                  "p_vars contain variable indices.");
    }
  }
  const dimension_type original_size = parameters.size();
  parameters.insert(first_unprocessed, p_end);

  // If a new parameter was inserted, set the internal status to
  // PARTIALLY_SATISFIABLE.
  if ((parameters.size() != original_size) && (status != UNSATISFIABLE)) {
    status = PARTIALLY_SATISFIABLE;
  }
}

void
PPL::PIP_Problem::add_constraint(const Constraint& c) {
  // Append the new constraint as pending work while preserving known
  // infeasibility; every other cached solution status needs reprocessing.
  if (c.space_dimension() > external_space_dim) {
    std::ostringstream s;
    s << "PPL::PIP_Problem::add_constraint(c):\n"
      << "dim == "<< external_space_dim << " and c.space_dimension() == "
      << c.space_dimension() << " are dimension incompatible.";
    throw std::invalid_argument(s.str());
  }
  input_cs.push_back(c);
  // Update problem status.
  if (status != UNSATISFIABLE) {
    status = PARTIALLY_SATISFIABLE;
  }
}

/* @satisfies PPL-SPEC-001488 */
void
PPL::PIP_Problem::reserve_additional_constraints(
    const Constraint_Sequence::size_type count) {
  const auto maximum = input_cs.max_size();
  const auto size = input_cs.size();
  if (count > maximum - size) {
    throw std::length_error("PPL::PIP_Problem: too many constraints.");
  }
  if (count <= input_cs.capacity() - size) {
    return;
  }
  auto capacity = size + count;
  const auto old_capacity = input_cs.capacity();
  const auto grown_capacity = old_capacity > maximum - old_capacity
    ? maximum : old_capacity + old_capacity;
  if (capacity < grown_capacity) {
    capacity = grown_capacity;
  }
  input_cs.reserve(capacity);
}

void
PPL::PIP_Problem::add_constraints(const Constraint_System& cs) {
  if (cs.space_dimension() > external_space_dim) {
    throw std::invalid_argument("PPL::PIP_Problem::add_constraints(cs): "
                                "incompatible dimensions.");
  }
  // Constraint_System iterators are multipass and hide internal rows.
  // Count the public constraints rather than reserving for physical rows.
  const auto count = std::distance(cs.begin(), cs.end());
  reserve_additional_constraints(
    static_cast<Constraint_Sequence::size_type>(count));
  for (const Constraint& current_constraint : std::as_const(cs)) {
    add_constraint(current_constraint);
  }
}

bool
PPL::PIP_Problem::is_satisfiable() const {
  if (status == PARTIALLY_SATISFIABLE) {
    (void) solve();
  }
  return status == OPTIMIZED;
}

void
PPL::PIP_Problem::set_control_parameter(Control_Parameter_Value value) {
  // Map each admitted strategy value to its control family and reject
  // values belonging to neither the cutting nor pivot-selection policies.
  switch (value) {
  case CUTTING_STRATEGY_FIRST: // Fall through.
  case CUTTING_STRATEGY_DEEPEST: // Fall through.
  case CUTTING_STRATEGY_ALL:
    control_parameters[CUTTING_STRATEGY] = value;
    break;
  case PIVOT_ROW_STRATEGY_FIRST: // Fall through.
  case PIVOT_ROW_STRATEGY_MAX_COLUMN:
    control_parameters[PIVOT_ROW_STRATEGY] = value;
    break;
  default:
    throw std::invalid_argument("PPL::PIP_Problem::set_control_parameter(v)"
                                ":\ninvalid value.");
  }
}

void
PPL::PIP_Problem::set_big_parameter_dimension(dimension_type big_dim) {
  if (parameters.count(big_dim) == 0) {
    throw std::invalid_argument("PPL::PIP_Problem::"
                                "set_big_parameter_dimension(big_dim):\n"
                                "dimension 'big_dim' is not a parameter.");
  }
  if (big_dim < internal_space_dim) {
    throw std::invalid_argument("PPL::PIP_Problem::"
                                "set_big_parameter_dimension(big_dim):\n"
                                "only newly-added parameters can be"
                                "converted into the big parameter.");
  }
  big_parameter_dimension = big_dim;
}

PPL::memory_size_type
PPL::PIP_Problem::external_memory_in_bytes() const {
  memory_size_type n = initial_context.external_memory_in_bytes();
  // Adding the external memory for `current_solution'.
  if (current_solution != nullptr) {
    n += current_solution->total_memory_in_bytes();
  }
  // Adding the external memory for `input_cs'.
  n += input_cs.capacity() * sizeof(Constraint);
  for (const auto& constraint : std::as_const(input_cs)) {
    n += (constraint.external_memory_in_bytes());
  }
  // Use the same set-node storage estimate as Variables_Set.
  n += parameters.external_memory_in_bytes();

  return n;
}

PPL::memory_size_type
PPL::PIP_Problem::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

void
PPL::PIP_Problem::print_solution(std::ostream& s, int indent) const {
  // Print only a solved outcome. An unsatisfiable problem has no solution
  // tree; a provisional problem has no solution suitable for presentation.
  switch (status) {

  case UNSATISFIABLE:
    PPL_ASSERT(current_solution == nullptr);
    PIP_Tree_Node::indent_and_print(s, indent, "_|_\n");
    break;

  case OPTIMIZED:
    PPL_ASSERT(current_solution != nullptr);
    current_solution->print(s, indent);
    break;

  case PARTIALLY_SATISFIABLE:
    throw std::logic_error("PIP_Problem::print_solution():\n"
                           "the PIP problem has not been solved.");
  }
}
