/* Finite native floating-point power-of-two operation tests.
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

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
class Environment_Guard {
public:
  /*! \brief
    Save the floating environment and record whether feholdexcept succeeded.

    @verifies PPL-SPEC-000504
    @verifies PPL-SPEC-000505
  */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /* @verifies PPL-SPEC-000504
     @verifies PPL-SPEC-000505 */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*!
    @verifies PPL-SPEC-000504
    @verifies PPL-SPEC-000505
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
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
const std::array<Rounding_Dir, 4> bound_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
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
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename Number, typename Raw>
void
put(Number& output, Raw source) {
  Native_Checked_To_Wrapper<Number>::raw_value(output) = source;
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename Number>
auto
stored(const Number& source) {
  return Native_Checked_From_Wrapper<Number>::raw_value(source);
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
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
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
bool
inexact_information_available() {
  return fpu_check_inexact() != -1;
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename F>
bool
above(const F value, const mpq_class& source) {
  return std::isinf(value) ? !std::signbit(value)
                           : exact_native(value) > source;
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename F>
bool
below(const F value, const mpq_class& source) {
  return std::isinf(value) ? std::signbit(value)
                           : exact_native(value) < source;
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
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
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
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
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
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
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename F>
std::vector<F>
values(unsigned exponent) {
  const F power = std::ldexp(F(1), exponent);
  return {F(0),
          F(-0.0),
          F(1),
          F(-1),
          F(1.5),
          F(-1.5),
          power,
          -power,
          Floating_Test_Oracle::neighbor(power, F(0)),
          Floating_Test_Oracle::neighbor(-power, F(0)),
          std::numeric_limits<F>::denorm_min(),
          -std::numeric_limits<F>::denorm_min(),
          std::numeric_limits<F>::min(),
          -std::numeric_limits<F>::min(),
          std::numeric_limits<F>::max(),
          std::numeric_limits<F>::lowest()};
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
mpq_class
dyadic_oracle(const mpq_class& source, unsigned exponent,
              unsigned operation) {
  const mpz_class power(mpz_class(1) << exponent);
  switch (operation) {
  case 0:
    return mpq_class(source + power);
  case 1:
    return mpq_class(source - power);
  case 2:
    return mpq_class(source * power);
  default:
    return mpq_class(source / power);
  }
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename To, typename From>
Result
dyadic(unsigned operation, To& output, const From& source, unsigned exponent,
       Rounding_Dir direction) {
  switch (operation) {
  case 0:
    return add_2exp_assign_r(output, source, exponent, direction);
  case 1:
    return sub_2exp_assign_r(output, source, exponent, direction);
  case 2:
    return mul_2exp_assign_r(output, source, exponent, direction);
  default:
    return div_2exp_assign_r(output, source, exponent, direction);
  }
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename F>
bool
zero_sign(F source, const mpq_class& exact, unsigned operation,
          Rounding_Dir direction, int hardware) {
  if (operation >= 2) {
    return std::signbit(source);
  }
  if (exact != 0) {
    return exact < 0;
  }
  return round_down(direction) ||
         (!round_up(direction) && hardware == FE_DOWNWARD);
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename Number, typename F>
bool
dyadic_result(const Number& output, F entry, const mpq_class& exact,
              unsigned operation, Rounding_Dir direction, int hardware,
              Result status, bool information) {
  const F value = stored(output);
  return rounded_value(
           value, exact, direction, hardware,
           zero_sign(entry, exact, operation, direction, hardware)) &&
         status == status_for(direction, exact_native(value) == exact, false,
                              information) &&
         result_representable(status) && std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename To, typename From, typename F>
bool
dyadic_forms(F entry, unsigned exponent, unsigned operation,
             Rounding_Dir direction) {
  const mpq_class exact(
    dyadic_oracle(exact_native(entry), exponent, operation));
  From source;
  To output;
  put(source, entry);
  put(output, F(7));
  const int hardware = std::fegetround();
  const bool information = inexact_information_available();
  const Result status =
    dyadic(operation, output, source, exponent, direction);
  if (!dyadic_result(output, entry, exact, operation, direction, hardware,
                     status, information) ||
      !preserved(source, entry)) {
    return false;
  }
  if constexpr (std::is_same<To, From>::value) {
    To alias;
    put(alias, entry);
    const Result aliased =
      dyadic(operation, alias, alias, exponent, direction);
    if (!dyadic_result(alias, entry, exact, operation, direction, hardware,
                       aliased, information)) {
      return false;
    }
  }
  if constexpr (Is_Checked<To>::value && !Is_Checked<From>::value) {
    To alias;
    put(alias, entry);
    const Result aliased =
      dyadic(operation, alias, alias.raw_value(), exponent, direction);
    if (!dyadic_result(alias, entry, exact, operation, direction, hardware,
                       aliased, information)) {
      return false;
    }
  }
  if constexpr (!Is_Checked<To>::value && Is_Checked<From>::value) {
    From alias;
    put(alias, entry);
    const Result aliased =
      dyadic(operation, alias.raw_value(), alias, exponent, direction);
    if (!dyadic_result(alias, entry, exact, operation, direction, hardware,
                       aliased, information)) {
      return false;
    }
  }
  put(output, F(13));
  return preserved(source, entry) && std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename F, typename Function>
bool
both_forms(Function function) {
  return function.template operator()<F>() &&
         function.template
         operator()<Checked_Number<F, Check_Overflow_Policy<F>>>();
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename F, typename Function>
bool
all_forms(Function function) {
  return both_forms<F>([&]<typename To>() {
    return both_forms<F>([&]<typename From>() {
      return function.template operator()<To, From>();
    });
  });
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename F>
bool
finite_operations(unsigned begin, unsigned end) {
  const mpq_class maximum(exact_native(std::numeric_limits<F>::max()));
  const int hardware = std::fegetround();
  for (unsigned exponent : exponents<F>()) {
    for (F entry : values<F>(exponent)) {
      for (unsigned operation = begin; operation != end; ++operation) {
        const mpq_class exact(
          dyadic_oracle(exact_native(entry), exponent, operation));
        if (exact > maximum || exact < -maximum) {
          continue;
        }
        if (!all_forms<F>([&]<typename To, typename From>() {
              if (!dyadic_forms<To, From>(entry, exponent, operation,
                                          ROUND_IGNORE)) {
                return false;
              }
              if (hardware != FE_UPWARD) {
                return true;
              }
              if (!dyadic_forms<To, From>(entry, exponent, operation,
                                          ROUND_IGNORE |
                                            ROUND_STRICT_RELATION)) {
                return false;
              }
              for (Rounding_Dir direction : bound_directions) {
                if (!dyadic_forms<To, From>(entry, exponent, operation,
                                            direction)) {
                  return false;
                }
              }
              return true;
            })) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
template <typename F>
bool
range_operations() {
  const F maximum = std::numeric_limits<F>::max();
  const int hardware = std::fegetround();
  for (unsigned exponent : exponents<F>()) {
    for (unsigned operation : {0U, 1U, 2U}) {
      for (bool negative : {false, true}) {
        if ((operation == 0 && negative) || (operation == 1 && !negative)) {
          continue;
        }
        const F entry = negative ? -maximum : maximum;
        const mpq_class exact(
          dyadic_oracle(exact_native(entry), exponent, operation));
        if (exact == exact_native(entry)) {
          continue;
        }
        if (!all_forms<F>([&]<typename To, typename From>() {
              if (hardware == FE_UPWARD) {
                const Rounding_Dir inward = negative ? ROUND_UP : ROUND_DOWN;
                if (!dyadic_forms<To, From>(entry, exponent, operation,
                                            inward) ||
                    !dyadic_forms<To, From>(entry, exponent, operation,
                                            inward | ROUND_STRICT_RELATION)) {
                  return false;
                }
              }
              if (hardware == FE_TOWARDZERO) {
                return dyadic_forms<To, From>(entry, exponent, operation,
                                              ROUND_IGNORE);
              }
              if (hardware == FE_TONEAREST && operation < 2) {
                const int half_ulp_power =
                  std::numeric_limits<F>::max_exponent -
                  std::numeric_limits<F>::digits - 1;
                if (static_cast<int>(exponent) < half_ulp_power) {
                  return dyadic_forms<To, From>(entry, exponent, operation,
                                                ROUND_IGNORE);
                }
              }
              return true;
            })) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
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
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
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

/*! @verifies PPL-SPEC-000504 Checks exact power-of-two addition/subtraction
    oracles, all admitted exponent endpoints, cancellation zeros and aliases.
 */
bool
addition_and_subtraction() {
  return all_modes([]<typename F>() {
    return finite_operations<F>(0, 2);
  });
}

/*! @verifies PPL-SPEC-000505 Checks exact dyadic scaling oracles, normal and
    subnormal limits, signed zeros, weak/strict relations and raw aliases. */
bool
multiplication_and_division() {
  return all_modes([]<typename F>() {
    return finite_operations<F>(2, 4);
  });
}

/*! @verifies PPL-SPEC-000504 Checks finite inward additive range endpoints.
    @verifies PPL-SPEC-000505 Checks finite inward scaling range endpoints. */
bool
finite_range_results() {
  return all_modes([]<typename F>() {
    return range_operations<F>();
  });
}

#endif

/*!
  \brief Run the floatingdyadicspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the floatingdyadicspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000504
  @verifies PPL-SPEC-000505
*/
int
main() {
#if !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&                         \
  !PPL_SUPPORTED_LONG_DOUBLE
  std::cout << "Native power-of-two operations are not configured.\n";
  return 77;
#else
  fpu_initialize_control_functions();
  const Test tests[] = {
    {"addition_and_subtraction", addition_and_subtraction},
    {"multiplication_and_division", multiplication_and_division},
    {"finite_range_results", finite_range_results},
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
