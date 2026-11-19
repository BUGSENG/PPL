/* Finite native/rational square-root and precision tests.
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
#include <climits>
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <thread>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
class Environment_Guard {
public:
  /*!
    @verifies PPL-SPEC-000501
    @verifies PPL-SPEC-000502
    @verifies PPL-SPEC-000503
  */
  Environment_Guard() : held(std::feholdexcept(&saved) == 0) {
  }

  /*! \brief
    Restore the complete floating environment if saving it succeeded.

    @verifies PPL-SPEC-000501
    @verifies PPL-SPEC-000502
    @verifies PPL-SPEC-000503
  */
  ~Environment_Guard() {
    if (held) {
      std::fesetenv(&saved);
    }
  }

  /*!
    @verifies PPL-SPEC-000501
    @verifies PPL-SPEC-000502
    @verifies PPL-SPEC-000503
  */
  bool
  valid() const {
    return held;
  }

private:
  std::fenv_t saved;
  bool held;
};

/*!
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
class Precision_Guard {
public:
  /*!
    @verifies PPL-SPEC-000502
    @verifies PPL-SPEC-000503
  */
  Precision_Guard() : previous(irrational_precision()) {
  }

  /*! \brief
    Restore the irrational precision saved before this test scope.

    @verifies PPL-SPEC-000502
    @verifies PPL-SPEC-000503
  */
  ~Precision_Guard() {
    set_irrational_precision(previous);
  }

private:
  unsigned previous;
};

/*!
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000502
*/
const std::array<Rounding_Dir, 4> bound_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000502
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000502
*/
mpq_class
fraction(const mpz_class& numerator, const mpz_class& denominator) {
  mpq_class value;
  value.get_num() = numerator;
  value.get_den() = denominator;
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000502
*/
bool
canonical(const mpq_class& value) {
  if (value.get_den() <= 0) {
    return false;
  }
  mpz_class a(value.get_num()), b(value.get_den());
  if (a < 0) {
    a = -a;
  }
  while (b != 0) {
    const mpz_class remainder(a % b);
    a = b;
    b = remainder;
  }
  return a == 1;
}

/*!
  @verifies PPL-SPEC-000502
*/
mpz_class
floor_root(const mpq_class& value) {
  const long bits =
    static_cast<long>(mpz_sizeinbase(value.get_num().get_mpz_t(), 2)) -
    static_cast<long>(mpz_sizeinbase(value.get_den().get_mpz_t(), 2));
  mpz_class low(0), high(mpz_class(1) << (bits > 0 ? (bits + 2) / 2 : 1));
  while (high * high * value.get_den() <= value.get_num()) {
    high <<= 1;
  }
  while (high - low > 1) {
    const mpz_class middle((high + low) / 2);
    if (middle * middle * value.get_den() <= value.get_num()) {
      low = middle;
    } else {
      high = middle;
    }
  }
  return low;
}

/*!
  @verifies PPL-SPEC-000502
*/
mpq_class
root_bound(const mpq_class& value, unsigned precision, bool upward) {
  if (value == 0) {
    return mpq_class(0);
  }
  const mpz_class scale(mpz_class(1) << precision);
  const bool above_one = value > 1;
  const mpq_class scaled = above_one
                             ? mpq_class(value * scale * scale)
                             : mpq_class(mpq_class(scale * scale) / value);
  mpz_class index(floor_root(scaled));
  const bool exact = mpq_class(index * index) == scaled;
  if ((above_one ? upward : !upward) && !exact) {
    ++index;
  }
  return above_one ? fraction(index, scale) : fraction(scale, index);
}

/*!
  @verifies PPL-SPEC-000502
*/
bool
valid_root_relation(const mpq_class& source, const mpq_class& output,
                    Result result) {
  const mpq_class square(output * output);
  const unsigned actual = square < source   ? VR_GT
                          : square > source ? VR_LT
                                            : VR_EQ;
  return result_class(result) == VC_NORMAL && result_representable(result) &&
         (static_cast<unsigned>(result_relation(result)) & actual) != 0;
}

/*!
  @verifies PPL-SPEC-000502
*/
bool
rational_roots_precision(unsigned precision) {
  set_irrational_precision(precision);
  const mpz_class huge((mpz_class(1) << 1025) + 19);
  const mpq_class sources[] = {
    mpq_class(0),
    mpq_class(1),
    mpq_class(2),
    mpq_class(4),
    fraction(mpz_class(1), mpz_class(2)),
    fraction(mpz_class(1), mpz_class(4)),
    fraction(mpz_class(4), mpz_class(9)),
    fraction(mpz_class(9), mpz_class(4)),
    fraction(mpz_class(9), mpz_class(25)),
    fraction(mpz_class(25), mpz_class(9)),
    fraction(mpz_class(5), mpz_class(2)),
    fraction(mpz_class(10), mpz_class(39)),
    fraction(mpz_class((mpz_class(1) << 20) - 1), mpz_class(1) << 20),
    fraction(mpz_class((mpz_class(1) << 20) + 1), mpz_class(1) << 20),
    mpq_class(huge),
    fraction(mpz_class(1), huge)};
  const int hardware = std::fegetround();
  const mpz_class limit(mpz_class(1) << precision);
  for (const mpq_class& source : sources) {
    const mpq_class entry(source);
    const mpq_class lower(root_bound(source, precision, false));
    const mpq_class upper(root_bound(source, precision, true));
    if (lower > upper || lower * lower > source || upper * upper < source) {
      return false;
    }
    for (Rounding_Dir direction : bound_directions) {
      const mpq_class expected(round_up(direction) ? upper : lower);
      const bool exact = expected * expected == source;
      const Result status = source == 0 ? V_EQ
                            : round_strict_relation(direction)
                              ? (exact                 ? V_EQ
                                 : round_up(direction) ? V_LT
                                                       : V_GT)
                              : (round_up(direction) ? V_LE : V_GE);
      mpq_class output(7, 13);
      if (sqrt_assign_r(output, source, direction) != status ||
          output != expected || !canonical(output) || source != entry ||
          !valid_root_relation(source, output, status) ||
          (output.get_num() > limit && output.get_den() > limit) ||
          irrational_precision() != precision ||
          std::fegetround() != hardware) {
        return false;
      }
      mpq_class alias(source);
      if (sqrt_assign_r(alias, alias, direction) != status ||
          alias != expected || !canonical(alias)) {
        return false;
      }
      output = 13;
      if (source != entry) {
        return false;
      }
    }
  }
  const mpq_class exact_roots[] = {mpq_class(1), mpq_class(4), mpq_class(9),
                                   fraction(mpz_class(1), mpz_class(4)),
                                   fraction(mpz_class(1), mpz_class(9))};
  for (const mpq_class& source : exact_roots) {
    mpq_class output(7, 13);
    const Result status = sqrt_assign_r(output, source, ROUND_IGNORE);
    if (output * output != source || !canonical(output) ||
        !valid_root_relation(source, output, status)) {
      return false;
    }
  }
  for (Rounding_Dir direction : directions) {
    mpq_class output(7, 13);
    if (sqrt_assign_r(output, mpq_class(0), direction) != V_EQ ||
        output != 0 || !canonical(output)) {
      return false;
    }
  }
  return std::fegetround() == hardware && irrational_precision() == precision;
}

/*! @verifies PPL-SPEC-000502 Checks directed precision-grid bounds with
    independent integer bisection, canonical form, statuses, source/self
   aliases and delegated exact roots; zero is checked under every request. */
bool
rational_square_roots() {
  const Precision_Guard precision_saved;
  const Environment_Guard environment_saved;
  if (!environment_saved.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    for (unsigned precision : {0U, 1U, 4U, 16U, 128U}) {
      if (!rational_roots_precision(precision)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000503 Checks the full valid precision endpoints,
    invalid-value rejection, source-state preservation and thread isolation.
 */
bool
precision_selection() {
  const Precision_Guard precision_saved;
  const Environment_Guard environment_saved;
  if (!environment_saved.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    for (unsigned value :
         {0U, 1U, 7U, 128U, static_cast<unsigned>(INT_MAX)}) {
      set_irrational_precision(value);
      if (irrational_precision() != value || std::fegetround() != mode) {
        return false;
      }
    }
    set_irrational_precision(7);
    for (unsigned invalid : {static_cast<unsigned>(INT_MAX) + 1U,
                             std::numeric_limits<unsigned>::max()}) {
      bool rejected = false;
      try {
        set_irrational_precision(invalid);
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || irrational_precision() != 7 ||
          std::fegetround() != mode) {
        return false;
      }
    }
  }
#ifdef PPL_THREAD_SAFE
  set_irrational_precision(7);
  bool first = false, second = false;
  std::thread one([&] {
    set_irrational_precision(13);
    first = irrational_precision() == 13;
  });
  std::thread two([&] {
    set_irrational_precision(29);
    second = irrational_precision() == 29;
  });
  one.join();
  two.join();
  if (!first || !second || irrational_precision() != 7) {
    return false;
  }
#endif
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000501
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
  @verifies PPL-SPEC-000501
*/
template <typename Number, typename Raw>
void
put(Number& output, Raw source) {
  Native_Checked_To_Wrapper<Number>::raw_value(output) = source;
}

/*!
  @verifies PPL-SPEC-000501
*/
template <typename Number>
auto
stored(const Number& source) {
  return Native_Checked_From_Wrapper<Number>::raw_value(source);
}

/*!
  @verifies PPL-SPEC-000501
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
  @verifies PPL-SPEC-000501
*/
bool
inexact_information_available() {
  return fpu_check_inexact() != -1;
}

/*!
  @verifies PPL-SPEC-000501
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
  @verifies PPL-SPEC-000501
*/
template <typename F>
bool
root_value(F output, F source, Rounding_Dir direction, int hardware) {
  if (!std::isfinite(output) || output < 0 ||
      (output == 0 && std::signbit(output) != std::signbit(source))) {
    return false;
  }
  const mpq_class input(exact_native(source)), result(exact_native(output));
  const mpq_class square(result * result);
  if (square == input) {
    return true;
  }
  const F infinity = std::numeric_limits<F>::infinity();
  int mode = round_down(direction) ? FE_DOWNWARD
             : round_up(direction) ? FE_UPWARD
                                   : hardware;
  if (mode == FE_TOWARDZERO) {
    mode = FE_DOWNWARD;
  }
  if (mode == FE_DOWNWARD) {
    const mpq_class next(exact_native(std::nextafter(output, infinity)));
    return square < input && next * next > input;
  }
  if (mode == FE_UPWARD) {
    const mpq_class previous(exact_native(std::nextafter(output, -infinity)));
    return square > input && previous * previous < input;
  }
  const F neighbor =
    std::nextafter(output, square < input ? infinity : -infinity);
  const mpq_class other(exact_native(neighbor));
  const mpq_class midpoint((result + other) / 2);
  const mpq_class midpoint_square(midpoint * midpoint);
  if (input != midpoint_square) {
    return square < input ? input < midpoint_square : input > midpoint_square;
  }
  const mpq_class gap(other > result ? other - result : result - other);
  const mpq_class parity(result / gap);
  return parity.get_den() == 1 && parity.get_num() % 2 == 0;
}

/*!
  @verifies PPL-SPEC-000501
*/
template <typename F>
std::vector<F>
native_sources() {
  const F boundary = std::ldexp(F(1), std::numeric_limits<F>::digits - 1);
  return {F(0),
          F(-0.0),
          F(1),
          F(2),
          F(4),
          F(9),
          F(0.25),
          F(0.5),
          std::nextafter(F(1), F(0)),
          std::nextafter(F(1), F(2)),
          std::nextafter(F(4), F(0)),
          std::nextafter(F(4), F(5)),
          std::numeric_limits<F>::denorm_min(),
          std::numeric_limits<F>::min(),
          std::nextafter(std::numeric_limits<F>::min(), F(0)),
          boundary,
          std::numeric_limits<F>::max()};
}

/*!
  @verifies PPL-SPEC-000501
*/
template <typename To, typename From, typename F>
bool
native_root(F value, Rounding_Dir direction) {
  From source;
  To output;
  put(source, value);
  put(output, F(7));
  const int hardware = std::fegetround();
  const bool information = inexact_information_available();
  const Result status = sqrt_assign_r(output, source, direction);
  const mpq_class result(exact_native(stored(output)));
  const bool exact = result * result == exact_native(value);
  if (!root_value(stored(output), value, direction, hardware) ||
      status != status_for(direction, exact, false, information) ||
      !preserved(source, value) || std::fegetround() != hardware) {
    return false;
  }
  if constexpr (std::is_same<To, From>::value) {
    To alias;
    put(alias, value);
    if (sqrt_assign_r(alias, alias, direction) != status ||
        !root_value(stored(alias), value, direction, hardware)) {
      return false;
    }
  }
  if constexpr (Is_Checked<To>::value && !Is_Checked<From>::value) {
    To alias;
    put(alias, value);
    if (sqrt_assign_r(alias, alias.raw_value(), direction) != status ||
        !root_value(stored(alias), value, direction, hardware)) {
      return false;
    }
  }
  if constexpr (!Is_Checked<To>::value && Is_Checked<From>::value) {
    From alias;
    put(alias, value);
    if (sqrt_assign_r(alias.raw_value(), alias, direction) != status ||
        !root_value(stored(alias), value, direction, hardware)) {
      return false;
    }
  }
  put(output, F(13));
  return preserved(source, value) && std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000501
*/
template <typename F, typename Function>
bool
both_forms(Function function) {
  return function.template operator()<F>() &&
         function.template
         operator()<Checked_Number<F, Check_Overflow_Policy<F>>>();
}

/*!
  @verifies PPL-SPEC-000501
*/
template <typename F>
bool
native_type() {
  const int hardware = std::fegetround();
  return both_forms<F>([&]<typename To>() {
    return both_forms<F>([&]<typename From>() {
      for (F value : native_sources<F>()) {
        if (!native_root<To, From>(value, ROUND_IGNORE)) {
          return false;
        }
        if (hardware == FE_UPWARD) {
          if (!native_root<To, From>(value,
                                     ROUND_IGNORE | ROUND_STRICT_RELATION)) {
            return false;
          }
          for (Rounding_Dir direction : bound_directions) {
            if (!native_root<To, From>(value, direction)) {
              return false;
            }
          }
        }
      }
      return true;
    });
  });
}

/*!
  @verifies PPL-SPEC-000501
*/
template <typename F>
bool
repeated_native_root_type() {
  return both_forms<F>([]<typename To>() {
    return both_forms<F>([]<typename From>() {
      for (Rounding_Dir direction :
           {ROUND_DOWN | ROUND_STRICT_RELATION,
            ROUND_UP | ROUND_STRICT_RELATION,
            ROUND_IGNORE | ROUND_STRICT_RELATION}) {
        // Direct rounding uses the library's upward-mode precondition.
        if (std::fegetround() != FE_UPWARD
            && !round_not_requested(direction)) {
          continue;
        }
        // Repeated irrational roots must recompute the inexact exception;
        // an intervening exact root must report equality.
        for (int value : {2, 2, 4, 2}) {
          const volatile F input = F(value);
          if (!native_root<To, From>(F(input), direction)) {
            return false;
          }
        }
      }
      return true;
    });
  });
}

/*! @verifies PPL-SPEC-000501 Uses exact squared-rational oracles to check
    repeated roots, current rounding, inexact status and raw/wrapper aliases. */
bool
repeated_native_square_roots_observe_current_rounding() {
  const Environment_Guard saved;
  if (!saved.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
#if PPL_SUPPORTED_FLOAT
    if (!repeated_native_root_type<float>()) {
      return false;
    }
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!repeated_native_root_type<double>()) {
      return false;
    }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!repeated_native_root_type<long double>()) {
      return false;
    }
#endif
    if (std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000501 Checks squared exact rational and adjacent-value
    oracles, native rounding/statuses, signed zeros and self/raw aliases. */
bool
native_square_roots() {
  const Environment_Guard saved;
  if (!saved.valid()) {
    return false;
  }
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
#if PPL_SUPPORTED_FLOAT
    if (!native_type<float>()) {
      return false;
    }
#endif
#if PPL_SUPPORTED_DOUBLE
    if (!native_type<double>()) {
      return false;
    }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
    if (!native_type<long double>()) {
      return false;
    }
#endif
    if (std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

#endif

/*!
  \brief Run the squarerootspec1 contract controls and report their outcome.
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
struct Test {
  const char* name;
  bool (*function)();
};

/*!
  @verifies PPL-SPEC-000502
*/
bool
rational_root_request_profile(bool exactness) {
  const Precision_Guard precision_saved;
  const Environment_Guard environment_saved;
  if (!environment_saved.valid()) {
    return false;
  }
  const mpq_class sources[] = {
    mpq_class(0),   mpq_class(1),     mpq_class(2),     mpq_class(4),
    fraction(5, 2), fraction(15, 4),  fraction(10, 39), fraction(39, 10),
    fraction(1, 2), fraction(1, 4),   fraction(1, 9),   fraction(4, 9),
    fraction(9, 4), fraction(16, 25), fraction(25, 16)};
  for (int hardware : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(hardware) != 0) {
      continue;
    }
    for (unsigned precision : {0U, 1U, 4U, 16U}) {
      set_irrational_precision(precision);
      const mpz_class scale(mpz_class(1) << precision);
      for (const mpq_class& source : sources) {
        const mpq_class entry(source);
        const mpq_class lower(root_bound(entry, precision, false));
        const mpq_class upper(root_bound(entry, precision, true));
        if (lower > upper || lower * lower > entry || upper * upper < entry) {
          return false;
        }
        for (Rounding_Dir direction : directions) {
          if (round_not_needed(direction) != exactness ||
              (exactness && lower != upper)) {
            continue;
          }
          for (bool in_place : {false, true}) {
            mpq_class donor(entry),
              output(in_place ? entry : mpq_class(7, 13));
            const Result status = in_place
                                    ? sqrt_assign_r(output, output, direction)
                                    : sqrt_assign_r(output, donor, direction);
            if (!canonical(output) || output < 0 || donor != entry ||
                !valid_root_relation(entry, output, status) ||
                (output.get_num() > scale && output.get_den() > scale) ||
                irrational_precision() != precision ||
                std::fegetround() != hardware) {
              return false;
            }
            if (source == 0) {
              if (output != 0 || status != V_EQ) {
                return false;
              }
            } else if (exactness) {
              if (output != lower || output * output != entry) {
                return false;
              }
#ifdef NDEBUG
              if (status != V_EQ && status != V_LGE) {
                return false;
              }
#else
              if (status != V_EQ) {
                return false;
              }
#endif
              if (round_strict_relation(direction) && status != V_EQ) {
                return false;
              }
            } else {
              if (round_ignore(direction)) {
                if (output != lower && output != upper) {
                  return false;
                }
              } else if (output != (round_up(direction) ? upper : lower)) {
                return false;
              }
              if (round_strict_relation(direction)) {
                const mpq_class square(output * output);
                const Result expected = square == entry  ? V_EQ
                                        : square < entry ? V_GT
                                                         : V_LT;
                if (status != expected) {
                  return false;
                }
              } else if (!round_ignore(direction) &&
                         status != (round_up(direction) ? V_LE : V_GE)) {
                return false;
              }
            }
            output = 13;
            if (donor != entry) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000502 Checks delegated and directed rational root
    relations from independent squared grid bounds on both sides of one,
    with entry aliases, canonical values and hardware/precision frames. */
bool
delegated_rational_root_relations() {
  return rational_root_request_profile(false);
}

/*! @verifies PPL-SPEC-000502 Checks exact roots on the selected direct and
    reciprocal grids under bare and strict no-rounding-needed requests. */
bool
selected_grid_exact_root_requests() {
  return rational_root_request_profile(true);
}

} // namespace

/*!
  \brief Run the squarerootspec1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000501
  @verifies PPL-SPEC-000502
  @verifies PPL-SPEC-000503
*/
int
main() {
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  fpu_initialize_control_functions();
#endif
  const Test tests[] = {
    {"rational_square_roots", rational_square_roots},
    {"delegated_rational_root_relations", delegated_rational_root_relations},
    {"selected_grid_exact_root_requests", selected_grid_exact_root_requests},
    {"precision_selection", precision_selection},
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    {"native_square_roots", native_square_roots},
    {"repeated_native_square_roots_observe_current_rounding",
     repeated_native_square_roots_observe_current_rounding},
#endif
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
}
