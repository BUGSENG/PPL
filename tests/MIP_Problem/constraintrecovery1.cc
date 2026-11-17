/* Recovery after partial bulk MIP constraint insertion.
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
  @verifies PPL-SPEC-001472
*/
enum class State { pending, feasible, optimized, unbounded, infeasible };

/*!
  @verifies PPL-SPEC-001472
*/
MIP_Problem
source_problem(State state) {
  const Variable x(0);
  MIP_Problem source(2);
  source.add_to_integer_space_dimensions(Variables_Set(x));
  source.add_constraint(x >= 0);
  if (state == State::infeasible) {
    source.add_constraint(x <= -1);
  } else if (state != State::unbounded) {
    source.add_constraint(x <= 3);
  }
  source.set_objective_function(x);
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
  @verifies PPL-SPEC-001472
*/
bool
check_state(State state) {
  const Variable x(0), y(1);
  Constraint_System rows;
  rows.insert(x >= 1);
  rows.insert(x <= 2);
  rows.insert(y >= 0);
  std::ostringstream before;
  rows.ascii_dump(before);
  const MIP_Problem source = source_problem(state);
  const std::string original = Recovery_Test::representation(source);
  const bool result = Recovery_Test::allocation_frontiers(
    source, [&](MIP_Problem& model) { model.add_constraints(rows); },
    [](const MIP_Problem& model) {
      return std::distance(model.constraints_begin(), model.constraints_end());
    });
  std::ostringstream after;
  rows.ascii_dump(after);
  return result && before.str() == after.str()
    && original == Recovery_Test::representation(source);
}

/*! @verifies PPL-SPEC-001472 */
bool optimized_bulk_insertion_failure_prefixes() {
  return check_state(State::optimized);
}

/*! @verifies PPL-SPEC-001472 */
bool feasible_bulk_insertion_failure_prefixes() {
  return check_state(State::feasible);
}

/*! @verifies PPL-SPEC-001472 */
bool unbounded_bulk_insertion_failure_prefixes() {
  return check_state(State::unbounded);
}

/*! @verifies PPL-SPEC-001472 */
bool infeasible_bulk_insertion_failure_prefixes() {
  return check_state(State::infeasible);
}

/*! @verifies PPL-SPEC-001472 */
bool pending_bulk_insertion_failure_prefixes() {
  return check_state(State::pending);
}

/*! @verifies PPL-SPEC-001472 */
bool bulk_rejection_and_empty_input_preserve_values() {
  const Variable x(0), y(1), z(2);
  MIP_Problem model = source_problem(State::optimized);
  const std::string original = Recovery_Test::representation(model);
  Constraint_System invalid_dimension;
  invalid_dimension.insert(x <= 2);
  invalid_dimension.insert(z >= 0);
  Constraint_System unsupported_strict;
  unsupported_strict.insert(x <= 2);
  unsupported_strict.insert(y > 0);
  for (const Constraint_System& invalid : {invalid_dimension, unsupported_strict}) {
    bool rejected = false;
    try {
      model.add_constraints(invalid);
    } catch (const std::invalid_argument&) {
      rejected = true;
    }
    if (!rejected || Recovery_Test::representation(model) != original) {
      return false;
    }
  }
  model.add_constraints(Constraint_System());
  return Recovery_Test::matches_fresh_model(model);
}

} // namespace
BEGIN_MAIN
DO_TEST(optimized_bulk_insertion_failure_prefixes);
DO_TEST(feasible_bulk_insertion_failure_prefixes);
DO_TEST(unbounded_bulk_insertion_failure_prefixes);
DO_TEST(infeasible_bulk_insertion_failure_prefixes);
DO_TEST(pending_bulk_insertion_failure_prefixes);
DO_TEST(bulk_rejection_and_empty_input_preserve_values);
END_MAIN
