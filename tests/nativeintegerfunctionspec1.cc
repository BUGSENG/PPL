/* Same-storage native integer number-theoretic tests.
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
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
enum class Operation {
  Gcd,
  Lcm,
  SquareRoot
};

/*!
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename I, bool Infinity, bool Nan>
struct Function_Policy : Check_Overflow_Policy<I> {
  static constexpr bool has_infinity = Infinity;
  static constexpr bool has_nan = Nan;

  /*!
    \brief Observe integer root/divisor values and policy handling
      independently.
    @verifies PPL-SPEC-000840
    @verifies PPL-SPEC-000841
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected arithmetic handler");
  }
};

/*!
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename I>
struct Number_Info {
  using Type = I;
  static constexpr bool overflow = true, infinity = false, nan = false;

  /*! \brief
    Expose the native number without copying it.

    \return
    A reference to number.

    \param number
    Number whose identity and constness are preserved.

    @verifies PPL-SPEC-000840
    @verifies PPL-SPEC-000841
  */
  static I&
  value(I& number) {
    return number;
  }

  /*!
    \brief Observe integer root/divisor values and policy handling
      independently.
    \param number Number being compared with the exact reference result.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000840
    @verifies PPL-SPEC-000841
  */
  static const I&
  value(const I& number) {
    return number;
  }
};

/*!
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename I, typename Policy>
struct Number_Info<Checked_Number<I, Policy>> {
  using Type = I;
  static constexpr bool overflow = Policy::check_overflow;
  static constexpr bool infinity = Policy::has_infinity,
                        nan = Policy::has_nan;

  /*! \brief
    Expose the underlying checked-number value without copying it.

    \return
    A reference to number.raw_value(), preserving constness.

    \param number
    Checked number whose raw value is requested.

    @verifies PPL-SPEC-000840
    @verifies PPL-SPEC-000841
  */
  static I&
  value(Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }

  /*!
    \brief Observe integer root/divisor values and policy handling
      independently.
    \param number Number being compared with the exact reference result.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000840
    @verifies PPL-SPEC-000841
  */
  static const I&
  value(const Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }
};

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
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
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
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
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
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
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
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
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
const std::array<Rounding_Dir, 8> exact_requests = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
const std::array<Rounding_Dir, 8> root_requests = {
  ROUND_DOWN,           ROUND_UP,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename To, typename X, typename Y>
Result
apply(Operation operation, To& to, const X& x, const Y& y,
      Rounding_Dir direction) {
  switch (operation) {
  case Operation::Gcd:
    return gcd_assign_r(to, x, y, direction);
  case Operation::Lcm:
    return lcm_assign_r(to, x, y, direction);
  case Operation::SquareRoot:
    return sqrt_assign_r(to, x, direction);
  }
  throw std::logic_error("unknown integer function");
}

/*!
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
struct Expected {
  mpz_class value;
  bool exact_root;
  int relation;
};

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
Expected
oracle(Operation operation, const mpz_class& x, const mpz_class& y,
       Rounding_Dir direction) {
  mpz_class result;
  if (operation == Operation::Gcd) {
    mpz_gcd(result.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
    return {result, true, 0};
  }
  if (operation == Operation::Lcm) {
    mpz_lcm(result.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
    return {result, true, 0};
  }
  mpz_class remainder;
  mpz_sqrtrem(result.get_mpz_t(), remainder.get_mpz_t(), x.get_mpz_t());
  const bool exact = remainder == 0;
  if (!exact && round_up(direction)) {
    ++result;
  }
  return {result, exact, exact ? 0 : round_up(direction) ? -1 : 1};
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename Number>
bool
matches(Operation operation, Number& output, Result result,
        const Expected& expected, Rounding_Dir direction) {
  using Info = Number_Info<Number>;
  const auto& [lower, upper] = bounds<Number>();
  if (expected.value > upper) {
    Result code;
    if (round_down(direction)) {
      code = V_GT_SUP;
      if (!equals_integer(Info::value(output), upper)) {
        return false;
      }
    } else {
      code = V_LT_PLUS_INFINITY;
      if constexpr (Info::infinity) {
        if (!is_plus_infinity(output)) {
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
  if (expected.value < lower ||
      !equals_integer(Info::value(output), expected.value)) {
    return false;
  }
  if (operation != Operation::SquareRoot) {
    return result == V_EQ;
  }
  if (result_class(result) != VC_NORMAL ||
      (static_cast<unsigned>(result) &
       static_cast<unsigned>(V_UNREPRESENTABLE)) != 0) {
    return false;
  }
  const auto relation = expected.relation < 0   ? VR_LT
                        : expected.relation > 0 ? VR_GT
                                                : VR_EQ;
  if ((static_cast<unsigned>(result_relation(result)) &
       static_cast<unsigned>(relation)) == 0) {
    return false;
  }
  if (round_strict_relation(direction)) {
    return result == (expected.relation < 0   ? V_LT
                      : expected.relation > 0 ? V_GT
                                              : V_EQ);
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename Number>
bool
value_case(Operation operation, typename Number_Info<Number>::Type x,
           typename Number_Info<Number>::Type y, Rounding_Dir direction) {
  using Info = Number_Info<Number>;
  const Expected expected =
    oracle(operation, integer(x), integer(y), direction);
  const auto& [lower, upper] = bounds<Number>();
  const bool in_range = expected.value >= lower && expected.value <= upper;
  if ((!Info::overflow || round_not_needed(direction)) && !in_range) {
    return true;
  }
  if (round_not_needed(direction) && !expected.exact_root) {
    return true;
  }
  for (int alias = 0; alias != (x == y ? 5 : 3); ++alias) {
    Number first, second, output;
    Info::value(first) = x;
    Info::value(second) = y;
    Info::value(output) = 11;
    Number* destination = alias == 1 || alias == 3 ? &first
                          : alias == 2             ? &second
                                                   : &output;
    const Number* second_source = alias >= 3 ? &first : &second;
    const Result result =
      apply(operation, *destination, first, *second_source, direction);
    if ((destination != &first && Info::value(first) != x) ||
        (destination != &second && Info::value(second) != y) ||
        !matches(operation, *destination, result, expected, direction)) {
      std::cerr << __PRETTY_FUNCTION__ << " operation=" << int(operation)
                << " values=" << integer(x) << ',' << integer(y)
                << " dir=" << unsigned(direction) << " alias=" << alias
                << " result=" << unsigned(result) << '\n';
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename I>
I
from_nonnegative(const mpz_class& value) {
  using U = std::make_unsigned_t<I>;
  U bits = 0;
  for (unsigned bit = 0; bit < std::numeric_limits<U>::digits; ++bit) {
    if (mpz_tstbit(value.get_mpz_t(), bit)) {
      bits = static_cast<U>(bits | static_cast<U>(U(1) << bit));
    }
  }
  return static_cast<I>(bits);
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename Number>
std::vector<typename Number_Info<Number>::Type>
root_corpus() {
  using I = typename Number_Info<Number>::Type;
  const auto& [lower, upper] = bounds<Number>();
  (void)lower;
  std::vector<I> values;
  if constexpr (sizeof(I) == 1) {
    for (unsigned i = 0; mpz_cmp_ui(upper.get_mpz_t(), i) >= 0; ++i) {
      values.push_back(static_cast<I>(i));
    }
  } else {
    for (I value : corpus<Number>()) {
      if (value >= I(0)) {
        values.push_back(value);
      }
    }
    mpz_class root;
    mpz_sqrt(root.get_mpz_t(), upper.get_mpz_t());
    for (const mpz_class& base :
         {mpz_class(0), mpz_class(1), mpz_class(2), mpz_class(3),
          mpz_class(7), mpz_class(root - 1), root}) {
      for (int neighbor : {-1, 0, 1}) {
        const mpz_class value(base * base + neighbor);
        if (value < 0 || value > upper) {
          continue;
        }
        const I literal = from_nonnegative<I>(value);
        if (!equals_integer(literal, value)) {
          throw std::logic_error("integer oracle range");
        }
        values.push_back(literal);
      }
    }
  }
  return values;
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename Number>
bool
root_number() {
  using I = typename Number_Info<Number>::Type;
  for (I literal : root_corpus<Number>()) {
    for (Rounding_Dir direction : root_requests) {
      if (!value_case<Number>(Operation::SquareRoot, literal, I(1),
                              direction)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename I>
bool
least_common_multiple_pair(I x, I y) {
  if constexpr (std::is_same_v<I, char> &&
                !std::numeric_limits<I>::is_signed) {
    using Wide = typename Checked::Larger<I>::type_for_mul;
    mpz_class multiple;
    const mpz_class first(integer(x)), second(integer(y));
    mpz_lcm(multiple.get_mpz_t(), first.get_mpz_t(), second.get_mpz_t());
    return multiple <= integer(std::numeric_limits<Wide>::max());
  } else {
    return true;
  }
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename Number>
bool
number_theory_number() {
  for (const auto x : corpus<Number>()) {
    for (const auto y : corpus<Number>()) {
      for (Operation operation : {Operation::Gcd, Operation::Lcm}) {
        if (operation != Operation::Lcm || least_common_multiple_pair(x, y)) {
          for (Rounding_Dir direction : exact_requests) {
            if (!value_case<Number>(operation, x, y, direction)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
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
         operator()<Checked_Number<I, Function_Policy<I, false, false>>>() &&
         function.template
         operator()<Checked_Number<I, Function_Policy<I, true, false>>>() &&
         function.template
         operator()<Checked_Number<I, Function_Policy<I, false, true>>>() &&
         function.template
         operator()<Checked_Number<I, Function_Policy<I, true, true>>>();
}

/*!
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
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

/*! @verifies PPL-SPEC-000840 Checks directed native square roots against
    exact unbounded root/remainder oracles, all eight-bit nonnegative inputs,
    large square neighbors, finite maxima and permitted aliases. */
bool
native_square_roots() {
  return integer_types([]<typename Number>() {
    return root_number<Number>();
  });
}

/*! @verifies PPL-SPEC-000841 Checks exact native gcd/lcm, all source signs,
    zero shortcuts, positive range outcomes, policy reservations and aliases.
 */
bool
native_gcd_and_lcm() {
  return integer_types([]<typename Number>() {
    return number_theory_number<Number>();
  });
}

/*!
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename To, typename X, typename Y, typename I>
bool
cross_case(Operation operation, I x, I y, Rounding_Dir direction) {
  const Expected expected =
    oracle(operation, integer(x), integer(y), direction);
  const auto& [lower, upper] = bounds<To>();
  if (round_not_needed(direction) &&
      (!expected.exact_root || expected.value < lower ||
       expected.value > upper)) {
    return true;
  }
  To output;
  X first;
  Y second;
  Number_Info<X>::value(first) = x;
  Number_Info<Y>::value(second) = y;
  const Result result = apply(operation, output, first, second, direction);
  return Number_Info<X>::value(first) == x &&
         Number_Info<Y>::value(second) == y &&
         matches(operation, output, result, expected, direction);
}

/*!
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename I, bool Infinity, bool Nan>
bool
cross_configuration() {
  using Number = Checked_Number<I, Function_Policy<I, Infinity, Nan>>;
  const auto values = corpus<Number>();
  const I minimum = *std::min_element(values.begin(), values.end());
  const I maximum = *std::max_element(values.begin(), values.end());
  const std::array<std::pair<I, I>, 9> pairs = {{{minimum, I(0)},
                                                 {minimum, I(1)},
                                                 {maximum, I(1)},
                                                 {minimum, I(7)},
                                                 {minimum, minimum},
                                                 {maximum, maximum},
                                                 {I(7), I(3)},
                                                 {I(0), I(0)},
                                                 {I(2), I(2)}}};
  for (const auto& [x, y] : pairs) {
    for (Operation operation :
         {Operation::Gcd, Operation::Lcm, Operation::SquareRoot}) {
      if (operation == Operation::Lcm && !least_common_multiple_pair(x, y)) {
        continue;
      }
      if (operation == Operation::SquareRoot && x < I(0)) {
        continue;
      }
      const auto check = [&](Rounding_Dir direction) {
        return cross_case<Number, I, I>(operation, x, y, direction) &&
               cross_case<Number, I, Number>(operation, x, y, direction) &&
               cross_case<Number, Number, I>(operation, x, y, direction) &&
               cross_case<I, Number, Number>(operation, x, y, direction) &&
               cross_case<I, Number, I>(operation, x, y, direction) &&
               cross_case<I, I, Number>(operation, x, y, direction);
      };
      if (operation == Operation::SquareRoot) {
        for (Rounding_Dir direction : root_requests) {
          if (!check(direction)) {
            return false;
          }
        }
      } else {
        for (Rounding_Dir direction : exact_requests) {
          if (!check(direction)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000840 Checks raw/checked root argument forms.
    @verifies PPL-SPEC-000841 Checks every raw/checked gcd/lcm argument
    position, destination-selected finite range and unchanged sources. */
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
  \brief Run the nativeintegerfunctionspec1 contract controls and report
    their outcome.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
struct Test {
  const char* name;
  bool (*function)();
};

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
template <typename Number>
bool
plain_character_product_type() {
  using Info = Number_Info<Number>;
  const auto [lower, upper] = bounds<Number>();
  (void)lower;
  std::vector<std::pair<char, char>> pairs{{char(5), char(7)},
                                           {char(0), char(7)}};
  if constexpr (!std::numeric_limits<char>::is_signed) {
    const char maximum = from_nonnegative<char>(upper);
    pairs.emplace_back(maximum, maximum);
    pairs.emplace_back(char(maximum - char(1)), maximum);
  }
  for (const auto [a, b] : pairs) {
    for (bool multiple : {false, true}) {
      mpz_class expected;
      const mpz_class first(integer(a)), second(integer(b));
      if (multiple) {
        mpz_lcm(expected.get_mpz_t(), first.get_mpz_t(), second.get_mpz_t());
      } else {
        expected = first * second;
      }
      if constexpr (!Info::overflow) {
        if (expected > upper) {
          continue;
        }
      }
      for (Rounding_Dir direction :
           {ROUND_DOWN, ROUND_UP, strict(ROUND_DOWN), strict(ROUND_UP)}) {
        for (unsigned alias = 0; alias != 3; ++alias) {
          Number x, y, output;
          Info::value(x) = a;
          Info::value(y) = b;
          Info::value(output) = char(11);
          Number& to = alias == 1 ? x : alias == 2 ? y : output;
          const Result code = multiple ? lcm_assign_r(to, x, y, direction)
                                       : mul_assign_r(to, x, y, direction);
          if ((alias != 1 && Info::value(x) != a) ||
              (alias != 2 && Info::value(y) != b) ||
              !matches(Operation::Lcm, to, code, {expected, true, 0},
                       direction)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000831
    @verifies PPL-SPEC-000834
    @verifies PPL-SPEC-000841 Checks plain-character products and lcm against
    unbounded integer results, destination limits, aliases and source frames.
 */
bool
plain_character_product_ranges() {
  return storage_forms<char>([]<typename Number>() {
    return plain_character_product_type<Number>();
  });
}

} // namespace

/*!
  \brief Run the nativeintegerfunctionspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000840
  @verifies PPL-SPEC-000841
*/
int
main() {
  const Test tests[] = {
    {"native_square_roots", native_square_roots},
    {"native_gcd_and_lcm", native_gcd_and_lcm},
    {"mixed_storage_forms", mixed_storage_forms},
    {"plain_character_product_ranges", plain_character_product_ranges}};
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
