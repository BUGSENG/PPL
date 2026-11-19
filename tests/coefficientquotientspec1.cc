/* Configured-coefficient ratios and independently checked upward scalar
bounds. Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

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
#include "floatingtestoracle.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T>
struct No_Handler : Check_Overflow_Policy<T> {
  static constexpr bool convertible = false;
};

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T>
struct No_Handler_Extended : Check_Overflow_Policy<T> {
  static constexpr bool convertible = false, has_infinity = true,
                        has_nan = true;
};

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T>
struct Scalar {
  using Raw = T;
  using Policy = Check_Overflow_Policy<T>;
  static constexpr bool checked = false;
};

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T, typename P>
struct Scalar<Checked_Number<T, P>> {
  using Raw = T;
  using Policy = P;
  static constexpr bool checked = true;
};

/*!
  @verifies PPL-SPEC-000918
*/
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
  @verifies PPL-SPEC-000918
*/
mpq_class
fraction(const mpz_class& x, const mpz_class& y) {
  mpq_class q;
  q.get_num() = x;
  q.get_den() = y;
  q.canonicalize();
  return q;
}

/*!
  @verifies PPL-SPEC-000918
*/
mpz_class
ceiling(const mpq_class& q) {
  mpz_class result, remainder;
  mpz_tdiv_qr(result.get_mpz_t(), remainder.get_mpz_t(),
              q.get_num().get_mpz_t(), q.get_den().get_mpz_t());
  if (remainder > 0) {
    ++result;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000918
*/
Coefficient
coefficient(const mpz_class& v) {
  Coefficient result;
#ifdef PPL_GMP_INTEGERS
  result = v;
#else
  using Raw = std::remove_reference_t<decltype(result.raw_value())>;
  result.raw_value() = static_cast<Raw>(v.get_si());
#endif
  return result;
}

/*!
  @verifies PPL-SPEC-000918
*/
mpz_class
exact_coefficient(const Coefficient& v) {
#ifdef PPL_GMP_INTEGERS
  return v;
#else
  return mpz_class(std::to_string(v.raw_value()));
#endif
}

/*!
  @verifies PPL-SPEC-000918
*/
std::vector<mpz_class>
values() {
  std::vector<mpz_class> v{-101, -64, -19, -9, -7, -3, -1, 0,
                           1,    2,   3,   7,  19, 63, 101};
#ifdef PPL_GMP_INTEGERS
  for (unsigned exponent : {140U, 1100U, 4096U}) {
    mpz_class huge = 1;
    huge <<= exponent;
    v.push_back(huge);
    v.push_back(-huge);
    v.push_back(huge + 1);
    v.push_back(-huge - 1);
  }
#else
  using Raw = std::remove_reference_t<
    decltype(std::declval<Coefficient&>().raw_value())>;
  const mpz_class low(std::to_string(std::numeric_limits<Raw>::min()));
  const mpz_class high(std::to_string(std::numeric_limits<Raw>::max()));
  v.push_back(low);
  v.push_back(low + 1);
  v.push_back(high - 1);
  v.push_back(high);
#endif
  return v;
}

/*!
  @verifies PPL-SPEC-000918
*/
template <typename R>
mpz_class
integer_value(R value) {
  return mpz_class(std::to_string(value));
}

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T>
std::pair<mpz_class, mpz_class>
bounds() {
  using R = typename Scalar<T>::Raw;
  using P = typename Scalar<T>::Policy;
  mpz_class lo = integer_value(std::numeric_limits<R>::min());
  mpz_class hi = integer_value(std::numeric_limits<R>::max());
  if constexpr (Scalar<T>::checked) {
    if constexpr (std::numeric_limits<R>::is_signed) {
      lo += unsigned(P::has_infinity) + unsigned(P::has_nan);
      hi -= unsigned(P::has_infinity);
    } else {
      hi -= 2 * unsigned(P::has_infinity) + unsigned(P::has_nan);
    }
  }
  return {lo, hi};
}

/*!
  @verifies PPL-SPEC-000918
*/
template <typename F>
mpq_class
exact_float(F x) {
  if (x == 0) {
    return mpq_class(0);
  }
  const bool negative = std::signbit(x);
  if (negative) {
    x = -x;
  }
  int exponent = 0;
  F significand = std::frexp(x, &exponent);
  mpz_class n = 0, d = 1;
  for (int bit = 0; bit < std::numeric_limits<F>::digits; ++bit) {
    significand *= F(2);
    n <<= 1;
    if (significand >= F(1)) {
      ++n;
      significand -= F(1);
    }
  }
  const int shift = exponent - std::numeric_limits<F>::digits;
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

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T>
bool
result_matches(T& to, const mpq_class& q) {
  using R = typename Scalar<T>::Raw;
  using P = typename Scalar<T>::Policy;
  const R& result = storage(to);
  if constexpr (std::is_integral_v<R>) {
    const auto range = bounds<T>();
    mpz_class expected = ceiling(q);
    if (expected < range.first) {
      expected = range.first;
    }
    if (expected > range.second) {
      if constexpr (P::has_infinity) {
        return is_plus_infinity(to);
      } else {
        return true;
      }
    }
    return integer_value(result) == expected;
  } else if constexpr (std::is_same_v<R, mpz_class>) {
    return result == ceiling(q);
  } else if constexpr (std::is_same_v<R, mpq_class>) {
    mpz_class gcd;
    mpz_gcd(gcd.get_mpz_t(), result.get_num().get_mpz_t(),
            result.get_den().get_mpz_t());
    return result == q && result.get_den() > 0 && gcd == 1;
  } else {
    if (std::isnan(result)) {
      return false;
    }
    if (std::isinf(result)) {
      return result > 0 && q > exact_float(std::numeric_limits<R>::max());
    }
    if (exact_float(result) < q) {
      return false;
    }
    const R previous = Floating_Test_Oracle::neighbor(
      result, -std::numeric_limits<R>::infinity());
    return std::isinf(previous) || exact_float(previous) < q;
  }
}

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T>
bool
scalar_case(const mpz_class& a, const mpz_class& b) {
  static_assert(
    std::is_same_v<decltype(div_round_up(
                     std::declval<T&>(),
                     std::declval<Coefficient_traits::const_reference>(),
                     std::declval<Coefficient_traits::const_reference>())),
                   void>);
  const Coefficient x = coefficient(a), y = coefficient(b);
  const mpq_class q = fraction(a, b);
  T output;
  storage(output) = 7;
  const int direction = std::fegetround();
  div_round_up(output, x, y);
  if (!result_matches(output, q) || exact_coefficient(x) != a ||
      exact_coefficient(y) != b || std::fegetround() != direction) {
    return false;
  }
  storage(output) = 19;
  return storage(output) == 19;
}

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T>
bool
scalar_type() {
  using R = typename Scalar<T>::Raw;
  if constexpr (std::is_floating_point_v<R>) {
    const std::array<mpz_class, 15> small{
      {-101, -64, -19, -9, -7, -3, -1, 0, 1, 2, 3, 7, 19, 63, 101}};
    for (const auto& a : small) {
      for (const auto& b : small) {
        if (b != 0 && !scalar_case<T>(a, b)) {
          return false;
        }
      }
    }
#ifdef PPL_GMP_INTEGERS
    for (unsigned exponent : {140U, 1100U, 4096U}) {
      mpz_class huge = 1;
      huge <<= exponent;
      for (int sign : {-1, 1}) {
        if (!scalar_case<T>(sign * huge, 1) ||
            !scalar_case<T>(sign * huge, 3) ||
            !scalar_case<T>(sign * huge, huge)) {
          return false;
        }
        for (int numerator : {1, 7, 64}) {
          if (!scalar_case<T>(sign * numerator, huge)) {
            return false;
          }
        }
      }
    }
#endif
  } else {
    const auto corpus = values();
    for (const mpz_class& a : corpus) {
      for (const mpz_class& b : corpus) {
        if (b != 0 && !scalar_case<T>(a, b)) {
          return false;
        }
      }
    }
  }
  const Coefficient shared = coefficient(7);
  T output;
  storage(output) = 19;
  div_round_up(output, shared, shared);
  return result_matches(output, mpq_class(1)) &&
         exact_coefficient(shared) == 7;
}

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T>
bool
integer_type() {
  return scalar_type<T>() &&
         scalar_type<Checked_Number<T, No_Handler<T>>>() &&
         scalar_type<Checked_Number<T, No_Handler_Extended<T>>>();
}

/*! @verifies PPL-SPEC-000918 Checks every native integer storage, exact
 * coefficient endpoints, policy range forwarding and absent
 * defaults/handlers. */
bool
native_integer_destinations() {
  return integer_type<char>() && integer_type<signed char>() &&
         integer_type<unsigned char>() && integer_type<short>() &&
         integer_type<unsigned short>() && integer_type<int>() &&
         integer_type<unsigned int>() && integer_type<long>() &&
         integer_type<unsigned long>() && integer_type<long long>() &&
         integer_type<unsigned long long>();
}

/*! @verifies PPL-SPEC-000918 Checks canonical exact rational answers and
 * unbounded upward integers without a bounded coefficient intermediate. */
bool
gmp_destinations() {
  return scalar_type<mpz_class>() && scalar_type<mpq_class>() &&
         scalar_type<Checked_Number<mpz_class, No_Handler<mpz_class>>>() &&
         scalar_type<Checked_Number<mpq_class, No_Handler<mpq_class>>>() &&
         scalar_type<
           Checked_Number<mpz_class, No_Handler_Extended<mpz_class>>>() &&
         scalar_type<
           Checked_Number<mpq_class, No_Handler_Extended<mpq_class>>>();
}

/*! @verifies PPL-SPEC-000918 Checks independent adjacent binary upper bounds,
 * signs, subnormal/overflow endpoints and unchanged hardware mode. */
bool
floating_destinations() {
  bool passed = true;
#if PPL_SUPPORTED_FLOAT
  passed = scalar_type<float>() &&
           scalar_type<Checked_Number<float, No_Handler<float>>>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed = scalar_type<double>() &&
           scalar_type<Checked_Number<double, No_Handler<double>>>() &&
           passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed =
    scalar_type<long double>() &&
    scalar_type<Checked_Number<long double, No_Handler<long double>>>() &&
    passed;
#endif
  return passed;
}

/*!
  @verifies PPL-SPEC-000918
*/
bool
coefficient_fits(const mpz_class& value) {
#ifdef PPL_GMP_INTEGERS
  (void)value;
  return true;
#else
  using R = std::remove_reference_t<
    decltype(std::declval<Coefficient&>().raw_value())>;
  return value >= integer_value(std::numeric_limits<R>::min()) &&
         value <= integer_value(std::numeric_limits<R>::max());
#endif
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE

/*!
  @verifies PPL-SPEC-000918
*/
template <typename F>
std::vector<mpq_class>
subnormal_quotients() {
  const int scale =
    std::numeric_limits<F>::digits - std::numeric_limits<F>::min_exponent;
  const mpq_class step(fraction(1, mpz_class(mpz_class(1) << scale)));
  const mpq_class normal(exact_float(std::numeric_limits<F>::min()));
  std::vector<mpq_class> values{0,
                                step / 3,
                                step / 2,
                                2 * step / 3,
                                step,
                                3 * step / 2,
                                2 * step,
                                7 * step,
                                normal - step,
                                normal - step / 3,
                                normal,
                                normal + step / 3,
                                mpq_class(3, 8),
                                mpq_class(1, 3),
                                1,
                                7};
  for (int exponent : {scale - 9, scale - 1, scale + 1}) {
    const mpz_class power(mpz_class(1) << exponent);
    for (int offset : {-1, 0, 1}) {
      for (int numerator : {1, 7, 64}) {
        values.push_back(fraction(numerator, mpz_class(power + offset)));
      }
    }
  }
  return values;
}

/*!
  @verifies PPL-SPEC-000918
*/
template <typename T>
bool
subnormal_quotient_type() {
  using F = typename Scalar<T>::Raw;
  const auto values = subnormal_quotients<F>();
  for (std::size_t i = 0; i != values.size(); ++i) {
    const mpz_class& numerator = values[i].get_num();
    const mpz_class& denominator = values[i].get_den();
    for (int numerator_sign : {-1, 1}) {
      for (int denominator_sign : {-1, 1}) {
        const mpz_class a(numerator_sign * numerator);
        const mpz_class b(denominator_sign * denominator);
        if (coefficient_fits(a) && coefficient_fits(b) &&
            !scalar_case<T>(a, b)) {
          std::cerr << "subnormal quotient: precision "
                    << std::numeric_limits<F>::digits << ", case " << i
                    << ", signs " << numerator_sign << ',' << denominator_sign
                    << '\n';
          return false;
        }
      }
    }
  }
  return true;
}

#endif

/*! @verifies PPL-SPEC-000918 Checks exact-rational adjacent upper bounds for
    interior subnormal ratios, signed coefficient pairs and boundary controls.
 */
bool
interior_subnormal_quotients() {
  bool passed = true;
#if PPL_SUPPORTED_FLOAT
  passed =
    subnormal_quotient_type<float>() &&
    subnormal_quotient_type<Checked_Number<float, No_Handler<float>>>() &&
    passed;
#endif
#if PPL_SUPPORTED_DOUBLE
  passed =
    subnormal_quotient_type<double>() &&
    subnormal_quotient_type<Checked_Number<double, No_Handler<double>>>() &&
    passed;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  passed = subnormal_quotient_type<long double>() &&
           subnormal_quotient_type<
             Checked_Number<long double, No_Handler<long double>>>() &&
           passed;
#endif
  return passed;
}

/*! @verifies PPL-SPEC-000918 Checks both configured destination/source
 * aliases, identical sources and all-same exact entry snapshots. */
bool
coefficient_aliases() {
  const auto corpus = values();
  for (const auto& a : corpus) {
    for (const auto& b : corpus) {
      if (b != 0) {
        const mpz_class expected = ceiling(fraction(a, b));
        if (!coefficient_fits(expected)) {
          continue;
        }
        for (bool destination_x : {false, true}) {
          Coefficient x = coefficient(a), y = coefficient(b);
          if (destination_x) {
            div_round_up(x, x, y);
          } else {
            div_round_up(y, x, y);
          }
          if (exact_coefficient(destination_x ? x : y) != expected ||
              exact_coefficient(destination_x ? y : x) !=
                (destination_x ? b : a)) {
            return false;
          }
        }
      }
    }
  }
  for (const auto& a : corpus) {
    if (a != 0) {
      Coefficient same = coefficient(a);
      div_round_up(same, same, same);
      if (exact_coefficient(same) != 1) {
        return false;
      }
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the coefficientquotientspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000918
*/
int
main() {
  std::fenv_t original;
  if (std::fegetenv(&original) != 0) {
    return 1;
  }
  const std::array<bool (*)(), 5> groups{
    {native_integer_destinations, gmp_destinations, floating_destinations,
     coefficient_aliases, interior_subnormal_quotients}};
  bool passed = true;
  for (int direction :
       {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(direction) != 0) {
      return 1;
    }
    for (std::size_t n = 0; n < groups.size(); ++n) {
      if (!groups[n]()) {
        std::cerr << "coefficient quotient group " << n + 1
                  << " failed in mode " << direction << '\n';
        passed = false;
      }
    }
  }
  if (std::fesetenv(&original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
