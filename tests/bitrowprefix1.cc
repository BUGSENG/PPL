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
}
BEGIN_MAIN
  DO_TEST(prefix_and_high_bits);
  DO_TEST(repeated_growth);
  DO_TEST(empty_prev_after_positive_position);
  DO_TEST(populated_prev_at_limb_boundaries);
  DO_TEST(next_after_maximum_position);
  DO_TEST(queries_near_maximum_position);
END_MAIN
