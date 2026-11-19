/* Native scalar special-marker construction tests.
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
#include "Checked_Number_defs.hh"
#include <algorithm>
#include <array>
#include <cfenv>
#include <iostream>
#include <limits>
#include <cmath>
#include <cstddef>
#include <memory>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000849
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000849
*/
const std::array<Rounding_Dir, 8> directions = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000849
*/
template <typename T, typename Special>
bool
answer(T& output, Result result, Rounding_Dir direction) {
  constexpr Result_Class kind = Special::vclass;
  Result expected;
  if constexpr (std::is_floating_point_v<T>) {
    expected = kind == VC_NAN              ? V_NAN
               : kind == VC_MINUS_INFINITY ? V_EQ_MINUS_INFINITY
                                           : V_EQ_PLUS_INFINITY;
    if constexpr (kind == VC_NAN) {
      if (!std::isnan(output)) {
        return false;
      }
    } else if (!std::isinf(output) ||
               std::signbit(output) != (kind == VC_MINUS_INFINITY)) {
      return false;
    }
  } else {
    if constexpr (kind == VC_NAN) {
      expected = V_NAN | V_UNREPRESENTABLE;
    } else if (kind == VC_MINUS_INFINITY && round_up(direction)) {
      expected = V_LT_INF;
      if (output != std::numeric_limits<T>::min()) {
        return false;
      }
    } else if (kind == VC_PLUS_INFINITY && round_down(direction)) {
      expected = V_GT_SUP;
      if (output != std::numeric_limits<T>::max()) {
        return false;
      }
    } else {
      expected = (kind == VC_MINUS_INFINITY ? V_EQ_MINUS_INFINITY
                                            : V_EQ_PLUS_INFINITY) |
                 V_UNREPRESENTABLE;
    }
  }
  output = T(7);
  return result == expected && output == T(7);
}

/*!
  @verifies PPL-SPEC-000849
*/
template <typename T, typename Special>
bool
marker_case(const Special& marker) {
  for (Rounding_Dir direction : directions) {
    if (round_not_needed(direction) &&
        (!std::is_floating_point_v<T> || Special::vclass == VC_NAN)) {
      continue;
    }
    T live = T(17);
    const Result live_result = construct(live, marker, direction);
    if (!answer<T, Special>(live, live_result, direction)) {
      return false;
    }
    const Result replacement_result = construct(live, marker, direction);
    if (!answer<T, Special>(live, replacement_result, direction)) {
      return false;
    }

    alignas(T) std::byte storage[sizeof(T)];
    T* const address = reinterpret_cast<T*>(storage);
    const Result fresh_result = construct(*address, marker, direction);
    T* const fresh = std::launder(address);
    const bool passed = answer<T, Special>(*fresh, fresh_result, direction);
    std::destroy_at(fresh);
    if (!passed) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000849
*/
template <typename T>
bool
scalar_type() {
  return marker_case<T>(MINUS_INFINITY) && marker_case<T>(PLUS_INFINITY) &&
         marker_case<T>(NOT_A_NUMBER);
}

/*! @verifies PPL-SPEC-000849 Checks special construction/replacement in
    all native integer storage widths, unsupported/inward results and reuse.
 */
bool
native_integer_construction() {
  return scalar_type<char>() && scalar_type<signed char>() &&
         scalar_type<unsigned char>() && scalar_type<short>() &&
         scalar_type<unsigned short>() && scalar_type<int>() &&
         scalar_type<unsigned int>() && scalar_type<long>() &&
         scalar_type<unsigned long>() && scalar_type<long long>() &&
         scalar_type<unsigned long long>();
}

/*! @verifies PPL-SPEC-000849 Checks available floating scalar lifetimes,
    exact special classes, native payloads and every admitted request. */
bool
floating_construction() {
  bool passed = true;
#if PPL_SUPPORTED_FLOAT
  passed = scalar_type<float>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed = scalar_type<double>() && passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = scalar_type<long double>() && passed;
#endif
  return passed;
}

/*!
  \brief Run the nativespecialconstructionspec1 contract controls and report
    their outcome.
  @verifies PPL-SPEC-000849
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the nativespecialconstructionspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000849
*/
int
main() {
  const Test tests[] = {
    {"native_integer_construction", native_integer_construction},
    {"floating_construction", floating_construction}};
  const int original = std::fegetround();
  bool passed = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    for (const Test& test : tests) {
      bool result = false;
      try {
        result = test.function();
      } catch (const std::exception& error) {
        std::cerr << test.name << ": " << error.what() << '\n';
      }
      if (!result || std::fegetround() != mode) {
        std::cerr << test.name << " failed in hardware mode " << mode << '\n';
        passed = false;
      }
    }
  }
  if (std::fesetround(original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
