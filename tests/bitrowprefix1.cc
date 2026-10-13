/* Test bulk bit prefixes and preservation of higher bits.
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
#include <climits>
#include <array>

namespace {
bool prefix_and_high_bits() {
  const unsigned long limb = GMP_NUMB_BITS;
  for (unsigned long k : {0UL, 1UL, limb-1, limb, limb+1,
                          2*limb-1, 2*limb, 2*limb+1, 4097UL}) {
    Bit_Row actual, expected;
    for (unsigned long high : {k, k+1, k+limb, k+2*limb+3}) {
      actual.set(high);
      expected.set(high);
    }
    actual.set_until(k);
    for (unsigned long bit = 0; bit < k; ++bit)
      expected.set(bit);
    if (actual != expected || !actual[k] || !actual[k+2*limb+3])
      return false;
    actual.set_until(k);
    if (actual != expected)
      return false;
  }
  Bit_Row row;
  row.set_until(0);
  return row.first() == ULONG_MAX;
}

bool repeated_growth() {
  Bit_Row actual, expected;
  for (unsigned long k = 1; k <= 1025; k += 7) {
    actual.set_until(k);
    for (unsigned long bit = 0; bit < k; ++bit)
      expected.set(bit);
    if (actual != expected || actual[k])
      return false;
  }
  actual.clear_from(17);
  expected.clear_from(17);
  actual.set_until(3);
  return actual == expected;
}

bool empty_prev_after_positive_position() {
  Bit_Row row;
  // The set is empty, so no bit can occur before a positive position.
  nout << "empty prev(1): before call" << std::endl;
  const unsigned long result = row.prev(1);
  nout << "empty prev(1): after call" << std::endl;
  return result == ULONG_MAX;
}

bool populated_prev_at_limb_boundaries() {
  const unsigned long limb = GMP_NUMB_BITS;
  Bit_Row row;
  row.set(0);
  row.set(limb);
  row.set(2*limb);
  // The exact set is {0, limb, 2*limb}; prev means strict predecessor.
  return row.prev(0) == ULONG_MAX
    && row.prev(1) == 0
    && row.prev(limb) == 0
    && row.prev(limb+1) == limb
    && row.prev(2*limb) == limb
    && row.prev(2*limb+1) == 2*limb;
}

bool next_after_maximum_position() {
  Bit_Row row;
  row.set(0);
  // No unsigned-long bit index is strictly greater than ULONG_MAX.
  // This tests the documented argument domain, rather than an internal
  // enumeration convention that stops before calling next on a sentinel.
  nout << "next(ULONG_MAX): before call" << std::endl;
  const unsigned long result = row.next(ULONG_MAX);
  nout << "next(ULONG_MAX): after call" << std::endl;
  return result == ULONG_MAX;
}

bool queries_near_maximum_position() {
  const unsigned long limb = GMP_NUMB_BITS;
  Bit_Row row;
  row.set(0);
  row.set(limb);
  row.set(2*limb);
  const Bit_Row empty;
  // Every query is greater than the largest element of the exact set
  // {0, limb, 2*limb}; none needs a large backing allocation.
  for (unsigned long position : {ULONG_MAX-1, ULONG_MAX-2,
                                  ULONG_MAX-limb, ULONG_MAX-2*limb}) {
    if (row.next(position) != ULONG_MAX || row.prev(position) != 2*limb
        || empty.next(position) != ULONG_MAX
        || empty.prev(position) != ULONG_MAX)
      return false;
  }
  // Both queries are const: the three-element set must remain intact.
  return row.OK() && empty.OK() && row.first() == 0
    && row.next(0) == limb && row.next(limb) == 2*limb
    && row.next(2*limb) == ULONG_MAX;
}
const std::array<unsigned long, 4> positions
  = {{0, GMP_NUMB_BITS - 1, GMP_NUMB_BITS, 2 * GMP_NUMB_BITS + 7}};

Bit_Row make_mask(unsigned mask) {
  Bit_Row row;
  for (unsigned i = 0; i != positions.size(); ++i)
    if ((mask & (1U << i)) != 0)
      row.set(positions[i]);
  return row;
}

bool bit_row_boolean_algebra_across_limbs() {
  for (unsigned x = 0; x != 16; ++x) {
    const Bit_Row left = make_mask(x);
    for (unsigned y = 0; y != 16; ++y) {
      const Bit_Row right = make_mask(y);
      Bit_Row actual;
      actual.union_assign(left, right);
      if (actual != make_mask(x | y) || !actual.OK()
          || Bit_Row(left, right) != actual)
        return false;
      actual.intersection_assign(left, right);
      if (actual != make_mask(x & y) || !actual.OK())
        return false;
      actual.difference_assign(left, right);
      if (actual != make_mask(x & ~y) || !actual.OK())
        return false;
    }
  }
  return true;
}

bool bit_row_relations_follow_literal_set_masks() {
  for (unsigned x = 0; x != 16; ++x) {
    const Bit_Row left = make_mask(x);
    for (unsigned y = 0; y != 16; ++y) {
      const Bit_Row right = make_mask(y);
      const bool expected_subset = (x & ~y) == 0;
      const bool expected_strict = expected_subset && x != y;
      bool strict = false;
      const bool subset = subset_or_equal(left, right, strict);
      int ordering = 0;
      for (unsigned i = 0; i != positions.size(); ++i) {
        if ((x & (1U << i)) != (y & (1U << i))) {
          ordering = ((x & (1U << i)) != 0) ? 1 : -1;
          break;
        }
      }
      if ((left == right) != (x == y) || (left != right) != (x != y)
          || compare(left, right) != ordering
          || subset_or_equal(left, right) != expected_subset
          || subset != expected_subset || strict_subset(left, right) != expected_strict
          || (subset && strict != expected_strict))
        return false;
    }
  }
  return true;
}

bool bit_row_queries_follow_literal_positions() {
  for (unsigned mask = 0; mask != 16; ++mask) {
    const Bit_Row row = make_mask(mask);
    unsigned long first = ULONG_MAX;
    unsigned long last = ULONG_MAX;
    unsigned long count = 0;
    for (unsigned i = 0; i != positions.size(); ++i) {
      if ((mask & (1U << i)) != 0) {
        if (first == ULONG_MAX)
          first = positions[i];
        last = positions[i];
        ++count;
      }
    }
    if (row.first() != first || row.last() != last
        || row.count_ones() != count || row.empty() != (mask == 0))
      return false;
    for (unsigned long query = 0; query <= positions.back() + 1; ++query) {
      unsigned long next = ULONG_MAX;
      unsigned long previous = ULONG_MAX;
      bool bit = false;
      for (unsigned i = 0; i != positions.size(); ++i) {
        if ((mask & (1U << i)) != 0) {
          if (positions[i] > query && next == ULONG_MAX)
            next = positions[i];
          if (positions[i] < query)
            previous = positions[i];
          bit |= positions[i] == query;
        }
      }
      if (row.next(query) != next || row.prev(query) != previous
          || row[query] != bit)
        return false;
    }
  }
  return true;
}

bool bit_row_clear_boundaries_preserve_lower_bits() {
  for (unsigned mask = 0; mask != 16; ++mask) {
    for (unsigned long boundary : {0UL, 1UL, GMP_NUMB_BITS - 1UL,
                                   static_cast<unsigned long>(GMP_NUMB_BITS),
                                   GMP_NUMB_BITS + 1UL, 2UL * GMP_NUMB_BITS,
                                   2UL * GMP_NUMB_BITS + 8UL}) {
      Bit_Row actual = make_mask(mask);
      Bit_Row expected;
      for (unsigned i = 0; i != positions.size(); ++i)
        if ((mask & (1U << i)) != 0 && positions[i] < boundary)
          expected.set(positions[i]);
      actual.clear_from(boundary);
      if (actual != expected || !actual.OK())
        return false;
    }
  }
  return true;
}


}
BEGIN_MAIN
  DO_TEST(prefix_and_high_bits);
  DO_TEST(repeated_growth);
  DO_TEST(empty_prev_after_positive_position);
  DO_TEST(populated_prev_at_limb_boundaries);
  DO_TEST(next_after_maximum_position);
  DO_TEST(queries_near_maximum_position);
  DO_TEST(bit_row_boolean_algebra_across_limbs);
  DO_TEST(bit_row_relations_follow_literal_set_masks);
  DO_TEST(bit_row_queries_follow_literal_positions);
  DO_TEST(bit_row_clear_boundaries_preserve_lower_bits);
END_MAIN
