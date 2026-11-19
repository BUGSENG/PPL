/* Internal threshold-ordered pending event contracts.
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
#include "Pending_List_defs.hh"
#include "Handler_defs.hh"
#include "throw_on_allocation.hh"
#include <algorithm>
#include <array>
#include <vector>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <exception>
#include <type_traits>
#include <limits>

// Apply the same one-shot observer to this suite's over-aligned nodes.
/* @verifies PPL-SPEC-000806
   @verifies PPL-SPEC-000812
   @verifies PPL-SPEC-000813 */
void*
operator new(std::size_t size, std::align_val_t alignment_value) {
  const std::size_t alignment = static_cast<std::size_t>(alignment_value);
  const std::size_t maximum = std::numeric_limits<std::size_t>::max();
  if (alignment > maximum - sizeof(void*) ||
      size > maximum - (alignment - 1) - sizeof(void*)) {
    throw std::bad_alloc();
  }
  void* base = ::operator new(size + alignment - 1 + sizeof(void*));
  const std::uintptr_t first =
    reinterpret_cast<std::uintptr_t>(base) + sizeof(void*);
  const std::uintptr_t aligned = (first + alignment - 1) & ~(alignment - 1);
  void* result = reinterpret_cast<void*>(aligned);
  static_cast<void**>(result)[-1] = base;
  return result;
}

/* @verifies PPL-SPEC-000806
   @verifies PPL-SPEC-000812
   @verifies PPL-SPEC-000813 */
void
operator delete(void* memory, std::align_val_t) noexcept {
  if (memory) {
    ::operator delete(static_cast<void**>(memory)[-1]);
  }
}

/* @verifies PPL-SPEC-000806
   @verifies PPL-SPEC-000812
   @verifies PPL-SPEC-000813 */
void
operator delete(void* memory, std::size_t,
                std::align_val_t alignment) noexcept {
  ::operator delete(memory, alignment);
}

namespace W = Parma_Polyhedra_Library::Implementation::Watchdog;
namespace I = Parma_Polyhedra_Library::Implementation;

namespace {

/*!
  \brief Counted over-aligned deadline value for pending-list ownership
    checks.
  @verifies PPL-SPEC-000801
  @verifies PPL-SPEC-000802
  @verifies PPL-SPEC-000803
*/
struct alignas(64) Deadline {
  static unsigned live, constructed, copied, destroyed;
  unsigned value;

  /*!
    \brief Counted over-aligned deadline value for pending-list ownership
      checks.
    \param n Literal value or size used to construct this test input.
    @verifies PPL-SPEC-000801
    @verifies PPL-SPEC-000802
    @verifies PPL-SPEC-000803
  */
  explicit Deadline(unsigned n) noexcept : value(n) {
    ++live;
    ++constructed;
  }

  /*!
    \brief Counted over-aligned deadline value for pending-list ownership
      checks.
    \param x First source value in the independent comparison.
    @verifies PPL-SPEC-000801
    @verifies PPL-SPEC-000802
    @verifies PPL-SPEC-000803
  */
  Deadline(const Deadline& x) noexcept : value(x.value) {
    ++live;
    ++constructed;
    ++copied;
  }

  /*!
    \brief Counted over-aligned deadline value for pending-list ownership
      checks.
    \param x First source value in the independent comparison.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000801
    @verifies PPL-SPEC-000802
    @verifies PPL-SPEC-000803
  */
  Deadline&
  operator=(const Deadline& x) noexcept {
    value = x.value;
    return *this;
  }

  /*!
    \brief Counted over-aligned deadline value for pending-list ownership
      checks.
    @verifies PPL-SPEC-000801
    @verifies PPL-SPEC-000802
    @verifies PPL-SPEC-000803
  */
  ~Deadline() noexcept {
    --live;
    ++destroyed;
  }
};

unsigned Deadline::live = 0, Deadline::constructed = 0, Deadline::copied = 0,
         Deadline::destroyed = 0;

/*!
  \brief Independent equivalence-class order for pending deadlines.
  @verifies PPL-SPEC-000801
  @verifies PPL-SPEC-000807
*/
struct Group_Traits {
  using Threshold = Deadline;

  /*!
    \brief Independent equivalence-class order for pending deadlines.
    \param x First source value in the independent comparison.
    \param y Second source value in the independent comparison.
    \return Whether the observation satisfies the independent expected
      result.
    @verifies PPL-SPEC-000801
    @verifies PPL-SPEC-000807
  */
  static bool
  less_than(const Deadline& x, const Deadline& y) noexcept {
    return x.value / 4 < y.value / 4;
  }
};

/*!
  @verifies PPL-SPEC-000801
  @verifies PPL-SPEC-000803
  @verifies PPL-SPEC-000805
  @verifies PPL-SPEC-000806
  @verifies PPL-SPEC-000807
  @verifies PPL-SPEC-000808
  @verifies PPL-SPEC-000809
  @verifies PPL-SPEC-000810
  @verifies PPL-SPEC-000811
  @verifies PPL-SPEC-000812
  @verifies PPL-SPEC-000813
  @verifies PPL-SPEC-000814
*/
using List = W::Pending_List<Group_Traits>;
/*!
  @verifies PPL-SPEC-000802
  @verifies PPL-SPEC-000803
  @verifies PPL-SPEC-000804
  @verifies PPL-SPEC-000805
*/
using Element = W::Pending_Element<Deadline>;

/*!
  \brief Count borrowed handler notifications and destruction independently.
  @verifies PPL-SPEC-000802
  @verifies PPL-SPEC-000804
  @verifies PPL-SPEC-000806
*/
class Counting_Handler : public W::Handler {
  unsigned& called;

public:
  static unsigned destroyed;

  /*!
    \brief Count borrowed handler notifications and destruction
      independently.
    \param count Counter recording the observed action.
    @verifies PPL-SPEC-000802
    @verifies PPL-SPEC-000804
    @verifies PPL-SPEC-000806
  */
  explicit Counting_Handler(unsigned& count) : called(count) {
  }

  /*!
    \brief Count borrowed handler notifications and destruction
      independently.
    @verifies PPL-SPEC-000802
    @verifies PPL-SPEC-000804
    @verifies PPL-SPEC-000806
  */
  ~Counting_Handler() override {
    ++destroyed;
  }

  /*!
    \brief Count borrowed handler notifications and destruction
      independently.
    @verifies PPL-SPEC-000802
    @verifies PPL-SPEC-000804
    @verifies PPL-SPEC-000806
  */
  void
  act() const override {
    ++called;
  }
};

unsigned Counting_Handler::destroyed = 0;

/*!
  \brief Independent expected pending-node identity and borrowed attributes.
  @verifies PPL-SPEC-000807
  @verifies PPL-SPEC-000809
  @verifies PPL-SPEC-000811
*/
struct Event {
  Element* address;
  unsigned value;
  const W::Handler* handler;
  bool* flag;
};

/*!
  @verifies PPL-SPEC-000801
  @verifies PPL-SPEC-000806
  @verifies PPL-SPEC-000807
  @verifies PPL-SPEC-000808
  @verifies PPL-SPEC-000809
  @verifies PPL-SPEC-000810
  @verifies PPL-SPEC-000811
  @verifies PPL-SPEC-000812
  @verifies PPL-SPEC-000814
*/
bool
matches(List& list, const std::vector<Event>& expected) {
  if (!list.OK() || list.empty() != expected.empty()) {
    return false;
  }
  std::vector<Element*> actual;
  unsigned group = 0;
  for (auto it = list.begin(), end = list.end(); it != end; ++it) {
    const Element* item = &*it;
    auto found = std::find_if(expected.begin(), expected.end(),
                              [item](const Event& event) {
                                return event.address == item;
                              });
    if (found == expected.end() || item->deadline().value != found->value ||
        &item->handler() != found->handler ||
        &item->expired_flag() != found->flag) {
      return false;
    }
    const unsigned current = found->value / 4;
    if (!actual.empty() && current < group) {
      return false;
    }
    group = current;
    actual.push_back(&*it);
  }
  if (actual.size() != expected.size()) {
    return false;
  }
  auto reverse = list.end();
  for (auto at = actual.rbegin(); at != actual.rend(); ++at) {
    reverse--;
    if (&*reverse != *at) {
      return false;
    }
  }
  return reverse == list.begin();
}

/*!
  \brief Temporarily forbid allocation during pending-node reuse/failure
    checks.
  @verifies PPL-SPEC-000810
  @verifies PPL-SPEC-000814
*/
struct Allocation_Block {
  long old;

  /*!
    \brief Temporarily forbid allocation during pending-node reuse/failure
      checks.
    @verifies PPL-SPEC-000810
    @verifies PPL-SPEC-000814
  */
  Allocation_Block() : old(Test_Allocation::countdown) {
    Test_Allocation::countdown = 0;
  }

  /*!
    \brief Temporarily forbid allocation during pending-node reuse/failure
      checks.
    @verifies PPL-SPEC-000810
    @verifies PPL-SPEC-000814
  */
  ~Allocation_Block() {
    Test_Allocation::countdown = old;
  }
};

/*! @verifies PPL-SPEC-000802
    @verifies PPL-SPEC-000803
    @verifies PPL-SPEC-000804
    @verifies PPL-SPEC-000805 Checks independent threshold values, external
   reference identities, unchanged links and explicit caller-only
   notification.
*/
bool
direct_element_values_bindings_and_safe_linked_lifetime() {
  static_assert(!std::is_default_constructible<Deadline>::value);
  static_assert(std::is_nothrow_copy_constructible<Deadline>::value);
  static_assert(std::is_nothrow_copy_assignable<Deadline>::value);
  static_assert(std::is_nothrow_destructible<Deadline>::value);
  static_assert(
    std::is_same<decltype(std::declval<const Element&>().deadline()),
                 const Deadline&>::value);
  static_assert(
    std::is_same<decltype(std::declval<const Element&>().handler()),
                 const W::Handler&>::value);
  static_assert(
    std::is_same<decltype(std::declval<const Element&>().expired_flag()),
                 bool&>::value);
  const unsigned before = Deadline::live;
  unsigned calls1 = 0, calls2 = 0;
  Counting_Handler first(calls1), second(calls2);
  bool flag1 = true, flag2 = false;
  {
    I::EList<Element> owner;
    Deadline d(0);
    Element* element = new Element(d, first, flag1);
    owner.push_back(*element);
    const Element& constant = *element;
    if (!element->OK() || element->deadline().value != 0 ||
        &element->deadline() == &d || &constant.handler() != &first ||
        &constant.expired_flag() != &flag1 || !flag1 || flag2 || calls1 ||
        calls2) {
      return false;
    }
    const auto position = owner.begin();
    d.value = 23;
    element->assign(d, second, flag2);
    if (owner.begin() != position || element->deadline().value != 23 ||
        &element->handler() != &second ||
        &element->expired_flag() != &flag2 || !flag1 || flag2 || calls1 ||
        calls2) {
      return false;
    }
    const Deadline& self = element->deadline();
    element->assign(self, first, flag1);
    if (element->deadline().value != 23 || owner.begin() != position) {
      return false;
    }
    constant.handler().act();
    constant.expired_flag() = false;
    if (calls1 != 1 || calls2 || flag1 || flag2) {
      return false;
    }
  }
  return Deadline::live == before;
}

/*! @verifies PPL-SPEC-000801
    @verifies PPL-SPEC-000806
    @verifies PPL-SPEC-000807
    @verifies PPL-SPEC-000811 Checks all insertion permutations,
   equivalent-key multiplicity, typed borrowing and forward/backward event
   identities.
*/
bool
all_permutations_match_independent_equivalence_order() {
  const unsigned before = Deadline::live;
  unsigned calls = 0;
  Counting_Handler handler(calls);
  bool flags[6] = {true, false, true, false, true, false};
  const std::array<unsigned, 6> values{{0, 3, 1, 8, 5, 4}};
  std::array<unsigned, 6> order{{0, 1, 2, 3, 4, 5}};
  do {
    List list;
    std::vector<Event> expected;
    for (unsigned index : order) {
      Deadline d(values[index]);
      auto inserted = list.insert(d, handler, flags[index]);
      if (reinterpret_cast<std::uintptr_t>(&*inserted) % alignof(Element)) {
        return false;
      }
      expected.push_back(
        {&*inserted, values[index], &handler, &flags[index]});
      if (!matches(list, expected)) {
        return false;
      }
    }
    if (Deadline::live != before + 6 || calls || !flags[0] || flags[1] ||
        !flags[2] || flags[3] || !flags[4] || flags[5]) {
      return false;
    }
  } while (std::next_permutation(order.begin(), order.end()));
  {
    List first, second;
    const Deadline d(7);
    auto a = first.insert(d, handler, flags[0]);
    auto b = second.insert(d, handler, flags[1]);
    if (&*a == &*b) {
      return false;
    }
    first.erase(a);
    if (!first.empty() || second.empty() || &*second.begin() != &*b ||
        second.begin()->deadline().value != 7 || !first.OK() ||
        !second.OK()) {
      return false;
    }
  }
  return Deadline::live == before && calls == 0;
}

/*! @verifies PPL-SPEC-000808
    @verifies PPL-SPEC-000809
    @verifies PPL-SPEC-000810
    @verifies PPL-SPEC-000812 Checks active aliases, exact erase successors,
   retained pool ownership and allocation-free rebinding.
*/
bool
borrowed_threshold_insertions_erasure_and_reuse() {
  unsigned calls1 = 0, calls2 = 0;
  Counting_Handler first(calls1), second(calls2);
  bool flag1 = true, flag2 = false;
  const unsigned before = Deadline::live;
  for (unsigned erase_index = 0; erase_index != 5; ++erase_index) {
    List list;
    std::vector<Event> expected;
    for (unsigned value : {16U, 0U, 12U, 4U, 8U}) {
      const Deadline d(value);
      auto it = list.insert(d, first, flag1);
      expected.push_back({&*it, value, &first, &flag1});
    }
    auto selected = list.begin();
    for (unsigned i = 0; i < erase_index; ++i) {
      ++selected;
    }
    auto next = selected;
    ++next;
    Element* removed = &*selected;
    {
      Allocation_Block no_allocations;
      if (list.erase(selected) != next) {
        return false;
      }
    }
    expected.erase(std::remove_if(expected.begin(), expected.end(),
                                  [removed](const Event& event) {
                                    return event.address == removed;
                                  }),
                   expected.end());
    if (!matches(list, expected)) {
      return false;
    }
  }
  {
    List list;
    std::vector<Event> expected;
    for (unsigned value : {28U, 4U, 16U, 0U, 12U}) {
      const Deadline d(value);
      auto it = list.insert(d, first, flag1);
      expected.push_back({&*it, value, &first, &flag1});
    }
    auto original = list.begin();
    const Deadline& borrowed = original->deadline();
    auto alias = list.insert(borrowed, second, flag2);
    expected.push_back({&*alias, borrowed.value, &second, &flag2});
    if (!matches(list, expected) || &alias->deadline() == &borrowed) {
      return false;
    }
    for (unsigned position = 0; position != 3; ++position) {
      auto selected = list.begin();
      for (unsigned step = 0; step < position; ++step) {
        ++selected;
      }
      auto next = selected;
      ++next;
      Element* address = &*selected;
      {
        Allocation_Block no_allocations;
        if (list.erase(selected) != next) {
          return false;
        }
      }
      expected.erase(std::remove_if(expected.begin(), expected.end(),
                                    [address](const Event& event) {
                                      return event.address == address;
                                    }),
                     expected.end());
      if (!matches(list, expected) || Deadline::live != before + 6) {
        return false;
      }
    }
    // A source stays active while an independent pooled node is rebound.
    auto source = list.begin();
    const unsigned value = source->deadline().value;
    Element* reused = nullptr;
    {
      Allocation_Block no_allocations;
      auto it = list.insert(source->deadline(), second, flag2);
      reused = &*it;
    }
    expected.push_back({reused, value, &second, &flag2});
    if (!matches(list, expected) || source->deadline().value != value) {
      return false;
    }
    while (!list.empty()) {
      list.erase(list.begin());
    }
    if (!list.OK() || list.begin() != list.end() ||
        Deadline::live != before + 6) {
      return false;
    }
    const Deadline new_deadline(55);
    for (unsigned i = 0; i != 6; ++i) {
      Allocation_Block no_allocations;
      list.insert(new_deadline, first, flag1);
    }
    if (Deadline::live != before + 7 || calls1 || calls2 || !flag1 || flag2) {
      return false;
    }
  }
  return Deadline::live == before;
}

/*! @verifies PPL-SPEC-000805
    @verifies PPL-SPEC-000806
    @verifies PPL-SPEC-000810
    @verifies PPL-SPEC-000813 Checks inactive bindings are neither invoked nor
   dereferenced after their external objects end.
*/
bool
pooled_bindings_may_outlive_external_objects_without_access() {
  const unsigned before = Deadline::live;
  const unsigned handlers_before = Counting_Handler::destroyed;
  unsigned old_calls = 0, new_calls = 0;
  bool new_flag = false;
  Counting_Handler replacement(new_calls);
  {
    List list;
    const void* old_address;
    {
      bool old_flag = true;
      Counting_Handler temporary(old_calls);
      const Deadline d(7);
      auto it = list.insert(d, temporary, old_flag);
      old_address = &*it;
      list.erase(it);
      if (!old_flag || old_calls ||
          Counting_Handler::destroyed != handlers_before) {
        return false;
      }
    }
    if (!list.OK() || !list.empty() ||
        Counting_Handler::destroyed != handlers_before + 1) {
      return false;
    }
    const Deadline d(9);
    {
      Allocation_Block no_allocations;
      auto active = list.insert(d, replacement, new_flag);
      if (&*active != old_address || &active->handler() != &replacement ||
          &active->expired_flag() != &new_flag) {
        return false;
      }
    }
  }
  return Deadline::live == before && old_calls == 0 && new_calls == 0 &&
         !new_flag && Counting_Handler::destroyed == handlers_before + 1;
}

/*! @verifies PPL-SPEC-000803
    @verifies PPL-SPEC-000813 Checks order diagnostics on safely linked rings,
   restoration and unsorted free-node acceptance.
*/
bool
ordered_checker_detects_each_broken_adjacency_and_repair() {
  unsigned calls = 0;
  Counting_Handler handler(calls);
  bool flag = false;
  List list;
  const Deadline zero(0), middle(12), last(24), high(40);
  std::array<List::iterator, 3> positions{{list.insert(zero, handler, flag),
                                           list.insert(middle, handler, flag),
                                           list.insert(last, handler, flag)}};
  for (unsigned changed = 0; changed != 3; ++changed) {
    const unsigned value = positions[changed]->deadline().value;
    positions[changed]->assign(changed == 2 ? zero : high, handler, flag);
    bool accepted;
    {
      std::ostringstream diagnostic;
      auto* saved = std::cerr.rdbuf(diagnostic.rdbuf());
      accepted = list.OK();
      std::cerr.rdbuf(saved);
    }
    const Deadline restore(value);
    positions[changed]->assign(restore, handler, flag);
    if (accepted || !list.OK()) {
      return false;
    }
  }
  list.erase(positions[1]);
  list.erase(positions[2]);
  list.erase(positions[0]);
  return list.empty() && list.OK() && calls == 0 && !flag;
}

/*! @verifies PPL-SPEC-000806
    @verifies PPL-SPEC-000814 Checks empty/populated allocation failure
   preserves all existing events and permits retry and pool reuse.
*/
bool
new_node_allocation_failure_preserves_queue_and_retry() {
  const unsigned before = Deadline::live;
  unsigned calls = 0;
  Counting_Handler handler(calls);
  bool flag = true;
  for (unsigned count : {0U, 1U, 4U}) {
    List list;
    std::vector<Event> expected;
    for (unsigned i = 0; i < count; ++i) {
      const Deadline d(4 * i);
      auto it = list.insert(d, handler, flag);
      expected.push_back({&*it, 4 * i, &handler, &flag});
    }
    const Deadline deadline(9);
    const unsigned live = Deadline::live;
    const long allocations = Test_Allocation::outstanding;
    bool caught = false;
    {
      Allocation_Block no_allocations;
      try {
        list.insert(deadline, handler, flag);
      } catch (const std::bad_alloc&) {
        caught = true;
      }
    }
    if (!caught || Deadline::live != live ||
        Test_Allocation::outstanding != allocations ||
        !matches(list, expected) || calls || !flag) {
      return false;
    }
    auto retry = list.insert(deadline, handler, flag);
    expected.push_back({&*retry, 9, &handler, &flag});
    if (!matches(list, expected)) {
      return false;
    }
    list.erase(retry);
    {
      Allocation_Block no_allocations;
      list.insert(deadline, handler, flag);
    }
  }
  return Deadline::live == before && calls == 0 && flag;
}

/*!
  \brief Run the pendinglistspec1 contract controls and report their outcome.
  @verifies PPL-SPEC-000801
  @verifies PPL-SPEC-000802
  @verifies PPL-SPEC-000803
  @verifies PPL-SPEC-000804
  @verifies PPL-SPEC-000805
  @verifies PPL-SPEC-000806
  @verifies PPL-SPEC-000807
  @verifies PPL-SPEC-000808
  @verifies PPL-SPEC-000809
  @verifies PPL-SPEC-000810
  @verifies PPL-SPEC-000811
  @verifies PPL-SPEC-000812
  @verifies PPL-SPEC-000813
  @verifies PPL-SPEC-000814
*/
struct Test {
  const char* name;
  bool (*run)();
};
} // namespace

/*!
  \brief Run the pendinglistspec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000801
  @verifies PPL-SPEC-000802
  @verifies PPL-SPEC-000803
  @verifies PPL-SPEC-000804
  @verifies PPL-SPEC-000805
  @verifies PPL-SPEC-000806
  @verifies PPL-SPEC-000807
  @verifies PPL-SPEC-000808
  @verifies PPL-SPEC-000809
  @verifies PPL-SPEC-000810
  @verifies PPL-SPEC-000811
  @verifies PPL-SPEC-000812
  @verifies PPL-SPEC-000813
  @verifies PPL-SPEC-000814
*/
int
main() {
  const Test tests[] = {
    {"direct_element_values_bindings_and_safe_linked_lifetime",
     direct_element_values_bindings_and_safe_linked_lifetime},
    {"all_permutations_match_independent_equivalence_order",
     all_permutations_match_independent_equivalence_order},
    {"borrowed_threshold_insertions_erasure_and_reuse",
     borrowed_threshold_insertions_erasure_and_reuse},
    {"pooled_bindings_may_outlive_external_objects_without_access",
     pooled_bindings_may_outlive_external_objects_without_access},
    {"ordered_checker_detects_each_broken_adjacency_and_repair",
     ordered_checker_detects_each_broken_adjacency_and_repair},
    {"new_node_allocation_failure_preserves_queue_and_retry",
     new_node_allocation_failure_preserves_queue_and_retry}};
  bool success = true;
  for (const Test& test : tests) {
    bool good = false;
    try {
      good = test.run();
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    }
    std::cout << (good ? "PASS: " : "FAIL: ") << test.name << '\n';
    success = good && success;
  }
  return success ? 0 : 1;
}
