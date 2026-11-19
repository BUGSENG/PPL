/* Internal indirect sorting and paired ownership contracts.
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
#include "assertions.hh"
#include "swapping_sort_templates.hh"
#include "throw_on_allocation.hh"
#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>
#include <set>
#include <type_traits>
#include <utility>
#include <vector>

using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::Implementation;

namespace {

/*!
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
struct Token {
  int key = 0;
  std::unique_ptr<unsigned> owner{new unsigned(0)};
  /*! \brief
    Create a zero-key token with its own sentinel allocation.

    Copy and move construction are deliberately unavailable so sorting must
    use the supported swapping operations.

    @verifies PPL-SPEC-000535
    @verifies PPL-SPEC-000536
  */
  Token() = default;
  /*! \brief
    Disable copying so the sorting fixture cannot fall back to copy
    construction.

    @verifies PPL-SPEC-000535
    @verifies PPL-SPEC-000536
  */
  Token(const Token&) = delete;
  /*!
    @verifies PPL-SPEC-000535
    @verifies PPL-SPEC-000536
  */
  Token&
  operator=(const Token&) = delete;
  /*! \brief
    Disable moving so the sorting fixture must use its supported swapping
    operation.

    @verifies PPL-SPEC-000535
    @verifies PPL-SPEC-000536
  */
  Token(Token&&) = delete;
  /*!
    @verifies PPL-SPEC-000535
    @verifies PPL-SPEC-000536
  */
  Token&
  operator=(Token&&) = delete;

  /*! \brief
    Compare the keys of two sorting tokens.

    \return
    True when the keys agree, independently of the owned sentinels.

    \param other
    Token whose key is compared.

    @verifies PPL-SPEC-000535
    @verifies PPL-SPEC-000536
  */
  bool
  operator==(const Token& other) const {
    return key == other.key;
  }
};

static_assert(!std::is_copy_constructible<Token>::value &&
              !std::is_move_constructible<Token>::value);

/*!
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
void
swap(Token& left, Token& right) noexcept {
  std::swap(left.key, right.key);
  left.owner.swap(right.owner);
}

/*!
  @verifies PPL-SPEC-000533
  @verifies PPL-SPEC-000534
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
using Tokens = std::vector<Token>;
/*!
  @verifies PPL-SPEC-000533
  @verifies PPL-SPEC-000534
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
using Pairs = std::vector<std::pair<int, unsigned>>;

/*!
  @verifies PPL-SPEC-000533
  @verifies PPL-SPEC-000534
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
Pairs
snapshot(const Tokens& values) {
  Pairs result;
  for (const Token& value : values) {
    result.emplace_back(value.key, *value.owner);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000533
  @verifies PPL-SPEC-000534
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
std::vector<const void*>
owners(const Tokens& values) {
  std::vector<const void*> result;
  for (const Token& value : values) {
    result.push_back(value.owner.get());
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000533
  @verifies PPL-SPEC-000534
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
void
fill(Tokens& values, unsigned seed = 0, unsigned classes = 7) {
  for (unsigned i = 0; i < values.size(); ++i) {
    values[i].key = int((i * 17 + seed * 13) % classes) - 2;
    *values[i].owner = i;
  }
}

/*!
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
template <typename T>
struct Window {
  using size_type = std::size_t;
  std::vector<T>& values;
  std::size_t base;

  /*!
    @verifies PPL-SPEC-000535
    @verifies PPL-SPEC-000536
  */
  T&
  operator[](std::size_t i) {
    return values[base + i];
  }

  /*!
    @verifies PPL-SPEC-000535
    @verifies PPL-SPEC-000536
  */
  const T&
  operator[](std::size_t i) const {
    return values[base + i];
  }
};

/*!
  @verifies PPL-SPEC-000536
*/
struct Stop {
  unsigned cause;
};

/*!
  @verifies PPL-SPEC-000536
*/
struct Abandon_Request : Throwable {
  /*! \brief
    Interrupt the sorting operation by throwing the Stop{7} sentinel.

    @verifies PPL-SPEC-000536
  */
  void
  throw_me() const override {
    throw Stop{7};
  }
};

/*!
  @verifies PPL-SPEC-000536
*/
struct Request_Guard {
  const Throwable* previous = abandon_expensive_computations;

  /*! \brief
    Restore the pending abandonment request saved before the cancellation
    test.

    @verifies PPL-SPEC-000536
  */
  ~Request_Guard() {
    abandon_expensive_computations = previous;
  }
};

/*!
  @verifies PPL-SPEC-000536
*/
struct Counts {
  unsigned ordering = 0, unique = 0, throw_ordering = 0, throw_unique = 0,
           request_after = 0;
  const Throwable* request = nullptr;
};

/*!
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
struct Key_Less {
  Counts* counts = nullptr;

  /*!
    @verifies PPL-SPEC-000535
    @verifies PPL-SPEC-000536
  */
  bool
  operator()(const Token& x, const Token& y) const {
    if (counts) {
      ++counts->ordering;
      if (counts->ordering == counts->throw_ordering) {
        throw Stop{1};
      }
      if (counts->ordering == counts->request_after) {
        abandon_expensive_computations = counts->request;
      }
    }
    return x.key < y.key;
  }
};

/*!
  \brief Instrumented comparison for borrowed offset-adapter checks.
  @verifies PPL-SPEC-000531
  @verifies PPL-SPEC-000532
*/
struct Integer_Order {
  bool reverse = false;

  /*!
    \brief Instrumented comparison for borrowed offset-adapter checks.
    \param x First source value in the independent comparison.
    \param y Second source value in the independent comparison.
    \return Whether the observation satisfies the independent expected
      result.
    @verifies PPL-SPEC-000531
    @verifies PPL-SPEC-000532
  */
  bool
  operator()(int x, int y) const {
    return reverse ? x > y : x < y;
  }
};

/*! @verifies PPL-SPEC-000531 Checks default/offset comparisons, comparator
   copying and current borrowed values.
    @verifies PPL-SPEC-000532 Checks exact offset equality, adapter copies and
   owner mutation.
*/
bool
borrowed_comparison_adapters() {
  std::vector<int> values{99, 6, 4, 4, 1, 88};
  const auto original = values;
  Indirect_Sort_Compare<std::vector<int>, std::less<int>> ordinary(values);
  if (!ordinary(2, 1) || ordinary(1, 2) || ordinary(2, 3) ||
      values != original) {
    return false;
  }
  Integer_Order supplied{true};
  Indirect_Sort_Compare<std::vector<int>, Integer_Order> reverse(values, 1,
                                                                 supplied);
  supplied.reverse = false;
  const auto reverse_copy = reverse;
  if (!reverse(0, 1) || !reverse_copy(0, 1) || reverse(1, 0) ||
      values != original) {
    return false;
  }
  Indirect_Unique_Compare<std::vector<int>> equal_default(values),
    equal_offset(values, 1);
  const auto equal_copy = equal_offset;
  if (!equal_default(2, 3) || !equal_offset(1, 2) || !equal_copy(1, 2) ||
      equal_offset(0, 1) || values != original) {
    return false;
  }
  values[2] = 7;
  return !reverse(0, 1) && reverse_copy(1, 0) && !equal_offset(1, 2) &&
         !equal_copy(1, 2) && ordinary(1, 2) && values[0] == 99 &&
         values[5] == 88;
}

/*! @verifies PPL-SPEC-000533 Checks ADL swaps of noncopyable owners, offsets,
   aliases and scalar fallback.
    @verifies PPL-SPEC-000534 Checks paired records, copied adapters and
   aliased-container sequential swaps.
*/
bool
indexed_ownership_exchanges() {
  Tokens values(6);
  fill(values);
  auto expected = snapshot(values);
  const auto addresses = owners(values);
  Indirect_Swapper<Tokens> exchange(values, 1);
  const auto copied = exchange;
  exchange(0, 3);
  std::swap(expected[1], expected[4]);
  copied(1, 1);
  if (snapshot(values) != expected) {
    return false;
  }
  for (const Token& value : values) {
    if (value.owner.get() != addresses[*value.owner]) {
      return false;
    }
  }
  std::vector<unsigned> payload(values.size());
  for (std::size_t i = 0; i < values.size(); ++i) {
    payload[i] = *values[i].owner * 37 + 11;
  }
  Indirect_Swapper2<Tokens, std::vector<unsigned>> paired(values, payload);
  const auto paired_copy = paired;
  paired(0, 5);
  std::swap(expected[0], expected[5]);
  paired_copy(2, 2);
  if (snapshot(values) != expected) {
    return false;
  }
  for (std::size_t i = 0; i < values.size(); ++i) {
    if (payload[i] != *values[i].owner * 37 + 11 ||
        values[i].owner.get() != addresses[*values[i].owner]) {
      return false;
    }
  }
  std::vector<int> integers{1, 2, 3, 4};
  Indirect_Swapper<std::vector<int>> standard(integers);
  standard(0, 3);
  if (integers != std::vector<int>({4, 2, 3, 1})) {
    return false;
  }
  Indirect_Swapper2<std::vector<int>, std::vector<int>> alias(integers,
                                                              integers);
  alias(0, 2);
  alias(1, 1);
  return integers == std::vector<int>({4, 2, 3, 1});
}

/*!
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
bool
paired_permutation(const Tokens& values, const std::vector<unsigned>& payload,
                   const Pairs& original,
                   const std::vector<const void*>& addresses,
                   std::size_t base, std::size_t count) {
  if (values.size() != original.size() || payload.size() != values.size()) {
    return false;
  }
  for (std::size_t i = 0; i < values.size(); ++i) {
    const unsigned identity = *values[i].owner;
    if (identity >= addresses.size() ||
        values[i].owner.get() != addresses[identity] ||
        payload[i] != identity * 37 + 11) {
      return false;
    }
    if ((i < base || i >= base + count) &&
        std::make_pair(values[i].key, identity) != original[i]) {
      return false;
    }
  }
  Pairs expected(original.begin() + base, original.begin() + base + count),
    actual;
  for (std::size_t i = base; i < base + count; ++i) {
    actual.emplace_back(values[i].key, *values[i].owner);
  }
  std::sort(expected.begin(), expected.end());
  std::sort(actual.begin(), actual.end());
  return expected == actual;
}

/*!
  @verifies PPL-SPEC-000535
*/
bool
sort_case(const std::vector<int>& keys) {
  const std::size_t count = keys.size(), base = 2;
  Tokens values(count + 4);
  fill(values, 3, 11);
  for (std::size_t i = 0; i < count; ++i) {
    values[base + i].key = keys[i];
  }
  const Pairs original = snapshot(values);
  const auto addresses = owners(values);
  std::vector<unsigned> payload(values.size());
  for (std::size_t i = 0; i < values.size(); ++i) {
    payload[i] = *values[i].owner * 37 + 11;
  }
  Window<Token> view{values, base};
  Window<unsigned> data{payload, base};
  const std::set<int> distinct(keys.begin(), keys.end());
  const std::size_t duplicates = indirect_sort_and_unique(
    count, Indirect_Sort_Compare<Window<Token>, Key_Less>(view),
    Indirect_Unique_Compare<Window<Token>>(view),
    Indirect_Swapper2<Window<Token>, Window<unsigned>>(view, data));
  if (duplicates != count - distinct.size() ||
      !paired_permutation(values, payload, original, addresses, base,
                          count)) {
    return false;
  }
  std::size_t index = base;
  for (int key : distinct) {
    if (values[index++].key != key) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000535 Checks exact distinct prefixes, duplicate
 * counts, complete permutations and paired guards.
 */
bool
exhaustive_distinct_prefixes_and_associations() {
  for (unsigned count = 2; count != 8; ++count) {
    unsigned combinations = 1;
    for (unsigned i = 0; i < count; ++i) {
      combinations *= 3;
    }
    for (unsigned code = 0; code < combinations; ++code) {
      unsigned remaining = code;
      std::vector<int> keys(count);
      for (int& key : keys) {
        key = int(remaining % 3) - 1;
        remaining /= 3;
      }
      if (!sort_case(keys)) {
        return false;
      }
    }
  }
  for (unsigned seed = 0; seed != 9; ++seed) {
    std::vector<int> keys(2051);
    for (unsigned i = 0; i < keys.size(); ++i) {
      keys[i] = int((i * 811 + seed * 17) % 401) - 200;
    }
    if (!sort_case(keys)) {
      return false;
    }
  }
  // This case instantiates the direct nonzero-base swap adapter in the
  // algorithm, as distinct from the paired container-window adapter above.
  Tokens values(9);
  fill(values, 4, 5);
  const auto before = snapshot(values);
  const auto addresses = owners(values);
  const std::size_t duplicates = indirect_sort_and_unique(
    std::size_t(5), Indirect_Sort_Compare<Tokens, Key_Less>(values, 2),
    Indirect_Unique_Compare<Tokens>(values, 2),
    Indirect_Swapper<Tokens>(values, 2));
  std::set<int> distinct;
  for (std::size_t i = 2; i != 7; ++i) {
    distinct.insert(before[i].first);
  }
  if (duplicates != 5 - distinct.size()) {
    return false;
  }
  std::size_t index = 2;
  for (int key : distinct) {
    if (values[index++].key != key) {
      return false;
    }
  }
  for (std::size_t i = 0; i < values.size(); ++i) {
    if (values[i].owner.get() != addresses[*values[i].owner] ||
        ((i < 2 || i >= 7) &&
         std::make_pair(values[i].key, *values[i].owner) != before[i])) {
      return false;
    }
  }
  Pairs old_window(before.begin() + 2, before.begin() + 7), new_window;
  for (std::size_t i = 2; i != 7; ++i) {
    new_window.emplace_back(values[i].key, *values[i].owner);
  }
  std::sort(old_window.begin(), old_window.end());
  std::sort(new_window.begin(), new_window.end());
  return old_window == new_window;
}

/*!
  @verifies PPL-SPEC-000536
*/
struct Throwing_Unique {
  Window<Token>& values;
  Counts& counts;

  /*! \brief
    Compare indexed values and inject the selected uniqueness failure.

    Count the invocation and test failure before comparing the values.

    \return
    True when values[i] equals values[j].

    \param i
    Position of the first value.

    \param j
    Position of the second value.

    \exception Stop
    The uniqueness-call count reaches the configured failure point.

    @verifies PPL-SPEC-000536
  */
  bool
  operator()(std::size_t i, std::size_t j) const {
    if (++counts.unique == counts.throw_unique) {
      throw Stop{2};
    }
    return values[i] == values[j];
  }
};

/*!
  @verifies PPL-SPEC-000536
*/
template <typename Unique>
std::size_t
run_paired(Tokens& values, std::vector<unsigned>& payload, Counts& counts,
           Unique unique) {
  Window<Token> view{values, 2};
  Window<unsigned> data{payload, 2};
  return indirect_sort_and_unique(
    values.size() - 4,
    Indirect_Sort_Compare<Window<Token>, Key_Less>(view, 0,
                                                   Key_Less{&counts}),
    unique, Indirect_Swapper2<Window<Token>, Window<unsigned>>(view, data));
}

/*! @verifies PPL-SPEC-000536 Checks index-storage and comparator failures
 * release temporaries before mutation.
 */
bool
allocation_and_ordering_failures() {
  Tokens values(68);
  fill(values, 5, 13);
  const auto before = snapshot(values);
  const auto addresses = owners(values);
  std::vector<unsigned> payload(values.size());
  for (std::size_t i = 0; i < values.size(); ++i) {
    payload[i] = *values[i].owner * 37 + 11;
  }
  const auto payload_before = payload;
  const long baseline = Test_Allocation::observed_outstanding();
  Window<Token> view{values, 2};
  Counts counts;
  bool caught = false;
  Test_Allocation::countdown = 0;
  try {
    run_paired(values, payload, counts,
               Indirect_Unique_Compare<Window<Token>>(view));
  } catch (const std::bad_alloc&) {
    caught = true;
  } catch (...) {
    Test_Allocation::countdown = -1;
    throw;
  }
  const long remaining = Test_Allocation::observed_countdown();
  Test_Allocation::countdown = -1;
  if (!caught || remaining != -1 ||
      Test_Allocation::observed_outstanding() != baseline ||
      snapshot(values) != before || payload != payload_before ||
      counts.ordering != 0) {
    return false;
  }
  for (unsigned stop : {1U, 5U, 17U}) {
    counts = Counts{};
    counts.throw_ordering = stop;
    caught = false;
    try {
      run_paired(values, payload, counts,
                 Indirect_Unique_Compare<Window<Token>>(view));
    } catch (const Stop& failure) {
      caught = failure.cause == 1;
    }
    if (!caught || counts.ordering != stop ||
        Test_Allocation::observed_outstanding() != baseline ||
        snapshot(values) != before || payload != payload_before ||
        !paired_permutation(values, payload, before, addresses, 2, 64)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000536 Checks cooperative requests at entry, comparison
 * checkpoints and final pre-mutation check.
 */
bool
cooperative_interruption_preserves_records() {
  Abandon_Request request;
  Request_Guard restore;
  if (restore.previous != nullptr) {
    return false;
  }
  for (unsigned scenario = 0; scenario != 3; ++scenario) {
    const std::size_t count = scenario == 1 ? 4096 : 3;
    Tokens values(count + 4);
    fill(values, 9, 73);
    const auto before = snapshot(values);
    const auto addresses = owners(values);
    std::vector<unsigned> payload(values.size());
    for (std::size_t i = 0; i < values.size(); ++i) {
      payload[i] = *values[i].owner * 37 + 11;
    }
    const auto payload_before = payload;
    const long baseline = Test_Allocation::observed_outstanding();
    Counts counts;
    counts.request = &request;
    if (scenario == 0) {
      abandon_expensive_computations = &request;
    } else {
      counts.request_after = 1;
    }
    Window<Token> view{values, 2};
    bool caught = false;
    try {
      run_paired(values, payload, counts,
                 Indirect_Unique_Compare<Window<Token>>(view));
    } catch (const Stop& failure) {
      caught = failure.cause == 7;
    }
    const Throwable* retained = abandon_expensive_computations;
    abandon_expensive_computations = nullptr;
    if (!caught || retained != &request ||
        Test_Allocation::observed_outstanding() != baseline ||
        snapshot(values) != before || payload != payload_before ||
        !paired_permutation(values, payload, before, addresses, 2, count)) {
      return false;
    }
    if (scenario == 0 && counts.ordering != 0) {
      return false;
    }
    if (scenario == 1 && (counts.ordering == 0 || counts.ordering > 1024)) {
      return false;
    }
    if (scenario == 2 && (counts.ordering == 0 || counts.ordering >= 1024)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000536 Checks uniqueness exceptions preserve sorted
 * complete owned permutations and paired records.
 */
bool
uniqueness_failure_preserves_ownership_and_associations() {
  for (unsigned stop : {1U, 3U}) {
    Tokens values(68);
    fill(values, 3, 11);
    const auto before = snapshot(values);
    const auto addresses = owners(values);
    std::vector<unsigned> payload(values.size());
    for (std::size_t i = 0; i < values.size(); ++i) {
      payload[i] = *values[i].owner * 37 + 11;
    }
    const long baseline = Test_Allocation::observed_outstanding();
    Counts counts;
    counts.throw_unique = stop;
    Window<Token> view{values, 2};
    bool caught = false;
    try {
      run_paired(values, payload, counts, Throwing_Unique{view, counts});
    } catch (const Stop& failure) {
      caught = failure.cause == 2;
    }
    if (!caught || counts.unique != stop ||
        Test_Allocation::observed_outstanding() != baseline ||
        !paired_permutation(values, payload, before, addresses, 2, 64)) {
      return false;
    }
    for (std::size_t i = 3; i < 66; ++i) {
      if (values[i].key < values[i - 1].key) {
        return false;
      }
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the swappingsortspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000531
  @verifies PPL-SPEC-000532
  @verifies PPL-SPEC-000533
  @verifies PPL-SPEC-000534
  @verifies PPL-SPEC-000535
  @verifies PPL-SPEC-000536
*/
int
main() {
  struct Case {
    const char* name;
    bool (*run)();
  };

  const Case cases[] = {
    {"borrowed adapters", borrowed_comparison_adapters},
    {"indexed exchanges", indexed_ownership_exchanges},
    {"distinct prefixes/associations",
     exhaustive_distinct_prefixes_and_associations},
    {"allocation/comparator failures", allocation_and_ordering_failures},
    {"cooperative interruption", cooperative_interruption_preserves_records},
    {"uniqueness failure",
     uniqueness_failure_preserves_ownership_and_associations}};
  for (const Case& test : cases) {
    if (!test.run()) {
      std::cerr << test.name << " failed.\n";
      return 1;
    }
  }
  return 0;
}
