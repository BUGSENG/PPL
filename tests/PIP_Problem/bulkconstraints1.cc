/* Bulk PIP construction, pending-state and exception regressions.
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
#include "throw_on_allocation.hh"
#include <iterator>
#include <limits>
#include <sstream>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001488
*/
std::string dump(const PIP_Problem& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
*/
std::size_t row_count(const PIP_Problem& value) {
  return static_cast<std::size_t>(std::distance(value.constraints_begin(),
                                               value.constraints_end()));
}

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
*/
bool constant_answer(const PIP_Problem& value, const Coefficient& expected) {
  if (value.solve() != OPTIMIZED_PIP_PROBLEM || !value.OK()) return false;
  std::vector<Coefficient> answer;
  return PIP_Test_Oracle::evaluate(value.solution(), {0}, Variables_Set(),
                                   {Variable(0)}, answer)
    && answer == std::vector<Coefficient>{expected};
}

/*!
  @verifies PPL-SPEC-001484
*/
struct Cursor {
  const std::vector<Constraint>* rows;
  std::size_t position = 0;
  unsigned reads = 0;
  unsigned advances = 0;
};

// Copies deliberately share a stream cursor. Counting with std::distance
// would consume the input before copying; operator-> is supplied so this
// valid input iterator also exercises the older range interface.
/*!
  @verifies PPL-SPEC-001484
*/
class Single_Pass {
public:
  using value_type = Constraint;
  using reference = const Constraint&;
  using pointer = const Constraint*;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::input_iterator_tag;
  using iterator_concept = std::input_iterator_tag;
  /* @verifies PPL-SPEC-001488 */
  struct Postfix {
    const Constraint* row;
    /*! \brief
      Access the constraint saved by the postfix-increment proxy.

      \return
      A reference to the pre-increment constraint in the original row
      storage.

      @verifies PPL-SPEC-001484
    */
    [[maybe_unused]] const Constraint& operator*() const { return *row; }
  };
  /*!
    @verifies PPL-SPEC-001484
  */
  [[maybe_unused]] Single_Pass() = default;
  /*!
    @verifies PPL-SPEC-001484
  */
  Single_Pass(Cursor* cursor, bool end) : cursor_(cursor), end_(end) {}
  /*!
    @verifies PPL-SPEC-001484
  */
  reference operator*() const {
    ++cursor_->reads;
    return cursor_->rows->at(cursor_->position);
  }
  /*! \brief
    Access the element at the current input position by pointer.

    Dereferencing performs the same checks and can raise the same injected
    failure as operator*().

    \return
    The address of the element obtained by dereferencing this iterator.

    @verifies PPL-SPEC-001484
  */
  [[maybe_unused]] pointer operator->() const { return &**this; }
  /*!
    @verifies PPL-SPEC-001484
  */
  Single_Pass& operator++() {
    ++cursor_->position;
    ++cursor_->advances;
    return *this;
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  [[maybe_unused]] Postfix operator++(int) {
    const Constraint* old = &cursor_->rows->at(cursor_->position);
    ++*this;
    return {old};
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  friend bool operator==(const Single_Pass& x, const Single_Pass& y) {
    if (x.cursor_ != y.cursor_) return false;
    if (!x.cursor_ || (x.end_ && y.end_)) return true;
    if (x.end_ || y.end_)
      return x.cursor_->position == x.cursor_->rows->size();
    return true;
  }
private:
  Cursor* cursor_ = nullptr;
  bool end_ = true;
};
static_assert(std::input_iterator<Single_Pass>);
static_assert(!std::forward_iterator<Single_Pass>);
static_assert(!std::sized_sentinel_for<Single_Pass, Single_Pass>);

// A finite virtual input range can have a known enormous distance without
// allocating its elements. Reject its unrepresentable vector extent before
// dereferencing or attempting a huge allocation.
/*!
  @verifies PPL-SPEC-001484
*/
class Huge_Sized_Range {
public:
  using value_type = Constraint;
  using reference = const Constraint&;
  using pointer = const Constraint*;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::input_iterator_tag;
  using iterator_concept = std::input_iterator_tag;
  /*!
    @verifies PPL-SPEC-001484
  */
  [[maybe_unused]] Huge_Sized_Range() = default;
  /*!
    @verifies PPL-SPEC-001484
  */
  Huge_Sized_Range(difference_type index, unsigned* reads)
    : index_(index), reads_(reads) {}
  /*!
    @verifies PPL-SPEC-001484
  */
  reference operator*() const {
    ++*reads_;
    throw std::logic_error("oversized input was dereferenced");
  }
  /*! \brief
    Expose an invalid dereference if an oversized range is consumed.

    \return
    No pointer is returned normally.

    \exception std::logic_error
    Dereferencing this deliberately oversized test range is attempted.

    @verifies PPL-SPEC-001484
  */
  [[maybe_unused]] pointer operator->() const { return &**this; }
  /*!
    @verifies PPL-SPEC-001484
  */
  Huge_Sized_Range& operator++() { ++index_; return *this; }
  /*!
    @verifies PPL-SPEC-001484
  */
  [[maybe_unused]] Huge_Sized_Range operator++(int) {
    const auto old = *this; ++*this; return old;
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  friend bool operator==(const Huge_Sized_Range& x,
                          const Huge_Sized_Range& y) {
    return x.index_ == y.index_ && x.reads_ == y.reads_;
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  friend difference_type operator-(const Huge_Sized_Range& x,
                                    const Huge_Sized_Range& y) {
    return x.index_ - y.index_;
  }
private:
  difference_type index_ = 0;
  unsigned* reads_ = nullptr;
};
static_assert(std::sized_sentinel_for<Huge_Sized_Range, Huge_Sized_Range>);

/*! @verifies PPL-SPEC-001484 */
bool single_pass_range_is_consumed_once() {
  const Variable x(0);
  std::vector<Constraint> rows{x >= 2, x <= 4, x > 0};
  Cursor cursor{&rows};
  PIP_Problem value(1, Single_Pass(&cursor, false),
                     Single_Pass(&cursor, true), Variables_Set());
  return cursor.position == rows.size() && cursor.reads == rows.size()
    && cursor.advances == rows.size() && row_count(value) == rows.size()
    && constant_answer(value, 2);
}

/*! @verifies PPL-SPEC-001484 */
bool late_invalid_single_pass_row_does_not_consume_tail() {
  const Variable x(0), y(1);
  std::vector<Constraint> rows{x >= 1, y >= 1, x <= 4};
  Cursor cursor{&rows};
  try {
    PIP_Problem value(1, Single_Pass(&cursor, false),
                       Single_Pass(&cursor, true), Variables_Set());
  } catch (const std::invalid_argument&) {
    return cursor.position == 1 && cursor.reads == 2 && cursor.advances == 1;
  }
  return false;
}

/*! @verifies PPL-SPEC-001484 */
bool sized_range_overflow_is_bounded_before_input_access() {
  unsigned reads = 0;
  const auto maximum = std::numeric_limits<std::ptrdiff_t>::max();
  try {
    PIP_Problem value(0, Huge_Sized_Range(0, &reads),
                       Huge_Sized_Range(maximum, &reads), Variables_Set());
  } catch (const std::length_error&) {
    return reads == 0;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
  @verifies PPL-SPEC-001489
*/
bool matches_literal_model(const PIP_Problem& value, bool refined) {
  const Variable x(0), y(1), p(2), q(3);
  const Variables_Set params(p, q);
  for (int pv = 0; pv <= 4; ++pv) {
    for (int qv = 0; qv <= 4; ++qv) {
      const bool initial_context = pv <= 3 && qv <= 3
        && (!refined || pv+qv <= 4);
      if (!initial_context) {
        // The public tree is relative to the initial parameter context;
        // test excluded points using the full problem, not omitted guards.
        PIP_Problem fixed(value);
        fixed.add_constraint(p == pv);
        fixed.add_constraint(q == qv);
        if (fixed.solve() != UNFEASIBLE_PIP_PROBLEM) return false;
        continue;
      }
      std::vector<Coefficient> expected;
      bool feasible = false;
      if (pv <= 3 && qv <= 3 && (!refined || pv + qv <= 4)) {
        for (int xv = 0; xv <= 6 && !feasible; ++xv) {
          for (int yv = 0; yv <= 7; ++yv) {
            if (xv >= pv && 2*xv >= qv && yv == xv+1
                && xv+yv <= pv+qv+5 && (!refined || xv > pv)) {
              feasible = true;
              expected = {xv, yv};
              break;
            }
          }
        }
      }
      std::vector<Coefficient> actual;
      const bool got = PIP_Test_Oracle::evaluate(value.solution(),
        {0, 0, pv, qv}, params, {x, y}, actual);
      if (got != feasible || (got && actual != expected)) return false;
    }
  }
  return value.OK();
}

/*! @verifies PPL-SPEC-001484
    @verifies PPL-SPEC-001488
    @verifies PPL-SPEC-001489 */
bool mixed_bulk_construction_and_refinement_match_literal_optima() {
  const Variable x(0), y(1), p(2), q(3);
  for (Representation rep : {DENSE, SPARSE}) {
    for (auto cut : {PIP_Problem::CUTTING_STRATEGY_FIRST,
                     PIP_Problem::CUTTING_STRATEGY_DEEPEST,
                     PIP_Problem::CUTTING_STRATEGY_ALL}) {
      for (auto pivot : {PIP_Problem::PIVOT_ROW_STRATEGY_FIRST,
                         PIP_Problem::PIVOT_ROW_STRATEGY_MAX_COLUMN}) {
        Constraint_System rows(rep);
        rows.insert(x > p-1);
        rows.insert(2*x >= q);
        rows.insert(y == x+1);
        rows.insert(x+y <= p+q+5);
        rows.insert(p <= 3);
        rows.insert(q <= 3);
        PIP_Problem value(4, rows.begin(), rows.end(), Variables_Set(p, q));
        value.set_control_parameter(cut);
        value.set_control_parameter(pivot);
        rows.clear();
        if (!matches_literal_model(value, false)) return false;
        Constraint_System added(rep);
        added.insert(x > p);
        added.insert(p+q <= 4);
        value.add_constraints(added);
        added.clear();
        if (!matches_literal_model(value, true)) return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001488 */
bool empty_and_bad_dimension_batches_preserve_cached_state() {
  const Variable x(0), y(1);
  PIP_Problem value(1);
  value.add_constraint(x >= 2);
  if (!constant_answer(value, 2)) return false;
  const std::string before = dump(value);
  Constraint_System empty;
  Test_Allocation::countdown = 0;
  try { value.add_constraints(empty); }
  catch (...) { Test_Allocation::countdown = -1; throw; }
  const auto left = Test_Allocation::observed_countdown();
  Test_Allocation::countdown = -1;
  if (left != 0 || dump(value) != before) return false;
  Constraint_System bad;
  bad.insert(x >= 3);
  bad.insert(y >= 1);
  try { value.add_constraints(bad); }
  catch (const std::invalid_argument&) {
    if (dump(value) != before) return false;
    Constraint_System bad_empty;
    bad_empty.set_space_dimension(2);
    try { value.add_constraints(bad_empty); }
    catch (const std::invalid_argument&) {
      return dump(value) == before && constant_answer(value, 2);
    }
  }
  return false;
}

/*! @verifies PPL-SPEC-001488 */
bool bulk_append_preserves_known_infeasibility() {
  const Variable x(0);
  PIP_Problem value(1);
  value.add_constraint(x == 0);
  value.add_constraint(x >= 1);
  if (value.solve() != UNFEASIBLE_PIP_PROBLEM) return false;
  Constraint_System rows;
  rows.insert(x <= 4);
  rows.insert(x >= 2);
  value.add_constraints(rows);
  Test_Allocation::countdown = 0;
  bool feasible = true;
  try { feasible = value.is_satisfiable(); }
  catch (...) { Test_Allocation::countdown = -1; throw; }
  const auto left = Test_Allocation::observed_countdown();
  Test_Allocation::countdown = -1;
  return !feasible && left == 0 && value.OK();
}

/*! @verifies PPL-SPEC-001488 */
bool allocation_failures_preserve_a_pending_prefix_and_retry() {
  const Variable x(0);
  bool saw_partial = false;
  for (Representation rep : {DENSE, SPARSE}) {
    Constraint_System source(rep);
    for (unsigned i = 0; i != 16; ++i) source.insert(x >= int(i%4)+1);
    std::vector<Constraint> input(source.begin(), source.end());
    PIP_Problem seed(1);
    seed.add_constraint(x <= 9);
    if (!constant_answer(seed, 0)) return false;
    long sites = 0;
    {
      PIP_Problem probe(seed);
      Test_Allocation::countdown = 4096;
      try { probe.add_constraints(source); }
      catch (...) { Test_Allocation::countdown = -1; throw; }
      sites = 4096 - Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      if (sites <= 0 || sites >= 4096) return false;
    }
    for (long position = 0; position < sites; ++position) {
      PIP_Problem target(seed);
      const std::string before = dump(target);
      bool failed = false;
      Test_Allocation::countdown = position;
      try { target.add_constraints(source); }
      catch (const std::bad_alloc&) { failed = true; }
      catch (...) { Test_Allocation::countdown = -1; throw; }
      const auto left = Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      if (!failed || left >= 0 || !target.OK()) return false;
      const auto appended = row_count(target)-1;
      if (appended > input.size()) return false;
      if (!appended && dump(target) != before) return false;
      if (appended) {
        saw_partial = true;
        if (dump(target).find("\nstatus: PARTIALLY_SATISFIABLE\n")
            == std::string::npos) return false;
      }
      Coefficient expected = 0;
      auto actual = target.constraints_begin();
      ++actual;
      for (std::size_t i = 0; i < appended; ++i, ++actual) {
        if (!(*actual == input[i])) return false;
        const Coefficient bound = -input[i].inhomogeneous_term();
        if (bound > expected) expected = bound;
      }
      if (!constant_answer(target, expected)) return false;
      Constraint_System remaining(rep);
      for (std::size_t i = appended; i < input.size(); ++i)
        remaining.insert(input[i]);
      target.add_constraints(remaining);
      if (row_count(target) != input.size()+1 || !constant_answer(target, 4))
        return false;
    }
  }
  return saw_partial;
}

} // namespace

BEGIN_MAIN
DO_TEST(single_pass_range_is_consumed_once);
DO_TEST(late_invalid_single_pass_row_does_not_consume_tail);
DO_TEST(sized_range_overflow_is_bounded_before_input_access);
DO_TEST(mixed_bulk_construction_and_refinement_match_literal_optima);
DO_TEST(empty_and_bad_dimension_batches_preserve_cached_state);
DO_TEST(bulk_append_preserves_known_infeasibility);
DO_TEST(allocation_failures_preserve_a_pending_prefix_and_retry);
END_MAIN
