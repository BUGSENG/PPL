/* Native coefficient lifetime and scalar adapter tests.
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
#include "Checked_Number_defs.hh"
#include <type_traits>
#include <limits>
#include <utility>
#include <cstdio>
#include <cstdint>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-001639
*/
template <typename T>
struct Recording : Check_Overflow_Policy<T> {
  inline static unsigned calls = 0;

  /*! \brief
    Count a result-handler invocation, deliberately ignoring its status
    value.

    @verifies PPL-SPEC-001639
  */
  static void
  handle_result(Result) {
    ++calls;
  }
};

/*!
  @verifies PPL-SPEC-001639
*/
template <typename T>
bool
check_native() {
  using N = Checked_Number<T, Recording<T>>;
  static_assert(std::is_trivially_move_constructible_v<N>);
  static_assert(std::is_nothrow_move_constructible_v<N>);

  static_assert(!std::is_trivially_copy_constructible_v<N>);
  static_assert(!std::is_trivially_copyable_v<N>);
  static_assert(!std::is_aggregate_v<N>);
  static_assert(std::is_trivially_destructible_v<N>);
  static_assert(std::is_standard_layout_v<N>);
  static_assert(sizeof(N) == sizeof(T) && alignof(N) == alignof(T));
  for (T value : {T(0), T(1), std::numeric_limits<T>::min(),
                  std::numeric_limits<T>::max()}) {
    N source;
    source.raw_value() = value;
    N moved(std::move(source));
    N copied(source);
    N assigned;
    assigned = std::move(source);
    if (moved.raw_value() != value || copied.raw_value() != value ||
        assigned.raw_value() != value || source.raw_value() != value ||
        Recording<T>::calls != 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000850
  @verifies PPL-SPEC-001639
*/
bool
unchanged_non_native() {
  using Z = Checked_Number<mpz_class, Extended_Number_Policy>;
  using Q = Checked_Number<mpq_class, Extended_Number_Policy>;
  using F = Checked_Number<double, Extended_Number_Policy>;
  static_assert(!std::is_trivially_move_constructible_v<Z>);
  static_assert(!std::is_trivially_move_constructible_v<Q>);
  static_assert(!std::is_trivially_move_constructible_v<F>);
  Z original;
  original.raw_value() = 17;
  original.raw_value() <<= 300;
  Z copy(std::move(original));
  if (copy.raw_value() != original.raw_value()) {
    return false;
  }
  original.raw_value() = 0;
  if (copy.raw_value() == 0) {
    return false;
  }
  Q rational;
  rational.raw_value() = mpq_class(1, 7);
  Q copied(std::move(rational));
  rational.raw_value() = 0;
  return copied.raw_value() == mpq_class(1, 7);
}

/*! @verifies PPL-SPEC-001639 */
bool
native_integral_moves() {
  return check_native<char>() && check_native<signed char>() &&
         check_native<unsigned char>() && check_native<short>() &&
         check_native<unsigned short>() && check_native<int>() &&
         check_native<unsigned>() && check_native<long>() &&
         check_native<unsigned long>() && check_native<long long>() &&
         check_native<unsigned long long>();
}

/*! @verifies PPL-SPEC-001639
    @verifies PPL-SPEC-000850 */
bool
excluded_storage_copies() {
  return unchanged_non_native();
}
} // namespace

BEGIN_MAIN
DO_TEST(native_integral_moves);
DO_TEST(excluded_storage_copies);
END_MAIN
