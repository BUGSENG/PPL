/* Finite scalar-to-unbounded-integer conversion tests.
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
site: http://bugseng.com/products/ppl/ . */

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
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

template <typename T>
using Checked_Integer = Checked_Number<T, Check_Overflow_Policy<T>>;

class Rounding_State {
public:
  Rounding_State() : previous(std::fegetround()) {}
  ~Rounding_State() {
    if (previous != -1)
      std::fesetround(previous);
  }
private:
  int previous;
};

const std::array<Rounding_Dir, 8> directions{{
  ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
  ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
  ROUND_IGNORE | ROUND_STRICT_RELATION, ROUND_NOT_NEEDED | ROUND_STRICT_RELATION
}};

const std::array<Rounding_Dir, 4> bound_directions{{
  ROUND_DOWN, ROUND_UP,
  ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION
}};

mpq_class
fraction(const mpz_class& numerator, const mpz_class& denominator) {
  mpq_class value;
  value.get_num() = numerator;
  value.get_den() = denominator;
  value.canonicalize();
  return value;
}

mpz_class
truncated(const mpq_class& source) {
  return mpz_class(source.get_num() / source.get_den());
}

mpz_class
bound(const mpq_class& source, bool upward) {
  mpz_class quotient(truncated(source));
  const mpz_class remainder(source.get_num() - quotient * source.get_den());
  if (upward && remainder > 0)
    ++quotient;
  else if (!upward && remainder < 0)
    --quotient;
  return quotient;
}

Result
exactness_status() {
#ifdef NDEBUG
  return V_LGE;
#else
  return V_EQ;
#endif
}

template <typename From>
bool
native_integer_type() {
  const From sources[] = {
    From(0), From(1), From(7), From(-1),
    std::numeric_limits<From>::min(), std::numeric_limits<From>::max()
  };
  for (From source : sources) {
    const mpz_class expected(std::to_string(source));
    Checked_Integer<From> checked;
    checked.raw_value() = source;
    for (Rounding_Dir direction : directions) {
      mpz_class output(13);
      if (assign_r(output, source, direction) != V_EQ || output != expected)
        return false;
      output = 13;
      if (assign_r(output, checked, direction) != V_EQ || output != expected
          || checked.raw_value() != source)
        return false;
      ++output;
      if (checked.raw_value() != source)
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000261 Checks all native endpoints and checked sources,
    every rounding request, multi-limb mpz copying and self-aliasing. */
bool
exact_integer_values() {
  if (!native_integer_type<char>()
      || !native_integer_type<signed char>()
      || !native_integer_type<unsigned char>()
      || !native_integer_type<short>()
      || !native_integer_type<unsigned short>()
      || !native_integer_type<int>()
      || !native_integer_type<unsigned int>()
      || !native_integer_type<long>()
      || !native_integer_type<unsigned long>()
      || !native_integer_type<long long>()
      || !native_integer_type<unsigned long long>())
    return false;
  const mpz_class huge((mpz_class(1) << 8193) + (mpz_class(1) << 4095) + 19);
  const mpz_class sources[] = {mpz_class(0), mpz_class(1), mpz_class(-1),
                             huge, mpz_class(-huge)};
  for (const mpz_class& source : sources) {
    const mpz_class entry(source);
    for (Rounding_Dir direction : directions) {
      mpz_class output(7);
      if (assign_r(output, source, direction) != V_EQ || output != entry
          || source != entry || assign_r(output, output, direction) != V_EQ
          || output != entry)
        return false;
      ++output;
      if (source != entry)
        return false;
    }
  }
  return true;
}

std::vector<mpq_class>
rational_sources() {
  const mpz_class huge((mpz_class(1) << 4097) + 17);
  return {mpq_class(0), mpq_class(1), mpq_class(-1),
          fraction(mpz_class(1), mpz_class(3)),
          fraction(mpz_class(-1), mpz_class(3)),
          fraction(mpz_class(7), mpz_class(2)),
          fraction(mpz_class(-7), mpz_class(2)),
          fraction(mpz_class(huge * 19 + 7), mpz_class(19)),
          fraction(mpz_class(-huge * 19 - 7), mpz_class(19)),
          mpq_class(huge), mpq_class(-huge),
          fraction(mpz_class(1), mpz_class(huge)),
          fraction(mpz_class(-1), mpz_class(huge))};
}

bool
rational_bound_source(const mpq_class& source) {
  const mpq_class entry(source);
  const int hardware = std::fegetround();
  for (Rounding_Dir direction : bound_directions) {
    const bool upward = round_up(direction);
    const mpz_class expected(bound(source, upward));
    const bool integral = source.get_den() == 1;
    const Result status = round_strict_relation(direction)
      ? (integral ? V_EQ : (upward ? V_LT : V_GT))
      : (upward ? V_LE : V_GE);
    mpz_class output(7);
    if (assign_r(output, source, direction) != status || output != expected
        || source.get_num() != entry.get_num()
        || source.get_den() != entry.get_den()
        || std::fegetround() != hardware)
      return false;
    output = 13;
    if (source != entry)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000262 Checks signed literal and multi-limb rational
    bounds, weak versus strict relations, and source/hardware preservation. */
bool
directed_rational_values() {
  if (bound(fraction(mpz_class(7), mpz_class(2)), false) != 3
      || bound(fraction(mpz_class(7), mpz_class(2)), true) != 4
      || bound(fraction(mpz_class(-7), mpz_class(2)), false) != -4
      || bound(fraction(mpz_class(-7), mpz_class(2)), true) != -3)
    return false;
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0)
      continue;
    for (const mpq_class& source : rational_sources())
      if (!rational_bound_source(source))
        return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000263 Checks unflagged rational truncation and valid
    exactness requests, both build modes, and no fixed coefficient-width limit. */
bool
lazy_rational_values() {
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0)
      continue;
    for (const mpq_class& source : rational_sources()) {
      const mpq_class entry(source);
      mpz_class output(7);
      if (assign_r(output, source, ROUND_IGNORE) != V_LGE
          || output != truncated(source) || source != entry)
        return false;
      if (source.get_den() == 1
          && (assign_r(output, source, ROUND_NOT_NEEDED) != exactness_status()
              || output != source.get_num()))
        return false;
      if (std::fegetround() != mode)
        return false;
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

template <typename From>
mpq_class
exact_native(From source) {
  if (source == From(0))
    return mpq_class(0);
  const bool negative = source < 0;
  int exponent;
  From mantissa = std::frexp(negative ? -source : source, &exponent);
  const int precision = std::numeric_limits<From>::digits;
  mpz_class significand(0);
  for (int bit = 0; bit != precision; ++bit) {
    mantissa *= From(2);
    significand <<= 1;
    if (mantissa >= From(1)) {
      ++significand;
      mantissa -= From(1);
    }
  }
  if (negative)
    significand = -significand;
  const int power = exponent - precision;
  if (power >= 0)
    return mpq_class(mpz_class(significand << power));
  return fraction(significand, mpz_class(mpz_class(1) << -power));
}

template <typename From>
std::vector<From>
floating_sources() {
  const int precision = std::numeric_limits<From>::digits;
  const From boundary = std::ldexp(From(1), precision);
  return {From(0), From(-0.0), From(1), From(-1), From(0.25), From(-0.25),
          From(1.5), From(-1.5), From(7.75), From(-7.75),
          std::numeric_limits<From>::denorm_min(),
          -std::numeric_limits<From>::denorm_min(),
          std::numeric_limits<From>::min(),
          -std::numeric_limits<From>::min(),
          std::nextafter(boundary, From(0)), boundary,
          std::nextafter(boundary, std::numeric_limits<From>::infinity()),
          -boundary, std::numeric_limits<From>::max(),
          std::numeric_limits<From>::lowest()};
}

template <typename From>
bool
floating_bounds_type() {
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0)
      continue;
    for (From source : floating_sources<From>()) {
      const mpq_class exact(exact_native(source));
      if constexpr (!std::is_same<From, long double>::value) {
        if (exact.get_den() != 1 && mode != FE_UPWARD)
          continue;
      }
      const bool sign = std::signbit(source);
      for (Rounding_Dir direction : bound_directions) {
        const bool upward = round_up(direction);
        const mpz_class expected(bound(exact, upward));
        Result status = exact.get_den() == 1 ? V_EQ : (upward ? V_LT : V_GT);
        if constexpr (std::is_same<From, long double>::value) {
          if (!round_strict_relation(direction))
            status = upward ? V_LE : V_GE;
        }
        mpz_class output(7);
        if (assign_r(output, source, direction) != status || output != expected
            || exact_native(source) != exact || std::signbit(source) != sign
            || std::fegetround() != mode)
          return false;
      }
    }
  }
  return true;
}

template <typename From>
bool
floating_lazy_type() {
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0)
      continue;
    for (From source : floating_sources<From>()) {
      const mpq_class exact(exact_native(source));
      const bool sign = std::signbit(source);
      mpz_class output(7);
      if (assign_r(output, source, ROUND_IGNORE) != V_LGE
          || output != truncated(exact))
        return false;
      if (exact.get_den() == 1
          && (assign_r(output, source, ROUND_NOT_NEEDED) != exactness_status()
              || output != exact.get_num()))
        return false;
      if (exact_native(source) != exact || std::signbit(source) != sign
          || std::fegetround() != mode)
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000264 Checks exact dyadic integer bounds and statuses,
    subnormals, precision boundaries and finite maxima for each configured type. */
bool
directed_floating_values() {
#if PPL_SUPPORTED_FLOAT
  if (!floating_bounds_type<float>())
    return false;
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_bounds_type<double>())
    return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_bounds_type<long double>())
    return false;
#endif
  return true;
}

/*! @verifies PPL-SPEC-000265 Checks unflagged truncation and valid exactness
    requests for finite native sources, independent of bounded coefficient range. */
bool
lazy_floating_values() {
#if PPL_SUPPORTED_FLOAT
  if (!floating_lazy_type<float>())
    return false;
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_lazy_type<double>())
    return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_lazy_type<long double>())
    return false;
#endif
  return true;
}

#endif

struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

int
main() {
  const Test tests[] = {
    {"exact_integer_values", exact_integer_values},
    {"directed_rational_values", directed_rational_values},
    {"lazy_rational_values", lazy_rational_values},
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    {"directed_floating_values", directed_floating_values},
    {"lazy_floating_values", lazy_floating_values},
#endif
  };
  bool all_succeeded = true;
  for (const Test& test : tests) {
    bool succeeded = false;
    try {
      succeeded = test.function();
    }
    catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    }
    catch (...) {
      std::cerr << test.name << ": unexpected exception\n";
    }
    if (!succeeded) {
      std::cerr << test.name << ": failed\n";
      all_succeeded = false;
    }
  }
  return all_succeeded ? 0 : 1;
}
