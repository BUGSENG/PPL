/* Const PIP solving and parametric-value caches.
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

#include "ppl.hh"
#include <cstdio>
using namespace Parma_Polyhedra_Library;

/*! \brief Check solving and coordinate caches on genuinely const PIP objects.
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001503
*/
int main() {
  const Variable x(0), parameter_id(1);
  const Variables_Set parameters(parameter_id);
  Constraint_System constraints;
  constraints.insert(x >= parameter_id + 1);
  const PIP_Problem problem(2, constraints.begin(), constraints.end(), parameters);
  if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK()) {
    return 1;
  }
  const PIP_Tree tree = problem.solution();
  const PIP_Solution_Node* const leaf = tree->as_solution();
  if (leaf == nullptr) {
    return 2;
  }
  // Copy before the parametric-value cache is populated: the copy itself is const.
  struct Frozen_Solution final : PIP_Solution_Node {
    explicit Frozen_Solution(const PIP_Solution_Node& source)
      : PIP_Solution_Node(source) {
    }
  };
  const Frozen_Solution node(*leaf);
  for (unsigned repeat = 0; repeat != 3; ++repeat) {
    const Linear_Expression& value = node.parametric_values(x);
    if (value.coefficient(parameter_id) != 1 || value.inhomogeneous_term() != 1
        || !node.OK() || problem.solve() != OPTIMIZED_PIP_PROBLEM) {
      return 3;
    }
  }
  constraints.insert(x <= parameter_id);
  const PIP_Problem impossible(2, constraints.begin(), constraints.end(),
                               parameters);
  if (impossible.solve() != UNFEASIBLE_PIP_PROBLEM
      || impossible.solve() != UNFEASIBLE_PIP_PROBLEM || !impossible.OK()) {
    return 4;
  }
  std::puts("Const PIP solving and parametric-value caches passed.");
}
