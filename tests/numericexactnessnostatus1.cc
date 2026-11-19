/* Exact native arithmetic without usable inexact-status reporting.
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
#include <exception>
#include <iostream>
#include <limits>

using namespace Parma_Polyhedra_Library;

namespace {

#if !PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG && PPL_CAN_CONTROL_FPU &&            \
  defined(PPL_HAVE_FENV_H) && !(defined(__i386__) && defined(__GNUC__)) &&   \
  !defined(__sparc) && !defined(sparc) && !defined(__sparc__) &&             \
  (PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE)
#define PPL_TEST_C99_UNKNOWN_INEXACT 1

class Environment_Guard {
public:
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  bool
  valid() const {
    return held;
  }

private:
  std::fenv_t saved;
  bool held;
};

template <typename F, typename From>
bool
exact_conversion(const From& from) {
  using Number = Checked_Number<F, Extended_Number_Policy>;
  F raw = F(-7);
  const int mode = std::fegetround();
  const Result backend_status = assign_r(raw, from, ROUND_CHECK);
  // The represented integer 3 is exact in every admitted binary format.
  if (raw != F(3) || (result_relation(backend_status) & VR_EQ) == 0) {
    return false;
  }
  Number constructed(from, ROUND_NOT_NEEDED);
  Number assigned;
  const Result status = assign_r(assigned, from, ROUND_NOT_NEEDED);
  return constructed.raw_value() == F(3) && assigned.raw_value() == F(3) &&
         (result_relation(status) & VR_EQ) != 0 && std::fegetround() == mode;
}

template <typename F>
bool
format_exactness() {
  using Number = Checked_Number<F, Extended_Number_Policy>;
  if (fpu_check_inexact() != -1 || !exact_conversion<F>(3) ||
      !exact_conversion<F>(3LL)) {
    return false;
  }
  Number half;
  const Result half_status = div_assign_r(half, F(1), F(2), ROUND_NOT_NEEDED);
  // 1/2 is a finite dyadic, independently of any inexact-status observation.
#ifdef NDEBUG
  const Result expected_half_status = V_LGE;
#else
  const Result expected_half_status = V_LE;
#endif
  if (half.raw_value() != F(0.5) || half_status != expected_half_status) {
    return false;
  }
  F raw;
  const Result status = div_assign_r(raw, F(1), F(2), ROUND_CHECK);
  if (raw != F(0.5) || status != V_LE) {
    return false;
  }
  return true;
}

#endif

/*! @verifies PPL-SPEC-000127 Checks exact native integer and floating-point
    conversions and dyadic division when only inexact-status reporting is
   absent. */
bool
exact_native_operations_with_unknown_status() {
#ifdef PPL_TEST_C99_UNKNOWN_INEXACT
  const Environment_Guard saved;
  if (!saved.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
#if PPL_SUPPORTED_FLOAT
    if (!format_exactness<float>()) {
      return false;
    }
#if PPL_SUPPORTED_DOUBLE
    if (!exact_conversion<float>(double(3))) {
      return false;
    }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!exact_conversion<float>(static_cast<long double>(3))) {
      return false;
    }
#endif
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!format_exactness<double>()) {
      return false;
    }
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!exact_conversion<double>(static_cast<long double>(3))) {
      return false;
    }
#endif
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!format_exactness<long double>()) {
      return false;
    }
#endif
    if (std::fegetround() != mode) {
      return false;
    }
  }
#endif
  return true;
}

} // namespace

/*!
  \brief Run the numericexactnessnostatus1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000127
*/
int
main() {
  try {
    if (!exact_native_operations_with_unknown_status()) {
      return 1;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
#ifndef PPL_TEST_C99_UNKNOWN_INEXACT
  std::cout
    << "Native C99 floating-point control with unknown inexact status is not configured.\n";
  return 77;
#else
  return 0;
#endif
}
