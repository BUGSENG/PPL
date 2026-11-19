/* Numerical policy capability tests.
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
#include "Coefficient_defs.hh"
#include <array>
#include <cfenv>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <type_traits>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
  @verifies PPL-SPEC-000554
*/
template <typename Policy>
constexpr bool
no_defaults() {
  return !requires { Policy::ROUND_DEFAULT_CONSTRUCTOR; } && !requires {
    Policy::ROUND_DEFAULT_OPERATOR;
  } && !requires { Policy::ROUND_DEFAULT_FUNCTION; } && !requires {
    Policy::ROUND_DEFAULT_INPUT;
  } && !requires { Policy::ROUND_DEFAULT_OUTPUT; };
}

/*!
  @verifies PPL-SPEC-000551
*/
template <typename Policy>
constexpr bool
has_output_default() {
  return requires { Policy::ROUND_DEFAULT_OUTPUT; };
}

/*!
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
*/
template <typename Policy>
constexpr bool
native_defaults() {
  return Policy::ROUND_DEFAULT_CONSTRUCTOR == ROUND_NATIVE &&
         Policy::ROUND_DEFAULT_OPERATOR == ROUND_NATIVE &&
         Policy::ROUND_DEFAULT_FUNCTION == ROUND_NATIVE &&
         Policy::ROUND_DEFAULT_INPUT == ROUND_NATIVE &&
         Policy::ROUND_DEFAULT_OUTPUT == ROUND_NATIVE;
}

/*!
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
  @verifies PPL-SPEC-000554
*/
template <typename Policy>
constexpr bool
no_invalid_operation_checks() {
  return !Policy::check_inf_add_inf && !Policy::check_inf_sub_inf &&
         !Policy::check_inf_mul_zero && !Policy::check_div_zero &&
         !Policy::check_inf_div_inf && !Policy::check_inf_mod &&
         !Policy::check_sqrt_neg;
}

/*!
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
  @verifies PPL-SPEC-000554
*/
enum class Exception {
  None,
  Domain,
  Overflow,
  Logic,
  Other
};

/*!
  @verifies PPL-SPEC-000554
*/
struct Outcome {
  Result value;
  bool nan_class;
  bool overflow;
  Exception category;
};

/*!
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
  @verifies PPL-SPEC-000554
*/
const Outcome outcomes[] = {
  {V_EMPTY, false, false, Exception::Domain},
  {V_EQ, false, false, Exception::Logic},
  {V_LT, false, false, Exception::Logic},
  {V_GT, false, false, Exception::Logic},
  {V_LE, false, false, Exception::Logic},
  {V_GE, false, false, Exception::Logic},
  {V_NE, false, false, Exception::Logic},
  {V_LGE, false, false, Exception::Logic},
  {V_EQ_MINUS_INFINITY, false, true, Exception::Overflow},
  {V_EQ_PLUS_INFINITY, false, true, Exception::Overflow},
  {V_GT_MINUS_INFINITY, false, true, Exception::Overflow},
  {V_LT_PLUS_INFINITY, false, true, Exception::Overflow},
  {V_LT_INF, false, true, Exception::Overflow},
  {V_GT_SUP, false, true, Exception::Overflow},
  {V_NAN, true, false, Exception::Domain},
  {V_CVT_STR_UNK, true, false, Exception::Domain},
  {V_DIV_ZERO, true, false, Exception::Domain},
  {V_INF_ADD_INF, true, false, Exception::Domain},
  {V_INF_DIV_INF, true, false, Exception::Domain},
  {V_INF_MOD, true, false, Exception::Domain},
  {V_INF_MUL_ZERO, true, false, Exception::Domain},
  {V_INF_SUB_INF, true, false, Exception::Domain},
  {V_MOD_ZERO, true, false, Exception::Domain},
  {V_SQRT_NEG, true, false, Exception::Domain},
  {V_UNKNOWN_NEG_OVERFLOW, true, false, Exception::Overflow},
  {V_UNKNOWN_POS_OVERFLOW, true, false, Exception::Overflow},
};

/*!
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
  @verifies PPL-SPEC-000554
*/
template <typename Policy>
Exception
handled(Result value) {
  try {
    Policy::handle_result(value);
  } catch (const std::domain_error&) {
    return Exception::Domain;
  } catch (const std::overflow_error&) {
    return Exception::Overflow;
  } catch (const std::logic_error&) {
    return Exception::Logic;
  } catch (...) {
    return Exception::Other;
  }
  return Exception::None;
}

/*!
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
*/
template <typename T>
bool
transparent_type() {
  using Policy = Checked_Number_Transparent_Policy<T>;
  if (Policy::check_overflow || !no_invalid_operation_checks<Policy>() ||
      bool(Policy::has_nan) != std::numeric_limits<T>::has_quiet_NaN ||
      bool(Policy::has_infinity) != std::numeric_limits<T>::has_infinity ||
      !Policy::convertible || Policy::check_fpu_inexact ||
      Policy::check_fpu_nan_result || !native_defaults<Policy>()) {
    return false;
  }
  for (const Outcome& item : outcomes) {
    if (handled<Policy>(item.value) != Exception::None ||
        handled<Policy>(item.value | V_UNREPRESENTABLE) != Exception::None) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
*/
template <typename T>
bool
overflow_traits() {
  using Policy = Check_Overflow_Policy<T>;
  static_assert(no_defaults<Policy>());
  static_assert(!requires { Policy::handle_result(V_EQ); });
  if (!Policy::check_overflow || !no_invalid_operation_checks<Policy>() ||
      bool(Policy::has_nan) != std::numeric_limits<T>::has_quiet_NaN ||
      bool(Policy::has_infinity) != std::numeric_limits<T>::has_infinity ||
      !Policy::convertible || !Policy::check_fpu_inexact ||
      !Policy::check_fpu_nan_result) {
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
*/
template <typename T>
bool
overflow_type() {
  using Policy = Check_Overflow_Policy<T>;
  if (!overflow_traits<T>()) {
    return false;
  }
  Checked_Number<T, Policy> value;
  if (value.raw_value() != T(0) ||
      assign_r(value, static_cast<signed char>(7), ROUND_UP) != V_EQ ||
      value.raw_value() != T(7)) {
    return false;
  }
  const Checked_Number<T, Policy> copy(value);
  return copy.raw_value() == T(7);
}

/*!
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
*/
template <typename Function>
bool
scalar_types(Function function) {
  if (!function.template operator()<char>() ||
      !function.template operator()<signed char>() ||
      !function.template operator()<unsigned char>() ||
      !function.template operator()<short>() ||
      !function.template operator()<unsigned short>() ||
      !function.template operator()<int>() ||
      !function.template operator()<unsigned int>() ||
      !function.template operator()<long>() ||
      !function.template operator()<unsigned long>() ||
      !function.template operator()<long long>() ||
      !function.template operator()<unsigned long long>() ||
      !function.template operator()<mpz_class>() ||
      !function.template operator()<mpq_class>()) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!function.template operator()<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!function.template operator()<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!function.template operator()<long double>()) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000552 Checks the transparent policy's capabilities,
    defaults, no-op handler and valid finite convenience interfaces. */
bool
transparent_policy() {
  if (!scalar_types([]<typename T>() {
        return transparent_type<T>();
      })) {
    return false;
  }
#if defined(__SIZEOF_INT128__)
  if constexpr (std::numeric_limits<__int128_t>::is_specialized &&
                std::numeric_limits<__uint128_t>::is_specialized) {
    if (!transparent_type<__int128_t>() || !transparent_type<__uint128_t>()) {
      return false;
    }
  }
#endif
  using Number = Checked_Number<int, Checked_Number_Transparent_Policy<int>>;
  Number first(7), second(2);
  Number sum(first + second);
  Number product(first * second);
  Number quotient(first / second);
  neg_assign(sum, sum);
  if (int(sum) != -9 || int(product) != 14 || int(quotient) != 3) {
    return false;
  }
  std::istringstream input_stream("11!");
  input_stream >> sum;
  std::ostringstream output_stream;
  output_stream << sum;
  return !input_stream.fail() && int(sum) == 11 &&
         output_stream.str() == "11";
}

/*! @verifies PPL-SPEC-000553 Checks all overflow-policy traits and the
    result-returning interface without defaults or a handler. */
bool
overflow_policy() {
  if (!scalar_types([]<typename T>() {
        return overflow_type<T>();
      })) {
    return false;
  }
#if defined(__SIZEOF_INT128__)
  if constexpr (std::numeric_limits<__int128_t>::is_specialized &&
                std::numeric_limits<__uint128_t>::is_specialized) {
    if (!overflow_traits<__int128_t>() || !overflow_traits<__uint128_t>()) {
      return false;
    }
  }
#endif
  Checked_Number<signed char, Check_Overflow_Policy<signed char>> value;
  const mpz_class above =
    mpz_class(std::numeric_limits<signed char>::max()) + 1;
  const mpz_class below =
    mpz_class(std::numeric_limits<signed char>::min()) - 1;
  return assign_r(value, above, ROUND_UP) ==
           (V_LT_PLUS_INFINITY | V_UNREPRESENTABLE) &&
         assign_r(value, below, ROUND_DOWN) ==
           (V_GT_MINUS_INFINITY | V_UNREPRESENTABLE);
}

/*!
  @verifies PPL-SPEC-000554
*/
template <typename Policy>
constexpr bool
extended_members() {
  return !requires { Policy::convertible; } && no_defaults<Policy>() &&
         Policy::check_overflow && Policy::has_nan && Policy::has_infinity &&
         Policy::check_fpu_inexact && Policy::check_fpu_nan_result &&
         no_invalid_operation_checks<Policy>();
}

/*! @verifies PPL-SPEC-000554 Checks extended-policy capabilities and
    NaN-only handler dispatch for every named outcome and flag variant. */
bool
extended_policy() {
  static_assert(extended_members<Extended_Number_Policy>());
  for (const Outcome& item : outcomes) {
    const Exception expected =
      item.nan_class ? item.category : Exception::None;
    if (handled<Extended_Number_Policy>(item.value) != expected ||
        handled<Extended_Number_Policy>(item.value | V_UNREPRESENTABLE) !=
          expected) {
      return false;
    }
  }
  Checked_Number<int, Extended_Number_Policy> value(7, ROUND_UP);
  return value.raw_value() == 7;
}

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
/*! @verifies PPL-SPEC-000555 Checks bounded-profile traits and defaults,
    and the checked-only handler's overflow-or-NaN decision. */
bool
bounded_coefficient_policy() {
  using Policy = Bounded_Integer_Coefficient_Policy;
  if (!Policy::check_overflow || !Policy::convertible ||
      !Policy::check_fpu_nan_result || Policy::has_nan ||
      Policy::has_infinity || Policy::check_fpu_inexact ||
      !no_invalid_operation_checks<Policy>() || !native_defaults<Policy>()) {
    return false;
  }
#ifdef PPL_CHECKED_INTEGERS
  for (const Outcome& item : outcomes) {
    const Exception expected =
      item.nan_class || item.overflow ? item.category : Exception::None;
    const bool infinity_class =
      item.value == V_EQ_MINUS_INFINITY || item.value == V_EQ_PLUS_INFINITY ||
      item.value == V_GT_MINUS_INFINITY || item.value == V_LT_PLUS_INFINITY;
    const Exception flagged_expected =
      item.nan_class || infinity_class ? item.category : Exception::None;
    if (handled<Policy>(item.value) != expected ||
        handled<Policy>(item.value | V_UNREPRESENTABLE) != flagged_expected) {
      return false;
    }
  }
#endif
  return true;
}
#endif

/*!
  @verifies PPL-SPEC-000551
*/
struct Handler_Only_Policy : Check_Overflow_Policy<int> {
  inline static unsigned calls = 0;
  inline static Result last = V_EMPTY;
  inline static bool reject = false;

  /*!
    @verifies PPL-SPEC-000551
  */
  static void
  handle_result(Result value) {
    ++calls;
    last = value;
    if (reject) {
      throw std::runtime_error("policy result");
    }
  }
};

/*!
  @verifies PPL-SPEC-000551
*/
struct Observed_Policy : Handler_Only_Policy {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR = ROUND_UP;
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_DOWN;
  static constexpr Rounding_Dir ROUND_DEFAULT_FUNCTION = ROUND_UP;
  static constexpr Rounding_Dir ROUND_DEFAULT_INPUT = ROUND_DOWN;
};

/*!
  @verifies PPL-SPEC-000551
*/
struct Rational_Input_Policy {
  static constexpr bool has_nan = false;
  static constexpr bool has_infinity = false;
};

/*! @verifies PPL-SPEC-000551 Checks minimal and handler-only policies,
    operation-specific defaults, handler call counts and thrown results. */
bool
operation_capabilities() {
  static_assert(no_defaults<Handler_Only_Policy>());
  static_assert(!has_output_default<Observed_Policy>());
  using Explicit = Checked_Number<int, Handler_Only_Policy>;
  Handler_Only_Policy::calls = 0;
  Handler_Only_Policy::reject = false;
  const mpq_class fraction(7, 2);
  Explicit explicit_direction(fraction, ROUND_DOWN);
  if (explicit_direction.raw_value() != 3 ||
      Handler_Only_Policy::calls != 1 || Handler_Only_Policy::last != V_GT) {
    return false;
  }
  const Explicit copy(explicit_direction);
  explicit_direction = copy;
  if (assign_r(explicit_direction, 7, ROUND_UP) != V_EQ ||
      explicit_direction.raw_value() != 7 ||
      Handler_Only_Policy::calls != 1) {
    return false;
  }
  using Number = Checked_Number<int, Observed_Policy>;
  Handler_Only_Policy::calls = 0;
  Number constructed(fraction);
  if (constructed.raw_value() != 4 || Handler_Only_Policy::calls != 1 ||
      Handler_Only_Policy::last != V_LT) {
    return false;
  }
  Number seven, two, output;
  seven.raw_value() = 7;
  two.raw_value() = 2;
  output = seven / two;
  if (output.raw_value() != 3 || Handler_Only_Policy::calls != 2 ||
      Handler_Only_Policy::last != V_GT) {
    return false;
  }
  div_2exp_assign(output, seven, 1);
  if (output.raw_value() != 4 || Handler_Only_Policy::calls != 3 ||
      Handler_Only_Policy::last != V_LT) {
    return false;
  }
  std::istringstream input_stream("7/2!");
  input_stream >> output;
  if (output.raw_value() != 3 || Handler_Only_Policy::calls != 4 ||
      Handler_Only_Policy::last != V_GT) {
    return false;
  }
  std::ostringstream output_stream;
  output_stream << output;
  if (output_stream.str() != "3" || Handler_Only_Policy::calls != 5 ||
      Handler_Only_Policy::last != V_EQ) {
    return false;
  }
  Handler_Only_Policy::reject = true;
  bool caught = false;
  try {
    Explicit rejected(7, ROUND_UP);
  } catch (const std::runtime_error&) {
    caught = true;
  }
  Handler_Only_Policy::reject = false;
  if (!caught || Handler_Only_Policy::calls != 6) {
    return false;
  }
  Checked_Number<mpq_class, Rational_Input_Policy> rational;
  std::istringstream rational_stream("7/2!");
  return input(rational, rational_stream, ROUND_UP) == V_EQ &&
         rational.raw_value() == fraction;
}

/*!
  \brief Policy flag-shape control for checked scalar conversion admission.
  @verifies PPL-SPEC-000558
*/
struct Conversion_Forbidden {
  static constexpr bool convertible = false;
};

/*!
  \brief Policy flag-shape control for checked scalar conversion admission.
  @verifies PPL-SPEC-000558
*/
struct Conversion_Unspecified {};

/*!
  \brief Policy flag-shape control for checked scalar conversion admission.
  @verifies PPL-SPEC-000558
*/
struct Conversion_Integral_Flag {
  static constexpr int convertible = 2;
};

/*!
  \brief Policy flag-shape control for checked scalar conversion admission.
  @verifies PPL-SPEC-000558
*/
struct Conversion_Runtime_Flag {
  static inline bool convertible = true;
};

/*!
  \brief Policy flag-shape control for checked scalar conversion admission.
  @verifies PPL-SPEC-000558
*/
class Conversion_Private_Flag {
  template <typename, typename> friend class
    Parma_Polyhedra_Library::Checked_Number;
  static constexpr bool convertible = true;
};

/*! @verifies PPL-SPEC-000551 Checks operation-specific policy admission.
    @verifies PPL-SPEC-000558 Checks conversion availability independently
    of construction and raw access, including a befriended policy. */
bool
implicit_conversion_admission() {
  using Forbidden = Checked_Number<int, Conversion_Forbidden>;
  using Unspecified = Checked_Number<int, Conversion_Unspecified>;
  using Runtime = Checked_Number<int, Conversion_Runtime_Flag>;
  using Allowed = Checked_Number<int, Conversion_Integral_Flag>;
  using Befriended = Checked_Number<int, Conversion_Private_Flag>;
  static_assert(!std::is_convertible_v<const Forbidden&, int>);
  static_assert(!std::is_convertible_v<const Unspecified&, int>);
  static_assert(!std::is_convertible_v<const Runtime&, int>);
  static_assert(std::is_default_constructible_v<Forbidden> &&
                std::is_default_constructible_v<Unspecified> &&
                std::is_default_constructible_v<Runtime>);
  static_assert(std::is_convertible_v<const Allowed&, int> &&
                std::is_convertible_v<const Befriended&, int>);
  Forbidden forbidden;
  Unspecified unspecified;
  Runtime runtime;
  runtime.raw_value() = 5;
  forbidden.raw_value() = 17;
  unspecified.raw_value() = -9;
  Allowed allowed;
  allowed.raw_value() = 23;
  int copy = allowed;
  copy += 1;
  Befriended private_flag;
  private_flag.raw_value() = -7;
  const int private_copy = private_flag;
  using Big = Checked_Number<mpz_class, Conversion_Integral_Flag>;
  Big big;
  big.raw_value() = mpz_class(1) << 80;
  mpz_class big_copy = big;
  ++big_copy;
  return forbidden.raw_value() == 17 && unspecified.raw_value() == -9 &&
         runtime.raw_value() == 5 &&
         copy == 24 && allowed.raw_value() == 23 && private_copy == -7 &&
         big.raw_value() == (mpz_class(1) << 80);
}

/*!
  \brief Run the numericpoliciesspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
  @verifies PPL-SPEC-000554
  @verifies PPL-SPEC-000558
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the numericpoliciesspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000551
  @verifies PPL-SPEC-000552
  @verifies PPL-SPEC-000553
  @verifies PPL-SPEC-000554
  @verifies PPL-SPEC-000558
*/
int
main() {
  const Test tests[] = {
    {"transparent_policy", transparent_policy},
    {"overflow_policy", overflow_policy},
    {"extended_policy", extended_policy},
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
    {"bounded_coefficient_policy", bounded_coefficient_policy},
#endif
    {"operation_capabilities", operation_capabilities},
    {"implicit_conversion_admission", implicit_conversion_admission},
  };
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
