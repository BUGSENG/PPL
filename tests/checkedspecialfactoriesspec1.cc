/* Checked typed special-value factory tests.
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
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000916
*/
struct Factory_Error : std::runtime_error {
  /*!
    @verifies PPL-SPEC-000916
  */
  Factory_Error() : std::runtime_error("factory result rejected") {
  }
};

/*!
  @verifies PPL-SPEC-000916
*/
template <typename T, bool Infinity, bool Nan, Rounding_Dir Direction>
struct Factory_Policy : Check_Overflow_Policy<T> {
  static constexpr bool has_infinity = Infinity, has_nan = Nan,
                        convertible = false;
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = Direction;
  static inline unsigned calls = 0;
  static inline Result last = V_EMPTY;
  static inline bool throwing = false;

  /*!
    @verifies PPL-SPEC-000916
  */
  static void
  reset(bool fail = false) {
    calls = 0;
    last = V_EMPTY;
    throwing = fail;
  }

  /*!
    @verifies PPL-SPEC-000916
  */
  static void
  handle_result(Result result) {
    ++calls;
    last = result;
    if (throwing) {
      throw Factory_Error();
    }
  }
};

/*!
  @verifies PPL-SPEC-000916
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
  @verifies PPL-SPEC-000916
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
  @verifies PPL-SPEC-000916
*/
template <typename N, typename Special>
N
factory() {
  if constexpr (std::is_same_v<Special, Plus_Infinity>) {
    static_assert(std::is_same_v<decltype(plus_infinity<N>()), N>);
    return plus_infinity<N>();
  } else if constexpr (std::is_same_v<Special, Minus_Infinity>) {
    static_assert(std::is_same_v<decltype(minus_infinity<N>()), N>);
    return minus_infinity<N>();
  } else {
    static_assert(std::is_same_v<decltype(not_a_number<N>()), N>);
    return not_a_number<N>();
  }
}

/*!
  @verifies PPL-SPEC-000916
*/
template <typename T, bool Infinity, bool Nan, Rounding_Dir Direction,
          typename Special>
bool
factory_case() {
  using P = Factory_Policy<T, Infinity, Nan, Direction>;
  using N = Checked_Number<T, P>;
  P::reset();
  N result = factory<N, Special>();
  if (P::calls != 1 ||
      !result_matches<T, Infinity, Nan, Special>(P::last, Direction)) {
    return false;
  }
  if constexpr (Special::vclass == VC_NAN ? Nan : Infinity) {
    N duplicate(result);
    if (!payload_matches<T, Infinity, Nan, P, Special>(result, Direction) ||
        !payload_matches<T, Infinity, Nan, P, Special>(duplicate,
                                                       Direction) ||
        P::calls != 1) {
      return false;
    }
  } else if (!payload_matches<T, Infinity, Nan, P, Special>(result,
                                                            Direction)) {
    return false;
  }
  result.raw_value() = T(19);
  if (result.raw_value() != T(19) || P::calls != 1) {
    return false;
  }
  P::reset(true);
  bool caught = false;
  try {
    [[maybe_unused]] const N failed = factory<N, Special>();
  } catch (const Factory_Error&) {
    caught = true;
  }
  if (!caught || P::calls != 1 ||
      !result_matches<T, Infinity, Nan, Special>(P::last, Direction)) {
    return false;
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000916
*/
template <typename T, bool Infinity, bool Nan>
bool
infinity_configuration() {
  return factory_case<T, Infinity, Nan, ROUND_UP, Plus_Infinity>() &&
         factory_case<T, Infinity, Nan, ROUND_DOWN, Plus_Infinity>() &&
         factory_case<T, Infinity, Nan, ROUND_UP, Minus_Infinity>() &&
         factory_case<T, Infinity, Nan, ROUND_DOWN, Minus_Infinity>();
}

/*!
  @verifies PPL-SPEC-000916
*/
template <typename T, bool Infinity, bool Nan>
bool
nan_configuration() {
  return factory_case<T, Infinity, Nan, ROUND_UP, Not_A_Number>() &&
         factory_case<T, Infinity, Nan, ROUND_DOWN, Not_A_Number>();
}

/*!
  @verifies PPL-SPEC-000916
*/
template <typename T>
bool
scalar_type() {
  return infinity_configuration<T, false, false>() &&
         infinity_configuration<T, true, false>() &&
         infinity_configuration<T, false, true>() &&
         infinity_configuration<T, true, true>() &&
         nan_configuration<T, false, false>() &&
         nan_configuration<T, true, false>() &&
         nan_configuration<T, false, true>() &&
         nan_configuration<T, true, true>();
}

/*! @verifies PPL-SPEC-000916 Checks all standard native integer factory
    types, constructor directions, support choices, one callback and
    exceptions without operator/function defaults or implicit conversion. */
bool
native_factories() {
  return scalar_type<char>() && scalar_type<signed char>() &&
         scalar_type<unsigned char>() && scalar_type<short>() &&
         scalar_type<unsigned short>() && scalar_type<int>() &&
         scalar_type<unsigned int>() && scalar_type<long>() &&
         scalar_type<unsigned long>() && scalar_type<long long>() &&
         scalar_type<unsigned long long>();
}

/*! @verifies PPL-SPEC-000916 Checks GMP special factory ownership,
    infinity/unsupported results and handler rejection. */
bool
gmp_factories() {
  return scalar_type<mpz_class>() &&
         infinity_configuration<mpq_class, false, false>() &&
         infinity_configuration<mpq_class, true, false>() &&
         infinity_configuration<mpq_class, false, true>() &&
         infinity_configuration<mpq_class, true, true>() &&
         nan_configuration<mpq_class, false, false>() &&
         nan_configuration<mpq_class, true, false>();
}

/*! @verifies PPL-SPEC-000916 Checks configured floating special factories,
    supported payloads, owned returned copies and exact handler count. */
bool
floating_factories() {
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
  @verifies PPL-SPEC-000916
*/
struct Reject_Nan_Policy : Extended_Number_Policy {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_IGNORE;
};

/*! @verifies PPL-SPEC-000916 Checks the standard NaN rejection handler
    after supplying its required constructor default. */
bool
standard_handler() {
  using N = Checked_Number<mpz_class, Reject_Nan_Policy>;
  bool caught = false;
  try {
    [[maybe_unused]] const N failed = not_a_number<N>();
  } catch (const std::domain_error&) {
    caught = true;
  }
  const N positive = plus_infinity<N>();
  const N negative = minus_infinity<N>();
  return caught && is_plus_infinity(positive) && is_minus_infinity(negative);
}

} // namespace

/*!
  \brief Run the selected checked-scalar contract controls.
  \return Independent sign, classification or size selected by this reference
    model.
  @verifies PPL-SPEC-000916
*/
int
main() {
  const int original = std::fegetround();
  bool passed = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    if (!native_factories() || !gmp_factories() || !floating_factories() ||
        !standard_handler() || std::fegetround() != mode) {
      std::cerr << "special factories failed in hardware mode " << mode
                << '\n';
      passed = false;
    }
  }
  if (std::fesetround(original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
