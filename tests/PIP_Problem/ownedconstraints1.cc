/* Owned PIP input values and conservative iterator fallback regressions.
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
#include <type_traits>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001484
*/
struct Counts {
  std::size_t reads = 0;
  std::size_t advances = 0;
  std::size_t conversions = 0;
};

// The conversion must see the original prvalue category. Binding a proxy to
// a named auto&& and then converting that lvalue would break this iterator.
/*!
  @verifies PPL-SPEC-001484
*/
struct Row_Proxy {
  const Constraint* row;
  Counts* counts;
  /*!
    @verifies PPL-SPEC-001484
  */
  operator Constraint() && {
    ++counts->conversions;
    return Constraint(*row);
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  operator Constraint() & = delete;
  /*!
    @verifies PPL-SPEC-001484
  */
  operator Constraint() const & = delete;
};

// Result is deliberately the actual dereference type, including top-level
// const and references. The value specializations return genuine prvalues.
// Only the distance is sized; dereferencing remains observable exactly once.
/*!
  @verifies PPL-SPEC-001484
*/
template <typename Result>
class Sized_Rows {
public:
  using value_type = Constraint;
  using reference = Result;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::input_iterator_tag;
  using iterator_concept = std::input_iterator_tag;
  /*!
    @verifies PPL-SPEC-001484
  */
  Sized_Rows() = default;
  /*!
    @verifies PPL-SPEC-001484
  */
  Sized_Rows(std::vector<Constraint>* rows, difference_type index,
             Counts* counts)
    : rows_(rows), index_(index), counts_(counts) {}
  /*!
    @verifies PPL-SPEC-001484
  */
  reference operator*() const {
    ++counts_->reads;
    if constexpr (std::is_same_v<Result, Row_Proxy>) {
      return {&rows_->at(index_), counts_};
    }
    else if constexpr (std::is_reference_v<Result>) {
      return rows_->at(index_);
    }
    else {
      return Constraint(rows_->at(index_));
    }
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  Sized_Rows& operator++() {
    ++index_;
    ++counts_->advances;
    return *this;
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  Sized_Rows operator++(int) { auto old = *this; ++*this; return old; }
  /*!
    @verifies PPL-SPEC-001484
  */
  friend bool operator==(const Sized_Rows& x, const Sized_Rows& y) {
    return x.rows_ == y.rows_ && x.index_ == y.index_;
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  friend difference_type operator-(const Sized_Rows& x, const Sized_Rows& y) {
    return x.index_ - y.index_;
  }
private:
  std::vector<Constraint>* rows_ = nullptr;
  difference_type index_ = 0;
  Counts* counts_ = nullptr;
};
static_assert(std::is_same_v<decltype(*Sized_Rows<Constraint>()), Constraint>);
static_assert(std::is_same_v<decltype(*Sized_Rows<const Constraint>()),
                             const Constraint>);
static_assert(std::sized_sentinel_for<Sized_Rows<Constraint>,
                                     Sized_Rows<Constraint>>);

/*!
  @verifies PPL-SPEC-001484
*/
struct Iterator_Failure {};

/*!
  @verifies PPL-SPEC-001484
*/
struct Cursor {
  std::vector<Constraint>* rows;
  std::size_t position = 0;
  Counts counts{};
  std::size_t fail_read = std::numeric_limits<std::size_t>::max();
  std::size_t fail_advance = std::numeric_limits<std::size_t>::max();
};

// Copies share a cursor: counting this range would consume it. Both throwing
// operations fail before advancing, allowing an exact consumed-prefix check.
/*!
  @verifies PPL-SPEC-001484
*/
class Value_Stream {
public:
  using value_type = Constraint;
  using reference = Constraint;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::input_iterator_tag;
  using iterator_concept = std::input_iterator_tag;
  /*!
    @verifies PPL-SPEC-001484
  */
  [[maybe_unused]] Value_Stream() = default;
  /*!
    @verifies PPL-SPEC-001484
  */
  Value_Stream(Cursor* cursor, bool end) : cursor_(cursor), end_(end) {}
  /*!
    @verifies PPL-SPEC-001484
  */
  Constraint operator*() const {
    ++cursor_->counts.reads;
    if (cursor_->position == cursor_->fail_read) throw Iterator_Failure();
    return Constraint(cursor_->rows->at(cursor_->position));
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  Value_Stream& operator++() {
    ++cursor_->counts.advances;
    if (cursor_->position == cursor_->fail_advance) throw Iterator_Failure();
    ++cursor_->position;
    return *this;
  }
  /*!
    @verifies PPL-SPEC-001484
  */
  [[maybe_unused]] void operator++(int) { ++*this; }
  /*!
    @verifies PPL-SPEC-001484
  */
  friend bool operator==(const Value_Stream& x, const Value_Stream& y) {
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
static_assert(std::input_iterator<Value_Stream>);
static_assert(!std::forward_iterator<Value_Stream>);
static_assert(!std::sized_sentinel_for<Value_Stream, Value_Stream>);

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
*/
std::vector<Constraint> model(Representation rep) {
  const Variable x(0), y(1);
  // Nontrivial normalization, strict topology and equality state must survive
  // the transfer, as must the per-row dimension (not just the problem's).
  return {Constraint(6*x >= 12, rep), Constraint(3*y == 3*x+3, rep),
          Constraint(2*x > 2, rep), Constraint(x+y <= 10, rep),
          Constraint(Linear_Expression(0) >= 0, rep)};
}

/*!
  @verifies PPL-SPEC-001484
*/
std::string dump(const Constraint& row) {
  std::ostringstream out;
  row.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001484
*/
std::string source_dump(const std::vector<Constraint>& rows) {
  std::ostringstream out;
  for (const auto& row : rows) out << row.representation() << dump(row);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001484
*/
bool same_rows(const PIP_Problem& value,
               const std::vector<Constraint>& expected) {
  auto actual = value.constraints_begin();
  for (const auto& row : expected) {
    if (actual == value.constraints_end() || !(*actual == row)
        || actual->representation() != row.representation()
        || actual->space_dimension() != row.space_dimension()
        || dump(*actual) != dump(row) || !actual->OK()) return false;
    ++actual;
  }
  return actual == value.constraints_end() && value.OK();
}

/*!
  @verifies PPL-SPEC-001484
  @verifies PPL-SPEC-001488
*/
bool literal_answer(const PIP_Problem& value, int x = 2) {
  if (value.solve() != OPTIMIZED_PIP_PROBLEM || !value.OK()) return false;
  std::vector<Coefficient> answer;
  return PIP_Test_Oracle::evaluate(value.solution(), {0, 0}, Variables_Set(),
                                   {Variable(0), Variable(1)}, answer)
    && answer == std::vector<Coefficient>{x, x+1};
}

/*!
  @verifies PPL-SPEC-001484
*/
template <typename Result>
bool sized_result_case(Representation rep) {
  auto rows = model(rep);
  const auto before = source_dump(rows);
  Counts counts;
  using I = Sized_Rows<Result>;
  PIP_Problem value(2, I(&rows, 0, &counts),
                     I(&rows, rows.size(), &counts), Variables_Set());
  return counts.reads == rows.size() && counts.advances == rows.size()
    && counts.conversions == (std::is_same_v<Result, Row_Proxy> ? rows.size() : 0)
    && same_rows(value, rows) && source_dump(rows) == before
    && literal_answer(value);
}

/*! @verifies PPL-SPEC-001484 */
bool actual_values_and_fallbacks_preserve_rows_and_sources() {
  for (Representation rep : {SPARSE, DENSE}) {
    if (!sized_result_case<Constraint>(rep)
        || !sized_result_case<const Constraint>(rep)
        || !sized_result_case<Constraint&>(rep)
        || !sized_result_case<const Constraint&>(rep)
        || !sized_result_case<Row_Proxy>(rep)) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001484 */
bool caller_owned_rvalues_are_copied() {
  for (Representation rep : {SPARSE, DENSE}) {
    auto rows = model(rep);
    const auto before = source_dump(rows);
    PIP_Problem value(2, std::make_move_iterator(rows.begin()),
                       std::make_move_iterator(rows.end()), Variables_Set());
    if (source_dump(rows) != before || !same_rows(value, rows)
        || !literal_answer(value)) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001484 */
bool single_pass_values_are_read_once_and_owned() {
  for (Representation rep : {SPARSE, DENSE}) {
    auto rows = model(rep);
    const auto expected = rows;
    Cursor cursor{&rows};
    PIP_Problem value(2, Value_Stream(&cursor, false),
                       Value_Stream(&cursor, true), Variables_Set());
    if (cursor.position != rows.size() || cursor.counts.reads != rows.size()
        || cursor.counts.advances != rows.size() || !same_rows(value, rows))
      return false;
    rows.clear();
    if (!same_rows(value, expected) || !literal_answer(value)) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001484
    @verifies PPL-SPEC-001488 */
bool owned_values_remain_valid_after_incremental_append() {
  const Variable x(0), y(1);
  for (Representation rep : {SPARSE, DENSE}) {
    auto rows = model(rep);
    Counts counts;
    using I = Sized_Rows<Constraint>;
    PIP_Problem value(2, I(&rows, 0, &counts),
                       I(&rows, rows.size(), &counts), Variables_Set());
    rows.clear();
    if (!literal_answer(value)) return false;
    Constraint_System added(rep);
    added.insert(x >= 3);
    added.insert(y <= 8);
    value.add_constraints(added);
    added.clear();
    if (!literal_answer(value, 3)
        || std::distance(value.constraints_begin(), value.constraints_end()) != 7)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001484 */
bool value_dimension_errors_stop_before_the_tail() {
  const Variable x(0), y(1);
  for (Representation rep : {SPARSE, DENSE}) {
    std::vector<Constraint> rows{Constraint(x >= 1, rep),
                                 Constraint(y >= 1, rep),
                                 Constraint(x <= 4, rep)};
    const auto before = source_dump(rows);
    Cursor cursor{&rows};
    bool failed = false;
    try {
      PIP_Problem value(1, Value_Stream(&cursor, false),
                         Value_Stream(&cursor, true), Variables_Set());
    } catch (const std::invalid_argument&) { failed = true; }
    if (!failed || cursor.position != 1 || cursor.counts.reads != 2
        || cursor.counts.advances != 1 || source_dump(rows) != before)
      return false;
    Cursor retry{&rows};
    PIP_Problem value(2, Value_Stream(&retry, false),
                       Value_Stream(&retry, true), Variables_Set());
    if (!same_rows(value, rows) || !value.is_satisfiable()) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001484 */
bool invalid_extents_precede_value_dereference() {
  auto rows = model(SPARSE);
  Counts counts;
  using I = Sized_Rows<Constraint>;
  const auto end = static_cast<std::ptrdiff_t>(rows.size());
  bool bad_parameters = false, bad_dimension = false;
  bool negative_count = false, huge_count = false;
  try {
    PIP_Problem value(1, I(&rows, 0, &counts), I(&rows, end, &counts),
                       Variables_Set(Variable(1)));
  } catch (const std::invalid_argument&) { bad_parameters = true; }
  try {
    PIP_Problem value(PIP_Problem::max_space_dimension()+1,
                       I(&rows, 0, &counts), I(&rows, end, &counts),
                       Variables_Set());
  } catch (const std::length_error&) { bad_dimension = true; }
  try {
    PIP_Problem value(2, I(&rows, end, &counts), I(&rows, 0, &counts),
                       Variables_Set());
  } catch (const std::length_error&) { negative_count = true; }
  try {
    PIP_Problem value(2, I(&rows, 0, &counts),
                       I(&rows, std::numeric_limits<std::ptrdiff_t>::max(),
                         &counts), Variables_Set());
  } catch (const std::length_error&) { huge_count = true; }
  return bad_parameters && bad_dimension && negative_count && huge_count
    && counts.reads == 0 && counts.advances == 0;
}

/*! @verifies PPL-SPEC-001484 */
bool throwing_value_iterators_leave_sources_retryable() {
  for (Representation rep : {SPARSE, DENSE}) {
    for (bool fail_read : {false, true}) {
      auto rows = model(rep);
      const auto before = source_dump(rows);
      Cursor cursor{&rows};
      if (fail_read) cursor.fail_read = 1;
      else cursor.fail_advance = 1;
      bool failed = false;
      try {
        PIP_Problem value(2, Value_Stream(&cursor, false),
                           Value_Stream(&cursor, true), Variables_Set());
      } catch (const Iterator_Failure&) { failed = true; }
      if (!failed || cursor.position != 1 || cursor.counts.reads != 2
          || cursor.counts.advances != (fail_read ? 1U : 2U)
          || source_dump(rows) != before) return false;
      Cursor retry{&rows};
      PIP_Problem value(2, Value_Stream(&retry, false),
                         Value_Stream(&retry, true), Variables_Set());
      if (!same_rows(value, rows) || !literal_answer(value)) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001484 */
bool allocation_failures_destroy_partial_input_and_allow_retry() {
  Test_Allocation::Balance_Observations balances;
  for (Representation rep : {SPARSE, DENSE}) {
    for (bool sized : {false, true}) {
      auto rows = model(rep);
      const auto before = source_dump(rows);
      auto construct = [&](Cursor& cursor) {
        if (sized) {
          using I = Sized_Rows<Constraint>;
          PIP_Problem value(2, I(&rows, 0, &cursor.counts),
                             I(&rows, rows.size(), &cursor.counts),
                             Variables_Set());
        } else {
          PIP_Problem value(2, Value_Stream(&cursor, false),
                             Value_Stream(&cursor, true), Variables_Set());
        }
      };
      long sites = 0;
      {
        Cursor probe{&rows};
        Test_Allocation::countdown = 4096;
        try { construct(probe); }
        catch (...) { Test_Allocation::countdown = -1; throw; }
        sites = 4096 - Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
      }
      if (sites <= 0 || sites >= 4096) return false;
      for (long position = 0; position < sites; ++position) {
        Cursor cursor{&rows};
        const auto balance = Test_Allocation::observed_outstanding();
        bool failed = false;
        Test_Allocation::countdown = position;
        try { construct(cursor); }
        catch (const std::bad_alloc&) { failed = true; }
        catch (...) { Test_Allocation::countdown = -1; throw; }
        const auto left = Test_Allocation::observed_countdown();
        Test_Allocation::countdown = -1;
        balances.record(balance, Test_Allocation::observed_outstanding());
        if (!failed || left >= 0 || cursor.counts.reads > rows.size()
            || source_dump(rows) != before) return false;
        Cursor retry{&rows};
        PIP_Problem value(2, Value_Stream(&retry, false),
                           Value_Stream(&retry, true), Variables_Set());
        if (!same_rows(value, rows) || !literal_answer(value)) return false;
      }
    }
  }
  // Shared-library interposition can observe only one end of an allocation.
  // Retain observations without treating this counter as a leak certificate.
  nout << "allocation balance observations: " << balances.nonzero_count
       << ", minimum " << balances.minimum << ", maximum " << balances.maximum
       << std::endl;
  return true;
}

} // namespace

BEGIN_MAIN
DO_TEST(actual_values_and_fallbacks_preserve_rows_and_sources);
DO_TEST(caller_owned_rvalues_are_copied);
DO_TEST(single_pass_values_are_read_once_and_owned);
DO_TEST(owned_values_remain_valid_after_incremental_append);
DO_TEST(value_dimension_errors_stop_before_the_tail);
DO_TEST(invalid_extents_precede_value_dereference);
DO_TEST(throwing_value_iterators_leave_sources_retryable);
DO_TEST(allocation_failures_destroy_partial_input_and_allow_retry);
END_MAIN
