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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "throw_on_allocation.hh"
#include <array>
#include <optional>

namespace {

struct Mapping {
  dimension_type source;
  dimension_type image;
};

// Injection surrounds the operation, never the independent observations.
class Allocation_Failure {
public:
  explicit Allocation_Failure(long allocation) {
    Test_Allocation::countdown = allocation;
  }
  ~Allocation_Failure() {
    Test_Allocation::countdown = -1;
  }
};

template <std::size_t N>
void
populate(Partial_Function& map, const std::array<Mapping, N>& expected) {
  for (const Mapping& pair : expected)
    map.insert(pair.source, pair.image);
}

template <std::size_t N>
bool
matches(const Partial_Function& map,
        const std::array<Mapping, N>& expected) {
  if (map.has_empty_codomain() != (N == 0))
    return false;
  dimension_type maximum = 0;
  dimension_type last_source = 0;
  for (const Mapping& pair : expected) {
    if (pair.image > maximum)
      maximum = pair.image;
    if (pair.source > last_source)
      last_source = pair.source;
  }
  if (N != 0) {
    if (map.max_in_codomain() != maximum)
      return false;
  }
  else {
    try {
      (void) map.max_in_codomain();
      return false;
    }
    catch (const std::runtime_error&) {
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
    if (map.maps(index, output) != defined || output != image)
      return false;
  }
  dimension_type output = 71;
  return !map.maps(not_a_dimension(), output) && output == 71;
}

template <std::size_t N>
bool
insertion_failures_preserve_and_retry(
  const std::array<Mapping, N>& before, const Mapping added,
  const bool requires_allocation) {
  std::array<Mapping, N + 1> after;
  for (std::size_t i = 0; i != N; ++i)
    after[i] = before[i];
  after[N] = added;
  unsigned failures = 0;
  for (long allocation = 0; allocation != 64; ++allocation) {
    Partial_Function map;
    populate(map, before);
    if (!matches(map, before))
      return false;
    bool caught = false;
    {
      Allocation_Failure fail(allocation);
      try {
        map.insert(added.source, added.image);
      }
      catch (const std::bad_alloc&) {
        caught = true;
      }
    }
    if (!caught)
      return matches(map, after) && (!requires_allocation || failures != 0);
    ++failures;
    if (!matches(map, before))
      return false;
    map.insert(added.source, added.image);
    if (!matches(map, after))
      return false;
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
  return insertion_failures_preserve_and_retry(
    std::array<Mapping, 0>{}, Mapping{63, 7}, true);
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
  Checks insertion into an existing hole without vector growth.

  @verifies PPL-SPEC-000003 Checks preserved state and retry within the extent.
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
      }
      catch (const std::bad_alloc&) {
        caught = true;
      }
    }
    if (!matches(source, expected))
      return false;
    if (!caught)
      return failures != 0 && copy.has_value() && matches(*copy, expected);
    ++failures;
    if (copy.has_value())
      return false;
    copy.emplace(source);
    if (!matches(*copy, expected) || !matches(source, expected))
      return false;
  }
  return false;
}

/*! \brief
  Checks source and target preservation at each copy-assignment allocation.

  @verifies PPL-SPEC-000007 Checks strong assignment failure and successful retry.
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
      }
      catch (const std::bad_alloc&) {
        caught = true;
      }
    }
    if (!matches(source, expected))
      return false;
    if (!caught)
      return failures != 0 && returned == &target && matches(target, expected);
    ++failures;
    if (returned != nullptr || !matches(target, old_target))
      return false;
    if (&(target = source) != &target || !matches(target, expected)
        || !matches(source, expected))
      return false;
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(failed_first_insertions_preserve_the_empty_map);
  DO_TEST(failed_growing_insertions_preserve_the_existing_map);
  DO_TEST(insertions_into_existing_holes_preserve_the_existing_map);
  DO_TEST(failed_copy_construction_preserves_the_source);
  DO_TEST(failed_copy_assignment_preserves_both_maps);
END_MAIN
