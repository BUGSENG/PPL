/* Native interval complement boundary regressions.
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

#include "ppl-config.h"
#include "ppl_test.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <limits>

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
namespace {

/*!
  @verifies PPL-SPEC-000723
*/
template <bool Store_Open>
struct Complement_Policy : Rational_Interval_Info_Policy {
  static constexpr bool store_open = Store_Open;
  static constexpr bool store_special = false;
};

/*!
  @verifies PPL-SPEC-000723
*/
template <typename T>
struct Neighbor_Case {
  T cut;
  T predecessor;
  T successor;
};

/*!
  @verifies PPL-SPEC-000723
*/
template <typename T, typename Boundary, bool Open>
bool
complement_case(const Neighbor_Case<T>& entry, bool left, bool alias) {
  using Info = Interval_Info_Bitset<unsigned, Complement_Policy<Open>>;
  using ITV = Interval<Boundary, Info>;
  ITV context(UNIVERSE);
  context.add_constraint(I_Constraint<T, By_Value>(
    left ? GREATER_OR_EQUAL : LESS_OR_EQUAL, entry.cut));
  const ITV saved(context);
  ITV expected(UNIVERSE);
  const T adjacent = left ? entry.predecessor : entry.successor;
  if (!Open && std::isinf(adjacent)) {
    expected.assign(EMPTY);
  }
  else {
    expected.add_constraint(I_Constraint<T, By_Value>(
      left ? (Open ? LESS_THAN : LESS_OR_EQUAL)
           : (Open ? GREATER_THAN : GREATER_OR_EQUAL),
      Open ? entry.cut : adjacent));
  }
  ITV result(UNIVERSE);
  if (alias) {
    result = context;
    result.empty_intersection_assign(result);
  }
  else {
    result.add_constraint(I_Constraint<T, By_Value>(EQUAL, T(0)));
    result.empty_intersection_assign(context);
  }
  if (!result.OK() || result != expected || !context.OK() || context != saved
      || !result.is_disjoint_from(saved)) {
    nout << "native complement: bytes=" << sizeof(T) << " cut=" << entry.cut
         << " left=" << left << " alias=" << alias << " open=" << Open
         << " result empty=" << result.is_empty()
         << " expected empty=" << expected.is_empty() << '\n';
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000723
*/
template <typename T, bool Open>
bool
complement_cases_for_type() {
  const T d = std::numeric_limits<T>::denorm_min();
  const T m = std::numeric_limits<T>::min();
  const T M = std::numeric_limits<T>::max();
  const T infinity = std::numeric_limits<T>::infinity();
  const T epsilon = std::numeric_limits<T>::epsilon();
  const T high_spacing = std::ldexp(T(1),
                                   std::numeric_limits<T>::max_exponent
                                     - std::numeric_limits<T>::digits);
  const std::array<Neighbor_Case<T>, 12> cases{{
    {T(0), -d, d},
    {T(-0.0), -d, d},
    {d, T(0), T(2) * d},
    {-d, -T(2) * d, T(-0.0)},
    {m, m - d, m + d},
    {-m, -m - d, -m + d},
    {m - d, m - T(2) * d, m},
    {-m + d, -m, -m + T(2) * d},
    {M, M - high_spacing, infinity},
    {-M, -infinity, -M + high_spacing},
    {T(1), T(1) - epsilon / T(2), T(1) + epsilon},
    {T(-1), -T(1) - epsilon, -T(1) + epsilon / T(2)}
  }};
  using Wrapped = Checked_Number<T, Checked_Number_Transparent_Policy<T>>;
  for (const auto& entry : cases) {
    for (bool left : {false, true}) {
      for (bool alias : {false, true}) {
        if (!complement_case<T, T, Open>(entry, left, alias)
            || !complement_case<T, Wrapped, Open>(entry, left, alias)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000723
*/
struct Rounding_Guard {
  int saved = std::fegetround();
  /*! \brief
    Restore the saved C rounding mode when available, ignoring restoration
    status.

    @verifies PPL-SPEC-000723
  */
  ~Rounding_Guard() {
    if (saved != -1) {
      (void) std::fesetround(saved);
    }
  }
};

/*!
  @verifies PPL-SPEC-000723
*/
template <bool Open>
bool
complements_in_each_rounding_mode() {
  Rounding_Guard guard;
  if (guard.saved == -1) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return false;
    }
#if PPL_SUPPORTED_FLOAT
    if (!complement_cases_for_type<float, Open>()) {
      return false;
    }
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!complement_cases_for_type<double, Open>()) {
      return false;
    }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!complement_cases_for_type<long double, Open>()) {
      return false;
    }
#endif
    if (std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000723 */
bool
closed_native_complements_use_exact_neighbors() {
  return complements_in_each_rounding_mode<false>();
}

/*! @verifies PPL-SPEC-000723 */
bool
open_native_complements_keep_exact_cutoffs() {
  return complements_in_each_rounding_mode<true>();
}

} // namespace

BEGIN_MAIN
DO_TEST(closed_native_complements_use_exact_neighbors);
DO_TEST(open_native_complements_keep_exact_cutoffs);
END_MAIN

#else
int
main() {
  std::cout << "Native floating intervals are not configured.\n";
  return 77;
}
#endif
