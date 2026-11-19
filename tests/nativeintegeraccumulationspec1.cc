/* Same-storage native integer product accumulation tests.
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
  @verifies PPL-SPEC-000842
*/
enum class Operation {
  AddProduct,
  SubtractProduct
};

/*!
  @verifies PPL-SPEC-000842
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

    @verifies PPL-SPEC-000842
  */
  static void
  handle_result(Result) {
    throw std::runtime_error("unexpected arithmetic handler");
  }
};

/*!
  @verifies PPL-SPEC-000842
*/
template <typename I>
struct Number_Info {
  using Type = I;
  static constexpr bool overflow = true, infinity = false, nan = false;

  /*!
    @verifies PPL-SPEC-000842
  */
  static I&
  value(I& number) {
    return number;
  }

  /*!
    @verifies PPL-SPEC-000842
  */
  static const I&
  value(const I& number) {
    return number;
  }
};

/*!
  @verifies PPL-SPEC-000842
*/
template <typename I, typename Policy>
struct Number_Info<Checked_Number<I, Policy>> {
  using Type = I;
  static constexpr bool overflow = Policy::check_overflow;
  static constexpr bool infinity = Policy::has_infinity,
                        nan = Policy::has_nan;

  /*!
    @verifies PPL-SPEC-000842
  */
  static I&
  value(Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }

  /*!
    @verifies PPL-SPEC-000842
  */
  static const I&
  value(const Checked_Number<I, Policy>& number) {
    return number.raw_value();
  }
};

/*!
  @verifies PPL-SPEC-000842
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
  @verifies PPL-SPEC-000842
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
  @verifies PPL-SPEC-000842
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
  @verifies PPL-SPEC-000842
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
  @verifies PPL-SPEC-000842
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000842
*/
const std::array<Rounding_Dir, 8> exact_requests = {
  ROUND_DOWN,           ROUND_UP,
  ROUND_IGNORE,         ROUND_NOT_NEEDED,
  strict(ROUND_DOWN),   strict(ROUND_UP),
  strict(ROUND_IGNORE), strict(ROUND_NOT_NEEDED)};

/*!
  @verifies PPL-SPEC-000842
*/
template <typename To, typename X, typename Y>
Result
apply(Operation operation, To& to, const X& x, const Y& y,
      Rounding_Dir direction) {
  return operation == Operation::AddProduct
           ? add_mul_assign_r(to, x, y, direction)
           : sub_mul_assign_r(to, x, y, direction);
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename Number>
bool
finite_range(const mpz_class& value) {
  const auto& [lower, upper] = bounds<Number>();
  return value >= lower && value <= upper;
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename I>
bool
multiplication_pair(I x, I y) {
  if constexpr (std::is_same_v<I, char> &&
                !std::numeric_limits<I>::is_signed) {
    using Wide = typename Checked::Larger<I>::type_for_mul;
    return integer(x) * integer(y) <=
           integer(std::numeric_limits<Wide>::max());
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename Number>
bool
answer(Number& output, Result result, const mpz_class& product,
       const mpz_class& final, Rounding_Dir direction) {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  const auto& [lower, upper] = bounds<Number>();
  if (result == V_UNKNOWN_NEG_OVERFLOW || result == V_UNKNOWN_POS_OVERFLOW) {
    if (finite_range<Number>(product) ||
        result != (product < lower ? V_UNKNOWN_NEG_OVERFLOW
                                   : V_UNKNOWN_POS_OVERFLOW)) {
      return false;
    }
    if constexpr (Info::nan) {
      if (!is_not_a_number(output)) {
        return false;
      }
    }
  } else if (finite_range<Number>(final)) {
    if (result != V_EQ || !equals_integer(Info::value(output), final)) {
      return false;
    }
  } else {
    const bool below = final < lower;
    const bool inward = below ? round_up(direction) : round_down(direction);
    Result expected;
    if (inward) {
      expected = below ? V_LT_INF : V_GT_SUP;
      if (!equals_integer(Info::value(output), below ? lower : upper)) {
        return false;
      }
    } else {
      expected = below ? V_GT_MINUS_INFINITY : V_LT_PLUS_INFINITY;
      if constexpr (Info::infinity) {
        if (below ? !is_minus_infinity(output) : !is_plus_infinity(output)) {
          return false;
        }
      } else {
        expected = expected | V_UNREPRESENTABLE;
      }
    }
    if (result != expected) {
      return false;
    }
  }
  Info::value(output) = I(7);
  return Info::value(output) == I(7);
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename Number>
bool
value_case(Operation operation, typename Number_Info<Number>::Type d,
           typename Number_Info<Number>::Type a,
           typename Number_Info<Number>::Type b, bool product_in_range) {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  for (int alias = 0; alias != 5; ++alias) {
    if ((alias == 1 || alias == 2 || alias == 4) && d != I(0)) {
      continue;
    }
    const I entry_d = alias == 1 || alias == 4 ? a : alias == 2 ? b : d;
    const I entry_b = alias >= 3 ? a : b;
    if (!multiplication_pair(a, entry_b)) {
      continue;
    }
    const mpz_class product(integer(a) * integer(entry_b));
    if (finite_range<Number>(product) != product_in_range) {
      continue;
    }
    const mpz_class final = operation == Operation::AddProduct
                              ? mpz_class(integer(entry_d) + product)
                              : mpz_class(integer(entry_d) - product);
    if constexpr (!Info::overflow) {
      if (!finite_range<Number>(product) || !finite_range<Number>(final)) {
        continue;
      }
    }
    for (Rounding_Dir direction : exact_requests) {
      if (round_not_needed(direction) &&
          (!finite_range<Number>(product) || !finite_range<Number>(final))) {
        continue;
      }
      Number first, second, output;
      Info::value(first) = a;
      Info::value(second) = b;
      Info::value(output) = d;
      Number* destination = alias == 1 || alias == 4 ? &first
                            : alias == 2             ? &second
                                                     : &output;
      const Number& second_source = alias >= 3 ? first : second;
      const Result result =
        apply(operation, *destination, first, second_source, direction);
      if (destination != &first && Info::value(first) != a) {
        return false;
      }
      if (destination != &second && Info::value(second) != b) {
        return false;
      }
      if (!answer(*destination, result, product, final, direction)) {
        std::cerr << __PRETTY_FUNCTION__ << " operation=" << int(operation)
                  << " values=" << integer(entry_d) << ',' << integer(a)
                  << ',' << integer(entry_b) << " dir=" << unsigned(direction)
                  << " alias=" << alias << " result=" << unsigned(result)
                  << " product=" << product << " final=" << final << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename Number>
bool
exact_number() {
  using I = typename Number_Info<Number>::Type;
  const auto values = corpus<Number>();
  I lower = std::numeric_limits<I>::min();
  if constexpr (std::numeric_limits<I>::is_signed) {
    lower = static_cast<I>(lower + unsigned(Number_Info<Number>::infinity) +
                           unsigned(Number_Info<Number>::nan));
  }
  std::vector<I> destinations = {I(0), I(1), I(3), lower};
  destinations.push_back(
    static_cast<I>(std::numeric_limits<I>::max() -
                   (std::numeric_limits<I>::is_signed
                      ? unsigned(Number_Info<Number>::infinity)
                      : 2 * unsigned(Number_Info<Number>::infinity) +
                          unsigned(Number_Info<Number>::nan))));
  if constexpr (std::numeric_limits<I>::is_signed) {
    destinations.push_back(I(-1));
    destinations.push_back(I(-3));
  }
  for (I a : values) {
    for (I b : values) {
      for (I d : destinations) {
        for (Operation operation :
             {Operation::AddProduct, Operation::SubtractProduct}) {
          if (!value_case<Number>(operation, d, a, b, true)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename Number>
bool
intermediate_number() {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  if constexpr (!Info::overflow) {
    return true;
  }
  const auto values = corpus<Number>();
  I lower = std::numeric_limits<I>::min(),
    upper = std::numeric_limits<I>::max();
  if constexpr (std::numeric_limits<I>::is_signed) {
    lower =
      static_cast<I>(lower + unsigned(Info::infinity) + unsigned(Info::nan));
    upper = static_cast<I>(upper - unsigned(Info::infinity));
  } else {
    upper = static_cast<I>(upper - 2 * unsigned(Info::infinity) -
                           unsigned(Info::nan));
  }
  std::vector<std::pair<I, I>> pairs = {{upper, I(2)}, {upper, upper}};
  if constexpr (std::numeric_limits<I>::is_signed) {
    pairs.emplace_back(lower, I(2));
    pairs.emplace_back(lower, lower);
  }
  for (const auto& [a, b] : pairs) {
    for (I d : values) {
      for (Operation operation :
           {Operation::AddProduct, Operation::SubtractProduct}) {
        if (!value_case<Number>(operation, d, a, b, false)) {
          return false;
        }
      }
    }
  }
  if constexpr (std::numeric_limits<I>::is_signed) {
    for (I d : {I(1), I(-1), lower, upper}) {
      for (Operation operation :
           {Operation::AddProduct, Operation::SubtractProduct}) {
        if (!value_case<Number>(operation, d, lower, I(-1), false)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename To, typename X, typename Y, typename I>
bool
mixed_case(Operation operation, I d, I a, I b) {
  using Info = Number_Info<To>;
  const mpz_class product(integer(a) * integer(b));
  const mpz_class final = operation == Operation::AddProduct
                            ? mpz_class(integer(d) + product)
                            : mpz_class(integer(d) - product);
  if (!multiplication_pair(a, b)) {
    return true;
  }
  for (Rounding_Dir direction : exact_requests) {
    if (round_not_needed(direction) &&
        (!finite_range<To>(product) || !finite_range<To>(final))) {
      continue;
    }
    To output;
    X first;
    Y second;
    Info::value(output) = d;
    Number_Info<X>::value(first) = a;
    Number_Info<Y>::value(second) = b;
    const Result result = apply(operation, output, first, second, direction);
    if (Number_Info<X>::value(first) != a ||
        Number_Info<Y>::value(second) != b ||
        !answer(output, result, product, final, direction)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename I, bool Infinity, bool Nan>
bool
cross_configuration() {
  using N = Checked_Number<I, Arithmetic_Policy<I, Infinity, Nan>>;
  I lower = std::numeric_limits<I>::min(),
    upper = std::numeric_limits<I>::max();
  if constexpr (std::numeric_limits<I>::is_signed) {
    lower = static_cast<I>(lower + unsigned(Infinity) + unsigned(Nan));
    upper = static_cast<I>(upper - unsigned(Infinity));
  } else {
    upper = static_cast<I>(upper - 2 * unsigned(Infinity) - unsigned(Nan));
  }
  std::vector<std::array<I, 3>> triples = {
    {I(0), I(0), I(0)},  {I(7), I(2), I(3)},    {upper, I(2), I(3)},
    {I(1), upper, I(2)}, {upper, upper, upper}, {I(0), I(200), I(2)}};
  if constexpr (std::numeric_limits<I>::is_signed) {
    triples.back() = {I(0), I(100), I(2)};
    for (std::array<I, 3> triple : {std::array<I, 3>{I(-7), I(-2), I(3)},
                                    {lower, I(2), I(3)},
                                    {I(1), lower, I(-1)},
                                    {I(-1), lower, I(-1)},
                                    {I(0), lower, I(2)}}) {
      triples.push_back(triple);
    }
  }
  for (const auto& triple : triples) {
    const auto [d, a, b] = triple;
    for (Operation operation :
         {Operation::AddProduct, Operation::SubtractProduct}) {
      if (!mixed_case<I, I, I>(operation, d, a, b) ||
          !mixed_case<I, N, I>(operation, d, a, b) ||
          !mixed_case<I, I, N>(operation, d, a, b) ||
          !mixed_case<I, N, N>(operation, d, a, b) ||
          !mixed_case<N, I, I>(operation, d, a, b) ||
          !mixed_case<N, N, I>(operation, d, a, b) ||
          !mixed_case<N, I, N>(operation, d, a, b) ||
          !mixed_case<N, N, N>(operation, d, a, b)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000842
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
  @verifies PPL-SPEC-000842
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

/*! @verifies PPL-SPEC-000842 Checks exact two-step accumulated products,
    final-only range outcomes and aliases using unbounded integer oracles. */
bool
finite_products() {
  return integer_types([]<typename Number>() {
    return exact_number<Number>();
  });
}

/*! @verifies PPL-SPEC-000842 Checks product-overflow signs, final range
    relations, cancellation diagnostics, reserved NaNs and reusable outputs.
 */
bool
intermediate_products() {
  return integer_types([]<typename Number>() {
    return intermediate_number<Number>();
  });
}

/*! @verifies PPL-SPEC-000842 Checks all raw/checked operand positions,
    preserved sources and destination-selected finite intervals. */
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
  \brief Run the nativeintegeraccumulationspec1 contract controls and report
    their outcome.
  @verifies PPL-SPEC-000842
*/
struct Test {
  const char* name;
  bool (*function)();
};

/*!
  @verifies PPL-SPEC-000842
*/
template <typename Number>
bool
cancellation_boundary_type() {
  using Info = Number_Info<Number>;
  using I = typename Info::Type;
  if constexpr (!Info::overflow) {
    return true;
  } else {
    const auto [lower, upper] = bounds<Number>();
    const I x = static_cast<I>(
      std::numeric_limits<I>::max() -
      (std::numeric_limits<I>::is_signed
         ? unsigned(Info::infinity)
         : 2 * unsigned(Info::infinity) + unsigned(Info::nan)));
    std::vector<std::pair<I, I>> factors{{x, x}};
    if constexpr (std::numeric_limits<I>::is_signed) {
      if constexpr (!Info::infinity && !Info::nan) {
        factors.emplace_back(std::numeric_limits<I>::min(), I(-1));
        factors.emplace_back(I(std::numeric_limits<I>::min() / I(2)), I(-2));
      }
    }
    for (const auto [a, b] : factors) {
      const mpz_class product(integer(a) * integer(b));
      if (product <= upper) {
        continue;
      }
      for (I entry : {I(0), I(1)}) {
        for (Rounding_Dir direction :
             {ROUND_DOWN, ROUND_UP, strict(ROUND_DOWN), strict(ROUND_UP),
              ROUND_IGNORE, strict(ROUND_IGNORE)}) {
          Number source1, source2, output;
          Info::value(source1) = a;
          Info::value(source2) = b;
          Info::value(output) = entry;
          const mpz_class expected(integer(entry) - product);
          const Result code =
            sub_mul_assign_r(output, source1, source2, direction);
          if (Info::value(source1) != a || Info::value(source2) != b ||
              !answer(output, code, product, expected, direction)) {
            return false;
          }
        }
      }
      if constexpr (std::numeric_limits<I>::is_signed) {
        Number output;
        Info::value(output) = I(-1);
        const Result code = sub_mul_assign_r(output, a, b, ROUND_UP);
        if (!answer(output, code, product, mpz_class(-1 - product),
                    ROUND_UP)) {
          return false;
        }
      }
    }
    return true;
  }
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename I, bool Infinity, bool Nan>
bool
mixed_negative_product_destination() {
  if constexpr (!std::numeric_limits<I>::is_signed) {
    return true;
  } else {
    using N = Checked_Number<I, Arithmetic_Policy<I, Infinity, Nan>>;
    const I upper =
      static_cast<I>(std::numeric_limits<I>::max() - unsigned(Infinity));
    const Operation operation = Operation::SubtractProduct;
    return mixed_case<I, I, I>(operation, I(-1), upper, upper) &&
           mixed_case<I, N, I>(operation, I(-1), upper, upper) &&
           mixed_case<I, I, N>(operation, I(-1), upper, upper) &&
           mixed_case<I, N, N>(operation, I(-1), upper, upper) &&
           mixed_case<N, I, I>(operation, I(-1), upper, upper) &&
           mixed_case<N, N, I>(operation, I(-1), upper, upper) &&
           mixed_case<N, I, N>(operation, I(-1), upper, upper) &&
           mixed_case<N, N, N>(operation, I(-1), upper, upper);
  }
}

/*!
  @verifies PPL-SPEC-000842
*/
template <typename I>
bool
mixed_negative_product_type() {
  return mixed_negative_product_destination<I, false, false>() &&
         mixed_negative_product_destination<I, true, false>() &&
         mixed_negative_product_destination<I, false, true>() &&
         mixed_negative_product_destination<I, true, true>();
}

/*! @verifies PPL-SPEC-000842 Checks zero-destination cancellation at the
    asymmetric minimum, truthful intermediate reports and reusable results. */
bool
zero_destination_product_ranges() {
  return integer_types([]<typename Number>() {
           return cancellation_boundary_type<Number>();
         }) &&
         mixed_negative_product_type<char>() &&
         mixed_negative_product_type<signed char>() &&
         mixed_negative_product_type<short>() &&
         mixed_negative_product_type<int>() &&
         mixed_negative_product_type<long>() &&
         mixed_negative_product_type<long long>();
}

} // namespace

/*!
  \brief Run the nativeintegeraccumulationspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000842
*/
int
main() {
  const Test tests[] = {
    {"finite_products", finite_products},
    {"intermediate_products", intermediate_products},
    {"mixed_storage_forms", mixed_storage_forms},
    {"zero_destination_product_ranges", zero_destination_product_ranges}};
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
