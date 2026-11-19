/* Extended scalar ordering with an independent unordered/infinity table.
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
#include <cstring>
#include <iostream>
#include <limits>
#include <type_traits>
#include <vector>
using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000920
*/
enum Kind {
  MINUS_INF,
  NEGATIVE,
  ZERO,
  POSITIVE,
  PLUS_INF,
  NAN_VALUE
};

/*!
  @verifies PPL-SPEC-000920
*/
template <typename R, bool Infinity = true, bool Nan = true>
struct No_Handler : Check_Overflow_Policy<R> {
  static constexpr bool convertible = false, has_infinity = Infinity,
                        has_nan = Nan;
};

/* @verifies PPL-SPEC-000920 */
template <typename R>
using Extended = Checked_Number<R, No_Handler<R>>;

/*!
  @verifies PPL-SPEC-000920
*/
template <typename T>
struct Scalar {
  using Raw = T;
  using Policy = Check_Overflow_Policy<T>;
  static constexpr bool checked = false;
};

/*!
  @verifies PPL-SPEC-000920
*/
template <typename R, typename P>
struct Scalar<Checked_Number<R, P>> {
  using Raw = R;
  using Policy = P;
  static constexpr bool checked = true;
};

/*!
  @verifies PPL-SPEC-000920
*/
template <typename T>
typename Scalar<T>::Raw&
storage(T& x) {
  if constexpr (Scalar<T>::checked) {
    return x.raw_value();
  } else {
    return x;
  }
}

/*!
  @verifies PPL-SPEC-000920
*/
template <typename T>
bool
admits(Kind kind) {
  using R = typename Scalar<T>::Raw;
  using P = typename Scalar<T>::Policy;
  if (kind == MINUS_INF || kind == PLUS_INF) {
    return P::has_infinity;
  }
  if (kind == NAN_VALUE) {
    return P::has_nan;
  }
  if (kind == NEGATIVE && std::is_integral_v<R>) {
    return std::numeric_limits<R>::is_signed;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000920
*/
template <typename T>
void
seed(T& x, Kind kind) {
  using R = typename Scalar<T>::Raw;
  R& value = storage(x);
  if (kind == NEGATIVE || kind == ZERO || kind == POSITIVE) {
    value = kind == NEGATIVE ? -7 : kind == ZERO ? 0 : 7;
    return;
  }
  if constexpr (std::is_floating_point_v<R>) {
    value = kind == NAN_VALUE   ? std::numeric_limits<R>::quiet_NaN()
            : kind == MINUS_INF ? -std::numeric_limits<R>::infinity()
                                : std::numeric_limits<R>::infinity();
  } else if constexpr (std::is_same_v<R, mpq_class>) {
    value.get_num() = kind == MINUS_INF ? -1 : kind == PLUS_INF ? 1 : 0;
    value.get_den() = 0;
  } else {
    if (kind == MINUS_INF) {
      (void)assign_r(x, MINUS_INFINITY, ROUND_UP);
    } else if (kind == PLUS_INF) {
      (void)assign_r(x, PLUS_INFINITY, ROUND_UP);
    } else {
      (void)assign_r(x, NOT_A_NUMBER, ROUND_UP);
    }
  }
}

/*!
  @verifies PPL-SPEC-000920
*/
template <typename T>
auto
bytes(T& x, Kind kind) {
  using R = typename Scalar<T>::Raw;
  std::vector<unsigned char> result(sizeof(R));
  std::memcpy(result.data(), &storage(x), sizeof(R));
  auto append_limbs = [&](mpz_srcptr value) {
    const auto count =
      value->_mp_size < 0 ? -value->_mp_size : value->_mp_size;
    if (count != 0) {
      const auto* first =
        reinterpret_cast<const unsigned char*>(value->_mp_d);
      result.insert(result.end(), first, first + count * sizeof(mp_limb_t));
    }
  };
  if constexpr (std::is_same_v<R, mpz_class>) {
    if (kind != MINUS_INF && kind != PLUS_INF && kind != NAN_VALUE) {
      append_limbs(storage(x).get_mpz_t());
    }
  } else if constexpr (std::is_same_v<R, mpq_class>) {
    append_limbs(mpq_numref(storage(x).get_mpq_t()));
    append_limbs(mpq_denref(storage(x).get_mpq_t()));
  } else {
    (void)kind;
    (void)append_limbs;
  }
#if PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_INTEL_DOUBLE_EXTENDED &&  \
  defined(__i386__)
  // The i386 x87 object has ten value bytes followed by inactive padding.
  if constexpr (std::is_same_v<R, long double> && sizeof(R) > 10) {
    result.resize(10);
  }
#endif // PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_INTEL_DOUBLE_EXTENDED
       // && defined(__i386__)
  return result;
}

/*!
  \brief Check x87 snapshots preserve value bits and ignore padding.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001637
*/
bool
x87_snapshots_preserve_value_bits_and_ignore_padding() {
#if PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_INTEL_DOUBLE_EXTENDED &&  \
  defined(__i386__)
  long double first = 1, second = 1;
  auto* representation = reinterpret_cast<unsigned char*>(&second);
  for (std::size_t i = 10; i < sizeof(second); ++i) {
    representation[i] = static_cast<unsigned char>(i);
  }
  if (bytes(first, POSITIVE) != bytes(second, POSITIVE)) {
    return false;
  }
  // A changed significand bit must still be detected.
  representation[0] ^= 1;
  return bytes(first, POSITIVE) != bytes(second, POSITIVE);
#else  // PPL_CXX_LONG_DOUBLE_BINARY_FORMAT != PPL_FLOAT_INTEL_DOUBLE_EXTENDED
       // || !defined(__i386__)
  return true;
#endif // PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_INTEL_DOUBLE_EXTENDED
       // && defined(__i386__)
}

/*!
  @verifies PPL-SPEC-000920
*/
int
sign(int value) {
  return (value > 0) - (value < 0);
}

/*!
  @verifies PPL-SPEC-000920
*/
template <typename X, typename Y>
bool
query(X& x, Kind a, Y& y, Kind b) {
  const bool ordered = a != NAN_VALUE && b != NAN_VALUE;
  const bool eq = ordered && a == b, lt = ordered && a < b,
             gt = ordered && a > b;
  const auto before_x = bytes(x, a);
  const auto before_y = bytes(y, b);
  const int mode = std::fegetround();
  static_assert(
    std::is_same_v<decltype(Parma_Polyhedra_Library::equal(x, y)), bool>);
  static_assert(
    std::is_same_v<decltype(Parma_Polyhedra_Library::cmp(x, y)), int>);
  if (Parma_Polyhedra_Library::equal(x, y) != eq ||
      Parma_Polyhedra_Library::not_equal(x, y) == eq ||
      Parma_Polyhedra_Library::less_than(x, y) != lt ||
      Parma_Polyhedra_Library::greater_than(x, y) != gt ||
      Parma_Polyhedra_Library::less_or_equal(x, y) != (lt || eq) ||
      Parma_Polyhedra_Library::greater_or_equal(x, y) != (gt || eq)) {
    return false;
  }
  if constexpr (Scalar<X>::checked || Scalar<Y>::checked) {
    if ((x == y) != eq || (x != y) == eq || (x < y) != lt || (x > y) != gt ||
        (x <= y) != (lt || eq) || (x >= y) != (gt || eq)) {
      return false;
    }
  }
  if (ordered &&
      sign(Parma_Polyhedra_Library::cmp(x, y)) != int(gt) - int(lt)) {
    return false;
  }
  return bytes(x, a) == before_x && bytes(y, b) == before_y &&
         std::fegetround() == mode;
}

/*!
  @verifies PPL-SPEC-000920
*/
template <typename X, typename Y>
bool
pair() {
  for (Kind a : {MINUS_INF, NEGATIVE, ZERO, POSITIVE, PLUS_INF, NAN_VALUE}) {
    if (admits<X>(a)) {
      for (Kind b :
           {MINUS_INF, NEGATIVE, ZERO, POSITIVE, PLUS_INF, NAN_VALUE}) {
        if (admits<Y>(b)) {
          X x;
          Y y;
          seed(x, a);
          seed(y, b);
          if (!query(x, a, y, b)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000920
*/
template <typename T>
bool
self_and_sign() {
  for (Kind k : {MINUS_INF, NEGATIVE, ZERO, POSITIVE, PLUS_INF, NAN_VALUE}) {
    if (admits<T>(k)) {
      T x;
      seed(x, k);
      if (!query(x, k, x, k)) {
        return false;
      }
      if (k != NAN_VALUE) {
        const auto before = bytes(x, k);
        const int expected = k == MINUS_INF || k == NEGATIVE ? -1
                             : k == ZERO                     ? 0
                                                             : 1;
        if (Parma_Polyhedra_Library::sgn(x) != expected ||
            bytes(x, k) != before) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000920
*/
template <typename R>
bool
native_type() {
  using E = Extended<R>;
  using F = Checked_Number<R, No_Handler<R, false, false>>;
  using I = Checked_Number<R, No_Handler<R, true, false>>;
  using N = Checked_Number<R, No_Handler<R, false, true>>;
  if (!pair<E, E>() || !pair<E, R>() || !pair<R, E>() || !pair<E, F>() ||
      !pair<F, E>() || !pair<E, I>() || !pair<I, E>() || !pair<E, N>() ||
      !pair<N, E>() || !pair<I, N>() || !pair<N, I>() ||
      !self_and_sign<E>() || !self_and_sign<I>() || !self_and_sign<N>()) {
    return false;
  }
  for (bool plus : {false, true}) {
    E special;
    seed(special, plus ? PLUS_INF : MINUS_INF);
    R endpoint =
      plus ? std::numeric_limits<R>::max() : std::numeric_limits<R>::min();
    F finite;
    finite.raw_value() = endpoint;
    if (plus ? !(Parma_Polyhedra_Library::greater_than(special, endpoint) &&
                 Parma_Polyhedra_Library::greater_than(special, finite) &&
                 Parma_Polyhedra_Library::less_than(endpoint, special) &&
                 Parma_Polyhedra_Library::less_than(finite, special))
             : !(Parma_Polyhedra_Library::less_than(special, endpoint) &&
                 Parma_Polyhedra_Library::less_than(special, finite) &&
                 Parma_Polyhedra_Library::greater_than(endpoint, special) &&
                 Parma_Polyhedra_Library::greater_than(finite, special))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000920 Checks advertised native-integer specials,
 * finite interpretations of reserved patterns and handler/default-free
 * predicates. */
bool
native_ordering() {
  return native_type<char>() && native_type<signed char>() &&
         native_type<unsigned char>() && native_type<short>() &&
         native_type<unsigned short>() && native_type<int>() &&
         native_type<unsigned int>() && native_type<long>() &&
         native_type<unsigned long>() && native_type<long long>() &&
         native_type<unsigned long long>();
}

/*! @verifies PPL-SPEC-000920 Checks admitted GMP infinity/NaN
 * representations, self aliases and mixed exact-storage classes. */
bool
gmp_ordering() {
  using Z = Extended<mpz_class>;
  using Q = Extended<mpq_class>;
  return pair<Z, Z>() && pair<Q, Q>() && pair<Z, Q>() && pair<Q, Z>() &&
         pair<Z, int>() && pair<int, Z>() && pair<Q, unsigned long>() &&
         pair<unsigned long, Q>() && pair<Z, Extended<unsigned char>>() &&
         pair<Extended<unsigned char>, Z>() && self_and_sign<Z>() &&
         self_and_sign<Q>();
}

/*!
  @verifies PPL-SPEC-000920
*/
template <typename F>
bool
floating_type() {
  using E = Extended<F>;
  using Z = Extended<mpz_class>;
  using Q = Extended<mpq_class>;
  return pair<E, E>() && pair<E, F>() && pair<F, E>() && pair<F, F>() &&
         pair<E, Z>() && pair<Z, E>() && pair<E, Q>() && pair<Q, E>() &&
         pair<F, Z>() && pair<Z, F>() && pair<F, mpz_class>() &&
         pair<mpz_class, F>() && pair<F, mpq_class>() &&
         pair<mpq_class, F>() && pair<E, Extended<unsigned char>>() &&
         pair<Extended<unsigned char>, E>() && self_and_sign<E>() &&
         self_and_sign<F>();
}

/*! @verifies PPL-SPEC-000920 Checks quiet native NaNs, infinities and mixed
 * native/exact scalar representations without FPU setup. */
bool
floating_ordering() {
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
#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE
  passed = pair<Extended<float>, Extended<double>>() &&
           pair<Extended<double>, Extended<float>>() && passed;
#endif
#if PPL_SUPPORTED_DOUBLE && PPL_SUPPORTED_LONG_DOUBLE
  passed = pair<Extended<double>, Extended<long double>>() &&
           pair<Extended<long double>, Extended<double>>() && passed;
#endif
  return passed;
}
} // namespace

/*!
  \brief Run the extendedorderingspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000920
*/
int
main() {
  std::fenv_t original;
  if (std::fegetenv(&original) != 0) {
    return 1;
  }
  bool passed = true;
  const std::array<bool (*)(), 4> groups{
    {native_ordering, gmp_ordering, floating_ordering,
     x87_snapshots_preserve_value_bits_and_ignore_padding}};
  for (int mode : {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO}) {
    if (std::fesetround(mode) != 0) {
      return 1;
    }
    for (unsigned n = 0; n < groups.size(); ++n) {
      if (!groups[n]()) {
        std::cerr << "extended ordering group " << n + 1 << " failed in mode "
                  << mode << '\n';
        passed = false;
      }
    }
  }
  if (std::fesetenv(&original) != 0) {
    return 1;
  }
  return passed ? 0 : 1;
}
