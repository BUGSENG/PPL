/* Finite scalar sign and ordering tests.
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
#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;
namespace PPL = Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000575
*/
template <typename T>
struct Observed_Policy : Check_Overflow_Policy<T> {
  inline static unsigned calls = 0;

  /*! \brief
    Count and reject an unexpected comparison-handler invocation.

    The unnamed arithmetic status is deliberately ignored.

    \exception std::runtime_error
    This handler is called.

    @verifies PPL-SPEC-000575
  */
  static void
  handle_result(Result) {
    ++calls;
    throw std::runtime_error("comparison handler");
  }
};

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename I>
mpq_class
exact_integer(I value) {
  using U = std::make_unsigned_t<I>;
  U magnitude = static_cast<U>(value);
  const bool negative = std::numeric_limits<I>::is_signed && value < I(0);
  if (negative) {
    magnitude = static_cast<U>(U(0) - magnitude);
  }
  mpz_class result(0);
  for (unsigned bit = std::numeric_limits<U>::digits; bit != 0; --bit) {
    result <<= 1;
    if ((magnitude >> (bit - 1)) & U(1)) {
      ++result;
    }
  }
  if (negative) {
    result = -result;
  }
  return mpq_class(result);
}

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename T>
mpq_class
exact(const T& source) {
  if constexpr (std::is_integral_v<T>) {
    return exact_integer(source);
  } else if constexpr (std::is_same_v<T, mpz_class>) {
    return mpq_class(source);
  } else if constexpr (std::is_same_v<T, mpq_class>) {
    return source;
  } else {
    if (source == T(0)) {
      return mpq_class(0);
    }
    const bool negative = source < T(0);
    int exponent;
    T mantissa = std::frexp(negative ? -source : source, &exponent);
    mpz_class significand(0);
    const int precision = std::numeric_limits<T>::digits;
    for (int i = 0; i < precision; ++i) {
      mantissa *= T(2);
      significand <<= 1;
      if (mantissa >= T(1)) {
        ++significand;
        mantissa -= T(1);
      }
    }
    if (negative) {
      significand = -significand;
    }
    const int power = exponent - precision;
    mpq_class result;
    if (power >= 0) {
      result.get_num() = significand << power;
      result.get_den() = 1;
    } else {
      result.get_num() = significand;
      result.get_den() = mpz_class(1) << -power;
    }
    result.canonicalize();
    return result;
  }
}

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename T, typename Policy>
mpq_class
exact(const Checked_Number<T, Policy>& source) {
  return exact(source.raw_value());
}

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename Function>
bool
exact_types(Function function) {
  return function.template operator()<char>() &&
         function.template operator()<signed char>() &&
         function.template operator()<unsigned char>() &&
         function.template operator()<short>() &&
         function.template operator()<unsigned short>() &&
         function.template operator()<int>() &&
         function.template operator()<unsigned int>() &&
         function.template operator()<long>() &&
         function.template operator()<unsigned long>() &&
         function.template operator()<long long>() &&
         function.template operator()<unsigned long long>() &&
         function.template operator()<mpz_class>() &&
         function.template operator()<mpq_class>();
}

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename T>
std::vector<T>
corpus() {
  std::vector<T> result{T(0), T(1), T(2)};
  if constexpr (std::is_integral_v<T>) {
    result.push_back(std::numeric_limits<T>::max());
    result.push_back(T(std::numeric_limits<T>::max() - 1));
    result.push_back(std::numeric_limits<T>::min());
    if constexpr (std::numeric_limits<T>::is_signed) {
      result.push_back(T(-1));
      result.push_back(T(std::numeric_limits<T>::min() + 1));
    }
  } else {
    const mpz_class huge((mpz_class(1) << 1024) + 1);
    result.push_back(T(-1));
    result.push_back(T(huge));
    result.push_back(T(-huge));
    if constexpr (std::is_same_v<T, mpq_class>) {
      result.push_back(mpq_class(7, 3));
      result.push_back(mpq_class(-7, 3));
      mpq_class near;
      near.get_num() = huge;
      near.get_den() = huge - 2;
      near.canonicalize();
      result.push_back(near);
      near = -near;
      result.push_back(near);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename X, typename Y>
bool
named_relations(const X& x, const Y& y, int ordering) {
  const int comparison = PPL::cmp(x, y);
  return (comparison < 0) == (ordering < 0) &&
         (comparison > 0) == (ordering > 0) &&
         PPL::equal(x, y) == (ordering == 0) &&
         PPL::not_equal(x, y) == (ordering != 0) &&
         PPL::less_than(x, y) == (ordering < 0) &&
         PPL::less_or_equal(x, y) == (ordering <= 0) &&
         PPL::greater_than(x, y) == (ordering > 0) &&
         PPL::greater_or_equal(x, y) == (ordering >= 0);
}

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename X, typename Y>
bool
checked_operators(const X& x, const Y& y, int ordering) {
  return PPL::operator==(x, y) == (ordering == 0) &&
         PPL::operator!=(x, y) == (ordering != 0) &&
         PPL::operator<(x, y) == (ordering < 0) &&
         PPL::operator<=(x, y) == (ordering <= 0) &&
         PPL::operator>(x, y) == (ordering > 0) &&
         PPL::operator>=(x, y) == (ordering >= 0);
}

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename X, typename Y>
bool
value_pair(const X& x, const Y& y) {
  const mpq_class left(exact(x)), right(exact(y));
  const mpz_class cross_left(left.get_num() * right.get_den());
  const mpz_class cross_right(right.get_num() * left.get_den());
  const int expected = cross_left < cross_right   ? -1
                       : cross_left > cross_right ? 1
                                                  : 0;
  using Left_Policy = Observed_Policy<X>;
  using Right_Policy = Observed_Policy<Y>;
  Left_Policy::calls = 0;
  Right_Policy::calls = 0;
  Checked_Number<X, Left_Policy> checked_x;
  Checked_Number<Y, Right_Policy> checked_y;
  checked_x.raw_value() = x;
  checked_y.raw_value() = y;
  if (!named_relations(x, y, expected) ||
      !named_relations(checked_x, y, expected) ||
      !named_relations(x, checked_y, expected) ||
      !named_relations(checked_x, checked_y, expected) ||
      !checked_operators(checked_x, y, expected) ||
      !checked_operators(x, checked_y, expected) ||
      !checked_operators(checked_x, checked_y, expected)) {
    return false;
  }
  return exact(x) == left && exact(y) == right && exact(checked_x) == left &&
         exact(checked_y) == right && Left_Policy::calls == 0 &&
         Right_Policy::calls == 0;
}

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename X, typename Y>
bool
exact_type_pair() {
  for (const X& x : corpus<X>()) {
    for (const Y& y : corpus<Y>()) {
      if (!value_pair(x, y)) {
        std::cerr << __PRETTY_FUNCTION__ << " values=" << exact(x) << ','
                  << exact(y) << '\n';
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000575 Checks exact cross-type ordering for all
    integer/GMP pairs, raw/checked forms, named relations and operators. */
bool
exact_ordering() {
  return exact_types([]<typename X>() {
    return exact_types([]<typename Y>() {
      return exact_type_pair<X, Y>();
    });
  });
}

/*! @verifies PPL-SPEC-000575 Checks every sign and same-object relation,
    including native minima/maxima and signed fractional numerators. */
bool
exact_signs_and_identity() {
  return exact_types([]<typename T>() {
    using Policy = Observed_Policy<T>;
    Policy::calls = 0;
    for (const T& value : corpus<T>()) {
      const mpq_class rational(exact(value));
      const int expected = rational.get_num() < 0   ? -1
                           : rational.get_num() > 0 ? 1
                                                    : 0;
      Checked_Number<T, Policy> checked;
      checked.raw_value() = value;
      if (PPL::sgn(value) != expected || PPL::sgn(checked) != expected ||
          !named_relations(value, value, 0) ||
          !named_relations(checked, checked, 0) ||
          !checked_operators(checked, checked, 0) ||
          exact(checked) != rational || Policy::calls != 0) {
        return false;
      }
    }
    return true;
  });
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename F>
std::vector<F>
floating_corpus() {
  const int precision = std::numeric_limits<F>::digits;
  const F unit = std::ldexp(F(1), precision);
  return {F(0),
          -F(0),
          F(1),
          F(-1),
          F(0.1),
          F(-0.1),
          std::nextafter(F(1), F(2)),
          std::nextafter(F(-1), F(-2)),
          std::numeric_limits<F>::denorm_min(),
          -std::numeric_limits<F>::denorm_min(),
          std::numeric_limits<F>::min(),
          -std::numeric_limits<F>::min(),
          std::numeric_limits<F>::max(),
          -std::numeric_limits<F>::max(),
          unit,
          -unit,
          std::nextafter(unit, std::numeric_limits<F>::infinity()),
          std::ldexp(F(1), 63),
          -std::ldexp(F(1), 63)};
}

/*!
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
template <typename F, typename E>
bool
mixed_type_pair() {
  std::vector<E> exact_values(corpus<E>());
  std::vector<F> floating_values(floating_corpus<F>());
  if constexpr (std::is_integral_v<E>) {
    using U = std::make_unsigned_t<E>;
    const mpz_class lower(
      exact_integer(std::numeric_limits<E>::min()).get_num());
    const mpz_class upper(
      exact_integer(std::numeric_limits<E>::max()).get_num());
    const mpz_class boundary(mpz_class(1) << std::numeric_limits<F>::digits);
    for (int offset : {-1, 0, 1}) {
      const mpz_class positive(boundary + offset);
      for (const mpz_class& integer : {positive, mpz_class(-positive)}) {
        if (integer < lower || integer > upper) {
          continue;
        }
        const bool negative = integer < 0;
        const mpz_class magnitude(negative ? mpz_class(-integer) : integer);
        U bits = 0;
        for (unsigned bit = 0; bit < std::numeric_limits<U>::digits; ++bit) {
          if (mpz_tstbit(magnitude.get_mpz_t(), bit)) {
            bits = static_cast<U>(bits | static_cast<U>(U(1) << bit));
          }
        }
        E value;
        if (negative) {
          if (integer == lower) {
            value = std::numeric_limits<E>::min();
          } else {
            value = static_cast<E>(-static_cast<E>(bits));
          }
        } else {
          value = static_cast<E>(bits);
        }
        if (exact_integer(value).get_num() != integer) {
          return false;
        }
        exact_values.push_back(value);
      }
    }
    const F edge = std::ldexp(F(1), std::numeric_limits<E>::digits);
    for (F boundary_value : {edge, -edge}) {
      floating_values.push_back(boundary_value);
      floating_values.push_back(
        std::nextafter(boundary_value, std::numeric_limits<F>::infinity()));
      floating_values.push_back(
        std::nextafter(boundary_value, -std::numeric_limits<F>::infinity()));
    }
  }
  if constexpr (std::is_same_v<E, mpz_class> ||
                std::is_same_v<E, mpq_class>) {
    const mpz_class boundary(mpz_class(1) << std::numeric_limits<F>::digits);
    exact_values.push_back(E(boundary - 1));
    exact_values.push_back(E(boundary + 1));
    if constexpr (std::is_same_v<E, mpq_class>) {
      exact_values.push_back(mpq_class(1, 10));
      exact_values.push_back(mpq_class(-1, 10));
    }
  }
  for (F floating : floating_values) {
    for (const E& other : exact_values) {
      if (!value_pair(floating, other) || !value_pair(other, floating)) {
        std::cerr << __PRETTY_FUNCTION__ << " values=" << exact(floating)
                  << ',' << exact(other) << '\n';
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000576 Checks exact rational oracles for all mixed
    floating/exact pairs, both argument orders, signed zero and range edges.
 */
bool
mixed_ordering() {
  const int previous = std::fegetround();
  if (std::fesetround(FE_UPWARD) != 0) {
    return false;
  }
  bool result = true;
#if PPL_SUPPORTED_FLOAT
  result = result && exact_types([]<typename E>() {
             return mixed_type_pair<float, E>();
           });
#endif
#if PPL_SUPPORTED_DOUBLE
  result = result && exact_types([]<typename E>() {
             return mixed_type_pair<double, E>();
           });
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = result && exact_types([]<typename E>() {
             return mixed_type_pair<long double, E>();
           });
#endif
  const bool restored = std::fesetround(previous) == 0;
  return result && restored;
}

#endif

/*!
  \brief Run the scalarorderingspec1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the scalarorderingspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000575
  @verifies PPL-SPEC-000576
*/
int
main() {
  const Test tests[] = {
    {"exact_ordering", exact_ordering},
    {"exact_signs_and_identity", exact_signs_and_identity},
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
    {"mixed_ordering", mixed_ordering},
#endif
  };
  const int original = std::fegetround();
  bool passed = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    for (const Test& test : tests) {
      bool result = false;
      try {
        result = test.function();
      } catch (const std::exception& error) {
        std::cerr << test.name << ": " << error.what() << '\n';
      }
      if (!result || std::fegetround() != mode) {
        std::cerr << test.name << " failed in hardware mode " << mode << '\n';
        passed = false;
      }
    }
  }
  if (std::fesetround(original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
