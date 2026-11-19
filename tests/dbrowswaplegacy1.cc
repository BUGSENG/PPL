/* Test checked row swaps, preconstructed owners and exact equality.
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
#include "dbrow_throwing_number.hh"

namespace {

using Parma_Polyhedra_Library::Implementation::Test_DB_Row::Throwing_Number;

/*!
  \brief Forbid coefficient copies while checking whole-row ownership
    exchange.
  @verifies PPL-SPEC-000654
*/
class Swap_Only_Control {
  const long previous_allocation_countdown;
  const int previous_copy_countdown;

public:
  /*!
    \brief Forbid coefficient copies while checking whole-row ownership
      exchange.
    @verifies PPL-SPEC-000654
  */
  Swap_Only_Control()
    : previous_allocation_countdown(Test_Allocation::countdown),
      previous_copy_countdown(Throwing_Number::remaining_copies) {
    Test_Allocation::countdown = 0;
    Throwing_Number::remaining_copies = 0;
  }

  /*!
    \brief Forbid coefficient copies while checking whole-row ownership
      exchange.
    @verifies PPL-SPEC-000654
  */
  ~Swap_Only_Control() {
    Test_Allocation::countdown = previous_allocation_countdown;
    Throwing_Number::remaining_copies = previous_copy_countdown;
  }
};

/*!
  @verifies PPL-SPEC-000654
  @verifies PPL-SPEC-000660
*/
bool
swap_without_coefficient_copies_or_allocations(DB_Row<Throwing_Number>& x,
                                               DB_Row<Throwing_Number>& y) {
  const unsigned live_before = Throwing_Number::live;
  const long allocations_before = Test_Allocation::outstanding;
  try {
    Swap_Only_Control control;
    x.m_swap(y);
  } catch (...) {
    return false;
  }
  return Throwing_Number::live == live_before &&
         Test_Allocation::outstanding == allocations_before;
}

/*! @verifies PPL-SPEC-000654 Checks whole-owner swap, addresses, live counts
   and no coefficient copy/allocation.
    @verifies PPL-SPEC-000660
*/
bool
row_swap_into_preconstructed_destination() {
  const unsigned live_before = Throwing_Number::live;
  const long allocations_before = Test_Allocation::outstanding;
  {
    DB_Row<Throwing_Number> recipient;
    const Throwing_Number* transferred = nullptr;
    long owned_allocations;
    {
      DB_Row<Throwing_Number> source(2);
      source[0].raw_value() = 2;
      source[1].raw_value() = -3;
      transferred = &source[0];
      owned_allocations = Test_Allocation::outstanding;
      if (!swap_without_coefficient_copies_or_allocations(recipient,
                                                          source) ||
          recipient.size() != 2 || &recipient[0] != transferred ||
          recipient[0].raw_value() != 2 || recipient[1].raw_value() != -3 ||
          !recipient.OK(2, 2)) {
        return false;
      }
      // The source is preconstructed: do not query its size or coefficients.
    }
    if (recipient.size() != 2 || &recipient[0] != transferred ||
        recipient[0].raw_value() != 2 || recipient[1].raw_value() != -3 ||
        Throwing_Number::live != live_before + 2 ||
        Test_Allocation::outstanding != owned_allocations) {
      return false;
    }
  }
  return Throwing_Number::live == live_before &&
         Test_Allocation::outstanding == allocations_before;
}

/*! @verifies PPL-SPEC-000654 Checks whole-owner swap, addresses, live counts
   and no coefficient copy/allocation.
    @verifies PPL-SPEC-000660
*/
bool
row_swap_occupied_and_self() {
  const unsigned live_before = Throwing_Number::live;
  const long allocations_before = Test_Allocation::outstanding;
  {
    DB_Row<Throwing_Number> survivor(3);
    survivor[0].raw_value() = 2;
    survivor[1].raw_value() = -3;
    survivor[2].raw_value() = 5;
    const Throwing_Number* retained = nullptr;
    {
      DB_Row<Throwing_Number> other(2);
      other[0].raw_value() = 7;
      other[1].raw_value() = 11;
      const Throwing_Number* original_survivor = &survivor[0];
      retained = &other[0];
      if (!swap_without_coefficient_copies_or_allocations(survivor, other) ||
          survivor.size() != 2 || other.size() != 3 ||
          &survivor[0] != retained || &other[0] != original_survivor ||
          survivor[0].raw_value() != 7 || survivor[1].raw_value() != 11 ||
          other[0].raw_value() != 2 || other[1].raw_value() != -3 ||
          other[2].raw_value() != 5 || !survivor.OK(2, 2) ||
          !other.OK(3, 3) ||
          !swap_without_coefficient_copies_or_allocations(survivor,
                                                          survivor) ||
          &survivor[0] != retained || survivor.size() != 2 ||
          survivor[0].raw_value() != 7 || survivor[1].raw_value() != 11) {
        return false;
      }
    }
    if (survivor.size() != 2 || &survivor[0] != retained ||
        survivor[0].raw_value() != 7 || survivor[1].raw_value() != 11 ||
        Throwing_Number::live != live_before + 2 ||
        Test_Allocation::outstanding != allocations_before + 1) {
      return false;
    }
  }
  return Throwing_Number::live == live_before &&
         Test_Allocation::outstanding == allocations_before;
}

/*! @verifies PPL-SPEC-000654 Checks whole-owner swap, addresses, live counts
   and no coefficient copy/allocation.
    @verifies PPL-SPEC-000660
*/
bool
row_swap_reconstructs_donor() {
  const unsigned live_before = Throwing_Number::live;
  const long allocations_before = Test_Allocation::outstanding;
  {
    DB_Row<Throwing_Number> recipient;
    DB_Row<Throwing_Number> donor(2);
    donor[0].raw_value() = 2;
    donor[1].raw_value() = -3;
    const Throwing_Number* transferred = &donor[0];
    if (!swap_without_coefficient_copies_or_allocations(recipient, donor)) {
      return false;
    }
    // Reconstruct the preconstructed donor before accessing it again.
    donor.construct(3);
    donor[0].raw_value() = 7;
    donor[1].raw_value() = 11;
    donor[2].raw_value() = 13;
    if (recipient.size() != 2 || &recipient[0] != transferred ||
        recipient[0].raw_value() != 2 || recipient[1].raw_value() != -3 ||
        donor.size() != 3 || &donor[0] == transferred ||
        donor[0].raw_value() != 7 || donor[1].raw_value() != 11 ||
        donor[2].raw_value() != 13 || !recipient.OK(2, 2) ||
        !donor.OK(3, 3) || Throwing_Number::live != live_before + 5 ||
        Test_Allocation::outstanding != allocations_before + 2) {
      return false;
    }
  }
  return Throwing_Number::live == live_before &&
         Test_Allocation::outstanding == allocations_before;
}

/*! @verifies PPL-SPEC-000655 Checks size-sensitive exact equality and
 * unchanged independent row copies.
 */
bool
row_equality_compares_length_before_coefficients() {
  using Number = Checked_Number<mpq_class, Extended_Number_Policy>;
  DB_Row<Number> empty(0), one(1), two(2);
  assign_r(one[0], 3, ROUND_NOT_NEEDED);
  assign_r(two[0], 3, ROUND_NOT_NEEDED);
  assign_r(two[1], -5, ROUND_NOT_NEEDED);
  const DB_Row<Number> copy(two);
  // A common prefix does not make vectors of different lengths equal.
  if (empty == one || one == empty || one == two || two == one ||
      two != copy || !empty.OK(0, 0) || !one.OK(1, 1) || !two.OK(2, 2) ||
      !copy.OK(2, 2)) {
    return false;
  }
  assign_r(two[1], 7, ROUND_NOT_NEEDED);
  return two != copy && copy[0] == 3 && copy[1] == -5 && one[0] == 3;
}

} // namespace

BEGIN_MAIN
DO_TEST(row_swap_into_preconstructed_destination);
DO_TEST(row_swap_occupied_and_self);
DO_TEST(row_swap_reconstructs_donor);
DO_TEST(row_equality_compares_length_before_coefficients);
END_MAIN
