/* Exact public-tree oracles for FIRST sign-query scheduling.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed WITHOUT ANY WARRANTY; without even the implied
warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
See COPYING or <https://www.gnu.org/licenses/>. */

#include "ppl_test.hh"
#include "pip_test_oracle.hh"
#include <stdexcept>
#include <vector>

namespace {

// Interleave parameters and unknowns to exercise parameter ranks as well.
/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001491 */
const Variable x(0);
/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001491 */
const Variable p(1);
/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001491 */
const Variable y(2);
/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001491 */
const Variable q(3);
/*!
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
enum Family { STRICT_NEGATIVE, NONPOSITIVE, ZERO_FACE, FLOORS, EQUALITY };

/*!
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
Variables_Set
parameters() {
  Variables_Set result;
  result.insert(p);
  result.insert(q);
  return result;
}

/*!
  @verifies PPL-SPEC-001489
*/
std::vector<Constraint>
input(Family family, const Coefficient& base) {
  std::vector<Constraint> result
    = {x <= 6, y <= 12, p >= base, p <= base + 5,
       q >= base, q <= base + 5,
       p >= q + (family == STRICT_NEGATIVE ? 1 : 0)};
  switch (family) {
  case STRICT_NEGATIVE:
    // Each parameter row has coefficients of both signs, but the context
    // proves it strictly negative. Later rows are eligible for deferral.
    result.push_back(x >= p - q);
    result.push_back(y >= 2*p - q - base);
    result.push_back(x + y >= 3*p - 2*q - base);
    break;
  case NONPOSITIVE:
    // Nonnegative and negative are both compatible; strict positive is
    // incompatible. The second refinement loop must preserve p=q.
    result.push_back(x >= p - q);
    result.push_back(y >= 2*p - 2*q);
    result.push_back(x + y >= 3*p - 3*q);
    break;
  case ZERO_FACE:
    // A row without a positive pivot can only be satisfied on its zero
    // face. Other rows do have positive pivots and must not erase it.
    result.push_back(x <= q - p);
    result.push_back(y >= 2*p - q - base);
    result.push_back(x + y >= p - base);
    break;
  case FLOORS:
    result.push_back(3*x >= p - q + 1);
    result.push_back(2*y >= 2*p - q - base + x);
    result.push_back(x + y >= p - q + 2);
    break;
  case EQUALITY:
    result.push_back(2*x == p - q);
    result.push_back(3*y >= p + q - 2*base + x + 1);
    break;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
Constraint
pending(int stage, const Coefficient& base) {
  return stage == 1 ? p <= q + 3
    : stage == 2 ? p + q >= 2*base + 3 : p == q + 2;
}

/*!
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
bool
in_context(Family family, int stage, int pv, int qv) {
  return pv >= qv + (family == STRICT_NEGATIVE ? 1 : 0)
    && (stage < 1 || pv <= qv + 3)
    && (stage < 2 || pv + qv >= 3)
    && (stage < 3 || pv == qv + 2);
}

// These scalar predicates do not evaluate PPL expressions or constraints.
// Bounds x<=6 and y<=12 make lexicographic enumeration complete.
/*!
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
bool
admitted(Family family, int xv, int yv, int pv, int qv) {
  switch (family) {
  case STRICT_NEGATIVE:
    return xv >= pv-qv && yv >= 2*pv-qv && xv+yv >= 3*pv-2*qv;
  case NONPOSITIVE:
    return xv >= pv-qv && yv >= 2*pv-2*qv && xv+yv >= 3*pv-3*qv;
  case ZERO_FACE:
    return xv <= qv-pv && yv >= 2*pv-qv && xv+yv >= pv;
  case FLOORS:
    return 3*xv >= pv-qv+1 && 2*yv >= 2*pv-qv+xv
      && xv+yv >= pv-qv+2;
  case EQUALITY:
    return 2*xv == pv-qv && 3*yv >= pv+qv+xv+1;
  }
  throw std::logic_error("unknown oracle family");
}

/*!
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
bool
has_artificial_parameter(const PIP_Tree_Node* tree) {
  if (tree == nullptr) return false;
  if (tree->art_parameter_begin() != tree->art_parameter_end()) return true;
  const auto* decision = tree->as_decision();
  return decision != nullptr
    && (has_artificial_parameter(decision->child_node(true))
        || has_artificial_parameter(decision->child_node(false)));
}

/*!
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001490
  @verifies PPL-SPEC-001491
*/
bool
check(PIP_Problem& problem, Family family, int stage,
      const Coefficient& base, bool* artificial = nullptr) {
  const auto status = problem.solve();
  const PIP_Tree tree = problem.solution();
  if (!problem.OK() || (tree != nullptr && !tree->OK())) return false;
  bool any_feasible = false;
  for (int pv = 0; pv <= 5; ++pv) {
    for (int qv = 0; qv <= 5; ++qv) {
      // Initial contexts are allowed to be omitted from the public tree.
      if (!in_context(family, stage, pv, qv)) continue;
      bool expected_feasible = false;
      std::vector<Coefficient> expected;
      for (int xv = 0; xv <= 6 && !expected_feasible; ++xv) {
        for (int yv = 0; yv <= 12; ++yv) {
          if (admitted(family, xv, yv, pv, qv)) {
            expected_feasible = true;
            expected = {xv, yv};
            break;
          }
        }
      }
      any_feasible = any_feasible || expected_feasible;
      std::vector<Coefficient> values(4), answer;
      values[p.id()] = base + pv;
      values[q.id()] = base + qv;
      for (PIP_Tree view : {tree, problem.optimizing_solution()}) {
        const bool actual = PIP_Test_Oracle::evaluate(
          view, values, parameters(), {x, y}, answer);
        if (actual != expected_feasible || (actual && answer != expected)) {
          nout << "family=" << family << " stage=" << stage
               << " p=" << pv << " q=" << qv << '\n';
          return false;
        }
      }
    }
  }
  if (artificial != nullptr)
    *artificial = *artificial || has_artificial_parameter(tree);
  return status == (any_feasible ? OPTIMIZED_PIP_PROBLEM
                                  : UNFEASIBLE_PIP_PROBLEM)
    && (tree != nullptr) == any_feasible;
}

/*!
  @verifies PPL-SPEC-001489
*/
template <typename Cutting, typename Pivot>
PIP_Problem
problem(Family family, Representation storage, bool reverse,
        Cutting cutting, Pivot pivot, const Coefficient& base = 0) {
  const auto rows = input(family, base);
  Constraint_System cs(storage);
  cs.set_space_dimension(4);
  for (std::size_t i = 0; i != rows.size(); ++i)
    cs.insert(rows.at(reverse ? rows.size()-1-i : i));
  PIP_Problem result(4, cs.begin(), cs.end(), parameters());
  result.set_control_parameter(cutting);
  result.set_control_parameter(pivot);
  return result;
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001490
    @verifies PPL-SPEC-001491 */
bool
mixed_rows_zero_faces_floors_and_equalities_have_literal_optima() {
  bool artificial = false;
  const bool result = PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      for (auto family : {STRICT_NEGATIVE, NONPOSITIVE, ZERO_FACE,
                           FLOORS, EQUALITY}) {
        PIP_Problem pip = problem(family, storage, reverse, cutting, pivot);
        if (!check(pip, family, 0, 0, &artificial)) return false;
      }
      return true;
    });
  return result && artificial;
}

/*! @verifies PPL-SPEC-001488
    @verifies PPL-SPEC-001489 */
bool
incremental_contexts_revisit_deferred_rows() {
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      for (auto family : {NONPOSITIVE, ZERO_FACE, FLOORS, EQUALITY}) {
        PIP_Problem incremental
          = problem(family, storage, reverse, cutting, pivot);
        for (int stage = 0; stage != 4; ++stage) {
          if (stage != 0) incremental.add_constraint(pending(stage, 0));
          PIP_Problem fresh = problem(family, storage, reverse, cutting, pivot);
          for (int i = 1; i <= stage; ++i) fresh.add_constraint(pending(i, 0));
          if (!check(incremental, family, stage, 0)
              || !check(fresh, family, stage, 0)) return false;
        }
      }
      return true;
    });
}

/*!
  @verifies PPL-SPEC-001489
*/
struct Interrupted : std::exception {};
/*!
  @verifies PPL-SPEC-001489
*/
long checkpoints = 0;
/*!
  @verifies PPL-SPEC-001489
*/
long remaining = -1;
/*!
  @verifies PPL-SPEC-001489
*/
void checkpoint() {
  ++checkpoints;
  if (remaining >= 0 && remaining-- == 0) throw Interrupted();
}
/*!
  @verifies PPL-SPEC-001489
*/
struct Hook {
  void (*saved)();
  /*!
    @verifies PPL-SPEC-001489
  */
  Hook() : saved(Weightwatch_Traits::check_function) {
    Weightwatch_Traits::check_function = checkpoint;
  }
  /*! \brief
    Restore the weightwatch hook and disable the test failure countdown.

    @verifies PPL-SPEC-001489
  */
  ~Hook() { Weightwatch_Traits::check_function = saved; remaining = -1; }
};

/*! @verifies PPL-SPEC-001489 */
bool
interruption_at_each_checkpoint_allows_public_problem_retry() {
  for (auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                     PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
    PIP_Problem complete = problem(STRICT_NEGATIVE, SPARSE, false,
                                  PIP_Problem::CUTTING_STRATEGY_FIRST, pivot);
    checkpoints = 0;
    {
      Hook hook;
      if (complete.solve() != OPTIMIZED_PIP_PROBLEM) return false;
    }
    const long count = checkpoints;
    if (count == 0) return false;
    for (long position = 0; position != count; ++position) {
      PIP_Problem retry = problem(STRICT_NEGATIVE, SPARSE, false,
                                 PIP_Problem::CUTTING_STRATEGY_FIRST, pivot);
      bool interrupted = false;
      remaining = position;
      try {
        Hook hook;
        (void) retry.solve();
      } catch (const Interrupted&) { interrupted = true; }
      if (!interrupted || !check(retry, STRICT_NEGATIVE, 0, 0)) return false;
      // Also revisit its retained signs after a pending context addition.
      retry.add_constraint(pending(1, 0));
      if (!check(retry, STRICT_NEGATIVE, 1, 0)) return false;
    }
  }
  return true;
}

#ifdef PPL_GMP_INTEGERS
/*! @verifies PPL-SPEC-001489 */
bool
multilimb_parameter_translation_preserves_the_complete_bounded_graph() {
  Coefficient base = 1;
  base <<= 160;
  base += 17;
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cutting, auto pivot) {
      for (auto family : {STRICT_NEGATIVE, NONPOSITIVE, ZERO_FACE,
                           FLOORS, EQUALITY}) {
        PIP_Problem pip = problem(family, storage, reverse, cutting, pivot,
                                  base);
        if (!check(pip, family, 0, base)) return false;
      }
      return true;
    });
}
#endif

} // namespace

BEGIN_MAIN
DO_TEST(mixed_rows_zero_faces_floors_and_equalities_have_literal_optima);
DO_TEST(incremental_contexts_revisit_deferred_rows);
DO_TEST(interruption_at_each_checkpoint_allows_public_problem_retry);
#ifdef PPL_GMP_INTEGERS
DO_TEST(multilimb_parameter_translation_preserves_the_complete_bounded_graph);
#endif
END_MAIN
