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
site: http://bugseng.com/products/ppl/ . */

#include "ppl-config.h"
#include "fpu_defs.hh"
#if PPL_CAN_CONTROL_FPU
namespace {

constexpr int platform_down = PPL_FPU_DOWNWARD;
constexpr int platform_up = PPL_FPU_UPWARD;
} // namespace
#endif
#include "ppl_test.hh"
#include <array>
#include <cfenv>
#include <cmath>
#include <limits>

namespace {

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
    empty.u.number = value;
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
DO_TEST(active_direction_integral_rounding);
DO_TEST(original_infinite_product_signs);
END_MAIN
