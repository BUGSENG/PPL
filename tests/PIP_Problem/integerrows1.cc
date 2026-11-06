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

#include "ppl_test.hh"
#include "pip_test_oracle.hh"
#include "throw_on_allocation.hh"
#include <algorithm>
#include <sstream>
#include <vector>

namespace {
const Variable x(0), p(1), y(2), q(3);
using Control = PIP_Problem::Control_Parameter_Value;

PIP_Problem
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
std::string
original_rows(const PIP_Problem& problem) {
  std::ostringstream output;
  for (auto i = problem.constraints_begin(), end = problem.constraints_end();
       i != end; ++i) i->ascii_dump(output);
  return output.str();
}

std::vector<Constraint>
tiny_rows(int stage = 0) {
  std::vector<Constraint> input{2*x >= 2*p+1, x <= 4, p <= 3};
  if (stage >= 1) input.push_back(2*x >= 2*p+3);
  if (stage >= 2) input.push_back(p <= 1);
  return input;
}

PIP_Problem
tiny_problem(Representation storage, bool reverse, Control cut, Control pivot,
             int stage = 0) {
  return make_problem(tiny_rows(stage), 3, Variables_Set(p), storage,
                      reverse, cut, pivot);
}

bool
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

/*! @verifies PPL-SPEC-001489 */
bool negative_floor_has_literal_ceiling_answers() {
  // floor(-1/2)=-1, not zero. A wrong truncating division admits x=p.
  // This tiny case also controls bounded builds, whose arithmetic is unchanged.
  const Constraint real_row(2*x >= 2*p+1);
  if (real_row.coefficient(x) != 2 || real_row.coefficient(p) != -2
      || real_row.inhomogeneous_term() != -1) return false;
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cut, auto pivot) {
      auto problem = tiny_problem(storage,reverse,cut,pivot);
      return check_tiny(problem);
    });
}

#ifdef PPL_GMP_INTEGERS
// Broader multirow graphs use GMP. The explicit tiny case above remains the
// bounded control, without promising broad bounded intermediate ranges.
enum Family { COPRIME_EQUALITY, PARITY_EQUALITY, COPRIME_OPPOSITES,
              PARITY_OPPOSITES, INTEGER_BAND, STRICT_BAND,
              ZERO_AND_UNIT, FALSE_ZERO };

Variables_Set parameters() {
  Variables_Set result(p);
  result.insert(q);
  return result;
}

std::vector<Constraint>
family_rows(Family family) {
  std::vector<Constraint> input{x <= 3, y <= 3, p <= 2, q <= 2};
  switch (family) {
  case COPRIME_EQUALITY:
    input.push_back(4*x+2*p+q == 1); break;
  case PARITY_EQUALITY:
    input.push_back(4*x+2*p == 1); break;
  case COPRIME_OPPOSITES:
    input.push_back(4*x+2*p+q >= 1);
    input.push_back(4*x+2*p+q <= 1); break;
  case PARITY_OPPOSITES:
    input.push_back(4*x+2*p >= 1);
    input.push_back(4*x+2*p <= 1); break;
  case INTEGER_BAND:
    input.push_back(6*x+4*y >= 2*p+4*q+1);
    input.push_back(6*x+4*y <= 2*p+4*q+3); break;
  case STRICT_BAND:
    input.push_back(6*x+4*y > 2*p+4*q+1);
    input.push_back(6*x+4*y <= 2*p+4*q+3); break;
  case ZERO_AND_UNIT:
    input.push_back(Linear_Expression(0) >= -1);
    input.push_back(y >= p-1);
    input.push_back(y <= q+1); break;
  case FALSE_ZERO:
    input.push_back(Linear_Expression(0) >= 1); break;
  }
  return input;
}

// Complete scalar predicates for x,y in[0,3] and the whole p,q context[0,2].
// No PPL constraint evaluation or baseline answer supplies the expected graph.
bool
admitted(Family family, int xv, int yv, int pv, int qv) {
  switch (family) {
  case COPRIME_EQUALITY: case COPRIME_OPPOSITES:
    return 4*xv+2*pv+qv == 1;
  case PARITY_EQUALITY: case PARITY_OPPOSITES:
    return 4*xv+2*pv == 1;
  case INTEGER_BAND:
    return 6*xv+4*yv >= 2*pv+4*qv+1
      && 6*xv+4*yv <= 2*pv+4*qv+3;
  case STRICT_BAND:
    return 6*xv+4*yv > 2*pv+4*qv+1
      && 6*xv+4*yv <= 2*pv+4*qv+3;
  case ZERO_AND_UNIT: return yv >= pv-1 && yv <= qv+1;
  case FALSE_ZERO: return false;
  }
  return false;
}

bool
check_graph(PIP_Problem& problem, Family family) {
  const auto before = original_rows(problem);
  const auto status = problem.solve();
  if (!problem.OK()) return false;
  bool any = false;
  for (int pv = 0; pv <= 2; ++pv) {
    for (int qv = 0; qv <= 2; ++qv) {
      std::vector<Coefficient> expected;
      bool feasible = false;
      for (int xv = 0; xv <= 3 && !feasible; ++xv)
        for (int yv = 0; yv <= 3; ++yv)
          if (admitted(family,xv,yv,pv,qv)) {
            expected = {xv,yv}; feasible = true; break;
          }
      any = any || feasible;
      for (auto tree : {problem.solution(), problem.optimizing_solution()}) {
        std::vector<Coefficient> answer;
        const bool got = PIP_Test_Oracle::evaluate(tree, {0,pv,0,qv},
                                                   parameters(), {x,y}, answer);
        if (got != feasible || (got && answer != expected)) {
          nout << "family=" << family << " p=" << pv << " q=" << qv << '\n';
          return false;
        }
      }
    }
  }
  return status == (any ? OPTIMIZED_PIP_PROBLEM : UNFEASIBLE_PIP_PROBLEM)
    && (problem.solution() != nullptr) == any && before == original_rows(problem);
}

/*! @verifies PPL-SPEC-001489 */
bool parameter_coefficients_and_integer_bands_keep_complete_graphs() {
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cut, auto pivot) {
      for (Family family : {COPRIME_EQUALITY,PARITY_EQUALITY,COPRIME_OPPOSITES,
                             PARITY_OPPOSITES,INTEGER_BAND,STRICT_BAND,
                             ZERO_AND_UNIT,FALSE_ZERO}) {
        auto problem = make_problem(family_rows(family),4,parameters(),storage,
                                    reverse,cut,pivot);
        if (!check_graph(problem,family)) return false;
      }
      return true;
    });
}

/*! @verifies PPL-SPEC-001489 */
bool multilimb_divisors_keep_exact_positive_and_negative_rounding() {
  Coefficient g = 1; g <<= 193; g += 17;
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cut, auto pivot) {
      for (int upper : {1,2}) {
        const std::vector<Constraint> input
          = {g*x >= g*p+1, g*x <= g*p+upper*g-1, p <= 2, x <= 4};
        auto problem = make_problem(input,3,Variables_Set(p),storage,
                                    reverse,cut,pivot);
        const auto before = original_rows(problem);
        const bool feasible = upper == 2;
        if (problem.solve() != (feasible ? OPTIMIZED_PIP_PROBLEM
                                         : UNFEASIBLE_PIP_PROBLEM)
            || !problem.OK()) return false;
        for (int pv = 0; pv <= 2; ++pv) {
          std::vector<Coefficient> answer;
          const bool got = PIP_Test_Oracle::evaluate(problem.solution(),{0,pv,0},
                                                     Variables_Set(p),{x,y},answer);
          if (got != feasible
              || (got && answer != std::vector<Coefficient>{pv+1,0})) return false;
        }
        if (before != original_rows(problem)) return false;
      }
      return true;
    });
}

bool
roundtrip(const PIP_Problem& source, PIP_Problem& restored) {
  std::stringstream data;
  source.ascii_dump(data);
  return restored.ascii_load(data) && restored.OK();
}

bool
check_big(PIP_Problem& problem) {
  const auto before = original_rows(problem);
  if (problem.solve() != OPTIMIZED_PIP_PROBLEM || !problem.OK()
      || problem.get_big_parameter_dimension() != q.id()) return false;
  // Big-M trees are asymptotic. These values exceed the small ordinary
  // parameter context; they are representative evaluations, not its definition.
  for (int big : {32,257}) for (int pv = 0; pv <= 3; ++pv) {
    std::vector<Coefficient> answer;
    if (!PIP_Test_Oracle::evaluate(problem.solution(),{0,pv,0,big},
                                    parameters(),{x,y},answer)
        || answer != std::vector<Coefficient>{big+pv+1,0}) return false;
  }
  return before == original_rows(problem);
}

/*! @verifies PPL-SPEC-001488
    @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001502 */
bool persistence_and_nonpristine_paths_keep_literal_answers() {
  return PIP_Test_Oracle::for_all_modes(
    [&](auto storage, bool reverse, auto cut, auto pivot) {
      auto problem = tiny_problem(storage,reverse,cut,pivot);
      for (int stage = 0; stage != 3; ++stage) {
        if (stage == 1) problem.add_constraint(2*x >= 2*p+3);
        if (stage == 2) problem.add_constraint(p <= 1);
        PIP_Problem pending;
        if (!roundtrip(problem,pending) || !check_tiny(pending,stage)
            || !check_tiny(problem,stage)) return false;
        PIP_Problem solved;
        if (!roundtrip(problem,solved) || !check_tiny(solved,stage)) return false;
        auto fresh = tiny_problem(storage,reverse,cut,pivot,stage);
        if (!check_tiny(fresh,stage)) return false;
      }
      const std::vector<Constraint> input
        = {2*x >= 2*q+2*p+1, x <= q+p+2, p <= 3};
      auto big = make_problem(input,4,parameters(),storage,reverse,cut,pivot);
      big.set_big_parameter_dimension(q.id());
      if (!check_big(big)) return false;
      PIP_Problem restored;
      return roundtrip(big,restored) && check_big(restored);
    });
}

struct Interrupted {};
long checkpoints = 0;
long remaining = -1;
void checkpoint() {
  ++checkpoints;
  if (remaining >= 0 && remaining-- == 0) throw Interrupted();
}
struct Hook {
  void (*saved)();
  Hook() : saved(Weightwatch_Traits::check_function) {
    Weightwatch_Traits::check_function = checkpoint;
  }
  ~Hook() { Weightwatch_Traits::check_function = saved; remaining = -1; }
};

/*! @verifies PPL-SPEC-001489 */
bool interruption_at_every_tiny_checkpoint_allows_retry() {
  for (Control cut : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                       PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                       PIP_Problem::CUTTING_STRATEGY_ALL}) {
    for (Control pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                          PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
      auto complete = tiny_problem(SPARSE,false,cut,pivot);
      checkpoints = 0;
      { Hook hook; (void) complete.solve(); }
      const long count = checkpoints;
      if (count <= 0 || !check_tiny(complete)) return false;
      for (long position = 0; position != count; ++position) {
        auto retry = tiny_problem(SPARSE,false,cut,pivot);
        const auto before = original_rows(retry);
        bool interrupted = false;
        remaining = position;
        try { Hook hook; (void) retry.solve(); }
        catch (const Interrupted&) { interrupted = true; }
        if (!interrupted || before != original_rows(retry) || !check_tiny(retry))
          return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001489 */
bool cpp_allocation_failures_preserve_input_and_fresh_retry() {
  // Injection covers C++ new only, not GMP C malloc. Public solve does not
  // promise a strong unchanged-tableau guarantee after arbitrary bad_alloc;
  // discard that private problem and retry from its preserved original input.
  for (Representation storage : {DENSE,SPARSE}) {
    const auto cut = PIP_Problem::CUTTING_STRATEGY_FIRST;
    const auto pivot = PIP_Problem::PIVOT_ROW_STRATEGY_FIRST;
    auto warm = tiny_problem(storage,false,cut,pivot);
    if (!check_tiny(warm)) return false;
    long sites = 0;
    {
      auto probe = tiny_problem(storage,false,cut,pivot);
      Test_Allocation::countdown = 4096;
      try { (void) probe.solve(); }
      catch (...) { Test_Allocation::countdown = -1; throw; }
      sites = 4096 - Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
    }
    if (sites <= 0 || sites >= 4096) return false;
    const long tested = std::min(sites,12L);
    nout << "C++ solve allocation frontiers: " << tested << '/' << sites << '\n';
    for (long position = 0; position != tested; ++position) {
      {
        auto attempt = tiny_problem(storage,false,cut,pivot);
        const auto before = original_rows(attempt);
        bool failed = false;
        Test_Allocation::countdown = position;
        try { (void) attempt.solve(); }
        catch (const std::bad_alloc&) { failed = true; }
        catch (...) { Test_Allocation::countdown = -1; throw; }
        Test_Allocation::countdown = -1;
        if (!failed || before != original_rows(attempt)) return false;
      }
      auto retry = tiny_problem(storage,false,cut,pivot);
      if (!check_tiny(retry)) return false;
    }
  }
  return true;
}
#endif // PPL_GMP_INTEGERS
} // namespace

BEGIN_MAIN
DO_TEST(negative_floor_has_literal_ceiling_answers);
#ifdef PPL_GMP_INTEGERS
DO_TEST(parameter_coefficients_and_integer_bands_keep_complete_graphs);
DO_TEST(multilimb_divisors_keep_exact_positive_and_negative_rounding);
DO_TEST(persistence_and_nonpristine_paths_keep_literal_answers);
DO_TEST(interruption_at_every_tiny_checkpoint_allows_retry);
DO_TEST(cpp_allocation_failures_preserve_input_and_fresh_retry);
#endif
END_MAIN
