/* Finite checked scalar object tests.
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
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <type_traits>

using namespace Parma_Polyhedra_Library;

namespace {

template <typename T>
struct Observed_Policy : Check_Overflow_Policy<T> {
  static constexpr Rounding_Dir ROUND_DEFAULT_CONSTRUCTOR
    = static_cast<Rounding_Dir>(static_cast<unsigned>(ROUND_UP)
                               | static_cast<unsigned>(ROUND_STRICT_RELATION));
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR
    = static_cast<Rounding_Dir>(static_cast<unsigned>(ROUND_DOWN)
                               | static_cast<unsigned>(ROUND_STRICT_RELATION));
  inline static unsigned calls = 0;
  inline static Result last = V_EMPTY;
  inline static bool reject = false;
  static void handle_result(Result result) {
    ++calls; last = result;
    if (reject) throw std::runtime_error("scalar result");
  }
};

template <typename T>
bool same_value(const T& first, const T& second) {
  if (first != second) return false;
  if constexpr (std::is_floating_point_v<T>)
    if (first == T(0)) return std::signbit(first) == std::signbit(second);
  return true;
}

template <typename Function>
bool scalar_types(Function function) {
  if (!function.template operator()<char>()
      || !function.template operator()<signed char>()
      || !function.template operator()<unsigned char>()
      || !function.template operator()<short>()
      || !function.template operator()<unsigned short>()
      || !function.template operator()<int>()
      || !function.template operator()<unsigned int>()
      || !function.template operator()<long>()
      || !function.template operator()<unsigned long>()
      || !function.template operator()<long long>()
      || !function.template operator()<unsigned long long>()
      || !function.template operator()<mpz_class>()
      || !function.template operator()<mpq_class>())
    return false;
#if PPL_SUPPORTED_FLOAT
  if (!function.template operator()<float>()) return false;
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!function.template operator()<double>()) return false;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!function.template operator()<long double>()) return false;
#endif
  return true;
}

template <typename T, typename Policy>
bool copying_value(const T& literal) {
  using Number = Checked_Number<T, Policy>;
  Number source;
  if (!same_value(source.raw_value(), T(0))) return false;
  source.raw_value() = literal;
  Number copy(source), assigned;
  const Number& source_alias = source;
  if (!same_value(copy.raw_value(), literal)
      || std::addressof(copy.raw_value()) == std::addressof(source.raw_value())
      || std::addressof(assigned = source) != std::addressof(assigned)
      || !same_value(assigned.raw_value(), literal)
      || std::addressof(source = source_alias) != std::addressof(source)
      || !same_value(source.raw_value(), literal))
    return false;
  source.raw_value() = T(1);
  if (!same_value(copy.raw_value(), literal)
      || !same_value(assigned.raw_value(), literal))
    return false;
  copy.raw_value() = T(2);
  if (!same_value(assigned.raw_value(), literal)
      || source.raw_value() != T(1))
    return false;
  {
    Number ephemeral;
    ephemeral.raw_value() = literal;
    assigned = ephemeral;
  }
  return same_value(assigned.raw_value(), literal);
}

template <typename T>
bool copying_type() {
  using Policy = Observed_Policy<T>;
  Policy::calls = 0;
  const std::array<T, 3> values{{T(0), T(7), T(13)}};
  for (const T& value : values)
    if (!copying_value<T, Policy>(value)
        || !copying_value<T, Check_Overflow_Policy<T>>(value)
        || !copying_value<T, Checked_Number_Transparent_Policy<T>>(value)
        || !copying_value<T, Extended_Number_Policy>(value))
      return false;
  if constexpr (std::is_integral_v<T> || std::is_floating_point_v<T>) {
    if (!copying_value<T, Policy>(std::numeric_limits<T>::max())
        || !copying_value<T, Policy>(std::numeric_limits<T>::min()))
      return false;
  }
  if constexpr (std::is_floating_point_v<T>) {
    if (!copying_value<T, Policy>(-T(0))
        || !copying_value<T, Policy>(-std::numeric_limits<T>::max())
        || !copying_value<T, Policy>(std::numeric_limits<T>::denorm_min()))
      return false;
  }
  if constexpr (std::is_same_v<T, mpz_class>) {
    const mpz_class huge((mpz_class(1) << 8192) + 17);
    if (!copying_value<T, Policy>(huge)) return false;
  }
  if constexpr (std::is_same_v<T, mpq_class>) {
    mpq_class fraction;
    fraction.get_num() = (mpz_class(1) << 8192) + 17;
    fraction.get_den() = (mpz_class(1) << 4096) + 19;
    fraction.canonicalize();
    if (!copying_value<T, Policy>(fraction)) return false;
  }
  return Policy::calls == 0;
}

/*! @verifies PPL-SPEC-000556 Checks finite zero, deep copy, assignment,
    self-assignment, source destruction, signed zero and large GMP values. */
bool owned_values() {
  return scalar_types([]<typename T>() { return copying_type<T>(); });
}

template <typename T>
T fractional_value(unsigned numerator, unsigned denominator) {
  if constexpr (std::is_same_v<T, mpq_class>)
    return mpq_class(numerator, denominator);
  else
    return T(numerator) / T(denominator);
}

template <typename To, typename From>
bool exact_source_forms() {
  using Policy = Observed_Policy<To>;
  using Number = Checked_Number<To, Policy>;
  Policy::calls = 0;
  const From source(7);
  Number explicit_source(source, ROUND_UP), default_source(source);
  Checked_Number<From, Check_Overflow_Policy<From>> checked_source;
  checked_source.raw_value() = source;
  Number explicit_checked(checked_source, ROUND_UP);
  Number default_checked(checked_source);
  explicit_source = source;
  default_source = checked_source;
  if (explicit_source.raw_value() != To(7) || default_source.raw_value() != To(7)
      || explicit_checked.raw_value() != To(7)
      || default_checked.raw_value() != To(7) || source != From(7)
      || checked_source.raw_value() != From(7)
      || Policy::calls != 6 || Policy::last != V_EQ)
    return false;
  explicit_source.raw_value() = To(2);
  return default_source.raw_value() == To(7) && source == From(7)
    && checked_source.raw_value() == From(7);
}

template <typename T>
bool converting_type() {
  using Policy = Observed_Policy<T>;
  using Number = Checked_Number<T, Policy>;
  const mpq_class fraction(7, 2);
  const mpz_class integer(5);
  Policy::calls = 0;
  Policy::reject = false;
  const T upward = std::numeric_limits<T>::is_integer
    ? T(4) : fractional_value<T>(7, 2);
  const T downward = std::numeric_limits<T>::is_integer
    ? T(3) : fractional_value<T>(7, 2);
  const Result up_status = std::numeric_limits<T>::is_integer ? V_LT : V_EQ;
  const Result down_status = std::numeric_limits<T>::is_integer ? V_GT : V_EQ;
  Number explicit_direction(fraction, ROUND_DOWN | ROUND_STRICT_RELATION);
  if (!same_value(explicit_direction.raw_value(), downward)
      || Policy::calls != 1 || Policy::last != down_status)
    return false;
  Number default_direction(fraction);
  if (!same_value(default_direction.raw_value(), upward)
      || Policy::calls != 2 || Policy::last != up_status)
    return false;
  Number native_source(7, ROUND_UP);
  Number integer_source(integer, ROUND_UP);
  if (native_source.raw_value() != T(7) || integer_source.raw_value() != T(5)
      || Policy::calls != 4 || Policy::last != V_EQ)
    return false;
  Checked_Number<mpq_class, Extended_Number_Policy> checked_source;
  checked_source.raw_value() = fraction;
  Number converted_checked(checked_source, ROUND_UP | ROUND_STRICT_RELATION);
  if (!same_value(converted_checked.raw_value(), upward)
      || checked_source.raw_value() != fraction
      || Policy::calls != 5 || Policy::last != up_status)
    return false;
  Number default_checked(checked_source);
  if (!same_value(default_checked.raw_value(), upward)
      || Policy::calls != 6 || Policy::last != up_status)
    return false;
  Number text_explicit("7/2", ROUND_DOWN | ROUND_STRICT_RELATION);
  Number text_default("7/2");
  if (!same_value(text_explicit.raw_value(), downward)
      || !same_value(text_default.raw_value(), upward)
      || Policy::calls != 8 || Policy::last != up_status)
    return false;
  if (std::addressof(default_direction = fraction)
        != std::addressof(default_direction)
      || !same_value(default_direction.raw_value(), downward)
      || Policy::calls != 9 || Policy::last != down_status)
    return false;
  default_direction = checked_source;
  if (!same_value(default_direction.raw_value(), downward)
      || checked_source.raw_value() != fraction
      || Policy::calls != 10 || Policy::last != down_status)
    return false;
  default_direction = integer;
  default_direction = 11;
  if (default_direction.raw_value() != T(11) || integer != 5 || fraction != mpq_class(7,2)
      || Policy::calls != 12 || Policy::last != V_EQ)
    return false;
  Policy::reject = true;
  bool constructor_threw = false;
  try { Number rejected(7, ROUND_UP); }
  catch (const std::runtime_error&) { constructor_threw = true; }
  bool assignment_threw = false;
  try { default_direction = 9; }
  catch (const std::runtime_error&) { assignment_threw = true; }
  Policy::reject = false;
  default_direction.raw_value() = T(7);
  if (!constructor_threw || !assignment_threw || Policy::calls != 14
      || default_direction.raw_value() != T(7)
      || checked_source.raw_value() != fraction)
    return false;
  Policy::calls = 0;
  Number checked_downward(checked_source, ROUND_DOWN | ROUND_STRICT_RELATION);
  if (!same_value(checked_downward.raw_value(), downward)
      || checked_source.raw_value() != fraction
      || Policy::calls != 1 || Policy::last != down_status)
    return false;
  return scalar_types([]<typename From>() { return exact_source_forms<T, From>(); });
}

/*! @verifies PPL-SPEC-000557 Checks literal converted values, policies,
    directions, input strings, call counts, source preservation and exceptions. */
bool converting_values() {
  const int previous = std::fegetround();
  if (std::fesetround(FE_UPWARD) != 0) return false;
  const bool result = scalar_types([]<typename T>() { return converting_type<T>(); });
  const bool restored = std::fesetround(previous) == 0;
  return result && restored;
}

template <typename T>
bool references_type() {
  using Policy = Observed_Policy<T>;
  using Number = Checked_Number<T, Policy>;
  static_assert(std::is_same_v<decltype(std::declval<Number&>().raw_value()), T&>);
  static_assert(std::is_same_v<decltype(std::declval<const Number&>().raw_value()), const T&>);
  static_assert(std::is_same_v<decltype(raw_value(std::declval<Number&>())), T&>);
  static_assert(std::is_same_v<decltype(raw_value(std::declval<const Number&>())), const T&>);
  Policy::calls = 0;
  Number value;
  T& member = value.raw_value();
  T& free = raw_value(value);
  const Number& constant = value;
  const T& const_member = constant.raw_value();
  const T& const_free = raw_value(constant);
  if (std::addressof(member) != std::addressof(free)
      || std::addressof(member) != std::addressof(const_member)
      || std::addressof(member) != std::addressof(const_free))
    return false;
  member = T(7);
  T copied = value;
  copied = T(13);
  if (value.raw_value() != T(7) || copied != T(13)) return false;
  free = T(2);
  if (const_member != T(2) || const_free != T(2)) return false;
  Number replacement;
  replacement.raw_value() = T(11);
  value = replacement;
  if (std::addressof(value.raw_value()) != std::addressof(member)
      || member != T(11))
    return false;
  if constexpr (std::is_floating_point_v<T>) {
    member = -T(0);
    T negative_zero = value;
    if (negative_zero != T(0) || !std::signbit(negative_zero)) return false;
  }
  return Policy::calls == 0;
}

/*! @verifies PPL-SPEC-000558 Checks mutable/const reference types,
    identity, lifetime across assignment and independent permitted conversions. */
bool storage_references() {
  return scalar_types([]<typename T>() { return references_type<T>(); });
}

template <typename T, typename Policy>
bool swap_values(const T& first, const T& second) {
  using Number = Checked_Number<T, Policy>;
  Number left, right;
  left.raw_value() = first; right.raw_value() = second;
  T& left_reference = raw_value(left);
  T& right_reference = raw_value(right);
  Parma_Polyhedra_Library::swap(left, right);
  if (!same_value(left.raw_value(), second) || !same_value(right.raw_value(), first)
      || !same_value(left_reference, second) || !same_value(right_reference, first)
      || std::addressof(left_reference) != std::addressof(left.raw_value())
      || std::addressof(right_reference) != std::addressof(right.raw_value()))
    return false;
  Parma_Polyhedra_Library::swap(left, left);
  if (!same_value(left.raw_value(), second)) return false;
  Parma_Polyhedra_Library::swap(left, right);
  if (!same_value(left.raw_value(), first) || !same_value(right.raw_value(), second))
    return false;
  left_reference = T(13);
  return same_value(right.raw_value(), second);
}

template <typename T>
bool swapping_type() {
  using Policy = Observed_Policy<T>;
  Policy::calls = 0;
  if (!swap_values<T, Policy>(T(0), T(7))
      || !swap_values<T, Check_Overflow_Policy<T>>(T(2), T(11)))
    return false;
  if constexpr (std::is_floating_point_v<T>) {
    if (!swap_values<T, Policy>(-T(0), T(0))
        || !swap_values<T, Policy>(-std::numeric_limits<T>::max(),
                                  std::numeric_limits<T>::denorm_min()))
      return false;
  }
  if constexpr (std::is_integral_v<T>)
    if (!swap_values<T, Policy>(std::numeric_limits<T>::min(),
                               std::numeric_limits<T>::max()))
      return false;
  if constexpr (std::is_same_v<T, mpz_class>) {
    const mpz_class huge((mpz_class(1) << 8192) + 17);
    if (!swap_values<T, Policy>(huge, -huge)) return false;
  }
  if constexpr (std::is_same_v<T, mpq_class>) {
    const mpq_class fraction((mpz_class(1) << 4096) + 17, 19);
    if (!swap_values<T, Policy>(fraction, -fraction)) return false;
  }
  return Policy::calls == 0;
}

/*! @verifies PPL-SPEC-000559 Checks value swap, self-swap, retained
    references, no-handler policies, signed zero and allocated GMP values. */
bool value_swaps() {
  return scalar_types([]<typename T>() { return swapping_type<T>(); });
}

template <typename T>
bool memory_value(const T& literal) {
  using Policy = Observed_Policy<T>;
  using Number = Checked_Number<T, Policy>;
  Number value;
  value.raw_value() = literal;
  const T& retained = raw_value(value);
  const memory_size_type external = external_memory_in_bytes(value);
  const memory_size_type total = total_memory_in_bytes(value);
  if (external != external_memory_in_bytes(value.raw_value())
      || total != total_memory_in_bytes(value.raw_value())
      || total != sizeof(T) + external || !same_value(retained, literal)
      || std::addressof(retained) != std::addressof(value.raw_value()))
    return false;
  if constexpr (std::is_integral_v<T> || std::is_floating_point_v<T>)
    if (external != 0 || total != sizeof(T)) return false;
  Number copy(value), other;
  other.raw_value() = T(3);
  Parma_Polyhedra_Library::swap(copy, other);
  return same_value(value.raw_value(), literal)
    && same_value(other.raw_value(), literal)
    && total_memory_in_bytes(other) == sizeof(T) + external_memory_in_bytes(other);
}

template <typename T>
bool memory_type() {
  using Policy = Observed_Policy<T>;
  Policy::calls = 0;
  if (!memory_value(T(0)) || !memory_value(T(7))) return false;
  if constexpr (std::is_same_v<T, mpz_class>) {
    const mpz_class huge((mpz_class(1) << 16384) + 17);
    if (!memory_value(huge)) return false;
  }
  if constexpr (std::is_same_v<T, mpq_class>) {
    mpq_class fraction;
    fraction.get_num() = (mpz_class(1) << 16384) + 17;
    fraction.get_den() = (mpz_class(1) << 8192) + 19;
    fraction.canonicalize();
    if (!memory_value(fraction)) return false;
  }
  return Policy::calls == 0;
}

/*! @verifies PPL-SPEC-000560 Checks exact native size and the scalar
    allocation metric for large GMP values, copies and swaps. */
bool memory_queries() {
  return scalar_types([]<typename T>() { return memory_type<T>(); });
}

struct Test { const char* name; bool (*function)(); };

} // namespace

int main() {
  const Test tests[] = {
    {"owned_values", owned_values},
    {"converting_values", converting_values},
    {"storage_references", storage_references},
    {"value_swaps", value_swaps},
    {"memory_queries", memory_queries},
  };
  const int original = std::fegetround();
  bool passed = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) return 1;
    for (const Test& test : tests) {
      bool result = false;
      try { result = test.function(); }
      catch (const std::exception& error) {
        std::cerr << test.name << ": " << error.what() << '\n';
      }
      if (!result || std::fegetround() != mode) {
        std::cerr << test.name << " failed in hardware mode " << mode << '\n';
        passed = false;
      }
    }
  }
  if (std::fesetround(original) != 0) return 1;
  return passed ? 0 : 1;
}
