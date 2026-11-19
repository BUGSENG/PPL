/* Internal finite bit-set row contracts.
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
#include "Bit_Row_defs.hh"
#include <algorithm>
#include <array>
#include <climits>
#include <iostream>
#include <set>
#include <utility>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000441
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000443
  @verifies PPL-SPEC-000444
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000446
  @verifies PPL-SPEC-000447
  @verifies PPL-SPEC-000448
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
  @verifies PPL-SPEC-001648
*/
using Set = std::set<unsigned long>;
/*!
  @verifies PPL-SPEC-000441
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000443
  @verifies PPL-SPEC-000444
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000446
  @verifies PPL-SPEC-000447
  @verifies PPL-SPEC-000448
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
  @verifies PPL-SPEC-001648
*/
const std::array<unsigned long, 5> positions{
  {0, 1, GMP_NUMB_BITS - 1, GMP_NUMB_BITS + 1, 3 * GMP_NUMB_BITS + 7}};

/*!
  @verifies PPL-SPEC-000441
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000443
  @verifies PPL-SPEC-000444
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000446
  @verifies PPL-SPEC-000447
  @verifies PPL-SPEC-000448
  @verifies PPL-SPEC-000450
  @verifies PPL-SPEC-001648
*/
Set
model(unsigned mask) {
  Set result;
  for (unsigned i = 0; i != positions.size(); ++i) {
    if ((mask & (1U << i)) != 0) {
      result.insert(positions[i]);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000441
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000443
  @verifies PPL-SPEC-000444
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000446
  @verifies PPL-SPEC-000447
  @verifies PPL-SPEC-000448
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
  @verifies PPL-SPEC-001648
*/
Bit_Row
row_from(const Set& values) {
  Bit_Row result;
  for (unsigned long bit : values) {
    result.set(bit);
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000441
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000443
  @verifies PPL-SPEC-000444
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000446
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
  @verifies PPL-SPEC-001648
*/
bool
matches(const Bit_Row& row, const Set& expected) {
  if (!row.OK() || row.empty() != expected.empty() ||
      row.count_ones() != expected.size() ||
      row.total_memory_in_bytes() !=
        sizeof(Bit_Row) + row.external_memory_in_bytes() ||
      row[ULONG_MAX] || row.next(ULONG_MAX) != ULONG_MAX ||
      row.prev(0) != ULONG_MAX) {
    return false;
  }
  unsigned long cursor = row.first();
  for (unsigned long bit : expected) {
    if (cursor != bit || !row[bit]) {
      return false;
    }
    cursor = row.next(cursor);
  }
  if (cursor != ULONG_MAX) {
    return false;
  }
  cursor = row.last();
  for (auto i = expected.rbegin(); i != expected.rend(); ++i) {
    if (cursor != *i) {
      return false;
    }
    cursor = row.prev(cursor);
  }
  if (cursor != ULONG_MAX ||
      row.prev(ULONG_MAX) !=
        (expected.empty() ? ULONG_MAX : *expected.rbegin())) {
    return false;
  }
  if (!expected.empty() && row.external_memory_in_bytes() <
                             (*expected.rbegin() + CHAR_BIT) / CHAR_BIT) {
    return false;
  }
  for (unsigned long bit = 0; bit <= positions.back() + 2; ++bit) {
    if (row[bit] != (expected.count(bit) != 0)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000441 Checks finite owned sets without initialization.
    @verifies PPL-SPEC-000442 Checks independent copy/assignment owners,
   source lifetime and rvalue copying.
    @verifies PPL-SPEC-000450 Checks validity and allocated-memory accounting
   through lifecycle histories.
*/
bool
owners_and_copies() {
  Bit_Row empty;
  if (!matches(empty, {})) {
    return false;
  }
  for (unsigned mask = 0; mask != 32; ++mask) {
    const Set expected = model(mask);
    Bit_Row original = row_from(expected), copy(original), assigned;
    assigned.set(positions.back() + 2);
    Bit_Row& same_owner = assigned;
    if (&(assigned = original) != &assigned ||
        &(assigned = same_owner) != &assigned) {
      return false;
    }
    Bit_Row rvalue_copy(std::move(original));
    if (!matches(original, expected) || !matches(rvalue_copy, expected)) {
      return false;
    }
    original.clear();
    original.set(positions.back() + 1);
    if (!matches(copy, expected) || !matches(assigned, expected) ||
        !matches(rvalue_copy, expected)) {
      return false;
    }
    Bit_Row survivor;
    {
      Bit_Row source(copy);
      survivor = source;
    }
    if (!matches(survivor, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000443 Checks literal insertion/removal, absent high
   queries and idempotence.
    @verifies PPL-SPEC-000444 Checks prefix preservation and suffix clearing
   across limb boundaries.
*/
bool
point_and_range_updates() {
  const std::array<unsigned long, 8> boundaries{
    {0, 1, GMP_NUMB_BITS - 1, GMP_NUMB_BITS, GMP_NUMB_BITS + 1,
     2 * GMP_NUMB_BITS, 2 * GMP_NUMB_BITS + 1, 4 * GMP_NUMB_BITS + 3}};
  for (unsigned mask = 0; mask != 32; ++mask) {
    const Set entry = model(mask);
    for (unsigned long bit : positions) {
      Bit_Row row = row_from(entry);
      Set expected(entry);
      row.set(bit);
      row.set(bit);
      expected.insert(bit);
      if (!matches(row, expected)) {
        return false;
      }
      row.clear(bit);
      row.clear(bit);
      expected.erase(bit);
      if (!matches(row, expected)) {
        return false;
      }
    }
    for (unsigned long boundary : boundaries) {
      Bit_Row row = row_from(entry);
      Set expected(entry);
      for (unsigned long bit = 0; bit < boundary; ++bit) {
        expected.insert(bit);
      }
      row.set_until(boundary);
      row.set_until(boundary);
      if (!matches(row, expected)) {
        return false;
      }
      expected.erase(expected.lower_bound(boundary), expected.end());
      row.clear_from(boundary);
      row.clear_from(boundary);
      if (!matches(row, expected)) {
        return false;
      }
      row.clear();
      if (!matches(row, {})) {
        return false;
      }
    }
    Bit_Row row = row_from(entry);
    const memory_size_type storage = row.external_memory_in_bytes();
    if (row[ULONG_MAX - 1] || row[ULONG_MAX] ||
        row.next(ULONG_MAX - 1) != ULONG_MAX ||
        row.external_memory_in_bytes() != storage || !matches(row, entry)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000445
*/
Set
binary_model(const Set& left, const Set& right, unsigned operation) {
  Set result;
  if (operation == 0) {
    result = left;
    result.insert(right.begin(), right.end());
  } else {
    for (unsigned long bit : left) {
      if ((right.count(bit) != 0) == (operation == 1)) {
        result.insert(bit);
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000445
*/
void
apply(Bit_Row& target, const Bit_Row& left, const Bit_Row& right,
      unsigned operation) {
  if (operation == 0) {
    target.union_assign(left, right);
  } else if (operation == 1) {
    target.intersection_assign(left, right);
  } else {
    target.difference_assign(left, right);
  }
}

/*! @verifies PPL-SPEC-000445 Checks set algebra for distinct targets, both
 * target aliases and all-equal operands.
 */
bool
set_algebra_and_aliases() {
  for (unsigned x = 0; x != 32; ++x) {
    for (unsigned y = 0; y != 32; ++y) {
      const Set left = model(x), right = model(y);
      const Bit_Row source_left = row_from(left),
                    source_right = row_from(right);
      Bit_Row united(source_left, source_right);
      if (!matches(united, binary_model(left, right, 0))) {
        return false;
      }
      for (unsigned operation = 0; operation != 3; ++operation) {
        const Set expected = binary_model(left, right, operation);
        Bit_Row separate;
        separate.set(7 * GMP_NUMB_BITS + 3);
        apply(separate, source_left, source_right, operation);
        Bit_Row aliases_left(source_left), aliases_right(source_right),
          all_equal(source_left);
        apply(aliases_left, aliases_left, source_right, operation);
        apply(aliases_right, source_left, aliases_right, operation);
        apply(all_equal, all_equal, all_equal, operation);
        Bit_Row same_source;
        apply(same_source, source_left, source_left, operation);
        if (!matches(separate, expected) ||
            !matches(aliases_left, expected) ||
            !matches(aliases_right, expected) ||
            !matches(all_equal, binary_model(left, left, operation)) ||
            !matches(same_source, binary_model(left, left, operation)) ||
            !matches(source_left, left) || !matches(source_right, right)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000446 Checks strict traversal for all local and
 * extreme unsigned query positions.
 */
bool
traversal_queries() {
  for (unsigned mask = 0; mask != 32; ++mask) {
    const Set expected = model(mask);
    const Bit_Row row = row_from(expected);
    if (!matches(row, expected)) {
      return false;
    }
    for (unsigned long query = 0; query <= positions.back() + 2; ++query) {
      auto next = expected.upper_bound(query),
           previous = expected.lower_bound(query);
      const unsigned long next_value =
        next == expected.end() ? ULONG_MAX : *next;
      const unsigned long previous_value =
        previous == expected.begin() ? ULONG_MAX : *--previous;
      if (row.next(query) != next_value ||
          row.prev(query) != previous_value) {
        return false;
      }
    }
    for (unsigned long query :
         {ULONG_MAX, ULONG_MAX - 1, ULONG_MAX - GMP_NUMB_BITS}) {
      if (row.next(query) != ULONG_MAX ||
          row.prev(query) !=
            (expected.empty() ? ULONG_MAX : *expected.rbegin())) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000447
  @verifies PPL-SPEC-000448
*/
int
order_model(const Set& left, const Set& right) {
  for (unsigned long bit : positions) {
    if (left.count(bit) != right.count(bit)) {
      return left.count(bit) != 0 ? 1 : -1;
    }
  }
  return 0;
}

/*! @verifies PPL-SPEC-000447 Checks equality/inclusion and both initial
   strict-output values.
    @verifies PPL-SPEC-000448 Checks least-differing-bit order, its inclusion
   extension and transitivity.
*/
bool
relations_and_total_order() {
  std::vector<Bit_Row> rows;
  for (unsigned mask = 0; mask != 32; ++mask) {
    rows.push_back(row_from(model(mask)));
  }
  for (unsigned x = 0; x != 32; ++x) {
    for (unsigned y = 0; y != 32; ++y) {
      const Set left = model(x), right = model(y);
      const bool subset =
        std::includes(right.begin(), right.end(), left.begin(), left.end());
      const bool strict = subset && left != right;
      if ((rows[x] == rows[y]) != (left == right) ||
          (rows[x] != rows[y]) != (left != right) ||
          subset_or_equal(rows[x], rows[y]) != subset ||
          strict_subset(rows[x], rows[y]) != strict ||
          compare(rows[x], rows[y]) != order_model(left, right)) {
        return false;
      }
      for (bool initial : {false, true}) {
        bool output = initial;
        const bool actual = subset_or_equal(rows[x], rows[y], output);
        if (actual != subset || (actual && output != strict)) {
          return false;
        }
      }
      for (unsigned z = 0; z != 32; ++z) {
        if (compare(rows[x], rows[y]) <= 0 &&
            compare(rows[y], rows[z]) <= 0 && compare(rows[x], rows[z]) > 0) {
          return false;
        }
      }
    }
  }
  const Bit_Row low = row_from({0}), higher = row_from({1});
  return compare(low, higher) == 1 && compare(higher, low) == -1;
}

/*! @verifies PPL-SPEC-000449 Checks self, member/free and cross-vector swaps
 * with later owner mutation.
 */
bool
owner_exchanges() {
  const Set left{0, GMP_NUMB_BITS + 1}, right{3 * GMP_NUMB_BITS + 7};
  Bit_Row first = row_from(left), second = row_from(right);
  const memory_size_type a = first.external_memory_in_bytes(),
                         b = second.external_memory_in_bytes();
  first.m_swap(second);
  if (!matches(first, right) || !matches(second, left) ||
      first.external_memory_in_bytes() != b ||
      second.external_memory_in_bytes() != a) {
    return false;
  }
  swap(first, second);
  first.m_swap(first);
  swap(second, second);
  if (!matches(first, left) || !matches(second, right)) {
    return false;
  }
  std::vector<Bit_Row> x(2), y(1);
  x[0] = first;
  x[1] = second;
  auto first_position = x.begin();
  Parma_Polyhedra_Library::iter_swap(x.begin(), x.begin() + 1);
  Parma_Polyhedra_Library::iter_swap(x.begin() + 1, y.begin());
  Parma_Polyhedra_Library::iter_swap(y.begin(), y.begin());
  if (first_position != x.begin() || x.size() != 2 || y.size() != 1 ||
      !matches(x[0], right) || !matches(x[1], {}) || !matches(y[0], left)) {
    return false;
  }
  y[0].clear();
  x[1].set(1);
  return matches(x[0], right) && matches(x[1], {1}) && matches(y[0], {}) &&
         matches(first, left) && matches(second, right);
}
/*! @verifies PPL-SPEC-001648 Checks literal index translations, composition,
    zero shifts, limb boundaries, retained copies and empty maximum shifts. */
bool
left_shifts_translate_member_positions() {
  const std::array<unsigned long, 6> shifts{
    {0, 1, GMP_NUMB_BITS - 1, GMP_NUMB_BITS, GMP_NUMB_BITS + 1,
     3 * GMP_NUMB_BITS + 3}};
  for (unsigned mask = 0; mask != 32; ++mask) {
    const Set original = model(mask);
    const Bit_Row source = row_from(original);
    for (unsigned long shift : shifts) {
      Set expected;
      for (unsigned long bit : original) {
        expected.insert(bit + shift);
      }
      Bit_Row actual(source);
      actual.shift_left(shift);
      if (!matches(actual, expected) || !matches(source, original)) {
        return false;
      }
      Set twice_shifted;
      for (unsigned long bit : original) {
        twice_shifted.insert(bit + shift + 1);
      }
      actual.shift_left(1);
      Bit_Row composed(source);
      composed.shift_left(shift + 1);
      if (!matches(actual, twice_shifted) || !matches(composed, twice_shifted)
          || !matches(source, original)) {
        return false;
      }
    }
  }
  Bit_Row empty;
  const memory_size_type bytes = empty.external_memory_in_bytes();
  empty.shift_left(ULONG_MAX);
  return matches(empty, {}) && empty.external_memory_in_bytes() == bytes;
}

} // namespace

/*!
  \brief Run the bitrowspec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000441
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000443
  @verifies PPL-SPEC-000444
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000446
  @verifies PPL-SPEC-000447
  @verifies PPL-SPEC-000448
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
  @verifies PPL-SPEC-001648
*/
int
main() {
  struct Case {
    const char* name;
    bool (*run)();
  };

  const Case cases[] = {{"owners/copies", owners_and_copies},
                        {"point/range updates", point_and_range_updates},
                        {"left shifts", left_shifts_translate_member_positions},
                        {"set algebra/aliases", set_algebra_and_aliases},
                        {"traversal", traversal_queries},
                        {"relations/order", relations_and_total_order},
                        {"owner exchanges", owner_exchanges}};
  for (const Case& test : cases) {
    if (!test.run()) {
      std::cerr << test.name << " failed.\n";
      return 1;
    }
  }
  return 0;
}
