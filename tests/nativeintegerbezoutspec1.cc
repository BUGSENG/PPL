/* Same-storage native integer Bezout tests.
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
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000843
*/
template <typename I, bool Infinity, bool Nan>
struct Arithmetic_Policy : Check_Overflow_Policy<I> {
  static constexpr bool has_infinity = Infinity;
  static constexpr bool has_nan = Nan;

  /*! \brief
    Reject an unexpected arithmetic-handler invocation.

    The status argument is deliberately ignored: reaching this callback is
    itself the test failure.

    \exception std::runtime_error
    This handler is called.

    @verifies PPL-SPEC-000843
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected arithmetic handler");
  }
};

/*!
  @verifies PPL-SPEC-000843
*/
template <typename I>
struct Number_Info {
  using Type = I;
  static constexpr bool overflow = true, infinity = false, nan = false;

  /*!
    @verifies PPL-SPEC-000843
  */
  static I&
  value(I& number) {
    return number;
  }

  /*!
    @verifies PPL-SPEC-000843
  */
  static const I&
  value(const I& number) {
    return number;
  }
};

/*!
  @verifies PPL-SPEC-000843
*/
template <typename I, typename Policy>
struct Number_Info<Checked_Number<I, Policy>> {
  using Type = I;
  static constexpr bool overflow = Policy::check_overflow;
  static constexpr bool infinity = Policy::has_infinity,
                        nan = Policy::has_nan;

  /*!
    @verifies PPL-SPEC-000843
  */
  static I&
  value(Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }

  /*!
    @verifies PPL-SPEC-000843
  */
  static const I&
  value(const Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }
};

/*!
  @verifies PPL-SPEC-000843
*/
template <typename I>
mpz_class
integer(I source) {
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

/*!
  @verifies PPL-SPEC-000843
*/
template <typename Number>
const std::pair<mpz_class, mpz_class>&
bounds() {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  static const std::pair<mpz_class, mpz_class> endpoints = [] {
    mpz_class lower(integer(std::numeric_limits<I>::min()));
    mpz_class upper(integer(std::numeric_limits<I>::max()));
    if constexpr (std::numeric_limits<I>::is_signed) {
      lower += unsigned(Info::infinity) + unsigned(Info::nan);
      upper -= unsigned(Info::infinity);
    } else {
      upper -= 2 * unsigned(Info::infinity) + unsigned(Info::nan);
    }
    return std::pair<mpz_class, mpz_class>{lower, upper};
  }();
  return endpoints;
}

/* @verifies PPL-SPEC-000843 */
template <typename I>
bool
equals_integer(I actual, const mpz_class& expected) {
  if constexpr (std::numeric_limits<I>::is_signed &&
                sizeof(I) <= sizeof(long)) {
    return mpz_cmp_si(expected.get_mpz_t(), static_cast<long>(actual)) == 0;
  } else if constexpr (!std::numeric_limits<I>::is_signed &&
                       sizeof(I) <= sizeof(unsigned long)) {
    return mpz_cmp_ui(expected.get_mpz_t(),
                      static_cast<unsigned long>(actual)) == 0;
  } else {
    return integer(actual) == expected;
  }
}

/*!
  @verifies PPL-SPEC-000843
*/
template <typename Number>
std::vector<typename Number_Info<Number>::Type>
corpus() {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  I lower = std::numeric_limits<I>::min();
  I upper = std::numeric_limits<I>::max();
  if constexpr (std::numeric_limits<I>::is_signed) {
    lower =
      static_cast<I>(lower + unsigned(Info::infinity) + unsigned(Info::nan));
    upper = static_cast<I>(upper - unsigned(Info::infinity));
  } else {
    upper = static_cast<I>(upper - 2 * unsigned(Info::infinity) -
                           unsigned(Info::nan));
  }
  std::vector<I> values;
  for (I candidate : {I(0), I(1), I(2), I(3), I(7), lower, I(lower + 1),
                      I(upper - 1), upper, I(upper / 2), I(upper / 2 + 1)}) {
    if (std::find(values.begin(), values.end(), candidate) == values.end()) {
      values.push_back(candidate);
    }
  }
  if constexpr (std::numeric_limits<I>::is_signed) {
    for (I candidate :
         {I(-1), I(-2), I(-3), I(-7), I(lower / 2), I(lower / 2 - 1)}) {
      if (std::find(values.begin(), values.end(), candidate) ==
          values.end()) {
        values.push_back(candidate);
      }
    }
  }
  if constexpr (!std::numeric_limits<I>::is_signed) {
    values.push_back(I(200));
  }
  return values;
}

/*!
  @verifies PPL-SPEC-000843
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000843
*/
const std::array<Rounding_Dir, 8> exact_requests = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000843
*/
template <typename Number>
bool
in_range(const mpz_class& value) {
  const auto& [lower, upper] = bounds<Number>();
  return value >= lower && value <= upper;
}

/*!
  @verifies PPL-SPEC-000843
*/
template <typename Number>
bool
admitted(const mpz_class& a, const mpz_class& b) {
  const mpz_class abs_a(a < 0 ? -a : a), abs_b(b < 0 ? -b : b);
  if (!in_range<Number>(abs_a) || !in_range<Number>(abs_b)) {
    return false;
  }
  mpz_class r(abs_a), s(1), t(0);
  if (b != 0 && abs_a != abs_b) {
    mpz_class next_r(abs_b), next_s(0), next_t(1);
    while (true) {
      const mpz_class q(r / next_r);
      const mpz_class qr(q * next_r), qs(q * next_s), qt(q * next_t);
      const mpz_class remainder(r - qr), coefficient_s(s - qs),
        coefficient_t(t - qt);
      for (const mpz_class* value :
           {&q, &qr, &qs, &qt, &remainder, &coefficient_s, &coefficient_t}) {
        if (!in_range<Number>(*value)) {
          return false;
        }
      }
      r = next_r;
      s = next_s;
      t = next_t;
      if (remainder == 0) {
        break;
      }
      next_r = remainder;
      next_s = coefficient_s;
      next_t = coefficient_t;
    }
  }
  if (b == 0) {
    s = a < 0 ? -1 : a == 0 ? 0 : 1;
    t = a == 0 ? 1 : 0;
  } else {
    if (a < 0) {
      s = -s;
    }
    if (b < 0) {
      t = -t;
    }
  }
  return in_range<Number>(r) && in_range<Number>(s) && in_range<Number>(t);
}

/*!
  @verifies PPL-SPEC-000843
*/
template <typename To, typename X, typename Y, typename I>
bool
value_case(I a, I b) {
  using Info = Number_Info<To>;
  const mpz_class first_value(integer(a)), second_value(integer(b));
  if (!admitted<To>(first_value, second_value)) {
    return true;
  }
  mpz_class expected_gcd;
  mpz_gcd(expected_gcd.get_mpz_t(), first_value.get_mpz_t(),
          second_value.get_mpz_t());
  for (Rounding_Dir direction : exact_requests) {
    To gcd, s, t;
    X first;
    Y second;
    Info::value(gcd) = I(11);
    Info::value(s) = I(12);
    Info::value(t) = I(13);
    Number_Info<X>::value(first) = a;
    Number_Info<Y>::value(second) = b;
    const Result result =
      gcdext_assign_r(gcd, s, t, first, second, direction);
    const mpz_class g(integer(Info::value(gcd)));
    const mpz_class coefficient_s(integer(Info::value(s)));
    const mpz_class coefficient_t(integer(Info::value(t)));
    if (result != V_EQ || g != expected_gcd || g < 0 ||
        first_value * coefficient_s + second_value * coefficient_t != g ||
        !in_range<To>(coefficient_s) || !in_range<To>(coefficient_t) ||
        Number_Info<X>::value(first) != a ||
        Number_Info<Y>::value(second) != b) {
      std::cerr << __PRETTY_FUNCTION__ << " sources=" << first_value << ','
                << second_value << " dir=" << unsigned(direction)
                << " result=" << unsigned(result) << " outputs=" << g << ','
                << coefficient_s << ',' << coefficient_t << '\n';
      return false;
    }
    if constexpr (std::is_same_v<X, Y>) {
      if (a == b) {
        Info::value(gcd) = I(11);
        Info::value(s) = I(12);
        Info::value(t) = I(13);
        const Result shared =
          gcdext_assign_r(gcd, s, t, first, first, direction);
        if (shared != V_EQ || integer(Info::value(gcd)) != expected_gcd ||
            first_value *
                (integer(Info::value(s)) + integer(Info::value(t))) !=
              expected_gcd ||
            Number_Info<X>::value(first) != a) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000843
*/
template <typename Number>
bool
number_corpus() {
  const auto values = corpus<Number>();
  for (auto a : values) {
    for (auto b : values) {
      if (!value_case<Number, Number, Number>(a, b)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000843
*/
template <typename I, bool Infinity, bool Nan>
bool
cross_configuration() {
  using N = Checked_Number<I, Arithmetic_Policy<I, Infinity, Nan>>;
  const auto values = corpus<N>();
  for (I a : values) {
    for (I b : values) {
      if (!value_case<I, I, I>(a, b) || !value_case<I, N, I>(a, b) ||
          !value_case<I, I, N>(a, b) || !value_case<I, N, N>(a, b) ||
          !value_case<N, I, I>(a, b) || !value_case<N, N, I>(a, b) ||
          !value_case<N, I, N>(a, b) || !value_case<N, N, N>(a, b)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000843
*/
template <typename I, typename Function>
bool
storage_forms(Function function) {
  return function.template operator()<I>() &&
         function.template
         operator()<Checked_Number<I, Check_Overflow_Policy<I>>>() &&
         function.template operator()<
           Checked_Number<I, Checked_Number_Transparent_Policy<I>>>() &&
         function.template operator()<
           Checked_Number<I, Arithmetic_Policy<I, false, false>>>() &&
         function.template
         operator()<Checked_Number<I, Arithmetic_Policy<I, true, false>>>() &&
         function.template
         operator()<Checked_Number<I, Arithmetic_Policy<I, false, true>>>() &&
         function.template
         operator()<Checked_Number<I, Arithmetic_Policy<I, true, true>>>();
}

/*!
  @verifies PPL-SPEC-000843
*/
template <typename Function>
bool
integer_types(Function function) {
  return storage_forms<char>(function) &&
         storage_forms<signed char>(function) &&
         storage_forms<unsigned char>(function) &&
         storage_forms<short>(function) &&
         storage_forms<unsigned short>(function) &&
         storage_forms<int>(function) &&
         storage_forms<unsigned int>(function) &&
         storage_forms<long>(function) &&
         storage_forms<unsigned long>(function) &&
         storage_forms<long long>(function) &&
         storage_forms<unsigned long long>(function);
}

/*! @verifies PPL-SPEC-000843 Checks independent gcd and Bezout identities
    across admitted native storage/policies, exact requests and shared
   sources. */
bool
native_bezout() {
  return integer_types([]<typename Number>() {
    return number_corpus<Number>();
  });
}

/*! @verifies PPL-SPEC-000843 Checks small exhaustive signed sources with
    exact intermediate admission and unbounded Bezout reconstruction. */
bool
exhaustive_small() {
  using N =
    Checked_Number<signed char, Arithmetic_Policy<signed char, true, true>>;
  for (int a = -31; a <= 31; ++a) {
    for (int b = -31; b <= 31; ++b) {
      if (!value_case<signed char, signed char, signed char>(
            static_cast<signed char>(a), static_cast<signed char>(b)) ||
          !value_case<N, N, N>(static_cast<signed char>(a),
                               static_cast<signed char>(b))) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000843 Checks raw/checked source positions and
    coherent output forms without conversions, defaults or handler calls. */
bool
mixed_storage_forms() {
  const auto check = []<typename I>() {
    return cross_configuration<I, false, false>() &&
           cross_configuration<I, true, false>() &&
           cross_configuration<I, false, true>() &&
           cross_configuration<I, true, true>();
  };
  return check.template operator()<char>() &&
         check.template operator()<signed char>() &&
         check.template operator()<unsigned char>() &&
         check.template operator()<short>() &&
         check.template operator()<unsigned short>() &&
         check.template operator()<int>() &&
         check.template operator()<unsigned int>() &&
         check.template operator()<long>() &&
         check.template operator()<unsigned long>() &&
         check.template operator()<long long>() &&
         check.template operator()<unsigned long long>();
}

/*!
  \brief Run the nativeintegerbezoutspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000843
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the nativeintegerbezoutspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000843
*/
int
main() {
  const Test tests[] = {{"native_bezout", native_bezout},
                        {"exhaustive_small", exhaustive_small},
                        {"mixed_storage_forms", mixed_storage_forms}};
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
