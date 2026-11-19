/* Exact scalar extraction into configured integer components.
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
#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000919
*/
template <typename R>
struct No_Handler : Check_Overflow_Policy<R> {
  static constexpr bool convertible = false;
};

/*!
  @verifies PPL-SPEC-000919
*/
template <typename T>
struct Scalar {
  using Raw = T;
  static constexpr bool checked = false;
};

/*!
  @verifies PPL-SPEC-000919
*/
template <typename R, typename P>
struct Scalar<Checked_Number<R, P>> {
  using Raw = R;
  static constexpr bool checked = true;
};

/* @verifies PPL-SPEC-000919 */
template <typename T>
typename Scalar<T>::Raw&
storage(T& value) {
  if constexpr (Scalar<T>::checked) {
    return value.raw_value();
  } else {
    return value;
  }
}

/*!
  @verifies PPL-SPEC-000919
*/
template <typename T>
const typename Scalar<T>::Raw&
storage(const T& value) {
  if constexpr (Scalar<T>::checked) {
    return value.raw_value();
  } else {
    return value;
  }
}

/*!
  @verifies PPL-SPEC-000919
*/
mpq_class
fraction(const mpz_class& n, const mpz_class& d) {
  mpq_class q;
  q.get_num() = n;
  q.get_den() = d;
  q.canonicalize();
  return q;
}

/*!
  @verifies PPL-SPEC-000919
*/
template <typename R>
mpq_class
exact(const R& v) {
  if constexpr (std::is_integral_v<R>) {
    return mpq_class(mpz_class(std::to_string(v)));
  } else if constexpr (std::is_same_v<R, mpz_class>) {
    return mpq_class(v);
  } else if constexpr (std::is_same_v<R, mpq_class>) {
    return v;
  } else {
    if (v == 0) {
      return mpq_class(0);
    }
    const bool negative = std::signbit(v);
    int exponent = 0;
    R bits = std::frexp(negative ? -v : v, &exponent);
    mpz_class n = 0, d = 1;
    for (int i = 0; i < std::numeric_limits<R>::digits; ++i) {
      bits *= R(2);
      n <<= 1;
      if (bits >= R(1)) {
        ++n;
        bits -= R(1);
      }
    }
    const int shift = exponent - std::numeric_limits<R>::digits;
    if (shift >= 0) {
      n <<= unsigned(shift);
    } else {
      d <<= unsigned(-shift);
    }
    if (negative) {
      n = -n;
    }
    return fraction(n, d);
  }
}

/*!
  @verifies PPL-SPEC-000919
*/
Coefficient
coefficient(long value) {
  Coefficient result;
#ifdef PPL_GMP_INTEGERS
  result = value;
#else
  using Raw = std::remove_reference_t<decltype(result.raw_value())>;
  result.raw_value() = static_cast<Raw>(value);
#endif
  return result;
}

/*!
  @verifies PPL-SPEC-000919
*/
mpz_class
exact_coefficient(const Coefficient& value) {
#ifdef PPL_GMP_INTEGERS
  return value;
#else
  return mpz_class(std::to_string(value.raw_value()));
#endif
}

/*!
  @verifies PPL-SPEC-000919
*/
bool
fits(const mpz_class& value) {
#ifdef PPL_GMP_INTEGERS
  (void)value;
  return true;
#else
  using R = std::remove_reference_t<
    decltype(std::declval<Coefficient&>().raw_value())>;
  return value >= mpz_class(std::to_string(std::numeric_limits<R>::min())) &&
         value <= mpz_class(std::to_string(std::numeric_limits<R>::max()));
#endif
}

/*!
  @verifies PPL-SPEC-000919
*/
template <typename T>
bool
source_case(const T& source) {
  static_assert(
    std::is_same_v<decltype(numer_denom(std::declval<const T&>(),
                                        std::declval<Coefficient&>(),
                                        std::declval<Coefficient&>())),
                   void>);
  using R = typename Scalar<T>::Raw;
  const mpq_class q = exact(storage(source));
  const bool numerator_fits = fits(q.get_num()),
             denominator_fits = fits(q.get_den());
#if defined(PPL_NATIVE_INTEGERS)
  if (!numerator_fits || !denominator_fits) {
    return true;
  }
#endif
  Coefficient n = coefficient(11), d = coefficient(13);
  const int direction = std::fegetround();
  bool caught = false;
  bool negative_zero = false;
  if constexpr (std::is_floating_point_v<R>) {
    negative_zero = std::signbit(storage(source));
  }
  try {
    numer_denom(source, n, d);
  } catch (const std::overflow_error&) {
    caught = true;
  }
  if (caught != (!numerator_fits || !denominator_fits) ||
      exact(storage(source)) != q || std::fegetround() != direction) {
    return false;
  }
  if constexpr (std::is_floating_point_v<R>) {
    if (std::signbit(storage(source)) != negative_zero) {
      return false;
    }
  }
  if (caught) {
    if (!numerator_fits && exact_coefficient(d) != 13) {
      return false;
    }
    if (numerator_fits && exact_coefficient(n) != q.get_num()) {
      return false;
    }
    n = coefficient(7);
    d = coefficient(9);
    return exact_coefficient(n) == 7 && exact_coefficient(d) == 9;
  }
  mpz_class gcd;
  mpz_gcd(gcd.get_mpz_t(), q.get_num().get_mpz_t(), q.get_den().get_mpz_t());
  return exact_coefficient(n) == q.get_num() &&
         exact_coefficient(d) == q.get_den() && exact_coefficient(d) > 0 &&
         gcd == 1;
}

/*!
  @verifies PPL-SPEC-000919
*/
template <typename R>
bool
native_type() {
  const std::array<R, 7> values{
    {R(0), R(1), R(7), std::numeric_limits<R>::min(),
     std::numeric_limits<R>::max(), R(19), R(63)}};
  for (R value : values) {
    Checked_Number<R, No_Handler<R>> checked;
    checked.raw_value() = value;
    if (!source_case(value) || !source_case(checked)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000919 Checks all standard integer source types,
 * complete ranges, checked-source capability and early component overflow. */
bool
integral_sources() {
  return native_type<char>() && native_type<signed char>() &&
         native_type<unsigned char>() && native_type<short>() &&
         native_type<unsigned short>() && native_type<int>() &&
         native_type<unsigned int>() && native_type<long>() &&
         native_type<unsigned long>() && native_type<long long>() &&
         native_type<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000919
*/
template <typename F>
bool
floating_type() {
  const F values[] = {F(0),
                      -F(0),
                      F(0.5),
                      F(-0.5),
                      F(0.125),
                      F(-0.125),
                      std::ldexp(F(1), -7),
                      std::ldexp(F(-1), -7),
                      F(0.1),
                      F(-0.1),
                      std::nextafter(F(1), F(2)),
                      std::numeric_limits<F>::min(),
                      std::numeric_limits<F>::max(),
                      std::numeric_limits<F>::denorm_min()};
  for (F value : values) {
    Checked_Number<F, No_Handler<F>> checked;
    checked.raw_value() = value;
    if (!source_case(value) || !source_case(checked)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000919 Checks exact binary components, signed zero,
 * second-output overflow and configured floating availability. */
bool
floating_sources() {
  bool passed = true;
#if PPL_SUPPORTED_FLOAT
  passed = floating_type<float>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed = floating_type<double>() && passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = floating_type<long double>() && passed;
#endif
  return passed;
}

/*! @verifies PPL-SPEC-000919 Checks large unbounded integer sources,
 * canonical checked rationals and partial output failures. */
bool
gmp_sources() {
  mpz_class huge = 1;
  huge <<= 4096;
  huge += 7;
  for (const mpz_class& value :
       std::array<mpz_class, 5>{{0, 7, -7, huge, -huge}}) {
    Checked_Number<mpz_class, No_Handler<mpz_class>> checked;
    checked.raw_value() = value;
    if (!source_case(value) || !source_case(checked)) {
      return false;
    }
  }
  const mpq_class values[] = {fraction(0, 1), fraction(1, 3),
                              fraction(-7, 128), fraction(huge, 3),
                              fraction(1, huge)};
  for (const auto& value : values) {
    Checked_Number<mpq_class, No_Handler<mpq_class>> checked;
    checked.raw_value() = value;
    if (!source_case(checked) ||
        checked.raw_value().get_num() != value.get_num() ||
        checked.raw_value().get_den() != value.get_den()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000919 Checks copied entry values for each borrowed
 * integral output alias while the other output remains distinct. */
bool
borrowed_integral_aliases() {
  for (long entry : {-101L, -7L, 0L, 1L, 7L, 101L}) {
    for (bool source_is_numerator : {false, true}) {
      Coefficient source = coefficient(entry), other = coefficient(13);
      const Coefficient& borrowed = source;
      if (source_is_numerator) {
        numer_denom(borrowed, source, other);
      } else {
        numer_denom(borrowed, other, source);
      }
      if (exact_coefficient(source) != (source_is_numerator ? entry : 1) ||
          exact_coefficient(other) != (source_is_numerator ? 1 : entry)) {
        return false;
      }
    }
  }
#ifdef PPL_GMP_INTEGERS
  for (bool source_is_numerator : {false, true}) {
    Checked_Number<mpz_class, No_Handler<mpz_class>> source;
    source.raw_value() = -7;
    Coefficient other = 13;
    if (source_is_numerator) {
      numer_denom(source, source.raw_value(), other);
    } else {
      numer_denom(source, other, source.raw_value());
    }
    if (source.raw_value() != (source_is_numerator ? -7 : 1) ||
        other != (source_is_numerator ? 1 : -7)) {
      return false;
    }
  }
#endif
  return true;
}
} // namespace

/*!
  \brief Run the scalarcomponentsspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000919
*/
int
main() {
  std::fenv_t original;
  if (std::fegetenv(&original) != 0) {
    return 1;
  }
  bool passed = true;
  const std::array<bool (*)(), 4> groups{{integral_sources, floating_sources,
                                          gmp_sources,
                                          borrowed_integral_aliases}};
  for (int direction :
       {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(direction) != 0) {
      return 1;
    }
    for (std::size_t n = 0; n < groups.size(); ++n) {
      if (!groups[n]()) {
        std::cerr << "scalar components group " << n + 1 << " failed in mode "
                  << direction << '\n';
        passed = false;
      }
    }
  }
  if (std::fesetenv(&original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
