/* Checked scalar numerical-limit tests.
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
#include "checked_numeric_limits.hh"
#include <cfenv>
#include <climits>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000578
  @verifies PPL-SPEC-000579
*/
template <typename T, bool Infinity, bool Nan>
struct Limit_Policy : Check_Overflow_Policy<T> {
  static constexpr bool has_infinity = Infinity;
  static constexpr bool has_nan = Nan;

  /*! \brief
    Reject an unexpected arithmetic-handler invocation.

    The status argument is deliberately ignored: reaching this callback is
    itself the test failure.

    \exception std::runtime_error
    This handler is called.

    @verifies PPL-SPEC-000577
    @verifies PPL-SPEC-000578
    @verifies PPL-SPEC-000579
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected limits handler");
  }
};

/* @verifies PPL-SPEC-000577
   @verifies PPL-SPEC-000578
   @verifies PPL-SPEC-000579 */
template <typename T>
const T&
stored(const T& source) {
  return source;
}

/*!
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000578
  @verifies PPL-SPEC-000579
*/
template <typename T, typename Policy>
const T&
stored(const Checked_Number<T, Policy>& source) {
  return source.raw_value();
}

/*!
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-001709
*/
template <typename I>
mpz_class
integer_value(I source) {
  using U = std::make_unsigned_t<I>;
  const bool negative = std::numeric_limits<I>::is_signed && source < I(0);
  const U bits = static_cast<U>(source);
  U magnitude = negative ? static_cast<U>(U(0) - bits) : bits;
  mpz_class value(0);
  for (int bit = 0; bit != std::numeric_limits<U>::digits; ++bit) {
    if ((magnitude & U(1)) != 0) {
      mpz_setbit(value.get_mpz_t(), bit);
    }
    magnitude = static_cast<U>(magnitude >> 1);
  }
  return negative ? mpz_class(-value) : value;
}

/*! @verifies PPL-SPEC-001709 Checks native range boundaries against exact integer bounds. */
template <typename T, long long Value>
bool
integer_fit_case() {
  const mpz_class input = integer_value(Value);
  const mpz_class lower = integer_value(std::numeric_limits<T>::min());
  const mpz_class upper = integer_value(std::numeric_limits<T>::max());
  const bool expected = (input >= lower) && (input <= upper);
  return Fit<T, Value>::value == expected;
}

/*! @verifies PPL-SPEC-001709 Checks native range boundaries against exact integer bounds. */
template <typename T>
bool
integer_fit_type() {
  return integer_fit_case<T, LLONG_MIN>()
    && integer_fit_case<T, -65537>()
    && integer_fit_case<T, -32769>()
    && integer_fit_case<T, -129>()
    && integer_fit_case<T, -128>()
    && integer_fit_case<T, -1>()
    && integer_fit_case<T, 0>()
    && integer_fit_case<T, 1>()
    && integer_fit_case<T, 127>()
    && integer_fit_case<T, 128>()
    && integer_fit_case<T, 255>()
    && integer_fit_case<T, 256>()
    && integer_fit_case<T, 32767>()
    && integer_fit_case<T, 32768>()
    && integer_fit_case<T, 65535>()
    && integer_fit_case<T, 65536>()
    && integer_fit_case<T, 2147483647>()
    && integer_fit_case<T, 2147483648LL>()
    && integer_fit_case<T, 4294967295LL>()
    && integer_fit_case<T, 4294967296LL>()
    && integer_fit_case<T, LLONG_MAX>();
}

// GMP bounds provide an oracle independent of the native range predicate.
/*! @verifies PPL-SPEC-001709 Checks native range boundaries against exact integer bounds. */
bool
integer_fit_boundaries() {
  return integer_fit_type<char>()
    && integer_fit_type<signed char>()
    && integer_fit_type<unsigned char>()
    && integer_fit_type<short>()
    && integer_fit_type<unsigned short>()
    && integer_fit_type<int>()
    && integer_fit_type<unsigned int>()
    && integer_fit_type<long>()
    && integer_fit_type<unsigned long>()
    && integer_fit_type<long long>()
    && integer_fit_type<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000578
*/
template <typename Limits, typename Native>
bool
format_fields() {
  return Limits::is_specialized == Native::is_specialized &&
         Limits::is_signed == Native::is_signed &&
         Limits::is_integer == Native::is_integer &&
         Limits::is_exact == Native::is_exact &&
         Limits::is_bounded == Native::is_bounded &&
         Limits::radix == Native::radix && Limits::digits == Native::digits &&
         Limits::digits10 == Native::digits10 &&
         Limits::max_digits10 == Native::max_digits10 &&
         Limits::min_exponent == Native::min_exponent &&
         Limits::min_exponent10 == Native::min_exponent10 &&
         Limits::max_exponent == Native::max_exponent &&
         Limits::max_exponent10 == Native::max_exponent10;
}

/*!
  @verifies PPL-SPEC-000577
*/
template <typename I, bool Infinity, bool Nan>
bool
integer_configuration() {
  using Policy = Limit_Policy<I, Infinity, Nan>;
  using Number = Checked_Number<I, Policy>;
  using Limits = std::numeric_limits<Number>;
  using Native = std::numeric_limits<I>;
  static_assert(std::is_same_v<decltype(Limits::min()), Number>);
  static_assert(std::is_same_v<decltype(Limits::max()), Number>);
  static_assert(std::is_same_v<decltype(Limits::infinity()), Number>);
  static_assert(std::is_same_v<decltype(Limits::quiet_NaN()), Number>);
  if (!format_fields<Limits, Native>() || Limits::has_infinity != Infinity ||
      Limits::has_quiet_NaN != Nan || Limits::has_signaling_NaN) {
    return false;
  }
  mpz_class lower = integer_value(Native::min());
  mpz_class upper = integer_value(Native::max());
  if constexpr (Native::is_signed) {
    lower += unsigned(Infinity) + unsigned(Nan);
    upper -= unsigned(Infinity);
  } else {
    upper -= 2 * unsigned(Infinity) + unsigned(Nan);
  }
  const Number minimum = Limits::min(), maximum = Limits::max();
  if (integer_value(minimum.raw_value()) != lower ||
      integer_value(maximum.raw_value()) != upper ||
      is_not_a_number(minimum) || is_not_a_number(maximum) ||
      infinity_sign(minimum) != 0 || infinity_sign(maximum) != 0) {
    return false;
  }
  const auto epsilon = Limits::epsilon();
  const auto error = Limits::round_error();
  const auto denorm = Limits::denorm_min();
  if (stored(epsilon) != 0 || stored(error) != 0 || stored(denorm) != 0) {
    return false;
  }
  Number independent(minimum);
  independent.raw_value() = I(7);
  if (integer_value(minimum.raw_value()) != lower) {
    return false;
  }
  independent = maximum;
  independent.raw_value() = I(11);
  if (integer_value(maximum.raw_value()) != upper) {
    return false;
  }
  if constexpr (Infinity) {
    const Number infinity = Limits::infinity();
    if (!is_plus_infinity(infinity) || is_minus_infinity(infinity) ||
        is_not_a_number(infinity) || infinity_sign(infinity) != 1) {
      return false;
    }
    if (integer_value(infinity.raw_value()) != integer_value(Native::max())) {
      return false;
    }
  }
  if constexpr (Nan) {
    const Number nan = Limits::quiet_NaN();
    if (!is_not_a_number(nan) || is_plus_infinity(nan) ||
        is_minus_infinity(nan) || infinity_sign(nan) != 0) {
      return false;
    }
    const mpz_class expected =
      Native::is_signed
        ? mpz_class(integer_value(Native::min()) + unsigned(Infinity))
        : mpz_class(integer_value(Native::max()) - 2 * unsigned(Infinity));
    if (integer_value(nan.raw_value()) != expected) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000577
*/
template <typename I>
bool
integer_type() {
  return integer_configuration<I, false, false>() &&
         integer_configuration<I, true, false>() &&
         integer_configuration<I, false, true>() &&
         integer_configuration<I, true, true>();
}

/*! @verifies PPL-SPEC-000577 Checks native integer format metadata,
    every policy reservation combination, finite min/max and special
   factories. */
bool
integer_limits() {
  return integer_type<char>() && integer_type<signed char>() &&
         integer_type<unsigned char>() && integer_type<short>() &&
         integer_type<unsigned short>() && integer_type<int>() &&
         integer_type<unsigned int>() && integer_type<long>() &&
         integer_type<unsigned long>() && integer_type<long long>() &&
         integer_type<unsigned long long>();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-000578
*/
template <typename F>
bool
same_finite(F actual, F expected) {
  return actual == expected && std::signbit(actual) == std::signbit(expected);
}

/*!
  @verifies PPL-SPEC-000578
*/
template <typename F>
bool
signaling_kind(const volatile F& value, bool expected) {
  std::fenv_t environment;
  if (std::feholdexcept(&environment) != 0) {
    return false;
  }
  volatile F source = value;
  volatile F result = source + F(1);
  (void)result;
  const bool actual = (std::fetestexcept(FE_INVALID) != 0);
  return std::fesetenv(&environment) == 0 && actual == expected;
}

/*!
  @verifies PPL-SPEC-000578
*/
template <typename F, typename Policy>
bool
floating_configuration() {
  using Number = Checked_Number<F, Policy>;
  using Limits = std::numeric_limits<Number>;
  using Native = std::numeric_limits<F>;
  if (!format_fields<Limits, Native>() ||
      Limits::has_infinity != Native::has_infinity ||
      Limits::has_quiet_NaN != Native::has_quiet_NaN ||
      Limits::has_signaling_NaN != Native::has_signaling_NaN ||
      Limits::has_denorm != Native::has_denorm ||
      Limits::has_denorm_loss != Native::has_denorm_loss) {
    return false;
  }
  const auto minimum = Limits::min();
  const auto maximum = Limits::max();
  const auto lowest = Limits::lowest();
  const auto epsilon = Limits::epsilon();
  const auto error = Limits::round_error();
  const auto denorm = Limits::denorm_min();
  if (!same_finite(stored(minimum), Native::min()) ||
      !same_finite(stored(maximum), Native::max()) ||
      !same_finite(stored(lowest), Native::lowest()) ||
      !same_finite(stored(epsilon), Native::epsilon()) ||
      !same_finite(stored(error), Native::round_error()) ||
      !same_finite(stored(denorm), Native::denorm_min())) {
    return false;
  }
  Number owned;
  owned.raw_value() = stored(minimum);
  const Number independent(owned);
  owned.raw_value() = F(7);
  if (!same_finite(independent.raw_value(), Native::min())) {
    return false;
  }
  if constexpr (Native::has_infinity) {
    const auto infinity = Limits::infinity();
    if (!std::isinf(stored(infinity)) || std::signbit(stored(infinity))) {
      return false;
    }
  }
  if constexpr (Native::has_quiet_NaN) {
    const auto nan = Limits::quiet_NaN();
    if (!std::isnan(stored(nan)) || !signaling_kind(stored(nan), false)) {
      return false;
    }
  }
  if constexpr (Native::has_signaling_NaN) {
    const auto nan = Limits::signaling_NaN();
    if (!signaling_kind(stored(nan), true)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000578
*/
template <typename F>
bool
floating_type() {
  return floating_configuration<F, Checked_Number_Transparent_Policy<F>>() &&
         floating_configuration<F, Check_Overflow_Policy<F>>() &&
         floating_configuration<F, Extended_Number_Policy>() &&
         floating_configuration<F, Limit_Policy<F, true, true>>();
}

/*! @verifies PPL-SPEC-000578 Checks enabled floating format traits and
    finite/special factory payloads independently of policy defaults/handlers.
 */
bool
floating_limits() {
  bool passed = true;
#if PPL_SUPPORTED_FLOAT
  passed = floating_type<float>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed = floating_type<double>() && passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = floating_type<long double>() && passed;
#endif
  return passed;
}
#endif

/*!
  @verifies PPL-SPEC-000579
*/
template <typename T, bool Infinity, bool Nan>
bool
unbounded_configuration() {
  using Policy = Limit_Policy<T, Infinity, Nan>;
  using Number = Checked_Number<T, Policy>;
  using Limits = std::numeric_limits<Number>;
  static_assert(std::is_same_v<decltype(Limits::infinity()), Number>);
  static_assert(std::is_same_v<decltype(Limits::quiet_NaN()), Number>);
  if (!Limits::is_specialized || !Limits::is_signed || !Limits::is_exact ||
      Limits::is_integer != std::is_same_v<T, mpz_class> ||
      Limits::is_bounded || Limits::radix != 2 || Limits::digits != 0 ||
      Limits::digits10 != 0 || Limits::max_digits10 != 0 ||
      Limits::min_exponent != 0 || Limits::min_exponent10 != 0 ||
      Limits::max_exponent != 0 || Limits::max_exponent10 != 0 ||
      Limits::has_infinity != Infinity || Limits::has_quiet_NaN != Nan ||
      Limits::has_signaling_NaN) {
    return false;
  }
  const auto minimum = Limits::min();
  const auto maximum = Limits::max();
  const auto lowest = Limits::lowest();
  const auto epsilon = Limits::epsilon();
  const auto error = Limits::round_error();
  const auto denorm = Limits::denorm_min();
  if (stored(minimum) != 0 || stored(maximum) != 0 || stored(lowest) != 0 ||
      stored(epsilon) != 0 || stored(error) != 0 || stored(denorm) != 0) {
    return false;
  }
  Number owned;
  owned.raw_value() = stored(minimum);
  const Number independent(owned);
  owned.raw_value() = T(7);
  if (independent.raw_value() != 0) {
    return false;
  }
  if constexpr (Infinity) {
    const Number infinity = Limits::infinity();
    if (!is_plus_infinity(infinity) || is_minus_infinity(infinity) ||
        is_not_a_number(infinity) || infinity_sign(infinity) != 1) {
      return false;
    }
  }
  if constexpr (Nan) {
    const Number nan = Limits::quiet_NaN();
    if (!is_not_a_number(nan) || is_plus_infinity(nan) ||
        is_minus_infinity(nan) || infinity_sign(nan) != 0) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000579
*/
template <typename T>
bool
unbounded_type() {
  return unbounded_configuration<T, false, false>() &&
         unbounded_configuration<T, true, false>() &&
         unbounded_configuration<T, false, true>() &&
         unbounded_configuration<T, true, true>();
}

/*! @verifies PPL-SPEC-000579 Checks exact unbounded metadata, finite
    placeholder payloads, ownership and enabled GMP extended factories. */
bool
unbounded_limits() {
  return unbounded_type<mpz_class>() && unbounded_type<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000578
  @verifies PPL-SPEC-000579
*/
template <typename Number>
constexpr bool
six_checked_factory_types() {
  using L = std::numeric_limits<Number>;
  return std::is_same_v<decltype(L::min()), Number> &&
         std::is_same_v<decltype(L::max()), Number> &&
         std::is_same_v<decltype(L::lowest()), Number> &&
         std::is_same_v<decltype(L::epsilon()), Number> &&
         std::is_same_v<decltype(L::round_error()), Number> &&
         std::is_same_v<decltype(L::denorm_min()), Number>;
}

/*!
  @verifies PPL-SPEC-000577
*/
template <typename I, bool Infinity, bool Nan>
bool
typed_integer_factory_configuration() {
  using N = Checked_Number<I, Limit_Policy<I, Infinity, Nan>>;
  using L = std::numeric_limits<N>;
  static_assert(six_checked_factory_types<N>());
  mpz_class lower = integer_value(std::numeric_limits<I>::min());
  if constexpr (std::numeric_limits<I>::is_signed) {
    lower += unsigned(Infinity) + unsigned(Nan);
  }
  const N lowest = L::lowest();
  if (integer_value(lowest.raw_value()) != lower ||
      lowest.raw_value() != L::min().raw_value()) {
    return false;
  }
  N epsilon = L::epsilon(), error = L::round_error(),
    denorm = L::denorm_min();
  if (epsilon.raw_value() != I(0) || error.raw_value() != I(0) ||
      denorm.raw_value() != I(0)) {
    return false;
  }
  N independent = epsilon;
  independent.raw_value() = I(7);
  return epsilon.raw_value() == I(0) && independent.raw_value() == I(7);
}

/*!
  @verifies PPL-SPEC-000577
*/
template <typename I>
bool
typed_integer_factory_type() {
  return typed_integer_factory_configuration<I, false, false>() &&
         typed_integer_factory_configuration<I, true, false>() &&
         typed_integer_factory_configuration<I, false, true>() &&
         typed_integer_factory_configuration<I, true, true>();
}

/*! @verifies PPL-SPEC-000577 Checks all six finite factory result types,
    reserved finite lowest values and typed independent zero placeholders. */
bool
typed_integer_factories() {
  return typed_integer_factory_type<char>() &&
         typed_integer_factory_type<signed char>() &&
         typed_integer_factory_type<unsigned char>() &&
         typed_integer_factory_type<short>() &&
         typed_integer_factory_type<unsigned short>() &&
         typed_integer_factory_type<int>() &&
         typed_integer_factory_type<unsigned int>() &&
         typed_integer_factory_type<long>() &&
         typed_integer_factory_type<unsigned long>() &&
         typed_integer_factory_type<long long>() &&
         typed_integer_factory_type<unsigned long long>();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-000578
*/
template <typename F, typename Policy>
constexpr bool
nine_checked_factory_types() {
  using N = Checked_Number<F, Policy>;
  using L = std::numeric_limits<N>;
  return six_checked_factory_types<N>() &&
         std::is_same_v<decltype(L::infinity()), N> &&
         std::is_same_v<decltype(L::quiet_NaN()), N> &&
         std::is_same_v<decltype(L::signaling_NaN()), N>;
}

/*!
  @verifies PPL-SPEC-000578
*/
template <typename F>
bool
typed_floating_factory_type() {
  static_assert(
    nine_checked_factory_types<F, Checked_Number_Transparent_Policy<F>>());
  static_assert(nine_checked_factory_types<F, Check_Overflow_Policy<F>>());
  static_assert(nine_checked_factory_types<F, Extended_Number_Policy>());
  using Policy = Limit_Policy<F, true, true>;
  static_assert(nine_checked_factory_types<F, Policy>());
  using N = Checked_Number<F, Policy>;
  using L = std::numeric_limits<N>;
  using Native = std::numeric_limits<F>;
  const N values[] = {L::min(),     L::max(),         L::lowest(),
                      L::epsilon(), L::round_error(), L::denorm_min()};
  const F expected[] = {Native::min(),         Native::max(),
                        Native::lowest(),      Native::epsilon(),
                        Native::round_error(), Native::denorm_min()};
  for (unsigned i = 0; i != 6; ++i) {
    if (!same_finite(values[i].raw_value(), expected[i])) {
      return false;
    }
  }
  N changed = values[0];
  changed.raw_value() = F(-0.0);
  if (!same_finite(values[0].raw_value(), Native::min()) ||
      !std::signbit(changed.raw_value())) {
    return false;
  }
  if constexpr (Native::has_infinity) {
    if (!is_plus_infinity(L::infinity())) {
      return false;
    }
  }
  if constexpr (Native::has_quiet_NaN) {
    if (!is_not_a_number(L::quiet_NaN())) {
      return false;
    }
  }
  if constexpr (Native::has_signaling_NaN) {
    if (!signaling_kind(L::signaling_NaN().raw_value(), true)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000578 Checks nine checked return types with policies
    lacking conversion defaults, native payloads and signaling behavior. */
bool
typed_floating_factories() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = typed_floating_factory_type<float>() && good;
#endif
#if PPL_SUPPORTED_DOUBLE
  good = typed_floating_factory_type<double>() && good;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  good = typed_floating_factory_type<long double>() && good;
#endif
  return good;
}
#endif

/*!
  @verifies PPL-SPEC-000579
*/
template <typename T, bool Infinity, bool Nan>
bool
typed_unbounded_factory_configuration() {
  using N = Checked_Number<T, Limit_Policy<T, Infinity, Nan>>;
  using L = std::numeric_limits<N>;
  static_assert(six_checked_factory_types<N>());
  const N values[] = {L::min(),     L::max(),         L::lowest(),
                      L::epsilon(), L::round_error(), L::denorm_min()};
  for (const N& value : values) {
    if (value.raw_value() != 0) {
      return false;
    }
  }
  mpz_class large(1);
  large <<= 257;
  large += 3;
  N copy = values[0];
  if constexpr (std::is_same_v<T, mpz_class>) {
    copy.raw_value() = large;
  } else {
    copy.raw_value() = mpq_class(large, 17);
  }
  return values[0].raw_value() == 0 && copy.raw_value() != 0;
}

/*!
  @verifies PPL-SPEC-000579
*/
template <typename T>
bool
typed_unbounded_factory_type() {
  return typed_unbounded_factory_configuration<T, false, false>() &&
         typed_unbounded_factory_configuration<T, true, false>() &&
         typed_unbounded_factory_configuration<T, false, true>() &&
         typed_unbounded_factory_configuration<T, true, true>();
}

/*! @verifies PPL-SPEC-000579 Checks six checked zero factories, no conversion
    policy requirements and independently owned GMP placeholder storage. */
bool
typed_unbounded_factories() {
  return typed_unbounded_factory_type<mpz_class>() &&
         typed_unbounded_factory_type<mpq_class>();
}

/*!
  \brief Run the numericlimitsspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000578
  @verifies PPL-SPEC-000579
  @verifies PPL-SPEC-001709
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the numericlimitsspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000577
  @verifies PPL-SPEC-000578
  @verifies PPL-SPEC-000579
  @verifies PPL-SPEC-001709
*/
int
main() {
  const Test tests[] = {
    {"integer_fit_boundaries", integer_fit_boundaries},
    {"integer_limits", integer_limits},
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    {"floating_limits", floating_limits},
#endif
    {"unbounded_limits", unbounded_limits},
    {"typed_integer_factories", typed_integer_factories},
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    {"typed_floating_factories", typed_floating_factories},
#endif
    {"typed_unbounded_factories", typed_unbounded_factories},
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
