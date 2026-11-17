/* Recovery after partial MIP integer-coordinate insertion.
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
#include "throw_on_allocation.hh"
#include "recovery_test.hh"

namespace {

/*!
  @verifies PPL-SPEC-001473
*/
enum class State { pending, feasible, optimized, unbounded, infeasible };

/*!
  @verifies PPL-SPEC-001473
*/
MIP_Problem
source_problem(State state) {
  const Variable x(0), y(1);
  MIP_Problem source(2);
  if (state == State::optimized) {
    source.add_constraint(2*x >= 1);
    source.add_constraint(2*x <= 5);
    source.add_constraint(2*y == 1);
    source.set_objective_function(x);
  } else if (state == State::unbounded) {
    source.add_constraint(2*x == 1);
    source.add_constraint(y >= 0);
    source.set_objective_function(y);
  } else if (state == State::infeasible) {
    source.add_constraint(x >= 1);
    source.add_constraint(x <= 0);
  } else {
    source.add_constraint(2*x == 1);
    source.add_constraint(2*y == 1);
  }
  if (state == State::feasible) {
    if (!source.is_satisfiable()) {
      throw std::logic_error("Expected a feasible source model.");
    }
  } else if (state != State::pending) {
    const auto status = source.solve();
    const auto expected = state == State::infeasible ? UNFEASIBLE_MIP_PROBLEM
      : state == State::unbounded ? UNBOUNDED_MIP_PROBLEM
                                 : OPTIMIZED_MIP_PROBLEM;
    if (status != expected) {
      throw std::logic_error("Unexpected source solver state.");
    }
  }
  return source;
}

/*!
  @verifies PPL-SPEC-001473
*/
bool
check_state(State state) {
  const Variables_Set selected(Variable(0), Variable(1));
  const Variables_Set original_selected(selected);
  const MIP_Problem source = source_problem(state);
  const std::string original = Recovery_Test::representation(source);
  const bool result = Recovery_Test::allocation_frontiers(
    source,
    [&](MIP_Problem& model) { model.add_to_integer_space_dimensions(selected); },
    [](const MIP_Problem& model) {
      return model.integer_space_dimensions().size();
    });
  return result && selected == original_selected
    && original == Recovery_Test::representation(source);
}

/*! @verifies PPL-SPEC-001473 */
bool optimized_integrality_insertion_failure_prefixes() {
  return check_state(State::optimized);
}

/*! @verifies PPL-SPEC-001473 */
bool feasible_integrality_insertion_failure_prefixes() {
  return check_state(State::feasible);
}

/*! @verifies PPL-SPEC-001473 */
bool unbounded_integrality_insertion_failure_prefixes() {
  return check_state(State::unbounded);
}

/*! @verifies PPL-SPEC-001473 */
bool infeasible_integrality_insertion_failure_prefixes() {
  return check_state(State::infeasible);
}

/*! @verifies PPL-SPEC-001473 */
bool pending_integrality_insertion_failure_prefixes() {
  return check_state(State::pending);
}

/*! @verifies PPL-SPEC-001473 */
bool existing_empty_and_invalid_selections() {
  const Variable x(0), y(1), z(2);
  MIP_Problem model(2);
  model.add_constraint(x == 0);
  model.add_constraint(2*y == 1);
  model.add_to_integer_space_dimensions(Variables_Set(x));
  if (!model.is_satisfiable()) {
    return false;
  }
  const std::string original = Recovery_Test::representation(model);
  for (const Variables_Set& selected : {Variables_Set(), Variables_Set(x)}) {
    Test_Allocation::countdown = 0;
    try {
      model.add_to_integer_space_dimensions(selected);
    } catch (...) {
      Test_Allocation::countdown = -1;
      return false;
    }
    const long remaining = Test_Allocation::observed_countdown();
    Test_Allocation::countdown = -1;
    if (remaining != 0 || original != Recovery_Test::representation(model)) {
      return false;
    }
  }
  bool rejected = false;
  try {
    model.add_to_integer_space_dimensions(Variables_Set(z));
  } catch (const std::invalid_argument&) {
    rejected = true;
  }
  if (!rejected || original != Recovery_Test::representation(model)) {
    return false;
  }
  model.add_to_integer_space_dimensions(Variables_Set(x, y));
  return !model.is_satisfiable();
}

} // namespace
BEGIN_MAIN
DO_TEST(optimized_integrality_insertion_failure_prefixes);
DO_TEST(feasible_integrality_insertion_failure_prefixes);
DO_TEST(unbounded_integrality_insertion_failure_prefixes);
DO_TEST(infeasible_integrality_insertion_failure_prefixes);
DO_TEST(pending_integrality_insertion_failure_prefixes);
DO_TEST(existing_empty_and_invalid_selections);
END_MAIN
