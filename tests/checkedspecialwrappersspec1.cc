/* Checked scalar special-marker policy wrapper tests.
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

#include "ppl-config.h"
#include "Checked_Number_defs.hh"
#include <algorithm>
#include <array>
#include <cfenv>
#include <iostream>
#include <limits>
#include <cmath>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

struct Marker_Error : std::runtime_error {
  Marker_Error() : std::runtime_error("marker handler rejected result") {
  }
};

template <typename T, bool Infinity, bool Nan>
struct Recording_Policy : Check_Overflow_Policy<T> {
  static constexpr bool has_infinity = Infinity, has_nan = Nan;
  static inline unsigned calls = 0;
  static inline Result last = V_EMPTY;
  static inline bool throwing = false;

  static void
  reset(bool should_throw = false) {
    calls = 0;
    last = V_EMPTY;
    throwing = should_throw;
  }

  static void
  handle_result(Result result) {
    ++calls;
    last = result;
    if (throwing) {
      throw Marker_Error();
    }
  }
};

template <typename T, bool Infinity, bool Nan>
struct Constructor_Policy : Recording_Policy<T, Infinity, Nan> {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_DOWN;
};

template <typename T, bool Infinity, bool Nan>
struct Assignment_Policy : Recording_Policy<T, Infinity, Nan> {
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_UP;
};

constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

const std::array<Rounding_Dir, 8> directions = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

template <typename T, bool Infinity, bool Nan, typename Special>
bool
result_matches(Result result, Rounding_Dir direction) {
  constexpr Result_Class kind = Special::vclass;
  if constexpr (kind == VC_NAN) {
    if constexpr (Nan) {
      return result == V_NAN;
    } else if constexpr (std::is_integral_v<T>) {
      return result == (V_NAN | V_UNREPRESENTABLE);
    } else {
      return result == V_NAN || result == (V_NAN | V_UNREPRESENTABLE);
    }
  } else if constexpr (Infinity) {
    return result == (kind == VC_MINUS_INFINITY ? V_EQ_MINUS_INFINITY
                                                : V_EQ_PLUS_INFINITY);
  } else {
    if constexpr (std::is_integral_v<T>) {
      if (kind == VC_MINUS_INFINITY && round_up(direction)) {
        return result == V_LT_INF;
      }
      if (kind == VC_PLUS_INFINITY && round_down(direction)) {
        return result == V_GT_SUP;
      }
    }
    return result == ((kind == VC_MINUS_INFINITY ? V_EQ_MINUS_INFINITY
                                                 : V_EQ_PLUS_INFINITY) |
                      V_UNREPRESENTABLE);
  }
}

template <typename T, bool Infinity, bool Nan, typename Policy,
          typename Special>
bool
payload_matches(Checked_Number<T, Policy>& output, Rounding_Dir direction) {
  constexpr Result_Class kind = Special::vclass;
  if constexpr (kind == VC_NAN) {
    if constexpr (Nan) {
      if (!is_not_a_number(output)) {
        return false;
      }
      if constexpr (std::is_integral_v<T>) {
        const T expected = std::numeric_limits<T>::is_signed
                             ? static_cast<T>(std::numeric_limits<T>::min() +
                                              unsigned(Infinity))
                             : static_cast<T>(std::numeric_limits<T>::max() -
                                              2 * unsigned(Infinity));
        if (output.raw_value() != expected) {
          return false;
        }
      }
    }
  } else if constexpr (Infinity) {
    if (infinity_sign(output) != (kind == VC_MINUS_INFINITY ? -1 : 1)) {
      return false;
    }
    if constexpr (std::is_floating_point_v<T>) {
      if (!std::isinf(output.raw_value()) ||
          std::signbit(output.raw_value()) != (kind == VC_MINUS_INFINITY)) {
        return false;
      }
    }
  } else if constexpr (std::is_integral_v<T>) {
    if (kind == VC_MINUS_INFINITY && round_up(direction)) {
      const T expected =
        std::numeric_limits<T>::is_signed
          ? static_cast<T>(std::numeric_limits<T>::min() + unsigned(Nan))
          : T(0);
      if (output.raw_value() != expected) {
        return false;
      }
    }
    if (kind == VC_PLUS_INFINITY && round_down(direction) &&
        output.raw_value() !=
          static_cast<T>(
            std::numeric_limits<T>::max() -
            (std::numeric_limits<T>::is_signed ? 0U : unsigned(Nan)))) {
      return false;
    }
  }
  output.raw_value() = T(7);
  return output.raw_value() == 7;
}

template <typename T, bool Infinity, bool Nan, typename Special>
bool
marker_case(const Special& marker) {
  using P = Recording_Policy<T, Infinity, Nan>;
  using Explicit = Checked_Number<T, P>;
  using Default = Checked_Number<T, Constructor_Policy<T, Infinity, Nan>>;
  using Assignment = Checked_Number<T, Assignment_Policy<T, Infinity, Nan>>;
  for (Rounding_Dir direction : directions) {
    if (round_not_needed(direction) &&
        (Special::vclass == VC_NAN || !Infinity)) {
      continue;
    }
    for (bool ignored : {false, true}) {
      P::reset();
      Explicit value(marker, direction, ignored);
      if (P::calls != 1 ||
          !result_matches<T, Infinity, Nan, Special>(P::last, direction) ||
          !payload_matches<T, Infinity, Nan, P, Special>(value, direction)) {
        return false;
      }
      P::reset(true);
      bool caught = false;
      try {
        Explicit failed(marker, direction, ignored);
      } catch (const Marker_Error&) {
        caught = true;
      }
      if (!caught || P::calls != 1 ||
          !result_matches<T, Infinity, Nan, Special>(P::last, direction)) {
        return false;
      }
    }
  }
  for (bool ignored : {false, true}) {
    P::reset();
    Default value(marker, ignored);
    if (P::calls != 1 ||
        !result_matches<T, Infinity, Nan, Special>(P::last, ROUND_DOWN) ||
        !payload_matches<T, Infinity, Nan,
                         Constructor_Policy<T, Infinity, Nan>, Special>(
          value, ROUND_DOWN)) {
      return false;
    }
    P::reset(true);
    bool caught = false;
    try {
      Default failed(marker, ignored);
    } catch (const Marker_Error&) {
      caught = true;
    }
    if (!caught || P::calls != 1 ||
        !result_matches<T, Infinity, Nan, Special>(P::last, ROUND_DOWN)) {
      return false;
    }
  }
  Assignment destination;
  destination.raw_value() = T(7);
  P::reset();
  Assignment& reference = (destination = marker);
  if (&reference != &destination || P::calls != 1 ||
      !result_matches<T, Infinity, Nan, Special>(P::last, ROUND_UP) ||
      !payload_matches<T, Infinity, Nan, Assignment_Policy<T, Infinity, Nan>,
                       Special>(destination, ROUND_UP)) {
    return false;
  }
  P::reset(true);
  bool caught = false;
  try {
    destination = marker;
  } catch (const Marker_Error&) {
    caught = true;
  }
  destination.raw_value() = T(7);
  if (!caught || P::calls != 1 || destination.raw_value() != 7 ||
      !result_matches<T, Infinity, Nan, Special>(P::last, ROUND_UP)) {
    return false;
  }
  P::throwing = false;
  return Special::vclass == marker.vclass;
}

template <typename T, bool Infinity, bool Nan>
bool
infinity_configuration() {
  return marker_case<T, Infinity, Nan>(MINUS_INFINITY) &&
         marker_case<T, Infinity, Nan>(PLUS_INFINITY);
}

template <typename T, bool Infinity, bool Nan>
bool
nan_configuration() {
  return marker_case<T, Infinity, Nan>(NOT_A_NUMBER);
}

template <typename T>
bool
all_configurations() {
  return infinity_configuration<T, false, false>() &&
         infinity_configuration<T, true, false>() &&
         infinity_configuration<T, false, true>() &&
         infinity_configuration<T, true, true>() &&
         nan_configuration<T, false, false>() &&
         nan_configuration<T, true, false>() &&
         nan_configuration<T, false, true>() &&
         nan_configuration<T, true, true>();
}

/*! @verifies PPL-SPEC-000848 Checks all native integer widths/policies,
    explicit/default special construction, assignment identity, exact
    handler delivery, independent defaults and handler exceptions. */
bool
native_wrappers() {
  return all_configurations<char>() && all_configurations<signed char>() &&
         all_configurations<unsigned char>() && all_configurations<short>() &&
         all_configurations<unsigned short>() && all_configurations<int>() &&
         all_configurations<unsigned int>() && all_configurations<long>() &&
         all_configurations<unsigned long>() &&
         all_configurations<long long>() &&
         all_configurations<unsigned long long>();
}

/*! @verifies PPL-SPEC-000848 Checks GMP special constructors/assignments,
    supported integer NaNs, unsupported results, policy exceptions and reuse.
 */
bool
gmp_wrappers() {
  return all_configurations<mpz_class>() &&
         infinity_configuration<mpq_class, false, false>() &&
         infinity_configuration<mpq_class, true, false>() &&
         infinity_configuration<mpq_class, false, true>() &&
         infinity_configuration<mpq_class, true, true>() &&
         nan_configuration<mpq_class, false, false>() &&
         nan_configuration<mpq_class, true, false>();
}

/*! @verifies PPL-SPEC-000848 Checks available native floating formats,
    supported special payloads and constructor/operator handler dispatch. */
bool
floating_wrappers() {
  bool passed = true;
#if PPL_SUPPORTED_FLOAT
  passed = infinity_configuration<float, true, true>() &&
           nan_configuration<float, true, true>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed = infinity_configuration<double, true, true>() &&
           nan_configuration<double, true, true>() && passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = infinity_configuration<long double, true, true>() &&
           nan_configuration<long double, true, true>() && passed;
#endif
  return passed;
}

struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

int
main() {
  const Test tests[] = {{"native_wrappers", native_wrappers},
                        {"gmp_wrappers", gmp_wrappers},
                        {"floating_wrappers", floating_wrappers}};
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
