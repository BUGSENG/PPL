/* Configured coefficient interface tests.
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
#include "Coefficient_defs.hh"
#include "checked_numeric_limits.hh"
#include <array>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#ifdef PPL_THREAD_SAFE
#include <thread>
#endif

using namespace Parma_Polyhedra_Library;

namespace {

// These tests own only the coefficient constant stage. They do not create
// a library Init object or depend on the automatic test-library initializer.
/*!
  @verifies PPL-SPEC-000047
*/
class Coefficient_Constants {
public:
  /*!
    @verifies PPL-SPEC-000047
  */
  Coefficient_Constants() {
    Coefficient_constants_initialize();
  }

  /*! \brief
    Finalize the coefficient constants initialized for this test scope.

    @verifies PPL-SPEC-000047
  */
  ~Coefficient_Constants() {
    Coefficient_constants_finalize();
  }

  /*!
    @verifies PPL-SPEC-000047
  */
  Coefficient_Constants(const Coefficient_Constants&) = delete;
  /*!
    @verifies PPL-SPEC-000047
  */
  Coefficient_Constants&
  operator=(const Coefficient_Constants&) = delete;
};

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
/*! @verifies PPL-SPEC-000041 */
using Raw = typename std::remove_reference<
  decltype(std::declval<Coefficient&>().raw_value())>::type;
#endif

/*!
  @verifies PPL-SPEC-000044
*/
mpz_class
exact_integer(const Coefficient& value) {
#ifdef PPL_GMP_INTEGERS
  return value;
#else
  return mpz_class(std::to_string(value.raw_value()));
#endif
}

/*!
  \brief Support and run the coefficient value and lifetime controls.
  \param value Input value inspected or supplied by this control.
  \param expected Independent expected value or diagnostic result.
  \return Whether the observations agree with the independent expectations.
  @verifies PPL-SPEC-000042
*/
bool
matches(const Coefficient& value, const mpz_class& expected) {
  return exact_integer(value) == expected;
}

/*!
  @verifies PPL-SPEC-000042
*/
bool
order_matches(const Coefficient& left, const Coefficient& right, int order) {
  return (left == right) == (order == 0) && (left != right) == (order != 0) &&
         (left < right) == (order < 0) && (left <= right) == (order <= 0) &&
         (left > right) == (order > 0) && (left >= right) == (order >= 0);
}

/*! @verifies PPL-SPEC-000041 Checks the selected alias, bit width and
    constant-return trait in the configured coefficient profile. */
bool
configured_type_and_traits() {
  static_assert(std::is_same<Coefficient, PPL_COEFFICIENT_TYPE>::value);
  static_assert(std::is_same<decltype(Coefficient_zero()),
                             Coefficient_traits::const_reference>::value);
  static_assert(std::is_same<decltype(Coefficient_one()),
                             Coefficient_traits::const_reference>::value);
#if (defined(PPL_GMP_INTEGERS) + defined(PPL_CHECKED_INTEGERS) +             \
     defined(PPL_NATIVE_INTEGERS)) != 1
#error Exactly one coefficient backend must be selected.
#endif
#ifdef PPL_GMP_INTEGERS
  static_assert(PPL_COEFFICIENT_BITS == 0);
  static_assert(std::is_same<Coefficient, mpz_class>::value);
  static_assert(std::is_same<Coefficient_traits::const_reference,
                             const Coefficient&>::value);
#else
  static_assert(PPL_COEFFICIENT_BITS == 8 || PPL_COEFFICIENT_BITS == 16 ||
                PPL_COEFFICIENT_BITS == 32 || PPL_COEFFICIENT_BITS == 64);
  static_assert(std::numeric_limits<Raw>::is_integer &&
                std::numeric_limits<Raw>::is_signed);
  static_assert(std::numeric_limits<Raw>::digits == PPL_COEFFICIENT_BITS - 1);
#ifdef PPL_CHECKED_INTEGERS
  static_assert(
    std::is_same<
      Coefficient,
      Checked_Number<Raw, Bounded_Integer_Coefficient_Policy>>::value);
#else
  static_assert(
    std::is_same<
      Coefficient,
      Checked_Number<Raw, Checked_Number_Transparent_Policy<Raw>>>::value);
#endif
  using Expected_Return =
    typename std::conditional<PPL_COEFFICIENT_BITS == 64, const Coefficient&,
                              Coefficient>::type;
  static_assert(std::is_same<Coefficient_traits::const_reference,
                             Expected_Return>::value);
  const Coefficient low(std::numeric_limits<Raw>::min());
  const Coefficient high(std::numeric_limits<Raw>::max());
  const mpz_class lower = -(mpz_class(1) << (PPL_COEFFICIENT_BITS - 1));
  const mpz_class upper = -lower - 1;
  if (!matches(low, lower) || !matches(high, upper)) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000042 Checks zero initialization, representable
    integral construction, owned copying and assignment, and comparisons. */
bool
construction_assignment_and_order() {
  const Coefficient zero;
  if (zero != 0) {
    return false;
  }
  const std::array<Coefficient, 9> seven{
    {Coefficient(char(7)), Coefficient(static_cast<signed char>(7)),
     Coefficient(static_cast<unsigned char>(7)), Coefficient(short(7)),
     Coefficient(static_cast<unsigned short>(7)), Coefficient(7),
     Coefficient(7U), Coefficient(7L), Coefficient(7UL)}};
  for (const Coefficient& value : seven) {
    if (value != 7) {
      return false;
    }
  }
  // Plain char is distinct from both signed char and unsigned char.
  // Exercise both directions of the corresponding constructor dispatch,
  // including the same-sign pair selected by -fsigned/unsigned-char.
  using Plain_Char =
    Checked_Number<char, Checked_Number_Transparent_Policy<char>>;
  using Signed_Char =
    Checked_Number<signed char,
                   Checked_Number_Transparent_Policy<signed char>>;
  using Unsigned_Char =
    Checked_Number<unsigned char,
                   Checked_Number_Transparent_Policy<unsigned char>>;
  const Plain_Char from_signed(static_cast<signed char>(7));
  const Plain_Char from_unsigned(static_cast<unsigned char>(7));
  const Signed_Char signed_from_plain(char(7));
  const Unsigned_Char unsigned_from_plain(char(7));
  if (from_signed.raw_value() != 7 || from_unsigned.raw_value() != 7 ||
      signed_from_plain.raw_value() != 7 ||
      unsigned_from_plain.raw_value() != 7) {
    return false;
  }
  const Coefficient negative(-7L);
  Coefficient source(negative);
  const Coefficient copy(source);
  Coefficient assigned(19);
  if (&(assigned = source) != &assigned) {
    return false;
  }
  source = 11;
  if (copy != -7 || assigned != -7 || source != 11) {
    return false;
  }
  assigned = assigned;
  if (assigned != -7) {
    return false;
  }
  Coefficient surviving_copy;
  {
    const Coefficient donor(-19);
    const Coefficient intermediate(donor);
    surviving_copy = intermediate;
  }
  if (surviving_copy != -19) {
    return false;
  }
  constexpr int values[] = {-7, 0, 9};
  for (int x : values) {
    for (int y : values) {
      const Coefficient left(x), right(y);
      if ((left == right) != (x == y) || (left != right) != (x != y) ||
          (left < right) != (x < y) || (left <= right) != (x <= y) ||
          (left > right) != (x > y) || (left >= right) != (x >= y) ||
          (left == y) != (x == y) || (x == right) != (x == y) ||
          (left < y) != (x < y) || (x < right) != (x < y)) {
        return false;
      }
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Coefficient large("340282366920938463463374607431768211507");
  Coefficient preserved;
  {
    Coefficient donor(large);
    preserved = donor;
    donor = 3;
  }
  if (large != preserved ||
      preserved != mpz_class("340282366920938463463374607431768211507")) {
    return false;
  }
  const Coefficient lower(-large);
  if (!order_matches(lower, lower, 0) || !order_matches(lower, large, -1) ||
      !order_matches(large, lower, 1) || !order_matches(large, large, 0) ||
      lower != mpz_class("-340282366920938463463374607431768211507") ||
      large != preserved) {
    return false;
  }
#else
  const Coefficient lower(std::numeric_limits<Raw>::min());
  const Coefficient upper(std::numeric_limits<Raw>::max());
  if (!order_matches(lower, lower, 0) || !order_matches(lower, upper, -1) ||
      !order_matches(upper, lower, 1) || !order_matches(upper, upper, 0) ||
      !matches(lower, -(mpz_class(1) << (PPL_COEFFICIENT_BITS - 1))) ||
      !matches(upper, (mpz_class(1) << (PPL_COEFFICIENT_BITS - 1)) - 1)) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000043 Checks materialized arithmetic results,
    compound-assignment aliasing, and pre/post increment and decrement. */
bool
representable_arithmetic() {
  struct Cell {
    int x;
    int y;
    int sum;
    int difference;
    int product;
  };

  constexpr Cell cells[] = {{0, 0, 0, 0, 0},
                            {3, -4, -1, 7, -12},
                            {-7, -3, -10, -4, 21},
                            {9, 4, 13, 5, 36},
                            {-9, 4, -5, -13, -36}};
  for (const Cell& cell : cells) {
    const Coefficient x(cell.x), y(cell.y);
    const Coefficient sum(x + y), difference(x - y), product(x * y);
    const Coefficient positive(+x), negative(-x);
    if (sum != cell.sum || difference != cell.difference ||
        product != cell.product || positive != cell.x ||
        negative != -cell.x || x != cell.x || y != cell.y) {
      return false;
    }
    Coefficient output(x);
    if (&(output += y) != &output || output != cell.sum) {
      return false;
    }
    output = x;
    if (&(output -= y) != &output || output != cell.difference) {
      return false;
    }
    output = x;
    if (&(output *= y) != &output || output != cell.product) {
      return false;
    }
  }
  Coefficient aliased(7);
  aliased += aliased;
  if (aliased != 14) {
    return false;
  }
  aliased -= aliased;
  if (aliased != 0) {
    return false;
  }
  aliased = -7;
  aliased *= aliased;
  if (aliased != 49) {
    return false;
  }
  Coefficient value(-1);
  if (&(++value) != &value || value != 0) {
    return false;
  }
  const Coefficient before_increment(value++);
  if (before_increment != 0 || value != 1) {
    return false;
  }
  if (&(--value) != &value || value != 0) {
    return false;
  }
  const Coefficient before_decrement(value--);
  if (before_decrement != 0 || value != -1) {
    return false;
  }
  Coefficient donor(-7), other(3);
  const Coefficient saved_sum(donor + other), saved_product(donor * other);
  donor = 19;
  other = 2;
  if (saved_sum != -4 || saved_product != -21) {
    return false;
  }
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const Coefficient low(std::numeric_limits<Raw>::min());
  const Coefficient high(std::numeric_limits<Raw>::max());
  const Coefficient above_low(low + Coefficient(1));
  const Coefficient below_high(high - Coefficient(1));
  const Coefficient restored_low(above_low - Coefficient(1));
  const Coefficient restored_high(below_high + Coefficient(1));
  const Coefficient low_product(low * Coefficient(1));
  const Coefficient high_product(high * Coefficient(1));
  if (restored_low != low || restored_high != high || low_product != low ||
      high_product != high) {
    return false;
  }
#endif
#ifdef PPL_GMP_INTEGERS
  const Coefficient large("340282366920938463463374607431768211507");
  const Coefficient square(large * large);
  if (
    square !=
    mpz_class(
      "115792089237316195423570985008687907887978786091576287312721793965953487211049")) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000044 Checks truncating quotient, signed remainder,
    compound operations and bounded minimum remainder modulo minus one. */
bool
integer_quotients_and_remainders() {
  struct Cell {
    int x;
    int y;
    int quotient;
    int remainder;
  };

  constexpr Cell cells[] = {{7, 3, 2, 1},    {-7, 3, -2, -1}, {7, -3, -2, 1},
                            {-7, -3, 2, -1}, {0, -3, 0, 0},   {1, 3, 0, 1},
                            {-1, 3, 0, -1},  {9, -3, -3, 0},  {7, 1, 7, 0},
                            {7, -1, -7, 0},  {-7, 1, -7, 0},  {-7, -1, 7, 0}};
  for (const Cell& cell : cells) {
    const Coefficient x(cell.x), y(cell.y);
    const Coefficient quotient(x / y), remainder(x % y);
    if (quotient != cell.quotient || remainder != cell.remainder ||
        x != cell.x || y != cell.y ||
        exact_integer(quotient) * exact_integer(y) +
            exact_integer(remainder) !=
          mpz_class(cell.x)) {
      return false;
    }
    Coefficient output(x);
    if (&(output /= y) != &output || output != cell.quotient) {
      return false;
    }
    output = x;
    if (&(output %= y) != &output || output != cell.remainder) {
      return false;
    }
  }
  Coefficient aliased(-7);
  aliased /= aliased;
  if (aliased != 1) {
    return false;
  }
  aliased = -7;
  aliased %= aliased;
  if (aliased != 0) {
    return false;
  }
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const Coefficient low(std::numeric_limits<Raw>::min());
  const Coefficient quotient(low / Coefficient(2));
  const mpz_class expected = -(mpz_class(1) << (PPL_COEFFICIENT_BITS - 2));
  const Coefficient remainder(low % Coefficient(-1));
  Coefficient compound(low);
  compound %= Coefficient(-1);
  if (!matches(quotient, expected) || remainder != 0 || compound != 0) {
    return false;
  }
#else
  const Coefficient large("340282366920938463463374607431768211507");
  const Coefficient quotient(large / Coefficient(17));
  const Coefficient remainder(large % Coefficient(17));
  if (quotient != mpz_class("20016609818878733144904388672456953618") ||
      remainder != 1) {
    return false;
  }
#endif
  return true;
}

#ifdef PPL_CHECKED_INTEGERS
/*! @verifies PPL-SPEC-000045 */
template <typename Action>
bool
overflow_then_reassign(const Action& action) {
  Coefficient output(17);
  bool caught = false;
  try {
    action(output);
  } catch (const std::overflow_error&) {
    caught = true;
  }
  if (!caught) {
    return false;
  }
  // A failed arithmetic payload is unspecified. Establish a new value
  // before examining or using the same destination again.
  output = 7;
  output += Coefficient(2);
  return output == 9 && Coefficient_zero() == 0 && Coefficient_one() == 1;
}

/*! @verifies PPL-SPEC-000045 Checks checked coefficient overflow diagnosis,
    destination reuse and result-handler dispatch for normal, overflow and
    NaN-class results. */
bool
checked_overflow_and_result_handling() {
  const Coefficient low(std::numeric_limits<Raw>::min());
  const Coefficient high(std::numeric_limits<Raw>::max());
  const mpz_class upper = mpz_class(1) << (PPL_COEFFICIENT_BITS - 1);
  const mpz_class lower = -upper - 1;
  if (!overflow_then_reassign([&](Coefficient& x) {
        x = high;
        x += 1;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = low;
        x += -1;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = low;
        x -= 1;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = high;
        x -= -1;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = high;
        x *= 2;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = low;
        x *= 2;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = -low;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = low;
        x /= -1;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = high;
        ++x;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = low;
        --x;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = high;
        x++;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = low;
        x--;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = upper;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = lower;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        const Coefficient out_of_range(upper);
        x = out_of_range;
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        const Coefficient out_of_range(lower);
        x = out_of_range;
      })) {
    return false;
  }
  for (Result result : {V_EQ, V_LT, V_GT, V_LE, V_GE, V_NE, V_LGE}) {
    Bounded_Integer_Coefficient_Policy::handle_result(result);
  }
  for (Result result :
       {V_LT_INF, V_GT_SUP, V_EQ_MINUS_INFINITY, V_GT_MINUS_INFINITY,
        V_EQ_PLUS_INFINITY, V_LT_PLUS_INFINITY, V_UNKNOWN_NEG_OVERFLOW,
        V_UNKNOWN_POS_OVERFLOW}) {
    bool caught = false;
    try {
      Bounded_Integer_Coefficient_Policy::handle_result(result);
    } catch (const std::overflow_error&) {
      caught = true;
    }
    if (!caught) {
      return false;
    }
  }
  for (Result result : {V_NAN, V_CVT_STR_UNK}) {
    bool caught = false;
    try {
      Bounded_Integer_Coefficient_Policy::handle_result(result);
    } catch (const std::domain_error&) {
      caught = true;
    }
    if (!caught) {
      return false;
    }
  }
  return true;
}
#endif

/*! @verifies PPL-SPEC-000048 Checks exact multiplication and truncating
    division by powers of two, aliasing, source preservation and valid
    bounded endpoints; checked profiles also diagnose out-of-range results. */
bool
binary_scaling() {
  struct Cell {
    int value;
    unsigned exponent;
    int expected;
  };

  constexpr Cell products[] = {{0, 0, 0},     {0, 6, 0},   {33, 0, 33},
                               {-33, 0, -33}, {3, 1, 6},   {-3, 1, -6},
                               {1, 6, 64},    {-1, 6, -64}};
  for (const Cell& cell : products) {
    const Coefficient source(cell.value);
    Coefficient result(19), in_place(source);
    mul_2exp_assign(result, source, cell.exponent);
    mul_2exp_assign(in_place, in_place, cell.exponent);
    if (result != cell.expected || in_place != cell.expected ||
        source != cell.value) {
      return false;
    }
  }
  constexpr Cell quotients[] = {{0, 0, 0},     {0, 6, 0},    {33, 0, 33},
                                {-33, 0, -33}, {33, 1, 16},  {-33, 1, -16},
                                {33, 5, 1},    {-33, 5, -1}, {33, 6, 0},
                                {-33, 6, 0},   {32, 5, 1},   {-32, 5, -1}};
  for (const Cell& cell : quotients) {
    const Coefficient source(cell.value);
    Coefficient result(19), in_place(source);
    div_2exp_assign(result, source, cell.exponent);
    div_2exp_assign(in_place, in_place, cell.exponent);
    if (result != cell.expected || in_place != cell.expected ||
        source != cell.value) {
      return false;
    }
  }
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const unsigned exponent = PPL_COEFFICIENT_BITS - 1;
  const Coefficient minus_one(-1);
  const Coefficient low(std::numeric_limits<Raw>::min());
  const Coefficient high(std::numeric_limits<Raw>::max());
  Coefficient result(19), in_place(-1);
  mul_2exp_assign(result, minus_one, exponent);
  mul_2exp_assign(in_place, in_place, exponent);
  if (result != low || in_place != low || minus_one != -1) {
    return false;
  }
  div_2exp_assign(result, low, exponent);
  div_2exp_assign(in_place, in_place, exponent);
  if (result != -1 || in_place != -1) {
    return false;
  }
  div_2exp_assign(result, high, exponent);
  if (result != 0) {
    return false;
  }
  const Coefficient zero;
  mul_2exp_assign(result, zero, exponent);
  if (result != 0 || zero != 0) {
    return false;
  }
  const std::array<unsigned, 3> large_exponents{
    {PPL_COEFFICIENT_BITS, PPL_COEFFICIENT_BITS + 1,
     std::numeric_limits<unsigned>::max()}};
  const std::array<Coefficient, 5> dividends{
    {low, high, zero, Coefficient(-1), Coefficient(1)}};
  for (unsigned large_exponent : large_exponents) {
    for (const Coefficient& dividend : dividends) {
      const Coefficient snapshot(dividend);
      Coefficient replaced(dividend);
      div_2exp_assign(result, dividend, large_exponent);
      div_2exp_assign(replaced, replaced, large_exponent);
      if (result != 0 || replaced != 0 || dividend != snapshot) {
        return false;
      }
    }
#ifdef PPL_CHECKED_INTEGERS
    // Checked multiplication diagnoses exponents beyond the width before
    // any native shift. Zero remains representable at every exponent.
    mul_2exp_assign(result, zero, large_exponent);
    if (result != 0 || zero != 0 ||
        !overflow_then_reassign([&](Coefficient& x) {
          mul_2exp_assign(x, Coefficient(1), large_exponent);
        }) ||
        !overflow_then_reassign([&](Coefficient& x) {
          x = -1;
          mul_2exp_assign(x, x, large_exponent);
        })) {
      return false;
    }
#endif
  }
#ifdef PPL_CHECKED_INTEGERS
  if (!overflow_then_reassign([&](Coefficient& x) {
        mul_2exp_assign(x, high, 1);
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        x = high;
        mul_2exp_assign(x, x, 1);
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        mul_2exp_assign(x, Coefficient(1), exponent);
      }) ||
      !overflow_then_reassign([&](Coefficient& x) {
        mul_2exp_assign(x, Coefficient(-2), exponent);
      })) {
    return false;
  }
#endif
#else
  const Coefficient one(1);
  Coefficient result;
  mul_2exp_assign(result, one, 128);
  if (result != mpz_class("340282366920938463463374607431768211456") ||
      one != 1) {
    return false;
  }
  result += 51;
  div_2exp_assign(result, result, 64);
  if (result != mpz_class("18446744073709551616")) {
    return false;
  }
  result = -1;
  div_2exp_assign(result, result, 128);
  if (result != 0) {
    return false;
  }
  const Coefficient large("340282366920938463463374607431768211507");
  div_2exp_assign(result, large, std::numeric_limits<unsigned>::max());
  if (result != 0 ||
      large != mpz_class("340282366920938463463374607431768211507")) {
    return false;
  }
  result = -large;
  div_2exp_assign(result, result, std::numeric_limits<unsigned>::max());
  if (result != 0) {
    return false;
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-000046
*/
template <typename Number>
const Coefficient*
constant_address(Number&& number) {
  if constexpr (std::is_lvalue_reference<Number&&>::value) {
    return &number;
  } else {
    return nullptr;
  }
}

/*! @verifies PPL-SPEC-000046 Checks constant values, stable references
    where provided, copy independence and initialized worker-thread use. */
bool
constant_values_and_lifetimes() {
  Coefficient_traits::const_reference zero = Coefficient_zero();
  Coefficient_traits::const_reference one = Coefficient_one();
  const Coefficient* const zero_address =
    constant_address(Coefficient_zero());
  const Coefficient* const one_address = constant_address(Coefficient_one());
  for (unsigned i = 0; i != 8; ++i) {
    Coefficient changed_zero(zero), changed_one(one);
    changed_zero += 7;
    changed_one -= 3;
    if (changed_zero != 7 || changed_one != -2 || zero != 0 || one != 1 ||
        Coefficient_zero() != 0 || Coefficient_one() != 1 ||
        constant_address(Coefficient_zero()) != zero_address ||
        constant_address(Coefficient_one()) != one_address) {
      return false;
    }
  }
#ifdef PPL_THREAD_SAFE
  for (unsigned i = 0; i != 2; ++i) {
    bool succeeded = false;
    std::thread worker([&] {
      try {
        const Coefficient_Constants constants;
        Coefficient_traits::const_reference worker_zero = Coefficient_zero();
        Coefficient_traits::const_reference worker_one = Coefficient_one();
        const Coefficient* const worker_zero_address =
          constant_address(Coefficient_zero());
        const Coefficient* const worker_one_address =
          constant_address(Coefficient_one());
        Coefficient copy(worker_one);
        copy += 6;
        succeeded =
          worker_zero == 0 && worker_one == 1 && copy == 7 &&
          (!zero_address || worker_zero_address != zero_address) &&
          (!one_address || worker_one_address != one_address) &&
          worker_zero_address == constant_address(Coefficient_zero()) &&
          worker_one_address == constant_address(Coefficient_one());
      } catch (...) {
        succeeded = false;
      }
    });
    worker.join();
    if (!succeeded || zero != 0 || one != 1) {
      return false;
    }
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000047 Checks usable coefficient constants after
    repeated balanced initialization and finalization of their owning stage.
 */
bool
balanced_constant_stages() {
  for (unsigned cycle = 0; cycle != 3; ++cycle) {
    const Coefficient_Constants constants;
    const Coefficient zero(Coefficient_zero()), one(Coefficient_one());
    Coefficient value(19);
    value *= one;
    value += zero;
    if (zero != 0 || one != 1 || value != 19) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Support and run the coefficient value and lifetime controls.
  @verifies PPL-SPEC-000043
  @verifies PPL-SPEC-000044
  @verifies PPL-SPEC-000048
*/
struct Test {
  const char* name;
  bool (*function)();
  bool needs_constants;
};

} // namespace

/*!
  \brief Support and run the coefficient value and lifetime controls.
  \return Independent sign, classification or size selected by this reference
    model.
  @verifies PPL-SPEC-000043
  @verifies PPL-SPEC-000044
  @verifies PPL-SPEC-000048
*/
int
main() {
  const Test tests[] = {
    {"configured_type_and_traits", configured_type_and_traits, true},
    {"construction_assignment_and_order", construction_assignment_and_order,
     true},
    {"representable_arithmetic", representable_arithmetic, true},
    {"integer_quotients_and_remainders", integer_quotients_and_remainders,
     true},
#ifdef PPL_CHECKED_INTEGERS
    {"checked_overflow_and_result_handling",
     checked_overflow_and_result_handling, true},
#endif
    {"binary_scaling", binary_scaling, true},
    {"constant_values_and_lifetimes", constant_values_and_lifetimes, true},
    {"balanced_constant_stages", balanced_constant_stages, false}};
  bool all_succeeded = true;
  for (const Test& test : tests) {
    bool succeeded = false;
    try {
      if (test.needs_constants) {
        const Coefficient_Constants constants;
        succeeded = test.function();
      } else {
        succeeded = test.function();
      }
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    } catch (...) {
      std::cerr << test.name << ": unexpected exception\n";
    }
    if (!succeeded) {
      std::cerr << test.name << ": failed\n";
      all_succeeded = false;
    }
  }
  return all_succeeded ? 0 : 1;
}
