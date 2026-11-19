/* Exact integer-answer regressions for original PIP row tightening.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>. */

#ifndef PPL_TEST_INTEGERROWS_HELPERS_HH
#define PPL_TEST_INTEGERROWS_HELPERS_HH 1

#include "ppl_test.hh"
#include "pip_test_oracle.hh"
#include <sstream>
#include <vector>

namespace {
/* @verifies PPL-SPEC-001489 */
const Variable x(0);
/* @verifies PPL-SPEC-001489 */
const Variable p(1);
/* @verifies PPL-SPEC-001489 */
const Variable y(2);
/*!
  @verifies PPL-SPEC-001489
*/
using Control = PIP_Problem::Control_Parameter_Value;

/*! \brief
  Build a parametric problem with controlled row order and solver
  strategies.

  \return
  The problem containing the selected rows, parameters and controls.

  \param input
  Constraint rows to insert.

  \param dimension
  Space dimension of the rows and problem.

  \param parameters
  Variables designated as parameters.

  \param storage
  Representation used for the constraint-system storage.

  \param reverse
  Whether to insert the input rows in reverse order.

  \param cut
  Cutting strategy to install.

  \param pivot
  Pivot-row strategy to install.

  @verifies PPL-SPEC-001489
*/
inline PIP_Problem
make_problem(const std::vector<Constraint>& input, dimension_type dimension,
             const Variables_Set& parameters, Representation storage,
             bool reverse, Control cut, Control pivot) {
  Constraint_System rows(storage);
  rows.set_space_dimension(dimension);
  for (std::size_t i = 0; i != input.size(); ++i)
    rows.insert(input[reverse ? input.size()-1-i : i]);
  PIP_Problem result(dimension, rows.begin(), rows.end(), parameters);
  result.set_control_parameter(cut);
  result.set_control_parameter(pivot);
  return result;
}

// Observe only the public original constraints, never a working tableau.
/*!
  @verifies PPL-SPEC-001489
*/
inline std::string
original_rows(const PIP_Problem& problem) {
  std::ostringstream output;
  for (auto i = problem.constraints_begin(), end = problem.constraints_end();
       i != end; ++i) i->ascii_dump(output);
  return output.str();
}

/*! \brief
  Construct the small row system used by integer-row solver tests.

  \return
  The common three constraints followed by the selected extra bounds.

  \param stage
  Select extra bounds: stage >= 1 adds an x bound; stage >= 2 adds a
  parameter bound.

  @verifies PPL-SPEC-001489
*/
inline std::vector<Constraint>
tiny_rows(int stage = 0) {
  std::vector<Constraint> input{2*x >= 2*p+1, x <= 4, p <= 3};
  if (stage >= 1) input.push_back(2*x >= 2*p+3);
  if (stage >= 2) input.push_back(p <= 1);
  return input;
}

/*!
  @verifies PPL-SPEC-001489
*/
inline PIP_Problem
tiny_problem(Representation storage, bool reverse, Control cut, Control pivot,
             int stage = 0) {
  return make_problem(tiny_rows(stage), 3, Variables_Set(p), storage,
                      reverse, cut, pivot);
}

/*!
  @verifies PPL-SPEC-001489
*/
inline bool
check_tiny(PIP_Problem& problem, int stage = 0) {
  const auto before = original_rows(problem);
  if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK()) return false;
  for (int pv = 0; pv <= (stage >= 2 ? 1 : 3); ++pv) {
    const int optimum = pv + (stage ? 2 : 1);
    const bool feasible = optimum <= 4;
    for (auto tree : {problem.solution(), problem.optimizing_solution()}) {
      std::vector<Coefficient> answer;
      const bool got = PIP_Test_Oracle::evaluate(tree, {0,pv,0},
                                                 Variables_Set(p), {x,y}, answer);
      if (got != feasible
          || (got && answer != std::vector<Coefficient>{optimum,0})) return false;
    }
  }
  return before == original_rows(problem);
}

} // namespace

#endif // PPL_TEST_INTEGERROWS_HELPERS_HH
