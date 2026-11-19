/* Exact integer context feasibility, replay, ownership and cancellation.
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
#include "PIP_Compatibility.hh"
#include <stdexcept>
#include <string>

namespace {
/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001491
*/
using Row = PIP_Tree_Node::Row;
using PIP_Implementation::Compatibility_Workspace;
using PIP_Implementation::compatibility_check;
using PIP_Implementation::exact_compatibility_check;

/* @verifies PPL-SPEC-001489
   @verifies PPL-SPEC-001491 */
struct Compatibility_Access : PIP_Tree_Node {
  using PIP_Tree_Node::compatibility_check;
};

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001491
*/
Coefficient wide_coefficient(bool odd) {
  unsigned bits = 128;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  bits = PPL_COEFFICIENT_BITS;
#endif
  Coefficient a(1);
  for (unsigned i = 0; i < bits-3; ++i) a *= 2;
  if (odd) --a;
  return a;
}

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001491
*/
Matrix<Row> equations(Coefficient_traits::const_reference a,
                       Coefficient_traits::const_reference rhs) {
  Matrix<Row> result(4, 3);
  result[0][0] = -rhs; result[0][1] = a; result[0][2] = 3;
  result[1][0] = rhs; result[1][1] = -a; result[1][2] = -3;
  result[2][0] = -rhs; result[2][1] = 3; result[2][2] = a;
  result[3][0] = rhs; result[3][1] = -3; result[3][2] = -a;
  return result;
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001491 */
bool symmetric_equations_have_the_literal_integral_unit_solution() {
  const Coefficient a(wide_coefficient(false));
  const Matrix<Row> input(equations(a, a+3)), saved(input);
  Row tautology(3);
  Compatibility_Workspace workspace;
  // The nonsingular symmetric matrix [[a,3],[3,a]] maps (1,1) to
  // (a+3,a+3). This proves the unique feasible point directly.
  if (!exact_compatibility_check(input)
      || !compatibility_check(input, tautology, workspace)
      || input != saved || !workspace.tableau.OK()) return false;
  Matrix<Row> owned(input);
  if (!Compatibility_Access::compatibility_check(owned)) return false;
  Row impossible(3); impossible[1] = -1;
  return !exact_compatibility_check(input, &impossible)
    && !compatibility_check(input, impossible, workspace) && input == saved;
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001491 */
bool symmetric_half_integer_equations_are_not_integer_feasible() {
  const Coefficient a(wide_coefficient(true));
  const Matrix<Row> input(equations(a, (a+3)/2)), saved(input);
  Row tautology(3);
  Compatibility_Workspace workspace;
  // The same nonsingular matrix has the unique rational point (1/2,1/2).
  // Accepting mere rational feasibility would return the wrong answer.
  return !exact_compatibility_check(input)
    && !compatibility_check(input, tautology, workspace)
    && input == saved && workspace.tableau.OK();
}

/*! @verifies PPL-SPEC-001489
    @verifies PPL-SPEC-001491 */
bool exact_contexts_match_exhaustive_bounded_integer_models() {
  Compatibility_Workspace workspace;
  for (int a = 1; a <= 6; ++a) {
    for (const int lower : {-1, 1, 4, 7}) {
      for (const int upper : {-2, 0, 5}) {
        Matrix<Row> input(3, 3);
        input[0][0] = 3; input[0][1] = -1;
        input[1][0] = 3; input[1][2] = -1;
        input[2][0] = -lower; input[2][1] = a; input[2][2] = a+1;
        Row extra(3);
        extra[0] = upper; extra[1] = -(a+2); extra[2] = 1;
        bool expected = false;
        // Explicit upper bounds make this enumeration complete.
        for (int x = 0; x <= 3; ++x)
          for (int y = 0; y <= 3; ++y)
            expected = expected || (a*x+(a+1)*y >= lower
                                     && (a+2)*x-y <= upper);
        const Matrix<Row> saved(input);
        const Row saved_extra(extra);
        if (exact_compatibility_check(input, &extra) != expected
            || compatibility_check(input, extra, workspace) != expected
            || input != saved || extra != saved_extra) return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
long callbacks = 0;
/*!
  @verifies PPL-SPEC-001489
*/
void client_overflow() {
  ++callbacks;
  // A broad overflow catch would consume this one-shot client exception
  // and accidentally continue with the exact replay.
  Weightwatch_Traits::check_function = nullptr;
  throw std::overflow_error("client requested stop");
}
/*!
  @verifies PPL-SPEC-001489
*/
struct Hook {
  void (*saved)();
  /*!
    @verifies PPL-SPEC-001489
  */
  explicit Hook(void (*fn)()) : saved(Weightwatch_Traits::check_function) {
    Weightwatch_Traits::check_function = fn;
  }
  /*! \brief
    Restore the weightwatch hook saved before installing this test callback.

    @verifies PPL-SPEC-001489
  */
  ~Hook() { Weightwatch_Traits::check_function = saved; }
};

/*! @verifies PPL-SPEC-001489 */
bool client_overflow_exceptions_propagate_without_a_second_attempt() {
  const Coefficient a(wide_coefficient(false));
  const Matrix<Row> input(equations(a, a+3)), saved(input);
  Row extra(3);
  Compatibility_Workspace workspace;
  for (const bool direct : {false, true}) {
    bool caught = false; callbacks = 0;
    try {
      Hook hook(client_overflow);
      if (direct) (void) exact_compatibility_check(input);
      else (void) compatibility_check(input, extra, workspace);
    }
    catch (const std::overflow_error& e) {
      caught = std::string(e.what()) == "client requested stop";
    }
    if (!caught || callbacks != 1 || input != saved) return false;
  }
  return compatibility_check(input, extra, workspace);
}


/*!
  @verifies PPL-SPEC-001489
*/
struct Checkpoint_Stop {};
/*!
  @verifies PPL-SPEC-001489
*/
long stop_at = 0;

/*!
  @verifies PPL-SPEC-001489
*/
void
stop_at_checkpoint() {
  ++callbacks;
  if (callbacks == stop_at) throw Checkpoint_Stop();
}

/*! @verifies PPL-SPEC-001489 */
bool
every_context_checkpoint_preserves_sources_and_allows_retry() {
  Compatibility_Workspace workspace;
  for (bool half_integral : {false, true}) {
    const Coefficient a(wide_coefficient(half_integral));
    const Matrix<Row> input(equations(a, (a+3)/(half_integral ? 2 : 1)));
    const Matrix<Row> saved(input);
    const Row extra(3), saved_extra(extra);
    for (bool exact : {false, true}) {
      const auto check = [&]() {
        return exact ? exact_compatibility_check(input, &extra)
                     : compatibility_check(input, extra, workspace);
      };
      long checkpoints;
      {
        callbacks = 0;
        stop_at = 0;
        Hook hook(stop_at_checkpoint);
        if (check() != !half_integral) return false;
        checkpoints = callbacks;
      }
      if (checkpoints == 0) return false;
      for (long checkpoint = 1; checkpoint <= checkpoints; ++checkpoint) {
        callbacks = 0;
        stop_at = checkpoint;
        bool stopped = false;
        try {
          Hook hook(stop_at_checkpoint);
          (void) check();
        }
        catch (const Checkpoint_Stop&) { stopped = true; }
        if (!stopped || input != saved || extra != saved_extra
            || check() != !half_integral) return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(symmetric_equations_have_the_literal_integral_unit_solution);
DO_TEST(symmetric_half_integer_equations_are_not_integer_feasible);
DO_TEST(exact_contexts_match_exhaustive_bounded_integer_models);
DO_TEST(client_overflow_exceptions_propagate_without_a_second_attempt);
DO_TEST(every_context_checkpoint_preserves_sources_and_allows_retry);
END_MAIN
