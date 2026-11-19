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
site: https://bugseng.com/ppl . */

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

/*!
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000848
*/
struct Marker_Error : std::runtime_error {
  /*!
    @verifies PPL-SPEC-000551
    @verifies PPL-SPEC-000848
  */
  Marker_Error() : std::runtime_error("marker handler rejected result") {
  }
};

/*!
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000848
*/
template <typename T, bool Infinity, bool Nan>
struct Recording_Policy : Check_Overflow_Policy<T> {
  static constexpr bool has_infinity = Infinity, has_nan = Nan;
  static inline unsigned calls = 0;
  static inline Result last = V_EMPTY;
  static inline bool throwing = false;

  /*!
    @verifies PPL-SPEC-000551
    @verifies PPL-SPEC-000848
  */
  static void
  reset(bool should_throw = false) {
    calls = 0;
    last = V_EMPTY;
    throwing = should_throw;
  }

  /*!
    @verifies PPL-SPEC-000551
    @verifies PPL-SPEC-000848
  */
  static void
  handle_result(Result result) {
    ++calls;
    last = result;
    if (throwing) {
      throw Marker_Error();
    }
  }
};

/*!
  @verifies PPL-SPEC-000848
*/
template <typename T, bool Infinity, bool Nan>
struct Constructor_Policy : Recording_Policy<T, Infinity, Nan> {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_DOWN;
};

/*!
  @verifies PPL-SPEC-000848
*/
template <typename T, bool Infinity, bool Nan>
struct Assignment_Policy : Recording_Policy<T, Infinity, Nan> {
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_UP;
};

/*!
  @verifies PPL-SPEC-000848
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000848
*/
const std::array<Rounding_Dir, 8> directions = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000848
*/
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

/*!
  @verifies PPL-SPEC-000848
*/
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

/*!
  @verifies PPL-SPEC-000848
*/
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

/*!
  @verifies PPL-SPEC-000848
*/
template <typename T, bool Infinity, bool Nan>
bool
infinity_configuration() {
  return marker_case<T, Infinity, Nan>(MINUS_INFINITY) &&
         marker_case<T, Infinity, Nan>(PLUS_INFINITY);
}

/*!
  @verifies PPL-SPEC-000848
*/
template <typename T, bool Infinity, bool Nan>
bool
nan_configuration() {
  return marker_case<T, Infinity, Nan>(NOT_A_NUMBER);
}

/*!
  @verifies PPL-SPEC-000848
*/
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

/*!
  \brief Run the selected checked-scalar contract controls.
  @verifies PPL-SPEC-000848
*/
struct Test {
  const char* name;
  bool (*function)();
};


/*!
  @verifies PPL-SPEC-001654
*/
template <typename T>
struct Remainder_Finite_Policy : Checked_Number_Transparent_Policy<T> {
  static constexpr bool has_infinity = false;
  static constexpr bool has_nan = false;
  static inline unsigned calls = 0;
  /*!
    @verifies PPL-SPEC-001654
  */
  static void handle_result(Result r) {
    ++calls;
    if (r != V_EQ) throw std::runtime_error("inexact extended remainder");
  }
};

/*!
  @verifies PPL-SPEC-001654
*/
template <typename T>
T remainder_entry(int numerator) {
  if constexpr (std::is_same_v<T, mpq_class>) {
    mpq_class value(numerator, 2);
    value.canonicalize();
    return value;
  }
  else if constexpr (std::is_floating_point_v<T>) {
    return T(numerator) / T(2);
  }
  else return T(numerator);
}

/*!
  @verifies PPL-SPEC-001654
*/
template <typename T>
bool infinite_divisor_family() {
  using F = Checked_Number<T, Remainder_Finite_Policy<T>>;
  using E = Checked_Number<T, Extended_Number_Policy>;
  for (int sign : {-1, 1}) {
    for (int numerator : {-3, 0, 1, 5}) {
      const T expected = remainder_entry<T>(numerator);
      const F x(expected, ROUND_IGNORE);
      const E y = sign < 0 ? E(MINUS_INFINITY, ROUND_IGNORE)
                           : E(PLUS_INFINITY, ROUND_IGNORE);
      const E source_y(y);
      for (Rounding_Dir direction : {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                                     ROUND_NOT_NEEDED}) {
        for (bool strict : {false, true}) {
          const Rounding_Dir dir = strict ? direction | ROUND_STRICT_RELATION
                                          : direction;
          E out(0, ROUND_IGNORE);
          if (rem_assign_r(out, x, y, dir) != V_EQ
              || out.raw_value() != expected) return false;
          F dividend_alias(x);
          Remainder_Finite_Policy<T>::calls = 0;
          if (rem_assign_r(dividend_alias, dividend_alias, y, dir) != V_EQ
              || dividend_alias.raw_value() != expected
              || Remainder_Finite_Policy<T>::calls != 0) return false;
          E divisor_alias(y);
          if (rem_assign_r(divisor_alias, x, divisor_alias, dir) != V_EQ
              || divisor_alias.raw_value() != expected) return false;
        }
      }
      E same_x(expected, ROUND_IGNORE), same_out(0, ROUND_IGNORE);
      if (rem_assign_r(same_out, same_x, y, ROUND_IGNORE) != V_EQ
          || same_out.raw_value() != expected) return false;
      F compound(x);
      Remainder_Finite_Policy<T>::calls = 0;
      if (&(compound %= y) != &compound || compound.raw_value() != expected
          || Remainder_Finite_Policy<T>::calls != 1) return false;
      // Inspect the special representation without applying GMP arithmetic.
      if constexpr (std::is_same_v<T, mpq_class>) {
        if (y.raw_value().get_num() != source_y.raw_value().get_num()
            || y.raw_value().get_den() != source_y.raw_value().get_den()) return false;
      }
      else if constexpr (std::is_same_v<T, mpz_class>) {
        if (infinity_sign(y) != infinity_sign(source_y)) return false;
      }
      else if (y.raw_value() != source_y.raw_value()) return false;
      if (x.raw_value() != expected) return false;
      const T finite_divisor_entry(2);
      const F finite_divisor(finite_divisor_entry, ROUND_IGNORE);
      const T finite_expected = [&] {
        if constexpr (std::is_floating_point_v<T>
                      || std::is_same_v<T, mpq_class>) {
          return remainder_entry<T>(numerator == 5 ? 1 : numerator);
        }
        else return T(numerator % 2);
      }();
      F finite_out;
      if (rem_assign_r(finite_out, x, finite_divisor, ROUND_IGNORE) != V_EQ
          || finite_out.raw_value() != finite_expected) return false;
      const E extended_finite_divisor(finite_divisor_entry, ROUND_IGNORE);
      if (rem_assign_r(finite_out, x, extended_finite_divisor, ROUND_IGNORE)
            != V_EQ || finite_out.raw_value() != finite_expected) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001654 */
bool mixed_policy_infinite_divisor_remainders() {
  bool ok = infinite_divisor_family<int>()
    && infinite_divisor_family<long long>()
    && infinite_divisor_family<mpq_class>()
    && infinite_divisor_family<mpz_class>();
#if PPL_SUPPORTED_FLOAT
  ok = infinite_divisor_family<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = infinite_divisor_family<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = infinite_divisor_family<long double>() && ok;
#endif
  return ok;
}

/*!
  @verifies PPL-SPEC-001654
*/
template <typename T>
bool finite_extrema_remainders() {
  using F = Checked_Number<T, Remainder_Finite_Policy<T>>;
  using E = Checked_Number<T, Extended_Number_Policy>;
  for (T entry : {std::numeric_limits<T>::min(),
                  std::numeric_limits<T>::max()}) {
    const F x(entry, ROUND_IGNORE);
    for (int sign : {-1, 1}) {
      const E y = sign < 0 ? E(MINUS_INFINITY, ROUND_IGNORE)
                           : E(PLUS_INFINITY, ROUND_IGNORE);
      F out(0, ROUND_IGNORE);
      if (rem_assign_r(out, x, y, ROUND_IGNORE) != V_EQ
          || out.raw_value() != entry) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001654 */
bool finite_native_extrema_with_infinite_divisors() {
  return finite_extrema_remainders<int>()
    && finite_extrema_remainders<long long>();
}

/*!
  @verifies PPL-SPEC-000551
*/
template <typename T>
struct Remainder_Diagnostic_Policy : Recording_Policy<T, true, true> {
  static constexpr bool check_inf_mod = true;
};

/*!
  @verifies PPL-SPEC-000551
*/
template <typename T>
bool remainder_diagnostics_without_dispatch() {
  using Policy = Remainder_Diagnostic_Policy<T>;
  using Number = Checked_Number<T, Policy>;
  const Number finite(T(2), ROUND_IGNORE);
  const Number nan(NOT_A_NUMBER, ROUND_IGNORE);
  for (bool first_nan : {false, true}) {
    Number out;
    Policy::reset();
    const Result result = first_nan
      ? rem_assign_r(out, nan, finite, ROUND_IGNORE)
      : rem_assign_r(out, finite, nan, ROUND_IGNORE);
    if (result != V_NAN || !is_not_a_number(out) || Policy::calls != 0)
      return false;
  }
  for (int sign : {-1, 1}) {
    const Number infinite = sign < 0 ? Number(MINUS_INFINITY, ROUND_IGNORE)
                                     : Number(PLUS_INFINITY, ROUND_IGNORE);
    Number out;
    Policy::reset();
    if (rem_assign_r(out, infinite, finite, ROUND_IGNORE) != V_INF_MOD
        || !is_not_a_number(out) || Policy::calls != 0) return false;
  }
  Number finite_out;
  Policy::reset();
  return rem_assign_r(finite_out, finite, finite, ROUND_IGNORE) == V_EQ
    && finite_out.raw_value() == 0 && Policy::calls == 0;
}

/*! @verifies PPL-SPEC-000551 */
bool remainder_diagnostic_calls_do_not_dispatch_handlers() {
  return remainder_diagnostics_without_dispatch<int>()
    && remainder_diagnostics_without_dispatch<mpz_class>()
    && remainder_diagnostics_without_dispatch<mpq_class>();
}

} // namespace

/*!
  \brief Run the selected checked-scalar contract controls.
  \return Independent sign, classification or size selected by this reference
    model.
  @verifies PPL-SPEC-000848
*/
int
main() {
  const Test tests[] = {{"mixed_policy_infinite_divisor_remainders", mixed_policy_infinite_divisor_remainders},
                        {"finite_native_extrema_with_infinite_divisors", finite_native_extrema_with_infinite_divisors},
                        {"remainder_diagnostic_calls_do_not_dispatch_handlers", remainder_diagnostic_calls_do_not_dispatch_handlers},
                        {"native_wrappers", native_wrappers},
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
