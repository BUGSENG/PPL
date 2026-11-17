/* Numerical result and rounding protocol tests.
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
#include <cstddef>
#include <memory>
#include <new>
#include <type_traits>

namespace {

/*!
  @verifies PPL-SPEC-001636
*/
template <typename T>
struct Raw_Storage {
  alignas(T) std::byte bytes[sizeof(T)];

  /*!
    @verifies PPL-SPEC-001636
  */
  T&
  slot() {
    return *reinterpret_cast<T*>(bytes);
  }

  /*!
    @verifies PPL-SPEC-001636
  */
  T&
  live() {
    return *std::launder(reinterpret_cast<T*>(bytes));
  }
};

/*!
  @verifies PPL-SPEC-001636
*/
template <typename To, typename From>
bool
exact_construct(const From& source, const To& expected) {
  Raw_Storage<To> storage;
  const Result result =
    Checked::construct<Checked_Number_Transparent_Policy<To>,
                       Checked_Number_Transparent_Policy<From>>(
      storage.slot(), source, ROUND_NOT_NEEDED);
  const bool ok = result == V_EQ && storage.live() == expected;
  std::destroy_at(&storage.live());
  return ok;
}

/*! @verifies PPL-SPEC-001636 */
bool
raw_exact_construction() {
  mpz_class integer(1);
  integer <<= 512;
  integer += 17;
  mpq_class rational(integer, 19);
  if (!exact_construct<int>(-17, -17) ||
      !exact_construct<mpz_class>(integer, integer) ||
      !exact_construct<mpq_class>(rational, rational) ||
      !exact_construct<mpz_class>(17L, mpz_class(17)) ||
      !exact_construct<mpq_class>(-19L, mpq_class(-19)) ||
      !exact_construct<mpq_class>(integer, mpq_class(integer))) {
    return false;
  }
#if PPL_SUPPORTED_DOUBLE
  if (!exact_construct<mpq_class>(0.125, mpq_class(1, 8))) {
    return false;
  }
#endif
  Raw_Storage<mpz_class> storage;
  if (Checked::construct<Checked_Number_Transparent_Policy<mpz_class>,
                         Checked_Number_Transparent_Policy<mpz_class>>(
        storage.slot(), integer, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  integer = 0;
  const bool independent = storage.live() != integer;
  std::destroy_at(&storage.live());
  int destination = 0;
  return independent &&
         Checked::assign_exact<Checked_Number_Transparent_Policy<int>,
                               Checked_Number_Transparent_Policy<short>>(
           destination, short(-23), ROUND_DOWN) == V_EQ &&
         destination == -23;
}

/*! @verifies PPL-SPEC-001636 */
bool
raw_generic_conversion() {
  bool ok = true;
#if PPL_SUPPORTED_DOUBLE && PPL_CAN_CONTROL_FPU
  Raw_Storage<double> storage;
  const Result result =
    Checked::construct<Check_Overflow_Policy<double>,
                       Checked_Number_Transparent_Policy<mpq_class>>(
      storage.slot(), mpq_class(1, 3), ROUND_UP);
  const mpq_class actual(storage.live());
  ok = actual > mpq_class(1, 3) &&
       (result_relation(result) == VR_LT || result_relation(result) == VR_LE);
  std::destroy_at(&storage.live());
#endif
  Raw_Storage<int> integral;
  const Result exact =
    Checked::construct_ext<Check_Overflow_Policy<int>,
                           Checked_Number_Transparent_Policy<short>>(
      integral.slot(), short(29), ROUND_NOT_NEEDED);
  const bool converted = exact == V_EQ && integral.live() == 29;
  std::destroy_at(&integral.live());
  return ok && converted;
}
} // namespace

BEGIN_MAIN
DO_TEST(raw_exact_construction);
DO_TEST(raw_generic_conversion);
END_MAIN
