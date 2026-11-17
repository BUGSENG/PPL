/* Numerical result and rounding protocol tests.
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
#include "fpu_defs.hh"
#if PPL_CAN_CONTROL_FPU
namespace {

/*!
  @verifies PPL-SPEC-001637
*/
constexpr int platform_down = PPL_FPU_DOWNWARD;
/*!
  @verifies PPL-SPEC-001637
*/
constexpr int platform_up = PPL_FPU_UPWARD;
} // namespace
#endif
#include "ppl_test.hh"
#include <array>
#include <cstddef>
#include <cstring>
#include <type_traits>
#include <cfenv>
#include <cmath>
#include <limits>

namespace {

/*!
  @verifies PPL-SPEC-001637
*/
template <typename T>
bool
native_type() {
  const T inf = std::numeric_limits<T>::infinity();
  const T denorm = std::numeric_limits<T>::denorm_min();
  const T minimum = std::numeric_limits<T>::min();
  const T maximum = std::numeric_limits<T>::max();
  static_assert(std::numeric_limits<T>::radix == 2);
  const T largest_subnormal = minimum - denorm;
  const T high_spacing = std::ldexp(T(1),
                                   std::numeric_limits<T>::max_exponent
                                     - std::numeric_limits<T>::digits);
  const T epsilon = std::numeric_limits<T>::epsilon();
  struct Neighbors {
    T value;
    T previous;
    T next;
  };
  // Every expression below is exactly representable.  At a binade's lower
  // boundary the spacing below is half the spacing above; subnormals have
  // constant spacing denorm.  Signed zero retains the direction of approach.
  const Neighbors cases[] = {
    {T(0), -denorm, denorm},
    {T(-0.0), -denorm, denorm},
    {denorm, T(0), T(2) * denorm},
    {-denorm, -T(2) * denorm, T(-0.0)},
    {minimum, largest_subnormal, minimum + denorm},
    {-minimum, -minimum - denorm, -largest_subnormal},
    {largest_subnormal, minimum - T(2) * denorm, minimum},
    {-largest_subnormal, -minimum, -minimum + T(2) * denorm},
    {maximum, maximum - high_spacing, inf},
    {-maximum, -inf, -maximum + high_spacing},
    {T(1), T(1) - epsilon / T(2), T(1) + epsilon},
    {T(-1), -T(1) - epsilon, -T(1) + epsilon / T(2)},
    {inf, maximum, inf},
    {-inf, -inf, -maximum}
  };
  for (const Neighbors& neighbors : cases) {
    const T value = neighbors.value;
    Float<T> wrapper(value);
    if (wrapper.value() != value ||
        std::signbit(wrapper.value()) != std::signbit(value)) {
      return false;
    }
    Float<T> empty;
    empty = Float<T>(value);
    if (empty.value() != value) {
      return false;
    }
    if (value != -inf) {
      T previous = value;
      Checked::pred_float(previous);
      const T oracle = neighbors.previous;
      if (previous != oracle ||
          std::signbit(previous) != std::signbit(oracle)) {
        nout << "predecessor: source=" << value << " expected=" << oracle
             << " computed=" << previous << " type bytes=" << sizeof(T)
             << '\n';
        return false;
      }
    }
    if (value != inf) {
      T next = value;
      Checked::succ_float(next);
      const T oracle = neighbors.next;
      if (next != oracle || std::signbit(next) != std::signbit(oracle)) {
        nout << "successor: source=" << value << " expected=" << oracle
             << " computed=" << next << " type bytes=" << sizeof(T)
             << '\n';
        return false;
      }
    }
  }
  const T value = T(1.25);
#if PPL_CAN_CONTROL_FPU
  const auto before = fpu_get_rounding_direction();
#endif
  Checked::limit_precision(value);
  const auto materialized = Checked::materialize_native_value(value);
#if PPL_CAN_CONTROL_FPU
  return materialized == value && before == fpu_get_rounding_direction();
#else
  return materialized == value;
#endif
}

/*!
  @verifies PPL-SPEC-001637
*/
template <typename T>
bool
binary_storage_roundtrips() {
  using Binary = typename Float<T>::Binary;
  static_assert(alignof(Float<T>) >= alignof(T));
  static_assert(alignof(Float<T>) >= alignof(Binary));
  const T values[] = {T(0), T(-0.0), T(1.25), T(-1.25),
                      std::numeric_limits<T>::denorm_min(),
                      std::numeric_limits<T>::min(),
                      std::numeric_limits<T>::max(),
                      std::numeric_limits<T>::infinity(),
                      -std::numeric_limits<T>::infinity(),
                      std::numeric_limits<T>::quiet_NaN()};
  for (const T value : values) {
    Float<T> original(value);
    Float<T> copy;
    copy.u.binary = original.u.binary;
    const T result = copy.value();
    if (std::isnan(value)) {
      if (!std::isnan(result) || !copy.u.binary.is_nan()) {
        return false;
      }
    } else if (result != value ||
               std::signbit(result) != std::signbit(value)) {
      return false;
    }
    copy.u.binary.negate();
    const T negative = copy.value();
    if (!std::isnan(value) &&
        (negative != -value ||
         std::signbit(negative) == std::signbit(value))) {
      return false;
    }
    if constexpr (std::is_same_v<Binary, float_intel_double_extended>) {
      // Populate only ABI padding with arbitrary bytes. Classification must
      // still read precisely the 80 numerical bits of the native value.
      std::array<unsigned char, sizeof(T)> bytes;
      std::memcpy(bytes.data(), &value, sizeof(T));
      constexpr auto significand = offsetof(Binary, lsp);
#ifdef PPL_WORDS_BIGENDIAN
      constexpr auto exponent = offsetof(Binary, msp) + sizeof(uint16_t);
#else
      constexpr auto exponent = offsetof(Binary, msp);
#endif
      for (std::size_t i = 0; i != sizeof(T); ++i) {
        if (!((i >= significand && i < significand + sizeof(uint64_t)) ||
              (i >= exponent && i < exponent + sizeof(uint16_t)))) {
          bytes[i] = 0xa5;
        }
      }
      T padded;
      std::memcpy(&padded, bytes.data(), sizeof(T));
      Float<T> from_padded(padded);
      if (from_padded.u.binary.msp != original.u.binary.msp ||
          from_padded.u.binary.lsp != original.u.binary.lsp ||
          (from_padded.u.binary.msp & 0xffff0000U) != 0) {
        return false;
      }
      // High bits of the descriptor's exponent word are not native value bits.
      from_padded.u.binary.msp |= 0xa5a50000U;
      const T restored = from_padded.value();
      if (std::isnan(value) ? !std::isnan(restored)
                           : (restored != value ||
                              std::signbit(restored) != std::signbit(value))) {
        return false;
      }
    }
  }
  // A quiet NaN payload is a stored encoding, not an arithmetic result.
  // Exercise a nondefault payload in both native/binary directions.
  Float<T> payload(std::numeric_limits<T>::quiet_NaN());
  if constexpr (requires { payload.u.binary.word; }) {
    payload.u.binary.word |= 1U;
  } else {
    payload.u.binary.lsp |= 1U;
  }
  Float<T> restored(payload.value());
  if (!restored.u.binary.is_nan()) {
    return false;
  }
  if constexpr (requires { payload.u.binary.word; }) {
    if (restored.u.binary.word != payload.u.binary.word) {
      return false;
    }
  } else if (restored.u.binary.lsp != payload.u.binary.lsp ||
             restored.u.binary.msp != payload.u.binary.msp) {
    return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001637 */
bool
padded_representation_copies() {
#if PPL_SUPPORTED_DOUBLE && PPL_CXX_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_DOUBLE
  using Binary = Float<double>::Binary;
  struct Padded_Native {
    double value;
    std::byte padding[sizeof(double)];
  };
  struct Padded_Binary {
    Binary value;
    std::byte padding[sizeof(double)];
  };
  const Padded_Native padded{1.25, {}};
  union Native_Storage {
    Padded_Native native_storage;
    Binary binary;
  };
  Native_Storage storage{.binary = {}};
  Float_Impl::store_native(storage, padded);
  const Binary bits = storage.binary;
  const Float<double> expected(1.25);
  if (bits.msp != expected.u.binary.msp || bits.lsp != expected.u.binary.lsp) {
    return false;
  }
  const auto native = Float_Impl::load_native<Padded_Native>(storage);
  union Binary_Storage {
    double native_storage;
    Padded_Binary binary;
  };
  Binary_Storage descriptor{.binary = {}};
  Float_Impl::store_native(descriptor, 1.25);
  if (native.value != 1.25 ||
      Float_Impl::load_native<double>(descriptor) != 1.25) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001637 */
bool
standard_representation_access() {
#if PPL_SUPPORTED_FLOAT
  if (!binary_storage_roundtrips<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!binary_storage_roundtrips<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!binary_storage_roundtrips<long double>()) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001637 */
bool
storage_and_neighbors() {
#if PPL_SUPPORTED_FLOAT
  if (!native_type<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!native_type<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native_type<long double>()) {
    return false;
  }
#endif
  return true;
}

/*! @verifies PPL-SPEC-001637 */
bool
active_direction_integral_rounding() {
#if PPL_CAN_CONTROL_FPU
  const auto original = fpu_get_rounding_direction();
  bool correct = true;
  for (int mode : {platform_down, platform_up}) {
    fpu_set_rounding_direction(
      static_cast<fpu_rounding_direction_type>(mode));
    const double positive = mode == platform_up ? 2 : 1;
    const double negative = mode == platform_up ? -1 : -2;
#if PPL_SUPPORTED_FLOAT && PPL_HAVE_DECL_RINTF
    correct = correct && Checked::round_to_integer(1.25F) == positive &&
              Checked::round_to_integer(-1.25F) == negative;
#endif
#if PPL_SUPPORTED_DOUBLE
    correct = correct && Checked::round_to_integer(1.25) == positive &&
              Checked::round_to_integer(-1.25) == negative;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE &&                                             \
  (PPL_HAVE_DECL_RINTL || (defined(__i386__) && defined(__GNUC__)))
    correct = correct && Checked::round_to_integer(1.25L) == positive &&
              Checked::round_to_integer(-1.25L) == negative;
#endif
    correct = correct && int(fpu_get_rounding_direction()) == mode;
  }
  fpu_set_rounding_direction(original);
  return correct;
#else
  return true;
#endif
}

/*! @verifies PPL-SPEC-000521 @verifies PPL-SPEC-000522 */
bool
original_infinite_product_signs() {
#if PPL_SUPPORTED_DOUBLE
  using P = Extended_Number_Policy;
  const double inf = std::numeric_limits<double>::infinity();
  const double nan = std::numeric_limits<double>::quiet_NaN();
  const double large = std::numeric_limits<double>::max();
  for (double first : {inf, -inf, 2.0, -2.0}) {
    for (double second : {inf, -inf, 2.0, -2.0, 0.0, -0.0, nan}) {
      const bool infinite_factor =
        (std::isinf(first) && second != 0 && !std::isnan(second)) ||
        (std::isinf(second) && first != 0);
      const int expected =
        infinite_factor
          ? (std::signbit(first) != std::signbit(second) ? -1 : 1)
          : 0;
      if (Checked::infinite_product_sign_float<P, P>(first, second) !=
          expected) {
        return false;
      }
    }
  }
  if (Checked::infinite_product_sign_float<P, P>(large, large) != 0 ||
      Checked::infinite_product_sign_float<P, P>(0.0, inf) != 0 ||
      Checked::infinite_product_sign_float<P, P>(nan, inf) != 0) {
    return false;
  }
#endif
  return true;
}
} // namespace

BEGIN_MAIN
DO_TEST(storage_and_neighbors);
DO_TEST(standard_representation_access);
DO_TEST(padded_representation_copies);
DO_TEST(active_direction_integral_rounding);
DO_TEST(original_infinite_product_signs);
END_MAIN
