/* Literal integer oracles for cached compatibility pivot candidates.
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
along with this program; if not, see <https://www.gnu.org/licenses/>. */

#include "ppl_test.hh"
#include "pip_test_oracle.hh"
#include <algorithm>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001491
*/
const Variable x(0);
/*!
  @verifies PPL-SPEC-001491
*/
const Variable p(1);
/*!
  @verifies PPL-SPEC-001491
*/
const Variable y(2);
/*!
  @verifies PPL-SPEC-001491
*/
const Variable q(3);

/*!
  @verifies PPL-SPEC-001491
*/
Variables_Set
parameters() {
  Variables_Set result;
  result.insert(p);
  result.insert(q);
  return result;
}

/* @verifies PPL-SPEC-001489 */
template <typename Cutting, typename Pivot>
PIP_Problem
problem(const std::vector<Constraint>& input, Representation storage,
        bool reverse, Cutting cutting, Pivot pivot) {
  Constraint_System rows(storage);
  rows.set_space_dimension(4);
  for (std::size_t i = 0; i != input.size(); ++i) {
    rows.insert(input.at(reverse ? input.size()-1-i : i));
  }
  PIP_Problem result(4, rows.begin(), rows.end(), parameters());
  result.set_control_parameter(cutting);
  result.set_control_parameter(pivot);
  return result;
}

/*!
  @verifies PPL-SPEC-001491
*/
bool
point(const PIP_Tree_Node* tree, const Coefficient& pv,
      const Coefficient& qv, bool expected_feasible,
      const std::vector<Coefficient>& expected) {
  std::vector<Coefficient> values(4), answer;
  values.at(p.id()) = pv;
  values.at(q.id()) = qv;
  const bool feasible
    = PIP_Test_Oracle::evaluate(tree, values, parameters(), {x, y}, answer);
  if (feasible != expected_feasible || (feasible && answer != expected)) {
    nout << "p=" << pv << ", q=" << qv << ", feasible=" << feasible << '\n';
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001491
*/
int
least_x(int pv, int qv) {
  // With y<=3, feasibility requires x>=p-3 and 2*x>=q-3.
  const int half = qv <= 3 ? 0 : (qv-2)/2;
  return std::max({0, pv-3, half});
}

/*! @verifies PPL-SPEC-001491 */
bool
bounded_lower_envelope_has_literal_minima() {
  // Two competing lower bounds and independent caps give both feasible
  // parameter cells and bottom cells.  This is not the remainder family
  // used by compatibilitysingleton1.
  const std::vector<Constraint> rows
    = {x+y >= p, 2*x+y >= q, x <= 2, y <= 3};
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      PIP_Problem pip = problem(rows, storage, reverse, cutting, pivot);
      if (pip.solve() != OPTIMIZED_PIP_PROBLEM || !pip.OK()) {
        return false;
      }
      for (int pv = 0; pv != 9; ++pv) {
        for (int qv = 0; qv != 13; ++qv) {
          const int xv = least_x(pv, qv);
          // At the least admissible x, take the greatest lower bound on y.
          const int yv = std::max({0, pv-xv, qv-2*xv});
          if (!point(pip.solution(), pv, qv, xv <= 2 && yv <= 3,
                     {xv, yv})) {
            return false;
          }
        }
      }
      return true;
    });
}

/*! @verifies PPL-SPEC-001491 */
bool
parallel_bounds_and_tied_parameter_faces_keep_literal_choices() {
  const std::vector<Constraint> rows
    = {x+y >= p, 2*x+2*y >= q, x-y <= 2, y-x <= 2,
       x <= 3, y <= 3};
  // The required sum is h=max(p,ceil(q/2)).  Under the two caps and the
  // difference bounds, its seven possible minima are literal pairs below.
  // In particular q=2*p ties the two lower bounds exactly.
  const int expected_x[] = {0, 0, 0, 1, 1, 2, 3};
  const int expected_y[] = {0, 1, 2, 2, 3, 3, 3};
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      PIP_Problem pip = problem(rows, storage, reverse, cutting, pivot);
      if (pip.solve() != OPTIMIZED_PIP_PROBLEM || !pip.OK()) {
        return false;
      }
      for (int pv = 0; pv != 9; ++pv) {
        for (int qv = 0; qv != 15; ++qv) {
          const int h = std::max(pv, (qv+1)/2);
          const bool feasible = h <= 6;
          const std::vector<Coefficient> expected
            = feasible ? std::vector<Coefficient>{expected_x[h], expected_y[h]}
                       : std::vector<Coefficient>();
          if (!point(pip.solution(), pv, qv, feasible, expected)) {
            return false;
          }
        }
      }
      return true;
    });
}

#ifdef PPL_GMP_INTEGERS
/*! @verifies PPL-SPEC-001491 */
bool
multilimb_cached_ratios_keep_translated_lower_envelope() {
  Coefficient base = 1;
  base <<= 160;
  base += 11;
  // Translating only the parameters leaves the same small literal oracle,
  // while cached costs and cross-products can contain multilimb constants.
  const std::vector<Constraint> rows
    = {x+y >= p-base, 2*x+y >= q-2*base, x <= 2, y <= 3,
       p >= base, p <= base+8, q >= 2*base, q <= 2*base+12};
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      PIP_Problem pip = problem(rows, storage, reverse, cutting, pivot);
      if (pip.solve() != OPTIMIZED_PIP_PROBLEM || !pip.OK()) {
        return false;
      }
      for (int pi = 0; pi != 9; ++pi) {
        for (int qi = 0; qi != 13; ++qi) {
          const int xv = least_x(pi, qi);
          const int yv = std::max({0, pi-xv, qi-2*xv});
          if (!point(pip.solution(), base+pi, 2*base+qi,
                     xv <= 2 && yv <= 3, {xv, yv})) {
            return false;
          }
        }
      }
      return true;
    });
}
#endif

} // namespace

BEGIN_MAIN
DO_TEST(bounded_lower_envelope_has_literal_minima);
DO_TEST(parallel_bounds_and_tied_parameter_faces_keep_literal_choices);
#ifdef PPL_GMP_INTEGERS
DO_TEST(multilimb_cached_ratios_keep_translated_lower_envelope);
#endif
END_MAIN
