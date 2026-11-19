/* Row-owner move construction, exchange assignment and reusable borrows.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include "throw_on_allocation.hh"
#include <optional>
#include <map>
#include <set>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

// Compatible forwarding callbacks observe GMP calls without changing its
// allocation protocol. Existing and new storage use the original allocator.
/*!
  @verifies PPL-SPEC-000285
*/
struct GMP_Allocations {
  static inline void* (*allocate)(size_t);
  static inline void* (*reallocate)(void*, size_t, size_t);
  static inline void (*deallocate)(void*, size_t);
  static inline volatile unsigned long calls = 0;

  /*!
    \brief Count GMP ownership operations during row and tree value-copy
      histories.
    \param n Independent integer input or reference-case size.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000284
    @verifies PPL-SPEC-000285
    @verifies PPL-SPEC-000603
    @verifies PPL-SPEC-000609
  */
  static void* alloc(size_t n) {
    calls = calls + 1;
    return allocate(n);
  }
  /*!
    \brief Count GMP ownership operations during row and tree value-copy
      histories.
    \param p Borrowed address of the observed allocation or placement
      storage.
    \param old_size Entry logical size retained for comparison.
    \param new_size Requested logical size after the operation.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000284
    @verifies PPL-SPEC-000285
    @verifies PPL-SPEC-000603
    @verifies PPL-SPEC-000609
  */
  static void* realloc(void* p, size_t old_size, size_t new_size) {
    calls = calls + 1;
    return reallocate(p, old_size, new_size);
  }
  /*!
    \brief Count GMP ownership operations during row and tree value-copy
      histories.
    \param p Borrowed address of the observed allocation or placement
      storage.
    \param n Independent integer input or reference-case size.
    @verifies PPL-SPEC-000284
    @verifies PPL-SPEC-000285
    @verifies PPL-SPEC-000603
    @verifies PPL-SPEC-000609
  */
  static void free(void* p, size_t n) { deallocate(p, n); }
  /*!
    \brief Count GMP ownership operations during row and tree value-copy
      histories.
    @verifies PPL-SPEC-000284
    @verifies PPL-SPEC-000285
    @verifies PPL-SPEC-000603
    @verifies PPL-SPEC-000609
  */
  GMP_Allocations() {
    mp_get_memory_functions(&allocate, &reallocate, &deallocate);
    mp_set_memory_functions(&alloc, &realloc, &free);
  }
  /*!
    \brief Count GMP ownership operations during row and tree value-copy
      histories.
    @verifies PPL-SPEC-000284
    @verifies PPL-SPEC-000285
    @verifies PPL-SPEC-000603
    @verifies PPL-SPEC-000609
  */
  ~GMP_Allocations() {
    mp_set_memory_functions(allocate, reallocate, deallocate);
  }
};

/*!
  @verifies PPL-SPEC-000285
*/
struct No_Allocation {
  const unsigned long gmp_before = GMP_Allocations::calls;
  /*!
    @verifies PPL-SPEC-000285
  */
  No_Allocation() { Test_Allocation::countdown = 0; }
  /*! \brief
    Disable allocation-failure injection when the no-allocation scope ends.

    @verifies PPL-SPEC-000285
  */
  ~No_Allocation() { Test_Allocation::countdown = -1; }
  /*!
    @verifies PPL-SPEC-000285
    @verifies PPL-SPEC-000603
    @verifies PPL-SPEC-000609
  */
  bool unchanged() const {
    return Test_Allocation::observed_countdown() == 0
      && GMP_Allocations::calls == gmp_before;
  }
};

static_assert(std::is_nothrow_move_constructible_v<Dense_Row>
              == std::is_trivially_destructible_v<Coefficient>);
static_assert(!std::is_nothrow_move_assignable_v<Dense_Row>);
static_assert(!std::is_nothrow_move_constructible_v<Sparse_Row>);
static_assert(!std::is_nothrow_move_assignable_v<Sparse_Row>);
static_assert(std::is_nothrow_move_constructible_v<CO_Tree>);
static_assert(std::is_nothrow_move_assignable_v<CO_Tree>);
static_assert(!std::is_nothrow_move_constructible_v<Bit_Row>);
static_assert(!std::is_nothrow_move_assignable_v<Bit_Row>);
static_assert(std::is_copy_constructible_v<Sparse_Row>);
static_assert(std::is_copy_assignable_v<Sparse_Row>);

/*!
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000285
  @verifies PPL-SPEC-000290
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000592
  @verifies PPL-SPEC-000609
*/
using Values = std::vector<int>;

/*!
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000285
  @verifies PPL-SPEC-000290
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000592
  @verifies PPL-SPEC-000609
*/
template <class Row>
Row make_row(const Values& values) {
  Row row(values.size(), values.size() + 7);
  for (dimension_type i = 0; i < values.size(); ++i) {
    // Insert zeroes as well, to preserve explicit sparse occupancy.
    row.insert(i, Coefficient(values[i]));
  }
  return row;
}

/*!
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000285
  @verifies PPL-SPEC-000290
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000592
  @verifies PPL-SPEC-000609
*/
template <class Row>
bool matches(const Row& row, const Values& values) {
  if (!row.OK() || row.size() != values.size()) return false;
  for (dimension_type i = 0; i < values.size(); ++i)
    if (row.get(i) != values[i]) return false;
  return true;
}

/*!
  @verifies PPL-SPEC-000285
*/
template <class Row>
bool row_moves() {
  for (const Values& expected : {Values{}, Values{0}, Values{5,0,-7,0,11,0}}) {
    Row source = make_row<Row>(expected);
    const auto memory = source.external_memory_in_bytes();
    const Coefficient* first = expected.empty() ? nullptr : &*source.begin();
    std::optional<Row> target;
    {
      No_Allocation probe;
      target.emplace(std::move(source));
      if (!probe.unchanged()) return false;
    }
    if (!matches(*target, expected) || !matches(source, {})
        || source.external_memory_in_bytes() != 0
        || target->external_memory_in_bytes() != memory
        || (!expected.empty() && &*target->begin() != first)) return false;
    source.resize(3);
    source.insert(1, Coefficient(17));
    if (!matches(source, {0,17,0}) || !matches(*target, expected)) return false;
    source = std::move(*target);
    if (!matches(source, expected) || !matches(*target, expected)
        || (!expected.empty() && &*source.begin() == &*target->begin()))
      return false;
    Row& alias = source;
    source = std::move(alias);
    if (!matches(source, expected) || !matches(*target, expected)) return false;
    Row copy(std::move(std::as_const(source)));
    if (!matches(source, expected) || !matches(copy, expected)) return false;
    if (!expected.empty()) {
      copy.insert(0, Coefficient(23));
      if (!matches(source, expected)) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000285 */
bool dense_empty_owner_transfers() {
  if constexpr (std::is_trivially_destructible_v<Coefficient>) {
    Dense_Row source, target;
    {
      No_Allocation probe;
      Dense_Row moved(std::move(source));
      target = std::move(moved);
      source = std::move(target);
      if (!probe.unchanged() || moved.size() != 0
          || moved.external_memory_in_bytes() != 0) return false;
    }
    return source.OK() && target.OK() && source.size() == 0
      && target.size() == 0 && source.external_memory_in_bytes() == 0
      && target.external_memory_in_bytes() == 0;
  }
  else {
    Dense_Row source(0, 32);
    Dense_Row target(std::move(source));
    return source.size() == 0 && target.size() == 0
      && source.external_memory_in_bytes() == target.external_memory_in_bytes()
      && source.OK() && target.OK();
  }
}

/*! @verifies PPL-SPEC-000285 */
bool dense_construction_transfers_and_assignments_copy() {
  if constexpr (std::is_trivially_destructible_v<Coefficient>) {
    return row_moves<Dense_Row>();
  }
  else {
    const Values expected{5, 0, -7, 0, 11, 0};
    Dense_Row source = make_row<Dense_Row>(expected);
    Dense_Row copy(std::move(source));
    if (!matches(source, expected) || !matches(copy, expected)) return false;
    copy.insert(0, Coefficient(23));
    Dense_Row assigned(1);
    assigned = std::move(source);
    if (!matches(source, expected) || !matches(assigned, expected)) return false;
    assigned.insert(2, Coefficient(31));
    return matches(source, expected);
  }
}

/*! @verifies PPL-SPEC-000285
    @verifies PPL-SPEC-000290
    @verifies PPL-SPEC-000609 */
bool sparse_rvalues_preserve_independent_source_values() {
  const Values expected{5, 0, -7, 0, 11, 0};
  Sparse_Row source = make_row<Sparse_Row>(expected);
  const auto view = source.stored_entries();
  const auto* end_address = &source.end();
  Sparse_Row copy(std::move(source));
  if (!matches(source, expected) || !matches(copy, expected)
      || &source.end() != end_address || view.size() != expected.size())
    return false;
  copy.insert(0, Coefficient(23));
  Sparse_Row assigned(1);
  assigned = std::move(source);
  if (!matches(source, expected) || !matches(assigned, expected)) return false;
  assigned.insert(2, Coefficient(31));
  return matches(source, expected) && source.OK() && assigned.OK();
}

/*!
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-000609
*/
using Map = std::map<dimension_type,int>;
/*!
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-000609
*/
bool matches(const CO_Tree& tree, const Map& expected) {
  if (tree.size() != expected.size()) return false;
  auto it = tree.begin();
  for (auto [key,value] : expected) {
    if (it == tree.end() || it.index() != key || *it != value) return false;
    ++it;
  }
  return it == tree.end();
}
/*!
  @verifies PPL-SPEC-000603
  @verifies PPL-SPEC-000609
*/
CO_Tree make_tree(const Map& entries) {
  CO_Tree tree;
  for (auto [key,value] : entries) tree.insert(key,Coefficient(value));
  return tree;
}

/*! @verifies PPL-SPEC-000603
    @verifies PPL-SPEC-000609 */
bool tree_ownership_holes_and_cached_ends() {
  for (const Map& expected : {Map{}, Map{{0,0}},
       Map{{0,5},{3,0},{31,-7},{1023,11}}}) {
    CO_Tree source = make_tree(expected);
    const auto memory = source.external_memory_in_bytes();
    const auto* source_end_address = &source.end();
    const auto* source_const_end_address = &source.cend();
    const auto& live_source_end = source.end();
    const Coefficient* first = expected.empty() ? nullptr : &*source.begin();
    std::optional<CO_Tree> target;
    {
      No_Allocation probe;
      target.emplace(std::move(source));
      if (!probe.unchanged()) return false;
    }
    if (!matches(*target,expected) || !source.empty()
        || source.external_memory_in_bytes() != 0
        || target->external_memory_in_bytes() != memory
        || &source.end() != source_end_address
        || &source.cend() != source_const_end_address
        || source.begin() != live_source_end
        || (!expected.empty() && &*target->begin() != first)) return false;
    source.insert(7,Coefficient(-19));
    const auto& live_target_end = target->end();
    const auto* target_end_address = &target->end();
    {
      No_Allocation probe;
      *target = std::move(source);
      if (!probe.unchanged()) return false;
    }
    if (!matches(*target,{{7,-19}}) || !matches(source,expected)
        || &target->end() != target_end_address
        || &source.end() != source_end_address) return false;
    auto it = target->begin(); ++it;
    if (it != live_target_end) return false;
    CO_Tree& alias = source;
    { No_Allocation probe; source = std::move(alias);
      if (!probe.unchanged()) return false; }
    if (!matches(source,expected)) return false;
    source.insert(2047,Coefficient(23));
    if (!matches(*target,{{7,-19}})) return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000284
    @verifies PPL-SPEC-000582
    @verifies PPL-SPEC-000592 */
bool filled_dense_rows_preserve_values_and_survive_allocation_failures() {
  for (const dimension_type width : {0U, 1U, 16U, 256U}) {
    Values expected(width);
    for (dimension_type i = 0; i < width; ++i) {
      expected[i] = static_cast<int>(i % 7) - 3;
    }
    const Dense_Row source = make_row<Dense_Row>(expected);
    bool saw_failure = false;
    bool saw_success = false;
    for (long stop = 0; stop != 64 && !saw_success; ++stop) {
      Test_Allocation::countdown = stop;
      try {
        Swapping_Vector<Dense_Row> rows(7, source);
        Test_Allocation::countdown = -1;
        saw_success = true;
        if (rows.size() != 7) return false;
        for (const auto& row : rows) {
          if (!matches(row, expected)) return false;
        }
        rows.reserve(rows.capacity() + 13);
        for (const auto& row : rows) {
          if (!matches(row, expected)) return false;
        }
        if (width != 0) {
          rows[0].insert(width - 1, Coefficient(19));
          if (!matches(rows[1], expected)) return false;
        }
      }
      catch (const std::bad_alloc&) {
        Test_Allocation::countdown = -1;
        saw_failure = true;
      }
      catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      if (!matches(source, expected)) return false;
    }
    if (!saw_failure || !saw_success) return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  GMP_Allocations hooks;
  DO_TEST(filled_dense_rows_preserve_values_and_survive_allocation_failures);
  DO_TEST(dense_empty_owner_transfers);
  DO_TEST(dense_construction_transfers_and_assignments_copy);
  DO_TEST(sparse_rvalues_preserve_independent_source_values);
  DO_TEST(tree_ownership_holes_and_cached_ends);
END_MAIN
