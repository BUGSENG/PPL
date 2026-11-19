/* Type-selected native inexact-state helper tests.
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
#include <cfenv>
#include <iostream>
#include <stdexcept>
#include <type_traits>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000917
*/
template <typename T>
struct No_Handler_Policy : Check_Overflow_Policy<T> {
  static constexpr bool convertible = false;
};

/*!
  @verifies PPL-SPEC-000917
*/
template <typename T, bool Related>
bool
trait_case() {
  static_assert(FPU_Related<T>::value == Related);
  static_assert(std::is_same_v<decltype(maybe_reset_fpu_inexact<T>()), void>);
  static_assert(std::is_same_v<decltype(maybe_check_fpu_inexact<T>()), int>);
  return FPU_Related<T>::value == Related;
}

/*!
  @verifies PPL-SPEC-000917
*/
template <typename T>
bool
unrelated_case() {
  if (!trait_case<T, false>()) {
    return false;
  }
  const int direction = std::fegetround();
  const int exception_sets[] = {0, FE_INEXACT, FE_INEXACT | FE_INVALID};
  for (int flags : exception_sets) {
    if (std::feclearexcept(FE_ALL_EXCEPT) != 0 ||
        std::feraiseexcept(flags) != 0) {
      return false;
    }
    const int before = std::fetestexcept(FE_ALL_EXCEPT);
    if (maybe_check_fpu_inexact<T>() != 0 ||
        std::fetestexcept(FE_ALL_EXCEPT) != before) {
      return false;
    }
    maybe_reset_fpu_inexact<T>();
    if (maybe_check_fpu_inexact<T>() != 0 ||
        std::fetestexcept(FE_ALL_EXCEPT) != before ||
        std::fegetround() != direction) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000917
*/
template <typename T>
bool
integral_case() {
  return unrelated_case<T>() &&
         unrelated_case<Checked_Number<T, No_Handler_Policy<T>>>();
}

/*! @verifies PPL-SPEC-000917 Checks trait forwarding and unrelated-type
    no-op/query behavior with independently seeded exception flags and
    no policy/default or initialization dependency. */
bool
unrelated_types() {
  return integral_case<char>() && integral_case<signed char>() &&
         integral_case<unsigned char>() && integral_case<short>() &&
         integral_case<unsigned short>() && integral_case<int>() &&
         integral_case<unsigned int>() && integral_case<long>() &&
         integral_case<unsigned long>() && integral_case<long long>() &&
         integral_case<unsigned long long>() && integral_case<mpz_class>() &&
         integral_case<mpq_class>() && unrelated_case<const float>() &&
         unrelated_case<volatile double>() &&
         unrelated_case<const volatile long double>();
}

/*!
  @verifies PPL-SPEC-000917
*/
template <typename T>
bool
related_case() {
  if (!trait_case<T, true>()) {
    return false;
  }
  const int direction = std::fegetround();
#if PPL_CAN_CONTROL_FPU
  if (std::feclearexcept(FE_ALL_EXCEPT) != 0) {
    return false;
  }
  const int clear = fpu_check_inexact();
  if ((clear != 0 && clear != -1) || maybe_check_fpu_inexact<T>() != clear) {
    return false;
  }
  if (std::feraiseexcept(FE_INEXACT) != 0) {
    return false;
  }
  const int raised = fpu_check_inexact();
  if (raised != (clear == -1 ? -1 : 1) ||
      maybe_check_fpu_inexact<T>() != raised) {
    return false;
  }
  const int flags = std::fetestexcept(FE_ALL_EXCEPT);
  if (maybe_check_fpu_inexact<T>() != raised ||
      std::fetestexcept(FE_ALL_EXCEPT) != flags) {
    return false;
  }
  maybe_reset_fpu_inexact<T>();
  if (fpu_check_inexact() != clear || maybe_check_fpu_inexact<T>() != clear) {
    return false;
  }
#else
  bool reset_caught = false, query_caught = false;
  try {
    maybe_reset_fpu_inexact<T>();
  } catch (const std::logic_error&) {
    reset_caught = true;
  }
  try {
    (void) maybe_check_fpu_inexact<T>();
  } catch (const std::logic_error&) {
    query_caught = true;
  }
  if (!reset_caught || !query_caught) {
    return false;
  }
#endif
  return std::fegetround() == direction;
}

/*! @verifies PPL-SPEC-000917 Checks raw and checked floating trait values,
    exact backend forwarding, independent inexact-flag observations and
    actual unavailable-backend exceptions without requiring scalar objects. */
bool
related_types() {
  return related_case<float>() && related_case<double>() &&
         related_case<long double>() &&
         related_case<Checked_Number<float, No_Handler_Policy<float>>>() &&
         related_case<Checked_Number<double, No_Handler_Policy<double>>>() &&
         related_case<
           Checked_Number<long double, No_Handler_Policy<long double>>>();
}

} // namespace

/*!
  \brief Run the numericinexactselectionspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000917
*/
int
main() {
  std::fenv_t original;
  if (std::fegetenv(&original) != 0) {
    return 1;
  }
  bool passed = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    if (!unrelated_types() || std::fegetround() != mode) {
      std::cerr << "unrelated inexact helpers failed in hardware mode "
                << mode << '\n';
      passed = false;
    }
  }
#if PPL_CAN_CONTROL_FPU
  fpu_initialize_control_functions();
#endif
  if (std::fesetround(FE_UPWARD) != 0) {
    return 1;
  }
  if (!related_types() || std::fegetround() != FE_UPWARD) {
    std::cerr << "related inexact helpers failed\n";
    passed = false;
  }
  if (std::fesetenv(&original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
