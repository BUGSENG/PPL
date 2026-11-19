/* Literal compatibility-pivot oracles for singleton candidate refinement.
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

/*! @verifies PPL-SPEC-001491 */
bool
legacy_context_has_literal_lexicographic_solution() {
  // The small system is the mathematical test02.dat example, encoded through
  // public APIs with interleaved unknown and parameter identifiers. Here p=m
  // and q=n. Its initial context is n>=3; no claim is made outside it.
  const std::vector<Constraint> rows
    = {2*x+3*y >= 8, 4*x-y >= 4, x <= q, y >= 0, y <= p, q >= 3};
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      PIP_Problem pip = problem(rows, storage, reverse, cutting, pivot);
      if (pip.solve() != OPTIMIZED_PIP_PROBLEM || !pip.OK()) {
        return false;
      }
      const PIP_Tree tree = pip.solution();
      for (int m = 0; m != 7; ++m) {
        for (int n = 3; n != 11; ++n) {
          // x=0,1 cannot satisfy both lower bounds. For m=0,1,>=2,
          // the literal lexicographic minima are respectively(4,0),(3,1),
          // and(2,2); the first also requires n>=4.
          const bool feasible = m != 0 || n >= 4;
          const std::vector<Coefficient> expected
            = m == 0 ? std::vector<Coefficient>{4, 0}
              : m == 1 ? std::vector<Coefficient>{3, 1}
              : std::vector<Coefficient>{2, 2};
          if (!point(tree, m, n, feasible, expected)) {
            return false;
          }
        }
      }
      return true;
    });
}

/*! @verifies PPL-SPEC-001491 */
bool
capped_remainder_family_keeps_unique_lexicographic_choice() {
  for (int cap : {2, 5}) {
    const std::vector<Constraint> rows
      = {x+3*y == p, y <= q, x <= cap};
    if (!PIP_Test_Oracle::for_all_modes(
      [&](auto storage, bool reverse, auto cutting, auto pivot) {
        PIP_Problem pip = problem(rows, storage, reverse, cutting, pivot);
        if (pip.solve() != OPTIMIZED_PIP_PROBLEM || !pip.OK()) {
          return false;
        }
        const PIP_Tree tree = pip.solution();
        for (int pv = 0; pv != 25; ++pv) {
          for (int qv = 0; qv != 9; ++qv) {
            // x is congruent to p mod3. Taking as much y as possible gives
            // the least nonnegative x, subject to y<=q.
            const int xv = std::max(pv-3*qv, pv%3);
            const int yv = (pv-xv)/3;
            if (!point(tree, pv, qv, xv <= cap, {xv, yv})) {
              return false;
            }
          }
        }
        return true;
      })) {
      return false;
    }
  }
  return true;
}

#ifdef PPL_GMP_INTEGERS
/*! @verifies PPL-SPEC-001491 */
bool
multilimb_cached_candidates_preserve_literal_remainders() {
  Coefficient base = 1;
  base <<= 160;
  base += 7;
  // Wide constants and cached right-hand sides with the fixed small period3.
  // These narrow parameter bounds make all42initial-context integer points
  // explicit, without asking the solver to partition a giant symbolic modulus.
  const Coefficient qbase = base/3;
  const std::vector<Constraint> rows
    = {x+3*y == p, y <= q, x <= 2,
       p >= base, p <= base+6, q >= qbase-1, q <= qbase+4};
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      PIP_Problem pip = problem(rows, storage, reverse, cutting, pivot);
      if (pip.solve() != OPTIMIZED_PIP_PROBLEM || !pip.OK()) {
        return false;
      }
      for (int pi = 0; pi != 7; ++pi) {
        const Coefficient pv = base+pi;
        for (int qi = -1; qi != 5; ++qi) {
          const Coefficient qv = qbase+qi;
          // x in[0,2] makes x+3y=p unique: x=p%3, y=floor(p/3).
          if (!point(pip.solution(), pv, qv, pv/3 <= qv, {pv%3, pv/3})) {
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
DO_TEST(legacy_context_has_literal_lexicographic_solution);
DO_TEST(capped_remainder_family_keeps_unique_lexicographic_choice);
#ifdef PPL_GMP_INTEGERS
DO_TEST(multilimb_cached_candidates_preserve_literal_remainders);
#endif
END_MAIN
