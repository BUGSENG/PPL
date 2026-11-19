/* Native scalar-to-floating-point conversion tests.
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
#include <string>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000346
*/
class Environment_Guard {
public:
  /*!
    @verifies PPL-SPEC-000344
    @verifies PPL-SPEC-000346
  */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /*! \brief
    Restore the complete floating environment if saving it succeeded.

    @verifies PPL-SPEC-000344
    @verifies PPL-SPEC-000346
  */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*!
    @verifies PPL-SPEC-000344
    @verifies PPL-SPEC-000346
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
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
const std::array<Rounding_Dir, 4> bound_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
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
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename I>
mpz_class
exact_integer(I value) {
  return mpz_class(std::to_string(value));
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename Number, typename Raw>
void
put(Number& output, Raw source) {
  Native_Checked_To_Wrapper<Number>::raw_value(output) = source;
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename Number>
auto
stored(const Number& source) {
  return Native_Checked_From_Wrapper<Number>::raw_value(source);
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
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
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
bool
inexact_information_available() {
  return fpu_check_inexact() != -1;
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename F>
bool
above(const F value, const mpq_class& source) {
  return std::isinf(value) ? !std::signbit(value)
                           : exact_native(value) > source;
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename F>
bool
below(const F value, const mpq_class& source) {
  return std::isinf(value) ? std::signbit(value)
                           : exact_native(value) < source;
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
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
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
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
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename To, typename From, typename To_Raw, typename From_Raw>
bool
conversion(From_Raw entry, const mpq_class& exact, Rounding_Dir direction,
           bool uniform_exact) {
  From source;
  put(source, entry);
  To output;
  put(output, To_Raw(7));
  const int hardware = std::fegetround();
  const bool information = inexact_information_available();
  const Result status = assign_r(output, source, direction);
  const To_Raw value = stored(output);
  const bool source_negative = [&] {
    if constexpr (std::is_floating_point<From_Raw>::value) {
      return std::signbit(entry);
    } else {
      return entry < 0;
    }
  }();
  if (!rounded_value(value, exact, direction, hardware, source_negative) ||
      status != status_for(direction, exact_native(value) == exact,
                           uniform_exact, information) ||
      !preserved(source, entry) || std::fegetround() != hardware) {
    return false;
  }
  put(output, To_Raw(13));
  return preserved(source, entry);
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename Raw, typename Function>
bool
both_forms(Function function) {
  return function.template operator()<Raw>() &&
         function.template
         operator()<Checked_Number<Raw, Check_Overflow_Policy<Raw>>>();
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename To_Raw, typename From_Raw, typename Function>
bool
all_forms(Function function) {
  return both_forms<To_Raw>([&]<typename To>() {
    return both_forms<From_Raw>([&]<typename From>() {
      return function.template operator()<To, From>();
    });
  });
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename I>
I
native_integer(const mpz_class& source) {
  if constexpr (std::is_signed<I>::value) {
    return static_cast<I>(std::stoll(source.get_str()));
  } else {
    return static_cast<I>(std::stoull(source.get_str()));
  }
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename F, typename I>
std::vector<I>
integer_values() {
  const mpz_class minimum(exact_integer(std::numeric_limits<I>::min()));
  const mpz_class maximum(exact_integer(std::numeric_limits<I>::max()));
  const mpz_class power(mpz_class(1) << std::numeric_limits<F>::digits);
  const mpz_class candidates[] = {mpz_class(0),
                                  mpz_class(1),
                                  mpz_class(-1),
                                  mpz_class(7),
                                  mpz_class(-7),
                                  minimum,
                                  maximum,
                                  mpz_class(power - 1),
                                  power,
                                  mpz_class(power + 1),
                                  mpz_class(power + 3),
                                  mpz_class(-power + 1),
                                  mpz_class(-power),
                                  mpz_class(-power - 1)};
  std::vector<I> values;
  for (const mpz_class& candidate : candidates) {
    if (candidate >= minimum && candidate <= maximum) {
      values.push_back(native_integer<I>(candidate));
    }
  }
  return values;
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename F, typename I>
bool
integer_bounds_pair() {
  const bool uniform = std::numeric_limits<F>::digits > CHAR_BIT * sizeof(I);
  const int hardware = std::fegetround();
  if (!uniform && hardware != FE_UPWARD) {
    return true;
  }
  for (I value : integer_values<F, I>()) {
    const mpq_class exact(exact_integer(value));
    if (!all_forms<F, I>([&]<typename To, typename From>() {
          for (Rounding_Dir direction : bound_directions) {
            if (!conversion<To, From, F>(value, exact, direction, uniform)) {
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
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename F, typename I>
bool
integer_lazy_pair() {
  const bool uniform = std::numeric_limits<F>::digits > CHAR_BIT * sizeof(I);
  const int hardware = std::fegetround();
  for (I value : integer_values<F, I>()) {
    const mpq_class exact(exact_integer(value));
    if (!all_forms<F, I>([&]<typename To, typename From>() {
          if (uniform) {
            for (Rounding_Dir direction : directions) {
              if (!conversion<To, From, F>(value, exact, direction, true)) {
                return false;
              }
            }
            return true;
          }
          if (!conversion<To, From, F>(value, exact, ROUND_IGNORE, false)) {
            return false;
          }
          return hardware != FE_UPWARD ||
                 conversion<To, From, F>(
                   value, exact, ROUND_IGNORE | ROUND_STRICT_RELATION, false);
        })) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename F, typename Function>
bool
all_integer_sources(Function function) {
  return function.template operator()<F, char>() &&
         function.template operator()<F, signed char>() &&
         function.template operator()<F, unsigned char>() &&
         function.template operator()<F, short>() &&
         function.template operator()<F, unsigned short>() &&
         function.template operator()<F, int>() &&
         function.template operator()<F, unsigned int>() &&
         function.template operator()<F, long>() &&
         function.template operator()<F, unsigned long>() &&
         function.template operator()<F, long long>() &&
         function.template operator()<F, unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename F>
std::vector<F>
floating_values() {
  const int precision = std::numeric_limits<F>::digits;
  const F boundary = std::ldexp(F(1), precision);
  return {F(0),
          F(-0.0),
          F(1),
          F(-1),
          F(1.5),
          F(-1.5),
          std::numeric_limits<F>::denorm_min(),
          -std::numeric_limits<F>::denorm_min(),
          std::numeric_limits<F>::min(),
          -std::numeric_limits<F>::min(),
          Floating_Test_Oracle::neighbor(F(1), F(0)),
          Floating_Test_Oracle::neighbor(F(1), F(2)),
          Floating_Test_Oracle::neighbor(boundary, F(0)),
          boundary,
          -boundary,
          std::numeric_limits<F>::max(),
          std::numeric_limits<F>::lowest()};
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename To_F, typename From_F>
std::vector<From_F>
narrowing_values() {
  const int precision = std::numeric_limits<To_F>::digits;
  const int tiny_power = std::numeric_limits<To_F>::min_exponent - precision;
  const From_F half = std::ldexp(From_F(1), -precision);
  const From_F denorm = std::ldexp(From_F(1), tiny_power);
  const From_F tiny = std::ldexp(From_F(1), tiny_power - 1);
  const From_F normal = From_F(std::numeric_limits<To_F>::min());
  const From_F maximum = From_F(std::numeric_limits<To_F>::max());
  return {From_F(0),
          From_F(-0.0),
          From_F(1),
          From_F(-1),
          From_F(1.5),
          From_F(-1.5),
          From_F(1) + half,
          -(From_F(1) + half),
          From_F(1) + 3 * half,
          -(From_F(1) + 3 * half),
          denorm,
          -denorm,
          tiny,
          -tiny,
          normal,
          -normal,
          normal - tiny,
          -(normal - tiny),
          std::numeric_limits<From_F>::denorm_min(),
          -std::numeric_limits<From_F>::denorm_min(),
          maximum,
          -maximum};
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename To_F, typename From_F>
bool
exact_floating_pair() {
  if constexpr (sizeof(From_F) > sizeof(To_F)) {
    return true;
  } else {
    for (From_F value : floating_values<From_F>()) {
      const mpq_class exact(exact_native(value));
      if (!all_forms<To_F, From_F>([&]<typename To, typename From>() {
            for (Rounding_Dir direction : directions) {
              if (!conversion<To, From, To_F>(value, exact, direction,
                                              true)) {
                return false;
              }
              if constexpr (std::is_same<To_F, From_F>::value) {
                if constexpr (std::is_same<To, From>::value) {
                  To alias;
                  put(alias, value);
                  if (assign_r(alias, alias, direction) != V_EQ ||
                      !preserved(alias, value)) {
                    return false;
                  }
                }
                if constexpr (Is_Checked<To>::value &&
                              !Is_Checked<From>::value) {
                  To alias;
                  put(alias, value);
                  if (assign_r(alias, alias.raw_value(), direction) != V_EQ ||
                      !preserved(alias, value)) {
                    return false;
                  }
                }
                if constexpr (!Is_Checked<To>::value &&
                              Is_Checked<From>::value) {
                  From alias;
                  put(alias, value);
                  if (assign_r(alias.raw_value(), alias, direction) != V_EQ ||
                      !preserved(alias, value)) {
                    return false;
                  }
                }
              }
            }
            return true;
          })) {
        return false;
      }
    }
    return true;
  }
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename To_F, typename From_F>
bool
narrowing_bounds_pair() {
  if constexpr (sizeof(From_F) <= sizeof(To_F)) {
    return true;
  } else {
    for (From_F value : narrowing_values<To_F, From_F>()) {
      const mpq_class exact(exact_native(value));
      if (!all_forms<To_F, From_F>([&]<typename To, typename From>() {
            for (Rounding_Dir direction : bound_directions) {
              if (!conversion<To, From, To_F>(value, exact, direction,
                                              false)) {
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
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename To_F, typename From_F>
bool
narrowing_lazy_pair() {
  if constexpr (sizeof(From_F) <= sizeof(To_F)) {
    return true;
  } else {
    const int hardware = std::fegetround();
    for (From_F value : narrowing_values<To_F, From_F>()) {
      const mpq_class exact(exact_native(value));
      if (!all_forms<To_F, From_F>([&]<typename To, typename From>() {
            if (!conversion<To, From, To_F>(value, exact, ROUND_IGNORE,
                                            false)) {
              return false;
            }
            return hardware != FE_UPWARD ||
                   conversion<To, From, To_F>(
                     value, exact, ROUND_IGNORE | ROUND_STRICT_RELATION,
                     false);
          })) {
        return false;
      }
    }
    return true;
  }
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename To_F, typename From_F>
bool
range_pair() {
  if constexpr (sizeof(From_F) <= sizeof(To_F)) {
    return true;
  } else {
    const int hardware = std::fegetround();
    const From_F maximum = From_F(std::numeric_limits<To_F>::max());
    const From_F spacing =
      std::ldexp(From_F(1), std::numeric_limits<To_F>::max_exponent -
                              std::numeric_limits<To_F>::digits);
    const From_F sources[] = {
      maximum + spacing / 4, maximum + spacing / 2,
      std::ldexp(From_F(1), std::numeric_limits<To_F>::max_exponent),
      std::numeric_limits<From_F>::max()};
    for (From_F magnitude : sources) {
      for (bool negative : {false, true}) {
        const From_F value = negative ? -magnitude : magnitude;
        const mpq_class exact(exact_native(value));
        if (!all_forms<To_F, From_F>([&]<typename To, typename From>() {
              if (hardware == FE_UPWARD) {
                const Rounding_Dir inward = negative ? ROUND_UP : ROUND_DOWN;
                if (!conversion<To, From, To_F>(value, exact, inward,
                                                false) ||
                    !conversion<To, From, To_F>(
                      value, exact, inward | ROUND_STRICT_RELATION, false)) {
                  return false;
                }
              }
              if (hardware == FE_TOWARDZERO ||
                  (hardware == FE_TONEAREST && magnitude == sources[0])) {
                return conversion<To, From, To_F>(value, exact, ROUND_IGNORE,
                                                  false);
              }
              return true;
            })) {
          return false;
        }
      }
    }
    return true;
  }
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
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
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename Function>
bool
all_floating_pairs(Function function) {
  return all_formats([&]<typename To_F>() {
    return all_formats([&]<typename From_F>() {
      return function.template operator()<To_F, From_F>();
    });
  });
}

/*!
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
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
    if (!function() || std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000341 Checks native integral endpoints and precision
    boundaries, tight directed bounds and exact/weak/strict classifications.
 */
bool
integral_directed_values() {
  return all_modes([] {
    return all_formats([]<typename F>() {
      return all_integer_sources<F>([]<typename To_F, typename From_I>() {
        return integer_bounds_pair<To_F, From_I>();
      });
    });
  });
}

/*! @verifies PPL-SPEC-000342 Checks native delegated conversions,
   nearest-even midpoints, strict statuses and all requests for uniform exact
   embeddings. */
bool
integral_delegated_values() {
  return all_modes([] {
    return all_formats([]<typename F>() {
      return all_integer_sources<F>([]<typename To_F, typename From_I>() {
        return integer_lazy_pair<To_F, From_I>();
      });
    });
  });
}

/*! @verifies PPL-SPEC-000343 Checks all exact format pairs and direction
    requests, signed zeros, source independence and self/raw-storage aliases.
 */
bool
exact_floating_values() {
  return all_modes([] {
    return all_floating_pairs([]<typename To_F, typename From_F>() {
      return exact_floating_pair<To_F, From_F>();
    });
  });
}

/*! @verifies PPL-SPEC-000344 Checks adjacent directed narrowing bounds,
    half-ULPs, subnormal/zero transitions and weak/strict relation precision.
 */
bool
narrowing_directed_values() {
  const Environment_Guard saved;
  return saved.valid() && std::fesetround(FE_UPWARD) == 0 &&
         all_floating_pairs([]<typename To_F, typename From_F>() {
           return narrowing_bounds_pair<To_F, From_F>();
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*! @verifies PPL-SPEC-000345 Checks delegated narrowing in every hardware
   mode, nearest-even midpoint selection and strict exact/inexact
   classifications. */
bool
narrowing_delegated_values() {
  return all_modes([] {
    return all_floating_pairs([]<typename To_F, typename From_F>() {
      return narrowing_lazy_pair<To_F, From_F>();
    });
  });
}

/*! @verifies PPL-SPEC-000346 Checks both inward finite endpoint choices,
    representability and relations, plus finite delegated range-limit results.
 */
bool
finite_range_endpoints() {
  return all_modes([] {
    return all_floating_pairs([]<typename To_F, typename From_F>() {
      return range_pair<To_F, From_F>();
    });
  });
}

/*! @verifies PPL-SPEC-000342 Checks strict exactness requests for exactly
    representable native integral sources in every raw/checked format pair.
    @verifies PPL-SPEC-000345 Checks strict no-rounding-needed narrowing
   retains exact values and source frames independently of FPU inexact
   availability. */
bool
strict_no_rounding_native_format_relations() {
  const Environment_Guard saved;
  if (!saved.valid() || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  if (!all_formats([]<typename F>() {
        return all_integer_sources<F>([]<typename To_F, typename I>() {
          return all_forms<To_F, I>([]<typename To, typename From>() {
            From source;
            To output;
            put(source, I(3));
            put(output, To_F(7));
            return assign_r(output, source,
                            ROUND_NOT_NEEDED | ROUND_STRICT_RELATION) ==
                     V_EQ &&
                   stored(output) == To_F(3) && preserved(source, I(3));
          });
        });
      })) {
    return false;
  }
  return all_floating_pairs([]<typename To_F, typename From_F>() {
           return all_forms<To_F, From_F>([]<typename To, typename From>() {
             From source;
             To output;
             put(source, From_F(3));
             put(output, To_F(7));
             return assign_r(output, source,
                             ROUND_NOT_NEEDED | ROUND_STRICT_RELATION) ==
                      V_EQ &&
                    stored(output) == To_F(3) && preserved(source, From_F(3));
           });
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*!
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
template <typename F, typename Source>
bool
adjacent_extended_conversion(const Source& source, bool negative) {
  const int hardware = std::fegetround();
  const Source old(source);
  for (Rounding_Dir direction :
       {negative ? ROUND_DOWN : ROUND_UP,
        (negative ? ROUND_DOWN : ROUND_UP) | ROUND_STRICT_RELATION}) {
    F native = F(7);
    Checked_Number<F, Check_Overflow_Policy<F>> checked;
    checked.raw_value() = F(7);
    const Result expected =
      negative ? V_GT_MINUS_INFINITY : V_LT_PLUS_INFINITY;
    if (assign_r(native, source, direction) != expected ||
        assign_r(checked, source, direction) != expected ||
        !std::isinf(native) || std::signbit(native) != negative ||
        !std::isinf(checked.raw_value()) ||
        std::signbit(checked.raw_value()) != negative || source != old ||
        std::fegetround() != hardware) {
      return false;
    }
    if (assign_r(native, Source(3), ROUND_UP) != V_EQ || native != F(3) ||
        assign_r(checked, Source(3), ROUND_UP) != V_EQ ||
        checked.raw_value() != F(3)) {
      return false;
    }
  }
  return source == old && std::fegetround() == hardware;
}

/*! @verifies PPL-SPEC-000202 Checks finite adjusted rational bounds with an
    independent neighboring-value inequality in each configured format.
    @verifies PPL-SPEC-000205 Checks adjacent finite-range MPZ and MPQ
    conversion steps carry their actual signed infinity classes and allow
   reuse. */
bool
adjacent_exact_sources_retain_infinite_result_class() {
  const Environment_Guard saved;
  if (!saved.valid() || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_formats([]<typename F>() {
           const mpq_class maximum(
             exact_native(std::numeric_limits<F>::max()));
           for (bool negative : {false, true}) {
             mpz_class integer(maximum.get_num() + 1);
             mpq_class rational(maximum + mpq_class(1, 3));
             if (negative) {
               integer = -integer;
               rational = -rational;
             }
             if (!adjacent_extended_conversion<F>(integer, negative) ||
                 !adjacent_extended_conversion<F>(rational, negative)) {
               return false;
             }
           }
           for (bool negative : {false, true}) {
             const mpq_class source =
               negative ? mpq_class(-1, 3) : mpq_class(1, 3);
             F output = F(7);
             const Rounding_Dir direction = negative ? ROUND_DOWN : ROUND_UP;
             const Result expected = negative ? V_GT : V_LT;
             if (assign_r(output, source, direction) != expected ||
                 !std::isfinite(output)) {
               return false;
             }
             const mpq_class value(exact_native(output));
             const F neighbor = Floating_Test_Oracle::neighbor(
               output, negative ? std::numeric_limits<F>::infinity()
                                : -std::numeric_limits<F>::infinity());
             if (negative
                   ? !(value < source && exact_native(neighbor) >= source)
                   : !(value > source && exact_native(neighbor) <= source)) {
               return false;
             }
           }
           return true;
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*! @verifies PPL-SPEC-000346 Checks finite native narrowing overflows report
    the stored signed infinity class while preserving sources and hardware
   mode. */
bool
native_narrowing_retains_infinite_result_class() {
  const Environment_Guard saved;
  if (!saved.valid() || std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_floating_pairs([]<typename To_F, typename From_F>() {
           if constexpr (sizeof(From_F) > sizeof(To_F) &&
                         std::numeric_limits<From_F>::max_exponent >
                           std::numeric_limits<To_F>::max_exponent) {
             return all_forms<To_F, From_F>([]<typename To, typename From>() {
               for (bool negative : {false, true}) {
                 const From_F magnitude =
                   static_cast<From_F>(std::numeric_limits<To_F>::max()) *
                   From_F(2);
                 const From_F entry = negative ? -magnitude : magnitude;
                 From source;
                 To output;
                 put(source, entry);
                 put(output, To_F(7));
                 const Rounding_Dir direction =
                   negative ? ROUND_DOWN : ROUND_UP;
                 const Result result = assign_r(output, source, direction);
                 if (result_class(result) !=
                       (negative ? VC_MINUS_INFINITY : VC_PLUS_INFINITY) ||
                     result_relation(result) != (negative ? VR_GE : VR_LE) ||
                     !std::isinf(stored(output)) ||
                     std::signbit(stored(output)) != negative ||
                     !preserved(source, entry)) {
                   return false;
                 }
               }
               return true;
             });
           }
           return true;
         }) &&
         std::fegetround() == FE_UPWARD;
}

#endif

/*!
  \brief Run the nativefloatingconversionspec1 contract controls and report
    their outcome.
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the nativefloatingconversionspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000202
  @verifies PPL-SPEC-000205
  @verifies PPL-SPEC-000341
  @verifies PPL-SPEC-000342
  @verifies PPL-SPEC-000343
  @verifies PPL-SPEC-000344
  @verifies PPL-SPEC-000345
  @verifies PPL-SPEC-000346
*/
int
main() {
#if !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&                         \
  !PPL_SUPPORTED_LONG_DOUBLE
  std::cout << "Native scalar-to-floating conversions are not configured.\n";
  return 77;
#else
  fpu_initialize_control_functions();
  const Test tests[] = {
    {"integral_directed_values", integral_directed_values},
    {"integral_delegated_values", integral_delegated_values},
    {"exact_floating_values", exact_floating_values},
    {"narrowing_directed_values", narrowing_directed_values},
    {"narrowing_delegated_values", narrowing_delegated_values},
    {"finite_range_endpoints", finite_range_endpoints},

    {"strict_no_rounding_native_format_relations",
     strict_no_rounding_native_format_relations},
    {"adjacent_exact_sources_retain_infinite_result_class",
     adjacent_exact_sources_retain_infinite_result_class},
    {"native_narrowing_retains_infinite_result_class",
     native_narrowing_retains_infinite_result_class},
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
