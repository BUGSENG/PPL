/* Same-storage native integer dyadic arithmetic tests.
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
#include <iterator>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
enum class Operation {
  Add,
  Subtract,
  Scale,
  Divide,
  Centered,
  Nonnegative
};

/*!
  @verifies PPL-SPEC-000839
*/
template <typename I, bool Infinity, bool Nan>
struct Dyadic_Policy : Check_Overflow_Policy<I> {
  static constexpr bool has_infinity = Infinity;
  static constexpr bool has_nan = Nan;

  /*! \brief
    Reject an unexpected arithmetic-handler invocation.

    The status argument is deliberately ignored: reaching this callback is
    itself the test failure.

    \exception std::runtime_error
    This handler is called.

    @verifies PPL-SPEC-000839
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected arithmetic handler");
  }
};

/*!
  @verifies PPL-SPEC-000839
*/
template <typename I>
struct Number_Info {
  using Type = I;
  static constexpr bool overflow = true, infinity = false, nan = false;

  /*!
    @verifies PPL-SPEC-000837
    @verifies PPL-SPEC-000838
    @verifies PPL-SPEC-000839
  */
  static I&
  value(I& number) {
    return number;
  }

  /*!
    @verifies PPL-SPEC-000839
  */
  static const I&
  value(const I& number) {
    return number;
  }
};

/*!
  @verifies PPL-SPEC-000839
*/
template <typename I, typename Policy>
struct Number_Info<Checked_Number<I, Policy>> {
  using Type = I;
  static constexpr bool overflow = Policy::check_overflow;
  static constexpr bool infinity = Policy::has_infinity,
                        nan = Policy::has_nan;

  /*!
    @verifies PPL-SPEC-000837
    @verifies PPL-SPEC-000838
    @verifies PPL-SPEC-000839
  */
  static I&
  value(Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }

  /*!
    @verifies PPL-SPEC-000839
  */
  static const I&
  value(const Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }
};

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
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
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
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
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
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
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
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
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
const std::array<Rounding_Dir, 8> exact_requests = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
const std::array<Rounding_Dir, 6> division_requests = {
  ROUND_DOWN,       ROUND_UP,     strict(ROUND_DOWN),
  strict(ROUND_UP), ROUND_IGNORE, ROUND_NOT_NEEDED};

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
template <typename To, typename From>
Result
apply(Operation operation, To& to, const From& from, unsigned exponent,
      Rounding_Dir direction) {
  switch (operation) {
  case Operation::Add:
    return add_2exp_assign_r(to, from, exponent, direction);
  case Operation::Subtract:
    return sub_2exp_assign_r(to, from, exponent, direction);
  case Operation::Scale:
    return mul_2exp_assign_r(to, from, exponent, direction);
  case Operation::Divide:
    return div_2exp_assign_r(to, from, exponent, direction);
  case Operation::Centered:
    return smod_2exp_assign_r(to, from, exponent, direction);
  case Operation::Nonnegative:
    return umod_2exp_assign_r(to, from, exponent, direction);
  }
  throw std::logic_error("unknown dyadic operation");
}

/*!
  @verifies PPL-SPEC-000839
*/
struct Expected {
  mpz_class value;
  bool divisible;
  int relation;
};

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
Expected
oracle(Operation operation, const mpz_class& source, unsigned exponent,
       unsigned width, Rounding_Dir direction) {
  const unsigned effective = std::min(exponent, width + 2);
  const mpz_class power(mpz_class(1) << effective);
  if (operation == Operation::Add) {
    return {mpz_class(source + power), true, 0};
  }
  if (operation == Operation::Subtract) {
    return {mpz_class(source - power), true, 0};
  }
  if (operation == Operation::Scale) {
    return {mpz_class(source * power), true, 0};
  }
  mpz_class quotient, residue;
  mpz_tdiv_qr(quotient.get_mpz_t(), residue.get_mpz_t(), source.get_mpz_t(),
              power.get_mpz_t());
  if (operation == Operation::Divide) {
    const bool divisible = residue == 0;
    if (!divisible) {
      if (round_down(direction) && source < 0) {
        --quotient;
      }
      if (round_up(direction) && source > 0) {
        ++quotient;
      }
    }
    const mpz_class difference(source - quotient * power);
    return {quotient, divisible,
            difference < 0   ? -1
            : difference > 0 ? 1
                             : 0};
  }
  if (residue < 0) {
    residue += power;
  }
  if (operation == Operation::Centered && 2 * residue >= power) {
    residue -= power;
  }
  return {residue, true, 0};
}

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
template <typename Number>
bool
matches(Operation operation, Number& output, Result result,
        const Expected& expected, Rounding_Dir direction) {
  using Info = Number_Info<Number>;
  const auto& [lower, upper] = bounds<Number>();
  if (expected.value < lower || expected.value > upper) {
    const bool below = expected.value < lower;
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
  if (!equals_integer(Info::value(output), expected.value)) {
    return false;
  }
  if (operation != Operation::Divide) {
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
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
template <typename Number>
bool
value_case(Operation operation, typename Number_Info<Number>::Type literal,
           unsigned exponent, Rounding_Dir direction) {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  constexpr unsigned width =
    std::numeric_limits<std::make_unsigned_t<I>>::digits;
  if (!Info::overflow) {
    if ((operation == Operation::Add || operation == Operation::Subtract) &&
        exponent >= unsigned(std::numeric_limits<I>::digits)) {
      return true;
    }
    if (operation == Operation::Scale && exponent >= width) {
      return true;
    }
  }
  const Expected expected =
    oracle(operation, integer(literal), exponent, width, direction);
  const auto& [lower, upper] = bounds<Number>();
  const bool in_range = expected.value >= lower && expected.value <= upper;
  if ((!Info::overflow || round_not_needed(direction)) && !in_range) {
    return true;
  }
  if (round_not_needed(direction) && !expected.divisible) {
    return true;
  }
  for (bool alias : {false, true}) {
    Number source, output;
    Info::value(source) = literal;
    Info::value(output) = 11;
    Number& destination = alias ? source : output;
    const Result result =
      apply(operation, destination, source, exponent, direction);
    if ((!alias && Info::value(source) != literal) ||
        !matches(operation, destination, result, expected, direction)) {
      std::cerr << __PRETTY_FUNCTION__ << " operation=" << int(operation)
                << " value=" << integer(literal) << " exponent=" << exponent
                << " dir=" << unsigned(direction) << " alias=" << alias
                << " result=" << unsigned(result) << '\n';
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
template <typename Number>
bool
dyadic_number(int family) {
  using I = typename Number_Info<Number>::Type;
  constexpr unsigned width =
    std::numeric_limits<std::make_unsigned_t<I>>::digits;
  const std::array<unsigned, 9> exponents = {
    0,         1,         2,
    width - 2, width - 1, width,
    width + 1, width + 3, std::numeric_limits<unsigned>::max()};
  for (const auto literal : corpus<Number>()) {
    for (unsigned exponent : exponents) {
      for (Operation operation :
           {Operation::Add, Operation::Subtract, Operation::Scale,
            Operation::Divide, Operation::Centered}) {
        const int operation_family = operation == Operation::Divide     ? 1
                                     : operation == Operation::Centered ? 2
                                                                        : 0;
        if (operation_family != family) {
          continue;
        }
        if (operation == Operation::Divide) {
          for (Rounding_Dir direction : division_requests) {
            if (!value_case<Number>(operation, literal, exponent,
                                    direction)) {
              return false;
            }
          }
        } else {
          for (Rounding_Dir direction : exact_requests) {
            if (!value_case<Number>(operation, literal, exponent,
                                    direction)) {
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
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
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
         operator()<Checked_Number<I, Dyadic_Policy<I, false, false>>>() &&
         function.template
         operator()<Checked_Number<I, Dyadic_Policy<I, true, false>>>() &&
         function.template
         operator()<Checked_Number<I, Dyadic_Policy<I, false, true>>>() &&
         function.template
         operator()<Checked_Number<I, Dyadic_Policy<I, true, true>>>();
}

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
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

/*! @verifies PPL-SPEC-000837 Checks exact power-of-two arithmetic,
    representability/shift prerequisites and large-exponent range outcomes. */
bool
integer_dyadic_arithmetic() {
  return integer_types([]<typename Number>() {
    return dyadic_number<Number>(0);
  });
}

/*! @verifies PPL-SPEC-000838 Checks directed and delegated dyadic quotient
    payloads, exact divisibility and directed strict relations through
   UINT_MAX. */
bool
integer_dyadic_division() {
  return integer_types([]<typename Number>() {
    return dyadic_number<Number>(1);
  });
}

/*! @verifies PPL-SPEC-000839 Checks centered residues, negative ties,
    unsigned negative-range outcomes, all aliases and large exponents. */
bool
integer_centered_residues() {
  return integer_types([]<typename Number>() {
    return dyadic_number<Number>(2);
  });
}

/*!
  @verifies PPL-SPEC-000839
*/
template <typename Number>
bool
nonnegative_cases(
  const std::vector<typename Number_Info<Number>::Type>& values,
  const std::vector<unsigned>& exponents) {
  for (const auto literal : values) {
    for (unsigned exponent : exponents) {
      for (Rounding_Dir direction : exact_requests) {
        if (!value_case<Number>(Operation::Nonnegative, literal, exponent,
                                direction)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000839
*/
template <typename Number>
bool
ordinary_nonnegative() {
  using I = typename Number_Info<Number>::Type;
  constexpr unsigned width =
    std::numeric_limits<std::make_unsigned_t<I>>::digits;
  return nonnegative_cases<Number>(
    corpus<Number>(), {0, 1, 2, width - 2, width - 1, width, width + 1,
                       width + 3, std::numeric_limits<unsigned>::max()});
}

/*!
  @verifies PPL-SPEC-000839
*/
template <typename Number>
bool
extended_nonnegative() {
  using I = typename Number_Info<Number>::Type;
  constexpr unsigned width =
    std::numeric_limits<std::make_unsigned_t<I>>::digits;
  const auto values = corpus<Number>();
  std::vector<I> nonnegative;
  std::copy_if(values.begin(), values.end(), std::back_inserter(nonnegative),
               [](I value) {
                 return value >= I(0);
               });
  return nonnegative_cases<Number>(
           values, {0, 1, 2, width - 2, width, width + 1, width + 3,
                    std::numeric_limits<unsigned>::max()}) &&
         nonnegative_cases<Number>(nonnegative, {width - 1});
}

/*!
  @verifies PPL-SPEC-000839
*/
template <typename I>
bool
nonnegative_storage_forms() {
  return ordinary_nonnegative<I>() &&
         ordinary_nonnegative<
           Checked_Number<I, Check_Overflow_Policy<I>>>() &&
         ordinary_nonnegative<
           Checked_Number<I, Checked_Number_Transparent_Policy<I>>>() &&
         ordinary_nonnegative<
           Checked_Number<I, Dyadic_Policy<I, false, false>>>() &&
         ordinary_nonnegative<
           Checked_Number<I, Dyadic_Policy<I, false, true>>>() &&
         extended_nonnegative<
           Checked_Number<I, Dyadic_Policy<I, true, false>>>() &&
         extended_nonnegative<
           Checked_Number<I, Dyadic_Policy<I, true, true>>>();
}

/*! @verifies PPL-SPEC-000839 Checks nonnegative residues across small
    moduli, nonnegative-source boundary moduli and large exponents, preserving
    sources and permitting output aliases. */
bool
integer_nonnegative_residues() {
  return nonnegative_storage_forms<char>() &&
         nonnegative_storage_forms<signed char>() &&
         nonnegative_storage_forms<unsigned char>() &&
         nonnegative_storage_forms<short>() &&
         nonnegative_storage_forms<unsigned short>() &&
         nonnegative_storage_forms<int>() &&
         nonnegative_storage_forms<unsigned int>() &&
         nonnegative_storage_forms<long>() &&
         nonnegative_storage_forms<unsigned long>() &&
         nonnegative_storage_forms<long long>() &&
         nonnegative_storage_forms<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
template <typename To, typename From, typename I>
bool
cross_case(Operation operation, I literal, unsigned exponent,
           Rounding_Dir direction) {
  constexpr unsigned width =
    std::numeric_limits<std::make_unsigned_t<I>>::digits;
  const Expected expected =
    oracle(operation, integer(literal), exponent, width, direction);
  const auto& [lower, upper] = bounds<To>();
  if (round_not_needed(direction) &&
      (!expected.divisible || expected.value < lower ||
       expected.value > upper)) {
    return true;
  }
  To output;
  From source;
  Number_Info<From>::value(source) = literal;
  const Result result = apply(operation, output, source, exponent, direction);
  return Number_Info<From>::value(source) == literal &&
         matches(operation, output, result, expected, direction);
}

/*!
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
template <typename I, bool Infinity, bool Nan>
bool
cross_configuration() {
  using Number = Checked_Number<I, Dyadic_Policy<I, Infinity, Nan>>;
  constexpr unsigned width =
    std::numeric_limits<std::make_unsigned_t<I>>::digits;
  const auto values = corpus<Number>();
  const I maximum = *std::max_element(values.begin(), values.end());
  for (I literal : {I(0), I(7), maximum}) {
    for (unsigned exponent : {0U, 1U, width - 1, width, width + 1,
                              std::numeric_limits<unsigned>::max()}) {
      for (Operation operation :
           {Operation::Add, Operation::Subtract, Operation::Scale,
            Operation::Divide, Operation::Centered, Operation::Nonnegative}) {
        const auto check = [&](Rounding_Dir direction) {
          return cross_case<Number, I>(operation, literal, exponent,
                                       direction) &&
                 cross_case<I, Number>(operation, literal, exponent,
                                       direction);
        };
        if (operation == Operation::Divide) {
          for (Rounding_Dir direction : division_requests) {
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
  }
  return true;
}

/*! @verifies PPL-SPEC-000837 Checks raw/checked dyadic arithmetic forms.
    @verifies PPL-SPEC-000838 Checks raw/checked directed division forms.
    @verifies PPL-SPEC-000839 Checks raw/checked residue forms, finite
    nonnegative sources and destination-selected range outcomes. */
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
  @verifies PPL-SPEC-000839
*/
template <typename I, bool Infinity, bool Nan>
bool
residue_destination_policy() {
  using Destination = Checked_Number<I, Dyadic_Policy<I, Infinity, Nan>>;
  using Source = Checked_Number<I, Checked_Number_Transparent_Policy<I>>;
  constexpr unsigned width =
    std::numeric_limits<std::make_unsigned_t<I>>::digits;
  for (unsigned exponent : {0U, 1U, width - 1, width, width + 1}) {
    for (Operation operation :
         {Operation::Centered, Operation::Nonnegative}) {
      for (Rounding_Dir direction : exact_requests) {
        for (I literal : corpus<I>()) {
          if (!cross_case<Destination, Source>(operation, literal, exponent,
                                               direction)) {
            std::cerr << __PRETTY_FUNCTION__
                      << " operation=" << int(operation)
                      << " value=" << integer(literal)
                      << " exponent=" << exponent
                      << " dir=" << unsigned(direction) << '\n';
            return false;
          }
        }
        for (I literal : corpus<Destination>()) {
          if (!value_case<Destination>(operation, literal, exponent,
                                       direction)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000839 Checks finite residues that collide with
    destination-reserved endpoint encodings, including transparent sources,
    same-object outputs, all admitted directions and every native carrier. */
bool
residue_reserved_endpoints() {
  const auto check = []<typename I>() {
    return residue_destination_policy<I, false, false>() &&
           residue_destination_policy<I, true, false>() &&
           residue_destination_policy<I, false, true>() &&
           residue_destination_policy<I, true, true>();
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
  \brief Run the nativeintegerdyadicspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the nativeintegerdyadicspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000837
  @verifies PPL-SPEC-000838
  @verifies PPL-SPEC-000839
*/
int
main() {
  const Test tests[] = {
    {"integer_dyadic_arithmetic", integer_dyadic_arithmetic},
    {"integer_dyadic_division", integer_dyadic_division},
    {"integer_centered_residues", integer_centered_residues},
    {"integer_nonnegative_residues", integer_nonnegative_residues},
    {"mixed_storage_forms", mixed_storage_forms},
    {"residue_reserved_endpoints", residue_reserved_endpoints}};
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
