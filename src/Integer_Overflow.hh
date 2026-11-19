/* Native integer arithmetic with overflow reporting.
   Copyright (C) 2001-2010 Roberto Bagnara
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

#ifndef PPL_INTEGER_OVERFLOW_HH
#define PPL_INTEGER_OVERFLOW_HH 1

#include <cstdint>
#include <limits>
#include <type_traits>

#include "compiler.hh"

namespace Parma_Polyhedra_Library {
namespace Checked {
namespace Integer_Overflow {

// Internal same-storage primitives for the eleven standard native integer
// types (excluding bool). True reports an out-of-range mathematical result;
// the output always contains its low N bits. Input/output aliasing is valid.
// This does not apply policy-reserved endpoints, rounding, or result handlers.
// C++20 and the native representation assumptions of C_Integer apply.
/*! @satisfies PPL-SPEC-001663 */
template <typename T> using Unsigned = std::make_unsigned_t<T>;
// Avoid signed int promotion of uint16_t multiplication.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Implements the portable or selected builtin native integer overflow
    primitives without evaluating undefined signed arithmetic.
  \tparam T Admitted T type used by the selected operation.
  @satisfies PPL-SPEC-001663
*/
#endif
/* @satisfies PPL-SPEC-001663 */
template <typename T>
using Carrier = std::conditional_t<(sizeof(Unsigned<T>) < sizeof(unsigned)),
                                   unsigned, Unsigned<T>>;

// Same-storage integer primitives. Always write the result modulo 2^N,
// including on overflow. C++20's signed conversion preserves those low bits.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Implements the portable or selected builtin native integer overflow
    primitives without evaluating undefined signed arithmetic.
  \tparam T Admitted T type used by the selected operation.
  \param x Left operand of the comparison or arithmetic operation.
  \param y Right operand of the comparison or arithmetic operation.
  \param out Receives the low bits of the mathematical result, also on
    overflow.
  \return True if the mathematical result is outside the native integer
    range.
  @satisfies PPL-SPEC-001663
*/
#endif
/* @satisfies PPL-SPEC-001663 */
template <typename T>
constexpr bool
portable_add(T x, T y, T &out) noexcept {
  using U = Unsigned<T>;
  using P = Carrier<T>;
  const U ux = static_cast<U>(x), uy = static_cast<U>(y);
  const U result = static_cast<U>(P(ux) + P(uy));
  out = static_cast<T>(result);
  if constexpr (std::is_signed_v<T>) {
    constexpr U sign = U(1) << std::numeric_limits<T>::digits;
    return ((ux ^ result) & (uy ^ result) & sign) != 0;
  } else {
    return result < ux;
  }
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Implements the portable or selected builtin native integer overflow
    primitives without evaluating undefined signed arithmetic.
  \tparam T Admitted T type used by the selected operation.
  \param x Left operand of the comparison or arithmetic operation.
  \param y Right operand of the comparison or arithmetic operation.
  \param out Receives the low bits of the mathematical result, also on
    overflow.
  \return True if the mathematical result is outside the native integer
    range.
  @satisfies PPL-SPEC-001663
*/
#endif
/* @satisfies PPL-SPEC-001663 */
template <typename T>
constexpr bool
portable_sub(T x, T y, T &out) noexcept {
  using U = Unsigned<T>;
  using P = Carrier<T>;
  const U ux = static_cast<U>(x), uy = static_cast<U>(y);
  const U result = static_cast<U>(P(ux) - P(uy));
  out = static_cast<T>(result);
  if constexpr (std::is_signed_v<T>) {
    constexpr U sign = U(1) << std::numeric_limits<T>::digits;
    return ((ux ^ uy) & (ux ^ result) & sign) != 0;
  } else {
    return ux < uy;
  }
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Implements the portable or selected builtin native integer overflow
    primitives without evaluating undefined signed arithmetic.
  \tparam T Admitted T type used by the selected operation.
  \param x Left operand of the comparison or arithmetic operation.
  \param y Right operand of the comparison or arithmetic operation.
  \param out Receives the low bits of the mathematical result, also on
    overflow.
  \return True if the mathematical result is outside the native integer
    range.
  @satisfies PPL-SPEC-001663
*/
#endif
/* @satisfies PPL-SPEC-001663 */
template <typename T>
constexpr bool
portable_mul(T x, T y, T &out) noexcept {
  using U = Unsigned<T>;
  using P = Carrier<T>;
  const U ux = static_cast<U>(x), uy = static_cast<U>(y);
  out = static_cast<T>(static_cast<U>(P(ux) * P(uy)));
  if constexpr (std::is_signed_v<T>) {
    constexpr U sign = U(1) << std::numeric_limits<T>::digits;
    const bool negative = (x < 0) != (y < 0);
    const U ax = x < 0 ? static_cast<U>(P(0) - P(ux)) : ux;
    const U ay = y < 0 ? static_cast<U>(P(0) - P(uy)) : uy;
    const U limit = negative ? sign : static_cast<U>(sign - U(1));
    return ay != 0 && ax > limit / ay;
  } else {
    return uy != 0 && ux > (std::numeric_limits<U>::max)() / uy;
  }
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Implements the portable or selected builtin native integer overflow
    primitives without evaluating undefined signed arithmetic.
  \tparam T Admitted T type used by the selected operation.
  \param x Left operand of the comparison or arithmetic operation.
  \param y Right operand of the comparison or arithmetic operation.
  \param out Receives the low bits of the mathematical result, also on
    overflow.
  \return True if the mathematical result is outside the native integer
    range.
  @satisfies PPL-SPEC-001663
*/
#endif
/* @satisfies PPL-SPEC-001663 */
template <typename T>
constexpr bool
add(T x, T y, T &out) noexcept {
#if PPL_HAVE_BUILTIN_ADD_OVERFLOW
  return __builtin_add_overflow(x, y, &out);
#else
  return portable_add(x, y, out);
#endif
}
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Implements the portable or selected builtin native integer overflow
    primitives without evaluating undefined signed arithmetic.
  \tparam T Admitted T type used by the selected operation.
  \param x Left operand of the comparison or arithmetic operation.
  \param y Right operand of the comparison or arithmetic operation.
  \param out Receives the low bits of the mathematical result, also on
    overflow.
  \return True if the mathematical result is outside the native integer
    range.
  @satisfies PPL-SPEC-001663
*/
#endif
/* @satisfies PPL-SPEC-001663 */
template <typename T>
constexpr bool
sub(T x, T y, T &out) noexcept {
#if PPL_HAVE_BUILTIN_SUB_OVERFLOW
  return __builtin_sub_overflow(x, y, &out);
#else
  return portable_sub(x, y, out);
#endif
}
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Implements the portable or selected builtin native integer overflow
    primitives without evaluating undefined signed arithmetic.
  \tparam T Admitted T type used by the selected operation.
  \param x Left operand of the comparison or arithmetic operation.
  \param y Right operand of the comparison or arithmetic operation.
  \param out Receives the low bits of the mathematical result, also on
    overflow.
  \return True if the mathematical result is outside the native integer
    range.
  @satisfies PPL-SPEC-001663
*/
#endif
/* @satisfies PPL-SPEC-001663 */
template <typename T>
constexpr bool
mul(T x, T y, T &out) noexcept {
#if PPL_HAVE_BUILTIN_MUL_OVERFLOW
#if defined(__i386__) || defined(__x86_64__)
  // Retain cheap zero and negation cases for full-width x86 products.
  if constexpr (sizeof(T) == 8) {
    if (y == T(0)) {
      out = T(0);
      return false;
    }
    if constexpr (std::is_signed_v<T>) {
      if (y == T(-1)) {
        return sub(T(0), x, out);
      }
    }
  }
#endif
  return __builtin_mul_overflow(x, y, &out);
#else
  return portable_mul(x, y, out);
#endif
}

} // namespace Integer_Overflow
} // namespace Checked
} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_INTEGER_OVERFLOW_HH)
