/* Test dense row assignment and storage management.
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
#include <sstream>
#include "throw_on_allocation.hh"
#include "DB_Row_defs.hh"
#include <limits>
#include <new>
#include <stdexcept>
#include <algorithm>
#include <array>
#include <iterator>
#include <type_traits>
#include <vector>
#include <set>

// Keep the capacity-copy allocation observable across translation units.
/*!
  @verifies PPL-SPEC-000284
*/
void exercise_dense_capacity_copy(const Dense_Row&, dimension_type);

namespace {

/*!
  @verifies PPL-SPEC-000281
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000285
  @verifies PPL-SPEC-000286
  @verifies PPL-SPEC-000296
  @verifies PPL-SPEC-000301
*/
Coefficient
coefficient(int value) {
  Coefficient result = value;
#if PPL_COEFFICIENT_BITS == 0
  // Exercise ownership of allocated limbs, not just zero coefficients.
  mpz_mul_2exp(result.get_mpz_t(), result.get_mpz_t(), 256);
#endif
  return result;
}

/*!
  @verifies PPL-SPEC-000281
  @verifies PPL-SPEC-000282
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000285
  @verifies PPL-SPEC-000286
  @verifies PPL-SPEC-000296
  @verifies PPL-SPEC-000301
  @verifies PPL-SPEC-000303
*/
template <typename Row>
bool
has_values(const Row& row, const std::vector<Coefficient>& expected) {
  if (!row.OK() || row.size() != expected.size())
    return false;
  for (dimension_type i = 0; i != row.size(); ++i) {
    if (row[i] != expected[i])
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000281
  @verifies PPL-SPEC-000282
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000285
  @verifies PPL-SPEC-000286
  @verifies PPL-SPEC-000296
*/
bool
has_capacity(const Dense_Row& row, dimension_type expected) {
  memory_size_type coefficient_memory = 0;
  for (const auto& element : row)
    coefficient_memory += external_memory_in_bytes(element);
  return row.external_memory_in_bytes()
    == expected * sizeof(Coefficient) + coefficient_memory;
}

/*! Checks cross-storage replacement, ownership and capacity reuse.
    @verifies PPL-SPEC-000285 Checks cross-storage replacement, ownership and capacity reuse.
*/
bool
assign_sparse_row_reuses_or_grows_dense_capacity() {
  struct Assignment {
    dimension_type size;
    dimension_type capacity;
    dimension_type source_size;
  };
  const std::array<Assignment, 12> cases = {{
    {0, 0, 0}, {0, 4, 0}, {0, 4, 3}, {0, 0, 5},
    {1, 1, 1}, {2, 2, 2}, {2, 5, 2}, {5, 5, 2},
    {5, 8, 3}, {2, 5, 5}, {2, 2, 5}, {5, 8, 0}
  }};
  for (const Assignment& c : cases) {
    for (unsigned pattern = 0; pattern != 3; ++pattern) {
      Dense_Row target(c.size, c.capacity);
      for (dimension_type i = 0; i != c.size; ++i)
        target[i] = coefficient(23 - static_cast<int>(i));
      Coefficient* const old_first = c.size != 0 ? &target[0] : nullptr;
      Sparse_Row source(c.source_size);
      std::vector<Coefficient> expected(c.source_size);
      dimension_type stored = 0;
      for (dimension_type i = 0; i != c.source_size; ++i) {
        if (pattern == 2 || (pattern == 1 && i % 2 == 0)) {
          const int value = static_cast<int>(i) + 1;
          expected[i] = coefficient(i % 2 == 0 ? value : -value);
          source[i] = expected[i];
          ++stored;
        }
      }
      // Existing storage needs no C++ allocation.  Otherwise exactly one
      // backing allocation suffices; copying GMP limbs uses GMP's allocator.
      const long allocations = c.source_size > c.capacity ? 1 : 0;
      Test_Allocation::countdown = allocations;
      Dense_Row* assigned;
      try {
        assigned = &(target = source);
      }
      catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      const long remaining = Test_Allocation::countdown;
      Test_Allocation::countdown = -1;
      const dimension_type capacity
        = c.source_size > c.capacity ? c.source_size : c.capacity;
      const bool reused = c.size == 0 || c.source_size == 0
        || c.source_size > c.capacity || old_first == &target[0];
      const bool ok = assigned == &target && remaining == 0 && reused
        && has_values(target, expected) && has_capacity(target, capacity)
        && has_values(source, expected)
        && source.num_stored_elements() == stored;
      nout << "dense assignment: size " << c.size << ", capacity "
           << c.capacity << ", source size " << c.source_size
           << ", pattern " << pattern << endl;
      if (!ok)
        return false;
    }
  }
  return true;
}

/*! Checks allocation failure leaves row owners intact.
    @verifies PPL-SPEC-000285 Checks allocation failure leaves row owners intact.
    @verifies PPL-SPEC-000281 Checks source and surviving target storage on failure.
*/
bool
sparse_to_dense_allocation_failure_preserves_rows() {
  // Fail the C++ backing allocation; no GMP allocation hook is involved.
  const std::array<dimension_type, 2> sizes = {{2, 0}};
  for (dimension_type size : sizes) {
    Dense_Row target(size, size);
    std::vector<Coefficient> old_values(size);
    for (dimension_type i = 0; i != size; ++i)
      target[i] = old_values[i] = coefficient(11 + static_cast<int>(i));
    Coefficient* const old_first = size != 0 ? &target[0] : nullptr;
    Sparse_Row source(5);
    std::vector<Coefficient> expected(5);
    expected[1] = source[1] = coefficient(7);
    expected[4] = source[4] = coefficient(-3);
    bool caught = false;
    Test_Allocation::countdown = 0;
    try {
      target = source;
    }
    catch (const std::bad_alloc&) {
      caught = true;
    }
    const long remaining = Test_Allocation::countdown;
    Test_Allocation::countdown = -1;
    nout << "dense assignment allocation failure: size " << size << endl;
    if (!caught || remaining != -1 || !has_values(target, old_values)
        || !has_capacity(target, size) || !has_values(source, expected)
        || source.num_stored_elements() != 2
        || (size != 0 && old_first != &target[0]))
      return false;
    target = source;
    if (!has_values(target, expected) || !has_values(source, expected))
      return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000286
*/
bool
check_resize(dimension_type old_size, dimension_type old_capacity,
             dimension_type new_size, dimension_type new_capacity) {
  Dense_Row row(old_size, old_capacity);
  std::vector<Coefficient> expected(old_size);
#if PPL_COEFFICIENT_BITS == 0
  std::vector<const mp_limb_t*> limbs(old_size);
#endif
  for (dimension_type i = 0; i != old_size; ++i) {
    const int value = static_cast<int>(i) + 1;
    row[i] = expected[i] = coefficient(i % 2 == 0 ? value : -value);
#if PPL_COEFFICIENT_BITS == 0
    limbs[i] = mpz_limbs_read(row[i].get_mpz_t());
#endif
  }
  Coefficient* const old_first = old_size != 0 ? &row[0] : nullptr;
  expected.resize(new_size);
  nout << "dense resize: size " << old_size << ", capacity " << old_capacity
       << " -> size " << new_size << ", capacity " << new_capacity << endl;
  const long allocations = new_capacity != 0 && new_capacity != old_capacity;
  Test_Allocation::countdown = allocations;
  try {
    row.resize(new_size, new_capacity);
  }
  catch (...) {
    Test_Allocation::countdown = -1;
    throw;
  }
  const long remaining = Test_Allocation::countdown;
  Test_Allocation::countdown = -1;
  if (remaining != 0 || !has_values(row, expected)
      || !has_capacity(row, new_capacity)
      || (old_capacity == new_capacity && old_size != 0 && new_size != 0
          && old_first != &row[0]))
    return false;
#if PPL_COEFFICIENT_BITS == 0
  // A capacity change transfers retained coefficients without copying limbs.
  for (dimension_type i = 0; i != std::min(old_size, new_size); ++i) {
    if (mpz_limbs_read(row[i].get_mpz_t()) != limbs[i])
      return false;
  }
#endif
  // Erased values must not reappear when the row grows within its capacity.
  const dimension_type kept = new_size / 2;
  row.resize(kept, new_capacity);
  row.resize(new_size, new_capacity);
  for (dimension_type i = kept; i != new_size; ++i)
    expected[i] = 0;
  return has_values(row, expected) && has_capacity(row, new_capacity);
}

/*!
  @verifies PPL-SPEC-000286
*/
bool
test_resizes(bool same_capacity) {
  const std::array<dimension_type, 5> old_capacities = {{0, 1, 2, 4, 8}};
  const std::array<dimension_type, 6> new_capacities = {{0, 1, 2, 4, 6, 8}};
  for (dimension_type old_capacity : old_capacities) {
    for (dimension_type old_size = 0; old_size <= old_capacity; ++old_size) {
      for (dimension_type new_capacity : new_capacities) {
        if ((old_capacity == new_capacity) != same_capacity)
          continue;
        for (dimension_type new_size = 0; new_size <= new_capacity; ++new_size) {
          if (!check_resize(old_size, old_capacity, new_size, new_capacity))
            return false;
        }
      }
    }
  }
  return true;
}

/*! Checks explicit capacity/size histories.
    @verifies PPL-SPEC-000286 Checks explicit capacity/size histories.
*/
bool
resize_dense_rows_with_allocation_success() {
  return test_resizes(true);
}

/*! Checks recoverable allocation-failure target states.
    @verifies PPL-SPEC-000286 Checks recoverable allocation-failure target states.
*/
bool
resize_dense_rows_with_allocation_failure() {
  return test_resizes(false);
}

/*!
  \brief Check weighted backend equality against literal coefficient tables.
  \tparam Row Coefficient-row type used by the exact vector control.
  \param expression Affine expression supplied to the operation or model.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001626
*/
template <typename Row>
bool
has_expression_values(const Linear_Expression_Impl<Row>& expression,
                      const std::vector<int>& expected) {
  if (!expression.OK() || expression.space_dimension() + 1 != expected.size()
      || expression.inhomogeneous_term() != expected[0])
    return false;
  for (dimension_type i = 1; i != expected.size(); ++i) {
    if (expression.coefficient(Variable(i - 1)) != expected[i])
      return false;
  }
  return true;
}

/*!
  \brief Check weighted backend equality against literal coefficient tables.
  \tparam Row1 Coefficient-row type used by the exact vector control.
  \tparam Row2 Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001626
*/
template <typename Row1, typename Row2>
bool
scaled_expression_equalities() {
  struct Case {
    // Index 0 is the constant term; the remaining entries are coefficients.
    std::vector<int> left;
    std::vector<int> right;
    int left_scale;
    int right_scale;
    dimension_type start;
    dimension_type end;
    bool equal;
  };
  const std::array<Case, 12> cases = {{
    {{0}, {0}, 3, -2, 0, 1, true},
    {{2}, {3}, 3, 2, 0, 1, true},
    {{2}, {3}, 2, 1, 0, 1, false},
    {{2, -4}, {-3, 6}, 3, -2, 0, 2, true},
    {{2, -4, 0, 6, -2}, {3, -6, 0, 9, -3}, 3, 2, 0, 5, true},
    {{2, -4, 0, 6, -2}, {3, -6, 1, 9, -3}, 3, 2, 0, 5, false},
    {{2, -4, 0, 6, -2}, {3, -6, 0, 9, -2}, 3, 2, 0, 5, false},
    {{2, -4, 0, 6, -2}, {7, -6, 0, 9, 5}, 3, 2, 1, 4, true},
    {{2, -4, 0, 6, -2}, {3, -6, 1, 9, -2}, 3, 2, 2, 2, true},
    {{2, -4}, {0, 0}, 0, 2, 0, 2, true},
    {{2, -4}, {2, -4}, 0, 2, 0, 2, false},
    {{2, -4}, {3, 6}, 0, 0, 0, 2, true}
  }};
  unsigned int case_id = 0;
  for (const Case& c : cases) {
    // The comparison interval must be valid for both coefficient rows.
    if (c.left.empty() || c.left.size() != c.right.size()
        || c.start > c.end || c.end > c.left.size())
      return false;
    Linear_Expression_Impl<Row1> x;
    Linear_Expression_Impl<Row2> y;
    x.set_space_dimension(c.left.size() - 1);
    y.set_space_dimension(c.right.size() - 1);
    x.set_inhomogeneous_term(c.left[0]);
    y.set_inhomogeneous_term(c.right[0]);
    for (dimension_type i = 1; i != c.left.size(); ++i) {
      x.set_coefficient(Variable(i - 1), c.left[i]);
      y.set_coefficient(Variable(i - 1), c.right[i]);
    }
    const Coefficient c1 = c.left_scale;
    const Coefficient c2 = c.right_scale;
    const Coefficient one = 1;
    const Linear_Expression_Impl<Row1> copy(x);
    const Linear_Expression_Interface& y_interface = y;
    // Literal weighted equality, its symmetric form, and interface dispatch
    // must agree, regardless of explicit or implicit zero coefficients.
    const bool ok = x.is_equal_to(y, c1, c2, c.start, c.end) == c.equal
      && y.is_equal_to(x, c2, c1, c.start, c.end) == c.equal
      && x.is_equal_to(y_interface, c1, c2, c.start, c.end) == c.equal
      && x.is_equal_to(x, one, one, c.start, c.end)
      && x.is_equal_to(copy, one, one, c.start, c.end)
      && has_expression_values(x, c.left)
      && has_expression_values(y, c.right)
      && has_expression_values(copy, c.left);
    nout << "scaled expression equality: representations "
         << x.representation() << ", " << y.representation()
         << ", case " << case_id++ << endl;
    if (!ok)
      return false;
  }
  return true;
}

/*!
  \brief Check weighted backend equality against literal coefficient tables.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001626
*/
bool
test_proportional_equalities() {
  return scaled_expression_equalities<Dense_Row, Dense_Row>()
    && scaled_expression_equalities<Dense_Row, Sparse_Row>()
    && scaled_expression_equalities<Sparse_Row, Dense_Row>()
    && scaled_expression_equalities<Sparse_Row, Sparse_Row>();
}




/*!
  \brief Check empty sparse-to-dense row copying.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
empty_sparse_to_dense_constructor() {
  Sparse_Row source(0);
  nout << "empty sparse-to-dense: before constructor" << std::endl;
  Dense_Row actual(source);
  nout << "empty sparse-to-dense: after constructor" << std::endl;
  // The literal source is the empty sequence and must copy as such.
  return actual.size() == 0 && actual.OK()
    && source.size() == 0 && source.OK();
}
/*! Checks empty row construction and storage capacity.
    @verifies PPL-SPEC-000282 Checks empty row construction and storage capacity.
    @verifies PPL-SPEC-000284 Checks empty owning copies.
*/
bool
dense_empty_copy_with_zero_capacity() {
  const Dense_Row source;
  const Dense_Row reserved_source(0, 4);
  const Dense_Row copy(source, 0);
  const Dense_Row reserved_copy(reserved_source, 0);
  return has_values(copy, {}) && has_capacity(copy, 0)
    && copy.begin() == copy.end()
    && has_values(reserved_copy, {}) && has_capacity(reserved_copy, 0)
    && reserved_copy.begin() == reserved_copy.end()
    && has_values(source, {}) && has_capacity(source, 0)
    && has_values(reserved_source, {}) && has_capacity(reserved_source, 4);
}

/*!
  \brief Check dense zero-size capacity copies own independent storage.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
dense_copy_with_zero_size_and_capacity() {
  const Dense_Row source;
  Dense_Row nonempty(3);
  nonempty[0] = 2;
  nonempty[1] = -3;
  nonempty[2] = 5;
  const Dense_Row copy(source, 0, 0);
  const Dense_Row truncated(nonempty, 0, 0);
  return has_values(copy, {}) && has_capacity(copy, 0)
    && copy.begin() == copy.end()
    && has_values(truncated, {}) && has_capacity(truncated, 0)
    && truncated.begin() == truncated.end()
    && has_values(source, {})
    && has_values(nonempty, {2, -3, 5});
}

/*!
  \brief Check dense row cursor positions and borrowed coefficient identity.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000289
*/
bool
dense_postfix_cursors_and_storage_owned_views() {
  Dense_Row row(4, 6);
  row[0] = 2;
  row[2] = -5;
  row[3] = 11;
  auto cursor = row.begin();
  const auto first = cursor++;
  if (first.index() != 0 || *first != 2
      || cursor.index() != 1 || *cursor != 0)
    return false;
  const auto second = cursor--;
  if (second.index() != 1 || *second != 0
      || cursor.index() != 0 || *cursor != 2)
    return false;
  const Dense_Row& view = row;
  auto read = view.begin();
  const auto old_read = read++;
  if (old_read.index() != 0 || *old_read != 2 || read.index() != 1)
    return false;
  read = view.end();
  const auto old_end = read--;
  if (old_end != view.end() || read.index() != 3 || *read != 11)
    return false;
  ++cursor;
  Coefficient& borrowed = *cursor;
  *cursor = -7;
  ++cursor;
  if (borrowed != -7 || *cursor != -5
      || !has_values(row, {2, -7, -5, 11}))
    return false;
  auto last = row.end();
  --last;
  row.swap_coefficients(row.begin(), last);
  if (!has_values(row, {11, -7, -5, 2}) || row.reset(last) != row.end())
    return false;
  row.reset(0, 0);
  row.reset(2, row.size());
  if (!has_values(row, {11, -7, 0, 0}))
    return false;
  row.clear();
  row.shrink(0);
  if (row.begin() != row.end() || view.begin() != view.end())
    return false;
  row.expand_within_capacity(4);
  return has_values(row, {0, 0, 0, 0}) && has_capacity(row, 6);
}



/*!
  \brief Check dense row cursor positions and borrowed coefficient identity.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000289
*/
bool
dense_const_standard_distance_and_reverse_iteration() {
  Dense_Row row(3);
  row[0] = 2;
  row[1] = -5;
  row[2] = 11;
  const Dense_Row& view = row;
  typedef Dense_Row::const_iterator Iterator;
  static_assert(std::is_same<std::iterator_traits<Iterator>::iterator_category,
                             std::bidirectional_iterator_tag>::value,
                "Dense_Row const iterators have a bidirectional category");
  if (std::distance(view.begin(), view.end()) != 3)
    return false;
  std::reverse_iterator<Iterator> reverse(view.end());
  const std::reverse_iterator<Iterator> finish(view.begin());
  const Coefficient& last = *reverse;
  if (last != 11)
    return false;
  ++reverse;
  // Dereferencing the adaptor borrows the row's live coefficient, which
  // remains valid when the adaptor advances.
  if (*reverse != -5 || last != 11)
    return false;
  ++reverse;
  if (*reverse != 2)
    return false;
  ++reverse;
  return reverse == finish && last == 11 && has_values(row, {2, -5, 11});
}


/*! Checks literal positive-GCD vector quotients.
    @verifies PPL-SPEC-000296 Checks literal positive-GCD vector quotients.
*/
bool
dense_normalization_literal_gcd_cases() {
  struct Case {
    std::vector<Coefficient> input;
    std::vector<Coefficient> expected;
  };
  const std::vector<Case> cases = {
    {{}, {}}, {{0, 0, 0}, {0, 0, 0}},
    {{0, -12, 0, 0}, {0, -1, 0, 0}},
    {{-6, 0, 9, 0, -15}, {-2, 0, 3, 0, -5}},
    {{6, -10, 15, 0}, {6, -10, 15, 0}},
    {{12, 18, -30, 0, 42}, {2, 3, -5, 0, 7}}
  };
  for (const Case& c : cases) {
    Dense_Row row(c.input.size(), c.input.size() + 3);
    for (dimension_type i = 0; i != row.size(); ++i)
      row[i] = c.input[i];
    row.normalize();
    if (!has_values(row, c.expected)
        || !has_capacity(row, c.input.size() + 3))
      return false;
    // A primitive integer vector remains primitive after a second pass.
    row.normalize();
    if (!has_values(row, c.expected))
      return false;
  }
#if PPL_COEFFICIENT_BITS == 0
  Dense_Row large(4);
  large[0] = coefficient(-6);
  large[2] = coefficient(9);
  large[3] = coefficient(-15);
  large.normalize();
  if (!has_values(large, {-2, 0, 3, -5}))
    return false;
#endif
  return true;
}

/*!
  \brief Check dense row reset windows preserve outside coordinates.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000293
*/
bool
dense_all_reset_windows_and_storage_reuse() {
  for (dimension_type size = 0; size != 9; ++size) {
    for (dimension_type first = 0; first <= size; ++first) {
      for (dimension_type last = first; last <= size; ++last) {
        Dense_Row row(size, size + 2);
        std::vector<Coefficient> expected(size);
        for (dimension_type i = 0; i != size; ++i)
          row[i] = expected[i] = coefficient(static_cast<int>(i) + 1);
        row.reset(first, last);
        for (dimension_type i = first; i != last; ++i)
          expected[i] = 0;
        if (!has_values(row, expected) || !has_capacity(row, size + 2))
          return false;
        row.clear();
        if (!has_values(row, std::vector<Coefficient>(size, Coefficient(0))))
          return false;
        row.expand_within_capacity(size + 2);
        if (!has_values(row, std::vector<Coefficient>(size + 2, Coefficient(0))))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check dense sized copies preserve independent literal prefixes.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
dense_sized_copy_prefixes_and_independence() {
  for (dimension_type source_size = 0; source_size != 9; ++source_size) {
    Dense_Row source(source_size, source_size + 3);
    std::vector<Coefficient> original(source_size);
    for (dimension_type i = 0; i != source_size; ++i)
      source[i] = original[i] = coefficient(static_cast<int>(i) - 4);
    for (dimension_type size = 0; size != 11; ++size) {
      for (dimension_type extra : {dimension_type(0), dimension_type(3)}) {
        Dense_Row copied(source, size, size + extra);
        std::vector<Coefficient> expected(size);
        for (dimension_type i = 0; i < source_size && i < size; ++i)
          expected[i] = original[i];
        if (!has_values(copied, expected) || !has_capacity(copied, size + extra))
          return false;
        if (size != 0) {
          copied[0] = 97;
          if (!has_values(source, original))
            return false;
        }
        copied.resize(0, 0);
        copied.resize(2);
        if (!copied.OK() || copied.size() != 2
            || copied[0] != 0 || copied[1] != 0
            || !has_values(source, original))
          return false;
      }
    }
  }
  return true;
}

/*!
  \brief Check dense row records replace owned values and preserve input
    framing.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001628
*/
bool
dense_ascii_replacement_and_trailing_input() {
  const std::vector<std::vector<Coefficient>> cases = {
    {}, {0}, {0, -3, 0, 7}, {coefficient(-5), 0, coefficient(11)}};
  Dense_Row loaded(9, 12);
  loaded[8] = coefficient(17);
  for (const auto& values : cases) {
    Dense_Row source(values.size());
    for (dimension_type i = 0; i != source.size(); ++i)
      source[i] = values[i];
    std::ostringstream dumped;
    source.ascii_dump(dumped);
    std::istringstream input(dumped.str() + " trailing");
    if (!loaded.ascii_load(input) || !has_values(loaded, values)
        || !has_values(source, values))
      return false;
    std::string trailing;
    if (!(input >> trailing) || trailing != "trailing")
      return false;
  }
  return true;
}

/*! Checks rejected incomplete input and later successful replacement.
    @verifies PPL-SPEC-000301 Checks rejected incomplete input and later successful replacement.
*/
bool
dense_ascii_incomplete_input_and_retry() {
  const std::vector<std::string> incomplete = {
    "", "wrong 3 1 2 3", "size", "size nope", "size 3",
    "size 3 1", "size 3 1 2", "size 3 1 2 nope"};
  for (const std::string& text : incomplete) {
    Dense_Row row(5);
    row[4] = coefficient(23);
    std::istringstream failed(text);
    if (row.ascii_load(failed) || !row.OK())
      return false;
    // Failure need not preserve contents: valid replacement must still work.
    std::istringstream replacement("size 4 0 -7 0 11");
    if (!row.ascii_load(replacement) || !has_values(row, {0, -7, 0, 11}))
      return false;
  }
  return true;
}

/*!
  \brief Prefixes include the empty row, isolated zeroes, both signs and
    cancellation. These are literal coefficientwise results, independent of
    row iteration.
  \tparam Operation Callable type applying the selected operation or
    independent check.
  \param answer Expected answer of the independently modeled query.
  \param operation Operation index selected by the independent model.
  \param product Independent Cartesian product model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
template <typename Operation>
bool
dense_combine_literal_prefixes(const std::array<int, 6>& answer,
                              const Operation& operation, bool product) {
  const std::array<int, 6> left = {{0, -2, 3, -5, 0, 7}};
  const std::array<int, 6> right = {{4, 0, -4, 3, 0, 0}};
  const unsigned int passes = PPL_COEFFICIENT_BITS == 0 ? 2 : 1;
  for (unsigned int pass = 0; pass != passes; ++pass) {
    Coefficient scale = 1;
#if PPL_COEFFICIENT_BITS == 0
    if (pass != 0)
      mpz_mul_2exp(scale.get_mpz_t(), scale.get_mpz_t(), 256);
#endif
    for (dimension_type size = 0; size <= left.size(); ++size) {
      Dense_Row x(size);
      Dense_Row y(size);
      std::vector<Coefficient> original_y(size);
      std::vector<Coefficient> expected(size);
      for (dimension_type i = 0; i != size; ++i) {
        x[i] = Coefficient(left[i]) * scale;
        y[i] = Coefficient(right[i]) * scale;
        original_y[i] = y[i];
        expected[i] = Coefficient(answer[i]) * scale;
        if (product)
          expected[i] *= scale;
      }
      operation(x, y);
      if (!has_values(x, expected) || !has_values(y, original_y))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check dense callback combinations against literal signed vectors.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
dense_combine_needs_first_literal_products() {
  // g(x,y)=x*y is zero whenever x is zero; f(x)=g(x,0)=0.
  const auto operation = [](Dense_Row& x, const Dense_Row& y) {
    const auto f = [](Coefficient& a) { a = 0; };
    const auto g = [](Coefficient& a,
                      Coefficient_traits::const_reference b) { a *= b; };
    x.combine_needs_first(y, f, g);
  };
  return dense_combine_literal_prefixes({{0, 0, -12, -15, 0, 0}},
                                       operation, true);
}

/*!
  \brief Check dense callback combinations against literal signed vectors.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
dense_combine_needs_second_literal_sums() {
  // g(x,y)=x+3*y leaves x unchanged when y is zero; h(0,y)=3*y.
  const auto operation = [](Dense_Row& x, const Dense_Row& y) {
    const auto g = [](Coefficient& a,
                      Coefficient_traits::const_reference b) { a += 3*b; };
    const auto h = [](Coefficient& a,
                      Coefficient_traits::const_reference b) { a = 3*b; };
    x.combine_needs_second(y, g, h);
  };
  return dense_combine_literal_prefixes({{12, -2, -9, 4, 0, 7}},
                                       operation, false);
}

/*!
  \brief Check dense callback combinations against literal signed vectors.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000297
*/
bool
dense_combine_literal_signed_differences() {
  // g(x,y)=2*x-3*y; f(x)=2*x and h(0,y)=-3*y agree at absent entries.
  const auto operation = [](Dense_Row& x, const Dense_Row& y) {
    const auto f = [](Coefficient& a) { a *= 2; };
    const auto g = [](Coefficient& a,
                      Coefficient_traits::const_reference b) {
      a *= 2;
      a -= 3*b;
    };
    const auto h = [](Coefficient& a,
                      Coefficient_traits::const_reference b) { a = -3*b; };
    x.combine(y, f, g, h);
  };
  return dense_combine_literal_prefixes({{-12, -4, 18, -19, 0, 14}},
                                       operation, false);
}

/*!
  \brief Check expression-view coefficient subsets and common-variable
    support ranges.
  \tparam Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001568
*/
template <typename Row>
bool
expression_free_coefficient_index_subsets() {
  Linear_Expression_Impl<Row> expression(Coefficient(2));
  expression.set_space_dimension(5);
  expression.set_coefficient(Variable(1), Coefficient(-3));
  expression.set_coefficient(Variable(3), Coefficient(5));
  // Row index zero is the constant; variable i occupies row index i+1.
  const std::array<int, 6> coefficients = {{2, 0, -3, 0, 5, 0}};
  for (unsigned int mask = 0; mask != 64; ++mask) {
    std::set<dimension_type> candidates;
    std::set<dimension_type> expected;
    for (dimension_type i = 0; i != coefficients.size(); ++i) {
      if ((mask & (1U << i)) != 0) {
        candidates.insert(i);
        if (coefficients[i] == 0)
          expected.insert(i);
      }
    }
    expression.has_a_free_dimension_helper(candidates);
    if (candidates != expected || !expression.OK())
      return false;
  }
  // A zero-dimensional expression still has its constant coefficient.
  Linear_Expression_Impl<Row> zero;
  std::set<dimension_type> constant = {0};
  zero.has_a_free_dimension_helper(constant);
  return constant == std::set<dimension_type>{0} && zero.OK();
}

/*!
  \brief Check expression-view coefficient subsets and common-variable
    support ranges.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001568
*/
bool
dense_expression_free_coefficient_index_subsets() {
  return expression_free_coefficient_index_subsets<Dense_Row>();
}

/*!
  \brief Check expression-view coefficient subsets and common-variable
    support ranges.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001568
*/
bool
sparse_expression_free_coefficient_index_subsets() {
  return expression_free_coefficient_index_subsets<Sparse_Row>();
}

/*!
  \brief Check expression-view coefficient subsets and common-variable
    support ranges.
  \tparam Left_Row Coefficient-row type used by the exact vector control.
  \tparam Right_Row Coefficient-row type used by the exact vector control.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001568
*/
template <typename Left_Row, typename Right_Row>
bool
expression_common_variable_support_ranges() {
  for (unsigned int left = 0; left != 32; ++left) {
    Linear_Expression_Impl<Left_Row> x(Coefficient(11));
    x.set_space_dimension(5);
    for (dimension_type i = 0; i != 5; ++i) {
      if ((left & (1U << i)) != 0)
        x.set_coefficient(Variable(i), Coefficient(i % 2 == 0 ? 2 : -3));
    }
    for (unsigned int right = 0; right != 32; ++right) {
      Linear_Expression_Impl<Right_Row> y(Coefficient(-7));
      y.set_space_dimension(5);
      for (dimension_type i = 0; i != 5; ++i) {
        if ((right & (1U << i)) != 0)
          y.set_coefficient(Variable(i), Coefficient(i % 2 == 0 ? -5 : 7));
      }
      const Linear_Expression_Interface& dispatched_y = y;
      for (dimension_type first = 0; first != 6; ++first) {
        for (dimension_type last = first; last != 6; ++last) {
          // A variable is common exactly when both support masks contain it.
          // The constant terms are nonzero, but lie outside every such range.
          const unsigned int range = ((1U << last) - 1U)
            ^ ((1U << first) - 1U);
          const bool expected = (left & right & range) != 0;
          if (x.have_a_common_variable(y, Variable(first), Variable(last))
                != expected
              || x.have_a_common_variable(dispatched_y,
                                          Variable(first), Variable(last))
                   != expected)
            return false;
        }
      }
      if (!x.OK() || !y.OK())
        return false;
    }
  }
  return true;
}

/*!
  \brief Check expression-view coefficient subsets and common-variable
    support ranges.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001568
*/
bool
dense_dense_expression_common_variable_ranges() {
  return expression_common_variable_support_ranges<Dense_Row, Dense_Row>();
}

/*!
  \brief Check expression-view coefficient subsets and common-variable
    support ranges.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001568
*/
bool
dense_sparse_expression_common_variable_ranges() {
  return expression_common_variable_support_ranges<Dense_Row, Sparse_Row>();
}

/*!
  \brief Check expression-view coefficient subsets and common-variable
    support ranges.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001568
*/
bool
sparse_dense_expression_common_variable_ranges() {
  return expression_common_variable_support_ranges<Sparse_Row, Dense_Row>();
}

/*!
  \brief Check expression-view coefficient subsets and common-variable
    support ranges.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001568
*/
bool
sparse_sparse_expression_common_variable_ranges() {
  return expression_common_variable_support_ranges<Sparse_Row, Sparse_Row>();
}

/*!
  \brief Check constraint expression views expose the intended affine
    coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001566
  @verifies PPL-SPEC-001567
  @verifies PPL-SPEC-001568
*/
bool
constraint_expression_adaptor_rows_and_supports() {
  const Variable A(0), B(1), C(2);
  for (Representation rep : {DENSE, SPARSE}) {
    const Linear_Expression expression(2*A - 3*B + 0*C + 5, rep);
    Constraint constraints[] = {expression >= 0, expression > 0};
    for (Constraint& constraint : constraints) {
      constraint.set_representation(rep);
      const Constraint original(constraint);
      const auto view = constraint.expression();
      Dense_Row dense(7);
      Sparse_Row sparse(7);
      view.get_row(dense);
      view.get_row(sparse);
      // A strict constraint's epsilon coefficient must be hidden too.
      if (!has_values(dense, {5, 2, -3, 0})
          || !has_values(sparse, {5, 2, -3, 0}))
        return false;
      std::set<dimension_type> candidates = {0, 1, 2, 3};
      view.has_a_free_dimension_helper(candidates);
      if (candidates != std::set<dimension_type>{3})
        return false;
      candidates.clear();
      view.has_a_free_dimension_helper(candidates);
      if (!candidates.empty())
        return false;
      Linear_Expression other(7 + 4*C, rep == DENSE ? SPARSE : DENSE);
      if (view.have_a_common_variable(other, A, Variable(3)))
        return false;
      other.set_coefficient(B, -11);
      for (dimension_type first = 0; first != 4; ++first) {
        for (dimension_type last = first; last != 4; ++last) {
          // Only B has a nonzero coefficient in both expressions.
          const bool expected = first <= 1 && 1 < last;
          if (view.have_a_common_variable(other, Variable(first), Variable(last))
                != expected)
            return false;
        }
      }
      if (constraint != original || !constraint.OK() || !other.OK())
        return false;
    }
  }
  return true;
}

/*!
  \brief Every result below is a literal integer vector; scaling all row
    values by coefficient()'s common factor preserves these linear identities
    exactly.
  @verifies PPL-SPEC-000298
*/
struct Row_Combination_Case {
  int left_scale;
  int right_scale;
  std::array<int, 5> full;
};

/*!
  \brief Check whole dense/sparse row combinations against literal vectors.
  @verifies PPL-SPEC-000298
*/
const std::array<Row_Combination_Case, 6> row_combination_cases = {{
  {1, 1, {{2, 7, 0, 5, -4}}},
  {1, -1, {{2, -7, -6, 5, 4}}},
  {1, 3, {{2, 21, 6, 5, -12}}},
  {-2, 1, {{-4, 7, 9, -10, -4}}},
  {-2, -1, {{-4, -7, 3, -10, 4}}},
  {2, -3, {{4, -21, -15, 10, 12}}}
}};

/*!
  @verifies PPL-SPEC-000284
*/
std::vector<Coefficient>
scaled_literal_row(const std::array<int, 5>& values) {
  std::vector<Coefficient> result;
  for (int value : values)
    result.push_back(coefficient(value));
  return result;
}

/*!
  @verifies PPL-SPEC-000284
*/
template <typename Row>
void
set_literal_row(Row& row, const std::vector<Coefficient>& values) {
  for (dimension_type i = 0; i != values.size(); ++i) {
    if (values[i] != 0)
      row[i] = values[i];
  }
}

/*!
  \brief Check whole dense/sparse row combinations against literal vectors.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000298
*/
bool
dense_whole_member_combinations_literal_signed_vectors() {
  const std::vector<Coefficient> left = scaled_literal_row({{2, 0, -3, 5, 0}});
  const std::vector<Coefficient> right = scaled_literal_row({{0, 7, 3, 0, -4}});
  for (const Row_Combination_Case& c : row_combination_cases) {
    Dense_Row target(5), donor(5);
    set_literal_row(target, left);
    set_literal_row(donor, right);
    const Coefficient c1(c.left_scale), c2(c.right_scale);
    target.linear_combine(donor, c1, c2);
    if (!has_values(target, scaled_literal_row(c.full))
        || !has_values(donor, right) || c1 != c.left_scale
        || c2 != c.right_scale)
      return false;
  }
  return true;
}

/*!
  \brief Check whole dense/sparse row combinations against literal vectors.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000298
*/
bool
sparse_whole_free_combinations_literal_signed_vectors() {
  const std::vector<Coefficient> left = scaled_literal_row({{2, 0, -3, 5, 0}});
  const std::vector<Coefficient> right = scaled_literal_row({{0, 7, 3, 0, -4}});
  for (const Row_Combination_Case& c : row_combination_cases) {
    Sparse_Row target(5), donor(5);
    set_literal_row(target, left);
    set_literal_row(donor, right);
    const Coefficient c1(c.left_scale), c2(c.right_scale);
    Parma_Polyhedra_Library::linear_combine(target, donor, c1, c2);
    if (!has_values(target, scaled_literal_row(c.full))
        || !has_values(donor, right) || c1 != c.left_scale
        || c2 != c.right_scale)
      return false;
  }
  return true;
}

/*!
  \brief Check range-limited row combinations preserve every outside
    coordinate.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000299
*/
bool
dense_range_free_combinations_preserve_outside_columns() {
  const std::vector<Coefficient> left = scaled_literal_row({{2, 0, -3, 5, 0}});
  const std::vector<Coefficient> right = scaled_literal_row({{0, 7, 3, 0, -4}});
  for (const Row_Combination_Case& c : row_combination_cases) {
    Dense_Row target(5), donor(5);
    set_literal_row(target, left);
    set_literal_row(donor, right);
    const Coefficient c1(c.left_scale), c2(c.right_scale);
    Parma_Polyhedra_Library::linear_combine(target, donor, c1, c2, 1, 4);
    std::vector<Coefficient> expected = scaled_literal_row(c.full);
    expected[0] = coefficient(2);
    expected[4] = 0;
    if (!has_values(target, expected) || !has_values(donor, right)
        || c1 != c.left_scale || c2 != c.right_scale)
      return false;
  }
  return true;
}

/*!
  \brief Check range-limited row combinations preserve every outside
    coordinate.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000299
*/
bool
sparse_range_free_combinations_preserve_outside_columns() {
  const std::vector<Coefficient> left = scaled_literal_row({{2, 0, -3, 5, 0}});
  const std::vector<Coefficient> right = scaled_literal_row({{0, 7, 3, 0, -4}});
  for (const Row_Combination_Case& c : row_combination_cases) {
    Sparse_Row target(5), donor(5);
    set_literal_row(target, left);
    set_literal_row(donor, right);
    const Coefficient c1(c.left_scale), c2(c.right_scale);
    Parma_Polyhedra_Library::linear_combine(target, donor, c1, c2, 1, 4);
    std::vector<Coefficient> expected = scaled_literal_row(c.full);
    expected[0] = coefficient(2);
    expected[4] = 0;
    if (!has_values(target, expected) || !has_values(donor, right)
        || c1 != c.left_scale || c2 != c.right_scale)
      return false;
  }
  return true;
}

/*!
  \brief Check range-limited row combinations preserve every outside
    coordinate.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000299
*/
bool
empty_row_combinations_are_identities() {
  const std::vector<Coefficient> left = scaled_literal_row({{2, 0, -3, 5, 0}});
  const std::vector<Coefficient> right = scaled_literal_row({{0, 7, 3, 0, -4}});
  const Coefficient c1(-2), c2(3);
  Dense_Row dense(5), dense_donor(5);
  Sparse_Row sparse(5), sparse_donor(5);
  set_literal_row(dense, left);
  set_literal_row(dense_donor, right);
  set_literal_row(sparse, left);
  set_literal_row(sparse_donor, right);
  for (dimension_type at : {dimension_type(0), dimension_type(2), dimension_type(5)}) {
    Parma_Polyhedra_Library::linear_combine(dense, dense_donor, c1, c2, at, at);
    Parma_Polyhedra_Library::linear_combine(sparse, sparse_donor, c1, c2, at, at);
    if (!has_values(dense, left) || !has_values(sparse, left)
        || !has_values(dense_donor, right) || !has_values(sparse_donor, right))
      return false;
  }
  Dense_Row empty_dense(0), empty_dense_donor(0);
  Sparse_Row empty_sparse(0), empty_sparse_donor(0);
  empty_dense.linear_combine(empty_dense_donor, c1, c2);
  Parma_Polyhedra_Library::linear_combine(empty_dense, empty_dense_donor, c1, c2);
  Parma_Polyhedra_Library::linear_combine(empty_sparse, empty_sparse_donor, c1, c2);
  Parma_Polyhedra_Library::linear_combine(empty_dense, empty_dense_donor, c1, c2, 0, 0);
  Parma_Polyhedra_Library::linear_combine(empty_sparse, empty_sparse_donor, c1, c2, 0, 0);
  return has_values(empty_dense, {}) && has_values(empty_dense_donor, {})
    && has_values(empty_sparse, {}) && has_values(empty_sparse_donor, {})
    && c1 == -2 && c2 == 3;
}

/*!
  \brief Check hinted coefficient access and dense const cursor conversion.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000288
  @verifies PPL-SPEC-000289
  @verifies PPL-SPEC-000291
*/
bool
dense_hinted_access_and_const_iterator_conversion() {
  const std::vector<Coefficient> initial = scaled_literal_row({{2, 0, -3, 5, 0}});
  Dense_Row row(5);
  set_literal_row(row, initial);
  const Dense_Row& view = row;
  for (dimension_type i = 0; i != 5; ++i) {
    const Dense_Row::iterator position = row.find(row.begin(), i);
    const Dense_Row::iterator lower = row.lower_bound(row.begin(), i);
    const Dense_Row::const_iterator converted = position;
    const Dense_Row::const_iterator found = view.find(view.begin(), i);
    const Dense_Row::const_iterator bound = view.lower_bound(view.begin(), i);
    if (position.index() != i || lower != position || converted != found
        || found != bound || !position.OK() || !converted.OK())
      return false;
    if (*position != initial[i] || *lower != initial[i]
        || *converted != initial[i] || *found != initial[i])
      return false;
  }
  const Dense_Row::const_iterator converted_end = row.end();
  if (row.lower_bound(row.end(), row.size()) != row.end()
      || view.lower_bound(view.begin(), view.size()) != view.end()
      || converted_end != view.end())
    return false;
  const Coefficient inserted = coefficient(7);
  Dense_Row::iterator position = row.insert(row.begin(), 1, inserted);
  if (position.index() != 1 || *position != inserted || inserted != coefficient(7))
    return false;
  position = row.insert(row.begin(), 4);
  if (position.index() != 4 || *position != 0)
    return false;
  *position = coefficient(-4);
  const Dense_Row::const_iterator borrowed = row.find(row.begin(), 2);
  row[2] = coefficient(11);
  return *borrowed == coefficient(11)
    && has_values(row, scaled_literal_row({{2, 7, 11, 5, -4}}));
}

/*! Checks storage-accounting identities and size invariants.
    @verifies PPL-SPEC-000303 Checks storage-accounting identities and size invariants.
*/
bool
dense_known_capacity_memory_lower_bounds_and_size_checks() {
  Dense_Row empty(0, 0);
  if (!empty.OK(0) || empty.external_memory_in_bytes(0) != 0
      || empty.total_memory_in_bytes(0) != sizeof(Dense_Row)
      || empty.total_memory_in_bytes() != sizeof(Dense_Row))
    return false;
  Dense_Row row(4, 8);
  const memory_size_type backing_minimum = 8 * sizeof(Coefficient);
  if (!row.OK(4) || row.external_memory_in_bytes(8) < backing_minimum
      || row.total_memory_in_bytes(8) < backing_minimum + sizeof(Dense_Row))
    return false;
#if PPL_COEFFICIENT_BITS == 0
  // A positive 8193-bit magnitude needs at least 1024 separately owned bytes.
  row[1] = 1;
  mpz_mul_2exp(row[1].get_mpz_t(), row[1].get_mpz_t(), 8192);
  if (row.external_memory_in_bytes(8) < backing_minimum + 1024
      || row.total_memory_in_bytes(8) < backing_minimum + 1024 + sizeof(Dense_Row))
    return false;
#endif
  row.shrink(0);
  if (!row.OK(0) || row.external_memory_in_bytes(8) < backing_minimum
      || row.total_memory_in_bytes(8) < backing_minimum + sizeof(Dense_Row))
    return false;
  row.expand_within_capacity(4);
  return row.OK(4) && has_values(row, {0, 0, 0, 0})
    && row.external_memory_in_bytes(8) >= backing_minimum;
}

/*!
  \brief Check row copy capacities and mixed-storage vector equality.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
  @verifies PPL-SPEC-000300
*/
bool
sparse_capacity_compatibility_and_mixed_inequality() {
  const std::vector<Coefficient> initial = scaled_literal_row({{2, 0, -3, 5, 0}});
  Sparse_Row row(5);
  set_literal_row(row, initial);
  row.expand_within_capacity(7);
  std::vector<Coefficient> expected(initial);
  expected.resize(7);
  if (!has_values(row, expected))
    return false;
#if PPL_COEFFICIENT_BITS == 0
  row[1] = 1;
  mpz_mul_2exp(row[1].get_mpz_t(), row[1].get_mpz_t(), 8192);
  expected[1] = row[1];
#endif
  const memory_size_type coefficients_minimum
    = row.num_stored_elements() * sizeof(Coefficient);
  memory_size_type minimum = coefficients_minimum;
#if PPL_COEFFICIENT_BITS == 0
  minimum += 1024;
#endif
  if (row.external_memory_in_bytes() < minimum
      || row.total_memory_in_bytes() < minimum + sizeof(Sparse_Row))
    return false;
  for (dimension_type ignored : {dimension_type(0), dimension_type(2),
                                dimension_type(17),
                                std::numeric_limits<dimension_type>::max()}) {
    if (!row.OK(ignored)
        || row.external_memory_in_bytes(ignored) != row.external_memory_in_bytes()
        || row.total_memory_in_bytes(ignored) != row.total_memory_in_bytes())
      return false;
  }
  Dense_Row dense(row);
  if (dense != row || row != dense || !has_values(dense, expected))
    return false;
  row[6] = coefficient(-13);
  if (!(dense != row) || !(row != dense) || dense[6] != 0
      || !has_values(dense, expected))
    return false;
  expected[6] = coefficient(-13);
  return has_values(row, expected);
}

/*!
  \brief Check row iterator swaps preserve independently owned coefficients.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000285
*/
bool
dense_vector_iter_swap_transfers_owned_values_independently() {
  const std::vector<Coefficient> left = scaled_literal_row({{2, 0, -3, 5, 0}});
  const std::vector<Coefficient> right = scaled_literal_row({{0, 7, 3, 0, -4}});
  Dense_Row donor(5, 8);
  set_literal_row(donor, left);
  std::vector<Dense_Row> rows;
  rows.reserve(3);
  rows.push_back(donor);
  rows.emplace_back(5, 6);
  set_literal_row(rows[1], right);
  rows.emplace_back(2, 2);
  rows[2][0] = coefficient(11);
  rows[2][1] = coefficient(-13);
  Coefficient* const left_storage = &rows[0][0];
  Coefficient* const right_storage = &rows[1][0];
  Parma_Polyhedra_Library::iter_swap(rows.begin(), rows.begin() + 1);
  if (!has_values(rows[0], right) || !has_values(rows[1], left)
      || &rows[0][0] != right_storage || &rows[1][0] != left_storage
      || !has_values(donor, left))
    return false;
  Parma_Polyhedra_Library::iter_swap(rows.begin(), rows.begin());
  if (!has_values(rows[0], right) || !has_values(rows[1], left)
      || &rows[0][0] != right_storage || &rows[1][0] != left_storage)
    return false;
  rows[0][1] = coefficient(17);
  donor[0] = coefficient(19);
  if (!has_values(rows[0], scaled_literal_row({{0, 17, 3, 0, -4}}))
      || !has_values(rows[1], left)
      || !has_values(rows[2], {coefficient(11), coefficient(-13)}))
    return false;
  rows[0].shrink(0);
  return has_values(rows[0], {}) && has_values(rows[1], left)
    && has_values(rows[2], {coefficient(11), coefficient(-13)})
    && has_values(donor, scaled_literal_row({{19, 0, -3, 5, 0}}));
}

/*!
  \brief Check dense capacity copies and zero-filled empty regrowth.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
dense_capacity_copy_literal_coefficients() {
  for (dimension_type size = 0; size != 7; ++size) {
    Dense_Row donor(size, size + 3);
    std::vector<Coefficient> values(size);
    for (dimension_type i = 0; i != size; ++i)
      donor[i] = values[i] = coefficient(3 * static_cast<int>(i) - 7);
    for (dimension_type capacity : {size, size + 4}) {
      Dense_Row copied(donor, capacity);
      if (!has_values(copied, values) || !has_capacity(copied, capacity)
          || !has_values(donor, values))
        return false;
      if (size != 0) {
        copied[size - 1] = coefficient(29);
        if (!has_values(donor, values))
          return false;
        donor[0] = coefficient(-31);
        if (copied[0] != (size == 1 ? coefficient(29) : values[0]))
          return false;
        donor[0] = values[0];
      }
    }
  }
  return true;
}

/*! Checks owned coefficients outlive their copied source.
    @verifies PPL-SPEC-000284 Checks owned coefficients outlive their copied source.
*/
bool
dense_capacity_copy_outlives_source() {
  Dense_Row copied = [] {
    Dense_Row donor(5, 7);
    set_literal_row(donor, scaled_literal_row({{2, 0, -3, 5, -7}}));
    return Dense_Row(donor, 9);
  }();
  const std::vector<Coefficient> expected
    = scaled_literal_row({{2, 0, -3, 5, -7}});
  if (!has_values(copied, expected) || !has_capacity(copied, 9))
    return false;
  copied[2] += coefficient(11);
  std::vector<Coefficient> changed = expected;
  changed[2] = coefficient(8);
  return has_values(copied, changed);
}

/*!
  \brief Check dense capacity copies and zero-filled empty regrowth.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000284
*/
bool
dense_reserved_empty_capacity_copy_regrows_zeroes() {
  const Dense_Row donor(0, 4);
  Dense_Row copied(donor, 8);
  if (!has_values(copied, {}) || !has_capacity(copied, 8))
    return false;
  copied.expand_within_capacity(5);
  if (!has_values(copied, {0, 0, 0, 0, 0}))
    return false;
  copied[3] = coefficient(-13);
  copied.shrink(0);
  copied.expand_within_capacity(5);
  return has_values(copied, {0, 0, 0, 0, 0})
    && has_capacity(copied, 8) && has_values(donor, {})
    && has_capacity(donor, 4);
}

/*!
  \brief Check dense row assignment owns every resulting coefficient.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000285
*/
bool
dense_equal_size_assignment_owns_literal_values() {
  for (dimension_type size = 0; size != 7; ++size) {
    Dense_Row target(size, size + 2), donor(size, size + 4);
    std::vector<Coefficient> values(size);
    for (dimension_type i = 0; i != size; ++i) {
      target[i] = coefficient(17 - static_cast<int>(i));
      donor[i] = values[i] = coefficient(2 * static_cast<int>(i) - 5);
    }
    if (&(target = donor) != &target || !has_values(target, values)
        || !has_values(donor, values))
      return false;
    if (size != 0) {
      target[0] = coefficient(37);
      donor[size - 1] = coefficient(-41);
      std::vector<Coefficient> target_values = values;
      std::vector<Coefficient> donor_values = values;
      target_values[0] = coefficient(37);
      donor_values[size - 1] = coefficient(-41);
      if (!has_values(target, target_values)
          || !has_values(donor, donor_values))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check dense row assignment owns every resulting coefficient.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000285
*/
bool
dense_different_size_assignment_replaces_all_values() {
  const std::array<std::array<dimension_type, 2>, 4> sizes
    = {{{{2, 6}}, {{6, 2}}, {{0, 3}}, {{3, 0}}}};
  for (const auto& sizes_pair : sizes) {
    Dense_Row target(sizes_pair[0], sizes_pair[0] + 3);
    Dense_Row donor(sizes_pair[1], sizes_pair[1] + 4);
    std::vector<Coefficient> values(sizes_pair[1]);
    for (auto& element : target)
      element = coefficient(53);
    for (dimension_type i = 0; i != donor.size(); ++i)
      donor[i] = values[i] = coefficient(7 - 3 * static_cast<int>(i));
    if (&(target = donor) != &target || !has_values(target, values)
        || !has_values(donor, values))
      return false;
    target.clear();
    if (!has_values(target, std::vector<Coefficient>(values.size()))
        || !has_values(donor, values))
      return false;
  }
  return true;
}

/*!
  \brief Check dense row assignment owns every resulting coefficient.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000285
*/
bool
dense_self_assignment_retains_owned_coefficients() {
  for (dimension_type size = 0; size != 7; ++size) {
    Dense_Row row(size, size + 3);
    std::vector<Coefficient> expected(size);
    for (dimension_type i = 0; i != size; ++i)
      row[i] = expected[i] = coefficient(5 * static_cast<int>(i) - 13);
    Dense_Row& same_row = row;
    if (&(row = same_row) != &row || !has_values(row, expected))
      return false;
    row.resize(size + 1);
    expected.push_back(0);
    if (!has_values(row, expected))
      return false;
  }
  return true;
}

/*!
  \brief Check dense row assignment owns every resulting coefficient.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000285
*/
bool
dense_empty_assignment_then_regrowth_has_no_stale_values() {
  for (dimension_type capacity : {dimension_type(0), dimension_type(5)}) {
    Dense_Row target(0, capacity);
    const Dense_Row donor(0, 3);
    if (&(target = donor) != &target || !has_values(target, {})
        || !has_values(donor, {}))
      return false;
    target.resize(3);
    if (!has_values(target, {0, 0, 0}) || !has_values(donor, {}))
      return false;
    target[1] = coefficient(19);
    target = donor;
    target.resize(3);
    if (!has_values(target, {0, 0, 0}) || !has_values(donor, {}))
      return false;
  }
  return true;
}

/*!
  \brief Check dense row assignment owns every resulting coefficient.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000285
*/
bool
dense_chained_assignments_preserve_independent_owners() {
  Dense_Row first(3), second(1), third(5, 8);
  const std::vector<Coefficient> original
    = scaled_literal_row({{2, 0, -3, 5, -7}});
  set_literal_row(third, original);
  Dense_Row& assigned = (first = second = third);
  if (&assigned != &first || !has_values(first, original)
      || !has_values(second, original) || !has_values(third, original))
    return false;
  first[0] = coefficient(11);
  second[2] = coefficient(13);
  third[4] = coefficient(17);
  return has_values(first, scaled_literal_row({{11, 0, -3, 5, -7}}))
    && has_values(second, scaled_literal_row({{2, 0, 13, 5, -7}}))
    && has_values(third, scaled_literal_row({{2, 0, -3, 5, 17}}));
}

/*!
  \brief Check dense row assignment owns every resulting coefficient.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000285
*/
bool
dense_vector_assignment_keeps_sibling_coefficients_owned() {
  std::vector<Dense_Row> rows;
  rows.reserve(3);
  rows.emplace_back(5, 8);
  rows.emplace_back(5, 6);
  rows.emplace_back(2, 4);
  const std::vector<Coefficient> original
    = scaled_literal_row({{2, 0, -3, 5, -7}});
  set_literal_row(rows[0], original);
  rows[1] = rows[0];
  rows[2] = rows[1];
  rows[0][0] = coefficient(23);
  rows[1][2] = coefficient(-29);
  return has_values(rows[0], scaled_literal_row({{23, 0, -3, 5, -7}}))
    && has_values(rows[1], scaled_literal_row({{2, 0, -29, 5, -7}}))
    && has_values(rows[2], original);
}

/*!
  \brief Check dense cursor assignment binds otherwise unobserved default
    slots.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000289
*/
bool
dense_default_mutable_iterator_slots_bind_before_use() {
  Dense_Row row(5);
  set_literal_row(row, scaled_literal_row({{2, 0, -3, 5, -7}}));
  // Default cursors are only assigned until they have a live row.
  std::array<Dense_Row::iterator, 3> cursors;
  cursors[0] = row.begin();
  cursors[1] = row.find(2);
  cursors[2] = row.end();
  if (cursors[0] != row.begin() || cursors[1].index() != 2
      || cursors[2] != row.end() || *cursors[0] != coefficient(2)
      || *cursors[1] != coefficient(-3))
    return false;
  --cursors[2];
  *cursors[1] = coefficient(31);
  return *cursors[2] == coefficient(-7)
    && has_values(row, scaled_literal_row({{2, 0, 31, 5, -7}}));
}

/*!
  \brief Check dense cursor assignment binds otherwise unobserved default
    slots.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000289
*/
bool
dense_default_const_iterator_slots_bind_before_use() {
  Dense_Row row(5);
  const std::vector<Coefficient> original
    = scaled_literal_row({{2, 0, -3, 5, -7}});
  set_literal_row(row, original);
  const Dense_Row& view = row;
  std::array<Dense_Row::const_iterator, 3> cursors;
  cursors[0] = view.begin();
  cursors[1] = view.find(3);
  cursors[2] = view.end();
  if (cursors[0] != view.begin() || *cursors[0] != coefficient(2)
      || cursors[1].index() != 3 || *cursors[1] != coefficient(5)
      || cursors[2] != view.end())
    return false;
  --cursors[2];
  const Dense_Row empty;
  cursors[1] = empty.begin();
  return cursors[1] == empty.end() && *cursors[2] == coefficient(-7)
    && has_values(row, original);
}

/*! Checks failed capacity-copy cleanup and donor preservation.
    @verifies PPL-SPEC-000284 Checks failed capacity-copy cleanup and donor preservation.
*/
bool
dense_capacity_copy_allocation_failure_preserves_donor() {
  Dense_Row donor(5, 8);
  const std::vector<Coefficient> original
    = scaled_literal_row({{2, 0, -3, 5, -7}});
  set_literal_row(donor, original);
  const long outstanding_before = Test_Allocation::outstanding;
  bool caught = false;
  Test_Allocation::countdown = 0;
  try {
    exercise_dense_capacity_copy(donor, 9);
  }
  catch (const std::bad_alloc&) {
    caught = true;
  }
  catch (...) {
    Test_Allocation::countdown = -1;
    throw;
  }
  const long remaining = Test_Allocation::countdown;
  Test_Allocation::countdown = -1;
  if (!caught || remaining != -1
      || Test_Allocation::outstanding != outstanding_before
      || !has_values(donor, original))
    return false;
  Dense_Row recovered(donor, 9);
  recovered[0] = coefficient(41);
  return has_values(recovered, scaled_literal_row({{41, 0, -3, 5, -7}}))
    && has_values(donor, original);
}

} // namespace

BEGIN_MAIN
  DO_TEST(assign_sparse_row_reuses_or_grows_dense_capacity);
  DO_TEST(sparse_to_dense_allocation_failure_preserves_rows);
  DO_TEST(resize_dense_rows_with_allocation_success);
  DO_TEST(resize_dense_rows_with_allocation_failure);
  DO_TEST(test_proportional_equalities);
  DO_TEST(empty_sparse_to_dense_constructor);
  DO_TEST(dense_empty_copy_with_zero_capacity);
  DO_TEST(dense_copy_with_zero_size_and_capacity);
  DO_TEST(dense_postfix_cursors_and_storage_owned_views);
  DO_TEST(dense_const_standard_distance_and_reverse_iteration);
  DO_TEST(dense_normalization_literal_gcd_cases);
  DO_TEST(dense_all_reset_windows_and_storage_reuse);
  DO_TEST(dense_sized_copy_prefixes_and_independence);
  DO_TEST(dense_ascii_replacement_and_trailing_input);
  DO_TEST(dense_ascii_incomplete_input_and_retry);
  DO_TEST(dense_combine_needs_first_literal_products);
  DO_TEST(dense_combine_needs_second_literal_sums);
  DO_TEST(dense_combine_literal_signed_differences);
  DO_TEST(dense_expression_free_coefficient_index_subsets);
  DO_TEST(sparse_expression_free_coefficient_index_subsets);
  DO_TEST(dense_dense_expression_common_variable_ranges);
  DO_TEST(dense_sparse_expression_common_variable_ranges);
  DO_TEST(sparse_dense_expression_common_variable_ranges);
  DO_TEST(sparse_sparse_expression_common_variable_ranges);
  DO_TEST(constraint_expression_adaptor_rows_and_supports);
  DO_TEST(dense_whole_member_combinations_literal_signed_vectors);
  DO_TEST(sparse_whole_free_combinations_literal_signed_vectors);
  DO_TEST(dense_range_free_combinations_preserve_outside_columns);
  DO_TEST(sparse_range_free_combinations_preserve_outside_columns);
  DO_TEST(empty_row_combinations_are_identities);
  DO_TEST(dense_hinted_access_and_const_iterator_conversion);
  DO_TEST(dense_known_capacity_memory_lower_bounds_and_size_checks);
  DO_TEST(sparse_capacity_compatibility_and_mixed_inequality);
  DO_TEST(dense_vector_iter_swap_transfers_owned_values_independently);
  DO_TEST(dense_capacity_copy_literal_coefficients);
  DO_TEST(dense_capacity_copy_outlives_source);
  DO_TEST(dense_reserved_empty_capacity_copy_regrows_zeroes);
  DO_TEST(dense_equal_size_assignment_owns_literal_values);
  DO_TEST(dense_different_size_assignment_replaces_all_values);
  DO_TEST(dense_self_assignment_retains_owned_coefficients);
  DO_TEST(dense_empty_assignment_then_regrowth_has_no_stale_values);
  DO_TEST(dense_chained_assignments_preserve_independent_owners);
  DO_TEST(dense_vector_assignment_keeps_sibling_coefficients_owned);
  DO_TEST(dense_default_mutable_iterator_slots_bind_before_use);
  DO_TEST(dense_default_const_iterator_slots_bind_before_use);
  DO_TEST(dense_capacity_copy_allocation_failure_preserves_donor);
END_MAIN
