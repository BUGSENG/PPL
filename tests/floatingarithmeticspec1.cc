/* Finite native floating-point binary arithmetic tests.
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
#include "floatingtestoracle.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000484
*/
class Environment_Guard {
public:
  /*!
    @verifies PPL-SPEC-000484
  */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /*! \brief
    Restore the complete floating environment if saving it succeeded.

    @verifies PPL-SPEC-000484
  */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*!
    @verifies PPL-SPEC-000484
  */
  bool
  valid() const {
    return held;
  }

private:
  std::fenv_t saved;
  bool held;
};

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
const std::array<Rounding_Dir, 4> bound_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F>
mpq_class
exact_native(F source) {
  if (source == F(0)) {
    return mpq_class(0);
  }
  const bool negative = source < 0;
  int exponent;
  F mantissa = std::frexp(negative ? -source : source, &exponent);
  const int precision = std::numeric_limits<F>::digits;
  mpz_class significand(0);
  for (int bit = 0; bit != precision; ++bit) {
    mantissa *= F(2);
    significand <<= 1;
    if (mantissa >= F(1)) {
      ++significand;
      mantissa -= F(1);
    }
  }
  if (negative) {
    significand = -significand;
  }
  mpq_class value;
  const int power = exponent - precision;
  if (power >= 0) {
    value.get_num() = significand << power;
    value.get_den() = 1;
  } else {
    value.get_num() = significand;
    value.get_den() = mpz_class(1) << -power;
  }
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename Number, typename Raw>
void
put(Number& output, Raw source) {
  Native_Checked_To_Wrapper<Number>::raw_value(output) = source;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename Number>
auto
stored(const Number& source) {
  return Native_Checked_From_Wrapper<Number>::raw_value(source);
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename Number, typename Raw>
bool
preserved(const Number& source, Raw entry) {
  if constexpr (std::is_floating_point<Raw>::value) {
    return stored(source) == entry &&
           std::signbit(stored(source)) == std::signbit(entry);
  } else {
    return stored(source) == entry;
  }
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
bool
inexact_information_available() {
  return fpu_check_inexact() != -1;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F>
bool
above(const F value, const mpq_class& source) {
  return std::isinf(value) ? !std::signbit(value)
                           : exact_native(value) > source;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F>
bool
below(const F value, const mpq_class& source) {
  return std::isinf(value) ? std::signbit(value)
                           : exact_native(value) < source;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F>
bool
rounded_value(F output, const mpq_class& source, Rounding_Dir direction,
              int hardware, bool source_negative) {
  if (!std::isfinite(output)) {
    return false;
  }
  const mpq_class result(exact_native(output));
  if (output == F(0) && std::signbit(output) != source_negative) {
    return false;
  }
  if (result == source) {
    return true;
  }
  int mode = round_down(direction) ? FE_DOWNWARD
             : round_up(direction) ? FE_UPWARD
                                   : hardware;
  if (mode == FE_TOWARDZERO) {
    mode = source < 0 ? FE_UPWARD : FE_DOWNWARD;
  }
  const F infinity = std::numeric_limits<F>::infinity();
  if (mode == FE_DOWNWARD) {
    return result < source &&
           above(Floating_Test_Oracle::neighbor(output, infinity), source);
  }
  if (mode == FE_UPWARD) {
    return result > source &&
           below(Floating_Test_Oracle::neighbor(output, -infinity), source);
  }
  const F neighbor = Floating_Test_Oracle::neighbor(
    output, result < source ? infinity : -infinity);
  if (std::isinf(neighbor)) {
    const int power = std::numeric_limits<F>::max_exponent -
                      std::numeric_limits<F>::digits - 1;
    mpq_class half_spacing;
    if (power >= 0) {
      half_spacing = mpz_class(1) << power;
    } else {
      half_spacing.get_num() = 1;
      half_spacing.get_den() = mpz_class(1) << -power;
    }
    const mpq_class magnitude(source < 0 ? -source : source);
    return magnitude <
           exact_native(std::numeric_limits<F>::max()) + half_spacing;
  }
  const mpq_class other(exact_native(neighbor));
  const mpq_class distance(result < source ? source - result
                                           : result - source);
  const mpq_class other_distance(other < source ? source - other
                                                : other - source);
  if (distance != other_distance) {
    return distance < other_distance;
  }
  const mpq_class gap(other < result ? result - other : other - result);
  const mpq_class parity(result / gap);
  return parity.get_den() == 1 && parity.get_num() % 2 == 0;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
Result
status_for(Rounding_Dir direction, bool exact, bool uniform_exact,
           bool inexact_available) {
  if (uniform_exact) {
    return V_EQ;
  }
  if (round_not_needed(direction)) {
#ifdef NDEBUG
    return V_LGE;
#else
    return V_EQ;
#endif
  }
  if (round_strict_relation(direction) && inexact_available) {
    if (exact) {
      return V_EQ;
    }
    return round_down(direction) ? V_GT : round_up(direction) ? V_LT : V_NE;
  }
  return round_down(direction) ? V_GE : round_up(direction) ? V_LE : V_LGE;
}

/*!
  @verifies PPL-SPEC-000484
*/
template <typename F>
struct Pair {
  F left;
  F right;
};

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F>
std::vector<Pair<F>>
pairs() {
  const F denorm = std::numeric_limits<F>::denorm_min();
  const F normal = std::numeric_limits<F>::min();
  const F maximum = std::numeric_limits<F>::max();
  const F half_ulp = std::ldexp(F(1), -std::numeric_limits<F>::digits);
  return {{F(0), F(0)},
          {F(-0.0), F(0)},
          {F(0), F(-0.0)},
          {F(-0.0), F(-0.0)},
          {F(0), F(1)},
          {F(-0.0), F(1)},
          {F(0), F(-1)},
          {F(-0.0), F(-1)},
          {F(1), F(1)},
          {F(1), F(-1)},
          {F(-1), F(1)},
          {F(-1), F(-1)},
          {F(1), F(2)},
          {F(1), F(3)},
          {F(-1), F(3)},
          {F(1), F(-3)},
          {F(1.5), F(0.5)},
          {F(-1.5), F(0.5)},
          {Floating_Test_Oracle::neighbor(F(1), F(2)),
           Floating_Test_Oracle::neighbor(F(1), F(0))},
          {F(1), half_ulp},
          {F(1), 3 * half_ulp},
          {F(-1), -half_ulp},
          {F(-1), -3 * half_ulp},
          {normal, F(0.5)},
          {-normal, F(0.5)},
          {denorm, F(0.5)},
          {-denorm, F(0.5)},
          {denorm, denorm},
          {-denorm, denorm},
          {normal, denorm},
          {-normal, denorm},
          {maximum, maximum},
          {maximum, -maximum},
          {maximum, F(2)},
          {-maximum, F(2)},
          {maximum, F(0.5)},
          {-maximum, F(0.5)},
          {maximum, normal},
          {-maximum, normal},
          {normal, maximum},
          {-normal, maximum},
          {denorm, normal},
          {-denorm, normal}};
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
mpq_class
arithmetic_oracle(const mpq_class& left, const mpq_class& right,
                  unsigned operation) {
  switch (operation) {
  case 0:
    return mpq_class(left + right);
  case 1:
    return mpq_class(left - right);
  case 2:
    return mpq_class(left * right);
  default:
    return mpq_class(left / right);
  }
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename To, typename Left, typename Right>
Result
arithmetic(unsigned operation, To& output, const Left& left,
           const Right& right, Rounding_Dir direction) {
  switch (operation) {
  case 0:
    return add_assign_r(output, left, right, direction);
  case 1:
    return sub_assign_r(output, left, right, direction);
  case 2:
    return mul_assign_r(output, left, right, direction);
  default:
    return div_assign_r(output, left, right, direction);
  }
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F>
bool
zero_sign(const Pair<F>& source, const mpq_class& exact, unsigned operation,
          Rounding_Dir direction, int hardware) {
  if (operation >= 2) {
    return std::signbit(source.left) != std::signbit(source.right);
  }
  if (exact != 0) {
    return exact < 0;
  }
  const bool left_sign = std::signbit(source.left);
  const bool right_sign = std::signbit(source.right) != (operation == 1);
  if (source.left == 0 && source.right == 0 && left_sign == right_sign) {
    return left_sign;
  }
  const int evaluation = round_down(direction) ? FE_DOWNWARD
                         : round_up(direction) ? FE_UPWARD
                                               : hardware;
  return evaluation == FE_DOWNWARD;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename Number, typename F>
bool
arithmetic_result(const Number& output, const mpq_class& exact,
                  const Pair<F>& source, unsigned operation,
                  Rounding_Dir direction, int hardware, Result status,
                  bool information) {
  const F value = stored(output);
  return rounded_value(
           value, exact, direction, hardware,
           zero_sign(source, exact, operation, direction, hardware)) &&
         status == status_for(direction, exact_native(value) == exact, false,
                              information) &&
         result_representable(status) && std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename To, typename Left, typename Right, typename F>
bool
arithmetic_forms(const Pair<F>& source_values, unsigned operation,
                 Rounding_Dir direction) {
  const mpq_class exact(arithmetic_oracle(exact_native(source_values.left),
                                          exact_native(source_values.right),
                                          operation));
  Left left;
  Right right;
  To output;
  put(left, source_values.left);
  put(right, source_values.right);
  put(output, F(7));
  const int hardware = std::fegetround();
  const bool information = inexact_information_available();
  const Result status = arithmetic(operation, output, left, right, direction);
  if (!arithmetic_result(output, exact, source_values, operation, direction,
                         hardware, status, information) ||
      !preserved(left, source_values.left) ||
      !preserved(right, source_values.right)) {
    return false;
  }
  if constexpr (std::is_same<To, Left>::value) {
    To alias;
    put(alias, source_values.left);
    const Result aliased =
      arithmetic(operation, alias, alias, right, direction);
    if (!arithmetic_result(alias, exact, source_values, operation, direction,
                           hardware, aliased, information) ||
        !preserved(right, source_values.right)) {
      return false;
    }
  }
  if constexpr (std::is_same<To, Right>::value) {
    To alias;
    put(alias, source_values.right);
    const Result aliased =
      arithmetic(operation, alias, left, alias, direction);
    if (!arithmetic_result(alias, exact, source_values, operation, direction,
                           hardware, aliased, information) ||
        !preserved(left, source_values.left)) {
      return false;
    }
  }
  if constexpr (std::is_same<To, Left>::value &&
                std::is_same<To, Right>::value) {
    if (source_values.left == source_values.right &&
        std::signbit(source_values.left) ==
          std::signbit(source_values.right)) {
      To alias;
      put(alias, source_values.left);
      const Result aliased =
        arithmetic(operation, alias, alias, alias, direction);
      if (!arithmetic_result(alias, exact, source_values, operation,
                             direction, hardware, aliased, information)) {
        return false;
      }
    }
  }
  if constexpr (Is_Checked<To>::value && !Is_Checked<Left>::value) {
    To alias;
    put(alias, source_values.left);
    const Result aliased =
      arithmetic(operation, alias, alias.raw_value(), right, direction);
    if (!arithmetic_result(alias, exact, source_values, operation, direction,
                           hardware, aliased, information)) {
      return false;
    }
  }
  if constexpr (Is_Checked<To>::value && !Is_Checked<Right>::value) {
    To alias;
    put(alias, source_values.right);
    const Result aliased =
      arithmetic(operation, alias, left, alias.raw_value(), direction);
    if (!arithmetic_result(alias, exact, source_values, operation, direction,
                           hardware, aliased, information)) {
      return false;
    }
  }
  if constexpr (!Is_Checked<To>::value && Is_Checked<Left>::value) {
    Left alias;
    put(alias, source_values.left);
    const Result aliased =
      arithmetic(operation, alias.raw_value(), alias, right, direction);
    if (!arithmetic_result(alias, exact, source_values, operation, direction,
                           hardware, aliased, information)) {
      return false;
    }
  }
  if constexpr (!Is_Checked<To>::value && Is_Checked<Right>::value) {
    Right alias;
    put(alias, source_values.right);
    const Result aliased =
      arithmetic(operation, alias.raw_value(), left, alias, direction);
    if (!arithmetic_result(alias, exact, source_values, operation, direction,
                           hardware, aliased, information)) {
      return false;
    }
  }
  put(output, F(13));
  return preserved(left, source_values.left) &&
         preserved(right, source_values.right) &&
         std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F, typename Function>
bool
both_forms(Function function) {
  return function.template operator()<F>() &&
         function.template
         operator()<Checked_Number<F, Check_Overflow_Policy<F>>>();
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F, typename Function>
bool
all_forms(Function function) {
  return both_forms<F>([&]<typename To>() {
    return both_forms<F>([&]<typename Left>() {
      return both_forms<F>([&]<typename Right>() {
        return function.template operator()<To, Left, Right>();
      });
    });
  });
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F>
bool
finite_operation(unsigned operation) {
  const mpq_class maximum(exact_native(std::numeric_limits<F>::max()));
  const int hardware = std::fegetround();
  for (const Pair<F>& source : pairs<F>()) {
    if (operation == 3 && source.right == 0) {
      continue;
    }
    const mpq_class exact(arithmetic_oracle(
      exact_native(source.left), exact_native(source.right), operation));
    if (exact > maximum || exact < -maximum) {
      continue;
    }
    if (!all_forms<F>([&]<typename To, typename Left, typename Right>() {
          if (!arithmetic_forms<To, Left, Right>(source, operation,
                                                 ROUND_IGNORE)) {
            return false;
          }
          if (hardware != FE_UPWARD) {
            return true;
          }
          if (!arithmetic_forms<To, Left, Right>(
                source, operation, ROUND_IGNORE | ROUND_STRICT_RELATION)) {
            return false;
          }
          for (Rounding_Dir direction : bound_directions) {
            if (!arithmetic_forms<To, Left, Right>(source, operation,
                                                   direction)) {
              return false;
            }
          }
          return true;
        })) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename F>
bool
range_operations() {
  const F maximum = std::numeric_limits<F>::max();
  const F normal = std::numeric_limits<F>::min();
  const F quarter_ulp =
    std::ldexp(F(1), std::numeric_limits<F>::max_exponent -
                       std::numeric_limits<F>::digits - 2);
  const Pair<F> sources[] = {{maximum, maximum},
                             {maximum, -maximum},
                             {maximum, F(2)},
                             {maximum, normal}};
  const int hardware = std::fegetround();
  for (unsigned operation = 0; operation != 4; ++operation) {
    for (bool negative : {false, true}) {
      Pair<F> source(sources[operation]);
      if (negative) {
        source.left = -source.left;
        if (operation < 2) {
          source.right = -source.right;
        }
      }
      if (!all_forms<F>([&]<typename To, typename Left, typename Right>() {
            if (hardware == FE_UPWARD) {
              const Rounding_Dir inward = negative ? ROUND_UP : ROUND_DOWN;
              if (!arithmetic_forms<To, Left, Right>(source, operation,
                                                     inward) ||
                  !arithmetic_forms<To, Left, Right>(
                    source, operation, inward | ROUND_STRICT_RELATION)) {
                return false;
              }
            }
            if (hardware == FE_TOWARDZERO) {
              return arithmetic_forms<To, Left, Right>(source, operation,
                                                       ROUND_IGNORE);
            }
            return true;
          })) {
        return false;
      }
    }
  }
  if (hardware == FE_TONEAREST) {
    for (bool negative : {false, true}) {
      const Pair<F> source{negative ? -maximum : maximum,
                           negative ? -quarter_ulp : quarter_ulp};
      if (!all_forms<F>([&]<typename To, typename Left, typename Right>() {
            return arithmetic_forms<To, Left, Right>(source, 0, ROUND_IGNORE);
          })) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename Function>
bool
all_formats(Function function) {
#if PPL_SUPPORTED_FLOAT
  if (!function.template operator()<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!function.template operator()<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!function.template operator()<long double>()) {
    return false;
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename Function>
bool
all_modes(Function function) {
  const Environment_Guard saved;
  if (!saved.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    if (!all_formats(function) || std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000481 Checks exact dyadic sum/difference oracles,
    cancellation, signed zeros, tight bounds, statuses and storage aliases.
    @verifies PPL-SPEC-000484 Checks directed/delegated rounding and state. */
bool
addition_and_subtraction() {
  return all_modes([]<typename F>() {
    return finite_operation<F>(0) && finite_operation<F>(1);
  });
}

/*! @verifies PPL-SPEC-000482 Checks exact rational product oracles, signed
    underflow zeros, precision loss, tight bounds and source/destination
   aliases.
    @verifies PPL-SPEC-000484 Checks directed/delegated rounding and state. */
bool
multiplication() {
  return all_modes([]<typename F>() {
    return finite_operation<F>(2);
  });
}

/*! @verifies PPL-SPEC-000483 Checks exact and nondyadic quotient oracles,
    signs, subnormal/zero transitions, tight bounds, statuses and aliases.
    @verifies PPL-SPEC-000484 Checks directed/delegated rounding and state. */
bool
division() {
  return all_modes([]<typename F>() {
    return finite_operation<F>(3);
  });
}

/*! @verifies PPL-SPEC-000484 Checks finite inward overflow endpoints and
    representability, plus finite delegated range-threshold results. */
bool
finite_range_results() {
  return all_modes([]<typename F>() {
    return range_operations<F>();
  });
}

/*!
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
template <typename To, typename Left, typename Right, typename F>
bool
classified_overflow_arithmetic(unsigned operation, bool negative,
                               Rounding_Dir direction) {
  const F maximum = std::numeric_limits<F>::max();
  const F x = negative ? -maximum : maximum;
  const F y = operation < 2    ? (operation == 0 ? x : -x)
              : operation == 2 ? F(2)
                               : F(0.5);
  const mpq_class exact(
    arithmetic_oracle(exact_native(x), exact_native(y), operation));
  if ((exact < 0 ? -exact : exact) <= exact_native(maximum)) {
    return false;
  }
  Left left;
  Right right;
  To output;
  put(left, x);
  put(right, y);
  put(output, F(7));
  const bool information = inexact_information_available();
  const bool infinite =
    negative ? round_down(direction) : !round_down(direction);
  Result relation = round_strict_relation(direction) && information
                      ? round_down(direction) ? V_GT
                        : round_up(direction) ? V_LT
                                              : V_NE
                    : round_down(direction) ? V_GE
                    : round_up(direction)   ? V_LE
                                            : V_LGE;
  const Result expected =
    relation |
    static_cast<Result>(
      infinite ? negative ? VC_MINUS_INFINITY : VC_PLUS_INFINITY : VC_NORMAL);
  const auto correct = [&](const auto& value, Result status) {
    const F actual = stored(value);
    return status == expected && result_representable(status) &&
           (infinite ? std::isinf(actual) && std::signbit(actual) == negative
                     : actual == x);
  };
  if (!correct(output,
               arithmetic(operation, output, left, right, direction)) ||
      !preserved(left, x) || !preserved(right, y)) {
    return false;
  }
  if constexpr (std::is_same<To, Left>::value) {
    To alias;
    put(alias, x);
    if (!correct(alias,
                 arithmetic(operation, alias, alias, right, direction)) ||
        !preserved(right, y)) {
      return false;
    }
  }
  if constexpr (std::is_same<To, Right>::value) {
    To alias;
    put(alias, y);
    if (!correct(alias,
                 arithmetic(operation, alias, left, alias, direction)) ||
        !preserved(left, x)) {
      return false;
    }
  }
  put(output, F(7));
  return stored(output) == F(7);
}

/*! @verifies PPL-SPEC-000484 Checks actual signed infinity classes and finite
    inward endpoints for every binary operation, source form and receiver
   alias. */
bool
actual_classes_of_native_binary_range_results() {
  const Environment_Guard saved;
  if (!saved.valid() || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_formats([]<typename F>() {
           return all_forms<F>(
             []<typename To, typename Left, typename Right>() {
               for (unsigned operation = 0; operation != 4; ++operation) {
                 for (bool negative : {false, true}) {
                   for (Rounding_Dir direction :
                        {ROUND_DOWN, ROUND_UP, ROUND_IGNORE,
                         ROUND_DOWN | ROUND_STRICT_RELATION,
                         ROUND_UP | ROUND_STRICT_RELATION,
                         ROUND_IGNORE | ROUND_STRICT_RELATION}) {
                     if (!classified_overflow_arithmetic<To, Left, Right, F>(
                           operation, negative, direction)) {
                       return false;
                     }
                   }
                 }
               }
               return true;
             });
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*! @verifies PPL-SPEC-000484 Checks strict and release-lazy exact binary
    results under their exact finite precondition, without FPU flag
   dependence, while preserving every operand and its selected native value.
 */
bool
strict_no_rounding_native_binary_results() {
  const Environment_Guard saved;
  if (!saved.valid() || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_formats([]<typename F>() {
           return all_forms<F>(
             []<typename To, typename Left, typename Right>() {
               Left left;
               Right right;
               To output;
               put(left, F(2));
               put(right, F(2));
               for (unsigned operation = 0; operation != 4; ++operation) {
                 put(output, F(7));
                 const mpq_class exact(
                   arithmetic_oracle(mpq_class(2), mpq_class(2), operation));
                 if (arithmetic(operation, output, left, right,
                                ROUND_NOT_NEEDED | ROUND_STRICT_RELATION) !=
                       V_EQ ||
                     exact_native(stored(output)) != exact ||
                     !preserved(left, F(2)) || !preserved(right, F(2))) {
                   return false;
                 }
#ifdef NDEBUG
                 put(output, F(7));
                 if (arithmetic(operation, output, left, right,
                                ROUND_NOT_NEEDED) != V_LGE ||
                     exact_native(stored(output)) != exact ||
                     !preserved(left, F(2)) || !preserved(right, F(2)))
                   return false;
#endif
               }
               return true;
             });
         }) &&
         std::fegetround() == FE_UPWARD;
}

#endif

/*!
  \brief Run the floatingarithmeticspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the floatingarithmeticspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000481
  @verifies PPL-SPEC-000482
  @verifies PPL-SPEC-000483
  @verifies PPL-SPEC-000484
*/
int
main() {
#if !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&                         \
  !PPL_SUPPORTED_LONG_DOUBLE
  std::cout << "Native floating-point arithmetic is not configured.\n";
  return 77;
#else
  fpu_initialize_control_functions();
  const Test tests[] = {
    {"addition_and_subtraction", addition_and_subtraction},
    {"multiplication", multiplication},
    {"division", division},
    {"finite_range_results", finite_range_results},

    {"actual_classes_of_native_binary_range_results",
     actual_classes_of_native_binary_range_results},
    {"strict_no_rounding_native_binary_results",
     strict_no_rounding_native_binary_results},
  };
  bool all_succeeded = true;
  for (const Test& test : tests) {
    bool succeeded = false;
    try {
      succeeded = test.function();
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
#endif
}
