/* Finite native floating-point integer quotient and residue tests.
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
#include <climits>
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <type_traits>
#include <vector>

#if PPL_CAN_CONTROL_FPU && defined(__i386__) && defined(__GNUC__)
#ifdef PPL_FPMATH_MAY_USE_SSE
namespace Parma_Polyhedra_Library {

extern PPL_TLS bool have_sse_unit;
} // namespace Parma_Polyhedra_Library
#endif // defined(PPL_FPMATH_MAY_USE_SSE)
#endif // PPL_CAN_CONTROL_FPU && defined(__i386__) && defined(__GNUC__)

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
class Environment_Guard {
public:
  /*! \brief
    Save the floating environment and record whether feholdexcept succeeded.

    @verifies PPL-SPEC-000506
    @verifies PPL-SPEC-000507
    @verifies PPL-SPEC-000508
    @verifies PPL-SPEC-000509
  */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /* @verifies PPL-SPEC-000506
     @verifies PPL-SPEC-000507
     @verifies PPL-SPEC-000508
     @verifies PPL-SPEC-000509 */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*! \brief
    Check whether this fixture successfully saved the floating environment.

    \return
    True exactly when feholdexcept succeeded during construction.

    @verifies PPL-SPEC-000506
    @verifies PPL-SPEC-000507
    @verifies PPL-SPEC-000508
    @verifies PPL-SPEC-000509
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
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
struct Floating_Control_State {
  int mode;
  unsigned x87;
  unsigned mxcsr;
};

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
Floating_Control_State
floating_control_state() {
  Floating_Control_State result{std::fegetround(), 0, 0};
  // On IA-32 fegetround can miss MXCSR-only changes.  Exception status flags
  // remain unspecified: compare the x87 control word and MXCSR control bits.
#if PPL_CAN_CONTROL_FPU && defined(__i386__) && defined(__GNUC__)
  result.x87 = fpu_get_control();
#ifdef PPL_FPMATH_MAY_USE_SSE
  if (have_sse_unit) {
    result.mxcsr = sse_get_control() & ~0x3fU;
  }
#endif // defined(PPL_FPMATH_MAY_USE_SSE)
#endif // PPL_CAN_CONTROL_FPU && defined(__i386__) && defined(__GNUC__)
  return result;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
same_control(const Floating_Control_State& before) {
  const Floating_Control_State after(floating_control_state());
  return before.mode == after.mode && before.x87 == after.x87 &&
         before.mxcsr == after.mxcsr;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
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
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename Number, typename Raw>
void
put(Number& output, Raw source) {
  Native_Checked_To_Wrapper<Number>::raw_value(output) = source;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename Number>
auto
stored(const Number& source) {
  return Native_Checked_From_Wrapper<Number>::raw_value(source);
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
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
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
bool
inexact_information_available() {
  return fpu_check_inexact() != -1;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename F>
bool
above(const F value, const mpq_class& source) {
  return std::isinf(value) ? !std::signbit(value)
                           : exact_native(value) > source;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename F>
bool
below(const F value, const mpq_class& source) {
  return std::isinf(value) ? std::signbit(value)
                           : exact_native(value) < source;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename F>
bool
rounded_value(F output, const mpq_class& source, Rounding_Dir direction,
              int hardware, bool source_negative) {
  if (!std::isfinite(output)) {
    if (!std::isinf(output)) {
      return false;
    }
    const mpq_class maximum(exact_native(std::numeric_limits<F>::max()));
    return (source > maximum && !std::signbit(output) &&
            (round_up(direction) || round_ignore(direction))) ||
           (source < -maximum && std::signbit(output) &&
            (round_down(direction) || round_ignore(direction)));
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
  @verifies PPL-SPEC-000506
*/
template <typename F>
struct Pair {
  F left;
  F right;
};

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
mpz_class
truncated(const mpq_class& value) {
  mpz_class magnitude(value.get_num() < 0 ? -value.get_num()
                                          : value.get_num());
  magnitude /= value.get_den();
  return value < 0 ? -magnitude : magnitude;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
mpq_class
binary_oracle(const mpq_class& left, const mpq_class& right,
              unsigned operation) {
  const mpz_class quotient(truncated(mpq_class(left / right)));
  return operation == 0 ? mpq_class(quotient)
                        : mpq_class(left - quotient * right);
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename To, typename Left, typename Right>
Result
binary(unsigned operation, To& output, const Left& left, const Right& right,
       Rounding_Dir direction) {
  return operation == 0 ? idiv_assign_r(output, left, right, direction)
                        : rem_assign_r(output, left, right, direction);
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename F>
bool
integer_representable(const mpq_class& integer) {
  if (integer == 0) {
    return true;
  }
  if (integer.get_den() != 1) {
    return false;
  }
  const mpz_class magnitude(integer < 0 ? -integer.get_num()
                                        : integer.get_num());
  return magnitude <= exact_native(std::numeric_limits<F>::max()) &&
         mpz_sizeinbase(magnitude.get_mpz_t(), 2) -
             mpz_scan1(magnitude.get_mpz_t(), 0) <=
           static_cast<unsigned>(std::numeric_limits<F>::digits);
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename Number, typename F>
bool
binary_result(const Number& output, const mpq_class& exact,
              const Pair<F>& source, unsigned operation,
              Rounding_Dir direction, int hardware, Result status) {
  const F value = stored(output);
  const bool negative =
    operation == 0 ? std::signbit(source.left) != std::signbit(source.right)
                   : std::signbit(source.left);
  if (!rounded_value(value, exact, direction,
                     operation == 0 && round_ignore(direction) ? FE_TOWARDZERO
                                                               : hardware,
                     negative)) {
    return false;
  }
  if (std::isinf(value)) {
    return status == (std::signbit(value) ? V_GT_MINUS_INFINITY
                                          : V_LT_PLUS_INFINITY) &&
           std::fegetround() == hardware;
  }
  const mpq_class actual(exact_native(value));
  Result expected = actual == exact ? V_EQ : actual < exact ? V_GT : V_LT;
  const mpq_class maximum(exact_native(std::numeric_limits<F>::max()));
  if (exact > maximum) {
    expected = V_GT_SUP;
  } else if (exact < -maximum) {
    expected = V_LT_INF;
  }
  return status == expected && result_representable(status) &&
         std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename To, typename Left, typename Right, typename F>
bool
binary_forms(const Pair<F>& source_values, unsigned operation,
             Rounding_Dir direction) {
  const mpq_class exact(binary_oracle(exact_native(source_values.left),
                                      exact_native(source_values.right),
                                      operation));
  Left left;
  Right right;
  To output;
  put(left, source_values.left);
  put(right, source_values.right);
  put(output, F(7));
  const int hardware = std::fegetround();

  const Result status = binary(operation, output, left, right, direction);
  if (!binary_result(output, exact, source_values, operation, direction,
                     hardware, status) ||
      !preserved(left, source_values.left) ||
      !preserved(right, source_values.right)) {
    return false;
  }
  if constexpr (std::is_same<To, Left>::value) {
    To alias;
    put(alias, source_values.left);
    const Result aliased = binary(operation, alias, alias, right, direction);
    if (!binary_result(alias, exact, source_values, operation, direction,
                       hardware, aliased) ||
        !preserved(right, source_values.right)) {
      return false;
    }
  }
  if constexpr (std::is_same<To, Right>::value) {
    To alias;
    put(alias, source_values.right);
    const Result aliased = binary(operation, alias, left, alias, direction);
    if (!binary_result(alias, exact, source_values, operation, direction,
                       hardware, aliased) ||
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
        binary(operation, alias, alias, alias, direction);
      if (!binary_result(alias, exact, source_values, operation, direction,
                         hardware, aliased)) {
        return false;
      }
    }
  }
  if constexpr (Is_Checked<To>::value && !Is_Checked<Left>::value) {
    To alias;
    put(alias, source_values.left);
    const Result aliased =
      binary(operation, alias, alias.raw_value(), right, direction);
    if (!binary_result(alias, exact, source_values, operation, direction,
                       hardware, aliased)) {
      return false;
    }
  }
  if constexpr (Is_Checked<To>::value && !Is_Checked<Right>::value) {
    To alias;
    put(alias, source_values.right);
    const Result aliased =
      binary(operation, alias, left, alias.raw_value(), direction);
    if (!binary_result(alias, exact, source_values, operation, direction,
                       hardware, aliased)) {
      return false;
    }
  }
  if constexpr (!Is_Checked<To>::value && Is_Checked<Left>::value) {
    Left alias;
    put(alias, source_values.left);
    const Result aliased =
      binary(operation, alias.raw_value(), alias, right, direction);
    if (!binary_result(alias, exact, source_values, operation, direction,
                       hardware, aliased)) {
      return false;
    }
  }
  if constexpr (!Is_Checked<To>::value && Is_Checked<Right>::value) {
    Right alias;
    put(alias, source_values.right);
    const Result aliased =
      binary(operation, alias.raw_value(), left, alias, direction);
    if (!binary_result(alias, exact, source_values, operation, direction,
                       hardware, aliased)) {
      return false;
    }
  }
  put(output, F(13));
  return preserved(left, source_values.left) &&
         preserved(right, source_values.right) &&
         std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename F, typename Function>
bool
both_forms(Function function) {
  return function.template operator()<F>() &&
         function.template
         operator()<Checked_Number<F, Check_Overflow_Policy<F>>>();
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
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
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename F>
std::vector<Pair<F>>
quotient_sources() {
  const F limit = std::ldexp(F(1), std::numeric_limits<F>::digits);
  const F maximum = std::numeric_limits<F>::max();
  const F small = std::numeric_limits<F>::denorm_min();
  const F normal = std::numeric_limits<F>::min();
  return {{F(0), F(2)},
          {F(-0.0), F(2)},
          {F(0), F(-2)},
          {F(-0.0), F(-2)},
          {F(7), F(2)},
          {F(-7), F(2)},
          {F(7), F(-2)},
          {F(-7), F(-2)},
          {Floating_Test_Oracle::neighbor(F(4), F(0)), F(2)},
          {Floating_Test_Oracle::neighbor(F(-4), F(0)), F(2)},
          {F(1), F(1)},
          {F(-1), F(-1)},
          {limit, F(3)},
          {-limit, F(3)},
          {limit * F(4), F(3)},
          {-limit * F(4), F(3)},
          {limit * F(8), F(3)},
          {-limit * F(8), F(3)},
          {limit * F(3) + F(8), F(3)},
          {maximum, F(1)},
          {maximum, Floating_Test_Oracle::neighbor(F(1), F(2))},
          {small, normal},
          {-small, normal},
          {normal, small},
          {F(1), Floating_Test_Oracle::neighbor(F(1), F(2))},
          {F(1), Floating_Test_Oracle::neighbor(F(1), F(0))}};
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename F>
bool
finite_binary(unsigned operation) {
  const int hardware = std::fegetround();
  const mpq_class maximum(exact_native(std::numeric_limits<F>::max()));
  for (const Pair<F>& source : quotient_sources<F>()) {
    const mpq_class ratio(exact_native(source.left) /
                          exact_native(source.right));
    const mpq_class exact(binary_oracle(
      exact_native(source.left), exact_native(source.right), operation));
    if (exact > maximum || exact < -maximum) {
      continue;
    }
    if (operation == 0 && hardware != FE_UPWARD &&
        !(ratio.get_den() == 1 && integer_representable<F>(ratio))) {
      continue;
    }
    for (Rounding_Dir direction : directions) {
      if (operation == 0 && round_not_needed(direction) &&
          !integer_representable<F>(exact)) {
        continue;
      }
      if (!all_forms<F>([&]<typename To, typename Left, typename Right>() {
            return binary_forms<To, Left, Right>(source, operation,
                                                 direction);
          })) {
        std::cerr << "binary operation=" << operation
                  << " precision=" << std::numeric_limits<F>::digits
                  << " left=" << source.left << " right=" << source.right
                  << " direction=" << static_cast<unsigned>(direction)
                  << " hardware=" << hardware << '\n';
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
mpq_class
residue_oracle(const mpq_class& value, unsigned exponent,
               unsigned operation) {
  const mpq_class modulus(mpz_class(1) << exponent);
  mpq_class residue(value - truncated(mpq_class(value / modulus)) * modulus);
  if (operation == 0) {
    const mpq_class half(modulus / 2);
    if (residue < -half) {
      residue += modulus;
    } else if (residue >= half) {
      residue -= modulus;
    }
  } else if (residue < 0) {
    residue += modulus;
  }
  return residue;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
Result
residue_status(Rounding_Dir direction, bool exact, bool adjusted,
               bool information) {
  if (!adjusted) {
    return V_EQ;
  }
  if (round_strict_relation(direction) && information) {
    if (exact) {
      return V_EQ;
    }
    return round_down(direction) ? V_GT : round_up(direction) ? V_LT : V_NE;
  }
  return round_down(direction) ? V_GE : round_up(direction) ? V_LE : V_LGE;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename To, typename From>
Result
residue(unsigned operation, To& output, const From& source, unsigned exponent,
        Rounding_Dir direction) {
  return operation == 0
           ? smod_2exp_assign_r(output, source, exponent, direction)
           : umod_2exp_assign_r(output, source, exponent, direction);
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename Number, typename F>
bool
residue_result(const Number& output, F entry, const mpq_class& exact,
               unsigned exponent, unsigned operation, Rounding_Dir direction,
               const Floating_Control_State& control, Result status,
               bool information) {
  if (!same_control(control)) {
    return false;
  }
  const F value = stored(output);
  const mpq_class modulus(mpz_class(1) << exponent);
  const mpq_class initial(
    exact_native(entry) -
    truncated(mpq_class(exact_native(entry) / modulus)) * modulus);
  const bool adjusted = operation == 0
                          ? initial < -modulus / 2 || initial >= modulus / 2
                          : initial < 0;
  const bool negative = exact == 0 ? std::signbit(entry) : exact < 0;
  return rounded_value(value, exact, direction, control.mode, negative) &&
         status ==
           (operation == 0
              ? V_EQ
              : residue_status(direction, exact_native(value) == exact,
                               adjusted, information));
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename To, typename From, typename F>
bool
residue_forms(F entry, unsigned exponent, unsigned operation,
              Rounding_Dir direction) {
  const mpq_class exact(
    residue_oracle(exact_native(entry), exponent, operation));
  From source;
  To output;
  put(source, entry);
  put(output, F(7));
  const bool information = inexact_information_available();
  const Floating_Control_State control(floating_control_state());
  const Result status =
    residue(operation, output, source, exponent, direction);
  if (!residue_result(output, entry, exact, exponent, operation, direction,
                      control, status, information) ||
      !preserved(source, entry)) {
    return false;
  }
  if constexpr (std::is_same<To, From>::value) {
    To alias;
    put(alias, entry);
    const Result result =
      residue(operation, alias, alias, exponent, direction);
    if (!residue_result(alias, entry, exact, exponent, operation, direction,
                        control, result, information)) {
      return false;
    }
  }
  if constexpr (Is_Checked<To>::value && !Is_Checked<From>::value) {
    To alias;
    put(alias, entry);
    const Result result =
      residue(operation, alias, alias.raw_value(), exponent, direction);
    if (!residue_result(alias, entry, exact, exponent, operation, direction,
                        control, result, information)) {
      return false;
    }
  }
  if constexpr (!Is_Checked<To>::value && Is_Checked<From>::value) {
    From alias;
    put(alias, entry);
    const Result result =
      residue(operation, alias.raw_value(), alias, exponent, direction);
    if (!residue_result(alias, entry, exact, exponent, operation, direction,
                        control, result, information)) {
      return false;
    }
  }
  put(output, F(13));
  return preserved(source, entry) && same_control(control);
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename F>
std::vector<unsigned>
exponents() {
  const unsigned width = CHAR_BIT * sizeof(unsigned long long);
  const unsigned precision = std::numeric_limits<F>::digits;
  const unsigned candidates[] = {
    0, 1, precision - 1, precision, precision + 1, width - 1};
  std::vector<unsigned> result;
  for (unsigned value : candidates) {
    if (value < width &&
        static_cast<int>(value) < std::numeric_limits<F>::max_exponent) {
      result.push_back(value);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename F>
bool
finite_residues(unsigned operation) {
  const int hardware = std::fegetround();
  const std::array<Rounding_Dir, 6> requests{
    {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_DOWN | ROUND_STRICT_RELATION,
     ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE | ROUND_STRICT_RELATION}};
  for (unsigned exponent : exponents<F>()) {
    const F power = std::ldexp(F(1), exponent);
    const F half = power / F(2);
    const F sources[] = {F(0),
                         F(-0.0),
                         power,
                         -power,
                         half,
                         -half,
                         Floating_Test_Oracle::neighbor(half, F(0)),
                         Floating_Test_Oracle::neighbor(-half, F(0)),
                         Floating_Test_Oracle::neighbor(half, power),
                         Floating_Test_Oracle::neighbor(-half, -power),
                         F(7.75),
                         F(-7.75),
                         F(1.5),
                         F(-1.5),
                         F(0.75),
                         F(-0.75),
                         std::numeric_limits<F>::denorm_min(),
                         -std::numeric_limits<F>::denorm_min(),
                         std::numeric_limits<F>::max(),
                         std::numeric_limits<F>::lowest()};
    for (F entry : sources) {
      for (Rounding_Dir direction : requests) {
        if (operation != 0 && hardware != FE_UPWARD &&
            (!round_ignore(direction) || round_strict_relation(direction))) {
          continue;
        }
        if (!both_forms<F>([&]<typename To>() {
              return both_forms<F>([&]<typename From>() {
                return residue_forms<To, From>(entry, exponent, operation,
                                               direction);
              });
            })) {
          std::cerr << "residue operation=" << operation
                    << " precision=" << std::numeric_limits<F>::digits
                    << " entry=" << entry << " exponent=" << exponent
                    << " direction=" << static_cast<unsigned>(direction)
                    << " hardware=" << hardware << '\n';
          return false;
        }
      }
    }
    const std::array<F, 8> exact_sources{{F(0), F(-0.0), power, -power, half,
                                          -half, half + half / F(2),
                                          -half - half / F(2)}};
    const unsigned exact_source_count = operation == 0 ? 8 : 4;
    for (unsigned i = 0; i != exact_source_count; ++i) {
      for (Rounding_Dir direction :
           {ROUND_NOT_NEEDED, ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}) {
        if (!both_forms<F>([&]<typename To>() {
              return both_forms<F>([&]<typename From>() {
                return residue_forms<To, From>(exact_sources[i], exponent,
                                               operation, direction);
              });
            })) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
template <typename Function>
bool
all_formats(Function function) {
#if PPL_SUPPORTED_FLOAT
  if (!function.template operator()<float>()) {
    return false;
  }
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  if (!function.template operator()<double>()) {
    return false;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!function.template operator()<long double>()) {
    return false;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return true;
}

/*!
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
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

/*! @verifies PPL-SPEC-000506 Checks exact truncated quotients before native
    rounding, precision-boundary paths, signs, aliases and result relations.
 */
bool
integer_quotients() {
  return all_modes([]<typename F>() {
    return finite_binary<F>(0);
  });
}

/*! @verifies PPL-SPEC-000506 Checks positive/negative directed and delegated
    finite and infinite quotient range endpoints, result qualifiers and all
   aliases. */
bool
quotient_range_endpoints() {
  return all_modes([]<typename F>() {
    if (std::fegetround() != FE_UPWARD) {
      return true;
    }
    const F maximum = std::numeric_limits<F>::max();
    const F small = std::numeric_limits<F>::denorm_min();
    const Pair<F> sources[] = {{maximum, F(0.5)},  {-maximum, F(0.5)},
                               {maximum, F(-0.5)}, {-maximum, F(-0.5)},
                               {maximum, small},   {-maximum, small},
                               {maximum, -small},  {-maximum, -small}};
    const Rounding_Dir bounds[] = {ROUND_DOWN,
                                   ROUND_UP,
                                   ROUND_IGNORE,
                                   ROUND_DOWN | ROUND_STRICT_RELATION,
                                   ROUND_UP | ROUND_STRICT_RELATION,
                                   ROUND_IGNORE | ROUND_STRICT_RELATION};
    for (const Pair<F>& source : sources) {
      for (Rounding_Dir direction : bounds) {
        if (!all_forms<F>([&]<typename To, typename Left, typename Right>() {
              return binary_forms<To, Left, Right>(source, 0, direction);
            })) {
          return false;
        }
      }
    }
    return true;
  });
}

/*! @verifies PPL-SPEC-000507 Checks exact truncating remainders in all valid
    requests and hardware modes, including signed zero and aliases. */
bool
truncating_remainders() {
  return all_modes([]<typename F>() {
    return finite_binary<F>(1);
  });
}

/*! @verifies PPL-SPEC-000508 Checks centered dyadic residues at both interval
    endpoints, exponent limits, exact cancellation, signed zeros, aliases and
    preservation of the hardware control state. */
bool
centered_residues() {
  return all_modes([]<typename F>() {
    return finite_residues<F>(0);
  });
}

/*! @verifies PPL-SPEC-000509 Checks nonnegative dyadic residues with tiny
    negative inputs, directed endpoint rounding and raw/checked aliases. */
bool
nonnegative_residues() {
  return all_modes([]<typename F>() {
    return finite_residues<F>(1);
  });
}

#endif // PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE ||
/*!
  \brief PPL_SUPPORTED_LONG_DOUBLE
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the floatingresiduesspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000506
  @verifies PPL-SPEC-000507
  @verifies PPL-SPEC-000508
  @verifies PPL-SPEC-000509
*/
int
main() {
#if !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&                         \
  !PPL_SUPPORTED_LONG_DOUBLE
  std::cout
    << "Native floating quotient and residue operations are not configured.\n";
  return 77;
#else
  fpu_initialize_control_functions();
  const Test tests[] = {
    {"integer_quotients", integer_quotients},
    {"quotient_range_endpoints", quotient_range_endpoints},
    {"truncating_remainders", truncating_remainders},
    {"centered_residues", centered_residues},
    {"nonnegative_residues", nonnegative_residues},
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
#endif // !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&
       // !PPL_SUPPORTED_LONG_DOUBLE
}
