/* Owned integer PIP compatibility storage: literal answers and failure retry.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
The PPL is free software; you can redistribute it and/or modify it under
terms of the GNU Affero General Public License as published by the Free
Software Foundation; version 3 only. The PPL is distributed WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
FOR A PARTICULAR PURPOSE. See COPYING or <https://www.gnu.org/licenses/>. */

#include "ppl_test.hh"
#include "PIP_Compatibility.hh"
#include "throw_on_allocation.hh"
#include <limits>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace {
using PIP_Implementation::Compatibility_Workspace;
using PIP_Implementation::compatibility_check;
/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001491
*/
typedef PIP_Tree_Node::Row Row;

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001491
*/
template <typename T>
std::string dump(const T& x) {
  std::ostringstream s;
  x.ascii_dump(s);
  return s.str();
}

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001491
*/
Row row(dimension_type columns, int constant, dimension_type index,
        int coefficient, dimension_type capacity, bool zeroes = false) {
  Row r(columns, capacity);
  if (zeroes) {
    for (dimension_type j = 0; j != columns; ++j) r[j] = 0;
  }
  r[0] = constant;
  r[index] = coefficient;
  return r;
}

/*!
  @verifies PPL-SPEC-001489
  @verifies PPL-SPEC-001491
*/
Matrix<Row> context(dimension_type columns, dimension_type extra,
                    bool zeroes = false) {
  Matrix<Row> result(0, columns);
  const dimension_type q = columns > 2 ? 2 : 1;
  result.add_row(row(columns, -3, 1, 2, columns, zeroes));
  result.add_row(row(columns, -3, q, 2, columns + 5, zeroes));
  result.add_row(row(columns, 4, q, -2, columns + 11, zeroes));
  for (dimension_type n = 0; n != extra; ++n)
    result.add_row(row(columns, 0, q, 0, columns + n, zeroes));
  return result;
}

/*! @verifies PPL-SPEC-001489 */
/*! @verifies PPL-SPEC-001491 */
bool alternating_integer_answers_preserve_sources_and_dimensions() {
  Compatibility_Workspace workspace;
  for (bool zeroes : {false, true}) {
    for (dimension_type columns : {3, 7, 2, 6, 3}) {
      Matrix<Row> ctx = context(columns, columns % 4, zeroes);
      const std::string original = dump(ctx);
      for (int upper : {4, 3, 4, 3, 4}) {
        Row extra = row(columns, upper, 1, -2, columns + 19, zeroes);
        const std::string saved = dump(extra);
        if (compatibility_check(ctx, extra, workspace) != (upper == 4)
            || !workspace.tableau.OK() || !workspace.pivot.OK()
            || dump(ctx) != original || dump(extra) != saved)
          return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001489 */
bool restore_reuses_live_coefficient_objects_instead_of_copy_assignment() {
  Compatibility_Workspace workspace;
  Matrix<Row> first(1, 4), second(1, 4);
  first[0][0] = 3; first[0][1] = 2;
  second[0][0] = 1;
  workspace.load_context(first, nullptr);
  auto slot = workspace.tableau[0].find(1);
  if (slot == workspace.tableau[0].end()) return false;
  const Coefficient* saved = &*slot;
  workspace.load_context(second, nullptr);
  slot = workspace.tableau[0].find(1);
  if (slot == workspace.tableau[0].end() || &*slot != saved
      || workspace.tableau[0].get(1) != 0 || !workspace.tableau.OK())
    return false;
#if PPL_USE_SPARSE_MATRIX
  // The absent source entry is deliberately retained as a stored zero.
  if (workspace.tableau[0].find(1) == workspace.tableau[0].end()) return false;
#endif
  workspace.load_context(first, nullptr);
  slot = workspace.tableau[0].find(1);
  if (slot == workspace.tableau[0].end() || &*slot != saved
      || workspace.tableau[0].get(1) != 2) return false;
  // Exercise retirement/reuse of whole row storage and a column shrink.
  Matrix<Row> wide = context(7, 6);
  workspace.load_context(wide, nullptr);
  Matrix<Row> small(0, 2);
  workspace.load_context(small, nullptr);
  if (workspace.recycled_rows.empty() || !workspace.tableau.OK()) return false;
  workspace.add_zero_row(workspace.tableau);
  for (auto& element : workspace.tableau[0])
    if (element != 0) return false;
  return workspace.tableau.num_rows() == 1 && workspace.tableau.num_columns() == 2
    && workspace.tableau[0].OK();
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
  explicit Hook(void (*f)()) : saved(Weightwatch_Traits::check_function) {
    Weightwatch_Traits::check_function = f;
  }
  /*! \brief
    Restore the weightwatch hook and disable the test failure countdown.

    @verifies PPL-SPEC-001489
  */
  ~Hook() { Weightwatch_Traits::check_function = saved; remaining = -1; }
};

/*! @verifies PPL-SPEC-001489 */
bool cancellation_at_each_simplex_checkpoint_allows_same_workspace_retry() {
  Matrix<Row> ctx = context(3, 1);
  Row extra = row(3, 3, 1, -2, 13);
  const std::string source = dump(ctx), candidate = dump(extra);
  Compatibility_Workspace workspace;
  checkpoints = 0;
  {
    Hook hook(checkpoint);
    if (compatibility_check(ctx, extra, workspace)) return false;
  }
  const long count = checkpoints;
  if (count < 2) return false;
  for (long position = 0; position != count; ++position) {
    bool interrupted = false;
    remaining = position;
    try {
      Hook hook(checkpoint);
      (void) compatibility_check(ctx, extra, workspace);
    } catch (const Interrupted&) { interrupted = true; }
    if (!interrupted || dump(ctx) != source || dump(extra) != candidate
        || compatibility_check(ctx, extra, workspace)) return false;
    Row feasible = row(3, 4, 1, -2, 7);
    if (!compatibility_check(ctx, feasible, workspace)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001489
*/
Compatibility_Workspace* nested_workspace = nullptr;
/*!
  @verifies PPL-SPEC-001489
*/
const Matrix<Row>* nested_context = nullptr;
/*!
  @verifies PPL-SPEC-001489
*/
const Row* nested_row = nullptr;
/*!
  @verifies PPL-SPEC-001489
*/
bool inside_hook = false;
/*!
  @verifies PPL-SPEC-001489
*/
bool nested_ok = true;
/*!
  @verifies PPL-SPEC-001489
*/
void nested_checkpoint() {
  if (inside_hook) return;
  inside_hook = true;
  try {
    nested_ok = nested_ok
      && compatibility_check(*nested_context, *nested_row, *nested_workspace);
  } catch (...) { inside_hook = false; throw; }
  inside_hook = false;
}

/*! @verifies PPL-SPEC-001489 */
bool nested_compatibility_calls_do_not_borrow_an_active_workspace() {
  Matrix<Row> inner = context(6, 3), outer = context(3, 0);
  Row inner_extra = row(6, 4, 1, -2, 17);
  Row outer_extra = row(3, 3, 1, -2, 11);
  const std::string saved_inner = dump(inner), saved_outer = dump(outer);
  Compatibility_Workspace inner_storage, outer_storage;
  nested_workspace = &inner_storage; nested_context = &inner;
  nested_row = &inner_extra; nested_ok = true;
  {
    Hook hook(nested_checkpoint);
    if (compatibility_check(outer, outer_extra, outer_storage)) return false;
  }
  nested_workspace = nullptr; nested_context = nullptr; nested_row = nullptr;
  return nested_ok && dump(inner) == saved_inner && dump(outer) == saved_outer
    && inner_storage.tableau.OK() && outer_storage.tableau.OK();
}

/*! @verifies PPL-SPEC-001489 */
bool allocation_failures_preserve_sources_and_allow_reuse() {
  const Matrix<Row> ctx = context(12, 1);
  const Row extra = row(12, 3, 1, -2, 13);
  const std::string source = dump(ctx), candidate = dump(extra);
  long allocations = 0;
  {
    Compatibility_Workspace workspace;
    const long limit = std::numeric_limits<long>::max();
    Test_Allocation::countdown = limit;
    try {
      const bool result = compatibility_check(ctx, extra, workspace);
      allocations = limit - Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      if (result) return false;
    } catch (...) { Test_Allocation::countdown = -1; throw; }
  }
  if (allocations < 2) return false;
  nout << "compatibility allocation frontier: " << allocations << '\n';
  for (long position = 0; position != allocations; ++position) {
    Compatibility_Workspace workspace;
    bool failed = false;
    Test_Allocation::countdown = position;
    try { (void) compatibility_check(ctx, extra, workspace); }
    catch (const std::bad_alloc&) { failed = true; }
    catch (...) { Test_Allocation::countdown = -1; throw; }
    Test_Allocation::countdown = -1;
    if (!failed || dump(ctx) != source || dump(extra) != candidate
        || compatibility_check(ctx, extra, workspace)
        || !workspace.tableau.OK()) return false;
  }
  return true;
}

#ifdef PPL_CHECKED_INTEGERS
/*! @verifies PPL-SPEC-001489 */
bool unbounded_context_replay_keeps_sources_and_allows_small_retry() {
  using Raw = std::remove_cv_t<std::remove_reference_t<
    decltype(raw_value(std::declval<const Coefficient&>()))>>;
  const Coefficient large(std::numeric_limits<Raw>::max());
  Matrix<Row> ctx(2, 3);
  ctx[0][0] = -large; ctx[0][1] = 2; ctx[0][2] = large;
  ctx[1][0] = -large; ctx[1][1] = large; ctx[1][2] = 2;
  Row extra(3); extra[0] = 1;
  Compatibility_Workspace workspace;
  const std::string source = dump(ctx), candidate = dump(extra);
  // (x,y)=(1,1) satisfies both large inequalities. This Boolean query
  // does not require its private working coefficients to fit storage.
  if (!compatibility_check(ctx, extra, workspace)
      || dump(ctx) != source || dump(extra) != candidate) return false;
  const Matrix<Row> small = context(3, 0);
  Row admitted = row(3, 4, 1, -2, 3);
  return compatibility_check(small, admitted, workspace)
    && workspace.tableau.OK();
}
#endif

/*! @verifies PPL-SPEC-001489 Checks complete primitive pivot rows before
    admission, exact rational feasibility and retry across changing layouts. */
bool normalized_pivot_rows_admit_only_their_final_coefficients() {
  unsigned bits = 64;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  bits = PPL_COEFFICIENT_BITS;
#endif
  Coefficient a(1);
  for (unsigned i = 0; i < bits - 2; ++i) a *= 2;
  Compatibility_Workspace workspace;
  for (bool stored_zeroes : {false, true}) {
    for (dimension_type columns : {3, 12, 7, 17, 3}) {
      Matrix<Row> ctx(2, columns);
      if (stored_zeroes)
        for (dimension_type i = 0; i < 2; ++i)
          for (dimension_type j = 0; j < columns; ++j) ctx[i][j] = 0;
      // 2*x+y >= 1, x+a*y >= a. The integral witness (x,y)=(a,0)
      // is feasible; the first pivot needs no stored coefficient 2*a.
      ctx[0][0] = -1; ctx[0][1] = 2; ctx[0][2] = 1;
      ctx[1][0] = -a; ctx[1][1] = 1; ctx[1][2] = a;
      Row feasible(columns); feasible[0] = 1;
      const std::string saved = dump(ctx), saved_row = dump(feasible);
      if (!compatibility_check(ctx, feasible, workspace)
          || dump(ctx) != saved || dump(feasible) != saved_row
          || !workspace.tableau.OK()) return false;
      // Nonnegativity and x+y<=0 force (0,0), contradicting 2*x+y>=1.
      Row impossible(columns); impossible[1] = -1; impossible[2] = -1;
      if (compatibility_check(ctx, impossible, workspace)
          || dump(ctx) != saved || !workspace.tableau.OK()) return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(normalized_pivot_rows_admit_only_their_final_coefficients);
DO_TEST(alternating_integer_answers_preserve_sources_and_dimensions);
DO_TEST(restore_reuses_live_coefficient_objects_instead_of_copy_assignment);
DO_TEST(cancellation_at_each_simplex_checkpoint_allows_same_workspace_retry);
DO_TEST(nested_compatibility_calls_do_not_borrow_an_active_workspace);
DO_TEST(allocation_failures_preserve_sources_and_allow_reuse);
#ifdef PPL_CHECKED_INTEGERS
DO_TEST(unbounded_context_replay_keeps_sources_and_allows_small_retry);
#endif
END_MAIN
