/* Exact union cardinality, aliasing and reusable-storage regressions.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>. */

#include "ppl-config.h"
#include "Bit_Matrix_defs.hh"
#include <climits>
#include <iostream>
#include <set>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {
/*!
  @verifies PPL-SPEC-000445
*/
using Set = std::set<unsigned long>;
/*!
  @verifies PPL-SPEC-000445
*/
const unsigned long limb_bits = GMP_NUMB_BITS;
/*!
  @verifies PPL-SPEC-000445
*/
const unsigned long high_bit = 129 * limb_bits + 7;

/*!
  @verifies PPL-SPEC-000445
*/
Bit_Row
make_row(const Set& bits) {
  Bit_Row row;
  for (unsigned long bit : bits) {
    row.set(bit);
  }
  return row;
}

/*!
  @verifies PPL-SPEC-000445
*/
bool
matches(const Bit_Row& row, const Set& bits) {
  if (!row.OK() || row.count_ones() != bits.size()
      || row.empty() != bits.empty()) {
    return false;
  }
  unsigned long actual = row.first();
  for (unsigned long bit : bits) {
    if (actual != bit || !row[bit]) {
      return false;
    }
    actual = row.next(actual);
  }
  return actual == ULONG_MAX
    && row.last() == (bits.empty() ? ULONG_MAX : *bits.rbegin());
}

/*!
  @verifies PPL-SPEC-000445
*/
std::vector<Set>
values() {
  std::vector<Set> result{{}, {0}, {limb_bits - 1}, {limb_bits},
    {2 * limb_bits - 1}, {2 * limb_bits}, {3 * limb_bits - 1},
    {0, limb_bits - 1, limb_bits + 3, 2 * limb_bits - 1},
    {3, 3 * limb_bits + 1, high_bit}};
  for (unsigned long bound : {limb_bits, 2 * limb_bits,
                             2 * limb_bits + 1, 5 * limb_bits}) {
    Set dense, sparse;
    for (unsigned long bit = 0; bit < bound; ++bit) {
      dense.insert(bit);
      if (bit % 7 == 0 || bit + 1 == bound) {
        sparse.insert(bit);
      }
    }
    result.push_back(dense);
    result.push_back(sparse);
  }
  return result;
}

/*! @verifies PPL-SPEC-000445 */
bool
entry_unions_and_all_alias_positions() {
  const std::vector<Set> cases = values();
  for (const Set& left : cases) {
    for (const Set& right : cases) {
      Set expected(left);
      expected.insert(right.begin(), right.end());
      const Bit_Row x = make_row(left), y = make_row(right);
      for (bool preallocate : {false, true}) {
        Bit_Row result;
        if (preallocate) {
          result.set(high_bit + limb_bits);
        }
        const memory_size_type capacity = result.external_memory_in_bytes();
        if (result.union_assign_and_count(x, y) != expected.size()
            || !matches(result, expected)
            || result.external_memory_in_bytes() < capacity
            || (preallocate && result.external_memory_in_bytes() != capacity)
            || !matches(x, left) || !matches(y, right)) {
          return false;
        }
      }
      Bit_Row target_x(x), target_y(y);
      const memory_size_type x_capacity = target_x.external_memory_in_bytes();
      const memory_size_type y_capacity = target_y.external_memory_in_bytes();
      if (target_x.union_assign_and_count(target_x, y) != expected.size()
          || target_y.union_assign_and_count(x, target_y) != expected.size()
          || !matches(target_x, expected) || !matches(target_y, expected)
          || target_x.external_memory_in_bytes() < x_capacity
          || target_y.external_memory_in_bytes() < y_capacity
          || !matches(x, left) || !matches(y, right)) {
        return false;
      }
      if (target_x.union_assign_and_count(target_x, target_x) != expected.size()
          || !matches(target_x, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000445 */
bool
stale_high_limbs_and_recycled_donors() {
  const std::vector<Set> cases = values();
  const Bit_Row empty;
  Bit_Row scratch;
  scratch.set(high_bit + limb_bits);
  const memory_size_type capacity = scratch.external_memory_in_bytes();
  Bit_Matrix matrix(0, high_bit + limb_bits + 1);
  std::vector<Set> retained;
  for (unsigned repeat = 0; repeat != 3; ++repeat) {
    for (const Set& bits : cases) {
      const Bit_Row input = make_row(bits);
      if (scratch.union_assign_and_count(input, empty) != bits.size()
          || !matches(scratch, bits)
          || scratch.external_memory_in_bytes() != capacity
          || scratch.union_assign_and_count(empty, empty) != 0
          || !matches(scratch, {})
          || scratch.external_memory_in_bytes() != capacity
          || scratch.union_assign_and_count(empty, input) != bits.size()) {
        return false;
      }
      Bit_Row donor(scratch);
      matrix.add_recycled_row(donor);
      retained.push_back(bits);
      Set changed(bits);
      if (changed.erase(0) == 0) {
        changed.insert(0);
      }
      const Bit_Row replacement = make_row(changed);
      if (!matches(donor, {})
          || donor.union_assign_and_count(empty, replacement) != changed.size()
          || !matches(donor, changed) || !matches(scratch, bits)) {
        return false;
      }
      donor.clear();
      if (!matrix.OK()) {
        return false;
      }
      for (dimension_type i = 0; i != matrix.num_rows(); ++i) {
        if (!matches(matrix[i], retained[i])) {
          return false;
        }
      }
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the bitrowunioncount1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000445
*/
int
main() {
  if (!entry_unions_and_all_alias_positions()) {
    std::cerr << "union count, entry values, aliases or capacity differ\n";
    return 1;
  }
  if (!stale_high_limbs_and_recycled_donors()) {
    std::cerr << "stale high bits or recycled union/count storage differ\n";
    return 1;
  }
  return 0;
}
