/* Test Partial_Function recovery after allocation failures.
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
#include "throw_on_allocation.hh"
#include <array>
#include <limits>
#include <optional>
#include <utility>

namespace {

/*! \brief A pair in the reference map.
  @satisfies PPL-SPEC-001738 Stores the expected source and image coordinates.
*/
struct Mapping {
  dimension_type source;
  dimension_type image;
};

/*! \brief
  Enables allocation failure for the operation under test. Independent
  observations run after the countdown has been disabled.
  @satisfies PPL-SPEC-001738 Scopes the fault-injection countdown.
*/
class Allocation_Failure {
public:
  /*! \brief Sets the allocation-failure countdown.
    @satisfies PPL-SPEC-001738 Sets the requested countdown at scope entry.
  */
  explicit Allocation_Failure(long allocation) {
    Test_Allocation::countdown = allocation;
  }

  /*! \brief
    Disables the allocation-failure countdown when the test scope ends.
    @satisfies PPL-SPEC-001738 Disables injection when the scope ends.
  */
  ~Allocation_Failure() {
    Test_Allocation::countdown = -1;
  }
};

/*! \brief Builds a test map from the reference pairs.
  @satisfies PPL-SPEC-001738 Inserts each source-image pair in input order.
*/
template <std::size_t N>
void
populate(Partial_Function& map, const std::array<Mapping, N>& expected) {
  for (const Mapping& pair : expected) {
    map.insert(pair.source, pair.image);
  }
}

/*!
  @verifies PPL-SPEC-000007
  @verifies PPL-SPEC-000009
*/
template <std::size_t N>
bool
matches(const Partial_Function& map, const std::array<Mapping, N>& expected,
        dimension_type last_observed_source = 0) {
  if (map.has_empty_codomain() != (N == 0)) {
    return false;
  }
  dimension_type maximum = 0;
  dimension_type last_source = last_observed_source;
  for (const Mapping& pair : expected) {
    if (pair.image > maximum) {
      maximum = pair.image;
    }
    if (pair.source > last_source) {
      last_source = pair.source;
    }
  }
  if (N != 0) {
    if (map.max_in_codomain() != maximum) {
      return false;
    }
  } else {
    try {
      (void)map.max_in_codomain();
      return false;
    } catch (const std::runtime_error&) {
    }
  }
  for (dimension_type index = 0; index != last_source + 3; ++index) {
    bool defined = false;
    dimension_type image = 47;
    for (const Mapping& pair : expected) {
      if (pair.source == index) {
        defined = true;
        image = pair.image;
      }
    }
    dimension_type output = 47;
    if (map.maps(index, output) != defined || output != image) {
      return false;
    }
  }
  dimension_type output = 71;
  return !map.maps(not_a_dimension(), output) && output == 71;
}

/*!
  @verifies PPL-SPEC-000007
*/
template <std::size_t N>
dimension_type
last_source(const std::array<Mapping, N>& pairs) {
  dimension_type result = 0;
  for (const Mapping& pair : pairs) {
    if (pair.source > result) {
      result = pair.source;
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000003
*/
template <std::size_t N>
bool
insertion_failures_preserve_and_retry(const std::array<Mapping, N>& before,
                                      const Mapping added,
                                      const bool requires_allocation) {
  std::array<Mapping, N + 1> after;
  for (std::size_t i = 0; i != N; ++i) {
    after[i] = before[i];
  }
  after[N] = added;
  unsigned failures = 0;
  for (long allocation = 0; allocation != 64; ++allocation) {
    Partial_Function map;
    populate(map, before);
    if (!matches(map, before, added.source)) {
      return false;
    }
    bool caught = false;
    {
      Allocation_Failure fail(allocation);
      try {
        map.insert(added.source, added.image);
      } catch (const std::bad_alloc&) {
        caught = true;
      }
    }
    if (!caught) {
      return matches(map, after) && (!requires_allocation || failures != 0);
    }
    ++failures;
    if (!matches(map, before, added.source)) {
      return false;
    }
    map.insert(added.source, added.image);
    if (!matches(map, after)) {
      return false;
    }
  }
  return false;
}

/*! \brief
  Checks empty-map insertion failure, preserved queries and successful retry.

  @verifies PPL-SPEC-000002 Checks the constructed empty map before insertion.
  @verifies PPL-SPEC-000003 Checks preservation after failed first insertion.
  @verifies PPL-SPEC-000004 Checks absent lookups after insertion failure.
  @verifies PPL-SPEC-000005 Checks empty reporting after insertion failure.
  @verifies PPL-SPEC-000006 Checks the empty maximum exception after failure.
*/
bool
failed_first_insertions_preserve_the_empty_map() {
  return insertion_failures_preserve_and_retry(std::array<Mapping, 0>{},
                                               Mapping{63, 7}, true);
}

/*! \brief
  Checks allocation failure while extending a nonempty sparse map.

  @verifies PPL-SPEC-000003 Checks preserved pairs and maximum after failure.
  @verifies PPL-SPEC-000004 Checks mapped and absent lookups after failure.
  @verifies PPL-SPEC-000005 Checks nonempty reporting after insertion failure.
  @verifies PPL-SPEC-000006 Checks the preserved maximum after failure.
*/
bool
failed_growing_insertions_preserve_the_existing_map() {
  const std::array<Mapping, 2> before = {{{0, 55}, {63, 4}}};
  return insertion_failures_preserve_and_retry(before, Mapping{512, 1}, true);
}

/*! \brief
  Checks capacity rejection, preserved queries and subsequent insertion.

  @verifies PPL-SPEC-000003 Checks length-error preservation and map reuse.
  @verifies PPL-SPEC-000004 Checks the rejected source remains absent.
  @verifies PPL-SPEC-000005 Checks nonempty reporting after capacity
  rejection.
  @verifies PPL-SPEC-000006 Checks the preserved maximum after rejection.
*/
bool
capacity_rejection_preserves_and_reuses_the_map() {
  const std::array<Mapping, 2> before = {{{0, 55}, {63, 4}}};
  Partial_Function map;
  populate(map, before);
  const dimension_type rejected_source = not_a_dimension() - 1;
  bool caught = false;
  try {
    // The requested extent exceeds vector::max_size(), rejecting allocation.
    map.insert(rejected_source, 1);
  } catch (const std::length_error&) {
    caught = true;
  }
  dimension_type output = 71;
  if (!caught || !matches(map, before) || map.maps(rejected_source, output) ||
      output != 71) {
    return false;
  }
  map.insert(31, 1);
  const std::array<Mapping, 3> after = {{{0, 55}, {63, 4}, {31, 1}}};
  return matches(map, after);
}

/*! \brief
  Checks insertion into an existing hole without vector growth.

  @verifies PPL-SPEC-000003 Checks preserved state and retry within the
  extent.
*/
bool
insertions_into_existing_holes_preserve_the_existing_map() {
  const std::array<Mapping, 2> before = {{{0, 55}, {63, 4}}};
  // A release build need not allocate for insertion into a vector hole.
  return insertion_failures_preserve_and_retry(before, Mapping{31, 1}, false);
}

/*! \brief
  Checks source preservation and retry at each copy-construction allocation.

  @verifies PPL-SPEC-000007 Checks failed copies preserve their source.
*/
bool
failed_copy_construction_preserves_the_source() {
  const std::array<Mapping, 3> expected = {{{3, 5}, {7, 0}, {63, 17}}};
  Partial_Function source;
  populate(source, expected);
  unsigned failures = 0;
  for (long allocation = 0; allocation != 64; ++allocation) {
    std::optional<Partial_Function> copy;
    bool caught = false;
    {
      Allocation_Failure fail(allocation);
      try {
        copy.emplace(source);
      } catch (const std::bad_alloc&) {
        caught = true;
      }
    }
    if (!matches(source, expected)) {
      return false;
    }
    if (!caught) {
      return failures != 0 && copy.has_value() && matches(*copy, expected);
    }
    ++failures;
    if (copy.has_value()) {
      return false;
    }
    copy.emplace(source);
    if (!matches(*copy, expected) || !matches(source, expected)) {
      return false;
    }
  }
  return false;
}

/*! \brief
  Checks source and target preservation at each copy-assignment allocation.

  @verifies PPL-SPEC-000007 Checks strong assignment failure and successful
  retry.
*/
bool
failed_copy_assignment_preserves_both_maps() {
  const std::array<Mapping, 3> expected = {{{3, 5}, {7, 0}, {63, 17}}};
  const std::array<Mapping, 1> old_target = {{{0, 4}}};
  Partial_Function source;
  populate(source, expected);
  unsigned failures = 0;
  for (long allocation = 0; allocation != 64; ++allocation) {
    Partial_Function target;
    populate(target, old_target);
    Partial_Function* returned = nullptr;
    bool caught = false;
    {
      Allocation_Failure fail(allocation);
      try {
        returned = &(target = source);
      } catch (const std::bad_alloc&) {
        caught = true;
      }
    }
    if (!matches(source, expected, last_source(old_target))) {
      return false;
    }
    if (!caught) {
      return failures != 0 && returned == &target &&
             matches(target, expected, last_source(old_target));
    }
    ++failures;
    if (returned != nullptr ||
        !matches(target, old_target, last_source(expected))) {
      return false;
    }
    if (&(target = source) != &target ||
        !matches(target, expected, last_source(old_target)) ||
        !matches(source, expected, last_source(old_target))) {
      return false;
    }
  }
  return false;
}

/*!
  @verifies PPL-SPEC-000009
*/
template <std::size_t N>
bool
move_construction_allocation_checks(const std::array<Mapping, N>& expected,
                                    const long empty_allocations) {
  for (long allocation = 0; allocation <= empty_allocations; ++allocation) {
    Partial_Function source;
    populate(source, expected);
    std::optional<Partial_Function> target;
    bool caught = false;
    long remaining;
    {
      Allocation_Failure fail(allocation);
      try {
        target.emplace(std::move(source));
      } catch (const std::bad_alloc&) {
        caught = true;
      }
      remaining = Test_Allocation::observed_countdown();
    }
    if (caught) {
      if (allocation == empty_allocations || target.has_value() ||
          !matches(source, expected)) {
        return false;
      }
      target.emplace(std::move(source));
    } else if (allocation != empty_allocations || remaining != 0) {
      return false;
    }
    if (!target.has_value() || !matches(*target, expected) ||
        !matches(source, std::array<Mapping, 0>{}, last_source(expected))) {
      return false;
    }
  }
  return true;
}

/*! \brief
  Checks move construction against empty-storage allocation counts.

  @verifies PPL-SPEC-000009 Checks transfer and empty-storage allocation
  failures.
*/
bool
move_construction_allocates_only_for_empty_storage() {
  const long limit = std::numeric_limits<long>::max();
  long empty_allocations;
  std::optional<Partial_Function> empty;
  {
    Allocation_Failure count(limit);
    empty.emplace();
    empty_allocations = limit - Test_Allocation::observed_countdown();
  }
  if (!matches(*empty, std::array<Mapping, 0>{})) {
    return false;
  }
  const std::array<Mapping, 3> sparse = {{{3, 5}, {7, 0}, {63, 17}}};
  return move_construction_allocation_checks(std::array<Mapping, 0>{},
                                             empty_allocations) &&
         move_construction_allocation_checks(sparse, empty_allocations);
}

/*!
  @verifies PPL-SPEC-000010
*/
template <std::size_t N, std::size_t M>
bool
move_assignment_allocation_checks(const std::array<Mapping, N>& expected,
                                  const std::array<Mapping, M>& old_target) {
  Partial_Function source;
  populate(source, expected);
  Partial_Function target;
  populate(target, old_target);
  Partial_Function* returned;
  long remaining;
  {
    Allocation_Failure fail(0);
    returned = &(target = std::move(source));
    remaining = Test_Allocation::observed_countdown();
  }
  if (remaining != 0 || returned != &target ||
      !matches(target, expected, last_source(old_target)) ||
      !matches(source, std::array<Mapping, 0>{}, last_source(expected))) {
    return false;
  }
  Partial_Function& alias = target;
  {
    Allocation_Failure fail(0);
    returned = &(target = std::move(alias));
    remaining = Test_Allocation::observed_countdown();
  }
  return remaining == 0 && returned == &target &&
         matches(target, expected, last_source(old_target));
}

/*! \brief
  Checks ordinary and self-move assignment with the next allocation disabled.

  @verifies PPL-SPEC-000010 Checks empty and sparse assignment without
  allocation.
*/
bool
move_assignment_does_not_allocate() {
  const std::array<Mapping, 0> empty = {};
  const std::array<Mapping, 3> sparse = {{{3, 5}, {7, 0}, {63, 17}}};
  const std::array<Mapping, 2> old_target = {{{0, 4}, {31, 2}}};
  return move_assignment_allocation_checks(empty, empty) &&
         move_assignment_allocation_checks(empty, old_target) &&
         move_assignment_allocation_checks(sparse, empty) &&
         move_assignment_allocation_checks(sparse, old_target);
}

} // namespace

BEGIN_MAIN
DO_TEST(failed_first_insertions_preserve_the_empty_map);
DO_TEST(failed_growing_insertions_preserve_the_existing_map);
DO_TEST(capacity_rejection_preserves_and_reuses_the_map);
DO_TEST(insertions_into_existing_holes_preserve_the_existing_map);
DO_TEST(failed_copy_construction_preserves_the_source);
DO_TEST(failed_copy_assignment_preserves_both_maps);
DO_TEST(move_construction_allocates_only_for_empty_storage);
DO_TEST(move_assignment_does_not_allocate);
END_MAIN
