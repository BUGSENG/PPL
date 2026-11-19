/* Regression checks for reusable saturation-row storage.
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
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl-config.h"
#include "Bit_Matrix_defs.hh"
#include <climits>
#include <iostream>
#include <set>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {
/*!
  \brief Check bit-row union ownership and reusable scratch histories.
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
*/
using Set = std::set<unsigned long>;
/*!
  \brief Check bit-row union ownership and reusable scratch histories.
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
*/
const unsigned long high_bit = 129UL * GMP_NUMB_BITS + 7;

/*!
  \brief Check bit-row union ownership and reusable scratch histories.
  \param bits Number of low bit positions in the independent mask model.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
*/
Bit_Row
make_row(const Set& bits) {
  Bit_Row result;
  for (unsigned long bit : bits) {
    result.set(bit);
  }
  return result;
}

/*!
  \brief Check bit-row union ownership and reusable scratch histories.
  \param row Row compared with independently specified coefficient values.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
*/
bool
matches(const Bit_Row& row, const Set& expected) {
  if (!row.OK() || row.empty() != expected.empty()
      || row.count_ones() != expected.size()) {
    return false;
  }
  unsigned long bit = row.first();
  for (unsigned long wanted : expected) {
    if (bit != wanted || !row[wanted]) {
      return false;
    }
    bit = row.next(bit);
  }
  return bit == ULONG_MAX
    && row.last() == (expected.empty() ? ULONG_MAX : *expected.rbegin());
}

/*!
  \brief Check bit-row union ownership and reusable scratch histories.
  \param left Left source or independent reference value.
  \param right Right source or independent reference value.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
*/
Set
united(Set left, const Set& right) {
  left.insert(right.begin(), right.end());
  return left;
}

/*!
  \brief Value and storage are separate observations: a smaller logical union
    must discard old high bits while retaining the already allocated
    workspace.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
*/
bool
smaller_and_empty_unions_retain_capacity() {
  const Bit_Row empty;
  Bit_Row scratch;
  const memory_size_type initial = scratch.external_memory_in_bytes();
  scratch.union_assign(empty, empty);
  if (!matches(scratch, {}) || scratch.external_memory_in_bytes() != initial) {
    return false;
  }
  const Set low_bits{0, GMP_NUMB_BITS - 1, GMP_NUMB_BITS + 1};
  const Set high_bits{3 * GMP_NUMB_BITS + 2, high_bit};
  const Bit_Row low = make_row(low_bits), high = make_row(high_bits);
  scratch.union_assign(low, high);
  const memory_size_type capacity = scratch.external_memory_in_bytes();
  if (!matches(scratch, united(low_bits, high_bits)) || capacity <= initial) {
    return false;
  }
  for (unsigned cycle = 0; cycle != 4; ++cycle) {
    scratch.union_assign(low, empty);
    if (!matches(scratch, low_bits)
        || scratch.external_memory_in_bytes() != capacity) {
      return false;
    }
    scratch.union_assign(empty, empty);
    if (!matches(scratch, {})
        || scratch.external_memory_in_bytes() != capacity) {
      return false;
    }
    scratch.union_assign(empty, low);
    if (!matches(scratch, low_bits)
        || scratch.external_memory_in_bytes() != capacity) {
      return false;
    }
    scratch.union_assign(high, low);
    if (!matches(scratch, united(high_bits, low_bits))
        || scratch.external_memory_in_bytes() != capacity) {
      return false;
    }
  }
  return matches(low, low_bits) && matches(high, high_bits);
}

/*!
  \brief Check bit-row union ownership and reusable scratch histories.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
*/
bool
aliases_copies_and_swaps_preserve_owned_values() {
  const std::vector<Set> values{{}, {1, GMP_NUMB_BITS + 2},
                              {0, 3 * GMP_NUMB_BITS, high_bit}};
  const Bit_Row empty;
  for (const Set& left_bits : values) {
    for (const Set& right_bits : values) {
      const Bit_Row left = make_row(left_bits), right = make_row(right_bits);
      Bit_Row x(left), y(right);
      x.union_assign(x, right);
      y.union_assign(left, y);
      const Set expected = united(left_bits, right_bits);
      if (!matches(x, expected) || !matches(y, expected)
          || !matches(left, left_bits) || !matches(right, right_bits)) {
        return false;
      }
      x.union_assign(x, x);
      const memory_size_type x_capacity = x.external_memory_in_bytes();
      Bit_Row copy(x), assigned;
      assigned.set(high_bit + GMP_NUMB_BITS);
      assigned = x;
      const memory_size_type assigned_capacity = assigned.external_memory_in_bytes();
      swap(x, assigned);
      if (!matches(x, expected) || !matches(assigned, expected)
          || x.external_memory_in_bytes() != assigned_capacity
          || assigned.external_memory_in_bytes() != x_capacity) {
        return false;
      }
      x.union_assign(empty, empty);
      if (!matches(x, {}) || x.external_memory_in_bytes() != assigned_capacity
          || !matches(copy, expected) || !matches(assigned, expected)) {
        return false;
      }
      x.union_assign(x, right);
      if (!matches(x, right_bits)
          || x.external_memory_in_bytes() != assigned_capacity) {
        return false;
      }
    }
  }
  return true;
}

/*!
  \brief Exercise both add_recycled_row paths using its memory-accounting
    query to distinguish a full row array from one with spare row slots.
    Reusing the emptied donor must not mutate any row that has taken
    ownership of its bits.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
*/
bool
consumed_and_recycled_scratch_is_reusable() {
  Bit_Matrix matrix(0, high_bit + 2);
  Bit_Row scratch;
  std::vector<Set> expected;
  bool grew_rows = false, reused_row_slots = false;
  for (unsigned i = 0; i != 32; ++i) {
    memory_size_type payload = 0;
    for (dimension_type row = 0; row != matrix.num_rows(); ++row) {
      payload += matrix[row].external_memory_in_bytes();
    }
    const memory_size_type slots
      = (matrix.external_memory_in_bytes() - payload) / sizeof(Bit_Row);
    grew_rows |= slots == matrix.num_rows();
    reused_row_slots |= slots > matrix.num_rows();
    const Set bits = i % 3 == 0 ? Set{1, high_bit}
      : i % 3 == 1 ? Set{GMP_NUMB_BITS + 1} : Set{};
    const Bit_Row input = make_row(bits), empty;
    scratch.union_assign(input, empty);
    Bit_Row copy(scratch);
    matrix.add_recycled_row(scratch);
    expected.push_back(bits);
    if (!matches(scratch, {}) || !matches(copy, bits)) {
      return false;
    }
    // An accepted candidate can receive an old saturation row by swap.
    Bit_Row retired;
    retired.set(high_bit + 1);
    const memory_size_type retired_capacity = retired.external_memory_in_bytes();
    swap(scratch, retired);
    scratch.union_assign(empty, input);
    if (!matches(scratch, bits)
        || scratch.external_memory_in_bytes() != retired_capacity) {
      return false;
    }
    scratch.set(0);
    if (!matrix.OK() || matrix.num_rows() != expected.size()) {
      return false;
    }
    for (dimension_type row = 0; row != matrix.num_rows(); ++row) {
      if (!matches(matrix[row], expected[row])) {
        return false;
      }
    }
  }
  return grew_rows && reused_row_slots;
}
} // namespace

/*!
  \brief Run the bitrowreuse1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000442
  @verifies PPL-SPEC-000445
  @verifies PPL-SPEC-000449
  @verifies PPL-SPEC-000450
*/
int
main() {
  if (!smaller_and_empty_unions_retain_capacity()) {
    std::cerr << "smaller/empty unions did not preserve value and capacity\n";
    return 1;
  }
  if (!aliases_copies_and_swaps_preserve_owned_values()) {
    std::cerr << "union aliases, copies or swapped storage differ\n";
    return 1;
  }
  if (!consumed_and_recycled_scratch_is_reusable()) {
    std::cerr << "recycled saturation-row storage differs\n";
    return 1;
  }
  return 0;
}
