/* Internal extended-number row contracts.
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
#include <utility>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-000654
  @verifies PPL-SPEC-000656
  @verifies PPL-SPEC-000660
*/
using Native = Checked_Number<signed char, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000660
*/
using Integer = Checked_Number<mpz_class, Extended_Number_Policy>;
/*!
  @verifies PPL-SPEC-000657
*/
using Rational = Checked_Number<mpq_class, Extended_Number_Policy>;

/*!
  @verifies PPL-SPEC-000651
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000653
  @verifies PPL-SPEC-000654
  @verifies PPL-SPEC-000655
  @verifies PPL-SPEC-000656
  @verifies PPL-SPEC-000660
*/
template <typename Number>
bool
literals(const DB_Row<Number>& row, const std::vector<int>& expected) {
  if (row.size() != expected.size()) {
    return false;
  }
  for (dimension_type i = 0; i < row.size(); ++i) {
    if (row[i] != expected[i]) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000652
  @verifies PPL-SPEC-000653
  @verifies PPL-SPEC-000655
*/
template <typename Number>
bool
dimensions_and_copy() {
  for (dimension_type size = 0; size != 9; ++size) {
    for (dimension_type spare :
         {dimension_type(0), dimension_type(3), dimension_type(8)}) {
      const dimension_type capacity = size + spare;
      DB_Row<Number> row(size, capacity);
      DB_Row<Number> tight(size), staged;
      staged.allocate(capacity);
      if (row.size() != size || tight.size() != size || staged.size() != 0) {
        return false;
      }
      staged.expand_within_capacity(size);
      std::vector<int> expected;
      for (dimension_type i = 0; i < size; ++i) {
        if (!is_plus_infinity(row[i]) || !is_plus_infinity(tight[i]) ||
            !is_plus_infinity(staged[i])) {
          return false;
        }
        expected.push_back(static_cast<int>(3 * i) - 11);
        assign_r(row[i], expected.back(), ROUND_NOT_NEEDED);
      }
      DB_Row<Number> copied(row), with_capacity(row, capacity + 2),
        grown(row, size + 2, capacity + 2);
      DB_Row<Number> rvalue_copy(std::move(row));
      if (!literals(copied, expected) || !literals(rvalue_copy, expected) ||
          !literals(row, expected) || copied != row || with_capacity != row ||
          grown.size() != size + 2) {
        return false;
      }
      for (dimension_type i = 0; i < size; ++i) {
        if (&copied[i] == &row[i] || &rvalue_copy[i] == &row[i] ||
            grown[i] != expected[i]) {
          return false;
        }
      }
      for (dimension_type i = size; i < grown.size(); ++i) {
        if (!is_plus_infinity(grown[i])) {
          return false;
        }
      }
      if (size != 0) {
        assign_r(row[0], 23, ROUND_NOT_NEEDED);
        if (!literals(copied, expected) || row == copied ||
            !(row != copied)) {
          return false;
        }
      }
      if (row == grown || !(row != grown)) {
        return false;
      }
      const dimension_type effective =
        capacity == 0 && !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS ? 1 : capacity;
      if (!row.OK(size, effective)) {
        return false;
      }
#if PPL_DB_ROW_EXTRA_DEBUG && !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
      if (capacity == 0 && !row.OK(0, 0)) {
        return false;
      }
#endif
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000652 Checks staged allocation and
   direct/postconstruction with logical zero size and positive infinity
   entries.
    @verifies PPL-SPEC-000653 Checks tight/spare/enlarged independent copies
   for integer and rational ownership profiles.
    @verifies PPL-SPEC-000655 Checks valid sizes, indexed addresses and
   dimension-sensitive equality/inequality.
*/
bool
dimension_capacity_and_copy_oracles() {
  return dimensions_and_copy<Native>() && dimensions_and_copy<Integer>() &&
         dimensions_and_copy<Rational>();
}

/*! @verifies PPL-SPEC-000651 Checks legal preconstructed copying and state
   transfer without invalid size queries.
    @verifies PPL-SPEC-000654 Checks copy assignment, self-assignment and
   whole-owner/iterator swap without allocating or copying entries.
    @verifies PPL-SPEC-000656 Checks retained prefix addresses and infinity
   initialization of every regrown suffix.
*/
bool
state_transfers_and_suffix_histories() {
  DB_Row<Integer> absent, copied(absent), row(5, 9);
  for (dimension_type i = 0; i < 5; ++i) {
    assign_r(row[i], static_cast<int>(i) - 3, ROUND_NOT_NEEDED);
  }
  auto old_first = row.begin();
  Integer* address = &row[0];
  const long before = Test_Allocation::observed_outstanding();
  Test_Allocation::countdown = 0;
  swap(row, absent);
  const long remaining = Test_Allocation::observed_countdown();
  Test_Allocation::countdown = -1;
  if (remaining != 0 || Test_Allocation::observed_outstanding() != before ||
      &absent[0] != address || &*old_first != address || absent.size() != 5) {
    return false;
  }
  Test_Allocation::countdown = 0;
  absent.m_swap(absent);
  swap(absent, absent);
  const long self_remaining = Test_Allocation::observed_countdown();
  Test_Allocation::countdown = -1;
  if (self_remaining != 0 || &absent[0] != address ||
      !literals(absent, {-3, -2, -1, 0, 1})) {
    return false;
  }
  row.construct(0, 3);
  copied.construct(2, 4);
  row = absent;
  const auto& self = row;
  row = self;
  if (!literals(row, {-3, -2, -1, 0, 1}) || &row[0] == &absent[0]) {
    return false;
  }
  row.shrink(2);
  Integer* retained = &row[0];
  row.expand_within_capacity(5);
  if (&row[0] != retained || row[0] != -3 || row[1] != -2) {
    return false;
  }
  for (dimension_type i = 2; i < 5; ++i) {
    if (!is_plus_infinity(row[i])) {
      return false;
    }
  }
  row.shrink(0);
  row.expand_within_capacity(3);
  for (dimension_type i = 0; i < 3; ++i) {
    if (!is_plus_infinity(row[i])) {
      return false;
    }
  }
  std::vector<DB_Row<Integer>> rows;
  rows.reserve(2);
  rows.push_back(row);
  rows.push_back(absent);
  auto* left = &rows[0][0];
  auto* right = &rows[1][0];
  iter_swap<Integer>(rows.begin(), rows.begin() + 1);
  if (&rows[0][0] != right || &rows[1][0] != left ||
      !literals(rows[0], {-3, -2, -1, 0, 1}) || rows[1].size() != 3) {
    return false;
  }
  DB_Row<Integer> empty_state;
  copied = empty_state;
  copied.construct(1);
  return copied.size() == 1 && is_plus_infinity(copied[0]);
}

/*! @verifies PPL-SPEC-000657 Checks every finite rational input against an
 * independent GMP ceiling and exact rational preservation, plus both signed
 * infinities.
 */
bool
upward_conversion_matches_independent_ceiling() {
  for (int denominator = 1; denominator != 12; ++denominator) {
    DB_Row<Rational> source(65, 67);
    std::vector<int> expected;
    for (int numerator = -31; numerator <= 31; ++numerator) {
      mpq_class value(numerator, denominator);
      value.canonicalize();
      assign_r(source[numerator + 31], value, ROUND_NOT_NEEDED);
      mpz_class ceiling;
      mpz_cdiv_q(ceiling.get_mpz_t(), value.get_num_mpz_t(),
                 value.get_den_mpz_t());
      expected.push_back(static_cast<int>(ceiling.get_si()));
    }
    assign_r(source[63], MINUS_INFINITY, ROUND_NOT_NEEDED);
    assign_r(source[64], PLUS_INFINITY, ROUND_NOT_NEEDED);
    DB_Row<Native> rounded;
    rounded.construct_upward_approximation(source, 69);
    DB_Row<Rational> exact;
    exact.construct_upward_approximation(source, 65);
    if (rounded.size() != 65 || exact != source) {
      return false;
    }
    for (dimension_type i = 0; i < 63; ++i) {
      mpq_class original(static_cast<int>(i) - 31, denominator);
      original.canonicalize();
      if (rounded[i] != expected[i] || source[i] != original) {
        return false;
      }
    }
    if (!is_minus_infinity(rounded[63]) || !is_plus_infinity(rounded[64]) ||
        !source.OK(65, 67) || !rounded.OK(65, 69)) {
      return false;
    }
  }
  const DB_Row<Rational> empty(0, 3);
  DB_Row<Native> converted;
  converted.construct_upward_approximation(empty, 3);
  return converted.size() == 0;
}

/*! @verifies PPL-SPEC-000658 Checks exact known-capacity storage and live GMP
   payload accounting, and ordinary query lower bounds.
    @verifies PPL-SPEC-000659 Checks size mismatch and non-NaN valid-state
   hook results without corrupting row structure.
*/
bool
memory_and_validity_queries() {
  DB_Row<Rational> row(4, 9);
  using Impl = DB_Row_Impl_Handler<Rational>::Impl;
  const memory_size_type bytes =
    sizeof(Impl) + 9 * sizeof(Rational) -
    (PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS ? 0 : sizeof(Rational));
  mpz_class large(1);
  large <<= 513;
  for (dimension_type i = 0; i < 4; ++i) {
    mpq_class value(large + i, 17 + i);
    value.canonicalize();
    assign_r(row[i], value, ROUND_NOT_NEEDED);
  }
  memory_size_type payload = 0;
  for (dimension_type i = 0; i < 4; ++i) {
    payload += external_memory_in_bytes(row[i]);
  }
  if (row.external_memory_in_bytes(9) != bytes + payload ||
      row.total_memory_in_bytes(9) != sizeof(row) + bytes + payload ||
      row.external_memory_in_bytes() > row.external_memory_in_bytes(9) ||
      row.total_memory_in_bytes() !=
        sizeof(row) + row.external_memory_in_bytes() ||
      !row.OK(4, 9) || row.OK(3, 9)) {
    return false;
  }
#if PPL_DB_ROW_EXTRA_DEBUG
  if (row.OK(4, 8)) {
    return false;
  }
#endif
  row.shrink(2);
  payload =
    external_memory_in_bytes(row[0]) + external_memory_in_bytes(row[1]);
  if (row.external_memory_in_bytes(9) != bytes + payload || !row.OK(2, 9)) {
    return false;
  }
  DB_Row<Native> invalid(1, 2);
  assign_r(invalid[0], NOT_A_NUMBER, ROUND_IGNORE);
  if (invalid.OK(1, 2)) {
    return false;
  }
  assign_r(invalid[0], 7, ROUND_NOT_NEEDED);
  return invalid.OK(1, 2);
}

/*!
  \brief Inject and identify element failures in bound-row construction
    controls.
  @verifies PPL-SPEC-000660
*/
struct Element_Failure {};

/*!
  @verifies PPL-SPEC-000659
*/
struct Tracked : Native {
  static int alive, copy_fail, infinity_fail, default_fail;
  bool valid;

  /*! \brief
    Advance the element-failure countdown and inject the selected failure.

    For an enabled countdown, use its old value to decide failure and
    decrement it.

    \param[in,out] count
    Countdown; a negative value disables failure.

    \exception Element_Failure
    The enabled countdown has reached zero.

    @verifies PPL-SPEC-000659
  */
  static void
  check(int& count) {
    if (count >= 0 && count-- == 0) {
      throw Element_Failure();
    }
  }

  /*!
    @verifies PPL-SPEC-000659
  */
  Tracked() : Native(), valid(true) {
    check(default_fail);
    ++alive;
  }

  /*!
    @verifies PPL-SPEC-000659
  */
  Tracked(const Plus_Infinity& value, Rounding_Dir rounding)
    : Native(value, rounding), valid(true) {
    check(infinity_fail);
    ++alive;
  }

  /*!
    @verifies PPL-SPEC-000659
  */
  Tracked(const Tracked& other) : Native(other), valid(other.valid) {
    check(copy_fail);
    ++alive;
  }

  /*! \brief
    Copy a tracked numeric value after its failure-injection check.

    \return
    A reference to this object.

    \param other
    Source of the raw numeric value and validity flag.

    \exception Element_Failure
    The configured copy countdown triggers before assignment.

    @verifies PPL-SPEC-000659
  */
  Tracked&
  operator=(const Tracked& other) {
    check(copy_fail);
    assign_r(static_cast<Native&>(*this), static_cast<const Native&>(other),
             ROUND_NOT_NEEDED);
    valid = other.valid;
    return *this;
  }

  /*!
    @verifies PPL-SPEC-000659
  */
  bool
  OK() const {
    return valid && Native::OK();
  }

  /*! \brief
    Remove this object from the fixture live-object count.

    @verifies PPL-SPEC-000659
  */
  ~Tracked() {
    --alive;
  }
};

int Tracked::alive = 0;
int Tracked::copy_fail = -1;
int Tracked::infinity_fail = -1;
int Tracked::default_fail = -1;

/*!
  \brief Inject and identify element failures in bound-row construction
    controls.
  \param to Destination value, carrier or reference range endpoint.
  \param value Input value inspected or supplied by this control.
  \param rounding Requested direction for the controlled arithmetic.
  \return Arithmetic or interval result flags produced by the selected
    operation.
  @verifies PPL-SPEC-000660
*/
[[maybe_unused]] Result
assign_r(Tracked& to, const Plus_Infinity& value, Rounding_Dir rounding) {
  Tracked::check(Tracked::infinity_fail);
  return Parma_Polyhedra_Library::assign_r(static_cast<Native&>(to), value,
                                           rounding);
}

/*! @verifies PPL-SPEC-000660 Checks every observable coefficient-construction
   failure, cleanup and assignment preservation, and postconstruction
   partial-prefix reuse.
    @verifies PPL-SPEC-000654 Checks copy-and-swap assignment retains the
   complete former row after element-copy failure.
    @verifies PPL-SPEC-000656 Checks failed expansion records exactly the
   constructed prefix and supports retry.
*/
bool
coefficient_failures_release_or_retain_the_admitted_prefix() {
  for (int failure = 0; failure != 5; ++failure) {
    {
      DB_Row<Tracked> source(5, 7), target(2, 4);
      for (dimension_type i = 0; i < 5; ++i) {
        assign_r(static_cast<Native&>(source[i]), static_cast<int>(i) - 3,
                 ROUND_NOT_NEEDED);
      }
      assign_r(static_cast<Native&>(target[0]), 17, ROUND_NOT_NEEDED);
      const int live = Tracked::alive;
      const long allocated = Test_Allocation::observed_outstanding();
      for (bool assignment : {false, true}) {
        bool caught = false;
        Tracked::copy_fail = failure;
        try {
          if (assignment) {
            target = source;
          } else {
            DB_Row<Tracked> copy(source);
          }
        } catch (const Element_Failure&) {
          caught = true;
        } catch (...) {
          Tracked::copy_fail = -1;
          throw;
        }
        Tracked::copy_fail = -1;
        if (!caught || Tracked::alive != live ||
            Test_Allocation::observed_outstanding() != allocated ||
            target.size() != 2 ||
            static_cast<const Native&>(target[0]) != 17) {
          return false;
        }
      }
      DB_Row<Tracked> staged;
      Tracked::infinity_fail = failure;
      bool caught = false;
      try {
        staged.construct(5, 8);
      } catch (const Element_Failure&) {
        caught = true;
      } catch (...) {
        Tracked::infinity_fail = -1;
        throw;
      }
      Tracked::infinity_fail = -1;
      if (!caught || staged.size() != static_cast<dimension_type>(failure)) {
        return false;
      }
      staged.expand_within_capacity(5);
      for (dimension_type i = 0; i < 5; ++i) {
        if (!is_plus_infinity(static_cast<const Native&>(staged[i]))) {
          return false;
        }
      }
    }
    if (Tracked::alive != 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000660 Checks backing-allocation failure cleanup,
 * source/target preservation and retry for direct/staged construction and
 * copying.
 */
bool
allocation_failures_preserve_old_owners_and_allow_retry() {
  DB_Row<Integer> source(3, 5), target(2, 4), staged;
  assign_r(source[0], 7, ROUND_NOT_NEEDED);
  assign_r(source[1], -3, ROUND_NOT_NEEDED);
  assign_r(source[2], 11, ROUND_NOT_NEEDED);
  assign_r(target[0], 17, ROUND_NOT_NEEDED);
  for (unsigned operation = 0; operation != 6; ++operation) {
    const auto* address = &target[0];
    const long allocated = Test_Allocation::observed_outstanding();
    bool caught = false;
    Test_Allocation::countdown = 0;
    try {
      if (operation == 0) {
        DB_Row<Integer> failed(3, 7);
      } else if (operation == 1) {
        DB_Row<Integer> failed(source);
      } else if (operation == 2) {
        target = source;
      } else if (operation == 3) {
        staged.allocate(7);
      } else if (operation == 4) {
        staged.construct(3, 7);
      } else {
        staged.construct_upward_approximation(source, 7);
      }
    } catch (const std::bad_alloc&) {
      caught = true;
    } catch (...) {
      Test_Allocation::countdown = -1;
      throw;
    }
    const long remaining = Test_Allocation::observed_countdown();
    Test_Allocation::countdown = -1;
    if (!caught || remaining != -1 ||
        Test_Allocation::observed_outstanding() != allocated ||
        &target[0] != address || target[0] != 17 ||
        !literals(source, {7, -3, 11})) {
      return false;
    }
  }
  staged.construct_upward_approximation(source, 7);
  target = source;
  return literals(target, {7, -3, 11}) && literals(staged, {7, -3, 11});
}

/*! @verifies PPL-SPEC-000659 Checks a false element validity hook after a
 * valid inspected element and recovery after repair.
 */
bool
coefficient_validity_hook_rejection_and_recovery() {
  DB_Row<Tracked> row(3, 5);
  if (!row.OK(3, 5)) {
    return false;
  }
  row[1].valid = false;
  if (row.OK(3, 5)) {
    return false;
  }
  row[1].valid = true;
  return row.OK(3, 5);
}

/*! @verifies PPL-SPEC-000660 Checks matching placement-delete and unchanged
 * preconstructed/assignment states when a fallback's first physical
 * coefficient constructor throws.
 */
bool
first_physical_coefficient_failure_releases_backing_storage() {
#if !PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  for (unsigned operation = 0; operation != 9; ++operation) {
    {
      DB_Row<Tracked> source(3, 5), target(2, 4), staged;
      assign_r(static_cast<Native&>(target[0]), 17, ROUND_NOT_NEEDED);
      const int live = Tracked::alive;
      const auto* prior = &target[0];
      const long allocated = Test_Allocation::observed_outstanding();
      bool caught = false;
      Tracked::default_fail = 0;
      try {
        if (operation == 0) {
          staged.allocate(5);
        } else if (operation == 1) {
          staged.construct(3);
        } else if (operation == 2) {
          staged.construct(3, 5);
        } else if (operation == 3) {
          DB_Row<Tracked> failed(3);
        } else if (operation == 4) {
          DB_Row<Tracked> failed(3, 5);
        } else if (operation == 5) {
          DB_Row<Tracked> failed(source);
        } else if (operation == 6) {
          DB_Row<Tracked> failed(source, 5);
        } else if (operation == 7) {
          DB_Row<Tracked> failed(source, 4, 6);
        } else {
          target = source;
        }
      } catch (const Element_Failure&) {
        caught = true;
      } catch (...) {
        Tracked::default_fail = -1;
        throw;
      }
      Tracked::default_fail = -1;
      if (!caught || Tracked::alive != live ||
          Test_Allocation::observed_outstanding() != allocated ||
          target.size() != 2 || &target[0] != prior ||
          static_cast<const Native&>(target[0]) != 17) {
        return false;
      }
      staged.construct(1, 2);
      target = source;
      if (staged.size() != 1 || target.size() != 3) {
        return false;
      }
      for (dimension_type i = 0; i < 3; ++i) {
        if (!is_plus_infinity(static_cast<const Native&>(target[i]))) {
          return false;
        }
      }
    }
    if (Tracked::alive != 0) {
      return false;
    }
  }
#endif
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(dimension_capacity_and_copy_oracles);
DO_TEST(state_transfers_and_suffix_histories);
DO_TEST(upward_conversion_matches_independent_ceiling);
DO_TEST(memory_and_validity_queries);
DO_TEST(coefficient_failures_release_or_retain_the_admitted_prefix);
DO_TEST(allocation_failures_preserve_old_owners_and_allow_retry);
DO_TEST(coefficient_validity_hook_rejection_and_recovery);
DO_TEST(first_physical_coefficient_failure_releases_backing_storage);
END_MAIN
