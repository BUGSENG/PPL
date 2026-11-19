/* Scalar integer and rational classification tests.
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
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename I, bool Infinity, bool Nan>
struct Classification_Policy : Check_Overflow_Policy<I> {
  static constexpr bool has_infinity = Infinity;
  static constexpr bool has_nan = Nan;

  /*! \brief
    Reject an unexpected arithmetic-handler invocation.

    The status argument is deliberately ignored: reaching this callback is
    itself the test failure.

    \exception std::runtime_error
    This handler is called.

    @verifies PPL-SPEC-000846
    @verifies PPL-SPEC-000847
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected classification handler");
  }
};

/*!
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename I>
struct Number_Info {
  using Type = I;
  static constexpr bool checked = false;
  static constexpr bool overflow = true, infinity = false, nan = false;

  /*!
    @verifies PPL-SPEC-000846
    @verifies PPL-SPEC-000847
  */
  static I&
  value(I& number) {
    return number;
  }

  /*!
    @verifies PPL-SPEC-000846
    @verifies PPL-SPEC-000847
  */
  static const I&
  value(const I& number) {
    return number;
  }
};

/*!
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename I, typename Policy>
struct Number_Info<Checked_Number<I, Policy>> {
  using Type = I;
  static constexpr bool checked = true;
  static constexpr bool overflow = Policy::check_overflow;
  static constexpr bool infinity = Policy::has_infinity,
                        nan = Policy::has_nan;

  /*!
    @verifies PPL-SPEC-000846
    @verifies PPL-SPEC-000847
  */
  static I&
  value(Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }

  /*!
    @verifies PPL-SPEC-000846
    @verifies PPL-SPEC-000847
  */
  static const I&
  value(const Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }
};

/* @verifies PPL-SPEC-000846 */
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

/* @verifies PPL-SPEC-000846 */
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

/* @verifies PPL-SPEC-000846 */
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
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
struct Expected {
  bool nan;
  int infinity;
  int sign;
};

/*!
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename Number>
bool
queries(const Number& source, Expected expected,
        bool finite_integral = true) {
  if (is_not_a_number(source) != expected.nan ||
      is_minus_infinity(source) != (expected.infinity < 0) ||
      is_plus_infinity(source) != (expected.infinity > 0) ||
      infinity_sign(source) != expected.infinity ||
      is_integer(source) !=
        (!expected.nan && (expected.infinity != 0 || finite_integral))) {
    return false;
  }
  if constexpr (Number_Info<Number>::checked) {
    for (bool nan : {false, true}) {
      for (bool inf : {false, true}) {
        for (bool sign : {false, true}) {
          Result result;
          if (expected.nan && (nan || sign)) {
            result = V_NAN;
          } else if (inf && expected.infinity != 0) {
            result = expected.infinity < 0 ? V_EQ_MINUS_INFINITY
                                           : V_EQ_PLUS_INFINITY;
          } else if (sign) {
            result = expected.sign < 0   ? V_LT
                     : expected.sign > 0 ? V_GT
                                         : V_EQ;
          } else {
            result = V_LGE;
          }
          if (source.classify(nan, inf, sign) != result) {
            return false;
          }
          if (nan && inf && sign && source.classify() != result) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename Number>
bool
native_payload(typename Number_Info<Number>::Type value) {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  const I native_min = std::numeric_limits<I>::min();
  const I native_max = std::numeric_limits<I>::max();
  const I negative_infinity = std::numeric_limits<I>::is_signed
                                ? native_min
                                : static_cast<I>(native_max - 1);
  const I nan = std::numeric_limits<I>::is_signed
                  ? static_cast<I>(native_min + unsigned(Info::infinity))
                  : static_cast<I>(native_max - 2 * unsigned(Info::infinity));
  Expected expected{false, 0, value < I(0) ? -1 : value > I(0) ? 1 : 0};
  if constexpr (Info::nan) {
    if (value == nan) {
      expected = {true, 0, 0};
    }
  }
  if (!expected.nan) {
    if constexpr (Info::infinity) {
      if (value == negative_infinity) {
        expected = {false, -1, -1};
      } else if (value == native_max) {
        expected = {false, 1, 1};
      }
    }
  }
  Number source;
  Info::value(source) = value;
  return queries(source, expected) && Info::value(source) == value;
}

/*!
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename Number>
bool
native_number() {
  using I = typename Number_Info<Number>::Type;
  if constexpr (std::numeric_limits<std::make_unsigned_t<I>>::digits <= 8) {
    for (int value = std::numeric_limits<I>::min();
         value <= std::numeric_limits<I>::max(); ++value) {
      if (!native_payload<Number>(static_cast<I>(value))) {
        return false;
      }
    }
  } else {
    const I lower = std::numeric_limits<I>::min(),
            upper = std::numeric_limits<I>::max();
    for (I value : {I(0), I(1), I(7), lower, I(lower + 1), I(lower + 2),
                    upper, I(upper - 1), I(upper - 2)}) {
      if (!native_payload<Number>(value)) {
        return false;
      }
    }
    if constexpr (std::numeric_limits<I>::is_signed) {
      for (I value : {I(-1), I(-7)}) {
        if (!native_payload<Number>(value)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename Number>
bool
unbounded_queries(Number& source, Expected expected) {
  using Info = Number_Info<Number>;
  using T = typename Info::Type;
  if constexpr (std::is_same_v<T, mpq_class>) {
    const mpz_class numerator(Info::value(source).get_num());
    const mpz_class denominator(Info::value(source).get_den());
    const bool finite_integral =
      expected.nan || expected.infinity != 0 || denominator == 1;
    return queries(source, expected, finite_integral) &&
           Info::value(source).get_num() == numerator &&
           Info::value(source).get_den() == denominator;
  } else {
    const auto pointer = Info::value(source).get_mpz_t();
    const auto size = pointer->_mp_size, allocation = pointer->_mp_alloc;
    const auto limbs = pointer->_mp_d;
    mpz_class finite_value;
    if (!expected.nan && expected.infinity == 0) {
      finite_value = Info::value(source);
    }
    const bool passed =
      queries(source, expected) && pointer->_mp_size == size &&
      pointer->_mp_alloc == allocation && pointer->_mp_d == limbs;
    return passed && (expected.nan || expected.infinity != 0 ||
                      Info::value(source) == finite_value);
  }
}

/*!
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
template <typename Number>
bool
unbounded_number() {
  using Info = Number_Info<Number>;
  using T = typename Info::Type;
  const mpz_class large(mpz_class(1) << 257);
  std::vector<T> finite = {T(0),  T(1),     T(-1),    T(7),
                           T(-7), T(large), T(-large)};
  if constexpr (std::is_same_v<T, mpq_class>) {
    finite.emplace_back(3, 2);
    finite.emplace_back(-3, 2);
    finite.emplace_back(mpz_class(1), large);
    finite.emplace_back(mpz_class(-1), large);
  }
  for (const T& value : finite) {
    Number source;
    Info::value(source) = value;
    const int sign = value < 0 ? -1 : value > 0 ? 1 : 0;
    if (!unbounded_queries(source, {false, 0, sign})) {
      return false;
    }
  }
  for (int kind : {-1, 0, 1}) {
    if (kind == 0 ? !Info::nan : !Info::infinity) {
      continue;
    }
    Number source;
    Info::value(source) = T(7);
    if constexpr (std::is_same_v<T, mpq_class>) {
      Info::value(source).get_num() = kind;
      Info::value(source).get_den() = 0;
    } else {
      const Result actual =
        kind < 0   ? assign_r(source, MINUS_INFINITY, ROUND_IGNORE)
        : kind > 0 ? assign_r(source, PLUS_INFINITY, ROUND_IGNORE)
                   : assign_r(source, NOT_A_NUMBER, ROUND_IGNORE);
      const Result expected = kind < 0   ? V_EQ_MINUS_INFINITY
                              : kind > 0 ? V_EQ_PLUS_INFINITY
                                         : V_NAN;
      if (actual != expected) {
        return false;
      }
    }
    const bool passed = unbounded_queries(source, {kind == 0, kind, kind});
    Info::value(source) = T(7);
    if (!passed) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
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
           Checked_Number<I, Classification_Policy<I, false, false>>>() &&
         function.template operator()<
           Checked_Number<I, Classification_Policy<I, true, false>>>() &&
         function.template operator()<
           Checked_Number<I, Classification_Policy<I, false, true>>>() &&
         function.template operator()<
           Checked_Number<I, Classification_Policy<I, true, true>>>();
}

/*!
  @verifies PPL-SPEC-000846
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

/*! @verifies PPL-SPEC-000846 Checks every eight-bit payload and larger
    native boundaries against independent policy/representation oracles,
    every selective/default classification, extended integrality and
    unchanged sources. */
bool
native_classification() {
  return integer_types([]<typename Number>() {
    return native_number<Number>();
  });
}

/*!
  @verifies PPL-SPEC-000847
*/
template <typename T>
bool
unbounded_type() {
  return storage_forms<T>([]<typename Number>() {
    return unbounded_number<Number>();
  });
}

/*! @verifies PPL-SPEC-000847 Checks finite and admitted special GMP values,
    all selective/default requests, extended integrality, raw/checked
    predicates, source representation preservation and absence of handler
   calls. */
bool
gmp_classification() {
  return unbounded_type<mpz_class>() && unbounded_type<mpq_class>();
}

/*!
  \brief Run the scalarclassificationspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the scalarclassificationspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000846
  @verifies PPL-SPEC-000847
*/
int
main() {
  const Test tests[] = {{"native_classification", native_classification},
                        {"gmp_classification", gmp_classification}};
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
