/* Finite scalar selection, predicates and native bit-mask tests.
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
#include "math_utilities_defs.hh"
#include <algorithm>
#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>
#include <type_traits>
#include <vector>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000914
*/
template <typename T, bool Checked = true>
struct No_Handler_Policy : Check_Overflow_Policy<T> {
  static constexpr bool convertible = false, check_overflow = Checked;
};

/*!
  @verifies PPL-SPEC-000914
*/
template <typename N>
struct Number_Info {
  using Raw = N;

  /*!
    @verifies PPL-SPEC-000913
    @verifies PPL-SPEC-000914
    @verifies PPL-SPEC-000915
  */
  static Raw&
  raw(N& n) {
    return n;
  }

  /*!
    @verifies PPL-SPEC-000914
  */
  static const Raw&
  raw(const N& n) {
    return n;
  }
};

/*!
  @verifies PPL-SPEC-000914
*/
template <typename T, typename Policy>
struct Number_Info<Checked_Number<T, Policy>> {
  using Raw = T;

  /*!
    @verifies PPL-SPEC-000913
    @verifies PPL-SPEC-000914
    @verifies PPL-SPEC-000915
  */
  static T&
  raw(Checked_Number<T, Policy>& n) {
    return n.raw_value();
  }

  /*!
    @verifies PPL-SPEC-000914
  */
  static const T&
  raw(const Checked_Number<T, Policy>& n) {
    return n.raw_value();
  }
};

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
template <typename I>
mpz_class
integer(I value) {
  using U = std::make_unsigned_t<I>;
  const bool negative = std::numeric_limits<I>::is_signed && value < I(0);
  const U bits = static_cast<U>(value);
  U magnitude = negative ? static_cast<U>(U(0) - bits) : bits;
  mpz_class answer(0);
  for (int bit = 0; bit != std::numeric_limits<U>::digits; ++bit) {
    if ((magnitude & U(1)) != 0) {
      mpz_setbit(answer.get_mpz_t(), bit);
    }
    magnitude = static_cast<U>(magnitude >> 1);
  }
  return negative ? mpz_class(-answer) : answer;
}

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
template <typename R>
mpq_class
rational(const R& value) {
  if constexpr (std::is_same_v<R, mpq_class>) {
    return value;
  } else if constexpr (std::is_same_v<R, mpz_class>) {
    return mpq_class(value);
  } else if constexpr (std::is_integral_v<R>) {
    return mpq_class(integer(value));
  } else {
    if (value == R(0)) {
      return mpq_class(0);
    }
    int exponent = 0;
    R fraction = std::frexp(std::abs(value), &exponent);
    mpz_class numerator(0), denominator(1);
    for (int bit = 0; bit != std::numeric_limits<R>::digits; ++bit) {
      numerator *= 2;
      fraction *= R(2);
      if (fraction >= R(1)) {
        ++numerator;
        fraction -= R(1);
      }
    }
    exponent -= std::numeric_limits<R>::digits;
    if (exponent >= 0) {
      mpz_mul_2exp(numerator.get_mpz_t(), numerator.get_mpz_t(), exponent);
    } else {
      mpz_mul_2exp(denominator.get_mpz_t(), denominator.get_mpz_t(),
                   -exponent);
    }
    if (std::signbit(value)) {
      numerator = -numerator;
    }
    mpq_class answer(numerator, denominator);
    answer.canonicalize();
    return answer;
  }
}

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
template <typename R>
bool
same_representation(const R& x, const R& y) {
  if (x != y) {
    return false;
  }
  if constexpr (std::is_floating_point_v<R>) {
    return std::signbit(x) == std::signbit(y);
  } else if constexpr (std::is_same_v<R, mpq_class>) {
    return x.get_num() == y.get_num() && x.get_den() == y.get_den();
  } else {
    return true;
  }
}

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
template <typename R>
std::vector<R>
corpus() {
  if constexpr (std::is_integral_v<R>) {
    std::vector<R> values{R(0),
                          R(1),
                          R(2),
                          R(3),
                          R(7),
                          std::numeric_limits<R>::min(),
                          std::numeric_limits<R>::max()};
    if constexpr (std::numeric_limits<R>::is_signed) {
      for (R v : {R(-1), R(-2), R(-3), R(-7),
                  R(std::numeric_limits<R>::min() + R(1))}) {
        values.push_back(v);
      }
    }
    if constexpr (std::numeric_limits<std::make_unsigned_t<R>>::digits <= 8) {
      for (unsigned n = 0;
           n != (1U << std::numeric_limits<std::make_unsigned_t<R>>::digits);
           ++n) {
        if (std::find(values.begin(), values.end(), static_cast<R>(n)) ==
            values.end()) {
          values.push_back(static_cast<R>(n));
        }
      }
    }
    return values;
  } else if constexpr (std::is_same_v<R, mpz_class>) {
    mpz_class h(1);
    mpz_mul_2exp(h.get_mpz_t(), h.get_mpz_t(), 257);
    return {R(0),  R(1), R(-1), R(2),  R(-2), R(7),
            R(-7), h,    -h,    h + 1, -h - 1};
  } else if constexpr (std::is_same_v<R, mpq_class>) {
    mpz_class h(1);
    mpz_mul_2exp(h.get_mpz_t(), h.get_mpz_t(), 257);
    return {R(0),     R(1),    R(-1),    R(2),        R(-2),        R(7, 2),
            R(-7, 2), R(1, 3), R(-1, 3), R(h + 1, h), R(-h - 1, h), R(h)};
  } else {
    const R limit = std::numeric_limits<R>::max();
    return {R(0),
            std::copysign(R(0), R(-1)),
            R(1),
            R(-1),
            R(2),
            R(-2),
            R(3),
            R(-3),
            R(3.5),
            R(-3.5),
            limit,
            -limit,
            std::numeric_limits<R>::min(),
            -std::numeric_limits<R>::min(),
            std::numeric_limits<R>::denorm_min(),
            -std::numeric_limits<R>::denorm_min(),
            std::nextafter(R(1), R(2)),
            std::nextafter(R(1), R(0))};
  }
}

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
template <typename N>
bool
selection_type() {
  using Info = Number_Info<N>;
  using R = typename Info::Raw;
  N x, y;
  static_assert(std::is_same_v<decltype(min_assign(x, y)), void>);
  static_assert(std::is_same_v<decltype(max_assign(x, y)), void>);
  const auto values = corpus<R>();
  for (const R& a : values) {
    for (const R& b : values) {
      const mpq_class qa = rational(a), qb = rational(b);
      for (bool maximum : {false, true}) {
        Info::raw(x) = a;
        Info::raw(y) = b;
        const R wanted = (maximum ? qa < qb : qa > qb) ? b : a;
        if (maximum) {
          max_assign(x, y);
        } else {
          min_assign(x, y);
        }
        if (!same_representation(Info::raw(x), wanted) ||
            !same_representation(Info::raw(y), b)) {
          return false;
        }
        Info::raw(x) = R(19);
        if (!same_representation(Info::raw(y), b)) {
          return false;
        }
        Info::raw(x) = a;
        if (maximum) {
          max_assign(x, x);
        } else {
          min_assign(x, x);
        }
        if (!same_representation(Info::raw(x), a)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
template <typename N>
bool
predicates_type() {
  using Info = Number_Info<N>;
  using R = typename Info::Raw;
  N x, y;
  static_assert(std::is_same_v<decltype(is_even(x)), bool>);
  static_assert(std::is_same_v<decltype(is_additive_inverse(x, y)), bool>);
  const auto values = corpus<R>();
  for (const R& a : values) {
    Info::raw(x) = a;
    const mpq_class qa = rational(a);
    const bool even = qa.get_den() == 1 && mpz_even_p(qa.get_num_mpz_t());
    if (is_even(x) != even || !same_representation(Info::raw(x), a)) {
      return false;
    }
    for (const R& b : values) {
      Info::raw(y) = b;
      const mpq_class sum(qa + rational(b));
      if (is_additive_inverse(x, y) != (sum == 0) ||
          !same_representation(Info::raw(x), a) ||
          !same_representation(Info::raw(y), b)) {
        return false;
      }
    }
    if (is_additive_inverse(x, x) != (qa == 0) ||
        !same_representation(Info::raw(x), a)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
template <typename R>
bool
unchecked_predicate_forms() {
  using N = Checked_Number<R, No_Handler_Policy<R, false>>;
  N x, y;
  for (const R& a : corpus<R>()) {
    x.raw_value() = a;
    const mpq_class qa = rational(a);
    const bool even = qa.get_den() == 1 && mpz_even_p(qa.get_num_mpz_t());
    if (is_even(x) != even || !same_representation(x.raw_value(), a)) {
      return false;
    }
    x.raw_value() = R(0);
    y.raw_value() = a;
    if (is_additive_inverse(x, y) != (qa == 0) || x.raw_value() != R(0) ||
        !same_representation(y.raw_value(), a)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
template <typename I>
bool
mask_type() {
  static_assert(std::is_same_v<decltype(low_bits_mask<I>(0)), I>);
  mpz_class power(1);
  for (unsigned n = 0; n != unsigned(std::numeric_limits<I>::digits); ++n) {
    const I actual = low_bits_mask<I>(n);
    mpz_class bits(0);
    I remaining(actual);
    for (unsigned bit = 0; bit != unsigned(std::numeric_limits<I>::digits);
         ++bit) {
      if ((remaining & I(1)) != 0) {
        mpz_setbit(bits.get_mpz_t(), bit);
      }
      remaining = static_cast<I>(remaining >> 1);
    }
    if (bits != power - 1 || remaining != I(0)) {
      return false;
    }
    power *= 2;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
template <typename I>
bool
integer_type() {
  using N = Checked_Number<I, No_Handler_Policy<I>>;
  return selection_type<I>() && selection_type<N>() && predicates_type<I>() &&
         predicates_type<N>() && unchecked_predicate_forms<I>() &&
         mask_type<I>();
}

/*! @verifies PPL-SPEC-000913
    @verifies PPL-SPEC-000914
    @verifies PPL-SPEC-000915 Checks all standard integer widths, endpoint
    parity/inverse oracles, all eight-bit payloads, policy capabilities,
    aliases, source preservation and every admitted mask exponent. */
bool
native_utilities() {
  return integer_type<char>() && integer_type<signed char>() &&
         integer_type<unsigned char>() && integer_type<short>() &&
         integer_type<unsigned short>() && integer_type<int>() &&
         integer_type<unsigned int>() && integer_type<long>() &&
         integer_type<unsigned long>() && integer_type<long long>() &&
         integer_type<unsigned long long>();
}

/*! @verifies PPL-SPEC-000913
    @verifies PPL-SPEC-000914 Checks multi-limb integers, canonical
    fractions, mathematical zero-sum/even predicates and copied ownership. */
bool
gmp_utilities() {
  return selection_type<mpz_class>() && selection_type<mpq_class>() &&
         selection_type<
           Checked_Number<mpz_class, No_Handler_Policy<mpz_class>>>() &&
         selection_type<
           Checked_Number<mpq_class, No_Handler_Policy<mpq_class>>>() &&
         predicates_type<mpz_class>() && predicates_type<mpq_class>() &&
         predicates_type<
           Checked_Number<mpz_class, No_Handler_Policy<mpz_class>>>() &&
         predicates_type<
           Checked_Number<mpq_class, No_Handler_Policy<mpq_class>>>() &&
         unchecked_predicate_forms<mpz_class>() &&
         unchecked_predicate_forms<mpq_class>();
}

/*! @verifies PPL-SPEC-000913 Checks raw native floating ordering,
    tie-preserved zero signs and same-object selection independently
    of availability of the PPL rounded floating kernels. */
bool
raw_floating_selection() {
  return selection_type<float>() && selection_type<double>() &&
         selection_type<long double>();
}

/*!
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
*/
template <typename F>
bool
floating_type() {
  using N = Checked_Number<F, No_Handler_Policy<F>>;
  return selection_type<N>() && predicates_type<F>() &&
         predicates_type<N>() && unchecked_predicate_forms<F>();
}

/*! @verifies PPL-SPEC-000913
    @verifies PPL-SPEC-000914 Checks supported checked floating formats,
    literal signed zero/fractions, exact dyadic parity oracles and
    handler/default independence with required upward hardware setup. */
bool
floating_utilities() {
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

/*! @verifies PPL-SPEC-000915 Checks the configured optional128
    capability without assuming a general public128 scalar backend. */
bool
extended_masks() {
#if defined(__SIZEOF_INT128__)
  if constexpr (std::numeric_limits<__int128>::is_specialized &&
                std::numeric_limits<unsigned __int128>::is_specialized) {
    return mask_type<__int128>() && mask_type<unsigned __int128>();
  }
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-000914
*/
template <typename N>
bool
finite_inverse_entry_type() {
  using Info = Number_Info<N>;
  using I = typename Info::Raw;
  std::vector<I> values{I(0), I(1), I(2), I(7),
                        std::numeric_limits<I>::max()};
  if constexpr (std::numeric_limits<I>::is_signed) {
    values.push_back(std::numeric_limits<I>::min());
    values.push_back(I(-1));
    values.push_back(I(-2));
    values.push_back(I(-7));
    values.push_back(I(-std::numeric_limits<I>::max()));
  }
  for (I a : values) {
    for (I b : values) {
      N x, y;
      Info::raw(x) = a;
      Info::raw(y) = b;
      const mpz_class sum(integer(a) + integer(b));
      if (is_additive_inverse(x, y) != (sum == 0) || Info::raw(x) != a ||
          Info::raw(y) != b) {
        return false;
      }
      if (is_additive_inverse(y, x) != (sum == 0) || Info::raw(x) != a ||
          Info::raw(y) != b) {
        return false;
      }
    }
    N x;
    Info::raw(x) = a;
    if (is_additive_inverse(x, x) != (a == I(0)) || Info::raw(x) != a) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000914
*/
template <typename I>
bool
inverse_endpoint_type() {
  return finite_inverse_entry_type<I>() &&
         finite_inverse_entry_type<
           Checked_Number<I, No_Handler_Policy<I>>>() &&
         finite_inverse_entry_type<
           Checked_Number<I, No_Handler_Policy<I, false>>>() &&
         finite_inverse_entry_type<
           Checked_Number<I, Checked_Number_Transparent_Policy<I>>>();
}

/*! @verifies PPL-SPEC-000914 Checks mathematical zero sums at signed minima
    and unsigned positive endpoints without requiring a representable
   negation.
 */
bool
bounded_inverse_endpoints() {
  return inverse_endpoint_type<char>() &&
         inverse_endpoint_type<signed char>() &&
         inverse_endpoint_type<unsigned char>() &&
         inverse_endpoint_type<short>() &&
         inverse_endpoint_type<unsigned short>() &&
         inverse_endpoint_type<int>() &&
         inverse_endpoint_type<unsigned int>() &&
         inverse_endpoint_type<long>() &&
         inverse_endpoint_type<unsigned long>() &&
         inverse_endpoint_type<long long>() &&
         inverse_endpoint_type<unsigned long long>();
}

/*!
  @verifies PPL-SPEC-000914
*/
template <bool Infinity, bool Nan>
struct Inverse_Special_Policy : Check_Overflow_Policy<int> {
  static constexpr bool has_infinity = Infinity, has_nan = Nan;
};

/*!
  @verifies PPL-SPEC-000914
*/
template <bool Infinity, bool Nan>
bool
inverse_special_type() {
  using P = Inverse_Special_Policy<Infinity, Nan>;
  using N = Checked_Number<int, P>;
  const int minimum = Checked::Extended_Int<P, int>::min;
  const int maximum = Checked::Extended_Int<P, int>::max;
  for (int a : {0, 1, -1, minimum, maximum}) {
    for (int b : {0, 1, -1, minimum, maximum}) {
      N x, y;
      x.raw_value() = a;
      y.raw_value() = b;
      const mpz_class sum(integer(a) + integer(b));
      if (is_additive_inverse(x, y) != (sum == 0) || x.raw_value() != a ||
          y.raw_value() != b) {
        return false;
      }
    }
  }
  if constexpr (Infinity) {
    N infinity, finite;
    infinity.raw_value() = std::numeric_limits<int>::max();
    finite.raw_value() = Nan ? -maximum : -std::numeric_limits<int>::max();
    if (is_additive_inverse(infinity, finite) ||
        is_additive_inverse(finite, infinity)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000914 Checks finite inverse relations under reserved
    endpoint policies. Infinity-versus-finite cases separately check retained
    backend compatibility and receive no finite-contract outcome credit.
 */
bool
special_policy_inverse_controls() {
  return inverse_special_type<true, false>() &&
         inverse_special_type<false, true>() &&
         inverse_special_type<true, true>();
}

} // namespace

/*!
  \brief Run the scalarutilitiesspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000913
  @verifies PPL-SPEC-000914
  @verifies PPL-SPEC-000915
*/
int
main() {
  const int original = std::fegetround();
  bool passed = true;
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    if (!native_utilities() || !gmp_utilities() ||
        !raw_floating_selection() || !extended_masks() ||
        !bounded_inverse_endpoints() || !special_policy_inverse_controls() ||
        std::fegetround() != mode) {
      std::cerr << "scalar utilities failed in hardware mode " << mode
                << '\n';
      passed = false;
    }
  }
  if (std::fesetround(FE_UPWARD) != 0) {
    return 1;
  }
  if (!floating_utilities() || std::fegetround() != FE_UPWARD) {
    std::cerr << "floating utilities failed\n";
    passed = false;
  }
  if (std::fesetround(original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
