/* Same-storage native integer unary arithmetic tests.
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
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
enum class Operation {
  Floor,
  Ceiling,
  Truncate,
  Negate,
  Absolute
};

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
template <typename I, bool Infinity, bool Nan>
struct Unary_Policy : Check_Overflow_Policy<I> {
  static constexpr bool has_infinity = Infinity;
  static constexpr bool has_nan = Nan;

  /*!
    \brief Observe raw unary integer results and policy handling
      independently.
    @verifies PPL-SPEC-000835
    @verifies PPL-SPEC-000836
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected arithmetic handler");
  }
};

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
template <typename I>
struct Number_Info {
  using Type = I;
  static constexpr bool overflow = true, infinity = false, nan = false;

  /*!
    @verifies PPL-SPEC-000835
    @verifies PPL-SPEC-000836
  */
  static I&
  value(I& number) {
    return number;
  }

  /*!
    \brief Observe raw unary integer results and policy handling
      independently.
    \param number Number being compared with the exact reference result.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000835
    @verifies PPL-SPEC-000836
  */
  static const I&
  value(const I& number) {
    return number;
  }
};

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
template <typename I, typename Policy>
struct Number_Info<Checked_Number<I, Policy>> {
  using Type = I;
  static constexpr bool overflow = Policy::check_overflow;
  static constexpr bool infinity = Policy::has_infinity,
                        nan = Policy::has_nan;

  /*!
    @verifies PPL-SPEC-000835
    @verifies PPL-SPEC-000836
  */
  static I&
  value(Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }

  /*!
    \brief Observe raw unary integer results and policy handling
      independently.
    \param number Number being compared with the exact reference result.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000835
    @verifies PPL-SPEC-000836
  */
  static const I&
  value(const Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }
};

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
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
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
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

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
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
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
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
  return values;
}

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
const std::array<Rounding_Dir, 8> exact_requests = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
template <typename To, typename From>
Result
apply(Operation operation, To& to, const From& from, Rounding_Dir direction) {
  switch (operation) {
  case Operation::Floor:
    return floor_assign_r(to, from, direction);
  case Operation::Ceiling:
    return ceil_assign_r(to, from, direction);
  case Operation::Truncate:
    return trunc_assign_r(to, from, direction);
  case Operation::Negate:
    return neg_assign_r(to, from, direction);
  case Operation::Absolute:
    return abs_assign_r(to, from, direction);
  }
  throw std::logic_error("unknown unary operation");
}

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
mpz_class
oracle(Operation operation, const mpz_class& from) {
  if (operation == Operation::Negate) {
    return mpz_class(-from);
  }
  if (operation == Operation::Absolute && from < 0) {
    return mpz_class(-from);
  }
  return from;
}

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
template <typename Number>
bool
matches(Number& output, Result result, const mpz_class& expected,
        Rounding_Dir direction) {
  using Info = Number_Info<Number>;
  const auto& [lower, upper] = bounds<Number>();
  if (expected >= lower && expected <= upper) {
    return result == V_EQ && equals_integer(Info::value(output), expected);
  }
  const bool below = expected < lower;
  const bool inward = below ? round_up(direction) : round_down(direction);
  Result code;
  if (inward) {
    code = below ? V_LT_INF : V_GT_SUP;
    if (!equals_integer(Info::value(output), below ? lower : upper)) {
      return false;
    }
  } else {
    code = below ? V_GT_MINUS_INFINITY : V_LT_PLUS_INFINITY;
    if constexpr (Info::infinity) {
      if (below ? !is_minus_infinity(output) : !is_plus_infinity(output)) {
        return false;
      }
    } else {
      code = code | V_UNREPRESENTABLE;
    }
  }
  if (result != code) {
    return false;
  }
  Info::value(output) = 7;
  return Info::value(output) == 7;
}

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
template <typename Number>
bool
value_case(Operation operation, typename Number_Info<Number>::Type literal,
           Rounding_Dir direction) {
  using Info = Number_Info<Number>;
  const mpz_class expected(oracle(operation, integer(literal)));
  const auto& [lower, upper] = bounds<Number>();
  const bool in_range = expected >= lower && expected <= upper;
  if ((!Info::overflow || round_not_needed(direction)) && !in_range) {
    return true;
  }
  for (bool alias : {false, true}) {
    Number source, output;
    Info::value(source) = literal;
    Info::value(output) = 11;
    Number& destination = alias ? source : output;
    const Result result = apply(operation, destination, source, direction);
    if ((!alias && Info::value(source) != literal) ||
        !matches(destination, result, expected, direction)) {
      std::cerr << __PRETTY_FUNCTION__ << " operation=" << int(operation)
                << " value=" << integer(literal)
                << " dir=" << unsigned(direction) << " alias=" << alias
                << " result=" << unsigned(result) << '\n';
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
template <typename Number>
bool
unary_number(bool rounding) {
  for (const auto literal : corpus<Number>()) {
    for (Operation operation :
         {Operation::Floor, Operation::Ceiling, Operation::Truncate,
          Operation::Negate, Operation::Absolute}) {
      const bool identity = operation == Operation::Floor ||
                            operation == Operation::Ceiling ||
                            operation == Operation::Truncate;
      if (identity != rounding) {
        continue;
      }
      for (Rounding_Dir direction : exact_requests) {
        if (!value_case<Number>(operation, literal, direction)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
template <typename I, typename Function>
bool
storage_forms(Function function) {
  return function.template operator()<I>() &&
         function.template
         operator()<Checked_Number<I, Check_Overflow_Policy<I>>>() &&
         function.template operator()<
           Checked_Number<I, Checked_Number_Transparent_Policy<I>>>() &&
         function.template
         operator()<Checked_Number<I, Unary_Policy<I, false, false>>>() &&
         function.template
         operator()<Checked_Number<I, Unary_Policy<I, true, false>>>() &&
         function.template
         operator()<Checked_Number<I, Unary_Policy<I, false, true>>>() &&
         function.template
         operator()<Checked_Number<I, Unary_Policy<I, true, true>>>();
}

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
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

/*! @verifies PPL-SPEC-000835 Checks every native integer rounding identity,
    exact result code, finite range endpoint and same-object assignment. */
bool
integer_rounding() {
  return integer_types([]<typename Number>() {
    return unary_number<Number>(true);
  });
}

/*! @verifies PPL-SPEC-000836 Checks native signed/unsigned negation and
    absolute value, exact range oracles, finite endpoints and outward
   outcomes. */
bool
integer_negation_and_absolute() {
  return integer_types([]<typename Number>() {
    return unary_number<Number>(false);
  });
}

/*!
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
template <typename I, bool Infinity, bool Nan>
bool
cross_configuration() {
  using Number = Checked_Number<I, Unary_Policy<I, Infinity, Nan>>;
  for (I literal : corpus<Number>()) {
    for (Operation operation :
         {Operation::Floor, Operation::Ceiling, Operation::Truncate,
          Operation::Negate, Operation::Absolute}) {
      const mpz_class expected(oracle(operation, integer(literal)));
      const auto& [lower, upper] = bounds<Number>();
      const auto& [raw_lower, raw_upper] = bounds<I>();
      for (Rounding_Dir direction : exact_requests) {
        I raw_source = literal, raw_output = 11;
        Number checked_source, checked_output;
        checked_source.raw_value() = literal;
        if (!(round_not_needed(direction) &&
              (expected < lower || expected > upper))) {
          const Result result =
            apply(operation, checked_output, raw_source, direction);
          if (raw_source != literal ||
              !matches(checked_output, result, expected, direction)) {
            return false;
          }
        }
        if (!(round_not_needed(direction) &&
              (expected < raw_lower || expected > raw_upper))) {
          const Result result =
            apply(operation, raw_output, checked_source, direction);
          if (checked_source.raw_value() != literal ||
              !matches(raw_output, result, expected, direction)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000835 Checks raw/checked rounding argument forms.
    @verifies PPL-SPEC-000836 Checks raw/checked unary value and range
   outcomes, destination-selected reservations and unchanged distinct sources.
 */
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
  \brief Run the nativeintegerunaryspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the nativeintegerunaryspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000835
  @verifies PPL-SPEC-000836
*/
int
main() {
  const Test tests[] = {
    {"integer_rounding", integer_rounding},
    {"integer_negation_and_absolute", integer_negation_and_absolute},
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
