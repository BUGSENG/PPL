/* Internal swapping-vector value and ownership contracts.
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

#include "ppl-config.h"
#include "Swapping_Vector_defs.hh"
#include "throw_on_allocation.hh"
#include <algorithm>
#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  \brief Injected element failure for ownership-preservation checks.
  @verifies PPL-SPEC-000592
*/
struct Element_Failure {};

// Count actual owned payloads, including those acquired before a constructor
// body throws and before Owned::live can be incremented.
/*!
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000592
*/
long live_payloads = 0;

/*!
  \brief Allocate and count a separately owned test payload.
  \param value Value supplied to this contract check.
  \return Reference value produced by this independent control.
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000592
*/
int*
make_payload(int value) {
  int* const p = new int(value);
  ++live_payloads;
  return p;
}

/*!
  \brief Release and account for an independently owned test payload.
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000592
*/
struct Payload_Delete {
  /*!
    \brief Release and account for an independently owned test payload.
    \param p Independently owned test payload to destroy, or null.
    @verifies PPL-SPEC-000583
    @verifies PPL-SPEC-000592
  */
  void
  operator()(int* p) const noexcept {
    if (p != nullptr) {
      --live_payloads;
      delete p;
    }
  }
};

/*!
  @verifies PPL-SPEC-000581
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
  @verifies PPL-SPEC-000591
  @verifies PPL-SPEC-000592
*/
using Payload = std::unique_ptr<int, Payload_Delete>;

/*!
  \brief Instrumented independently owned element for sequence lifetime
    checks.
  @verifies PPL-SPEC-000581
  @verifies PPL-SPEC-000583
*/
struct Owned {
  Payload payload;
  static long live, copies, assignments, moves;
  static long fail_default, fail_copy, fail_assignment;

  /*!
    \brief Injected element failure for ownership-preservation checks.
    \param countdown Failure countdown to consume before raising the selected
      exception.
    @verifies PPL-SPEC-000592
  */
  static void
  check(long& countdown) {
    if (countdown >= 0 && countdown-- == 0) {
      throw Element_Failure{};
    }
  }

  /*!
    \brief Construct a counted default element, with controlled failure
      injection.
    @verifies PPL-SPEC-000582
    @verifies PPL-SPEC-000592
  */
  Owned() : payload(make_payload(0)) {
    check(fail_default);
    ++live;
  }

  /*!
    \brief Construct a counted element with the selected payload.
    \param value Initial literal payload for the counted element.
    @verifies PPL-SPEC-000582
  */
  explicit Owned(int value) : payload(make_payload(value)) {
    ++live;
  }

  /*!
    \brief Copy an independent counted payload, with controlled failure
      injection.
    \param other Source control object whose value or ownership is copied or
      moved.
    @verifies PPL-SPEC-000583
    @verifies PPL-SPEC-000585
    @verifies PPL-SPEC-000592
  */
  Owned(const Owned& other) : payload(make_payload(other.value())) {
    check(fail_copy);
    ++copies;
    ++live;
  }

  /*!
    \brief Move the payload while recording the selected relocation strategy.
    \param other Source control object whose value or ownership is copied or
      moved.
    @verifies PPL-SPEC-000583
    @verifies PPL-SPEC-000585
  */
  Owned(Owned&& other) noexcept(false) : payload(std::move(other.payload)) {
    ++moves;
    ++live;
  }

  /*!
    \brief Assign the instrumented element and record its ownership
      transitions.
    \param other Source control object whose value or ownership is copied or
      moved.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000583
    @verifies PPL-SPEC-000592
  */
  Owned&
  operator=(const Owned& other) {
    check(fail_assignment);
    if (this != &other) {
      Payload replacement(make_payload(other.value()));
      payload.swap(replacement);
    }
    ++assignments;
    return *this;
  }

  /*!
    \brief Assign the instrumented element and record its ownership
      transitions.
    \param other Source control object whose value or ownership is copied or
      moved.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000583
    @verifies PPL-SPEC-000592
  */
  Owned&
  operator=(Owned&& other) noexcept {
    if (this != &other) {
      payload = std::move(other.payload);
    }
    ++moves;
    return *this;
  }

  /*!
    \brief Record destruction of the counted element.
    @verifies PPL-SPEC-000583
  */
  ~Owned() {
    --live;
  }

  /*!
    \brief Return the payload used by the independent sequence oracle.
    \return Reference value produced by this independent control.
    @verifies PPL-SPEC-000584
  */
  int
  value() const {
    return payload ? *payload : 0;
  }

  /*!
    \brief Report the instrumented element external payload size.
    \return Reference value produced by this independent control.
    @verifies PPL-SPEC-000591
  */
  memory_size_type
  external_memory_in_bytes() const {
    return payload ? sizeof(int) : 0;
  }
};

long Owned::live = 0, Owned::copies = 0, Owned::assignments = 0,
     Owned::moves = 0;
long Owned::fail_default = -1, Owned::fail_copy = -1,
     Owned::fail_assignment = -1;

/*!
  \brief Element swap capability used by ownership-preserving transfer
    checks.
  \param x First source value in the independent comparison.
  \param y Second source value in the independent comparison.
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
*/
void
swap(Owned& x, Owned& y) noexcept {
  x.payload.swap(y.payload);
}

static_assert(!std::is_nothrow_move_constructible_v<Owned>);

/*!
  \brief No copy or swap is available: reserve must use the nonthrowing move.
  @verifies PPL-SPEC-000585
*/
struct Movable {
  Payload payload;
  static inline long moves = 0, defaults = 0;
  /*!
    \brief Element-capability control for reservation transfer strategy.
    @verifies PPL-SPEC-000585
  */
  Movable() : payload(make_payload(0)) { ++defaults; }
  /*!
    \brief Element-capability control for reservation transfer strategy.
    @verifies PPL-SPEC-000585
  */
  Movable(const Movable&) = delete;
  /*!
    \brief Element-capability control for reservation transfer strategy.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000585
  */
  Movable& operator=(const Movable&) = delete;
  /*!
    \brief Element-capability control for reservation transfer strategy.
    \param other Source control object whose value or ownership is copied or
      moved.
    @verifies PPL-SPEC-000585
  */
  Movable(Movable&& other) noexcept : payload(std::move(other.payload)) {
    ++moves;
  }
  /*!
    \brief Element-capability control for reservation transfer strategy.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000585
  */
  Movable& operator=(Movable&&) = delete;
};
/*!
  \brief Element swap capability used by ownership-preserving transfer
    checks.
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
*/
void swap(Movable&, Movable&) = delete;
static_assert(std::is_nothrow_move_constructible_v<Movable>);

/*!
  \brief A copy-only owner's noexcept copy must not be mistaken for a cheap
    move.
  @verifies PPL-SPEC-000585
*/
struct Copy_Only {
  int value = 0;
  static inline long copies = 0;
  /*!
    \brief Element-capability control for reservation transfer strategy.
    @verifies PPL-SPEC-000585
  */
  Copy_Only() = default;
  /*!
    \brief Element-capability control for reservation transfer strategy.
    \param other Source control object whose value or ownership is copied or
      moved.
    @verifies PPL-SPEC-000585
  */
  Copy_Only(const Copy_Only& other) noexcept : value(other.value) { ++copies; }
  /*!
    \brief Element-capability control for reservation transfer strategy.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000585
  */
  Copy_Only& operator=(const Copy_Only&) = default;
};
/*!
  \brief Element swap capability used by ownership-preserving transfer
    checks.
  \param x First source value in the independent comparison.
  \param y Second source value in the independent comparison.
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
*/
void swap(Copy_Only& x, Copy_Only& y) noexcept {
  std::swap(x.value, y.value);
}
static_assert(std::is_nothrow_move_constructible_v<Copy_Only>);
static_assert(!std::is_trivially_copyable_v<Copy_Only>);

/*! @verifies PPL-SPEC-000585 Checks allocation-only failure, move-only
    relocation, unchanged payload owners and the copy-only swap fallback.
    @verifies PPL-SPEC-000592 Checks that backing-allocation failure leaves
    the preceding sequence, capacity and element locations intact. */
bool nonthrowing_move_reservation_and_copy_only_fallback() {
  const auto initial = live_payloads;
  {
    Swapping_Vector<Movable> rows(7);
    std::vector<const int*> addresses;
    for (dimension_type i = 0; i != rows.size(); ++i) {
      *rows[i].payload = int(i) * 3 - 5;
      addresses.push_back(rows[i].payload.get());
    }
    const auto defaults = Movable::defaults;
    for (unsigned step = 0; step != 4; ++step) {
      const auto capacity = rows.capacity();
      const auto* position = &rows[0];
      const auto moves = Movable::moves;
      rows.reserve(capacity);
      if (&rows[0] != position || rows.capacity() != capacity
          || Movable::moves != moves) return false;
      bool failed = false;
      Test_Allocation::countdown = 0;
      try { rows.reserve(capacity + 3); }
      catch (const std::bad_alloc&) { failed = true; }
      catch (...) { Test_Allocation::countdown = -1; throw; }
      Test_Allocation::countdown = -1;
      if (!failed || &rows[0] != position || rows.capacity() != capacity
          || Movable::moves != moves || Movable::defaults != defaults)
        return false;
      rows.reserve(capacity + 3);
      if (rows.capacity() < capacity + 3 || rows.size() != 7
          || Movable::moves != moves + 7 || Movable::defaults != defaults)
        return false;
      for (dimension_type i = 0; i != rows.size(); ++i)
        if (rows[i].payload.get() != addresses[i]
            || *rows[i].payload != int(i) * 3 - 5) return false;
    }
  }
  if (live_payloads != initial) return false;
  Swapping_Vector<Copy_Only> copies(7);
  for (dimension_type i = 0; i != copies.size(); ++i) copies[i].value = int(i)-3;
  const auto before = Copy_Only::copies;
  copies.reserve(copies.capacity() + 7);
  if (Copy_Only::copies != before) return false;
  for (dimension_type i = 0; i != copies.size(); ++i)
    if (copies[i].value != int(i)-3) return false;
  return true;
}

/*!
  @verifies PPL-SPEC-000581
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
  @verifies PPL-SPEC-000591
  @verifies PPL-SPEC-000592
*/
using Rows = Swapping_Vector<Owned>;

/*!
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
  @verifies PPL-SPEC-000591
  @verifies PPL-SPEC-000592
*/
std::vector<int>
values(const Rows& rows) {
  std::vector<int> result;
  for (const auto& row : rows) {
    result.push_back(row.value());
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
  @verifies PPL-SPEC-000591
  @verifies PPL-SPEC-000592
*/
std::vector<const void*>
owners(const Rows& rows) {
  std::vector<const void*> result;
  for (const auto& row : rows) {
    result.push_back(row.payload.get());
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000581
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
  @verifies PPL-SPEC-000591
  @verifies PPL-SPEC-000592
*/
void
fill(Rows& rows) {
  for (dimension_type i = 0; i < rows.size(); ++i) {
    *rows[i].payload = int(i) * 7 - 11;
  }
}

/*!
  @verifies PPL-SPEC-000581
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
  @verifies PPL-SPEC-000591
  @verifies PPL-SPEC-000592
*/
bool
matches(const Rows& rows, const std::vector<int>& expected) {
  if (rows.size() != expected.size() || rows.empty() != expected.empty() ||
      rows.capacity() < rows.size() ||
      rows.end() - rows.begin() != std::ptrdiff_t(expected.size())) {
    return false;
  }
  memory_size_type payload = 0;
  for (dimension_type i = 0; i < rows.size(); ++i) {
    if (!rows[i].payload || rows[i].value() != expected[i] ||
        (rows.begin() + i)->value() != expected[i]) {
      return false;
    }
    payload += rows[i].external_memory_in_bytes();
  }
  if (!rows.empty() && (&rows.back() != &rows[rows.size() - 1] ||
                        rows.back().value() != expected.back())) {
    return false;
  }
  return rows.external_memory_in_bytes() ==
         rows.capacity() * sizeof(Owned) + payload;
}

/*! @verifies PPL-SPEC-000581 Checks exact owned sequences without
   element-independent initialization stages.
    @verifies PPL-SPEC-000582 Checks empty, value-initialized and
   independently filled construction.
    @verifies PPL-SPEC-000584 Checks extents, borrowed views and complete
   random-access iterator ranges.
    @verifies PPL-SPEC-000591 Checks allocated capacity plus every live
   element payload.
*/
bool
construction_views_and_accounting() {
  Rows empty;
  if (!matches(empty, {}) || empty.max_num_rows() < 100) {
    return false;
  }
  for (dimension_type count : {dimension_type(0), dimension_type(1),
                               dimension_type(3), dimension_type(19)}) {
    Rows defaults(count);
    if (!matches(defaults, std::vector<int>(count, 0))) {
      return false;
    }
    Owned source(31);
    Rows filled(count, source);
    if (!matches(filled, std::vector<int>(count, 31)) ||
        source.value() != 31) {
      return false;
    }
    for (const Owned& row : filled) {
      if (row.payload.get() == source.payload.get()) {
        return false;
      }
    }
    fill(defaults);
    std::vector<int> expected;
    for (dimension_type i = 0; i < count; ++i) {
      expected.push_back(int(i) * 7 - 11);
    }
    if (!matches(defaults, expected)) {
      return false;
    }
    const Rows& view = defaults;
    for (dimension_type i = 0; i < count; ++i) {
      if (&view[i] != &defaults[i] || &*(view.begin() + i) != &defaults[i]) {
        return false;
      }
      if ((view.end() - (i + 1))->value() != expected[count - i - 1]) {
        return false;
      }
      *defaults[i].payload += 3;
      expected[i] += 3;
    }
    if (!matches(defaults, expected)) {
      return false;
    }
  }
  Swapping_Vector<int> integers(5);
  return std::all_of(integers.begin(), integers.end(), [](int value) {
    return value == 0;
  });
}

/*! @verifies PPL-SPEC-000583 Checks deep copies, source destruction, implicit
   moves and self-assignment reuse.
    @verifies PPL-SPEC-000590 Checks complete owner/capacity exchanges and
   self-swaps without copies.
*/
bool
copies_moves_and_owner_exchanges() {
  for (dimension_type count :
       {dimension_type(0), dimension_type(1), dimension_type(7)}) {
    Rows source(count);
    fill(source);
    const auto expected = values(source);
    Rows copy(source), assigned(3);
    assigned = source;
    Rows& same = assigned;
    if (&(assigned = same) != &assigned || !matches(copy, expected) ||
        !matches(assigned, expected)) {
      return false;
    }
    for (dimension_type i = 0; i < count; ++i) {
      if (copy[i].payload.get() == source[i].payload.get() ||
          assigned[i].payload.get() == source[i].payload.get()) {
        return false;
      }
      *source[i].payload += 99;
    }
    if (!matches(copy, expected) || !matches(assigned, expected)) {
      return false;
    }
    Rows survivor;
    {
      Rows local(copy);
      survivor = local;
    }
    if (!matches(survivor, expected)) {
      return false;
    }
    const auto old_owners = owners(copy);
    Rows moved(std::move(copy));
    if (!matches(moved, expected) || owners(moved) != old_owners) {
      return false;
    }
    copy.clear();
    copy.resize(2);
    if (!matches(copy, {0, 0})) {
      return false;
    }
    Rows target(11);
    target = std::move(moved);
    if (!matches(target, expected) || owners(target) != old_owners) {
      return false;
    }
    moved.clear();
    moved.resize(1);
    if (!matches(moved, {0})) {
      return false;
    }
    Rows& self_move = target;
    target = std::move(self_move);
    target.clear();
    target.resize(3);
    if (!matches(target, {0, 0, 0})) {
      return false;
    }
    Rows other(2);
    *other[0].payload = 81;
    *other[1].payload = -7;
    const auto left_capacity = target.capacity(),
               right_capacity = other.capacity();
    const long before = Owned::copies + Owned::assignments;
    target.m_swap(other);
    if (!matches(target, {81, -7}) || !matches(other, {0, 0, 0}) ||
        target.capacity() != right_capacity ||
        other.capacity() != left_capacity) {
      return false;
    }
    swap(target, other);
    target.m_swap(target);
    swap(other, other);
    if (!matches(target, {0, 0, 0}) || !matches(other, {81, -7}) ||
        Owned::copies + Owned::assignments != before) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000585 Checks no-op borrowing and swap-based relocation
   preserving owners without copies.
    @verifies PPL-SPEC-000591 Checks memory accounting across spare capacity
   and relocation.
*/
bool
reservation_preserves_values_and_owned_resources() {
  Rows rows(7);
  fill(rows);
  const auto expected = values(rows);
  const auto addresses = owners(rows);
  for (dimension_type request :
       {dimension_type(0), dimension_type(1), rows.capacity()}) {
    const auto capacity = rows.capacity();
    const Owned* position = &rows[0];
    rows.reserve(request);
    if (rows.capacity() != capacity || &rows[0] != position ||
        !matches(rows, expected) || owners(rows) != addresses) {
      return false;
    }
  }
  for (unsigned step = 0; step != 4; ++step) {
    const auto requested = rows.capacity() + 3;
    const auto copies = Owned::copies, assignments = Owned::assignments,
               moves = Owned::moves;
    rows.reserve(requested);
    if (rows.capacity() < requested || !matches(rows, expected) ||
        owners(rows) != addresses || Owned::copies != copies ||
        Owned::assignments != assignments || Owned::moves != moves) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000586 Checks default/fill resize histories, retained
   prefixes and spare-capacity borrowed fills.
    @verifies PPL-SPEC-000587 Checks independent append copies, spare-capacity
   aliases and pop suffixes.
    @verifies PPL-SPEC-000590 Checks clear retains capacity and admits
   rebuilding.
*/
bool
resizing_appending_and_reuse() {
  Rows rows;
  std::vector<int> expected;
  for (dimension_type count :
       {dimension_type(0), dimension_type(1), dimension_type(3),
        dimension_type(17), dimension_type(2), dimension_type(23),
        dimension_type(0), dimension_type(9)}) {
    rows.resize(count);
    expected.resize(count, 0);
    if (!matches(rows, expected)) {
      return false;
    }
    for (dimension_type i = 0; i < count; ++i) {
      *rows[i].payload = int(i) - 7;
      expected[i] = int(i) - 7;
    }
    Owned fill_value(51);
    rows.resize(count + 5, fill_value);
    expected.resize(count + 5, 51);
    if (!matches(rows, expected) || fill_value.value() != 51) {
      return false;
    }
    for (dimension_type i = count; i < count + 5; ++i) {
      if (rows[i].payload.get() == fill_value.payload.get()) {
        return false;
      }
    }
  }
  rows.clear();
  expected.clear();
  const auto retained = rows.capacity();
  if (!matches(rows, {}) || rows.capacity() != retained) {
    return false;
  }
  for (int i = 0; i < 67; ++i) {
    Owned source(i * 3 - 17);
    rows.push_back(source);
    expected.push_back(source.value());
    if (!matches(rows, expected) ||
        rows.back().payload.get() == source.payload.get()) {
      return false;
    }
    *source.payload = 99;
    if (!matches(rows, expected)) {
      return false;
    }
  }
  rows.reserve(rows.size() + 17);
  const int old = rows[1].value();
  const auto original_owner = rows[1].payload.get();
  rows.push_back(rows[1]);
  expected.push_back(old);
  if (!matches(rows, expected) ||
      rows.back().payload.get() == original_owner) {
    return false;
  }
  const auto previous = rows.size();
  rows.resize(previous + 5, rows[1]);
  expected.resize(previous + 5, old);
  if (!matches(rows, expected)) {
    return false;
  }
  for (dimension_type i = previous; i < rows.size(); ++i) {
    if (rows[i].payload.get() == original_owner) {
      return false;
    }
  }
  while (!rows.empty()) {
    const auto capacity = rows.capacity();
    rows.pop_back();
    expected.pop_back();
    if (rows.capacity() != capacity || !matches(rows, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000588 Checks each single erase, exact successor and
   ownership-preserving survivor shifts.
    @verifies PPL-SPEC-000589 Checks every half-open range, empty/full erasure
   and returned continuation.
*/
bool
every_erase_position_and_range() {
  for (dimension_type count = 0; count != 9; ++count) {
    for (dimension_type first = 0; first <= count; ++first) {
      for (dimension_type last = first; last <= count; ++last) {
        Rows rows(count);
        fill(rows);
        auto expected = values(rows);
        auto addresses = owners(rows);
        const auto capacity = rows.capacity();
        const long copies = Owned::copies, assignments = Owned::assignments;
        const auto result =
          rows.erase(rows.begin() + first, rows.begin() + last);
        expected.erase(expected.begin() + first, expected.begin() + last);
        addresses.erase(addresses.begin() + first, addresses.begin() + last);
        if (result != rows.begin() + first || !matches(rows, expected) ||
            owners(rows) != addresses || rows.capacity() != capacity ||
            Owned::copies != copies || Owned::assignments != assignments) {
          return false;
        }
      }
    }
    for (dimension_type removed = 0; removed < count; ++removed) {
      Rows rows(count);
      fill(rows);
      auto expected = values(rows);
      auto addresses = owners(rows);
      const auto capacity = rows.capacity();
      const long copies = Owned::copies, assignments = Owned::assignments;
      const auto result = rows.erase(rows.begin() + removed);
      expected.erase(expected.begin() + removed);
      addresses.erase(addresses.begin() + removed);
      if (result != rows.begin() + removed || !matches(rows, expected) ||
          owners(rows) != addresses || rows.capacity() != capacity ||
          Owned::copies != copies || Owned::assignments != assignments) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000582 Checks partial constructor allocation cleanup.
    @verifies PPL-SPEC-000585 Checks every observable reserve-allocation
   failure leaves the old owner intact.
    @verifies PPL-SPEC-000587 Checks failed append preserves the preceding
   logical sequence.
    @verifies PPL-SPEC-000592 Checks temporary resource balance at each
   allocation before a successful operation.
*/
bool
construction_reserve_and_append_allocation_failures() {
  Owned fill_value(91);
  Rows source(9);
  fill(source);
  const auto source_values = values(source);
  for (unsigned operation = 0; operation != 5; ++operation) {
    bool completed = false;
    for (long stop = 0; stop != 64; ++stop) {
      Rows target(3);
      fill(target);
      if (operation == 4) {
        target.resize(target.capacity());
      }
      const auto expected = values(target);
      const auto addresses = owners(target);
      const auto old_capacity = target.capacity();
      const long baseline = Test_Allocation::observed_outstanding(),
                 live = Owned::live;
      bool failed = false;
      Test_Allocation::countdown = stop;
      try {
        if (operation == 0) {
          Rows incomplete(5);
        } else if (operation == 1) {
          Rows incomplete(5, fill_value);
        } else if (operation == 2) {
          Rows incomplete(source);
        } else if (operation == 3) {
          target.reserve(old_capacity + 5);
        } else {
          target.push_back(fill_value);
        }
      } catch (const std::bad_alloc&) {
        failed = true;
      } catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      const long remaining = Test_Allocation::observed_countdown();
      Test_Allocation::countdown = -1;
      if (!matches(source, source_values) || fill_value.value() != 91) {
        return false;
      }
      if (failed) {
        if (remaining != -1 ||
            Test_Allocation::observed_outstanding() != baseline ||
            Owned::live != live || !matches(target, expected) ||
            owners(target) != addresses ||
            (operation == 3 && target.capacity() != old_capacity)) {
          return false;
        }
      } else {
        completed = true;
        if (operation < 4) {
          if (!matches(target, expected) || owners(target) != addresses) {
            return false;
          }
        } else {
          auto result = expected;
          result.resize(expected.size() + 1, 91);
          if (!matches(target, result)) {
            return false;
          }
        }
        break;
      }
    }
    if (!completed) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000586 Checks failure before a new tail element is
   installed preserves the preceding logical sequence.
    @verifies PPL-SPEC-000592 Checks throws after partial element acquisition,
   valid partial assignment and reuse.
*/
bool
element_failures_preserve_owners_and_allow_reuse() {
  const long initial_live = Owned::live, initial_payloads = live_payloads;
  // Global allocation observation need not interpose every runtime
  // allocation. Keep its changes diagnostic here; owned objects and payloads
  // remain exact.
  Test_Allocation::Balance_Observations observations;
  {
    Owned fill_value(71);
    for (bool copy : {false, true}) {
      const long before = Test_Allocation::observed_outstanding(),
                 live = Owned::live, payloads = live_payloads;
      if (copy) {
        Owned::fail_copy = 2;
      } else {
        Owned::fail_default = 2;
      }
      bool caught = false;
      try {
        if (copy) {
          Rows incomplete(7, fill_value);
        } else {
          Rows incomplete(7);
        }
      } catch (const Element_Failure&) {
        caught = true;
      }
      Owned::fail_copy = Owned::fail_default = -1;
      observations.record(before, Test_Allocation::observed_outstanding());
      if (!caught || live_payloads != payloads || Owned::live != live) {
        return false;
      }
    }
    Rows rows(3);
    fill(rows);
    const auto expected = values(rows);
    const auto addresses = owners(rows);
    const auto old_capacity = rows.capacity();
    const long before = Test_Allocation::observed_outstanding(),
               live = Owned::live, payloads = live_payloads;
    Owned::fail_default = 1;
    bool caught = false;
    try {
      rows.reserve(old_capacity + 4);
    } catch (const Element_Failure&) {
      caught = true;
    }
    Owned::fail_default = -1;
    observations.record(before, Test_Allocation::observed_outstanding());
    if (!caught || live_payloads != payloads || Owned::live != live ||
        rows.capacity() != old_capacity || !matches(rows, expected) ||
        owners(rows) != addresses) {
      return false;
    }
    // Reservation creates one default replacement per old element; then
    // resize constructs its newly added elements in the replacement buffer.
    Owned::fail_default = rows.size();
    caught = false;
    try {
      rows.resize(rows.capacity() + 4);
    } catch (const Element_Failure&) {
      caught = true;
    }
    Owned::fail_default = -1;
    observations.record(before, Test_Allocation::observed_outstanding());
    if (!caught || live_payloads != payloads || Owned::live != live ||
        !matches(rows, expected) || owners(rows) != addresses) {
      return false;
    }
    Owned::fail_copy = 0;
    caught = false;
    try {
      rows.resize(rows.capacity() + 4, fill_value);
    } catch (const Element_Failure&) {
      caught = true;
    }
    Owned::fail_copy = -1;
    observations.record(before, Test_Allocation::observed_outstanding());
    if (!caught || live_payloads != payloads || Owned::live != live ||
        !matches(rows, expected) || owners(rows) != addresses) {
      return false;
    }
    Owned::fail_copy = 0;
    caught = false;
    try {
      rows.push_back(fill_value);
    } catch (const Element_Failure&) {
      caught = true;
    }
    Owned::fail_copy = -1;
    observations.record(before, Test_Allocation::observed_outstanding());
    if (!caught || live_payloads != payloads || Owned::live != live ||
        !matches(rows, expected) || owners(rows) != addresses) {
      return false;
    }
    Rows source(3);
    fill(source);
    Rows assigned(3, fill_value);
    const auto source_values = values(source);
    const long assignment_live = Owned::live;
    Owned::fail_assignment = 1;
    caught = false;
    try {
      assigned = source;
    } catch (const Element_Failure&) {
      caught = true;
    }
    Owned::fail_assignment = -1;
    if (!caught || Owned::live != assignment_live ||
        !matches(source, source_values)) {
      return false;
    }
    for (const Owned& row : assigned) {
      if (!row.payload) {
        return false;
      }
    }
    assigned.clear();
    assigned.resize(2);
    if (!matches(assigned, {0, 0})) {
      return false;
    }
  }
  if (observations.nonzero_count != 0) {
    std::cerr << "element failure raw observer deltas: count="
              << observations.nonzero_count
              << " minimum=" << observations.minimum
              << " maximum=" << observations.maximum << '\n';
  }
  return Owned::live == initial_live && live_payloads == initial_payloads;
}

/*! @verifies PPL-SPEC-000586 Checks borrowed and independent fill values
    through reallocation and spare-capacity resize, with independent copies.
    @verifies PPL-SPEC-000587 Checks retained-element append donors through
    reallocation and spare capacity without changing their entry values. */
bool
borrowed_arguments_across_growth() {
  const long initial_live = Owned::live, initial_payloads = live_payloads;
  for (bool resize : {false, true}) {
    for (bool growth : {false, true}) {
      for (bool borrowed : {false, true}) {
        Rows rows(3);
        fill(rows);
        Owned source(37);
        if (growth) {
          while (rows.size() < rows.capacity()) {
            rows.push_back(source);
          }
        } else {
          rows.reserve(rows.capacity() + 4);
        }
        auto expected = values(rows);
        const dimension_type old_size = rows.size();
        const int entry = borrowed ? rows[1].value() : source.value();
        const Owned& donor = borrowed ? rows[1] : source;
        if (resize) {
          rows.resize(old_size + 2, donor);
        } else {
          rows.push_back(donor);
        }
        expected.resize(old_size + (resize ? 2 : 1), entry);
        if (!matches(rows, expected) || source.value() != 37) {
          return false;
        }
        for (dimension_type i = old_size; i < rows.size(); ++i) {
          if (rows[i].payload.get() == source.payload.get()) {
            return false;
          }
          for (dimension_type j = 0; j < i; ++j) {
            if (rows[i].payload.get() == rows[j].payload.get()) {
              return false;
            }
          }
        }
        *rows.back().payload = 91;
        expected.back() = 91;
        if (!matches(rows, expected) || source.value() != 37) {
          return false;
        }
      }
    }
  }
  return Owned::live == initial_live && live_payloads == initial_payloads;
}

/*! @verifies PPL-SPEC-000586 Checks the logical prefix after failures
    during default and filled resize, including installed partial tails.
    @verifies PPL-SPEC-000592 Checks every element-construction failure in
    the bounded resize histories, owned-resource cleanup and later reuse. */
bool
resize_construction_frontiers_preserve_sequence() {
  const long initial_live = Owned::live, initial_payloads = live_payloads;
  for (bool filled : {false, true}) {
    for (bool growth : {false, true}) {
      bool completed = false;
      for (long stop = 0; stop != 32; ++stop) {
        Rows rows(3);
        fill(rows);
        Owned source(71);
        const dimension_type target =
          growth ? rows.capacity() + 4 : rows.size() + 4;
        if (!growth) {
          rows.reserve(target);
        }
        const auto entry = values(rows);
        const long live = Owned::live, payloads = live_payloads;
        bool caught = false;
        if (filled) {
          Owned::fail_copy = stop;
        } else {
          Owned::fail_default = stop;
        }
        try {
          if (filled) {
            rows.resize(target, source);
          } else {
            rows.resize(target);
          }
        } catch (const Element_Failure&) {
          caught = true;
        } catch (...) {
          Owned::fail_copy = Owned::fail_default = -1;
          throw;
        }
        Owned::fail_copy = Owned::fail_default = -1;
        if (source.value() != 71) {
          return false;
        }
        if (caught) {
          if (!matches(rows, entry) || Owned::live != live ||
              live_payloads != payloads) {
            return false;
          }
          if (filled) {
            rows.resize(target, source);
          } else {
            rows.resize(target);
          }
        } else {
          completed = true;
        }
        auto expected = entry;
        expected.resize(target, filled ? 71 : 0);
        if (!matches(rows, expected) || source.value() != 71) {
          return false;
        }
        if (completed) {
          break;
        }
      }
      if (!completed) {
        return false;
      }
    }
  }
  {
    Swapping_Vector<int> integers(3);
    integers[0] = 17;
    const dimension_type target = integers.capacity() + 1;
    bool caught = false;
    Test_Allocation::countdown = 0;
    try {
      integers.resize(target);
    } catch (const std::bad_alloc&) {
      caught = true;
    } catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
    Test_Allocation::countdown = -1;
    if ((caught ? integers.size() != 3 : integers.size() != target) ||
        integers[0] != 17 || integers[1] != 0 || integers[2] != 0) {
      return false;
    }
    integers.resize(target);
    for (dimension_type i = 1; i < integers.size(); ++i) {
      if (integers[i] != 0) {
        return false;
      }
    }
  }
  return Owned::live == initial_live && live_payloads == initial_payloads;
}

} // namespace

/*!
  \brief Run the swappingvectorspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000581
  @verifies PPL-SPEC-000582
  @verifies PPL-SPEC-000583
  @verifies PPL-SPEC-000584
  @verifies PPL-SPEC-000585
  @verifies PPL-SPEC-000586
  @verifies PPL-SPEC-000587
  @verifies PPL-SPEC-000588
  @verifies PPL-SPEC-000589
  @verifies PPL-SPEC-000590
  @verifies PPL-SPEC-000591
  @verifies PPL-SPEC-000592
*/
int
main() {
  struct Case {
    const char* name;
    bool (*run)();
  };

  const Case cases[] = {
    {"nonthrowing moves and copy-only fallback",
     nonthrowing_move_reservation_and_copy_only_fallback},
    {"construction/views/accounting", construction_views_and_accounting},
    {"copies/moves/exchanges", copies_moves_and_owner_exchanges},
    {"reservation", reservation_preserves_values_and_owned_resources},
    {"resize/append/reuse", resizing_appending_and_reuse},
    {"erase positions/ranges", every_erase_position_and_range},
    {"allocation failures",
     construction_reserve_and_append_allocation_failures},
    {"element failures", element_failures_preserve_owners_and_allow_reuse},
    {"borrowed growth", borrowed_arguments_across_growth},
    {"resize construction frontiers",
     resize_construction_frontiers_preserve_sequence}};
  for (const Case& test : cases) {
    if (!test.run() || Owned::live != 0 || live_payloads != 0) {
      std::cerr << test.name << " failed.\n";
      return 1;
    }
  }
  return 0;
}
