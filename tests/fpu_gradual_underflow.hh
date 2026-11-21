/* Shared gradual-underflow checks for C++ and mixed C/C++ test programs.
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

#ifndef PPL_tests_fpu_gradual_underflow_hh
#define PPL_tests_fpu_gradual_underflow_hh 1

#include <iostream>
#include <limits>

// Keep optional native helpers available without warnings when no native
// floating-point type satisfies the configured support requirements.
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
#define PPL_TEST_UNUSED_WITHOUT_NATIVE_FP
#else // !(PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
      // PPL_SUPPORTED_LONG_DOUBLE)
#define PPL_TEST_UNUSED_WITHOUT_NATIVE_FP [[maybe_unused]]
#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
       // PPL_SUPPORTED_LONG_DOUBLE

namespace {

/* @satisfies PPL-SPEC-001725 */
template <typename T>
PPL_TEST_UNUSED_WITHOUT_NATIVE_FP bool
check_gradual_underflow(const char* type) {
  if constexpr (std::numeric_limits<T>::radix == 2 &&
                std::numeric_limits<T>::has_denorm == std::denorm_present) {
    // Volatile operands/results force runtime arithmetic and storage in T.
    // Every result is exact, so no particular rounding direction is needed.
    volatile T normal = std::numeric_limits<T>::min();
    volatile T denormal = std::numeric_limits<T>::denorm_min();
    volatile T two = T(2);
    volatile T positive_half = normal / two;
    volatile T negative_half = -normal / two;
    volatile T positive_restored = positive_half * two;
    volatile T negative_restored = negative_half * two;
    // A subnormal input must remain nonzero, rather than becoming zero/zero.
    volatile T positive_ratio = denormal / denormal;
    volatile T negative_ratio = -denormal / denormal;
    const bool results =
      positive_half > T(0) && positive_half < normal &&
      negative_half < T(0) && negative_half > -normal &&
      positive_restored >= normal && positive_restored <= normal &&
      negative_restored >= -normal && negative_restored <= -normal;
    const bool inputs = positive_ratio >= T(1) && positive_ratio <= T(1) &&
                        negative_ratio >= T(-1) && negative_ratio <= T(-1);
    if (!results || !inputs) {
      std::cerr << type << " gradual underflow: results=" << results
                << ", inputs=" << inputs << std::endl;
    }
    return results && inputs;
  }
  return true;
}

/*!
  \brief Check selected native floating formats in the current environment.
  \return True when every selected binary format with subnormals passes.
    Unselected types and other format families make no probe claim.
  @satisfies PPL-SPEC-001725
*/
bool
check_supported_gradual_underflow() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = check_gradual_underflow<float>("float") && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = check_gradual_underflow<double>("double") && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = check_gradual_underflow<long double>("long double") && ok;
#endif
  return ok;
}

} // namespace

#undef PPL_TEST_UNUSED_WITHOUT_NATIVE_FP

#endif // !defined(PPL_tests_fpu_gradual_underflow_hh)
