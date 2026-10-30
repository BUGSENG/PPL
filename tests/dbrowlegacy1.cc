/* Test DB-row capacity, construction and value histories.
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
#include "DB_Row_defs.hh"
#include <limits>
#include <new>
#include <stdexcept>
#include <iterator>

namespace {

/*! @verifies PPL-SPEC-000655 Checks the published capacity fits metadata plus
 * coefficient storage without byte overflow.
 */
bool
checked_row_capacity_byte_extent() {
  typedef Checked_Number<signed char, Extended_Number_Policy> Number;
  typedef DB_Row_Impl_Handler<Number>::Impl Impl;
  const std::size_t maximum = std::numeric_limits<std::size_t>::max();
  const std::size_t element_bytes = sizeof(Number);
  const std::size_t fixed_bytes = sizeof(Impl);
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  const std::size_t overhead = fixed_bytes;
#else
  const std::size_t overhead = fixed_bytes - element_bytes;
#endif // PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  const dimension_type capacity = DB_Row<Number>::max_size();
  const std::size_t safe_capacity = (maximum - overhead) / element_bytes;
  nout << "element bytes " << element_bytes << ", metadata bytes " << overhead
       << ", published max " << capacity << ", byte-safe max "
       << safe_capacity << std::endl;
  // An allocation for every admitted coefficient must include its metadata.
  return capacity <= safe_capacity;
}

/*! @verifies PPL-SPEC-000655 Checks the supported count does not admit a
 * wrapped allocation extent.
 */
bool
checked_row_wrapped_extent_is_rejected() {
  typedef Checked_Number<signed char, Extended_Number_Policy> Number;
  typedef DB_Row_Impl_Handler<Number>::Impl Impl;
  const std::size_t maximum = std::numeric_limits<std::size_t>::max();
#if PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  const std::size_t overhead = sizeof(Impl);
#else
  const std::size_t overhead = sizeof(Impl) - sizeof(Number);
#endif // PPL_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS
  const dimension_type capacity = DB_Row<Number>::max_size();
  // Avoid a huge allocation when the published maximum is already safe.
  if (capacity <= (maximum - overhead) / sizeof(Number)) {
    return true;
  }
  nout << "wrapped-capacity constructor: before call" << std::endl;
  try {
    // sz=0<=capacity: no row element is accessed. The object and metadata
    // still require a representable allocation before construction.
    DB_Row<Number> row(0, capacity);
    nout << "wrapped-capacity constructor: after call" << std::endl;
  } catch (const std::bad_alloc&) {
    return true;
  } catch (const std::length_error&) {
    return true;
  }
  return false;
}

/*! @verifies PPL-SPEC-000652 Checks infinity construction with explicit spare
   capacity.
    @verifies PPL-SPEC-000653 Checks enlarged copy values and independent
   ownership.
    @verifies PPL-SPEC-000655 Checks exact mutable/const coefficient views.
    @verifies PPL-SPEC-000656 Checks shrink-to-empty and infinity regrowth.
*/
bool
checked_row_empty_regrowth_and_stable_element_views() {
  typedef Checked_Number<signed char, Extended_Number_Policy> Number;
  DB_Row<Number> row(3, 6);
  for (dimension_type i = 0; i != 3; ++i) {
    if (!is_plus_infinity(row[i])) {
      return false;
    }
  }
  assign_r(row[0], 10, ROUND_NOT_NEEDED);
  assign_r(row[1], -3, ROUND_NOT_NEEDED);
  assign_r(row[2], 5, ROUND_NOT_NEEDED);
  const DB_Row<Number>& view = row;
  if (std::distance(view.begin(), view.end()) != 3 || view.end()[-1] != 5 ||
      *(2 + row.begin()) != 5 || row.end() - view.begin() != 3 ||
      !(row.begin() <= view.begin()) || !(row.end() >= view.end())) {
    return false;
  }
  std::reverse_iterator<DB_Row<Number>::const_iterator> reverse(view.end());
  const Number& borrowed = *reverse;
  ++reverse;
  if (borrowed != 5 || *reverse != -3) {
    return false;
  }
  row.shrink(1);
  if (row.size() != 1 || row[0] != 10 || !row.OK(1, 6)) {
    return false;
  }
  row.shrink(0);
  if (row.begin() != row.end() || view.begin() != view.end() ||
      std::distance(view.begin(), view.end()) != 0 || !row.OK(0, 6)) {
    return false;
  }
  row.expand_within_capacity(3);
  for (dimension_type i = 0; i != 3; ++i) {
    if (!is_plus_infinity(row[i])) {
      return false;
    }
  }
  assign_r(row[0], 7, ROUND_NOT_NEEDED);
  row.expand_within_capacity(6);
  DB_Row<Number> copy(row, 8, 10);
  assign_r(copy[0], 9, ROUND_NOT_NEEDED);
  if (row[0] != 7 || copy[0] != 9 || !row.OK(6, 6) || !copy.OK(8, 10)) {
    return false;
  }
  for (dimension_type i = 1; i != copy.size(); ++i) {
    if (!is_plus_infinity(copy[i])) {
      return false;
    }
  }
  copy.shrink(0);
  copy.expand_within_capacity(1);
  return is_plus_infinity(copy[0]) && copy.OK(1, 10) && row[0] == 7 &&
         row.OK(6, 6);
}

/*! @verifies PPL-SPEC-000657 Checks literal rational ceilings, signed
 * infinities and source preservation.
 */
bool
checked_row_upward_rounding_from_exact_rationals() {
  typedef Checked_Number<mpq_class, Extended_Number_Policy> Rational_Number;
  typedef Checked_Number<signed char, Extended_Number_Policy> Integer_Number;
  DB_Row<Rational_Number> source(6, 6);
  assign_r(source[0], mpq_class(-1, 2), ROUND_NOT_NEEDED);
  assign_r(source[1], mpq_class(1, 2), ROUND_NOT_NEEDED);
  assign_r(source[2], mpq_class(-7, 2), ROUND_NOT_NEEDED);
  assign_r(source[3], mpq_class(7, 2), ROUND_NOT_NEEDED);
  assign_r(source[4], MINUS_INFINITY, ROUND_NOT_NEEDED);
  DB_Row<Integer_Number> rounded;
  rounded.construct_upward_approximation(source, 8);
  // Ceiling is the least integer greater than or equal to each finite value.
  return rounded.size() == 6 && rounded.OK(6, 8) && rounded[0] == 0 &&
         rounded[1] == 1 && rounded[2] == -3 && rounded[3] == 4 &&
         is_minus_infinity(rounded[4]) && is_plus_infinity(rounded[5]) &&
         source.size() == 6 && source.OK(6, 6) &&
         source[0] == mpq_class(-1, 2) && source[1] == mpq_class(1, 2) &&
         source[2] == mpq_class(-7, 2) && source[3] == mpq_class(7, 2) &&
         is_minus_infinity(source[4]) && is_plus_infinity(source[5]);
}

/*! @verifies PPL-SPEC-000651 Checks legal preconstructed-state
   copying/assignment and later construction.
    @verifies PPL-SPEC-000653 Checks preconstructed and constructed
   independent copies.
    @verifies PPL-SPEC-000654 Checks assignments and complete-owner swaps.
*/
bool
checked_row_preconstruction_copy_assignment_and_reuse() {
  typedef Checked_Number<signed char, Extended_Number_Policy> Number;
  DB_Row<Number> absent;
  DB_Row<Number> copied(absent);
  DB_Row<Number> replaced(2, 4);
  assign_r(replaced[0], 10, ROUND_NOT_NEEDED);
  assign_r(replaced[1], -3, ROUND_NOT_NEEDED);
  // Copying an unconstructed state uses no allocation, even when assignment
  // releases a previously constructed row. Do not query that state yet.
  Test_Allocation::countdown = 0;
  DB_Row<Number>* assigned;
  try {
    assigned = &(replaced = absent);
    copied = absent;
  } catch (...) {
    Test_Allocation::countdown = -1;
    throw;
  }
  const long remaining = Test_Allocation::countdown;
  Test_Allocation::countdown = -1;
  if (assigned != &replaced || remaining != 0) {
    return false;
  }
  copied.construct(0, 3);
  copied.expand_within_capacity(2);
  replaced.construct(1, 2);
  absent.construct(3, 5);
  assign_r(absent[0], 7, ROUND_NOT_NEEDED);
  assign_r(absent[1], -1, ROUND_NOT_NEEDED);
  assign_r(absent[2], 5, ROUND_NOT_NEEDED);
  DB_Row<Number> received;
  received = absent;
  if (received.size() != 3 || &received[0] == &absent[0]) {
    return false;
  }
  assign_r(absent[1], 11, ROUND_NOT_NEEDED);
  if (received[0] != 7 || received[1] != -1 || received[2] != 5 ||
      absent[1] != 11 || !is_plus_infinity(replaced[0]) ||
      copied.size() != 2 || !is_plus_infinity(copied[0]) ||
      !is_plus_infinity(copied[1])) {
    return false;
  }
  swap(copied, received);
  return copied.size() == 3 && copied[0] == 7 && copied[1] == -1 &&
         copied[2] == 5 && received.size() == 2 &&
         is_plus_infinity(received[0]) && is_plus_infinity(received[1]);
}

} // namespace

BEGIN_MAIN
DO_TEST(checked_row_capacity_byte_extent);
DO_TEST(checked_row_wrapped_extent_is_rejected);
DO_TEST(checked_row_empty_regrowth_and_stable_element_views);
DO_TEST(checked_row_upward_rounding_from_exact_rationals);
DO_TEST(checked_row_preconstruction_copy_assignment_and_reuse);
END_MAIN
