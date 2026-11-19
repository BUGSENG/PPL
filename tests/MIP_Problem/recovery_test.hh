/* Shared observations for MIP allocation-recovery tests.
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


#ifndef PPL_TEST_MIP_RECOVERY_HH
#define PPL_TEST_MIP_RECOVERY_HH

#include <iterator>
#include <ranges>
#include <sstream>

namespace Recovery_Test {

/* @verifies PPL-SPEC-001470
   @verifies PPL-SPEC-001476 */
inline bool
witness_matches(const MIP_Problem& model, const Generator& p) {
  C_Polyhedron retained(model.space_dimension());
  for (auto& constraint :
       std::ranges::subrange(model.constraints_begin(),
                             model.constraints_end())) {
    retained.add_constraint(constraint);
  }
  if (!retained.relation_with(p).implies(Poly_Gen_Relation::subsumes())) {
    return false;
  }
  for (dimension_type id : model.integer_space_dimensions()) {
    if (p.coefficient(Variable(id)) % p.divisor() != 0) {
      return false;
    }
  }
  return true;
}

/* @verifies PPL-SPEC-001470
   @verifies PPL-SPEC-001476 */
inline bool
matches_fresh_model(MIP_Problem& model) {
  if (!model.OK()) {
    return false;
  }
  MIP_Problem oracle(model.space_dimension(), model.constraints_begin(),
                     model.constraints_end(), model.integer_space_dimensions(),
                     model.objective_function(), model.optimization_mode());
  const bool feasible = oracle.is_satisfiable();
  if (model.is_satisfiable() != feasible) {
    return false;
  }
  if (feasible && !witness_matches(model, model.feasible_point())) {
    return false;
  }
  const auto expected = oracle.solve();
  if (model.solve() != expected) {
    return false;
  }
  if (expected == OPTIMIZED_MIP_PROBLEM) {
    Coefficient mn, md, on, od;
    model.optimal_value(mn, md);
    oracle.optimal_value(on, od);
    if (mn * od != on * md
        || !witness_matches(model, model.optimizing_point())) {
      return false;
    }
  }
  return model.OK();
}

/* @verifies PPL-SPEC-001470
   @verifies PPL-SPEC-001476 */
inline std::string
representation(const MIP_Problem& model) {
  std::ostringstream out;
  model.ascii_dump(out);
  return out.str();
}

/* @verifies PPL-SPEC-001470
   @verifies PPL-SPEC-001476 */
template <class Action, class Measure>
bool
allocation_frontiers(const MIP_Problem& source, Action action, Measure measure) {
  const auto original_extent = measure(source);
  bool unchanged_failure = false;
  bool retained_failure = false;
  for (long site = 0; site != 1024; ++site) {
    MIP_Problem model(source);
    bool completed = false;
    Test_Allocation::countdown = site;
    try {
      action(model);
      completed = true;
    } catch (const std::bad_alloc&) {
      // The injected boundary is the sole operation under observation.
    } catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
    const long remaining = Test_Allocation::observed_countdown();
    Test_Allocation::countdown = -1;
    if (!completed) {
      if (remaining != -1) {
        return false;
      }
      unchanged_failure |= measure(model) == original_extent;
      retained_failure |= measure(model) > original_extent;
    }
    if (!matches_fresh_model(model)) {
      nout << "Retained model disagrees with its fresh reconstruction at "
           << "allocation " << site << ".\n";
      return false;
    }
    if (completed) {
      nout << "Checked " << site << " allocation-failure frontiers.\n";
      return remaining >= 0 && unchanged_failure && retained_failure;
    }
  }
  return false;
}

} // namespace Recovery_Test
#endif
