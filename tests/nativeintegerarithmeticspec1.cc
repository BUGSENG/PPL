/* Same-storage native integer arithmetic tests.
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
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
enum class Operation {
  Add,
  Subtract,
  Multiply,
  Divide,
  Quotient,
  Remainder
};

/*!
  @verifies PPL-SPEC-000832
*/
template <typename I, bool Infinity, bool Nan>
struct Arithmetic_Policy : Check_Overflow_Policy<I> {
  static constexpr bool has_infinity = Infinity;
  static constexpr bool has_nan = Nan;

  /*!
    \brief Observe raw integer division values and handler use independently.
    @verifies PPL-SPEC-000832
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected arithmetic handler");
  }
};

/*!
  @verifies PPL-SPEC-000832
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

    @verifies PPL-SPEC-000832
  */
  static I&
  value(I& number) {
    return number;
  }

  /*!
    \brief Observe raw integer division values and handler use independently.
    \param number Number being compared with the exact reference result.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000832
  */
  static const I&
  value(const I& number) {
    return number;
  }
};

/*!
  @verifies PPL-SPEC-000832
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

    @verifies PPL-SPEC-000832
  */
  static I&
  value(Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }

  /*!
    \brief Observe raw integer division values and handler use independently.
    \param number Number being compared with the exact reference result.
    \return Borrowed control value or assigned target, retaining the fixture
      lifetime.
    @verifies PPL-SPEC-000832
  */
  static const I&
  value(const Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }
};

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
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
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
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
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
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
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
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
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
const std::array<Rounding_Dir, 8> exact_requests = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
const std::array<Rounding_Dir, 6> quotient_requests = {
  ROUND_DOWN,       ROUND_UP,     strict(ROUND_DOWN),
  strict(ROUND_UP), ROUND_IGNORE, ROUND_NOT_NEEDED};

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
template <typename To, typename X, typename Y>
Result
apply(Operation operation, To& to, const X& x, const Y& y,
      Rounding_Dir direction) {
  switch (operation) {
  case Operation::Add:
    return add_assign_r(to, x, y, direction);
  case Operation::Subtract:
    return sub_assign_r(to, x, y, direction);
  case Operation::Multiply:
    return mul_assign_r(to, x, y, direction);
  case Operation::Divide:
    return div_assign_r(to, x, y, direction);
  case Operation::Quotient:
    return idiv_assign_r(to, x, y, direction);
  case Operation::Remainder:
    return rem_assign_r(to, x, y, direction);
  }
  throw std::logic_error("unknown arithmetic operation");
}

/*!
  @verifies PPL-SPEC-000832
*/
struct Expected {
  mpz_class value;
  bool exact_quotient;
  int relation;
};

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
Expected
oracle(Operation operation, const mpz_class& x, const mpz_class& y,
       Rounding_Dir direction) {
  if (operation == Operation::Add) {
    return {mpz_class(x + y), true, 0};
  }
  if (operation == Operation::Subtract) {
    return {mpz_class(x - y), true, 0};
  }
  if (operation == Operation::Multiply) {
    return {mpz_class(x * y), true, 0};
  }
  mpz_class quotient, remainder;
  mpz_tdiv_qr(quotient.get_mpz_t(), remainder.get_mpz_t(), x.get_mpz_t(),
              y.get_mpz_t());
  if (operation == Operation::Remainder) {
    return {remainder, true, 0};
  }
  if (operation == Operation::Quotient) {
    return {quotient, true, 0};
  }
  const bool exact = (remainder == 0);
  if (!exact) {
    const bool negative = (x < 0) != (y < 0);
    if (round_down(direction) && negative) {
      --quotient;
    }
    if (round_up(direction) && !negative) {
      ++quotient;
    }
  }
  const mpz_class residual(x - quotient * y);
  const int relation =
    residual == 0 ? 0 : ((residual < 0) != (y < 0) ? -1 : 1);
  return {quotient, exact, relation};
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
template <typename Number>
bool
result_matches(Operation operation, Number& output, Result result,
               const Expected& expected, Rounding_Dir direction) {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  const auto& [lower, upper] = bounds<Number>();
  const auto& actual = Info::value(output);
  if (expected.value < lower || expected.value > upper) {
    const bool below = expected.value < lower;
    const bool inward = below ? round_up(direction) : round_down(direction);
    Result code;
    if (inward) {
      code = below ? V_LT_INF : V_GT_SUP;
      if (!equals_integer(actual, below ? lower : upper)) {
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
    Info::value(output) = I(7);
    return Info::value(output) == I(7);
  }
  if (!equals_integer(actual, expected.value) ||
      result_class(result) != VC_NORMAL ||
      (static_cast<unsigned>(result) &
       static_cast<unsigned>(V_UNREPRESENTABLE)) != 0) {
    return false;
  }
  if (operation != Operation::Divide) {
    return result == V_EQ;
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
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
template <typename Number>
bool
value_case(Operation operation, typename Number_Info<Number>::Type x,
           typename Number_Info<Number>::Type y, Rounding_Dir direction) {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  const mpz_class left(integer(x)), right(integer(y));
  const Expected expected = oracle(operation, left, right, direction);
  const auto& [lower, upper] = bounds<Number>();
  const bool in_range = expected.value >= lower && expected.value <= upper;
  if (!Info::overflow && !in_range) {
    return true;
  }
  if (round_not_needed(direction) &&
      (!in_range || !expected.exact_quotient)) {
    return true;
  }
  for (int alias = 0; alias != (x == y ? 5 : 3); ++alias) {
    Number first, second, output;
    Info::value(first) = x;
    Info::value(second) = y;
    Info::value(output) = I(11);
    Number* destination = alias == 1 || alias == 3 ? &first
                          : alias == 2             ? &second
                                                   : &output;
    const Number* second_source = alias >= 3 ? &first : &second;
    const Result result =
      apply(operation, *destination, first, *second_source, direction);
    if (destination != &first && Info::value(first) != x) {
      return false;
    }
    if (destination != &second && Info::value(second) != y) {
      return false;
    }
    if (!result_matches(operation, *destination, result, expected,
                        direction)) {
      std::cerr << __PRETTY_FUNCTION__ << " operation=" << int(operation)
                << " values=" << left << ',' << right
                << " dir=" << unsigned(direction) << " alias=" << alias
                << " result=" << unsigned(result) << '\n';
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename I>
bool
multiplication_pair(I x, I y) {
  if constexpr (std::is_same_v<I, char> &&
                !std::numeric_limits<I>::is_signed) {
    using Wide = typename Checked::Larger<I>::type_for_mul;
    return integer(x) * integer(y) <=
           integer(std::numeric_limits<Wide>::max());
  } else {
    return true;
  }
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename Number>
bool
arithmetic_number() {
  const auto values = corpus<Number>();
  for (const auto x : values) {
    for (const auto y : values) {
      for (Operation operation :
           {Operation::Add, Operation::Subtract, Operation::Multiply}) {
        if (operation != Operation::Multiply || multiplication_pair(x, y)) {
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
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename Number>
bool
division_number() {
  using I = typename Number_Info<Number>::Type;
  const auto values = corpus<Number>();
  for (const auto x : values) {
    for (const auto y : values) {
      if (y == I(0)) {
        continue;
      }
      for (Rounding_Dir direction : quotient_requests) {
        if (!value_case<Number>(Operation::Divide, x, y, direction)) {
          return false;
        }
      }
      for (Operation operation :
           {Operation::Quotient, Operation::Remainder}) {
        for (Rounding_Dir direction : exact_requests) {
          if (!value_case<Number>(operation, x, y, direction)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
template <typename To, typename X, typename Y, typename I>
bool
cross_case(Operation operation, I x, I y, Rounding_Dir direction) {
  using To_Info = Number_Info<To>;
  const Expected expected =
    oracle(operation, integer(x), integer(y), direction);
  const auto& [lower, upper] = bounds<To>();
  if (round_not_needed(direction) &&
      (!expected.exact_quotient || expected.value < lower ||
       expected.value > upper)) {
    return true;
  }
  To output;
  X first;
  Y second;
  To_Info::value(output) = I(11);
  Number_Info<X>::value(first) = x;
  Number_Info<Y>::value(second) = y;
  const Result result = apply(operation, output, first, second, direction);
  return Number_Info<X>::value(first) == x &&
         Number_Info<Y>::value(second) == y &&
         result_matches(operation, output, result, expected, direction);
}

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
*/
template <typename I, bool Infinity, bool Nan>
bool
cross_configuration() {
  using Number = Checked_Number<I, Arithmetic_Policy<I, Infinity, Nan>>;
  const auto values = corpus<Number>();
  const I minimum = *std::min_element(values.begin(), values.end());
  const I maximum = *std::max_element(values.begin(), values.end());
  const std::array<std::pair<I, I>, 10> pairs = {
    {{minimum, I(1)},
     {maximum, I(1)},
     {minimum, I(7)},
     {maximum, I(7)},
     {minimum, minimum == I(0) ? I(1) : minimum},
     {maximum, maximum},
     {I(7), I(3)},
     {I(0), I(1)},
     {I(2), I(2)},
     {std::numeric_limits<I>::is_signed ? I(100) : I(200), I(2)}}};
  for (const auto& [x, y] : pairs) {
    for (Operation operation :
         {Operation::Add, Operation::Subtract, Operation::Multiply,
          Operation::Divide, Operation::Quotient, Operation::Remainder}) {
      if (operation == Operation::Multiply && !multiplication_pair(x, y)) {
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
      if (operation == Operation::Divide) {
        for (Rounding_Dir direction : quotient_requests) {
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

/*!
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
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
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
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

/*! @verifies PPL-SPEC-000831 Checks exact native arithmetic, all aliases
    and preserved sources against an independent unbounded integer oracle.
    @verifies PPL-SPEC-000834 Checks all policy-reserved finite range
    boundaries, inward endpoints, outward infinities and reusable outputs. */
bool
native_arithmetic() {
  return integer_types([]<typename Number>() {
    return arithmetic_number<Number>();
  });
}

/*! @verifies PPL-SPEC-000832 Checks directed and delegated native quotient
    payloads and directed strict relations against exact rational ordering.
    @verifies PPL-SPEC-000833 Checks truncated quotient/remainder signs,
    source aliases and signed minimum modulo minus one.
    @verifies PPL-SPEC-000834 Checks native quotient range outcomes. */
bool
native_division() {
  return integer_types([]<typename Number>() {
    return division_number<Number>();
  });
}

/*! @verifies PPL-SPEC-000831 Checks every raw/checked operand-position
    combination without implicit value-conversion or handler requirements.
    @verifies PPL-SPEC-000832 Checks mixed-wrapper directed quotient entry
   values.
    @verifies PPL-SPEC-000833 Checks mixed-wrapper truncated
   quotient/remainder.
    @verifies PPL-SPEC-000834 Checks destination-selected finite range
   outcomes. */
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
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
template <typename Number>
bool
strict_native_quotient_number() {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  std::vector<I> values{I(0), I(6), I(7), I(8)};
  if constexpr (std::numeric_limits<I>::is_signed) {
    values.push_back(I(-7));
  }
  for (I x : values) {
    for (I y : {I(2), I(3)}) {
      for (Rounding_Dir direction :
           {ROUND_IGNORE, ROUND_NOT_NEEDED, strict(ROUND_IGNORE),
            strict(ROUND_NOT_NEEDED)}) {
        if (round_not_needed(direction) && integer(x) % integer(y) != 0) {
          continue;
        }
        if (!value_case<Number>(Operation::Divide, x, y, direction)) {
          return false;
        }
        if constexpr (Is_Checked<Number>::value) {
          if (!cross_case<Number, I, I>(Operation::Divide, x, y, direction) ||
              !cross_case<Number, I, Number>(Operation::Divide, x, y,
                                             direction) ||
              !cross_case<Number, Number, I>(Operation::Divide, x, y,
                                             direction) ||
              !cross_case<I, Number, Number>(Operation::Divide, x, y,
                                             direction) ||
              !cross_case<I, Number, I>(Operation::Divide, x, y, direction) ||
              !cross_case<I, I, Number>(Operation::Divide, x, y, direction)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
template <typename Number>
bool
strict_native_power_and_root_number() {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  std::vector<I> values{I(0), I(1), I(7), I(8), I(9)};
  if constexpr (std::numeric_limits<I>::is_signed) {
    values.push_back(I(-7));
  }
  for (I x : values) {
    for (unsigned exponent :
         {0U, 1U,
          unsigned(std::numeric_limits<std::make_unsigned_t<I>>::digits),
          unsigned(std::numeric_limits<std::make_unsigned_t<I>>::digits +
                   1)}) {
      const mpz_class source(integer(x)),
        denominator(mpz_class(1) << exponent);
      const mpz_class expected(source / denominator);
      const mpz_class residual(source - expected * denominator);
      const Result definite = residual == 0  ? V_EQ
                              : residual < 0 ? V_LT
                                             : V_GT;
      for (Rounding_Dir direction :
           {ROUND_IGNORE, ROUND_NOT_NEEDED, strict(ROUND_IGNORE),
            strict(ROUND_NOT_NEEDED)}) {
        if (round_not_needed(direction) && residual != 0) {
          continue;
        }
        Result status = definite;
        if (!round_strict_relation(direction)) {
          status = source < 0 ? V_LE : V_GE;
#ifndef NDEBUG
          if (round_not_needed(direction)) {
            status = V_EQ;
          }
#endif
        }
        Number output, input;
        Info::value(input) = x;
        Info::value(output) = I(11);
        if (div_2exp_assign_r(output, input, exponent, direction) != status ||
            integer(Info::value(output)) != expected ||
            Info::value(input) != x) {
          return false;
        }
        if (div_2exp_assign_r(input, input, exponent, direction) != status ||
            integer(Info::value(input)) != expected) {
          return false;
        }
      }
    }
  }
  for (I x : {I(0), I(1), I(8), I(9)}) {
    unsigned expected = 0;
    while (mpz_class(expected + 1) * (expected + 1) <= integer(x)) {
      ++expected;
    }
    const bool exact = mpz_class(expected) * expected == integer(x);
    for (Rounding_Dir direction :
         {ROUND_IGNORE, ROUND_NOT_NEEDED, strict(ROUND_IGNORE),
          strict(ROUND_NOT_NEEDED)}) {
      if (round_not_needed(direction) && !exact) {
        continue;
      }
      Result status = exact ? V_EQ : V_GT;
      if (!round_strict_relation(direction)) {
        status = V_GE;
#ifndef NDEBUG
        if (round_not_needed(direction)) {
          status = V_EQ;
        }
#endif
      }
      Number output, input;
      Info::value(input) = x;
      Info::value(output) = I(11);
      if (sqrt_assign_r(output, input, direction) != status ||
          integer(Info::value(output)) != expected ||
          Info::value(input) != x ||
          sqrt_assign_r(input, input, direction) != status ||
          integer(Info::value(input)) != expected) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
template <typename Function>
bool
strict_all_native_forms(Function function) {
  const auto type = [&]<typename I>() {
    return function.template operator()<I>() &&
           function.template operator()<
             Checked_Number<I, Arithmetic_Policy<I, false, false>>>() &&
           function.template operator()<
             Checked_Number<I, Arithmetic_Policy<I, true, false>>>() &&
           function.template operator()<
             Checked_Number<I, Arithmetic_Policy<I, false, true>>>() &&
           function.template
           operator()<Checked_Number<I, Arithmetic_Policy<I, true, true>>>();
  };
  return type.template operator()<char>() &&
         type.template operator()<signed char>() &&
         type.template operator()<unsigned char>() &&
         type.template operator()<short>() &&
         type.template operator()<unsigned short>() &&
         type.template operator()<int>() &&
         type.template operator()<unsigned int>() &&
         type.template operator()<long>() &&
         type.template operator()<unsigned long>() &&
         type.template operator()<long long>() &&
         type.template operator()<unsigned long long>();
}

/*! @verifies PPL-SPEC-000832 Checks strict delegated quotients and valid
    exactness requests against signed residuals for native and checked
   policies. */
bool
strict_delegated_native_quotients() {
  const auto existing_policies = []<typename I>() {
    return strict_native_quotient_number<
             Checked_Number<I, Check_Overflow_Policy<I>>>() &&
           strict_native_quotient_number<
             Checked_Number<I, Checked_Number_Transparent_Policy<I>>>();
  };
  return strict_all_native_forms([]<typename Number>() {
           return strict_native_quotient_number<Number>();
         }) &&
         existing_policies.template operator()<char>() &&
         existing_policies.template operator()<signed char>() &&
         existing_policies.template operator()<unsigned char>() &&
         existing_policies.template operator()<short>() &&
         existing_policies.template operator()<unsigned short>() &&
         existing_policies.template operator()<int>() &&
         existing_policies.template operator()<unsigned int>() &&
         existing_policies.template operator()<long>() &&
         existing_policies.template operator()<unsigned long>() &&
         existing_policies.template operator()<long long>() &&
         existing_policies.template operator()<unsigned long long>();
}

/*! @verifies PPL-SPEC-000838 Checks strict dyadic truncation and exactness
    across zero, both signs, exponent boundaries and receiver/source aliases.
    @verifies PPL-SPEC-000840 Checks strict integer roots against exact
   squared inequalities and admits no-rounding-needed only for perfect
   squares. */
bool
strict_delegated_native_powers_and_roots() {
  return strict_all_native_forms([]<typename Number>() {
    return strict_native_power_and_root_number<Number>();
  });
}

/*!
  \brief Run the nativeintegerarithmeticspec1 contract controls and report
    their outcome.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the nativeintegerarithmeticspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000831
  @verifies PPL-SPEC-000832
  @verifies PPL-SPEC-000833
  @verifies PPL-SPEC-000834
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000840
*/
int
main() {
  const Test tests[] = {
    {"native_arithmetic", native_arithmetic},
    {"native_division", native_division},
    {"mixed_storage_forms", mixed_storage_forms},
    {"strict_delegated_native_quotients", strict_delegated_native_quotients},
    {"strict_delegated_native_powers_and_roots",
     strict_delegated_native_powers_and_roots},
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
