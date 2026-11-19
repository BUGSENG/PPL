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
site: https://bugseng.com/ppl . */

#include "ppl-config.h"
#include "Checked_Number_defs.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <exception>
#include <new>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/* @verifies PPL-SPEC-000261 */
template <typename T>
using Checked_Integer = Checked_Number<T, Check_Overflow_Policy<T>>;

/*!
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
  @verifies PPL-SPEC-001196
*/
class Rounding_State {
public:
  /*!
    @verifies PPL-SPEC-000262
    @verifies PPL-SPEC-000263
    @verifies PPL-SPEC-000264
    @verifies PPL-SPEC-000265
    @verifies PPL-SPEC-001196
  */
  Rounding_State() : previous(std::fegetround()) {
  }

  /*! \brief
    Restore the saved C rounding mode if fegetround supplied one.

    @verifies PPL-SPEC-000262
    @verifies PPL-SPEC-000263
    @verifies PPL-SPEC-000264
    @verifies PPL-SPEC-000265
    @verifies PPL-SPEC-001196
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
  @verifies PPL-SPEC-000261
  @verifies PPL-SPEC-001196
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000264
*/
const std::array<Rounding_Dir, 4> bound_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
  @verifies PPL-SPEC-001196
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
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
  @verifies PPL-SPEC-001196
*/
mpz_class
truncated(const mpq_class& source) {
  return mpz_class(source.get_num() / source.get_den());
}

/*!
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-001196
*/
mpz_class
bound(const mpq_class& source, bool upward) {
  mpz_class quotient(truncated(source));
  const mpz_class remainder(source.get_num() - quotient * source.get_den());
  if (upward && remainder > 0) {
    ++quotient;
  } else if (!upward && remainder < 0) {
    --quotient;
  }
  return quotient;
}

/*!
  @verifies PPL-SPEC-000263
  @verifies PPL-SPEC-000265
*/
Result
exactness_status() {
#ifdef NDEBUG
  return V_LGE;
#else
  return V_EQ;
#endif
}

/*!
  @verifies PPL-SPEC-000261
*/
template <typename From>
bool
native_integer_type() {
  const From sources[] = {From(0),
                          From(1),
                          From(7),
                          From(-1),
                          std::numeric_limits<From>::min(),
                          std::numeric_limits<From>::max()};
  for (From source : sources) {
    const mpz_class expected(std::to_string(source));
    Checked_Integer<From> checked;
    checked.raw_value() = source;
    for (Rounding_Dir direction : directions) {
      mpz_class output(13);
      if (assign_r(output, source, direction) != V_EQ || output != expected) {
        return false;
      }
      output = 13;
      if (assign_r(output, checked, direction) != V_EQ ||
          output != expected || checked.raw_value() != source) {
        return false;
      }
      ++output;
      if (checked.raw_value() != source) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000261 Checks all native endpoints and checked sources,
    every rounding request, multi-limb mpz copying and self-aliasing. */
bool
exact_integer_values() {
  if (!native_integer_type<char>() || !native_integer_type<signed char>() ||
      !native_integer_type<unsigned char>() ||
      !native_integer_type<short>() ||
      !native_integer_type<unsigned short>() || !native_integer_type<int>() ||
      !native_integer_type<unsigned int>() || !native_integer_type<long>() ||
      !native_integer_type<unsigned long>() ||
      !native_integer_type<long long>() ||
      !native_integer_type<unsigned long long>()) {
    return false;
  }
  const mpz_class huge((mpz_class(1) << 8193) + (mpz_class(1) << 4095) + 19);
  const mpz_class sources[] = {mpz_class(0), mpz_class(1), mpz_class(-1),
                               huge, mpz_class(-huge)};
  for (const mpz_class& source : sources) {
    const mpz_class entry(source);
    for (Rounding_Dir direction : directions) {
      mpz_class output(7);
      if (assign_r(output, source, direction) != V_EQ || output != entry ||
          source != entry || assign_r(output, output, direction) != V_EQ ||
          output != entry) {
        return false;
      }
      ++output;
      if (source != entry) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
*/
std::vector<mpq_class>
rational_sources() {
  const mpz_class huge((mpz_class(1) << 4097) + 17);
  return {mpq_class(0),
          mpq_class(1),
          mpq_class(-1),
          fraction(mpz_class(1), mpz_class(3)),
          fraction(mpz_class(-1), mpz_class(3)),
          fraction(mpz_class(7), mpz_class(2)),
          fraction(mpz_class(-7), mpz_class(2)),
          fraction(mpz_class(huge * 19 + 7), mpz_class(19)),
          fraction(mpz_class(-huge * 19 - 7), mpz_class(19)),
          mpq_class(huge),
          mpq_class(-huge),
          fraction(mpz_class(1), mpz_class(huge)),
          fraction(mpz_class(-1), mpz_class(huge))};
}

/*!
  @verifies PPL-SPEC-000262
*/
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
    if (assign_r(output, source, direction) != status || output != expected ||
        source.get_num() != entry.get_num() ||
        source.get_den() != entry.get_den() ||
        std::fegetround() != hardware) {
      return false;
    }
    output = 13;
    if (source != entry) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000262 Checks signed literal and multi-limb rational
    bounds, weak versus strict relations, and source/hardware preservation. */
bool
directed_rational_values() {
  if (bound(fraction(mpz_class(7), mpz_class(2)), false) != 3 ||
      bound(fraction(mpz_class(7), mpz_class(2)), true) != 4 ||
      bound(fraction(mpz_class(-7), mpz_class(2)), false) != -4 ||
      bound(fraction(mpz_class(-7), mpz_class(2)), true) != -3) {
    return false;
  }
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    for (const mpq_class& source : rational_sources()) {
      if (!rational_bound_source(source)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000263 Checks unflagged rational truncation and valid
    exactness requests, both build modes, and no fixed coefficient-width
   limit. */
bool
lazy_rational_values() {
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    for (const mpq_class& source : rational_sources()) {
      const mpq_class entry(source);
      mpz_class output(7);
      if (assign_r(output, source, ROUND_IGNORE) != V_LGE ||
          output != truncated(source) || source != entry) {
        return false;
      }
      if (source.get_den() == 1 &&
          (assign_r(output, source, ROUND_NOT_NEEDED) != exactness_status() ||
           output != source.get_num())) {
        return false;
      }
      if (std::fegetround() != mode) {
        return false;
      }
    }
  }
  return true;
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
  @verifies PPL-SPEC-001196
*/
template <typename From>
mpq_class
exact_native(From source) {
  if (source == From(0)) {
    return mpq_class(0);
  }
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
  if (negative) {
    significand = -significand;
  }
  const int power = exponent - precision;
  if (power >= 0) {
    return mpq_class(mpz_class(significand << power));
  }
  return fraction(significand, mpz_class(mpz_class(1) << -power));
}

/*!
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
  @verifies PPL-SPEC-001196
*/
template <typename From>
std::vector<From>
floating_sources() {
  const int precision = std::numeric_limits<From>::digits;
  const From boundary = std::ldexp(From(1), precision);
  return {From(0),
          From(-0.0),
          From(1),
          From(-1),
          From(0.25),
          From(-0.25),
          From(1.5),
          From(-1.5),
          From(7.75),
          From(-7.75),
          std::numeric_limits<From>::denorm_min(),
          -std::numeric_limits<From>::denorm_min(),
          std::numeric_limits<From>::min(),
          -std::numeric_limits<From>::min(),
          std::nextafter(boundary, From(0)),
          boundary,
          std::nextafter(boundary, std::numeric_limits<From>::infinity()),
          -boundary,
          std::numeric_limits<From>::max(),
          std::numeric_limits<From>::lowest()};
}

/*!
  @verifies PPL-SPEC-000264
*/
template <typename From>
bool
floating_bounds_type() {
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    for (From source : floating_sources<From>()) {
      const mpq_class exact(exact_native(source));
      if constexpr (!std::is_same<From, long double>::value) {
        if (exact.get_den() != 1 && mode != FE_UPWARD) {
          continue;
        }
      }
      const bool sign = std::signbit(source);
      for (Rounding_Dir direction : bound_directions) {
        const bool upward = round_up(direction);
        const mpz_class expected(bound(exact, upward));
        Result status = exact.get_den() == 1 ? V_EQ : (upward ? V_LT : V_GT);
        if constexpr (std::is_same<From, long double>::value) {
          if (!round_strict_relation(direction)) {
            status = upward ? V_LE : V_GE;
          }
        }
        mpz_class output(7);
        if (assign_r(output, source, direction) != status ||
            output != expected || exact_native(source) != exact ||
            std::signbit(source) != sign || std::fegetround() != mode) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000265
*/
template <typename From>
bool
floating_lazy_type() {
  const Rounding_State saved;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      continue;
    }
    for (From source : floating_sources<From>()) {
      const mpq_class exact(exact_native(source));
      const bool sign = std::signbit(source);
      mpz_class output(7);
      if (assign_r(output, source, ROUND_IGNORE) != V_LGE ||
          output != truncated(exact)) {
        return false;
      }
      if (exact.get_den() == 1 &&
          (assign_r(output, source, ROUND_NOT_NEEDED) != exactness_status() ||
           output != exact.get_num())) {
        return false;
      }
      if (exact_native(source) != exact || std::signbit(source) != sign ||
          std::fegetround() != mode) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000264 Checks exact dyadic integer bounds and statuses,
    subnormals, precision boundaries and finite maxima for each configured
   type. */
bool
directed_floating_values() {
#if PPL_SUPPORTED_FLOAT
  if (!floating_bounds_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_bounds_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_bounds_type<long double>()) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-000265 Checks unflagged truncation and valid exactness
    requests for finite native sources, independent of bounded coefficient
   range. */
bool
lazy_floating_values() {
#if PPL_SUPPORTED_FLOAT
  if (!floating_lazy_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!floating_lazy_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!floating_lazy_type<long double>()) {
    return false;
  }
#endif
  return true;
}

#endif

/*! @verifies PPL-SPEC-000263 Checks definite strict truncation, exactness
    premises, unchanged lazy results and independent canonical rational
   sources. */
bool
strict_rational_truncation_into_unbounded_storage() {
  for (const mpq_class& source :
       {fraction(-7, 3), fraction(-1, 3), fraction(0, 1), fraction(1, 3),
        fraction(7, 3), fraction(3, 1)}) {
    const mpq_class old(source);
    const mpz_class expected(truncated(source));
    const Result definite = source == expected  ? V_EQ
                            : source < expected ? V_LT
                                                : V_GT;
    for (Rounding_Dir direction :
         {ROUND_IGNORE, ROUND_IGNORE | ROUND_STRICT_RELATION,
          ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}) {
      if (round_not_needed(direction) && source.get_den() != 1) {
        continue;
      }
      mpz_class result(11);
      const Result status =
        round_strict_relation(direction) ? definite : V_LGE;
      if (assign_r(result, source, direction) != status ||
          result != expected || source != old ||
          assign_r(result, mpq_class(3), ROUND_UP) != V_LE || result != 3 ||
          source != old) {
        return false;
      }
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Record the strict floating conversion result used by checked
    construction.
  @verifies PPL-SPEC-000265
  @verifies PPL-SPEC-000557
*/
struct Strict_Construction_Policy : Check_Overflow_Policy<mpz_class> {
  static inline unsigned calls = 0;
  static inline Result last = V_EMPTY;

  /*!
    \brief Record the strict floating conversion result used by checked
      construction.
    \param result Result code returned by the operation under test.
    @verifies PPL-SPEC-000265
    @verifies PPL-SPEC-000557
  */
  static void
  handle_result(Result result) {
    ++calls;
    last = result;
  }
};

/*!
  @verifies PPL-SPEC-000265
  @verifies PPL-SPEC-000557
*/
template <typename F>
bool
strict_floating_mpz_type() {
  for (F source :
       {F(0), -F(0), F(3), F(-3), F(0.25), F(-0.25), F(3.75), F(-3.75)}) {
    const F old = source;
    const mpz_class expected(static_cast<int>(source));
    const Result definite = source == static_cast<F>(expected.get_si()) ? V_EQ
                            : source < static_cast<F>(expected.get_si())
                              ? V_LT
                              : V_GT;
    for (Rounding_Dir direction :
         {ROUND_IGNORE, ROUND_IGNORE | ROUND_STRICT_RELATION,
          ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}) {
      if (round_not_needed(direction) && definite != V_EQ) {
        continue;
      }
      mpz_class output(11);
      const Result status =
        round_strict_relation(direction) ? definite : V_LGE;
      if (assign_r(output, source, direction) != status ||
          output != expected || source != old ||
          std::signbit(source) != std::signbit(old)) {
        return false;
      }
      Strict_Construction_Policy::calls = 0;
      Checked_Number<mpz_class, Strict_Construction_Policy> constructed(
        source, direction);
      if (constructed.raw_value() != expected ||
          Strict_Construction_Policy::calls != 1 ||
          Strict_Construction_Policy::last != status || source != old) {
        return false;
      }
    }
#ifdef NDEBUG
    if (definite == V_EQ) {
      Strict_Construction_Policy::calls = 0;
      Checked_Number<mpz_class, Strict_Construction_Policy> constructed(
        source, ROUND_NOT_NEEDED);
      if (constructed.raw_value() != expected ||
          Strict_Construction_Policy::calls != 1 ||
          Strict_Construction_Policy::last != V_LGE || source != old ||
          std::signbit(source) != std::signbit(old)) {
        return false;
      }
    }
#endif
  }
  return true;
}
#endif
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*! @verifies PPL-SPEC-000265 Checks strict native truncation and integral
    no-rounding-needed results without changing unflagged lazy conversion.
    @verifies PPL-SPEC-000557 Checks explicit floating converting construction
    stores the same integer and delivers the selected relation exactly once.
 */
bool
strict_floating_truncation_and_construction() {
  Rounding_State saved;
  if (std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!strict_floating_mpz_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!strict_floating_mpz_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!strict_floating_mpz_type<long double>()) {
    return false;
  }
#endif
  return std::fegetround() == FE_UPWARD;
}

#endif

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
/*!
  @verifies PPL-SPEC-001196
*/
struct Placement_No_Handler_Policy
  : Checked_Number_Transparent_Policy<mpz_class> {
  /*!
    @verifies PPL-SPEC-001196
  */
  static void handle_result(Result) = delete;
};

/*!
  @verifies PPL-SPEC-001196
*/
template <typename F>
bool
placement_mpz_type() {
  for (F source : floating_sources<F>()) {
    const F old = source;
    const mpq_class value(exact_native(source));
    for (Rounding_Dir direction : directions) {
      if (round_not_needed(direction) && value.get_den() != 1) {
        continue;
      }
      const mpz_class expected = round_down(direction) ? bound(value, false)
                                 : round_up(direction) ? bound(value, true)
                                                       : truncated(value);
      const Result definite = value == expected  ? V_EQ
                              : value < expected ? V_LT
                                                 : V_GT;
      for (bool public_adapter : {false, true}) {
        Result status = definite;
        if (round_not_requested(direction) &&
            !round_strict_relation(direction)) {
          status = V_LGE;
#ifndef NDEBUG
          if (public_adapter && round_not_needed(direction)) {
            status = V_EQ;
          }
#endif
        }
        alignas(mpz_class) unsigned char bytes[sizeof(mpz_class)];
        mpz_class* storage = reinterpret_cast<mpz_class*>(bytes);
        const Result result =
          public_adapter ? construct(*storage, source, direction)
                         : Checked::construct_mpz_float<
                             Placement_No_Handler_Policy,
                             typename Native_Checked_From_Wrapper<F>::Policy>(
                             *storage, source, direction);
        mpz_class* live = std::launder(storage);

        struct Destroy {
          mpz_class* object;

          ~Destroy() {
            object->~mpz_class();
          }
        } destroy{live};

        if (result != status || *live != expected || source != old ||
            std::signbit(source) != std::signbit(old)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001196 Checks finite float/double placement conversion
    directly and through its public adapter in aligned raw storage, raw and
    translated exactness results, source frames and one destruction after
   success. */
bool
native_mpz_placement_construction_relations() {
  Rounding_State saved;
  if (std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
#if PPL_SUPPORTED_FLOAT
  if (!placement_mpz_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!placement_mpz_type<double>()) {
    return false;
  }
#endif
  return std::fegetround() == FE_UPWARD;
}
#endif

/*!
  \brief Run the unboundedintegerconversionspec1 contract controls and report
    their outcome.
  @verifies PPL-SPEC-000261
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-001196
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the unboundedintegerconversionspec1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000261
  @verifies PPL-SPEC-000262
  @verifies PPL-SPEC-000263
  @verifies PPL-SPEC-000264
  @verifies PPL-SPEC-000265
  @verifies PPL-SPEC-000557
  @verifies PPL-SPEC-001196
*/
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

    {"strict_rational_truncation_into_unbounded_storage",
     strict_rational_truncation_into_unbounded_storage},
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    {"strict_floating_truncation_and_construction",
     strict_floating_truncation_and_construction},
#endif
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE
    {"native_mpz_placement_construction_relations",
     native_mpz_placement_construction_relations},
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
