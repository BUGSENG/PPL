/* Finite integral scalar conversion tests.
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
#include "math_utilities_defs.hh"
#include <array>
#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>

using namespace Parma_Polyhedra_Library;

namespace {

/* @verifies PPL-SPEC-000161
   @verifies PPL-SPEC-000162
   @verifies PPL-SPEC-000163
   @verifies PPL-SPEC-000164
   @verifies PPL-SPEC-000165
   @verifies PPL-SPEC-000166 */
template <typename T>
using Checked_Integer = Checked_Number<T, Check_Overflow_Policy<T>>;

/*!
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000162
*/
const std::array<Rounding_Dir, 8> directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_NOT_NEEDED,
   ROUND_DOWN | ROUND_STRICT_RELATION, ROUND_UP | ROUND_STRICT_RELATION,
   ROUND_IGNORE | ROUND_STRICT_RELATION,
   ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000165
*/
const std::array<Rounding_Dir, 6> range_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_IGNORE, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION, ROUND_IGNORE | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000166
*/
const std::array<Rounding_Dir, 4> bound_directions{
  {ROUND_DOWN, ROUND_UP, ROUND_DOWN | ROUND_STRICT_RELATION,
   ROUND_UP | ROUND_STRICT_RELATION}};

/*!
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000164
  @verifies PPL-SPEC-000165
  @verifies PPL-SPEC-000166
*/
template <typename T>
mpz_class
exact(T value) {
  return mpz_class(std::to_string(value));
}

/*!
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000164
  @verifies PPL-SPEC-000165
  @verifies PPL-SPEC-000166
*/
template <typename T>
mpz_class
lower_bound() {
  return exact(std::numeric_limits<T>::min());
}

/*!
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000164
  @verifies PPL-SPEC-000165
  @verifies PPL-SPEC-000166
*/
template <typename T>
mpz_class
upper_bound() {
  return exact(std::numeric_limits<T>::max());
}

/*!
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000164
  @verifies PPL-SPEC-000166
*/
template <typename T>
bool
fits(const mpz_class& value) {
  return value >= lower_bound<T>() && value <= upper_bound<T>();
}

/*!
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000164
  @verifies PPL-SPEC-000166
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
  @verifies PPL-SPEC-000161
*/
template <typename T, typename From>
bool
exact_integral_pair() {
  const From sources[] = {From(0),
                          From(1),
                          From(7),
                          From(-1),
                          std::numeric_limits<From>::min(),
                          std::numeric_limits<From>::max()};
  for (From source : sources) {
    const mpz_class expected(exact(source));
    if (!fits<T>(expected)) {
      continue;
    }
    Checked_Integer<From> checked_source;
    checked_source.raw_value() = source;
    for (Rounding_Dir direction : directions) {
      T native = T(7);
      Checked_Integer<T> checked;
      checked.raw_value() = T(7);
      if (assign_r(native, source, direction) != V_EQ ||
          exact(native) != expected ||
          assign_r(checked, source, direction) != V_EQ ||
          exact(checked.raw_value()) != expected) {
        return false;
      }
      native = T(7);
      checked.raw_value() = T(7);
      if (assign_r(native, checked_source, direction) != V_EQ ||
          exact(native) != expected ||
          assign_r(checked, checked_source, direction) != V_EQ ||
          exact(checked.raw_value()) != expected ||
          exact(checked_source.raw_value()) != expected) {
        return false;
      }
      if constexpr (std::is_same<T, From>::value) {
        native = source;
        checked.raw_value() = source;
        if (assign_r(native, native, direction) != V_EQ ||
            exact(native) != expected ||
            assign_r(checked, checked, direction) != V_EQ ||
            exact(checked.raw_value()) != expected) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000161
*/
template <typename T>
bool
all_integral_sources() {
  return exact_integral_pair<T, char>() &&
         exact_integral_pair<T, signed char>() &&
         exact_integral_pair<T, unsigned char>() &&
         exact_integral_pair<T, short>() &&
         exact_integral_pair<T, unsigned short>() &&
         exact_integral_pair<T, int>() &&
         exact_integral_pair<T, unsigned int>() &&
         exact_integral_pair<T, long>() &&
         exact_integral_pair<T, unsigned long>() &&
         exact_integral_pair<T, long long>() &&
         exact_integral_pair<T, unsigned long long>();
}

/*! @verifies PPL-SPEC-000161 Checks every admitted native type pair,
    native/checked source and destination combinations, exact statuses and
   aliases. */
bool
native_and_checked_integral_values() {
  return all_integral_sources<char>() &&
         all_integral_sources<signed char>() &&
         all_integral_sources<unsigned char>() &&
         all_integral_sources<short>() &&
         all_integral_sources<unsigned short>() &&
         all_integral_sources<int>() &&
         all_integral_sources<unsigned int>() &&
         all_integral_sources<long>() &&
         all_integral_sources<unsigned long>() &&
         all_integral_sources<long long>() &&
         all_integral_sources<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000162
*/
template <typename T>
bool
unbounded_integer_type() {
  const mpz_class sources[] = {mpz_class(0),     mpz_class(1),
                               mpz_class(7),     mpz_class(-1),
                               lower_bound<T>(), upper_bound<T>()};
  for (const mpz_class& source : sources) {
    if (!fits<T>(source)) {
      continue;
    }
    const mpz_class entry(source);
    for (Rounding_Dir direction : directions) {
      T native = T(7);
      Checked_Integer<T> checked;
      checked.raw_value() = T(7);
      if (assign_r(native, source, direction) != V_EQ ||
          exact(native) != entry ||
          assign_r(checked, source, direction) != V_EQ ||
          exact(checked.raw_value()) != entry || source != entry) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000162 Checks unbounded integer assignment to all
    native and checked endpoint types, exact statuses and source preservation.
 */
bool
unbounded_integer_values() {
  return unbounded_integer_type<char>() &&
         unbounded_integer_type<signed char>() &&
         unbounded_integer_type<unsigned char>() &&
         unbounded_integer_type<short>() &&
         unbounded_integer_type<unsigned short>() &&
         unbounded_integer_type<int>() &&
         unbounded_integer_type<unsigned int>() &&
         unbounded_integer_type<long>() &&
         unbounded_integer_type<unsigned long>() &&
         unbounded_integer_type<long long>() &&
         unbounded_integer_type<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000164
  @verifies PPL-SPEC-000166
*/
mpz_class
truncated(const mpq_class& value) {
  return mpz_class(value.get_num() / value.get_den());
}

/*!
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000166
*/
mpz_class
rounded_bound(const mpq_class& value, bool upward) {
  mpz_class quotient(truncated(value));
  const mpz_class remainder(value.get_num() - quotient * value.get_den());
  if (upward && remainder > 0) {
    ++quotient;
  } else if (!upward && remainder < 0) {
    --quotient;
  }
  return quotient;
}

/*!
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000166
*/
Result
bound_relation(const mpq_class& value, bool upward) {
  return value.get_den() == 1 ? V_EQ : upward ? V_LT : V_GT;
}

/*!
  @verifies PPL-SPEC-000163
*/
template <typename T>
bool
rational_bounds_type() {
  const mpz_class low(lower_bound<T>()), high(upper_bound<T>());
  const mpq_class sources[] = {fraction(0, 1),
                               fraction(1, 3),
                               fraction(-1, 3),
                               fraction(7, 3),
                               fraction(-7, 3),
                               fraction(low * 3 - 1, 3),
                               fraction(low * 3 + 1, 3),
                               fraction(high * 3 - 1, 3),
                               fraction(high * 3 + 1, 3),
                               fraction(low, 1),
                               fraction(high, 1)};
  for (const mpq_class& source : sources) {
    const mpz_class entry_n(source.get_num()), entry_d(source.get_den());
    for (Rounding_Dir direction : bound_directions) {
      const bool upward = (static_cast<unsigned>(direction) & 7U) == 1;
      const mpz_class expected(rounded_bound(source, upward));
      if (!fits<T>(expected)) {
        continue;
      }
      const Result status = bound_relation(source, upward);
      T native = T(7);
      Checked_Integer<T> checked;
      checked.raw_value() = T(7);
      if (assign_r(native, source, direction) != status ||
          exact(native) != expected ||
          assign_r(checked, source, direction) != status ||
          exact(checked.raw_value()) != expected ||
          source.get_num() != entry_n || source.get_den() != entry_d) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000163 Checks floor/ceiling conversion by an
    unbounded quotient/remainder oracle, strict statuses and inward endpoints.
 */
bool
directed_rational_values() {
  return rational_bounds_type<char>() &&
         rational_bounds_type<signed char>() &&
         rational_bounds_type<unsigned char>() &&
         rational_bounds_type<short>() &&
         rational_bounds_type<unsigned short>() &&
         rational_bounds_type<int>() &&
         rational_bounds_type<unsigned int>() &&
         rational_bounds_type<long>() &&
         rational_bounds_type<unsigned long>() &&
         rational_bounds_type<long long>() &&
         rational_bounds_type<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000164
*/
template <typename T>
bool
lazy_rational_type() {
  const mpz_class low(lower_bound<T>()), high(upper_bound<T>());
  const mpq_class sources[] = {
    fraction(0, 1),  fraction(1, 3),   fraction(-1, 3),  fraction(7, 3),
    fraction(-7, 3), fraction(low, 1), fraction(high, 1)};
  for (const mpq_class& source : sources) {
    const mpz_class expected(truncated(source));
    if (!fits<T>(expected)) {
      continue;
    }
    T native = T(7);
    Checked_Integer<T> checked;
    checked.raw_value() = T(7);
    if (assign_r(native, source, ROUND_IGNORE) != V_LGE ||
        exact(native) != expected ||
        assign_r(checked, source, ROUND_IGNORE) != V_LGE ||
        exact(checked.raw_value()) != expected) {
      return false;
    }
    if (source.get_den() == 1) {
#ifdef NDEBUG
      const Result exact_request = V_LGE;
#else
      const Result exact_request = V_EQ;
#endif
      if (assign_r(native, source, ROUND_NOT_NEEDED) != exact_request ||
          exact(native) != expected ||
          assign_r(checked, source, ROUND_NOT_NEEDED) != exact_request ||
          exact(checked.raw_value()) != expected) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000164 Checks signed truncation with lazy unflagged
    requests and valid exactness requests in both assertion modes. */
bool
lazy_rational_values() {
  return lazy_rational_type<char>() && lazy_rational_type<signed char>() &&
         lazy_rational_type<unsigned char>() && lazy_rational_type<short>() &&
         lazy_rational_type<unsigned short>() && lazy_rational_type<int>() &&
         lazy_rational_type<unsigned int>() && lazy_rational_type<long>() &&
         lazy_rational_type<unsigned long>() &&
         lazy_rational_type<long long>() &&
         lazy_rational_type<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000165
  @verifies PPL-SPEC-000166
*/
Result
range_result(bool below, Rounding_Dir direction) {
  const unsigned base = static_cast<unsigned>(direction) & 7U;
  if (below) {
    return base == 1 ? V_LT_INF : V_GT_MINUS_INFINITY | V_UNREPRESENTABLE;
  }
  return base == 0 ? V_GT_SUP : V_LT_PLUS_INFINITY | V_UNREPRESENTABLE;
}

/*!
  @verifies PPL-SPEC-000165
*/
template <typename T, typename From>
bool
checked_outside_value(const From& source, const mpz_class& value) {
  const mpz_class low(lower_bound<T>()), high(upper_bound<T>());
  if (value >= low && value <= high) {
    return true;
  }
  const bool below = value < low;
  for (Rounding_Dir direction : range_directions) {
    Checked_Integer<T> output;
    output.raw_value() = T(7);
    const Result expected = range_result(below, direction);
    T native = T(7);
    const Result status = assign_r(output, source, direction);
    const Result native_status = assign_r(native, source, direction);
    if (status != expected || native_status != expected) {
      return false;
    }
    if (result_representable(status) &&
        (exact(output.raw_value()) != (below ? low : high) ||
         exact(native) != (below ? low : high))) {
      return false;
    }
    output.raw_value() = T(7);
    if (output.raw_value() != T(7)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000165
*/
template <typename T, typename From>
bool
native_range_pair() {
  const From sources[] = {From(0), From(-1), std::numeric_limits<From>::min(),
                          std::numeric_limits<From>::max()};
  for (From source : sources) {
    const mpz_class value(exact(source));
    Checked_Integer<From> checked_source;
    checked_source.raw_value() = source;
    if (!checked_outside_value<T>(source, value) ||
        !checked_outside_value<T>(checked_source, value) ||
        exact(checked_source.raw_value()) != value) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000165
*/
template <typename T>
bool
all_range_sources() {
  const mpz_class low(lower_bound<T>()), high(upper_bound<T>());
  const mpz_class sources[] = {mpz_class(low - 1), mpz_class(high + 1),
                               mpz_class(-(mpz_class(1) << 130)),
                               mpz_class(mpz_class(1) << 130)};
  for (const mpz_class& source : sources) {
    if (!checked_outside_value<T>(source, source)) {
      return false;
    }
  }
  return native_range_pair<T, char>() &&
         native_range_pair<T, signed char>() &&
         native_range_pair<T, unsigned char>() &&
         native_range_pair<T, short>() &&
         native_range_pair<T, unsigned short>() &&
         native_range_pair<T, int>() &&
         native_range_pair<T, unsigned int>() &&
         native_range_pair<T, long>() &&
         native_range_pair<T, unsigned long>() &&
         native_range_pair<T, long long>() &&
         native_range_pair<T, unsigned long long>();
}

/*! @verifies PPL-SPEC-000165 Checks native and checked range reports without
    policy exception dispatch, finite inward clamps and outward flags. */
bool
checked_integral_range_outcomes() {
  return all_range_sources<char>() && all_range_sources<signed char>() &&
         all_range_sources<unsigned char>() && all_range_sources<short>() &&
         all_range_sources<unsigned short>() && all_range_sources<int>() &&
         all_range_sources<unsigned int>() && all_range_sources<long>() &&
         all_range_sources<unsigned long>() &&
         all_range_sources<long long>() &&
         all_range_sources<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000166
*/
template <typename T>
bool
rational_range_type() {
  const mpz_class low(lower_bound<T>()), high(upper_bound<T>());
  const mpq_class sources[] = {
    fraction(low * 3 - 5, 3),  fraction(low - 1, 1),
    fraction(low * 3 - 1, 3),  fraction(low * 3 + 1, 3),
    fraction(high * 3 - 1, 3), fraction(high * 3 + 1, 3),
    fraction(high + 1, 1),     fraction(high * 3 + 5, 3)};
  for (const mpq_class& source : sources) {
    const mpz_class entry_n(source.get_num()), entry_d(source.get_den());
    const mpz_class quotient(truncated(source));
    for (Rounding_Dir direction : bound_directions) {
      const bool upward = (static_cast<unsigned>(direction) & 7U) == 1;
      const mpz_class rounded(rounded_bound(source, upward));
      Result expected;
      if (!fits<T>(quotient)) {
        expected = range_result(quotient < low, direction);
      } else if (!fits<T>(rounded)) {
        expected = upward ? V_LT_PLUS_INFINITY | V_UNREPRESENTABLE
                          : V_GT_MINUS_INFINITY | V_UNREPRESENTABLE;
      } else {
        expected = bound_relation(source, upward);
      }
      Checked_Integer<T> output;
      output.raw_value() = T(7);
      T native = T(7);
      if (assign_r(output, source, direction) != expected ||
          assign_r(native, source, direction) != expected) {
        return false;
      }
      if (result_representable(expected)) {
        const mpz_class expected_value =
          !fits<T>(quotient) ? (quotient < low ? low : high) : rounded;
        if (exact(output.raw_value()) != expected_value ||
            exact(native) != expected_value) {
          return false;
        }
      }
      output.raw_value() = T(7);
      if (output.raw_value() != T(7) || source.get_num() != entry_n ||
          source.get_den() != entry_d) {
        return false;
      }
    }
    if (!fits<T>(quotient)) {
      for (Rounding_Dir direction :
           {ROUND_IGNORE, ROUND_IGNORE | ROUND_STRICT_RELATION}) {
        Checked_Integer<T> output;
        T native = T(7);
        const Result expected = range_result(quotient < low, direction);
        if (assign_r(output, source, direction) != expected ||
            assign_r(native, source, direction) != expected) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000166 Checks native and checked rational endpoint
   crossings, quotient-overflow and directed-adjustment-overflow cases
   independently. */
bool
checked_rational_range_outcomes() {
  return rational_range_type<char>() && rational_range_type<signed char>() &&
         rational_range_type<unsigned char>() &&
         rational_range_type<short>() &&
         rational_range_type<unsigned short>() &&
         rational_range_type<int>() && rational_range_type<unsigned int>() &&
         rational_range_type<long>() &&
         rational_range_type<unsigned long>() &&
         rational_range_type<long long>() &&
         rational_range_type<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000164
*/
template <typename T>
bool
strict_rational_type() {
  for (const mpq_class& source :
       {fraction(-7, 3), fraction(-1, 3), fraction(0, 1), fraction(1, 3),
        fraction(7, 3), fraction(3, 1)}) {
    const mpq_class old(source);
    const mpz_class expected(source.get_num() / source.get_den());
    if (!fits<T>(expected)) {
      continue;
    }
    const Result status = source == expected  ? V_EQ
                          : source < expected ? V_LT
                                              : V_GT;
    for (Rounding_Dir direction :
         {ROUND_IGNORE | ROUND_STRICT_RELATION,
          ROUND_NOT_NEEDED | ROUND_STRICT_RELATION}) {
      if (round_not_needed(direction) && source.get_den() != 1) {
        continue;
      }
      T native = T(11);
      Checked_Integer<T> checked;
      checked.raw_value() = T(11);
      if (assign_r(native, source, direction) != status ||
          exact(native) != expected ||
          assign_r(checked, source, direction) != status ||
          exact(checked.raw_value()) != expected || source != old) {
        return false;
      }
      if (assign_r(native, mpq_class(3), ROUND_UP) != V_EQ ||
          native != T(3) ||
          assign_r(checked, mpq_class(3), ROUND_UP) != V_EQ ||
          checked.raw_value() != T(3)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000164 Checks strict delegated rational truncation and
    valid exactness requests for every native and checked integral
   destination. */
bool
strict_rational_truncation_preserves_definite_relations() {
  return strict_rational_type<char>() &&
         strict_rational_type<signed char>() &&
         strict_rational_type<unsigned char>() &&
         strict_rational_type<short>() &&
         strict_rational_type<unsigned short>() &&
         strict_rational_type<int>() &&
         strict_rational_type<unsigned int>() &&
         strict_rational_type<long>() &&
         strict_rational_type<unsigned long>() &&
         strict_rational_type<long long>() &&
         strict_rational_type<unsigned long long>();
}

/*!
  \brief Run the integerconversionspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000164
  @verifies PPL-SPEC-000165
  @verifies PPL-SPEC-000166
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the integerconversionspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000161
  @verifies PPL-SPEC-000162
  @verifies PPL-SPEC-000163
  @verifies PPL-SPEC-000164
  @verifies PPL-SPEC-000165
  @verifies PPL-SPEC-000166
*/
int
main() {
  const Test tests[] = {
    {"native_and_checked_integral_values",
     native_and_checked_integral_values},
    {"unbounded_integer_values", unbounded_integer_values},
    {"directed_rational_values", directed_rational_values},
    {"lazy_rational_values", lazy_rational_values},
    {"checked_integral_range_outcomes", checked_integral_range_outcomes},
    {"checked_rational_range_outcomes", checked_rational_range_outcomes},

    {"strict_rational_truncation_preserves_definite_relations",
     strict_rational_truncation_preserves_definite_relations},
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
