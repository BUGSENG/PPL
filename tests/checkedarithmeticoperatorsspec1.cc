/* Checked scalar arithmetic operator and handler dispatch tests.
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
#include <array>
#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  \brief Run the selected checked-scalar contract controls.
  \param direction Rounding request passed to the numerical operation.
  \return Rounding request with strict relation checking enabled.
  @verifies PPL-SPEC-000124
*/
constexpr Rounding_Dir
strict(Rounding_Dir direction) {
  return static_cast<Rounding_Dir>(
    static_cast<unsigned>(direction) |
    static_cast<unsigned>(ROUND_STRICT_RELATION));
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
enum class Operation {
  Add,
  Subtract,
  Multiply,
  Divide,
  Remainder
};
/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
const std::array<Operation, 5> operations = {
  Operation::Add, Operation::Subtract, Operation::Multiply, Operation::Divide,
  Operation::Remainder};

/*!
  @verifies PPL-SPEC-001195
*/
struct Handler_Error : std::runtime_error {
  /*!
    @verifies PPL-SPEC-001195
  */
  Handler_Error() : std::runtime_error("arithmetic handler rejected result") {
  }
};

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
template <typename T>
struct No_Handler_Policy : Check_Overflow_Policy<T> {
  static constexpr bool convertible = false;
};

/*!
  @verifies PPL-SPEC-001195
*/
template <typename T, Rounding_Dir Direction>
struct Operator_Policy : No_Handler_Policy<T> {
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = strict(Direction);
  static inline std::vector<Result> results;
  static inline unsigned throw_at = 0;

  /*!
    @verifies PPL-SPEC-001195
  */
  static void
  reset(unsigned failing_call = 0) {
    results.clear();
    throw_at = failing_call;
  }

  /*!
    @verifies PPL-SPEC-001195
  */
  static void
  handle_result(Result result) {
    results.push_back(result);
    if (throw_at == results.size()) {
      throw Handler_Error();
    }
  }
};

/*!
  @verifies PPL-SPEC-000905
*/
template <typename T, Rounding_Dir Direction>
struct Mixed_Policy : Operator_Policy<T, Direction> {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR =
    strict(Direction == ROUND_DOWN ? ROUND_UP : ROUND_DOWN);
};

template <typename T>
constexpr bool integral_storage =
  std::is_integral_v<T> || std::is_same_v<T, mpz_class>;

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
template <typename T>
bool
equal_small(const T& value, const mpq_class& expected) {
  if constexpr (std::is_same_v<T, mpq_class>) {
    return value == expected;
  } else if constexpr (std::is_same_v<T, mpz_class>) {
    return expected.get_den() == 1 && value == expected.get_num();
  } else if constexpr (std::is_integral_v<T>) {
    return expected.get_den() == 1 &&
           value == static_cast<T>(expected.get_num().get_si());
  } else {
    return value == static_cast<T>(expected.get_d());
  }
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
  @verifies PPL-SPEC-001195
*/
template <typename T>
bool
result_matches(Result actual, Result exact, Rounding_Dir direction) {
  if constexpr (std::is_floating_point_v<T>) {
    if (fpu_check_inexact() < 0 && exact == V_EQ) {
      return actual == V_EQ ||
             actual == (direction == ROUND_UP ? V_LE : V_GE);
    }
  }
  return actual == exact;
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
template <typename T>
std::pair<mpq_class, Result>
expected(Operation op, const mpq_class& x, const mpq_class& y,
         Rounding_Dir direction) {
  mpq_class value;
  switch (op) {
  case Operation::Add:
    value = x + y;
    break;
  case Operation::Subtract:
    value = x - y;
    break;
  case Operation::Multiply:
    value = x * y;
    break;
  case Operation::Divide:
    value = x / y;
    break;
  case Operation::Remainder: {
    const mpq_class quotient(x / y);
    mpz_class truncated;
    mpz_tdiv_q(truncated.get_mpz_t(), quotient.get_num_mpz_t(),
               quotient.get_den_mpz_t());
    value = x - mpq_class(truncated) * y;
    break;
  }
  }
  Result relation = V_EQ;
  if constexpr (integral_storage<T>) {
    if (value.get_den() != 1) {
      mpz_class rounded;
      if (direction == ROUND_UP) {
        mpz_cdiv_q(rounded.get_mpz_t(), value.get_num_mpz_t(),
                   value.get_den_mpz_t());
      } else {
        mpz_fdiv_q(rounded.get_mpz_t(), value.get_num_mpz_t(),
                   value.get_den_mpz_t());
      }
      value = rounded;
      relation = direction == ROUND_UP ? V_LT : V_GT;
    }
  }
  return {value, relation};
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
template <typename N, typename Y>
N&
compound(Operation op, N& x, const Y& y) {
  switch (op) {
  case Operation::Add:
    return x += y;
  case Operation::Subtract:
    return x -= y;
  case Operation::Multiply:
    return x *= y;
  case Operation::Divide:
    return x /= y;
  case Operation::Remainder:
    return x %= y;
  }
  throw std::logic_error("unknown compound operation");
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
template <typename N>
N
binary(Operation op, const N& x, const N& y) {
  static_assert(std::is_same_v<decltype(x + y), N>);
  static_assert(std::is_same_v<decltype(x - y), N>);
  static_assert(std::is_same_v<decltype(x * y), N>);
  static_assert(std::is_same_v<decltype(x / y), N>);
  static_assert(std::is_same_v<decltype(x % y), N>);
  switch (op) {
  case Operation::Add:
    return x + y;
  case Operation::Subtract:
    return x - y;
  case Operation::Multiply:
    return x * y;
  case Operation::Divide:
    return x / y;
  case Operation::Remainder:
    return x % y;
  }
  throw std::logic_error("unknown binary operation");
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
template <typename N, typename S>
N
mixed_binary(Operation op, const N& x, const S& y, bool native_left) {
  static_assert(std::is_same_v<decltype(x + y), N>);
  static_assert(std::is_same_v<decltype(y + x), N>);
  switch (op) {
  case Operation::Add:
    return native_left ? y + x : x + y;
  case Operation::Subtract:
    return native_left ? y - x : x - y;
  case Operation::Multiply:
    return native_left ? y * x : x * y;
  case Operation::Divide:
    return native_left ? y / x : x / y;
  case Operation::Remainder:
    return native_left ? y % x : x % y;
  }
  throw std::logic_error("unknown mixed operation");
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
*/
template <typename T, Rounding_Dir Direction>
bool
same_storage_type() {
  using P = Operator_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  using Other = Checked_Number<T, No_Handler_Policy<T>>;
  N x, y;
  Other other;
  y.raw_value() = T(2);
  other.raw_value() = T(2);
  for (Operation op : operations) {
    const auto answer = expected<T>(op, 7, 2, Direction);
    for (unsigned form = 0; form != 3; ++form) {
      x.raw_value() = T(7);
      P::reset();
      N* reference = form == 0   ? &compound(op, x, y.raw_value())
                     : form == 1 ? &compound(op, x, y)
                                 : &compound(op, x, other);
      if (reference != &x || P::results.size() != 1 ||
          !result_matches<T>(P::results[0], answer.second, Direction) ||
          !equal_small(x.raw_value(), answer.first) ||
          y.raw_value() != T(2) || other.raw_value() != T(2)) {
        return false;
      }
      x.raw_value() = T(7);
      P::reset(1);
      bool caught = false;
      try {
        if (form == 0) {
          compound(op, x, y.raw_value());
        } else if (form == 1) {
          compound(op, x, y);
        } else {
          compound(op, x, other);
        }
      } catch (const Handler_Error&) {
        caught = true;
      }
      if (!caught || P::results.size() != 1 ||
          !result_matches<T>(P::results[0], answer.second, Direction) ||
          y.raw_value() != T(2) || other.raw_value() != T(2)) {
        return false;
      }
      x.raw_value() = T(7);
      if (x.raw_value() != T(7)) {
        return false;
      }
    }
    const auto alias_answer = expected<T>(op, 7, 7, Direction);
    for (bool raw_alias : {false, true}) {
      x.raw_value() = T(7);
      P::reset();
      N& reference =
        raw_alias ? compound(op, x, x.raw_value()) : compound(op, x, x);
      if (&reference != &x || P::results.size() != 1 ||
          !result_matches<T>(P::results[0], alias_answer.second, Direction) ||
          !equal_small(x.raw_value(), alias_answer.first)) {
        return false;
      }
    }
    x.raw_value() = T(7);
    P::reset();
    N result = binary(op, x, y);
    if (P::results.size() != 1 ||
        !result_matches<T>(P::results[0], answer.second, Direction) ||
        !equal_small(result.raw_value(), answer.first) ||
        x.raw_value() != T(7) || y.raw_value() != T(2)) {
      return false;
    }
    result.raw_value() = T(19);
    if (x.raw_value() != T(7) || y.raw_value() != T(2)) {
      return false;
    }
    P::reset();
    result = binary(op, x, x);
    if (P::results.size() != 1 ||
        !result_matches<T>(P::results[0], alias_answer.second, Direction) ||
        !equal_small(result.raw_value(), alias_answer.first) ||
        x.raw_value() != T(7)) {
      return false;
    }
    P::reset(1);
    bool caught = false;
    try {
      [[maybe_unused]] const N failed = binary(op, x, y);
    } catch (const Handler_Error&) {
      caught = true;
    }
    if (!caught || P::results.size() != 1 || x.raw_value() != T(7) ||
        y.raw_value() != T(2)) {
      return false;
    }
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000905
*/
template <typename T, Rounding_Dir Direction>
bool
mixed_type() {
  using P = Mixed_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  using S =
    std::conditional_t<std::is_same_v<T, mpq_class>, mpz_class, mpq_class>;
  using Checked_Source = Checked_Number<S, No_Handler_Policy<S>>;
  const S source = [] {
    if constexpr (std::is_same_v<S, mpq_class>) {
      return S(7, 2);
    } else {
      return S(2);
    }
  }();
  Checked_Source checked_source;
  checked_source.raw_value() = source;
  const mpq_class input =
    std::is_same_v<S, mpq_class> ? mpq_class(7, 2) : mpq_class(2);
  mpq_class converted = input;
  Result conversion = V_EQ;
  if constexpr (integral_storage<T>) {
    if (input.get_den() != 1) {
      converted = Direction == ROUND_DOWN ? 4 : 3;
      conversion = Direction == ROUND_DOWN ? V_LT : V_GT;
    }
  }
  for (Operation op : operations) {
    const auto answer = expected<T>(op, 7, converted, Direction);
    for (bool checked : {false, true}) {
      N x;
      x.raw_value() = T(7);
      P::reset();
      N& reference =
        checked ? compound(op, x, checked_source) : compound(op, x, source);
      if (&reference != &x || P::results.size() != 2 ||
          !result_matches<T>(P::results[0], conversion,
                             Direction == ROUND_DOWN ? ROUND_UP
                                                     : ROUND_DOWN) ||
          !result_matches<T>(P::results[1], answer.second, Direction) ||
          !equal_small(x.raw_value(), answer.first) ||
          checked_source.raw_value() != source) {
        return false;
      }
      for (unsigned failure : {1U, 2U}) {
        x.raw_value() = T(7);
        P::reset(failure);
        bool caught = false;
        try {
          if (checked) {
            compound(op, x, checked_source);
          } else {
            compound(op, x, source);
          }
        } catch (const Handler_Error&) {
          caught = true;
        }
        if (!caught || P::results.size() != failure ||
            checked_source.raw_value() != source ||
            (failure == 1 && x.raw_value() != T(7))) {
          return false;
        }
        x.raw_value() = T(7);
        if (x.raw_value() != T(7)) {
          return false;
        }
      }
    }
    for (bool left : {false, true}) {
      N x;
      x.raw_value() = left ? T(1) : T(7);
      P::reset();
      const auto wanted =
        expected<T>(op, left ? converted : mpq_class(7),
                    left ? mpq_class(1) : converted, Direction);
      N result = mixed_binary(op, x, source, left);
      if (P::results.size() != 2 ||
          !result_matches<T>(P::results[0], conversion,
                             Direction == ROUND_DOWN ? ROUND_UP
                                                     : ROUND_DOWN) ||
          !result_matches<T>(P::results[1], wanted.second, Direction) ||
          !equal_small(result.raw_value(), wanted.first) ||
          x.raw_value() != (left ? T(1) : T(7))) {
        return false;
      }
      result.raw_value() = T(19);
      if (checked_source.raw_value() != source) {
        return false;
      }
      for (unsigned failure : {1U, 2U}) {
        P::reset(failure);
        bool caught = false;
        try {
          [[maybe_unused]] const N failed = mixed_binary(op, x, source, left);
        } catch (const Handler_Error&) {
          caught = true;
        }
        if (!caught || P::results.size() != failure ||
            x.raw_value() != (left ? T(1) : T(7))) {
          return false;
        }
      }
    }
    // A raw same-storage free operand still takes the conversion path.
    for (bool left : {false, true}) {
      N x;
      x.raw_value() = left ? T(2) : T(7);
      const T y(left ? 7 : 2);
      P::reset();
      const N result = mixed_binary(op, x, y, left);
      const auto wanted = expected<T>(op, 7, 2, Direction);
      if (P::results.size() != 2 ||
          !result_matches<T>(P::results[0], V_EQ,
                             Direction == ROUND_DOWN ? ROUND_UP
                                                     : ROUND_DOWN) ||
          !result_matches<T>(P::results[1], wanted.second, Direction) ||
          !equal_small(result.raw_value(), wanted.first) ||
          x.raw_value() != (left ? T(2) : T(7)) ||
          y != (left ? T(7) : T(2))) {
        return false;
      }
    }
    for (bool left : {false, true}) {
      N x;
      x.raw_value() = T(7);
      P::reset();
      N result = mixed_binary(op, x, x.raw_value(), left);
      const auto wanted = expected<T>(op, 7, 7, Direction);
      if (P::results.size() != 2 ||
          !result_matches<T>(P::results[0], V_EQ,
                             Direction == ROUND_DOWN ? ROUND_UP
                                                     : ROUND_DOWN) ||
          !result_matches<T>(P::results[1], wanted.second, Direction) ||
          !equal_small(result.raw_value(), wanted.first) ||
          x.raw_value() != T(7)) {
        return false;
      }
      result.raw_value() = T(19);
      if (x.raw_value() != T(7)) {
        return false;
      }
    }
  }
  P::reset();
  return checked_source.raw_value() == source;
}

/*!
  @verifies PPL-SPEC-000906
*/
template <typename T, Rounding_Dir Direction>
bool
unary_type() {
  using P = Operator_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  using Pure = Checked_Number<T, No_Handler_Policy<T>>;
  Pure source;
  source.raw_value() = T(7);
  static_assert(std::is_same_v<decltype(+source), Pure>);
  Pure copied = +source;
  if (copied.raw_value() != T(7)) {
    return false;
  }
  copied.raw_value() = T(19);
  if (source.raw_value() != T(7)) {
    return false;
  }
  N x;
  x.raw_value() = T(7);
  if constexpr (std::numeric_limits<T>::is_signed || !std::is_integral_v<T>) {
    P::reset();
    const N negative = -x;
    if (P::results.size() != 1 ||
        !result_matches<T>(P::results[0], V_EQ, Direction) ||
        negative.raw_value() != T(-7) || x.raw_value() != T(7)) {
      return false;
    }
    P::reset(1);
    bool caught = false;
    try {
      [[maybe_unused]] const N failed = -x;
    } catch (const Handler_Error&) {
      caught = true;
    }
    if (!caught || P::results.size() != 1 || x.raw_value() != T(7)) {
      return false;
    }
  } else {
    x.raw_value() = T(0);
    P::reset();
    const N negative = -x;
    if (P::results.size() != 1 || P::results[0] != V_EQ ||
        negative.raw_value() != T(0)) {
      return false;
    }
  }
  if constexpr (std::is_floating_point_v<T>) {
    for (bool negative_zero : {false, true}) {
      const T zero = std::copysign(T(0), negative_zero ? T(-1) : T(1));
      source.raw_value() = zero;
      const Pure positive = +source;
      if (positive.raw_value() != T(0) ||
          std::signbit(positive.raw_value()) != negative_zero ||
          std::signbit(source.raw_value()) != negative_zero) {
        return false;
      }
      x.raw_value() = zero;
      P::reset();
      const N negative = -x;
      if (P::results != std::vector<Result>{V_EQ} ||
          negative.raw_value() != T(0) ||
          std::signbit(negative.raw_value()) == negative_zero ||
          std::signbit(x.raw_value()) != negative_zero) {
        return false;
      }
    }
  }
  for (bool increment : {false, true}) {
    x.raw_value() = T(7);
    P::reset();
    N& reference = increment ? ++x : --x;
    if (&reference != &x || x.raw_value() != (increment ? T(8) : T(6)) ||
        P::results.size() != 1 ||
        !result_matches<T>(P::results[0], V_EQ, Direction)) {
      return false;
    }
    x.raw_value() = T(7);
    P::reset(1);
    bool caught = false;
    try {
      if (increment) {
        ++x;
      } else {
        --x;
      }
    } catch (const Handler_Error&) {
      caught = true;
    }
    if (!caught || P::results.size() != 1) {
      return false;
    }
    x.raw_value() = T(7);
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
template <typename T>
bool
storage_type() {
  return same_storage_type<T, ROUND_UP>() &&
         same_storage_type<T, ROUND_DOWN>() && mixed_type<T, ROUND_UP>() &&
         mixed_type<T, ROUND_DOWN>() && unary_type<T, ROUND_UP>() &&
         unary_type<T, ROUND_DOWN>();
}

/*! @verifies PPL-SPEC-000903
    @verifies PPL-SPEC-000904
    @verifies PPL-SPEC-000905
    @verifies PPL-SPEC-000906 Checks all native integer widths, operation
    defaults, missing constructor capabilities, conversions, aliases,
    handler ordering/exceptions, value ownership and reference identity. */
bool
native_operators() {
  return storage_type<char>() && storage_type<signed char>() &&
         storage_type<unsigned char>() && storage_type<short>() &&
         storage_type<unsigned short>() && storage_type<int>() &&
         storage_type<unsigned int>() && storage_type<long>() &&
         storage_type<unsigned long>() && storage_type<long long>() &&
         storage_type<unsigned long long>();
}

/*! @verifies PPL-SPEC-000903
    @verifies PPL-SPEC-000904
    @verifies PPL-SPEC-000905
    @verifies PPL-SPEC-000906 Checks unbounded integer and canonical rational
    arithmetic, inexact integer division, conversion order and policy
    exceptions without a coefficient initialization stage. */
bool
gmp_operators() {
  return storage_type<mpz_class>() && storage_type<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000906
*/
template <typename I>
bool
range_type() {
  using Down = Operator_Policy<I, ROUND_DOWN>;
  using Up = Operator_Policy<I, ROUND_UP>;
  Checked_Number<I, Down> high;
  high.raw_value() = std::numeric_limits<I>::max();
  Down::reset();
  I one(1);
  Checked_Number<I, Down>& href = (high += one);
  if (&href != &high || Down::results != std::vector<Result>{V_GT_SUP} ||
      high.raw_value() != std::numeric_limits<I>::max()) {
    return false;
  }
  Checked_Number<I, Up> low;
  low.raw_value() = std::numeric_limits<I>::min();
  Up::reset();
  Checked_Number<I, Up>& lref = (low -= one);
  if (&lref != &low || Up::results != std::vector<Result>{V_LT_INF} ||
      low.raw_value() != std::numeric_limits<I>::min()) {
    return false;
  }
  high.raw_value() = std::numeric_limits<I>::max();
  Down::reset();
  if (&(++high) != &high || Down::results != std::vector<Result>{V_GT_SUP} ||
      high.raw_value() != std::numeric_limits<I>::max()) {
    return false;
  }
  low.raw_value() = std::numeric_limits<I>::min();
  Up::reset();
  if (&(--low) != &low || Up::results != std::vector<Result>{V_LT_INF} ||
      low.raw_value() != std::numeric_limits<I>::min()) {
    return false;
  }
  Checked_Number<I, Up> negated;
  negated.raw_value() = std::numeric_limits<I>::min();
  if constexpr (!std::numeric_limits<I>::is_signed) {
    negated.raw_value() = I(1);
  }
  Up::reset();
  const auto result = -negated;
  if constexpr (std::numeric_limits<I>::is_signed) {
    // Upward positive overflow has no represented finite endpoint.
    if (Up::results !=
        std::vector<Result>{V_LT_PLUS_INFINITY | V_UNREPRESENTABLE}) {
      return false;
    }
  } else if (Up::results != std::vector<Result>{V_LT_INF} ||
             result.raw_value() != I(0)) {
    return false;
  }
  negated.raw_value() = I(7);
  return negated.raw_value() == I(7);
}

/*! @verifies PPL-SPEC-000903
    @verifies PPL-SPEC-000906 Checks finite-range callback delivery and
    inward boundary payloads without inspecting unsupported payloads. */
bool
range_outcomes() {
  return range_type<char>() && range_type<signed char>() &&
         range_type<unsigned char>() && range_type<short>() &&
         range_type<unsigned short>() && range_type<int>() &&
         range_type<unsigned int>() && range_type<long>() &&
         range_type<unsigned long>() && range_type<long long>() &&
         range_type<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
*/
template <typename F>
bool
floating_direction_type() {
  const F half_ulp = std::ldexp(F(1), -std::numeric_limits<F>::digits);
  using Up = Operator_Policy<F, ROUND_UP>;
  using Down = Operator_Policy<F, ROUND_DOWN>;
  Checked_Number<F, Up> up;
  up.raw_value() = F(1);
  Up::reset();
  up += half_ulp;
  const F successor =
    std::nextafter(F(1), std::numeric_limits<F>::infinity());
  const bool unknown = fpu_check_inexact() < 0;
  if (up.raw_value() != successor || Up::results.size() != 1 ||
      Up::results[0] != (unknown ? V_LE : V_LT)) {
    return false;
  }
  Checked_Number<F, Down> down;
  down.raw_value() = F(1);
  Down::reset();
  down += half_ulp;
  if (down.raw_value() != F(1) || Down::results.size() != 1 ||
      Down::results[0] != (unknown ? V_GE : V_GT)) {
    return false;
  }
  using Mixed = Mixed_Policy<F, ROUND_DOWN>;
  Checked_Number<F, Mixed> mixed;
  mixed.raw_value() = F(2);
  mpz_class power(1);
  mpz_mul_2exp(power.get_mpz_t(), power.get_mpz_t(),
               std::numeric_limits<F>::digits);
  const mpq_class input(power + 1, power);
  Mixed::reset();
  mixed += input;
  return mixed.raw_value() == F(3) && Mixed::results.size() == 2 &&
         Mixed::results[0] == V_LT &&
         Mixed::results[1] == (unknown ? V_GE : V_GT) &&
         input == mpq_class(power + 1, power);
}

/*! @verifies PPL-SPEC-000903
    @verifies PPL-SPEC-000904
    @verifies PPL-SPEC-000905
    @verifies PPL-SPEC-000906 Checks supported native formats, independent
    constructor/operator directions and strict inexact handler delivery
    with the required upward hardware mode. */
bool
floating_operators() {
  bool passed = true;
#if PPL_SUPPORTED_FLOAT
  passed =
    storage_type<float>() && floating_direction_type<float>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed =
    storage_type<double>() && floating_direction_type<double>() && passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = storage_type<long double>() &&
           floating_direction_type<long double>() && passed;
#endif
  return passed;
}

/*!
  @verifies PPL-SPEC-001195
*/
template <typename T, Rounding_Dir Direction>
bool
postfix_snapshot_type() {
  using P = Operator_Policy<T, Direction>;
  using N = Checked_Number<T, P>;
  static_assert(std::is_same_v<decltype(std::declval<N&>()++), N>);
  static_assert(std::is_same_v<decltype(std::declval<N&>()--), N>);
  for (bool decrement : {false, true}) {
    N receiver;
    receiver.raw_value() = T(7);
    P::reset();
    N entry = decrement ? receiver-- : receiver++;
    if (entry.raw_value() != T(7) ||
        receiver.raw_value() != T(decrement ? 6 : 8) ||
        P::results.size() != 1 ||
        !result_matches<T>(P::results[0], V_EQ, Direction)) {
      return false;
    }
    entry.raw_value() = T(19);
    if (receiver.raw_value() != T(decrement ? 6 : 8)) {
      return false;
    }
    receiver.raw_value() = T(23);
    if (entry.raw_value() != T(19)) {
      return false;
    }
    P::reset(1);
    bool caught = false;
    try {
      [[maybe_unused]] N failed = decrement ? receiver-- : receiver++;
    } catch (const Handler_Error&) {
      caught = true;
    }
    if (!caught || P::results.size() != 1) {
      return false;
    }
    // Failed arithmetic receivers are explicitly replaced before observation.
    receiver.raw_value() = T(7);
    P::reset();
    N recovered = decrement ? receiver-- : receiver++;
    if (recovered.raw_value() != T(7) ||
        receiver.raw_value() != T(decrement ? 6 : 8) ||
        P::results.size() != 1) {
      return false;
    }
  }
  N retained;
  {
    N receiver;
    receiver.raw_value() = T(7);
    P::reset();
    retained = receiver++;
    if (P::results.size() != 1) {
      return false;
    }
  }
  if (retained.raw_value() != T(7)) {
    return false;
  }
  if constexpr (std::is_floating_point_v<T>) {
    N zero;
    zero.raw_value() = T(-0.0);
    P::reset();
    const N old = zero++;
    if (old.raw_value() != T(0) || !std::signbit(old.raw_value()) ||
        zero.raw_value() != T(1) || P::results.size() != 1) {
      return false;
    }
  }
  if constexpr (std::is_same_v<T, mpz_class> ||
                std::is_same_v<T, mpq_class>) {
    mpz_class large(1);
    large <<= 257;
    large += 3;
    const T before = [&] {
      if constexpr (std::is_same_v<T, mpz_class>) {
        return T(large);
      } else {
        return T(large, 17);
      }
    }();
    N receiver;
    receiver.raw_value() = before;
    P::reset();
    N old = receiver++;
    if (old.raw_value() != before || receiver.raw_value() != before + 1 ||
        P::results.size() != 1) {
      return false;
    }
    receiver.raw_value() = T(0);
    if (old.raw_value() != before) {
      return false;
    }
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-001195
*/
template <typename I>
bool
postfix_range_type() {
  using P = Operator_Policy<I, ROUND_UP>;
  using N = Checked_Number<I, P>;
  for (bool decrement : {false, true}) {
    const I boundary = decrement ? std::numeric_limits<I>::min()
                                 : std::numeric_limits<I>::max();
    N receiver;
    receiver.raw_value() = boundary;
    P::reset();
    const N old = decrement ? receiver-- : receiver++;
    if (old.raw_value() != boundary || P::results.size() != 1 ||
        !result_overflow(P::results[0])) {
      return false;
    }
    // Handler acceptance does not make an unsupported payload inspectable.
    receiver.raw_value() = I(7);
    if (receiver.raw_value() != I(7)) {
      return false;
    }
  }
  P::reset();
  return true;
}

/*!
  @verifies PPL-SPEC-001195
*/
template <typename T>
bool
postfix_exact_storage_type() {
  return postfix_snapshot_type<T, ROUND_UP>() &&
         postfix_snapshot_type<T, ROUND_DOWN>();
}

/*! @verifies PPL-SPEC-001195 Checks owned entry values, operator-only policy
    dispatch, handler failures and valid reuse across exact scalar families.
 */
bool
postfix_exact_snapshots() {
  return postfix_exact_storage_type<char>() &&
         postfix_exact_storage_type<signed char>() &&
         postfix_exact_storage_type<unsigned char>() &&
         postfix_exact_storage_type<short>() &&
         postfix_exact_storage_type<unsigned short>() &&
         postfix_exact_storage_type<int>() &&
         postfix_exact_storage_type<unsigned int>() &&
         postfix_exact_storage_type<long>() &&
         postfix_exact_storage_type<unsigned long>() &&
         postfix_exact_storage_type<long long>() &&
         postfix_exact_storage_type<unsigned long long>() &&
         postfix_exact_storage_type<mpz_class>() &&
         postfix_exact_storage_type<mpq_class>() &&
         postfix_range_type<int>() && postfix_range_type<unsigned char>();
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*! @verifies PPL-SPEC-001195 Checks native postfix entry snapshots, signed
    zero, one arithmetic callback and failure reuse with upward hardware mode.
 */
bool
postfix_floating_snapshots() {
  bool good = true;
#if PPL_SUPPORTED_FLOAT
  good = postfix_exact_storage_type<float>() && good;
#endif
#if PPL_SUPPORTED_DOUBLE
  good = postfix_exact_storage_type<double>() && good;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  good = postfix_exact_storage_type<long double>() && good;
#endif
  return good;
}
#endif
/*!
  \brief Run the selected checked-scalar contract controls.
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
  @verifies PPL-SPEC-001195
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the selected checked-scalar contract controls.
  \return Independent sign, classification or size selected by this reference
    model.
  @verifies PPL-SPEC-000903
  @verifies PPL-SPEC-000904
  @verifies PPL-SPEC-000905
  @verifies PPL-SPEC-000906
  @verifies PPL-SPEC-001195
*/
int
main() {
  const int original = std::fegetround();
  bool passed = true;
  const Test integral[] = {
    {"native_operators", native_operators},
    {"gmp_operators", gmp_operators},
    {"range_outcomes", range_outcomes},
    {"postfix_exact_snapshots", postfix_exact_snapshots}};
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    for (const Test& test : integral) {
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
  if (std::fesetround(FE_UPWARD) != 0) {
    return 1;
  }
  if (!floating_operators() || std::fegetround() != FE_UPWARD) {
    std::cerr << "floating_operators failed\n";
    passed = false;
  }
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  if (!postfix_floating_snapshots() || std::fegetround() != FE_UPWARD) {
    std::cerr << "postfix_floating_snapshots failed\n";
    passed = false;
  }
#endif
  if (std::fesetround(original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
