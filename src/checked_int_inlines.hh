/* Specialized "checked" functions for native integer numbers.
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

#ifndef PPL_CHECKED_INT_INLINES_HH
#define PPL_CHECKED_INT_INLINES_HH 1

#include "C_Integer.hh"
#include "Integer_Overflow.hh"
#include <cerrno>
#include <cstdlib>
#include <climits>
#include <cmath>
#include <limits>
#include <string>

#if !PPL_HAVE_DECL_STRTOLL
signed long long
strtoll(const char* nptr, char** endptr, int base);
#endif

#if !PPL_HAVE_DECL_STRTOULL
unsigned long long
strtoull(const char* nptr, char** endptr, int base);
#endif

namespace Parma_Polyhedra_Library {

namespace Checked {

#ifndef PPL_HAVE_INT_FAST16_T
typedef int16_t int_fast16_t;
#endif

#ifndef PPL_HAVE_INT_FAST32_T
typedef int32_t int_fast32_t;
#endif

#ifndef PPL_HAVE_INT_FAST64_T
typedef int64_t int_fast64_t;
#endif

#ifndef PPL_HAVE_UINT_FAST16_T
typedef uint16_t uint_fast16_t;
#endif

#ifndef PPL_HAVE_UINT_FAST32_T
typedef uint32_t uint_fast32_t;
#endif

#ifndef PPL_HAVE_UINT_FAST64_T
typedef uint64_t uint_fast64_t;
#endif

/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
*/
template <typename Policy, typename Type>
struct Extended_Int {
  static constexpr Type plus_infinity = C_Integer<Type>::max;
  static constexpr Type minus_infinity = ((C_Integer<Type>::min >= 0)
                                      ? (C_Integer<Type>::max - 1)
                                      : C_Integer<Type>::min);
  static constexpr Type not_a_number
  = ((C_Integer<Type>::min >= 0)
     ? (C_Integer<Type>::max - 2 * (Policy::has_infinity ? 1 : 0))
     : (C_Integer<Type>::min + (Policy::has_infinity ? 1 : 0)));
  static constexpr Type min
  = (C_Integer<Type>::min
     + ((C_Integer<Type>::min >= 0)
        ? 0
        : ((Policy::has_infinity ? 1 : 0) + (Policy::has_nan ? 1 : 0))));
  static constexpr Type max
  = (C_Integer<Type>::max
     - ((C_Integer<Type>::min >= 0)
        ? (2 * (Policy::has_infinity ? 1 : 0) + (Policy::has_nan ? 1 : 0))
        : (Policy::has_infinity ? 1 : 0)));
};

/*! \if Include_Implementation_Details
  \brief
  Reports a result below the policy's finite integer range.

  Upward rounding stores the lower finite endpoint. Other directions store
  negative infinity if admitted, otherwise return an unrepresentable result
  without a payload promise. No result handler is invoked.

  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename To>
inline Result
set_neg_overflow_int(To& to, Rounding_Dir dir) {
  if (round_up(dir)) {
    to = Extended_Int<Policy, To>::min;
    return V_LT_INF;
  }
  else {
    if constexpr (Policy::has_infinity) {
      to = Extended_Int<Policy, To>::minus_infinity;
      return V_GT_MINUS_INFINITY;
    }
    else {
      return V_GT_MINUS_INFINITY | V_UNREPRESENTABLE;
    }
  }
}

/*! \if Include_Implementation_Details
  \brief
  Reports a result above the policy's finite integer range.

  Downward rounding stores the upper finite endpoint. Other directions store
  positive infinity if admitted, otherwise return an unrepresentable result
  without a payload promise. No result handler is invoked.

  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename To>
inline Result
set_pos_overflow_int(To& to, Rounding_Dir dir) {
  if (round_down(dir)) {
    to = Extended_Int<Policy, To>::max;
    return V_GT_SUP;
  }
  else {
    if constexpr (Policy::has_infinity) {
      to = Extended_Int<Policy, To>::plus_infinity;
      return V_LT_PLUS_INFINITY;
    }
    else {
      return V_LT_PLUS_INFINITY | V_UNREPRESENTABLE;
    }
  }
}

/*! \if Include_Implementation_Details
  \brief
  Rounds below the current integer for a negative fractional remainder.

  The exact value is strictly below the current payload. Decrement it for
  downward rounding; otherwise retain it. The caller guarantees that
  decrementing is representable.

  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000242

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename To>
inline Result
round_lt_int_no_overflow(To& to, Rounding_Dir dir) {
  if (round_down(dir)) {
    --to;
    return V_GT;
  }
  return V_LT;
}

/*! \if Include_Implementation_Details
  \brief
  Rounds above the current integer for a positive fractional remainder.

  The exact value is strictly above the current payload. Increment it for
  upward rounding; otherwise retain it. The caller guarantees that
  incrementing is representable.

  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000242

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename To>
inline Result
round_gt_int_no_overflow(To& to, Rounding_Dir dir) {
  if (round_up(dir)) {
    ++to;
    return V_LT;
  }
  return V_GT;
}

/*! \if Include_Implementation_Details
  \brief
  Rounds below the current integer, checking the lower endpoint.

  The exact value is strictly below the current payload. Downward rounding
  decrements it, or selects negative infinity at the finite minimum. If
  infinity is unavailable, return unrepresentability without a payload
  promise.

  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000166

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename To>
inline Result
round_lt_int(To& to, Rounding_Dir dir) {
  if (round_down(dir)) {
    if (to == Extended_Int<Policy, To>::min) {
      if constexpr (Policy::has_infinity) {
        to = Extended_Int<Policy, To>::minus_infinity;
        return V_GT_MINUS_INFINITY;
      }
      else {
        return V_GT_MINUS_INFINITY | V_UNREPRESENTABLE;
      }
    }
    else {
      --to;
      return V_GT;
    }
  }
  return V_LT;
}

/*! \if Include_Implementation_Details
  \brief
  Rounds above the current integer, checking the upper endpoint.

  The exact value is strictly above the current payload. Upward rounding
  increments it, or selects positive infinity at the finite maximum. If
  infinity is unavailable, return unrepresentability without a payload
  promise.

  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000166

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename To>
inline Result
round_gt_int(To& to, Rounding_Dir dir) {
  if (round_up(dir)) {
    if (to == Extended_Int<Policy, To>::max) {
      if constexpr (Policy::has_infinity) {
        to = Extended_Int<Policy, To>::plus_infinity;
        return V_LT_PLUS_INFINITY;
      }
      else {
        return V_LT_PLUS_INFINITY | V_UNREPRESENTABLE;
      }
    }
    else {
      ++to;
      return V_LT;
    }
  }
  return V_GT;
}

/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, char)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, signed char)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, signed short)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, signed int)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, signed long)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, signed long long)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, unsigned char)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, unsigned short)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, unsigned int)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, unsigned long)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, unsigned long long)

/*! \if Include_Implementation_Details
  \brief
  Classifies a native integer payload under its source policy.

  Recognize admitted NaN when nan or sign is requested, then admitted
  infinities when inf is requested, then sign relative to zero when sign is
  requested. Otherwise return the unconstrained relation V_LGE. A reserved
  encoding under another policy remains an ordinary integer here.

  @satisfies PPL-SPEC-000846

  \endif

  \param v
  The value to inspect or modify.
  \param nan
  Whether to report NaN classification.
  \param inf
  Whether to report infinity classification.
  \param sign
  Whether to report the sign of a finite value.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename Type>
inline Result
classify_int(const Type v, bool nan, bool inf, bool sign) {
  if (Policy::has_nan
      && (nan || sign)
      && (v == Extended_Int<Policy, Type>::not_a_number)) {
    return V_NAN;
  }
  if (!inf && !sign) {
    return V_LGE;
  }
  if constexpr (Policy::has_infinity) {
    if (v == Extended_Int<Policy, Type>::minus_infinity) {
      return inf ? V_EQ_MINUS_INFINITY : V_LT;
    }
#if defined(__INTEL_LLVM_COMPILER) \
  && (__INTEL_LLVM_COMPILER == 20260101 || __INTEL_LLVM_COMPILER == 20260201) \
  && defined(__linux__) && defined(__x86_64__)
    Type plus_infinity = Extended_Int<Policy, Type>::plus_infinity;
    if constexpr (std::is_signed_v<Type> && sizeof(Type) == 8) {
      // These Intel releases can drop the positive-infinity comparison
      // after inlining. The empty asm makes the endpoint opaque to the
      // optimizer without emitting an instruction.
      __asm__ ("" : "+r" (plus_infinity));
    }
    if (v == plus_infinity) {
#else
    if (v == Extended_Int<Policy, Type>::plus_infinity) {
#endif
      return inf ? V_EQ_PLUS_INFINITY : V_GT;
    }
  }
  if (sign) {
    if (v < 0) {
      return V_LT;
    }
    if (v > 0) {
      return V_GT;
    }
    return V_EQ;
  }
  return V_LGE;
}

/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, signed char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, signed short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, signed int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, signed long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, signed long long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, unsigned char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, unsigned short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, unsigned int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, unsigned long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_CLASSIFY(classify_int, unsigned long long)

/*! \if Include_Implementation_Details
  \brief
  Tests whether the integer is the policy's admitted NaN encoding.

  @satisfies PPL-SPEC-000846

  \endif

  \param v
  The value to inspect or modify.
  \return
  \c true if the integer is the policy's admitted NaN encoding; \c false
  otherwise.
*/
template <typename Policy, typename Type>
inline bool
is_nan_int(const Type v) {
  return Policy::has_nan && (v == Extended_Int<Policy, Type>::not_a_number);
}

/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, signed char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, signed short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, signed int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, signed long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, signed long long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, unsigned char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, unsigned short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, unsigned int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, unsigned long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_NAN(is_nan_int, unsigned long long)

/*! \if Include_Implementation_Details
  \brief
  Tests whether the integer is the policy's negative infinity encoding.

  @satisfies PPL-SPEC-000846

  \endif

  \param v
  The value to inspect or modify.
  \return
  \c true if the integer is the policy's negative infinity encoding; \c
  false otherwise.
*/
template <typename Policy, typename Type>
inline bool
is_minf_int(const Type v) {
  return Policy::has_infinity
    && (v == Extended_Int<Policy, Type>::minus_infinity);
}

/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, signed char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, signed short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, signed int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, signed long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, signed long long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, unsigned char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, unsigned short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, unsigned int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, unsigned long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_MINF(is_minf_int, unsigned long long)

/*! \if Include_Implementation_Details
  \brief
  Tests whether the integer is the policy's positive infinity encoding.

  @satisfies PPL-SPEC-000846

  \endif

  \param v
  The value to inspect or modify.
  \return
  \c true if the integer is the policy's positive infinity encoding; \c
  false otherwise.
*/
template <typename Policy, typename Type>
inline bool
is_pinf_int(const Type v) {
  return Policy::has_infinity
    && (v == Extended_Int<Policy, Type>::plus_infinity);
}

/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, signed char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, signed short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, signed int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, signed long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, signed long long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, unsigned char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, unsigned short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, unsigned int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, unsigned long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_int, unsigned long long)

/*! \if Include_Implementation_Details
  \brief
  Tests membership in the policy's extended integral domain.

  Finite integers and admitted infinities satisfy this predicate; admitted
  NaN does not. This is not a finiteness test.

  @satisfies PPL-SPEC-000846

  \endif

  \param v
  The value to inspect or modify.
  \return
  \c true if the value is integral; \c false otherwise.
*/
template <typename Policy, typename Type>
inline bool
is_int_int(const Type v) {
  return !is_nan<Policy>(v);
}

/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, signed char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, signed short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, signed int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, signed long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, signed long long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, unsigned char)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, unsigned short)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, unsigned int)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, unsigned long)
/*!
  @satisfies PPL-SPEC-000846
*/
PPL_SPECIALIZE_IS_INT(is_int_int, unsigned long long)

/*! \if Include_Implementation_Details
  \brief
  Stores a special value or reports that it cannot be represented.

  The requested class must be NaN or signed infinity. Store an admitted
  reserved encoding. Without infinities, inward rounding selects the
  corresponding finite endpoint; other infinity requests report
  unrepresentability. Unsupported NaN has no meaningful payload. No result
  handler is invoked.

  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849

  \endif

  \param v
  The value to inspect or modify.
  \param c
  The numeric class to assign or inspect.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename Type>
inline Result
assign_special_int(Type& v, Result_Class c, Rounding_Dir dir) {
  PPL_ASSERT(c == VC_MINUS_INFINITY || c == VC_PLUS_INFINITY || c == VC_NAN);
  switch (c) {
  case VC_NAN:
    if constexpr (Policy::has_nan) {
      v = Extended_Int<Policy, Type>::not_a_number;
      return V_NAN;
    }
    return V_NAN | V_UNREPRESENTABLE;
  case VC_MINUS_INFINITY:
    if constexpr (Policy::has_infinity) {
      v = Extended_Int<Policy, Type>::minus_infinity;
      return V_EQ_MINUS_INFINITY;
    }
    if (round_up(dir)) {
      v = Extended_Int<Policy, Type>::min;
      return V_LT_INF;
    }
    return V_EQ_MINUS_INFINITY | V_UNREPRESENTABLE;
  case VC_PLUS_INFINITY:
    if constexpr (Policy::has_infinity) {
      v = Extended_Int<Policy, Type>::plus_infinity;
      return V_EQ_PLUS_INFINITY;
    }
    if (round_down(dir)) {
      v = Extended_Int<Policy, Type>::max;
      return V_GT_SUP;
    }
    return V_EQ_PLUS_INFINITY | V_UNREPRESENTABLE;
  default:
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, char)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, signed char)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, signed short)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, signed int)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, signed long)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, signed long long)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, unsigned char)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, unsigned short)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, unsigned int)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, unsigned long)
/*!
  @satisfies PPL-SPEC-000577
  @satisfies PPL-SPEC-000844
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_int, unsigned long long)

/*! \if Include_Implementation_Details
  \brief
  Converts a finite signed integer to signed integer storage.

  When overflow checking is enabled, compare against the destination
  policy's finite endpoints before narrowing. Otherwise representability is
  a precondition. An exact conversion returns V_EQ; range failures use the
  directed endpoint or infinity outcome.

  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename To, typename From>
inline Result
assign_signed_int_signed_int(To& to, const From from, Rounding_Dir dir) {
  if ((sizeof(To) < sizeof(From))
      || ((sizeof(To) == sizeof(From))
      && ((Extended_Int<To_Policy, To>::min > Extended_Int<From_Policy, From>::min)
      || (Extended_Int<To_Policy, To>::max < Extended_Int<From_Policy, From>::max)))) {
    if (CHECK_P(To_Policy::check_overflow,
                PPL_LT_SILENT(from,
                              static_cast<From>(Extended_Int<To_Policy, To>::min)))) {
      return set_neg_overflow_int<To_Policy>(to, dir);
    }
    if (CHECK_P(To_Policy::check_overflow,
                PPL_GT_SILENT(from,
                              static_cast<From>(Extended_Int<To_Policy, To>::max)))) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
  }
  to = static_cast<To>(from);
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Converts a finite unsigned integer to signed integer storage.

  When overflow checking is enabled, test the destination policy's upper
  bound before narrowing. Otherwise representability is a precondition. A
  successful conversion is exact.

  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename To, typename From>
inline Result
assign_signed_int_unsigned_int(To& to, const From from, Rounding_Dir dir) {
  if (sizeof(To) <= sizeof(From)) {
    if (CHECK_P(To_Policy::check_overflow,
                from > static_cast<From>(Extended_Int<To_Policy, To>::max))) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
  }
  to = static_cast<To>(from);
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Converts a finite signed integer to unsigned integer storage.

  When overflow checking is enabled, reject a negative source or one above
  the destination policy's finite maximum before narrowing. Otherwise
  representability is a precondition. A successful conversion is exact.

  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename To, typename From>
inline Result
assign_unsigned_int_signed_int(To& to, const From from, Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_overflow, from < 0)) {
    return set_neg_overflow_int<To_Policy>(to, dir);
  }
  if (sizeof(To) < sizeof(From)) {
    if (CHECK_P(To_Policy::check_overflow,
                from > static_cast<From>(Extended_Int<To_Policy, To>::max))) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
  }
  to = static_cast<To>(from);
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Converts a finite unsigned integer to unsigned integer storage.

  When overflow checking is enabled, compare the finite policy maxima before
  narrowing. Otherwise representability is a precondition. A successful
  conversion is exact.

  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename To, typename From>
inline Result
assign_unsigned_int_unsigned_int(To& to, const From from, Rounding_Dir dir) {
  if ((sizeof(To) < sizeof(From))
      || ((sizeof(To) == sizeof(From))
      && (Extended_Int<To_Policy, To>::max < Extended_Int<From_Policy, From>::max))) {
    if (CHECK_P(To_Policy::check_overflow,
                PPL_GT_SILENT(from,
                              static_cast<From>(Extended_Int<To_Policy, To>::max)))) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
  }
  to = static_cast<To>(from);
  return V_EQ;
}






#define PPL_ASSIGN_SIGNED(Type) \
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, Type, Type)
#define PPL_ASSIGN_UNSIGNED(Type) \
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, Type, Type)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_SIGNED(char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_SIGNED(signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_SIGNED(signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_SIGNED(signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_SIGNED(signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_SIGNED(signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_UNSIGNED(char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_UNSIGNED(unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_UNSIGNED(unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_UNSIGNED(unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_UNSIGNED(unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_ASSIGN_UNSIGNED(unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, char, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed char, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, char, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed short, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, char, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed int, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, char, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, char, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long long, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed char, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed short, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed char, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed int, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed char, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed char, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long long, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed short, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed int, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed short, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed short, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long long, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed int, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed int, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long long, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_signed_int, signed long long, signed long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, char, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned char, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, char, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned short, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, char, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned int, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, char, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, char, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long long, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned char, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned short, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned char, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned int, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned char, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned char, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long long, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned short, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned int, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned short, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned short, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long long, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned int, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned int, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long long, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_unsigned_int, unsigned long long, unsigned long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, char, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed short, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, char, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed int, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, char, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, char, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long long, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned char, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed short, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned char, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed int, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned char, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned char, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long long, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned short, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed int, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned short, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned short, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long long, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned int, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned int, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long long, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long, signed long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long long, unsigned long)
#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, char, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned char, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, char, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned short, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, char, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned int, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, char, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, char, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long long, char)
#else
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed char, char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, char, signed char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed char, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned char, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed char, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned short, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed char, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned int, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed char, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed char, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long long, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed short, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned short, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed short, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned int, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed short, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed short, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long long, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed int, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned int, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed int, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed int, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long long, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long long, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_unsigned_int, signed long long, unsigned long long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_signed_int, unsigned long long, signed long long)

/*! \if Include_Implementation_Details
  \brief
  Converts a native floating value to a directed integer result.

  Handle admitted specials separately. For finite input, check the requested
  integer against representable inward bounds before narrowing. ROUND_IGNORE
  truncates toward zero; directed nonintegral conversion requires the
  hardware rounding protocol. Strict requests determine the exact-to-stored
  relation. Unchecked conversion requires representability.

  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename To, typename From>
inline Result
assign_int_float(To& to, const From from, Rounding_Dir dir) {
  if (is_nan<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  else if (is_minf<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
  }
  else if (is_pinf<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
  }
  else {
    // The source is finite; use the regular floating-to-integer conversion below.
  }
  From min;
  From max;
  if constexpr (std::numeric_limits<From>::radix == 2) {
    // Round the integer bounds inward before converting them, so that
    // both conversions are exact regardless of the FPU rounding mode.
    // In particular, a rounded-up maximum must not admit 2^digits.
    const int digits = std::numeric_limits<To>::digits;
    const int precision = std::numeric_limits<From>::digits;
    const unsigned int shift = (digits > precision) ? (digits - precision) : 0;
    const To quantum = static_cast<To>(To(1) << shift);
    const To imin = Extended_Int<To_Policy, To>::min;
    const To imax = Extended_Int<To_Policy, To>::max;
    min = static_cast<From>(imin - imin % quantum);
    max = static_cast<From>(imax - imax % quantum);
  }
  else {
    assign_r(min, static_cast<To>(Extended_Int<To_Policy, To>::min), ROUND_UP);
    assign_r(max, static_cast<To>(Extended_Int<To_Policy, To>::max), ROUND_DOWN);
  }
  if ((from < min) || (from > max)) {
    // Validate the requested integer before narrowing, including inward
    // rounding of a source just beyond a finite integral endpoint.
    const From rounded = round_down(dir) ? std::floor(from)
                         : round_up(dir) ? std::ceil(from) : std::trunc(from);
    if (CHECK_P(To_Policy::check_overflow, rounded < min)) {
      return set_neg_overflow_int<To_Policy>(to, dir);
    }
    if (CHECK_P(To_Policy::check_overflow, rounded > max)) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
    to = static_cast<To>(rounded);
    if (round_not_requested(dir) && !round_strict_relation(dir)) {
      return V_LGE;
    }
    return (from == rounded) ? V_EQ : ((from < rounded) ? V_LT : V_GT);
  }
  if (round_not_requested(dir)) {
    to = static_cast<To>(from);
    if (!round_strict_relation(dir)) {
      return V_LGE;
    }
    if (round_not_needed(dir)) {
      return V_EQ;
    }
    // Truncating a native value produces an exactly representable integer
    // in its source format, so this conversion recovers the assigned value.
    const From i_from = static_cast<From>(to);
    return (from == i_from) ? V_EQ : ((from < i_from) ? V_LT : V_GT);
  }
  From i_from = std::rint(from);
  to = static_cast<To>(i_from);
  if (from == i_from) {
    return V_EQ;
  }
  if (round_direct(ROUND_UP)) {
    return round_lt_int<To_Policy>(to, dir);
  }
  if (round_direct(ROUND_DOWN)) {
    return round_gt_int<To_Policy>(to, dir);
  }
  if (from < i_from) {
    return round_lt_int<To_Policy>(to, dir);
  }
  PPL_ASSERT(from > i_from);
  return round_gt_int<To_Policy>(to, dir);
}

/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, char, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed char, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed short, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed int, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed long, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed long long, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned char, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned short, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned int, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned long, float)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned long long, float)

/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, char, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed char, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed short, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed int, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed long, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed long long, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned char, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned short, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned int, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned long, double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned long long, double)

/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, char, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed char, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed short, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed int, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed long, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, signed long long, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned char, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned short, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned int, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned long, long double)
/*!
  @satisfies PPL-SPEC-000241
  @satisfies PPL-SPEC-000242
  @satisfies PPL-SPEC-000243
  @satisfies PPL-SPEC-000244
*/
PPL_SPECIALIZE_ASSIGN(assign_int_float, unsigned long long, long double)

#undef PPL_ASSIGN_SIGNED
#undef PPL_ASSIGN_UNSIGNED

/*! \if Include_Implementation_Details
  \brief
  Converts a finite GMP integer to signed native storage.

  Use the native long accessor when it covers the target. For wider storage,
  export an unsigned magnitude and reconstruct its sign without negating the
  minimum signed integer. Enabled range checks use the policy's finite
  interval; unchecked conversion requires representability.

  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename To>
inline Result
assign_signed_int_mpz(To& to, const mpz_class& from, Rounding_Dir dir) {
  if constexpr (sizeof(To) <= sizeof(signed long)) {
    if constexpr (!To_Policy::check_overflow) {
      to = static_cast<To>(from.get_si());
      return V_EQ;
    }
    if (from.fits_slong_p()) {
      signed long v = from.get_si();
      if (PPL_LT_SILENT(v, (Extended_Int<To_Policy, To>::min))) {
        return set_neg_overflow_int<To_Policy>(to, dir);
      }
      if (PPL_GT_SILENT(v, (Extended_Int<To_Policy, To>::max))) {
        return set_pos_overflow_int<To_Policy>(to, dir);
      }
      to = static_cast<To>(v);
      return V_EQ;
    }
  }
  else {
    mpz_srcptr m = from.get_mpz_t();
    size_t sz = mpz_size(m);
    if (sz <= (sizeof(To) / sizeof(mp_limb_t))) {
      if (sz == 0) {
        to = 0;
        return V_EQ;
      }
      typedef typename C_Integer<To>::other_type Unsigned;
      Unsigned v;
      mpz_export(&v, nullptr, -1, sizeof(To), 0, 0, m);
      if (::sgn(from) < 0) {
        const Unsigned limit
          = Unsigned(0) - static_cast<Unsigned>(Extended_Int<To_Policy, To>::min);
        if (v <= limit) {
          // The magnitude of the minimum signed integer does not fit in To.
          to = -static_cast<To>(v - 1) - 1;
          return V_EQ;
        }
      }
      else if (v <= static_cast<Unsigned>(Extended_Int<To_Policy, To>::max)) {
        to = static_cast<To>(v);
        return V_EQ;
      }
      else {
        // The positive magnitude exceeds the target maximum; report overflow below.
      }
    }
  }
  return (::sgn(from) < 0)
    ? set_neg_overflow_int<To_Policy>(to, dir)
    : set_pos_overflow_int<To_Policy>(to, dir);
}

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_mpz, char, mpz_class)
#endif
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_mpz, signed char, mpz_class)
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_mpz, signed short, mpz_class)
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_mpz, signed int, mpz_class)
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_mpz, signed long, mpz_class)
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_signed_int_mpz, signed long long, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Converts a finite GMP integer to unsigned native storage.

  Enabled overflow checking rejects negative values and values above the
  finite policy maximum. Use the native accessor or export a magnitude
  according to the target width; GMP zero needs explicit initialization
  because export writes no words. Unchecked conversion requires
  representability.

  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename To>
inline Result
assign_unsigned_int_mpz(To& to, const mpz_class& from, Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_overflow, ::sgn(from) < 0)) {
    return set_neg_overflow_int<To_Policy>(to, dir);
  }
  if (sizeof(To) <= sizeof(unsigned long)) {
    if constexpr (!To_Policy::check_overflow) {
      to = static_cast<To>(from.get_ui());
      return V_EQ;
    }
    if (from.fits_ulong_p()) {
      const unsigned long v = from.get_ui();
      if (PPL_GT_SILENT(v, (Extended_Int<To_Policy, To>::max))) {
        return set_pos_overflow_int<To_Policy>(to, dir);
      }
      to = static_cast<To>(v);
      return V_EQ;
    }
  }
  else {
    const mpz_srcptr m = from.get_mpz_t();
    const size_t sz = mpz_size(m);
    if (sz <= (sizeof(To) / sizeof(mp_limb_t))) {
      if (sz == 0) {
        to = 0;
      }
      else {
        (void) mpz_export(&to, nullptr, -1, sizeof(To), 0, std::size_t{0}, m);
        if (To_Policy::check_overflow
            && PPL_GT_SILENT(to, (Extended_Int<To_Policy, To>::max))) {
          return set_pos_overflow_int<To_Policy>(to, dir);
        }
      }
      return V_EQ;
    }
  }
  return set_pos_overflow_int<To_Policy>(to, dir);
}

#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_mpz, char, mpz_class)
#endif
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_mpz, unsigned char, mpz_class)
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_mpz, unsigned short, mpz_class)
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_mpz, unsigned int, mpz_class)
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_mpz, unsigned long, mpz_class)
/*!
  @satisfies PPL-SPEC-000162
  @satisfies PPL-SPEC-000165
*/
PPL_SPECIALIZE_ASSIGN(assign_unsigned_int_mpz, unsigned long long, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Converts a finite canonical rational to a directed integer result.

  Divide numerator by denominator toward zero, then use the remainder's sign
  to select the floor or ceiling. Lazy requests may return V_LGE; strict
  requests classify the exact-to-stored relation. The denominator must be
  positive and the rational canonical. Enabled checks cover both conversion
  of the quotient and a subsequent endpoint crossing.

  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename To>
inline Result
assign_int_mpq(To& to, const mpq_class& from, Rounding_Dir dir) {
  mpz_srcptr n = from.get_num().get_mpz_t();
  mpz_srcptr d = from.get_den().get_mpz_t();
  PPL_DIRTY_TEMP(mpz_class, q);
  mpz_ptr q_z = q.get_mpz_t();
  if (round_not_requested(dir)) {
    const int sign = (round_strict_relation(dir) && (from.get_den() != 1))
                       ? ::sgn(from) : 0;
    mpz_tdiv_q(q_z, n, d);
    Result r = assign<To_Policy, void>(to, q, dir);
    if (r != V_EQ) {
      return r;
    }
    return !round_strict_relation(dir) ? V_LGE
           : (sign == 0) ? V_EQ : ((sign < 0) ? V_LT : V_GT);
  }
  int sign{};
  {
    mpz_class remainder;
    mpz_tdiv_qr(q_z, remainder.get_mpz_t(), n, d);
    sign = ::sgn(remainder);
  }
  Result r = assign<To_Policy, void>(to, q, dir);
  if (r != V_EQ) {
    return r;
  }
  switch (sign) {
  case -1:
    return round_lt_int<To_Policy>(to, dir);
  case 1:
    return round_gt_int<To_Policy>(to, dir);
  default:
    return V_EQ;
  }
}

/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, char, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, signed char, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, signed short, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, signed int, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, signed long, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, signed long long, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, unsigned char, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, unsigned short, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, unsigned int, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, unsigned long, mpq_class)
/*!
  @satisfies PPL-SPEC-000163
  @satisfies PPL-SPEC-000164
  @satisfies PPL-SPEC-000166
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_int_mpq, unsigned long long, mpq_class)

#if ~0 != -1
#error "Only two's complement is supported"
#endif

// -E> deliberate B.NOMAGICC :NATIVE_INTEGER_WIDTHS These assertions state native widths in bits.
static_assert(std::numeric_limits<unsigned char>::digits == 8,
              "Unexpected max for unsigned char");
static_assert(std::numeric_limits<unsigned short>::digits == 16,
              "Unexpected max for unsigned short");
static_assert(std::numeric_limits<unsigned int>::digits == 32,
              "Unexpected max for unsigned int");
static_assert((std::numeric_limits<unsigned long>::digits == 32)
              || (std::numeric_limits<unsigned long>::digits == 64),
              "Unexpected max for unsigned long");
static_assert(std::numeric_limits<unsigned long long>::digits == 64,
              "Unexpected max for unsigned long long"); // -E> L:NATIVE_INTEGER_WIDTHS


template <typename T>
struct Larger;

// The following may be tuned for performance on specific architectures.
//
// Current guidelines:
//   - avoid division where possible (larger type variant for mul)
//   - use larger type variant for types smaller than architecture bit size

/*! Selects native plain-character arithmetic intermediates.
    @satisfies PPL-SPEC-000831 Supplies the multiplication carrier for plain char.
    @satisfies PPL-SPEC-000834 Supports its directed multiplication range reports.
    @satisfies PPL-SPEC-000841 Supports the final multiplication of native LCM. */
template <>
struct Larger<char> {
  static constexpr bool use_for_neg = true;
  static constexpr bool use_for_add = true;
  static constexpr bool use_for_sub = true;
  static constexpr bool use_for_mul = true;
  typedef int_fast16_t type_for_neg;
  typedef int_fast16_t type_for_add;
  typedef int_fast16_t type_for_sub;
#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
  typedef int_fast16_t type_for_mul;
#else
  typedef uint_fast16_t type_for_mul;
#endif
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<signed char> {
  static constexpr bool use_for_neg = true;
  static constexpr bool use_for_add = true;
  static constexpr bool use_for_sub = true;
  static constexpr bool use_for_mul = true;
  typedef int_fast16_t type_for_neg;
  typedef int_fast16_t type_for_add;
  typedef int_fast16_t type_for_sub;
  typedef int_fast16_t type_for_mul;
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<unsigned char> {
  static constexpr bool use_for_neg = true;
  static constexpr bool use_for_add = true;
  static constexpr bool use_for_sub = true;
  static constexpr bool use_for_mul = true;
  typedef int_fast16_t type_for_neg;
  typedef uint_fast16_t type_for_add;
  typedef int_fast16_t type_for_sub;
  typedef uint_fast16_t type_for_mul;
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<signed short> {
  static constexpr bool use_for_neg = true;
  static constexpr bool use_for_add = true;
  static constexpr bool use_for_sub = true;
  static constexpr bool use_for_mul = true;
  typedef int_fast32_t type_for_neg;
  typedef int_fast32_t type_for_add;
  typedef int_fast32_t type_for_sub;
  typedef int_fast32_t type_for_mul;
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<unsigned short> {
  static constexpr bool use_for_neg = true;
  static constexpr bool use_for_add = true;
  static constexpr bool use_for_sub = true;
  static constexpr bool use_for_mul = true;
  typedef int_fast32_t type_for_neg;
  typedef uint_fast32_t type_for_add;
  typedef int_fast32_t type_for_sub;
  typedef uint_fast32_t type_for_mul;
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<signed int> {
  // -E> deliberate B.NOMAGICC :SIGNED_INT_FAST_PATHS These fast paths require a 64-bit unsigned long.
  static constexpr bool use_for_neg = (std::numeric_limits<unsigned long>::digits == 64);
  static constexpr bool use_for_add = (std::numeric_limits<unsigned long>::digits == 64);
  static constexpr bool use_for_sub = (std::numeric_limits<unsigned long>::digits == 64); // -E> L:SIGNED_INT_FAST_PATHS
  static constexpr bool use_for_mul = true;
  typedef int_fast64_t type_for_neg;
  typedef int_fast64_t type_for_add;
  typedef int_fast64_t type_for_sub;
  typedef int_fast64_t type_for_mul;
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<unsigned int> {
  // -E> deliberate B.NOMAGICC :UNSIGNED_INT_FAST_PATHS These fast paths require a 64-bit unsigned long.
  static constexpr bool use_for_neg = (std::numeric_limits<unsigned long>::digits == 64);
  static constexpr bool use_for_add = (std::numeric_limits<unsigned long>::digits == 64);
  static constexpr bool use_for_sub = (std::numeric_limits<unsigned long>::digits == 64);
  // -E> L:UNSIGNED_INT_FAST_PATHS
  static constexpr bool use_for_mul = true;
  typedef int_fast64_t type_for_neg;
  typedef uint_fast64_t type_for_add;
  typedef int_fast64_t type_for_sub;
  typedef uint_fast64_t type_for_mul;
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<signed long> {
  static constexpr bool use_for_neg = false;
  static constexpr bool use_for_add = false;
  static constexpr bool use_for_sub = false;
  // -E> deliberate B.NOMAGICC 1 This fast path requires a 32-bit unsigned long.
  static constexpr bool use_for_mul = (std::numeric_limits<unsigned long>::digits == 32);
  typedef int_fast64_t type_for_neg;
  typedef int_fast64_t type_for_add;
  typedef int_fast64_t type_for_sub;
  typedef int_fast64_t type_for_mul;
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<unsigned long> {
  static constexpr bool use_for_neg = false;
  static constexpr bool use_for_add = false;
  static constexpr bool use_for_sub = false;
  // -E> deliberate B.NOMAGICC 1 This fast path requires a 32-bit unsigned long.
  static constexpr bool use_for_mul = (std::numeric_limits<unsigned long>::digits == 32);
  typedef int_fast64_t type_for_neg;
  typedef uint_fast64_t type_for_add;
  typedef int_fast64_t type_for_sub;
  typedef uint_fast64_t type_for_mul;
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<signed long long> {
  static constexpr bool use_for_neg = false;
  static constexpr bool use_for_add = false;
  static constexpr bool use_for_sub = false;
  static constexpr bool use_for_mul = false;
  typedef int_fast64_t type_for_neg;
  typedef int_fast64_t type_for_add;
  typedef int_fast64_t type_for_sub;
  typedef int_fast64_t type_for_mul;
};

/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
  @satisfies PPL-SPEC-000836
  @satisfies PPL-SPEC-000841
*/
template <>
struct Larger<unsigned long long> {
  static constexpr bool use_for_neg = false;
  static constexpr bool use_for_add = false;
  static constexpr bool use_for_sub = false;
  static constexpr bool use_for_mul = false;
  typedef int_fast64_t type_for_neg;
  typedef uint_fast64_t type_for_add;
  typedef int_fast64_t type_for_sub;
  typedef uint_fast64_t type_for_mul;
};

/*! \if Include_Implementation_Details
  \brief
  Negates in a wider carrier before assigning to the target policy.

  The selected carrier must represent the negation exactly. Conversion back
  applies the requested finite-range and rounding policy.

  @satisfies PPL-SPEC-000836

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
neg_int_larger(Type& to, const Type x, Rounding_Dir dir) {
  typename Larger<Type>::type_for_neg l = x;
  l = static_cast<typename Larger<Type>::type_for_neg>(-l);
  return assign<To_Policy, To_Policy>(to, l, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Adds in a wider carrier before assigning to the target policy.

  The selected carrier must represent the sum exactly. Conversion back
  applies the requested finite-range and rounding policy.

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
add_int_larger(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  typename Larger<Type>::type_for_add l = x;
  l += y;
  return assign<To_Policy, To_Policy>(to, l, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Subtracts in a wider carrier before assigning to the target policy.

  The selected carrier must represent the difference exactly. Conversion
  back applies the requested finite-range and rounding policy.

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
sub_int_larger(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  typename Larger<Type>::type_for_sub l = x;
  l -= y;
  return assign<To_Policy, To_Policy>(to, l, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Multiplies in a wider carrier before assigning to the target policy.

  The selected carrier must represent the product exactly. Conversion back
  applies the requested finite-range and rounding policy.

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
mul_int_larger(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  typename Larger<Type>::type_for_mul l = x;
  l *= y;
  return assign<To_Policy, To_Policy>(to, l, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Negates a finite signed integer with policy-selected range checking.

  Use a wider carrier when configured; otherwise check the negated result
  against the upper finite endpoint before forming it. Without checking,
  representability is required.

  @satisfies PPL-SPEC-000836

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
neg_signed_int(Type& to, const Type from, Rounding_Dir dir) {
  if constexpr (To_Policy::check_overflow && Larger<Type>::use_for_neg) {
    return neg_int_larger<To_Policy, From_Policy>(to, from, dir);
  }
  if (CHECK_P(To_Policy::check_overflow,
              (from < -Extended_Int<To_Policy, Type>::max))) {
    return set_pos_overflow_int<To_Policy>(to, dir);
  }
  to = static_cast<Type>(-from);
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Negates a finite unsigned integer with policy-selected range checking.

  A nonzero source has a negative mathematical result and therefore a
  checked range failure. Zero is exact. Without checking, only a
  representable result is admitted.

  @satisfies PPL-SPEC-000836

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
neg_unsigned_int(Type& to, const Type from, Rounding_Dir dir) {
  if constexpr (To_Policy::check_overflow && Larger<Type>::use_for_neg) {
    return neg_int_larger<To_Policy, From_Policy>(to, from, dir);
  }
  if (CHECK_P(To_Policy::check_overflow, from != 0)) {
    return set_neg_overflow_int<To_Policy>(to, dir);
  }
  to = from;
  return V_EQ;
}

#if PPL_USE_CHECKED_INTEGER_OVERFLOW_BUILTINS \
    && (PPL_HAVE_BUILTIN_ADD_OVERFLOW || PPL_HAVE_BUILTIN_SUB_OVERFLOW \
        || PPL_HAVE_BUILTIN_MUL_OVERFLOW)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
enum class Integer_Operation { Add, Subtract, Multiply };

// The caller selects a signed checked type without reserved values or a wider carrier.
// Reserved-value policies retain their existing arithmetic kernels below.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Dispatches native signed arithmetic through the selected checked
    overflow primitive.
  \tparam Operation Compile-time value selecting this operation or
    representation.
  \tparam Policy Admitted Policy type used by the selected operation.
  \tparam Type Admitted Type type used by the selected operation.
  \param to Receives the same-storage integer arithmetic result.
  \param x Left operand of the comparison or arithmetic operation.
  \param y Right operand of the comparison or arithmetic operation.
  \param dir Rounding direction for the numerical result.
  \return Numerical status flags produced by the selected arithmetic
    operation.
  @satisfies PPL-SPEC-001663
*/
#endif
/* @satisfies PPL-SPEC-001663 */
template <Integer_Operation Operation, typename Policy, typename Type>
inline Result
builtin_signed_arithmetic(Type& to, Type x, Type y, Rounding_Dir dir) {
  static_assert(Policy::check_overflow && !Policy::has_infinity
                && !Policy::has_nan && C_Integer<Type>::is_signed);
  Type result;
  bool overflow;
  if constexpr (Operation == Integer_Operation::Add) {
    overflow = Integer_Overflow::add(x, y, result);
  }
  else if constexpr (Operation == Integer_Operation::Subtract) {
    overflow = Integer_Overflow::sub(x, y, result);
  }
  else {
    overflow = Integer_Overflow::mul(x, y, result);
  }
  if (overflow) {
    bool negative;
    if constexpr (Operation == Integer_Operation::Add) {
      negative = y < 0;
    }
    else if constexpr (Operation == Integer_Operation::Subtract) {
      negative = y >= 0;
    }
    else {
      negative = (x < 0) != (y < 0);
    }
    return negative ? set_neg_overflow_int<Policy>(to, dir)
                    : set_pos_overflow_int<Policy>(to, dir);
  }
  to = result;
  return V_EQ;
}
#endif

/*! \if Include_Implementation_Details
  \brief
  Adds finite signed integers with policy-selected range checking.

  Use a wider carrier when configured. For a checked policy with the full
  native finite range, use the overflow primitive on selected targets. Otherwise
  retain endpoint-difference guards, including policies with reserved values.
  Disabled checking requires a finite representable result.

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
add_signed_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
#if PPL_USE_CHECKED_INTEGER_OVERFLOW_BUILTINS \
    && PPL_HAVE_BUILTIN_ADD_OVERFLOW
  if constexpr (To_Policy::check_overflow && !To_Policy::has_infinity
                && !To_Policy::has_nan && !Larger<Type>::use_for_add) {
    return builtin_signed_arithmetic<Integer_Operation::Add, To_Policy>
      (to, x, y, dir);
  }
  else {
#endif
  if constexpr (To_Policy::check_overflow && Larger<Type>::use_for_add) {
    return add_int_larger<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
  }
  if constexpr (To_Policy::check_overflow) {
    if (y >= 0) {
      if (x > Extended_Int<To_Policy, Type>::max - y) {
        return set_pos_overflow_int<To_Policy>(to, dir);
      }
    }
    else if (x < Extended_Int<To_Policy, Type>::min - y) {
      return set_neg_overflow_int<To_Policy>(to, dir);
    }
    else {
      // This negative addend cannot underflow the target range; add it below.
    }
  }
  to = x + y;
  return V_EQ;
#if PPL_USE_CHECKED_INTEGER_OVERFLOW_BUILTINS \
    && PPL_HAVE_BUILTIN_ADD_OVERFLOW
  }
#endif
}

/*! \if Include_Implementation_Details
  \brief
  Adds finite unsigned integers with policy-selected range checking.

  Use a wider carrier when configured; otherwise compare against the upper
  endpoint minus the addend before forming the sum. Disabled checking
  requires a finite representable result.

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
add_unsigned_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if constexpr (To_Policy::check_overflow && Larger<Type>::use_for_add) {
    return add_int_larger<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
  }
  if (CHECK_P(To_Policy::check_overflow,
              (x > Extended_Int<To_Policy, Type>::max - y))) {
    return set_pos_overflow_int<To_Policy>(to, dir);
  }
  to = x + y;
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Subtracts finite signed integers with policy-selected range checking.

  Use a wider carrier when configured. For a checked policy with the full
  native finite range, use the overflow primitive on selected targets. Otherwise
  retain endpoint-sum guards, including policies with reserved values.
  Disabled checking requires a finite representable result.

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
sub_signed_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
#if PPL_USE_CHECKED_INTEGER_OVERFLOW_BUILTINS \
    && PPL_HAVE_BUILTIN_SUB_OVERFLOW
  if constexpr (To_Policy::check_overflow && !To_Policy::has_infinity
                && !To_Policy::has_nan && !Larger<Type>::use_for_sub) {
    return builtin_signed_arithmetic<Integer_Operation::Subtract, To_Policy>
      (to, x, y, dir);
  }
  else {
#endif
  if constexpr (To_Policy::check_overflow && Larger<Type>::use_for_sub) {
    return sub_int_larger<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
  }
  if constexpr (To_Policy::check_overflow) {
    if (y >= 0) {
      if (x < Extended_Int<To_Policy, Type>::min + y) {
        return set_neg_overflow_int<To_Policy>(to, dir);
      }
    }
    else if (x > Extended_Int<To_Policy, Type>::max + y) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
    else {
      // Subtracting this negative operand stays within the target range.
    }
  }
  to = x - y;
  return V_EQ;
#if PPL_USE_CHECKED_INTEGER_OVERFLOW_BUILTINS \
    && PPL_HAVE_BUILTIN_SUB_OVERFLOW
  }
#endif
}

/*! \if Include_Implementation_Details
  \brief
  Subtracts finite unsigned integers with policy-selected range checking.

  Use a wider carrier when configured; otherwise detect a negative
  mathematical result before subtraction. Disabled checking requires a
  finite representable result.

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
sub_unsigned_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if constexpr (To_Policy::check_overflow && Larger<Type>::use_for_sub) {
    return sub_int_larger<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
  }
  if (CHECK_P(To_Policy::check_overflow,
              (x < Extended_Int<To_Policy, Type>::min + y))) {
    return set_neg_overflow_int<To_Policy>(to, dir);
  }
  to = x - y;
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Multiplies finite signed integers with policy-selected range checking.

  Use a wider carrier when configured. For a checked policy with the full
  native finite range, use the overflow primitive on selected targets. Otherwise
  handle zero and minus one separately and use quotient bounds, including
  policies with reserved values. Disabled checking requires a finite result.

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
mul_signed_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
#if PPL_USE_CHECKED_INTEGER_OVERFLOW_BUILTINS \
    && PPL_HAVE_BUILTIN_MUL_OVERFLOW
  if constexpr (To_Policy::check_overflow && !To_Policy::has_infinity
                && !To_Policy::has_nan && !Larger<Type>::use_for_mul) {
    return builtin_signed_arithmetic<Integer_Operation::Multiply, To_Policy>
      (to, x, y, dir);
  }
  else {
#endif
  if constexpr (To_Policy::check_overflow && Larger<Type>::use_for_mul) {
    return mul_int_larger<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
  }
  if constexpr (!To_Policy::check_overflow) {
    to = x * y;
    return V_EQ;
  }
  if (y == 0) {
    to = 0;
    return V_EQ;
  }
  if (y == -1) {
    return neg_signed_int<To_Policy, From1_Policy>(to, x, dir);
  }
  if (x >= 0) {
    if (y > 0) {
      if (x > Extended_Int<To_Policy, Type>::max / y) {
        return set_pos_overflow_int<To_Policy>(to, dir);
      }
    }
    else {
      if (x > Extended_Int<To_Policy, Type>::min / y) {
        return set_neg_overflow_int<To_Policy>(to, dir);
      }
    }
  }
  else {
    if (y < 0) {
      if (x < Extended_Int<To_Policy, Type>::max / y) {
        return set_pos_overflow_int<To_Policy>(to, dir);
      }
    }
    else {
      if (x < Extended_Int<To_Policy, Type>::min / y) {
        return set_neg_overflow_int<To_Policy>(to, dir);
      }
    }
  }
  to = x * y;
  return V_EQ;
#if PPL_USE_CHECKED_INTEGER_OVERFLOW_BUILTINS \
    && PPL_HAVE_BUILTIN_MUL_OVERFLOW
  }
#endif
}

/*! \if Include_Implementation_Details
  \brief
  Multiplies finite unsigned integers with policy-selected range checking.

  Use a wider carrier when configured. Otherwise handle zero before dividing
  the upper bound by the multiplier to test the product. Disabled checking
  requires a finite representable result.

  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
mul_unsigned_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if constexpr (To_Policy::check_overflow && Larger<Type>::use_for_mul) {
    return mul_int_larger<To_Policy, From1_Policy, From2_Policy>(to, x, y, dir);
  }
  if constexpr (!To_Policy::check_overflow) {
    to = x * y;
    return V_EQ;
  }
  if (y == 0) {
    to = 0;
    return V_EQ;
  }
  if (x > Extended_Int<To_Policy, Type>::max / y) {
    return set_pos_overflow_int<To_Policy>(to, dir);
  }
  to = x * y;
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Rounds a finite signed quotient to an integer.

  Start with truncation toward zero. The signs of the remainder and divisor
  determine which adjacent integer is required. Enabled checks handle a zero
  divisor and an out-of-range negation. With those checks disabled, their
  corresponding valid-domain conditions are preconditions.

  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
div_signed_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_div_zero, y == 0)) {
    return assign_nan<To_Policy>(to, V_DIV_ZERO);
  }
  if (To_Policy::check_overflow && (y == -1)) {
    return neg_signed_int<To_Policy, From1_Policy>(to, x, dir);
  }
  to = x / y;
  if (round_not_requested(dir)) {
    if (!round_strict_relation(dir)) {
      return V_LGE;
    }
    if (round_not_needed(dir)) {
      return V_EQ;
    }
  }
  if (y == -1) {
    return V_EQ;
  }
  Type m = x % y;
  if ((m != 0) && ((m < 0) != (y < 0))) {
    return round_lt_int_no_overflow<To_Policy>(to, dir);
  }
  else if (m != 0) {
    return round_gt_int_no_overflow<To_Policy>(to, dir);
  }
  else {
    return V_EQ;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Rounds a finite unsigned quotient to an integer.

  Start with truncation toward zero and use the remainder to decide whether
  upward rounding needs an increment. Enabled checking reports a zero
  divisor; otherwise the divisor must be nonzero.

  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
div_unsigned_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_div_zero, y == 0)) {
    return assign_nan<To_Policy>(to, V_DIV_ZERO);
  }
  to = x / y;
  if (round_not_requested(dir)) {
    if (!round_strict_relation(dir)) {
      return V_GE;
    }
    if (round_not_needed(dir)) {
      return V_EQ;
    }
  }
  Type m = x % y;
  if (m == 0) {
    return V_EQ;
  }
  return round_gt_int<To_Policy>(to, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Stores the truncated signed integer quotient, independently of direction.

  Enabled checks handle division by zero and the minimum-integer negation
  case. Without them, a nonzero divisor and a representable result are
  required.

  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
idiv_signed_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_div_zero, y == 0)) {
    return assign_nan<To_Policy>(to, V_DIV_ZERO);
  }
  if (To_Policy::check_overflow && (y == -1)) {
    return neg_signed_int<To_Policy, From1_Policy>(to, x, dir);
  }
  to = x / y;
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Stores the truncated unsigned quotient, independently of direction.

  Enabled checking reports a zero divisor; otherwise the divisor must be
  nonzero. The returned relation is exact for the integer quotient, not the
  rational quotient.

  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
idiv_unsigned_int(Type& to, const Type x, const Type y, Rounding_Dir) {
  if (CHECK_P(To_Policy::check_div_zero, y == 0)) {
    return assign_nan<To_Policy>(to, V_DIV_ZERO);
  }
  to = x / y;
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Stores the signed remainder corresponding to truncation toward zero.

  A nonzero result has the dividend's sign. Handle divisor minus one without
  evaluating an overflowing minimum-integer quotient. A zero divisor
  requires enabled checking or is outside the valid domain.

  @satisfies PPL-SPEC-000833

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
rem_signed_int(Type& to, const Type x, const Type y, Rounding_Dir) {
  if (CHECK_P(To_Policy::check_div_zero, y == 0)) {
    return assign_nan<To_Policy>(to, V_MOD_ZERO);
  }
  to = (y == -1) ? 0 : (x % y);
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Stores the nonnegative remainder of unsigned integer division.

  A zero divisor requires enabled checking or is outside the valid domain.
  The rounding request does not select a different remainder convention.

  @satisfies PPL-SPEC-000833

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
rem_unsigned_int(Type& to, const Type x, const Type y, Rounding_Dir) {
  if (CHECK_P(To_Policy::check_div_zero, y == 0)) {
    return assign_nan<To_Policy>(to, V_MOD_ZERO);
  }
  to = x % y;
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Rounds an unsigned integer divided by a power of two.

  Exponents reaching the storage width are handled without a native shift.
  Otherwise inspect the discarded low bits to distinguish an exact quotient
  from a rounded one.

  @satisfies PPL-SPEC-000838

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
div_2exp_unsigned_int(Type& to, const Type x, unsigned int exp,
                      Rounding_Dir dir) {
  if (exp >= sizeof_to_bits(sizeof(Type))) {
    to = 0;
    if (round_not_requested(dir)) {
      if (!round_strict_relation(dir)) {
        return V_GE;
      }
      if (round_not_needed(dir)) {
        return V_EQ;
      }
    }
    if (x == 0) {
      return V_EQ;
    }
    return round_gt_int_no_overflow<To_Policy>(to, dir);
  }
  to = x >> exp;
  if (round_not_requested(dir)) {
    if (!round_strict_relation(dir)) {
      return V_GE;
    }
    if (round_not_needed(dir)) {
      return V_EQ;
    }
  }
  if (x & ((Type(1) << exp) - 1)) {
    return round_gt_int_no_overflow<To_Policy>(to, dir);
  }
  else {
    return V_EQ;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Rounds a signed integer divided by a power of two.

  For negative input, form the magnitude in unsigned storage, truncate it
  and restore the sign. Inspect discarded bits for directed rounding.
  Exponents reaching the storage width use zero and an optional one-step
  correction rather than an invalid shift.

  @satisfies PPL-SPEC-000838

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
div_2exp_signed_int(Type& to, const Type x, unsigned int exp,
                    Rounding_Dir dir) {
  if (x < 0) {
    if (exp >= sizeof_to_bits(sizeof(Type))) {
      to = 0;
      if (round_not_requested(dir)) {
        if (!round_strict_relation(dir)) {
          return V_LE;
        }
        if (round_not_needed(dir)) {
          return V_EQ;
        }
      }
      return round_lt_int_no_overflow<To_Policy>(to, dir);
    }
    typedef typename C_Integer<Type>::other_type UType;
    UType ux = x;
    ux = static_cast<UType>(-ux);
    to = ~Type(~-(ux >> exp));
    if (round_not_requested(dir)) {
      if (!round_strict_relation(dir)) {
        return V_LE;
      }
      if (round_not_needed(dir)) {
        return V_EQ;
      }
    }
    if (ux & ((UType(1) << exp) -1)) {
      return round_lt_int_no_overflow<To_Policy>(to, dir);
    }
    return V_EQ;
  }
  else {
    if (exp >= (sizeof_to_bits(sizeof(Type)) - 1)) {
      to = 0;
      if (round_not_requested(dir)) {
        if (!round_strict_relation(dir)) {
          return V_GE;
        }
        if (round_not_needed(dir)) {
          return V_EQ;
        }
      }
      if (x == 0) {
        return V_EQ;
      }
      return round_gt_int_no_overflow<To_Policy>(to, dir);
    }
    to = x >> exp;
    if (round_not_requested(dir)) {
      if (!round_strict_relation(dir)) {
        return V_GE;
      }
      if (round_not_needed(dir)) {
        return V_EQ;
      }
    }
    if (x & ((Type(1) << exp) - 1)) {
      return round_gt_int_no_overflow<To_Policy>(to, dir);
    }
    else {
      return V_EQ;
    }
  }
}

/*! \if Include_Implementation_Details
  \brief
  Adds a power of two with policy-selected range checking.

  Checking handles exponents outside the storage width before forming the
  power. Unchecked use requires both the power and the result to be finite
  and representable.

  @satisfies PPL-SPEC-000837

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
add_2exp_unsigned_int(Type& to, const Type x, unsigned int exp,
                      Rounding_Dir dir) {
  if constexpr (!To_Policy::check_overflow) {
    to = static_cast<Type>(x + (Type(1) << exp));
    return V_EQ;
  }
  if (exp >= sizeof_to_bits(sizeof(Type))) {
    return set_pos_overflow_int<To_Policy>(to, dir);
  }
  Type n = static_cast<Type>(Type(1) << exp);
  return add_unsigned_int<To_Policy, From_Policy, void>(to, x, n, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Adds a power of two with policy-selected signed range checking.

  At the sign-bit exponent, subtract the negative power instead of forming
  an unrepresentable positive signed integer. Unchecked use requires the
  power and result to be representable.

  @satisfies PPL-SPEC-000837

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
add_2exp_signed_int(Type& to, const Type x, unsigned int exp,
                    Rounding_Dir dir) {
  if constexpr (!To_Policy::check_overflow) {
    to = static_cast<Type>(x + (Type(1) << exp));
    return V_EQ;
  }
  if (exp >= sizeof_to_bits(sizeof(Type))) {
    return set_pos_overflow_int<To_Policy>(to, dir);
  }
  if (exp == (sizeof_to_bits(sizeof(Type)) - 1)) {
    Type n = static_cast<Type>(-2 * (Type(1) << (exp - 1)));
    return sub_signed_int<To_Policy, From_Policy, void>(to, x, n, dir);
  }
  else {
    Type n = static_cast<Type>(Type(1) << exp);
    return add_signed_int<To_Policy, From_Policy, void>(to, x, n, dir);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Subtracts a power of two with policy-selected range checking.

  Checking handles exponents outside the storage width before forming the
  power. Unchecked use requires both the power and the result to be finite
  and representable.

  @satisfies PPL-SPEC-000837

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
sub_2exp_unsigned_int(Type& to, const Type x, unsigned int exp,
                      Rounding_Dir dir) {
  if constexpr (!To_Policy::check_overflow) {
    to = static_cast<Type>(x - (Type(1) << exp));
    return V_EQ;
  }
  if (exp >= sizeof_to_bits(sizeof(Type))) {
    return set_neg_overflow_int<To_Policy>(to, dir);
  }
  Type n = static_cast<Type>(Type(1) << exp);
  return sub_unsigned_int<To_Policy, From_Policy, void>(to, x, n, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Subtracts a power of two with policy-selected signed range checking.

  At the sign-bit exponent, add the negative power instead of forming an
  unrepresentable positive signed integer. Unchecked use requires the power
  and result to be representable.

  @satisfies PPL-SPEC-000837

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
sub_2exp_signed_int(Type& to, const Type x, unsigned int exp,
                    Rounding_Dir dir) {
  if constexpr (!To_Policy::check_overflow) {
    to = static_cast<Type>(x - (Type(1) << exp));
    return V_EQ;
  }
  if (exp >= sizeof_to_bits(sizeof(Type))) {
    return set_neg_overflow_int<To_Policy>(to, dir);
  }
  if (exp == (sizeof_to_bits(sizeof(Type)) - 1)) {
    Type n = static_cast<Type>(-2 * (Type(1) << (exp - 1)));
    return add_signed_int<To_Policy, From_Policy, void>(to, x, n, dir);
  }
  else {
    Type n = static_cast<Type>(Type(1) << exp);
    return sub_signed_int<To_Policy, From_Policy, void>(to, x, n, dir);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Multiplies an unsigned integer by a power of two.

  Enabled checking handles oversized exponents and tests the upper bound
  before shifting, retaining exact zero for any exponent. Without checking,
  the exponent must be below the storage width and the result finite and
  representable.

  @satisfies PPL-SPEC-000837

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
mul_2exp_unsigned_int(Type& to, const Type x, unsigned int exp,
                      Rounding_Dir dir) {
  if constexpr (!To_Policy::check_overflow) {
    to = static_cast<Type>(x << exp);
    return V_EQ;
  }
  if (exp >= sizeof_to_bits(sizeof(Type))) {
    if (x == 0) {
      to = 0;
      return V_EQ;
    }
    return set_pos_overflow_int<To_Policy>(to, dir);
  }
  if (x > Extended_Int<To_Policy, Type>::max >> exp) {
    return set_pos_overflow_int<To_Policy>(to, dir);
  }
  to = static_cast<Type>(x << exp);
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Multiplies a signed integer by a power of two.

  For negative input, shift the unsigned representation and verify that
  discarded sign bits and the reconstructed result respect the finite lower
  endpoint. Positive input uses the finite upper bound. Unchecked use
  requires an exponent below the storage width and a finite representable
  result.

  @satisfies PPL-SPEC-000837

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
mul_2exp_signed_int(Type& to, const Type x, unsigned int exp,
                    Rounding_Dir dir) {
  if (x < 0) {
    if constexpr (!To_Policy::check_overflow) {
      typedef typename C_Integer<Type>::other_type UType;
      to = static_cast<Type>(static_cast<UType>(x) << exp);
      return V_EQ;
    }
    if (exp >= sizeof_to_bits(sizeof(Type))) {
      return set_neg_overflow_int<To_Policy>(to, dir);
    }
    typedef typename C_Integer<Type>::other_type UType;
    UType mask
      = static_cast<UType>(UType(-1)
                           << (sizeof_to_bits(sizeof(Type)) - exp - 1));
    UType ux = x;
    if ((ux & mask) != mask) {
      return set_neg_overflow_int<To_Policy>(to, dir);
    }
    ux <<= exp;
    Type n = ~(Type(~ux));
    if (PPL_LT_SILENT(n, (Extended_Int<To_Policy, Type>::min))) {
      return set_neg_overflow_int<To_Policy>(to, dir);
    }
    to = n;
  }
  else {
    if constexpr (!To_Policy::check_overflow) {
      to = static_cast<Type>(x << exp);
      return V_EQ;
    }
    if (exp >= (sizeof_to_bits(sizeof(Type)) - 1)) {
      if (x == 0) {
        to = 0;
        return V_EQ;
      }
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
    if (x > Extended_Int<To_Policy, Type>::max >> exp) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
    to = static_cast<Type>(x << exp);
  }
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Computes the centered residue modulo a power of two.

  The residue convention is the half-open interval [-2^(exp-1), 2^(exp-1));
  ties select the negative representative and exponent zero gives zero.
  Unsigned storage cannot represent a negative residue, so report its range
  outcome. The final assignment also accounts for policy-reserved encodings.

  @satisfies PPL-SPEC-000839

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
smod_2exp_unsigned_int(Type& to, const Type x, unsigned int exp,
                       Rounding_Dir dir) {
  if (exp == 0) {
    to = 0;
    return V_EQ;
  }
  Type residue;
  if (exp > sizeof_to_bits(sizeof(Type))) {
    residue = x;
  }
  else {
    Type v = ((exp == sizeof_to_bits(sizeof(Type))) ? x : (x & ((Type(1) << exp) - 1)));
    if (v >= (Type(1) << (exp - 1))) {
      return set_neg_overflow_int<To_Policy>(to, dir);
    }
    else {
      residue = v;
    }
  }
  return assign<To_Policy, Checked_Number_Transparent_Policy<Type>>
    (to, residue, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Computes the centered signed residue modulo a power of two.

  The residue convention is the half-open interval [-2^(exp-1), 2^(exp-1));
  ties select the negative representative and exponent zero gives zero.
  Large exponents preserve the source. Final policy assignment checks
  reserved encodings.

  @satisfies PPL-SPEC-000839

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
smod_2exp_signed_int(Type& to, const Type x, unsigned int exp,
                     Rounding_Dir dir) {
  if (exp == 0) {
    to = 0;
    return V_EQ;
  }
  Type residue;
  if (exp >= sizeof_to_bits(sizeof(Type))) {
    residue = x;
  }
  else {
    // Here 0 < exp < the bit width, so the positive mask fits Type.
    const Type m = static_cast<Type>(Type(1) << (exp - 1));
    // Integral promotion preserves the residue range [-m, m-1].
    residue = static_cast<Type>((x & (m - 1)) - (x & m));
  }
  return assign<To_Policy, Checked_Number_Transparent_Policy<Type>>
    (to, residue, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Computes the nonnegative residue modulo a power of two.

  Mask the low exp bits, or preserve the source when the exponent reaches
  the storage width. Final policy assignment checks reserved encodings.

  @satisfies PPL-SPEC-000839

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
umod_2exp_unsigned_int(Type& to, const Type x, unsigned int exp,
                       Rounding_Dir dir) {
  Type residue;
  if (exp >= sizeof_to_bits(sizeof(Type))) {
    residue = x;
  }
  else {
    residue = x & ((Type(1) << exp) - 1);
  }
  return assign<To_Policy, Checked_Number_Transparent_Policy<Type>>
    (to, residue, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Computes a signed-storage nonnegative residue modulo a power of two.

  Use an unsigned mask when the exponent can reach the sign bit. A
  sufficiently large modulus with a negative source requires an
  unrepresentable positive residue; report its range outcome. Final policy
  assignment checks reserved encodings.

  @satisfies PPL-SPEC-000839

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
umod_2exp_signed_int(Type& to, const Type x, unsigned int exp,
                     Rounding_Dir dir) {
  Type residue;
  if (exp >= sizeof_to_bits(sizeof(Type))) {
    if (x < 0) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
    residue = x;
  }
  else {
    // Build the mask unsigned: exp may select the sign bit of Type.
    typedef typename C_Integer<Type>::other_type UType;
    const UType mask = static_cast<UType>((UType(1) << exp) - 1);
    // The residue fits Type; assignment also checks policy-reserved encodings.
    residue = static_cast<Type>(static_cast<UType>(x) & mask);
  }
  return assign<To_Policy, Checked_Number_Transparent_Policy<Type>>
    (to, residue, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Computes the floor square root and residual without multiplication.

  The unsigned source is processed two bits at a time, from the most
  significant pair. q accumulates the root and r the remainder by trial
  subtraction. On return, from equals q*q + r mathematically and r is less
  than 2*q+1. The output references must be distinct; the source is passed
  by value.

  @satisfies PPL-SPEC-000840

  \endif

  \param q
  Receives the integer square root.
  \param r
  The value receiving the computed result.
  \param from
  The source value to convert or copy.
*/
template <typename Type>
inline void
isqrt_rem(Type& q, Type& r, const Type from) {
  q = 0;
  r = from;
  Type t(1);
  for (t <<= sizeof_to_bits(sizeof(Type)) - 2; t != 0; t >>= 2) {
    Type s = q + t;
    if (s <= r) {
      r -= s;
      q = s + t;
    }
    q >>= 1;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Rounds the square root of a finite unsigned integer.

  Compute the floor root and residual with isqrt_rem(). A nonzero residual
  requires a one-step correction for upward rounding; strict requests
  distinguish exact squares from inexact roots.

  @satisfies PPL-SPEC-000840

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
sqrt_unsigned_int(Type& to, const Type from, Rounding_Dir dir) {
  Type rem;
  isqrt_rem(to, rem, from);
  if (round_not_requested(dir)) {
    if (!round_strict_relation(dir)) {
      return V_GE;
    }
    if (round_not_needed(dir)) {
      return V_EQ;
    }
  }
  if (rem == 0) {
    return V_EQ;
  }
  return round_gt_int<To_Policy>(to, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Rounds the square root of a nonnegative finite signed integer.

  Use unsigned storage for the digit-by-digit algorithm's sign-bit
  intermediate, then assign the root back to signed storage. Enabled
  negative-input checking reports its diagnostic; otherwise nonnegativity is
  required.

  @satisfies PPL-SPEC-000840

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
sqrt_signed_int(Type& to, const Type from, Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_sqrt_neg, from < 0)) {
    return assign_nan<To_Policy>(to, V_SQRT_NEG);
  }
  // The digit-by-digit algorithm needs the unsigned sign-bit intermediate.
  typedef typename C_Integer<Type>::other_type UType;
  UType u_to;
  const Result r = sqrt_unsigned_int<To_Policy, From_Policy>(
    u_to, static_cast<UType>(from), dir);
  to = static_cast<Type>(u_to);
  return r;
}

/*! \if Include_Implementation_Details
  \brief
  Adds a product using a checked product followed by a checked sum.

  The operation is not fused. If the product overflows, cancellation may
  make the final result unknowable: report V_UNKNOWN_NEG_OVERFLOW or
  V_UNKNOWN_POS_OVERFLOW rather than a false finite answer. A sign that
  establishes final range failure uses the directed overflow outcome.

  @satisfies PPL-SPEC-000842

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
add_mul_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  Type z;
  Result r = mul<To_Policy, From1_Policy, From2_Policy>(z, x, y, dir);
  switch (result_overflow(r)) {
  case 0:
    return add<To_Policy, To_Policy, To_Policy>(to, to, z, dir);
  case -1:
    if (to <= 0) {
      return set_neg_overflow_int<To_Policy>(to, dir);
    }
    return assign_nan<To_Policy>(to, V_UNKNOWN_NEG_OVERFLOW);
  case 1:
    if (to >= 0) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
    return assign_nan<To_Policy>(to, V_UNKNOWN_POS_OVERFLOW);
  default:
    PPL_UNREACHABLE;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Subtracts a product using a checked product followed by subtraction.

  The operation is not fused. Intermediate overflow may prevent a numeric
  answer despite cancellation in the complete expression. In particular,
  zero minus a positive overflowing product might be the signed minimum, so
  that case cannot be classified as positive or negative final overflow from
  the product alone.

  @satisfies PPL-SPEC-000842

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
inline Result
sub_mul_int(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  Type z;
  Result r = mul<To_Policy, From1_Policy, From2_Policy>(z, x, y, dir);
  switch (result_overflow(r)) {
  case 0:
    return sub<To_Policy, To_Policy, To_Policy>(to, to, z, dir);
  case -1:
    if (to >= 0) {
      return set_pos_overflow_int<To_Policy>(to, dir);
    }
    return assign_nan<To_Policy>(to, V_UNKNOWN_NEG_OVERFLOW);
  case 1:
    // At zero, negating a positive overflowing product may equal signed MIN.
    if (to < 0) {
      return set_neg_overflow_int<To_Policy>(to, dir);
    }
    return assign_nan<To_Policy>(to, V_UNKNOWN_POS_OVERFLOW);
  default:
    PPL_UNREACHABLE;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Writes a character-sized integer as a number rather than a character.

  Use ordinary stream insertion after promotion to int. Numeric_Format and
  rounding direction do not alter integral output; stream failures retain
  ordinary stream behavior.

  @satisfies PPL-SPEC-000529

  \endif

  \param os
  The stream to which the representation is written.
  \param from
  The source value to convert or copy.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename Type>
inline Result
output_char(std::ostream& os, Type& from,
            const Numeric_Format&, Rounding_Dir) {
  os << int(from);
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Writes an integer using its ordinary stream insertion operator.

  Numeric_Format and rounding direction do not alter integral output; stream
  failures retain ordinary stream behavior.

  @satisfies PPL-SPEC-000529

  \endif

  \param os
  The stream to which the representation is written.
  \param from
  The source value to convert or copy.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename Type>
inline Result
output_int(std::ostream& os, Type& from, const Numeric_Format&, Rounding_Dir) {
  os << from;
  return V_EQ;
}

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_signed_int_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_signed_int_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_signed_int_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_signed_int_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_signed_int_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_signed_int_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_unsigned_int_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_unsigned_int_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_unsigned_int_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_unsigned_int_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_unsigned_int_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_FLOOR(assign_unsigned_int_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_signed_int_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_signed_int_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_signed_int_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_signed_int_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_signed_int_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_signed_int_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_unsigned_int_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_unsigned_int_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_unsigned_int_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_unsigned_int_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_unsigned_int_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_CEIL(assign_unsigned_int_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_signed_int_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_signed_int_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_signed_int_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_signed_int_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_signed_int_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_signed_int_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_unsigned_int_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_unsigned_int_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_unsigned_int_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_unsigned_int_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_unsigned_int_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_TRUNC(assign_unsigned_int_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_NEG(neg_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_signed_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_signed_int, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_signed_int, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_signed_int, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_signed_int, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_signed_int, signed long long, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_unsigned_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_unsigned_int, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_unsigned_int, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_unsigned_int, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_unsigned_int, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_ADD(add_unsigned_int, unsigned long long, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_signed_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_signed_int, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_signed_int, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_signed_int, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_signed_int, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_signed_int, signed long long, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_unsigned_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_unsigned_int, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_unsigned_int, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_unsigned_int, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_unsigned_int, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_SUB(sub_unsigned_int, unsigned long long, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_signed_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_signed_int, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_signed_int, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_signed_int, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_signed_int, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_signed_int, signed long long, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_unsigned_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_unsigned_int, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_unsigned_int, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_unsigned_int, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_unsigned_int, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000831
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_MUL(mul_unsigned_int, unsigned long long, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_signed_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_signed_int, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_signed_int, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_signed_int, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_signed_int, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_signed_int, signed long long, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_unsigned_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_unsigned_int, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_unsigned_int, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_unsigned_int, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_unsigned_int, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000832
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_DIV(div_unsigned_int, unsigned long long, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_signed_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_signed_int, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_signed_int, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_signed_int, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_signed_int, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_signed_int, signed long long, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_unsigned_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_unsigned_int, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_unsigned_int, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_unsigned_int, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_unsigned_int, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000833
  @satisfies PPL-SPEC-000834
*/
PPL_SPECIALIZE_IDIV(idiv_unsigned_int, unsigned long long, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_signed_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_signed_int, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_signed_int, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_signed_int, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_signed_int, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_signed_int, signed long long, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_unsigned_int, char, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_unsigned_int, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_unsigned_int, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_unsigned_int, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_unsigned_int, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000833
*/
PPL_SPECIALIZE_REM(rem_unsigned_int, unsigned long long, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000837
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000838
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000839
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_signed_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_signed_int, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_signed_int, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_signed_int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_signed_int, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_signed_int, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000840
*/
PPL_SPECIALIZE_SQRT(sqrt_unsigned_int, unsigned long long, unsigned long long)

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_ABS(abs_generic, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_ABS(abs_generic, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_ABS(abs_generic, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_ABS(abs_generic, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_ABS(abs_generic, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000836
*/
PPL_SPECIALIZE_ABS(abs_generic, signed long long, signed long long)
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ABS(assign_unsigned_int_unsigned_int, char, char)
#endif
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ABS(assign_unsigned_int_unsigned_int, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ABS(assign_unsigned_int_unsigned_int, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ABS(assign_unsigned_int_unsigned_int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ABS(assign_unsigned_int_unsigned_int, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000161
  @satisfies PPL-SPEC-000165
  @satisfies PPL-SPEC-000835
*/
PPL_SPECIALIZE_ABS(assign_unsigned_int_unsigned_int, unsigned long long, unsigned long long)

/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, char, char, char)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, signed long long, signed long long, signed long long)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, unsigned long long, unsigned long long, unsigned long long)

/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      char, char, char, char, char)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      signed char, signed char, signed char,
                      signed char, signed char)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      signed short, signed short, signed short,
                      signed short, signed short)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      signed int, signed int, signed int,
                      signed int, signed int)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      signed long, signed long, signed long,
                      signed long, signed long)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      signed long long, signed long long, signed long long,
                      signed long long, signed long long)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      unsigned char, unsigned char, unsigned char,
                      unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      unsigned short, unsigned short, unsigned short,
                      unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      unsigned int, unsigned int, unsigned int,
                      unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      unsigned long, unsigned long, unsigned long,
                      unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact,
                      unsigned long long, unsigned long long,
                      unsigned long long, unsigned long long,
                      unsigned long long)

/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, char, char, char)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, signed long long, signed long long, signed long long)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, unsigned long long, unsigned long long, unsigned long long)

/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, char)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, signed char)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, signed short)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, signed int)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, signed long)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, signed long long)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, unsigned char)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, unsigned short)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, unsigned int)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, unsigned long)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_generic, unsigned long long)

/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, char, char)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, signed long long, signed long long)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_generic, unsigned long long, unsigned long long)

/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, char, char, char)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, signed long long, signed long long, signed long long)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_int, unsigned long long, unsigned long long, unsigned long long)

/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, char, char, char)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, signed char, signed char, signed char)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, signed short, signed short, signed short)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, signed int, signed int, signed int)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, signed long, signed long, signed long)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, signed long long, signed long long, signed long long)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, unsigned char, unsigned char, unsigned char)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, unsigned short, unsigned short, unsigned short)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, unsigned int, unsigned int, unsigned int)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, unsigned long, unsigned long, unsigned long)
/*!
  @satisfies PPL-SPEC-000842
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_int, unsigned long long, unsigned long long, unsigned long long)

/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, char)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, signed char)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, signed short)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, signed int)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, signed long)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, signed long long)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, unsigned char)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, unsigned short)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, unsigned int)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, unsigned long)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, unsigned long long)

/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_char, char)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_char, signed char)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_int, signed short)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_int, signed int)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_int, signed long)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_int, signed long long)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_char, unsigned char)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_int, unsigned short)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_int, unsigned int)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_int, unsigned long)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_int, unsigned long long)

} // namespace Checked

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CHECKED_INT_INLINES_HH)
