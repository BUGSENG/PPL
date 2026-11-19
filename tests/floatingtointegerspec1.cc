/* Finite native floating-to-integral conversion tests.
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
#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>

using namespace Parma_Polyhedra_Library;

namespace {

/* @verifies PPL-SPEC-000241
   @verifies PPL-SPEC-000242
   @verifies PPL-SPEC-000243
   @verifies PPL-SPEC-000244 */
template <typename T>
using Checked_Integer = Checked_Number<T, Check_Overflow_Policy<T>>;

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
class Rounding_State {
public:
  /*!
    @verifies PPL-SPEC-000241
    @verifies PPL-SPEC-000242
    @verifies PPL-SPEC-000243
    @verifies PPL-SPEC-000244
  */
  Rounding_State() : previous(std::fegetround()) {
  }

  /*! \brief
    Restore the saved C rounding mode if fegetround supplied one.

    @verifies PPL-SPEC-000241
    @verifies PPL-SPEC-000242
    @verifies PPL-SPEC-000243
    @verifies PPL-SPEC-000244
  */
  ~Rounding_State() {
    if (previous != -1) {
      std::fesetround(previous);
    }
  }

private:
  int previous;
};

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
const std::array<Rounding_Dir, 4> bound_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
const std::array<Rounding_Dir, 6> range_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T>
mpz_class
exact_integer(T value) {
  return mpz_class(std::to_string(value));
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename From>
mpq_class
exact_native(From source) {
  if (source == From(0)) {
    return mpq_class(0);
  }
  const bool negative = source < 0;
  int exponent;
  From fraction = std::frexp(negative ? -source : source, &exponent);
  const int precision = std::numeric_limits<From>::digits;
  mpz_class significand(0);
  for (int bit = 0; bit != precision; ++bit) {
    fraction *= From(2);
    significand <<= 1;
    if (fraction >= From(1)) {
      ++significand;
      fraction -= From(1);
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
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T>
bool
fits(const mpz_class& value) {
  return value >= exact_integer(std::numeric_limits<T>::min()) &&
         value <= exact_integer(std::numeric_limits<T>::max());
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
mpz_class
rounded_integer(const mpq_class& value, Rounding_Dir direction) {
  mpz_class result(value.get_num() / value.get_den());
  const mpz_class remainder(value.get_num() - result * value.get_den());
  const unsigned base = static_cast<unsigned>(direction) & 7U;
  if (base == 0 && remainder < 0) {
    --result;
  } else if (base == 1 && remainder > 0) {
    ++result;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T, typename From>
bool
conversion(const From source, Rounding_Dir direction, Result expected_status,
           const mpz_class& expected_value) {
  const int hardware = std::fegetround();
  const bool source_sign = std::signbit(source);
  T native = T(7);
  Checked_Integer<T> checked;
  checked.raw_value() = T(7);
  if (assign_r(native, source, direction) != expected_status ||
      assign_r(checked, source, direction) != expected_status ||
      std::fegetround() != hardware || std::signbit(source) != source_sign) {
    return false;
  }
  if (result_representable(expected_status) &&
      (exact_integer(native) != expected_value ||
       exact_integer(checked.raw_value()) != expected_value)) {
    return false;
  }
  if (assign_r(native, From(7), ROUND_UP) != V_EQ || native != T(7) ||
      assign_r(checked, From(7), ROUND_UP) != V_EQ ||
      checked.raw_value() != T(7)) {
    return false;
  }
  return std::fegetround() == hardware;
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T, typename From>
From
upper_integral_anchor() {
  const int digits = std::numeric_limits<T>::digits;
  const From power = std::ldexp(From(1), digits);
  return std::numeric_limits<From>::digits > digits
           ? power - From(1)
           : std::nextafter(power, From(0));
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T, typename From>
From
lower_integral_anchor() {
  return std::is_signed<T>::value
           ? -std::ldexp(From(1), std::numeric_limits<T>::digits)
           : From(0);
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T, typename From>
bool
exact_type_pair() {
  const From sources[] = {From(0),
                          -From(0),
                          From(1),
                          From(-1),
                          From(7),
                          From(-7),
                          lower_integral_anchor<T, From>(),
                          upper_integral_anchor<T, From>()};
  for (From source : sources) {
    const mpq_class mathematical(exact_native(source));
    if (mathematical.get_den() != 1 || !fits<T>(mathematical.get_num())) {
      continue;
    }
    for (Rounding_Dir direction : bound_directions) {
      if (!conversion<T>(source, direction, V_EQ, mathematical.get_num())) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T, typename From>
bool
directed_type_pair() {
  const From low = lower_integral_anchor<T, From>();
  const From high = upper_integral_anchor<T, From>();
  const From sources[] = {From(0.25),
                          From(-0.25),
                          From(1.25),
                          From(-1.25),
                          From(1.75),
                          From(-1.75),
                          From(7.5),
                          From(-7.5),
                          std::numeric_limits<From>::denorm_min(),
                          -std::numeric_limits<From>::denorm_min(),
                          std::nextafter(low, high),
                          std::nextafter(high, low)};
  const mpz_class minimum(exact_integer(std::numeric_limits<T>::min()));
  const mpz_class maximum(exact_integer(std::numeric_limits<T>::max()));
  for (From source : sources) {
    const mpq_class mathematical(exact_native(source));
    if (mathematical < minimum || mathematical > maximum) {
      continue;
    }
    for (Rounding_Dir direction : bound_directions) {
      const bool upward = (static_cast<unsigned>(direction) & 7U) == 1;
      const mpz_class expected(rounded_integer(mathematical, direction));
      if (!fits<T>(expected)) {
        continue;
      }
      const Result status = mathematical.get_den() == 1 ? V_EQ
                            : upward                    ? V_LT
                                                        : V_GT;
      if (!conversion<T>(source, direction, status, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T, typename From>
bool
lazy_type_pair() {
  const From sources[] = {From(0),
                          -From(0),
                          From(1),
                          From(-1),
                          From(0.25),
                          From(-0.25),
                          From(1.75),
                          From(-1.75),
                          lower_integral_anchor<T, From>(),
                          upper_integral_anchor<T, From>()};
  const mpz_class minimum(exact_integer(std::numeric_limits<T>::min()));
  const mpz_class maximum(exact_integer(std::numeric_limits<T>::max()));
  for (From source : sources) {
    const mpq_class mathematical(exact_native(source));
    if (mathematical < minimum || mathematical > maximum) {
      continue;
    }
    const mpz_class expected(rounded_integer(mathematical, ROUND_IGNORE));
    if (!conversion<T>(source, ROUND_IGNORE, V_LGE, expected)) {
      return false;
    }
    if (mathematical.get_den() == 1) {
#ifdef NDEBUG
      const Result exact_request = V_LGE;
#else
      const Result exact_request = V_EQ;
#endif
      if (!conversion<T>(source, ROUND_NOT_NEEDED, exact_request, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T, typename From>
bool
range_type_pair() {
  const From positive = std::ldexp(From(1), std::numeric_limits<T>::digits);
  const From negative =
    std::is_signed<T>::value ? -positive * From(2) : From(-1);
  const From sources[] = {positive, negative,
                          std::numeric_limits<From>::max(),
                          std::numeric_limits<From>::lowest()};
  const mpz_class minimum(exact_integer(std::numeric_limits<T>::min()));
  const mpz_class maximum(exact_integer(std::numeric_limits<T>::max()));
  for (From source : sources) {
    const mpq_class mathematical(exact_native(source));
    for (Rounding_Dir direction : range_directions) {
      const mpz_class integer(rounded_integer(mathematical, direction));
      if (fits<T>(integer)) {
        continue;
      }
      const bool below = integer < minimum;
      const unsigned base = static_cast<unsigned>(direction) & 7U;
      const Result expected =
        below
          ? (base == 1 ? V_LT_INF : V_GT_MINUS_INFINITY | V_UNREPRESENTABLE)
          : (base == 0 ? V_GT_SUP : V_LT_PLUS_INFINITY | V_UNREPRESENTABLE);
      if (!conversion<T>(source, direction, expected,
                         below ? minimum : maximum)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename From, typename Operation>
bool
all_destinations(Operation operation) {
  return operation.template operator()<char, From>() &&
         operation.template operator()<signed char, From>() &&
         operation.template operator()<unsigned char, From>() &&
         operation.template operator()<short, From>() &&
         operation.template operator()<unsigned short, From>() &&
         operation.template operator()<int, From>() &&
         operation.template operator()<unsigned int, From>() &&
         operation.template operator()<long, From>() &&
         operation.template operator()<unsigned long, From>() &&
         operation.template operator()<long long, From>() &&
         operation.template operator()<unsigned long long, From>();
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename Operation>
bool
all_source_types(Operation operation) {
#if PPL_SUPPORTED_FLOAT
  if (!all_destinations<float>(operation)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!all_destinations<double>(operation)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!all_destinations<long double>(operation)) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000241 Checks exact finite integral inputs and
    endpoints in every native/checked destination and supported hardware mode.
 */
bool
exact_values() {
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    if (!all_source_types([]<typename T, typename From>() {
          return exact_type_pair<T, From>();
        }) ||
        std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000242 Checks directed dyadic integer bounds for
    source values inside the destination interval under upward hardware mode.
 */
bool
directed_values() {
  const Rounding_State saved;
  if (std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_source_types([]<typename T, typename From>() {
           return directed_type_pair<T, From>();
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*! @verifies PPL-SPEC-000243 Checks unflagged lazy truncation and valid
    exactness requests in both assertion modes and every hardware direction.
 */
bool
lazy_values() {
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    if (!all_source_types([]<typename T, typename From>() {
          return lazy_type_pair<T, From>();
        }) ||
        std::fegetround() != mode) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000244 Checks integral and large finite source
    range crossings, endpoint clamps, flags and reusable outputs without UB.
 */
bool
range_values() {
  const Rounding_State saved;
  if (std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_source_types([]<typename T, typename From>() {
           return range_type_pair<T, From>();
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T, typename F>
bool
strict_lazy_floating_integral_type() {
  for (F source : {F(0), -F(0), F(3), F(-3), F(0.25), F(-0.25)}) {
    const mpq_class exact(exact_native(source));
    const mpz_class expected(rounded_integer(exact, ROUND_IGNORE));
    if (!fits<T>(expected)) {
      continue;
    }
    const Result definite = exact == expected  ? V_EQ
                            : exact < expected ? V_LT
                                               : V_GT;
    for (Rounding_Dir direction :
         {ROUND_IGNORE, ROUND_IGNORE | ROUND_STRICT_RELATION,
          ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}) {
      if (round_not_needed(direction) && definite != V_EQ) {
        continue;
      }
      if (!conversion<T>(source, direction,
                         round_strict_relation(direction) ? definite : V_LGE,
                         expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000243 Checks strict delegated native truncation, valid
    exactness requests, source frames, destination reuse and retained lazy
   results. */
bool
strict_lazy_native_integral_relations() {
  Rounding_State saved;
  if (std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_source_types([]<typename T, typename F>() {
           return strict_lazy_floating_integral_type<T, F>();
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*!
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
template <typename T, typename F>
bool
adjacent_requested_integral_type() {
  if constexpr (std::numeric_limits<F>::digits >
                std::numeric_limits<T>::digits + 2) {
    const F lower = static_cast<F>(std::numeric_limits<T>::min());
    const F upper = static_cast<F>(std::numeric_limits<T>::max());
    for (bool strict : {false, true}) {
      const Rounding_Dir down =
        strict ? ROUND_DOWN | ROUND_STRICT_RELATION : ROUND_DOWN;
      const Rounding_Dir up =
        strict ? ROUND_UP | ROUND_STRICT_RELATION : ROUND_UP;
      if (!conversion<T>(lower - F(0.25), up, V_LT,
                         exact_integer(std::numeric_limits<T>::min())) ||
          !conversion<T>(upper + F(0.25), down, V_GT,
                         exact_integer(std::numeric_limits<T>::max())) ||
          !conversion<T>(lower - F(1.25), up, V_LT_INF,
                         exact_integer(std::numeric_limits<T>::min())) ||
          !conversion<T>(upper + F(1.25), down, V_GT_SUP,
                         exact_integer(std::numeric_limits<T>::max()))) {
        return false;
      }
    }
    if constexpr (std::numeric_limits<T>::is_signed) {
      for (Rounding_Dir direction :
           {ROUND_IGNORE, ROUND_IGNORE | ROUND_STRICT_RELATION}) {
        const bool strict = round_strict_relation(direction);
        if (!conversion<T>(lower - F(0.25), direction, strict ? V_LT : V_LGE,
                           exact_integer(std::numeric_limits<T>::min())) ||
            !conversion<T>(upper + F(0.25), direction, strict ? V_GT : V_LGE,
                           exact_integer(std::numeric_limits<T>::max()))) {
          return false;
        }
      }
    }
  }
  if constexpr (!std::numeric_limits<T>::is_signed) {
    for (Rounding_Dir direction :
         {ROUND_UP, ROUND_UP | ROUND_STRICT_RELATION}) {
      if (!conversion<T>(-F(0.25), direction, V_LT, mpz_class(0))) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000242 Checks selected inward integers at fractional
    source values outside finite signed and unsigned endpoints.
    @verifies PPL-SPEC-000243 Checks delegated inward truncation at signed
    fractional endpoints with retained weak or definite strict relations.
    @verifies PPL-SPEC-000244 Checks genuinely out-of-range selected integers
    retain their existing range status and allow a later valid replacement. */
bool
requested_integer_controls_endpoint_classification() {
  Rounding_State saved;
  if (std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  return all_source_types([]<typename T, typename F>() {
           return adjacent_requested_integral_type<T, F>();
         }) &&
         std::fegetround() == FE_UPWARD;
}

/*!
  \brief Run the floatingtointegerspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the floatingtointegerspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000241
  @verifies PPL-SPEC-000242
  @verifies PPL-SPEC-000243
  @verifies PPL-SPEC-000244
*/
int
main() {
#if !PPL_SUPPORTED_FLOAT && !PPL_SUPPORTED_DOUBLE &&                         \
  !PPL_SUPPORTED_LONG_DOUBLE
  std::cout << "Native floating-point conversions are not configured.\n";
  return 77;
#endif
  const Test tests[] = {
    {"exact_values", exact_values},
    {"directed_values", directed_values},
    {"lazy_values", lazy_values},
    {"range_values", range_values},

    {"strict_lazy_native_integral_relations",
     strict_lazy_native_integral_relations},
    {"requested_integer_controls_endpoint_classification",
     requested_integer_controls_endpoint_classification},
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
