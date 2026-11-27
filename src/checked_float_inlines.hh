/* Specialized "checked" functions for native floating-point numbers.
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

#ifndef PPL_CHECKED_FLOAT_INLINES_HH
#define PPL_CHECKED_FLOAT_INLINES_HH 1

#include "compiler.hh"
#include <cfloat>
#include <cmath>
#include <limits>
#include <type_traits>

namespace Parma_Polyhedra_Library {

namespace Checked {

/*!
  @satisfies PPL-SPEC-000523 Selects the configured native multiply/add precision. */
inline float
multiply_add(float x, float y, float z) {
#if PPL_HAVE_DECL_FMAF && defined(FP_FAST_FMAF) \
  && !defined(__FreeBSD__)
  return fmaf(x, y, z);
#else
  return x*y + z;
#endif
}

/*!
  @satisfies PPL-SPEC-000523 Selects the configured native multiply/add precision. */
inline double
multiply_add(double x, double y, double z) {
#if PPL_HAVE_DECL_FMA && defined(FP_FAST_FMA) \
  && !defined(__FreeBSD__)
  return fma(x, y, z);
#else
  return x*y + z;
#endif
}

/*!
  @satisfies PPL-SPEC-000523 Selects the configured native multiply/add precision. */
inline long double
multiply_add(long double x, long double y, long double z) {
#if PPL_HAVE_DECL_FMAL && defined(FP_FAST_FMAL) \
  && !defined(__FreeBSD__)
  return fmal(x, y, z);
#else
  return x*y + z;
#endif
}

#if PPL_HAVE_DECL_RINTF
/*!
    @satisfies PPL-SPEC-001637
*/
inline float
round_to_integer(float x) {
  return rintf(x);
}
#endif

/*!
    @satisfies PPL-SPEC-001637
*/
inline double
round_to_integer(double x) {
  return rint(x);
}

#if PPL_HAVE_DECL_RINTL
/*!
    @satisfies PPL-SPEC-001637
*/
inline long double
round_to_integer(long double x) {
  return rintl(x);
}
#elif !PPL_CXX_PROVIDES_PROPER_LONG_DOUBLE
// If proper long doubles are not provided, this is most likely
// because long double and double are the same type: use rint().
inline long double
round_to_integer(long double x) {
  return rint(x);
}
#elif defined(__i386__) && defined(__GNUC__)
// On Cygwin, we have proper long doubles but rintl() is not defined:
// luckily, one machine instruction is enough to save the day.
inline long double
round_to_integer(long double x) {
  long double i;
  __asm__ ("frndint" : "=t" (i) : "0" (x));
  return i;
}
#endif

/*!
    @satisfies PPL-SPEC-000124
*/
inline bool
fpu_direct_rounding(Rounding_Dir dir) {
  return round_direct(dir) || round_not_requested(dir);
}

/*!
    @satisfies PPL-SPEC-000124
*/
inline bool
fpu_inverse_rounding(Rounding_Dir dir) {
  return round_inverse(dir);
}

// The FPU mode is "round down".
//
// The result of the rounded down multiplication is thus computed directly.
//
//   a = 0.3
//   b = 0.1
//   c_i = a * b = 0.03
//   c = c_i = 0.0
//
// To obtain the result of the rounded up multiplication
// we do -(-a * b).
//
//   a = 0.3
//   b = 0.1
//   c_i = -a * b = -0.03
//
// Here c_i should be forced to lose excess precision, otherwise the
// FPU will truncate using the rounding mode in force, which is "round down".
//
//   c_i = -c_i = 0.03
//   c = c_i = 0.0
//
// Wrong result: we should have obtained c = 0.1.

/*!
    @satisfies PPL-SPEC-001637
*/
inline void
limit_precision(const float& v) {
  PPL_CC_FLUSH(v);
}

/*!
    @satisfies PPL-SPEC-001637
*/
inline void
limit_precision(const double& v) {
  PPL_CC_FLUSH(v);
}

/*!
    @satisfies PPL-SPEC-001637
*/
inline void
limit_precision(const long double&) {
}

// Recognize native formats whose evaluation may have extra range or precision.
template <typename Raw>
inline constexpr bool native_value_needs_materialization
  = std::is_floating_point_v<Raw> && (FLT_EVAL_METHOD != 0)
    && ((FLT_EVAL_METHOD < 0) || (FLT_EVAL_METHOD > 2)
        || ((std::numeric_limits<Raw>::digits)
             < ((FLT_EVAL_METHOD == 1) ? DBL_MANT_DIG : LDBL_MANT_DIG))
        || ((std::numeric_limits<Raw>::max_exponent)
             < ((FLT_EVAL_METHOD == 1) ? DBL_MAX_EXP : LDBL_MAX_EXP))
        || ((std::numeric_limits<Raw>::min_exponent)
             > ((FLT_EVAL_METHOD == 1) ? DBL_MIN_EXP : LDBL_MIN_EXP)));

/*! \if Include_Implementation_Details
  \brief
  Materializes a value at its native floating format when necessary.

  When the evaluation format has excess range or precision, a volatile store
  rounds to Raw under the current hardware direction. Otherwise return the
  value directly. No arithmetic or rounding-mode change is introduced.

  @satisfies PPL-SPEC-001637

  \endif

  \param value
  The value to assign or inspect.
  \return
  The value rounded to its native floating representation when required.
*/
template <typename Raw>
inline Raw
materialize_native_value(const Raw& value) {
  static_assert(std::is_floating_point_v<Raw>, "native floating value required");
  if constexpr (native_value_needs_materialization<Raw>) {
    const volatile Raw stored = value;
    return stored;
  }
  else {
    return value;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Classifies a native floating payload under the requested categories.

  Check admitted NaN when nan or sign is requested, then infinities when inf
  is requested, then sign relative to zero. If no requested category
  determines a result, return V_LGE. Both zero signs classify as zero; the
  relations here describe sign, not rounding error.

  @satisfies PPL-SPEC-000322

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
template <typename Policy, typename T>
inline Result
classify_float(const T v, bool nan, bool inf, bool sign) {
  Float<T> f(v);
  if ((nan || sign) && CHECK_P(Policy::has_nan, f.u.binary.is_nan())) {
    return V_NAN;
  }
  if (inf) {
    if constexpr (Policy::has_infinity) {
      int sign_inf = f.u.binary.inf_sign();
      if (sign_inf < 0) {
        return V_EQ_MINUS_INFINITY;
      }
      if (sign_inf > 0) {
        return V_EQ_PLUS_INFINITY;
      }
    }
    else {
      PPL_ASSERT(f.u.binary.inf_sign() == 0);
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
  @satisfies PPL-SPEC-000321 Recognizes a native floating-point NaN. */
template <typename Policy, typename T>
inline bool
is_nan_float(const T v) {
  Float<T> f(v);
  return CHECK_P(Policy::has_nan, f.u.binary.is_nan());
}

/*!
    @satisfies PPL-SPEC-000321
*/
template <typename Policy, typename T>
inline bool
is_inf_float(const T v) {
  Float<T> f(v);
  return CHECK_P(Policy::has_infinity, (f.u.binary.inf_sign() != 0));
}
/*!
  @satisfies PPL-SPEC-000321 Recognizes native negative infinity. */
template <typename Policy, typename T>
inline bool
is_minf_float(const T v) {
  Float<T> f(v);
  return CHECK_P(Policy::has_infinity, (f.u.binary.inf_sign() < 0));
}

/*!
  @satisfies PPL-SPEC-000321 Recognizes native positive infinity. */
template <typename Policy, typename T>
inline bool
is_pinf_float(const T v) {
  Float<T> f(v);
  return CHECK_P(Policy::has_infinity, (f.u.binary.inf_sign() > 0));
}


/*!
  @satisfies PPL-SPEC-000323 Recognizes finite integral native values
    and both signed infinities, and rejects quiet NaNs.

  \param v
  The value to inspect or modify.
  \return
  \c true if the value is integral; \c false otherwise.
*/
template <typename Policy, typename T>
inline bool
is_int_float(const T v) {
  return round_to_integer(v) == v;
}

/*! \if Include_Implementation_Details
  \brief
  Stores native signed infinity or a quiet NaN and returns its class.

  The requested class must be VC_MINUS_INFINITY, VC_PLUS_INFINITY or VC_NAN.
  The configured format must support the stored value. NaN sign and payload
  are unspecified, and no result handler is invoked.

  @satisfies PPL-SPEC-000324
  @satisfies PPL-SPEC-000849

  \endif

  \param v
  The value to inspect or modify.
  \param c
  The numeric class to assign or inspect.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename T>
inline Result
assign_special_float(T& v, Result_Class c, Rounding_Dir) {
  PPL_ASSERT(c == VC_MINUS_INFINITY || c == VC_PLUS_INFINITY || c == VC_NAN);
  switch (c) {
  case VC_MINUS_INFINITY:
    v = -HUGE_VAL;
    return V_EQ_MINUS_INFINITY;
  case VC_PLUS_INFINITY:
    v = HUGE_VAL;
    return V_EQ_PLUS_INFINITY;
  case VC_NAN:
    v = static_cast<T>(PPL_NAN);
    return V_NAN;
  default:
    PPL_UNREACHABLE;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Replaces a floating value with its immediate native predecessor.

  The input must be finite or positive infinity, and must not be NaN. Either
  zero becomes the smallest negative subnormal. Reverse magnitude stepping
  for negative values, retaining the sign when approaching zero.

  @satisfies PPL-SPEC-001637

  \endif

  \param v
  The value to inspect or modify.
*/
template <typename T>
inline void
pred_float(T& v) {
  Float<T> f(v);
  PPL_ASSERT(!f.u.binary.is_nan());
  PPL_ASSERT(f.u.binary.inf_sign() >= 0);
  if (f.u.binary.zero_sign() > 0) {
    f.u.binary.negate();
    f.u.binary.inc();
  }
  else if (f.u.binary.sign_bit()) {
    f.u.binary.inc();
  }
  else {
    f.u.binary.dec();
  }
  v = f.value();
}

/*! \if Include_Implementation_Details
  \brief
  Replaces a floating value with its immediate native successor.

  The input must be finite or negative infinity, and must not be NaN. Either
  zero becomes the smallest positive subnormal. Reverse magnitude stepping
  for negative values, retaining the sign when approaching zero.

  @satisfies PPL-SPEC-001637

  \endif

  \param v
  The value to inspect or modify.
*/
template <typename T>
inline void
succ_float(T& v) {
  Float<T> f(v);
  PPL_ASSERT(!f.u.binary.is_nan());
  PPL_ASSERT(f.u.binary.inf_sign() <= 0);
  if (f.u.binary.zero_sign() < 0) {
    f.u.binary.negate();
    f.u.binary.inc();
  }
  else if (!f.u.binary.sign_bit()) {
    f.u.binary.inc();
  }
  else {
    f.u.binary.dec();
  }
  v = f.value();
}

/*! \if Include_Implementation_Details
  \brief
  Rounds below the current floating value after a negative residual.

  The exact value lies strictly below the current payload. For downward
  rounding select its predecessor, including negative infinity at the lower
  finite endpoint; otherwise retain the current bound.

  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000203
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205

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
round_lt_float(To& to, Rounding_Dir dir) {
  if (round_down(dir)) {
    pred_float(to);
    return (Float<To>(to).u.binary.inf_sign() < 0) ? V_GT_MINUS_INFINITY : V_GT;
  }
  return V_LT;
}

/*! \if Include_Implementation_Details
  \brief
  Rounds above the current floating value after a positive residual.

  The exact value lies strictly above the current payload. For upward
  rounding select its successor, including positive infinity at the upper
  finite endpoint; otherwise retain the current bound.

  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000203
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205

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
round_gt_float(To& to, Rounding_Dir dir) {
  if (round_up(dir)) {
    succ_float(to);
    return (Float<To>(to).u.binary.inf_sign() > 0) ? V_LT_PLUS_INFINITY : V_LT;
  }
  return V_GT;
}


/*!
  @satisfies PPL-SPEC-000341 Prepares strict native integral conversion status.
    @satisfies PPL-SPEC-000342 Prepares strict delegated integral conversion status.
    @satisfies PPL-SPEC-000344 Prepares strict native narrowing status.
    @satisfies PPL-SPEC-000345 Prepares strict delegated native narrowing status.
    @satisfies PPL-SPEC-000484 Prepares native binary arithmetic inexact status.
    @satisfies PPL-SPEC-000501 Prepares native square-root inexact status.
    @satisfies PPL-SPEC-000504 Prepares additive power-of-two inexact status.
    @satisfies PPL-SPEC-000505 Prepares scaling power-of-two inexact status.
    @satisfies PPL-SPEC-000508 Prepares centered-residue relation precision.
    @satisfies PPL-SPEC-000509 Prepares nonnegative-residue relation precision.
    @satisfies PPL-SPEC-000523 Prepares native accumulation relation precision. */
template <typename Policy>
inline void
prepare_inexact(Rounding_Dir dir) {
  if (Policy::check_fpu_inexact
      && !round_not_needed(dir) && round_strict_relation(dir)) {
    fpu_reset_inexact();
  }
}

/*! \if Include_Implementation_Details
  \brief
  Derives an exact-to-computed relation from the rounding request.

  A strict exactness request establishes equality. Otherwise consult the FPU
  inexact flag only when policy and request enable it. If definite
  information is unavailable, retain a weak directed relation or V_LGE
  rather than claiming a strict comparison.

  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000344
  @satisfies PPL-SPEC-000345
  @satisfies PPL-SPEC-000484
  @satisfies PPL-SPEC-000501
  @satisfies PPL-SPEC-000504
  @satisfies PPL-SPEC-000505
  @satisfies PPL-SPEC-000508
  @satisfies PPL-SPEC-000509
  @satisfies PPL-SPEC-000523

  \endif

  \param dir
  The rounding direction and associated checking flags.
  \return
  The relation flags established between the operands.
*/
template <typename Policy>
inline Result
result_relation(Rounding_Dir dir) {
  if (round_not_needed(dir) && round_strict_relation(dir)) {
    return V_EQ;
  }
  if (Policy::check_fpu_inexact
      && !round_not_needed(dir) && round_strict_relation(dir)) {
    switch (fpu_check_inexact()) {
    default:
      // All documented inexact-query results are handled by the case labels.
      break;
    case 0:
      return V_EQ;
    case -1:
      goto unknown;
    case 1:
      break;
    }
    switch (round_dir(dir)) {
    case ROUND_DOWN:
      return V_GT;
    case ROUND_UP:
      return V_LT;
    default:
      return V_NE;
    }
  }
  else {
  unknown:
    switch (round_dir(dir)) {
    case ROUND_DOWN:
      return V_GE;
    case ROUND_UP:
      return V_LE;
    default:
      return V_LGE;
    }
  }
}

/*! \if Include_Implementation_Details
  \brief
  Adds the computed native value class to its rounding relation.

  Use result_relation(Rounding_Dir) for relation precision and inspect the
  stored encoding for either infinity class; finite values have VC_NORMAL.

  @satisfies PPL-SPEC-000346
  @satisfies PPL-SPEC-000484
  @satisfies PPL-SPEC-000523

  \endif

  \param value
  The value to assign or inspect.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The relation flags established between the operands.
*/
template <typename Policy, typename T>
inline Result
result_relation(const T& value, Rounding_Dir dir) {
  const Result relation = result_relation<Policy>(dir);
  const int infinity_sign = Float<T>(value).u.binary.inf_sign();
  return relation | static_cast<Result>((infinity_sign < 0) ? VC_MINUS_INFINITY
                                       : (infinity_sign > 0) ? VC_PLUS_INFINITY
                                       : VC_NORMAL);
}

/*!
  @satisfies PPL-SPEC-000343 Assigns a finite native value exactly to a
    same-size or wider native floating-point format.

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename To, typename From>
inline Result
assign_float_float_exact(To& to, const From from, Rounding_Dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  to = static_cast<To>(from);
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Converts between native floating formats with directed rounding.

  Use the current hardware direction directly when possible. Inverse
  rounding negates before conversion and after narrowing; otherwise save,
  set and restore the hardware direction. The configured native rounding
  protocol and nontrapping exceptions are required. Strict relation
  precision depends on available inexact information.

  @satisfies PPL-SPEC-000344
  @satisfies PPL-SPEC-000345
  @satisfies PPL-SPEC-000346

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
assign_float_float_inexact(To& to, const From from, Rounding_Dir dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  prepare_inexact<To_Policy>(dir);
  if (fpu_direct_rounding(dir)) {
    to = static_cast<To>(from);
  }
  else if (fpu_inverse_rounding(dir)) {
    From tmp = -from;
    to = static_cast<To>(tmp);
    limit_precision(to);
    to = -to;
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(dir));
    limit_precision(from);
    to = static_cast<To>(from);
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  return result_relation<To_Policy>(to, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Selects exact assignment or potentially inexact native conversion.

  Configured formats must permit exact containment when the source storage
  size does not exceed the destination size. A larger source uses the
  directed narrowing implementation.

  @satisfies PPL-SPEC-000343
  @satisfies PPL-SPEC-000344
  @satisfies PPL-SPEC-000345
  @satisfies PPL-SPEC-000346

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
assign_float_float(To& to, const From from, Rounding_Dir dir) {
  if (sizeof(From) > sizeof(To)) {
    return assign_float_float_inexact<To_Policy, From_Policy>(to, from, dir);
  }
  else {
    return assign_float_float_exact<To_Policy, From_Policy>(to, from, dir);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Stores the exact floor of a finite native floating value.

  The Result describes the integer-valued floor function, not its difference
  from the source. Nonintegral input requires the native upward-rounding
  protocol. Select direct, inverse or temporarily changed hardware rounding
  and restore the caller's direction.

  @satisfies PPL-SPEC-000325

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
floor_float(Type& to, const Type from, Rounding_Dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  if (fpu_direct_rounding(ROUND_DOWN)) {
    to = round_to_integer(from);
  }
  else if (fpu_inverse_rounding(ROUND_DOWN)) {
    to = round_to_integer(-from);
    limit_precision(to);
    to = -to;
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(ROUND_DOWN));
    limit_precision(from);
    to = round_to_integer(from);
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Stores the exact ceiling of a finite native floating value.

  The Result describes the integer-valued ceiling function, not its
  difference from the source. Nonintegral input requires the native upward-
  rounding protocol. Select direct, inverse or temporarily changed hardware
  rounding and restore the caller's direction.

  @satisfies PPL-SPEC-000325

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
ceil_float(Type& to, const Type from, Rounding_Dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  if (fpu_direct_rounding(ROUND_UP)) {
    to = round_to_integer(from);
  }
  else if (fpu_inverse_rounding(ROUND_UP)) {
    to = round_to_integer(-from);
    limit_precision(to);
    to = -to;
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(ROUND_UP));
    limit_precision(from);
    to = round_to_integer(from);
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Stores the exact truncation toward zero of a native floating value.

  Choose floor for nonnegative input and ceiling for negative input,
  preserving signed zero. The Result describes truncation itself.
  Nonintegral input requires the rounding protocol used by those helpers.

  @satisfies PPL-SPEC-000325
  @satisfies PPL-SPEC-000506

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
trunc_float(Type& to, const Type from, Rounding_Dir dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  if (from >= 0) {
    return floor<To_Policy, From_Policy>(to, from, dir);
  }
  else {
    return ceil<To_Policy, From_Policy>(to, from, dir);
  }
}

/*!
  @satisfies PPL-SPEC-000326 Assigns exact finite native negation. */
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
neg_float(Type& to, const Type from, Rounding_Dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  to = -from;
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Computes a native floating sum with the requested rounding direction.

  Enabled checks reject addition of opposite infinities and detect a NaN
  result. Select direct hardware evaluation, an inverse bound through
  negation, or a saved temporary hardware direction. Narrow before inverse
  negation so that excess precision cannot reverse the bound. Class and
  relation precision follow result_relation().

  @satisfies PPL-SPEC-000481
  @satisfies PPL-SPEC-000484

  @satisfies PPL-SPEC-001712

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
add_float(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if (To_Policy::check_inf_add_inf
      && is_inf_float<From1_Policy>(x) && (x == -y)) {
    return assign_nan<To_Policy>(to, V_INF_ADD_INF);
  }
  prepare_inexact<To_Policy>(dir);
  if (fpu_direct_rounding(dir)) {
    to = x + y;
  }
  else if (fpu_inverse_rounding(dir)) {
    to = -x - y;
    limit_precision(to);
    to = -to;
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(dir));
    limit_precision(x);
    limit_precision(y);
    to = x + y;
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  if (To_Policy::check_fpu_nan_result && is_nan<To_Policy>(to)) {
    return V_NAN;
  }
  return result_relation<To_Policy>(to, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Computes a native floating difference with the requested direction.

  Enabled checks reject subtraction of equal infinities and detect a NaN
  result. Select direct hardware evaluation, an inverse bound through
  reversed subtraction and negation, or a saved temporary hardware
  direction. Narrow before inverse negation; class and relation precision
  follow result_relation().

  @satisfies PPL-SPEC-000481
  @satisfies PPL-SPEC-000484

  @satisfies PPL-SPEC-001712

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
sub_float(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if (To_Policy::check_inf_sub_inf
      && is_inf_float<From1_Policy>(x) && (x == y)) {
    return assign_nan<To_Policy>(to, V_INF_SUB_INF);
  }
  prepare_inexact<To_Policy>(dir);
  if (fpu_direct_rounding(dir)) {
    to = x - y;
  }
  else if (fpu_inverse_rounding(dir)) {
    to = y - x;
    limit_precision(to);
    to = -to;
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(dir));
    limit_precision(x);
    limit_precision(y);
    to = x - y;
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  if (To_Policy::check_fpu_nan_result && is_nan<To_Policy>(to)) {
    return V_NAN;
  }
  return result_relation<To_Policy>(to, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Computes a native floating product with the requested direction.

  Enabled checks reject infinity times zero and detect a NaN result. For
  inverse rounding, negate one factor and narrow the product before its
  final negation. Other paths use direct evaluation or a saved temporary
  hardware direction. Class and relation precision follow result_relation().

  @satisfies PPL-SPEC-000482
  @satisfies PPL-SPEC-000484

  @satisfies PPL-SPEC-001712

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
mul_float(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if (To_Policy::check_inf_mul_zero
      && (((x == 0) && is_inf_float<From2_Policy>(y))
          ||
          ((y == 0) && is_inf_float<From1_Policy>(x)))) {
    return assign_nan<To_Policy>(to, V_INF_MUL_ZERO);
  }
  prepare_inexact<To_Policy>(dir);
  if (fpu_direct_rounding(dir)) {
    to = x * y;
  }
  else if (fpu_inverse_rounding(dir)) {
    to = x * -y;
    limit_precision(to);
    to = -to;
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(dir));
    limit_precision(x);
    limit_precision(y);
    to = x * y;
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  if (To_Policy::check_fpu_nan_result && is_nan<To_Policy>(to)) {
    return V_NAN;
  }
  return result_relation<To_Policy>(to, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Computes a native floating quotient with the requested direction.

  Enabled checks reject infinity divided by infinity, division by zero and a
  NaN result. For inverse rounding, negate the divisor and narrow the
  quotient before its final negation. Other paths use direct evaluation or a
  saved temporary hardware direction. Disabled checks require the
  corresponding valid input domain.

  @satisfies PPL-SPEC-000483
  @satisfies PPL-SPEC-000484

  @satisfies PPL-SPEC-001712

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
div_float(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if (To_Policy::check_inf_div_inf
      && is_inf_float<From1_Policy>(x) && is_inf_float<From2_Policy>(y)) {
    return assign_nan<To_Policy>(to, V_INF_DIV_INF);
  }
  if (To_Policy::check_div_zero && (y == 0)) {
    return assign_nan<To_Policy>(to, V_DIV_ZERO);
  }
  prepare_inexact<To_Policy>(dir);
  if (fpu_direct_rounding(dir)) {
    to = x / y;
  }
  else if (fpu_inverse_rounding(dir)) {
    to = x / -y;
    limit_precision(to);
    to = -to;
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(dir));
    limit_precision(x);
    limit_precision(y);
    to = x / y;
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  if (To_Policy::check_fpu_nan_result && is_nan<To_Policy>(to)) {
    return V_NAN;
  }
  return result_relation<To_Policy>(to, dir);
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief Assigns the exact binary value of a finite native floating source.

  The destination becomes a canonical rational, with either signed zero
  mapped to 0/1. This conversion requires no particular hardware direction
  and does not use a decimal approximation.

  The long-double specialization decomposes the significand into native
  unsigned-long chunks using exact powers of two. It then applies the
  binary exponent and canonicalizes, preserving precision beyond double.
*/
#endif
template <typename From>
inline void
assign_mpq_numeric_float(mpq_class& to, const From from);

/*! \if Include_Implementation_Details
  \brief
  Resolves a rounded quotient at an ambiguous integer boundary.

  Inputs are finite with a nonzero divisor; temp is integral or overflowed,
  and to already holds its truncation. Below the consecutive-integer limit,
  a quotient rounded toward zero cannot cross an integer boundary. A zero
  fused residual can prove exact division. Otherwise truncate the exact
  rational quotient and round that integer, preserving the native zero sign.
  This slow path is kept out of fast-path inlining.

  @satisfies PPL-SPEC-000506

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
  \param temp
  Scratch storage for intermediate values.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename Type>
#if defined(__GNUC__)
__attribute__((noinline))
#endif // defined(__GNUC__)
Result
idiv_float_integral(Type& to, const Type x, const Type y, Type temp,
                    Rounding_Dir dir) {
  constexpr Type exact_integer_limit
    = Type(2) / std::numeric_limits<Type>::epsilon();
  // Below 2^p every integer is representable. Rounding toward zero cannot
  // cross an integer boundary away from zero, so truncation remains exact
  // even when the rounded quotient is integral.
  if (std::fabs(temp) < exact_integer_limit) {
    const bool negative = std::signbit(x) != std::signbit(y);
    const Rounding_Dir quotient_dir = negative ? ROUND_UP : ROUND_DOWN;
    // Repeat the division unless its requested direction is toward zero.
    if (round_dir(dir) != quotient_dir) {
      (void) div_float<To_Policy, From1_Policy, From2_Policy>
        (temp, x, y, quotient_dir);
      return trunc<To_Policy, To_Policy>(to, temp, ROUND_NOT_NEEDED);
    }
    return V_EQ;
  }
#if (PPL_HAVE_DECL_FMAF || PPL_HAVE_DECL_FMA || PPL_HAVE_DECL_FMAL) \
  && !defined(__FreeBSD__)
  if constexpr ((PPL_HAVE_DECL_FMAF && std::is_same<Type, float>::value)
                || (PPL_HAVE_DECL_FMA && std::is_same<Type, double>::value)
                || (PPL_HAVE_DECL_FMAL
                    && std::is_same<Type, long double>::value)) {
    // Here temp is integral. Both x and the exact product temp*y are
    // integer multiples of the smallest subnormal value: a nonzero
    // fused residual cannot underflow to zero, even for subnormal y.
    // Only a fused operation proves equality; a rounded product does not.
    if (std::isfinite(temp) && (std::fma(-temp, y, x) == 0)) {
      return V_EQ;
    }
  }
#endif // (PPL_HAVE_DECL_FMAF || PPL_HAVE_DECL_FMA || PPL_HAVE_DECL_FMAL) && !defined(__FreeBSD__)
  // Larger rounded quotients can differ from the exact integer quotient.
  // Truncate the exact ratio, then round that integer in the caller's
  // direction, rather than truncating a rounded ratio.
  PPL_DIRTY_TEMP(mpq_class, numerator);
  PPL_DIRTY_TEMP(mpq_class, denominator);
  assign_mpq_numeric_float(numerator, x);
  assign_mpq_numeric_float(denominator, y);
  numerator /= denominator;
  PPL_DIRTY_TEMP(mpz_class, integer);
  mpz_tdiv_q(integer.get_mpz_t(), numerator.get_num().get_mpz_t(),
              numerator.get_den().get_mpz_t());
  if (::sgn(integer) == 0) {
    // Rational integers do not encode the native quotient's signed zero.
    to = std::copysign(Type(0), temp);
    return V_EQ;
  }
  return assign<To_Policy, Checked_Number_Transparent_Policy<mpz_class>>
    (to, integer, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Rounds the exact truncated quotient of two native floating values.

  Truncating a rounded nonintegral quotient is safe within the consecutive-
  integer range. An integral or overflowed quotient can be ambiguous, so
  delegate finite nonzero-divisor cases to idiv_float_integral(). Classify
  an infinite bound of a finite exact quotient with a strict relation; do
  not mistake division rounding for integer-quotient exactness.

  @satisfies PPL-SPEC-000506

  @satisfies PPL-SPEC-001712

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
idiv_float(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  Type temp;
  // A nonintegral rounded quotient cannot cross an integer boundary:
  // all integers in that precision range are representable. Its truncation
  // is therefore exact, without consulting the FPU inexact flag.
  Result r = div<To_Policy, From1_Policy, From2_Policy>
    (temp, x, y, round_dir(dir));
  if (result_class(r) != VC_NORMAL) {
    to = temp;
    // A quotient of finite operands and a nonzero divisor is finite, as is
    // its truncation. An infinite stored endpoint has a strict relation even
    // when the real division supplied only a nonstrict one.
    if (((result_class(r) == VC_MINUS_INFINITY)
         || (result_class(r) == VC_PLUS_INFINITY))
        && std::isfinite(x) && std::isfinite(y) && (y != 0)) {
      return (r - static_cast<Result>(result_relation(r)))
        | ((result_class(r) == VC_MINUS_INFINITY) ? V_GT : V_LT);
    }
    return r;
  }
  Result r1 = trunc<To_Policy, To_Policy>(to, temp, ROUND_NOT_NEEDED);
  PPL_ASSERT(r1 == V_EQ);
  if ((r == V_EQ) || ((to != temp) && std::isfinite(temp))) {
    return r1;
  }
  if (std::isfinite(x) && std::isfinite(y) && (y != 0)) {
    return idiv_float_integral<To_Policy, From1_Policy, From2_Policy>
      (to, x, y, temp, dir);
  }
  // The nonfinite path retains the division's directed bound. Delegated
  // rounding supplies no direction from which to infer an inequality.
  if (round_not_requested(dir)) {
    return V_LGE;
  }
  return round_up(dir) ? V_LE : V_GE;
}

/*! \if Include_Implementation_Details
  \brief
  Computes the exact native remainder from truncation toward zero.

  For finite inputs and a nonzero divisor, std::fmod preserves the
  dividend's sign, including zero, and the result is exact independently of
  direction. Enabled checks diagnose an infinite dividend, a zero divisor or
  a NaN result.

  @satisfies PPL-SPEC-000507
  @satisfies PPL-SPEC-000508
  @satisfies PPL-SPEC-000509

  @satisfies PPL-SPEC-001713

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
rem_float(Type& to, const Type x, const Type y, Rounding_Dir) {
  if (To_Policy::check_inf_mod && is_inf_float<From1_Policy>(x)) {
    return assign_nan<To_Policy>(to, V_INF_MOD);
  }
  if (To_Policy::check_div_zero && (y == 0)) {
    return assign_nan<To_Policy>(to, V_MOD_ZERO);
  }
  to = std::fmod(x, y);
#if defined(__INTEL_LLVM_COMPILER) \
  && (__INTEL_LLVM_COMPILER == 20260101 || __INTEL_LLVM_COMPILER == 20260201) \
  && defined(__linux__) && defined(__x86_64__)
  // Intel fmodf can reverse the sign of an exact zero under FE_DOWNWARD.
  // Restore the dividend's sign to preserve the fmod contract.
  if constexpr (std::is_same_v<Type, float>) {
    if (to == 0) {
      to = std::copysign(to, x);
    }
  }
#endif
  if (To_Policy::check_fpu_nan_result && is_nan<To_Policy>(to)) {
    return V_NAN;
  }
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000504
  @satisfies PPL-SPEC-000505
*/
struct Float_2exp {
  static constexpr bool has_nan = false;
  static constexpr bool has_infinity = false;
};

/*! \if Include_Implementation_Details
  \brief
  Adds an exactly represented positive power of two.

  exp must be below the width of unsigned long long, and its power must be
  finite and exactly representable in Type. Delegate value and Result
  selection to native addition; enabled NaN checking handles a NaN source
  first.

  @satisfies PPL-SPEC-000504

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
add_2exp_float(Type& to, const Type x, unsigned int exp, Rounding_Dir dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(x)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  PPL_ASSERT(exp < sizeof_to_bits(sizeof(unsigned long long)));
  return
    add<To_Policy, From_Policy, Float_2exp>(to,
                                            x,
                                            Type(1ULL << exp),
                                            dir);
}

/*! \if Include_Implementation_Details
  \brief
  Subtracts an exactly represented positive power of two.

  exp must be below the width of unsigned long long, and its power must be
  finite and exactly representable in Type. Delegate value and Result
  selection to native subtraction; enabled NaN checking handles a NaN source
  first.

  @satisfies PPL-SPEC-000504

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
sub_2exp_float(Type& to, const Type x, unsigned int exp, Rounding_Dir dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(x)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  PPL_ASSERT(exp < sizeof_to_bits(sizeof(unsigned long long)));
  return
    sub<To_Policy, From_Policy, Float_2exp>(to,
                                            x,
                                            Type(1ULL << exp),
                                            dir);
}

/*! \if Include_Implementation_Details
  \brief
  Scales by an exactly represented positive power of two.

  exp must be below the width of unsigned long long, and its power must be
  finite and exactly representable in Type. Delegate to native
  multiplication: scaling can still require rounding at range or subnormal
  limits.

  @satisfies PPL-SPEC-000505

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
mul_2exp_float(Type& to, const Type x, unsigned int exp, Rounding_Dir dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(x)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  PPL_ASSERT(exp < sizeof_to_bits(sizeof(unsigned long long)));
  return
    mul<To_Policy, From_Policy, Float_2exp>(to,
                                            x,
                                            Type(1ULL << exp),
                                            dir);
}

/*! \if Include_Implementation_Details
  \brief
  Divides by an exactly represented positive power of two.

  exp must be below the width of unsigned long long, and its power must be
  finite and exactly representable in Type. Delegate to native division:
  scaling can still require rounding at range or subnormal limits.

  @satisfies PPL-SPEC-000505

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
div_2exp_float(Type& to, const Type x, unsigned int exp, Rounding_Dir dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(x)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  PPL_ASSERT(exp < sizeof_to_bits(sizeof(unsigned long long)));
  return
    div<To_Policy, From_Policy, Float_2exp>(to,
                                            x,
                                            Type(1ULL << exp),
                                            dir);
}

/*! \if Include_Implementation_Details
  \brief
  Computes the exact centered residue modulo a power of two.

  The admitted power is finite and exact, with exp below the unsigned-long-
  long width. Begin with the truncating remainder, then move it into
  [-m/2,m/2), selecting the negative representative at a half-modulus tie.
  Each correction is exact by Sterbenz cancellation; no inexact query or
  particular hardware direction is required.

  @satisfies PPL-SPEC-000508

  @satisfies PPL-SPEC-001713

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
smod_2exp_float(Type& to, const Type x, unsigned int exp, Rounding_Dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(x)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  if (To_Policy::check_inf_mod && is_inf_float<From_Policy>(x)) {
    return assign_nan<To_Policy>(to, V_INF_MOD);
  }
  PPL_ASSERT(exp < sizeof_to_bits(sizeof(unsigned long long)));
  Type m = Type(1ULL << exp);
  rem_float<To_Policy, From_Policy, Float_2exp>(to, x, m, ROUND_IGNORE);
  Type m2 = m / 2;
  if (to < -m2) {
    // Both operands have magnitudes within a factor of two.
    // Sterbenz cancellation is exact under every hardware direction.
    to += m;
    return V_EQ;
  }
  else if (to >= m2) {
    to -= m;
    return V_EQ;
  }
  else {
    // The remainder is already in the centered half-open range [-m/2, m/2).
  }
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Computes a rounded nonnegative residue modulo a power of two.

  The admitted power is finite and exact, with exp below the unsigned-long-
  long width. A nonnegative truncating remainder is already exact. A
  negative remainder needs a possibly rounded addition of the modulus; its
  upper bound may equal the modulus and must not be reduced again. That
  addition requires the native rounding protocol.

  @satisfies PPL-SPEC-000509

  @satisfies PPL-SPEC-001713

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
umod_2exp_float(Type& to, const Type x, unsigned int exp, Rounding_Dir dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(x)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  if (To_Policy::check_inf_mod && is_inf_float<From_Policy>(x)) {
    return assign_nan<To_Policy>(to, V_INF_MOD);
  }
  PPL_ASSERT(exp < sizeof_to_bits(sizeof(unsigned long long)));
  Type m = Type(1ULL << exp);
  rem_float<To_Policy, From_Policy, Float_2exp>(to, x, m, ROUND_IGNORE);
  if (to < 0) {
    return add_float<To_Policy, From_Policy, Float_2exp>(to, to, m, dir);
  }
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000326 Assigns the exact finite native absolute value. */
template <typename To_Policy, typename From_Policy, typename Type>
inline Result
abs_float(Type& to, const Type from, Rounding_Dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  to = std::abs(from);
  return V_EQ;
}

// Keep the native operation at the requested floating-point observation
// point and use PowerPC's declared square-root facility. FreeBSD's binary64
// math-library entry can ignore rounding and inexact status.
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Selects the supported native finite square-root kernel for
    directed/delegated square-root assignment.
  \tparam Type Admitted Type type used by the selected operation.
  \param value Native floating-point operand of the square root.
  \return Native square root under the active floating-point environment.
  @satisfies PPL-SPEC-000501
*/
#endif
/* @satisfies PPL-SPEC-000501 */
template <typename Type>
inline Type
native_sqrt(const Type value) {
#if defined(__FreeBSD__) && defined(__GNUC__) && defined(_ARCH_PPCSQ)
  if constexpr (std::is_same_v<Type, float>) {
    Type result;
    __asm__ __volatile__("fsqrts %0,%1"
                         : "=f"(result) : "f"(value) : "memory");
    return result;
  }
  else if constexpr (std::is_same_v<Type, double>
#if PPL_CXX_LONG_DOUBLE_BINARY_FORMAT == PPL_FLOAT_IEEE754_DOUBLE
                || std::is_same_v<Type, long double>
#endif
  ) {
    const double input = static_cast<double>(value);
    double result;
    __asm__ __volatile__("fsqrt %0,%1"
                         : "=f"(result) : "f"(input) : "memory");
    return static_cast<Type>(result);
  }
#endif
  return std::sqrt(value);
}

/*! \if Include_Implementation_Details
  \brief
  Computes a directed native square root under the rounding protocol.

  Enabled checks handle NaN and negative input. There is no inverse-rounding
  identity through simple sign reversal, so use direct evaluation or save,
  set and restore the hardware direction. Strict relation precision depends
  on available inexact information.

  @satisfies PPL-SPEC-000501

  @satisfies PPL-SPEC-001715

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
sqrt_float(Type& to, const Type from, Rounding_Dir dir) {
  if (To_Policy::check_fpu_nan_result && is_nan<From_Policy>(from)) {
    return assign_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  if (To_Policy::check_sqrt_neg && (from < 0)) {
    return assign_nan<To_Policy>(to, V_SQRT_NEG);
  }
  prepare_inexact<To_Policy>(dir);
  if (fpu_direct_rounding(dir)) {
    to = native_sqrt(from);
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(dir));
    limit_precision(from);
    to = native_sqrt(from);
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  return result_relation<To_Policy>(dir);
}

/*! \if Include_Implementation_Details
  \brief
  Returns the native value's order relative to zero.

  Both zero signs return VR_EQ; a NaN returns VR_EMPTY. Ordinary negative
  and positive values return VR_LT and VR_GT without coefficient arithmetic.

  @satisfies PPL-SPEC-000327
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \return
  The native value's order relative to zero.
*/
template <typename Policy, typename Type>
inline Result_Relation
sgn_float(const Type x) {
  if (x > 0) {
    return VR_GT;
  }
  if (x < 0) {
    return VR_LT;
  }
  if (x == 0) {
    return VR_EQ;
  }
  return VR_EMPTY;
}

/*! \if Include_Implementation_Details
  \brief
  Returns the ordering of two native floating values.

  Opposite zero signs compare equal. If either value is NaN, return
  VR_EMPTY; otherwise return VR_LT, VR_EQ or VR_GT. No rounding direction is
  required.

  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The ordering of two native floating values.
*/
template <typename Policy1, typename Policy2, typename Type>
inline Result_Relation
cmp_float(const Type x, const Type y) {
  if (x > y) {
    return VR_GT;
  }
  if (x < y) {
    return VR_LT;
  }
  if (x == y) {
    return VR_EQ;
  }
  return VR_EMPTY;
}

/*! \if Include_Implementation_Details
  \brief
  Converts an integer to a potentially inexact native floating value.

  Use direct hardware rounding when possible; otherwise save, set and
  restore the requested direction. Prepare inexact status before conversion,
  and derive the returned relation from the available information.

  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346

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
assign_float_int_inexact(To& to, const From from, Rounding_Dir dir) {
  prepare_inexact<To_Policy>(dir);
  if (fpu_direct_rounding(dir)) {
    to = static_cast<To>(from);
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(dir));
    to = static_cast<To>(from);
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  return result_relation<To_Policy>(dir);
}

/*! \if Include_Implementation_Details
  \brief
  Selects exact or potentially inexact native integer conversion.

  A native integer width exceeding the destination's fraction-bit count can
  need rounding. Otherwise every source value is exactly representable and
  uses exact assignment.

  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346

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
assign_float_int(To& to, const From from, Rounding_Dir dir) {
  if constexpr (sizeof_to_bits(sizeof(From)) > Float<To>::Binary::MANTISSA_BITS) {
    return assign_float_int_inexact<To_Policy, From_Policy>(to, from, dir);
  }
  else {
    return assign_exact<To_Policy, From_Policy>(to, from, dir);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Selects a floating bound below the finite negative endpoint.

  Upward rounding stores the most negative finite value; downward or
  delegated rounding stores negative infinity. The exact value is strictly
  below the former or above the latter.

  @satisfies PPL-SPEC-000205

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename T>
inline Result
set_neg_overflow_float(T& to, Rounding_Dir dir) {
  switch (round_dir(dir)) {
  case ROUND_UP:
    {
      Float<T> f;
      f.u.binary.set_max(true);
      to = f.value();
      return V_LT_INF;
    }
  case ROUND_DOWN: // Fall through.
  case ROUND_IGNORE:
    to = -HUGE_VAL;
    return V_GT_MINUS_INFINITY;
  default:
    PPL_UNREACHABLE;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Selects a floating bound above the finite positive endpoint.

  Downward rounding stores the greatest finite value; upward or delegated
  rounding stores positive infinity. The exact value is strictly above the
  former or below the latter.

  @satisfies PPL-SPEC-000205

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename T>
inline Result
set_pos_overflow_float(T& to, Rounding_Dir dir) {
  switch (round_dir(dir)) {
  case ROUND_DOWN:
    {
      Float<T> f;
      f.u.binary.set_max(false);
      to = f.value();
      return V_GT_SUP;
    }
  case ROUND_UP: // Fall through.
  case ROUND_IGNORE:
    to = HUGE_VAL;
    return V_LT_PLUS_INFINITY;
  default:
    PPL_UNREACHABLE;
  }
}

/*! \if Include_Implementation_Details
  \brief
  Converts a finite GMP integer to a directed native floating bound.

  Find its binary exponent and discard low bits to form a native
  significand. Trailing zero bits determine whether that truncation is
  exact. Build the raw format, then make at most one predecessor or
  successor adjustment for an inexact value; an excessive exponent uses the
  directed overflow bound.

  @satisfies PPL-SPEC-000201
  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205
  @satisfies PPL-SPEC-000506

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
template <typename To_Policy, typename From_Policy, typename T>
inline Result
assign_float_mpz(T& to, const mpz_class& from, Rounding_Dir dir) {
  int sign = sgn(from);
  if (sign == 0) {
    to = 0;
    return V_EQ;
  }
  mpz_srcptr from_z = from.get_mpz_t();
  size_t exponent = mpz_sizeinbase(from_z, 2) - 1;
  if (exponent > size_t(Float<T>::Binary::EXPONENT_MAX)) {
    if (sign < 0) {
      return set_neg_overflow_float<To_Policy>(to, dir);
    }
    else {
      return set_pos_overflow_float<To_Policy>(to, dir);
    }
  }
  unsigned long zeroes = mpn_scan1(from_z->_mp_d, 0);
  size_t meaningful_bits = exponent - zeroes;
  mpz_t mantissa;
  mpz_init(mantissa);
  if (exponent > Float<T>::Binary::MANTISSA_BITS) {
    mpz_tdiv_q_2exp(mantissa,
                    from_z,
                    exponent - Float<T>::Binary::MANTISSA_BITS);
  }
  else {
    mpz_mul_2exp(mantissa, from_z, Float<T>::Binary::MANTISSA_BITS - exponent);
  }
  Float<T> f;
  f.u.binary.build(sign < 0, mantissa, static_cast<int>(exponent));
  mpz_clear(mantissa);
  to = f.value();
  if (meaningful_bits > Float<T>::Binary::MANTISSA_BITS) {
    if (sign < 0) {
      return round_lt_float<To_Policy>(to, dir);
    }
    else {
      return round_gt_float<To_Policy>(to, dir);
    }
  }
  return V_EQ;
}

/*! \if Include_Implementation_Details
  \brief
  Converts a finite canonical rational to a native floating bound.

  Require a positive denominator and a canonical representation. Estimate
  the binary exponent from numerator and denominator lengths, then scale one
  operand to obtain a significand and guard bit by integer division.
  Quotient remainder and discarded bits record inexactness, including at
  subnormal limits. Build the raw format and make at most one directed
  neighbor adjustment; handle underflow and overflow separately.

  @satisfies PPL-SPEC-000201
  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000203
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205
  @satisfies PPL-SPEC-000528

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
template <typename To_Policy, typename From_Policy, typename T>
inline Result
assign_float_mpq(T& to, const mpq_class& from, Rounding_Dir dir) {
  // Derive a binary exponent and quotient significand from the exact
  // rational. Retain a guard bit and division remainder to distinguish an
  // exact value from a bound requiring a final directed adjustment.
  const mpz_class& numer = from.get_num();
  const mpz_class& denom = from.get_den();
  if (denom == 1) {
    return assign_float_mpz<To_Policy, From_Policy>(to, numer, dir);
  }
  mpz_srcptr numer_z = numer.get_mpz_t();
  mpz_srcptr denom_z = denom.get_mpz_t();
  int sign = sgn(numer);
  long exponent = static_cast<long>(mpz_sizeinbase(numer_z, 2))
    - static_cast<long>(mpz_sizeinbase(denom_z, 2));
  if (exponent < Float<T>::Binary::EXPONENT_MIN_DENORM) {
    to = sign < 0 ? -T(0) : T(0);
  inexact:
    if (sign < 0) {
      return round_lt_float<To_Policy>(to, dir);
    }
    else {
      return round_gt_float<To_Policy>(to, dir);
    }
  }
  if (exponent > Float<T>::Binary::EXPONENT_MAX + 1) {
  overflow:
    if (sign < 0) {
      return set_neg_overflow_float<To_Policy>(to, dir);
    }
    else {
      return set_pos_overflow_float<To_Policy>(to, dir);
    }
  }
  unsigned int needed_bits = Float<T>::Binary::MANTISSA_BITS + 1;
  if (exponent < Float<T>::Binary::EXPONENT_MIN) {
    long diff = Float<T>::Binary::EXPONENT_MIN - exponent;
    needed_bits -= static_cast<unsigned int>(diff);
  }
  mpz_t mantissa;
  mpz_init(mantissa);
  {
    long shift = static_cast<long>(needed_bits) - exponent;
    if (shift > 0) {
      mpz_mul_2exp(mantissa, numer_z, static_cast<unsigned long>(shift));
      numer_z = mantissa;
    }
    else if (shift < 0) {
      shift = -shift;
      mpz_mul_2exp(mantissa, denom_z, static_cast<unsigned long>(shift));
      denom_z = mantissa;
    }
    else {
      // A zero shift needs no power-of-two scaling of the numerator or denominator.
    }
  }
  size_t bits{};
  bool inexact{};
  {
    mpz_class remainder;
    mpz_tdiv_qr(mantissa, remainder.get_mpz_t(), numer_z, denom_z);
    bits = mpz_sizeinbase(mantissa, 2);
    inexact = (::sgn(remainder) != 0);
  }
  if (bits == (needed_bits + 1)) {
    inexact = (inexact || mpz_odd_p(mantissa));
    mpz_tdiv_q_2exp(mantissa, mantissa, 1);
  }
  else {
    --exponent;
    if (exponent < Float<T>::Binary::EXPONENT_MIN) {
      // Discard the guard bit from the denormal significand as well.
      inexact = (inexact || mpz_odd_p(mantissa));
      mpz_tdiv_q_2exp(mantissa, mantissa, 1);
    }
  }
  if (exponent > Float<T>::Binary::EXPONENT_MAX) {
    mpz_clear(mantissa);
    goto overflow;
  }
  else if (exponent < Float<T>::Binary::EXPONENT_MIN - 1) {
    // Denormalized.
    exponent = Float<T>::Binary::EXPONENT_MIN - 1;
  }
  else {
    // The exponent already fits the destination encoding.
  }
  Float<T> f;
  f.u.binary.build(sign < 0, mantissa, static_cast<int>(exponent));
  mpz_clear(mantissa);
  to = f.value();
  if (inexact) {
    goto inexact;
  }
  return V_EQ;
}

/*!
    @satisfies PPL-SPEC-000521
    @satisfies PPL-SPEC-000522
*/
template <typename From1_Policy, typename From2_Policy, typename Type>
inline int
infinite_product_sign_float(const Type x, const Type y) {
  // Classify only a genuine infinite factor. A separately rounded finite
  // product could overflow even though a fused accumulation is finite.
  // Ordered comparisons exclude both zero and NaN as the other factor.
  if ((is_inf_float<From1_Policy>(x) && ((y < 0) || (y > 0)))
      || (is_inf_float<From2_Policy>(y) && ((x < 0) || (x > 0)))) {
    return ((x < 0) != (y < 0)) ? -1 : 1;
  }
  return 0;
}

/*! \if Include_Implementation_Details
  \brief
  Accumulates a native product with the configured multiply-add path.

  Use fused evaluation when configured, otherwise the permitted contracted
  or separate native evaluation. A directed bound must round every step in
  the requested direction. Inverse evaluation narrows before final negation;
  compiler barriers preserve that ordering where needed. Enabled checks
  handle indeterminate infinities, zero products and NaNs. The operation
  need not have one final rounding on every backend.

  @satisfies PPL-SPEC-000521
  @satisfies PPL-SPEC-000523

  @satisfies PPL-SPEC-001714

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
add_mul_float(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if (To_Policy::check_inf_mul_zero
      && (((x == 0) && is_inf_float<From2_Policy>(y))
          ||
          ((y == 0) && is_inf_float<From1_Policy>(x)))) {
    return assign_nan<To_Policy>(to, V_INF_MUL_ZERO);
  }
  if (To_Policy::check_inf_add_inf && is_inf_float<To_Policy>(to)
      && (infinite_product_sign_float<From1_Policy, From2_Policy>(x, y)
         == ((to < 0) ? 1 : -1))) {
    return assign_nan<To_Policy>(to, V_INF_ADD_INF);
  }
  prepare_inexact<To_Policy>(dir);
  if (fpu_direct_rounding(dir)) {
    to = multiply_add(x, y, to);
  }
  else if (fpu_inverse_rounding(dir)) {
    to = multiply_add(-x, y, -to);
    limit_precision(to);
#if defined(__clang__) && defined(__aarch64__)
    // Keep rounding before negation: Clang can otherwise fold the negation
    // into the FMA and change directed rounding on AArch64.
    // See also https://github.com/llvm/llvm-project/issues/188554.
    __asm__ __volatile__ ("" : "+w" (to));
#elif defined(__GNUC__) && defined(_AIX) && PPL_SIZEOF_LONG_DOUBLE == 8
    // Keep the rounded intermediate before negating binary64 long double.
    if constexpr (std::is_same<Type, long double>::value) {
      __asm__ __volatile__ ("" : "+d" (to));
    }
#endif
    to = -to;
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(dir));
    limit_precision(x);
    limit_precision(y);
    limit_precision(to);
    to = multiply_add(x, y, to);
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  if (To_Policy::check_fpu_nan_result && is_nan<To_Policy>(to)) {
    return V_NAN;
  }
  return result_relation<To_Policy>(to, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Subtracts a native product using the configured multiply-add path.

  Negate one product factor before rounding. Use fused evaluation when
  configured, otherwise the permitted contracted or separate native
  evaluation. Inverse evaluation narrows before final negation, preserving
  the bound. Enabled checks handle indeterminate infinities, zero products
  and NaNs. The operation need not have one final rounding on every backend.

  @satisfies PPL-SPEC-000522
  @satisfies PPL-SPEC-000523

  @satisfies PPL-SPEC-001714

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
template <typename To_Policy, typename From1_Policy, typename From2_Policy, typename Type>
inline Result
sub_mul_float(Type& to, const Type x, const Type y, Rounding_Dir dir) {
  if (To_Policy::check_inf_mul_zero
      && (((x == 0) && is_inf_float<From2_Policy>(y))
          ||
          ((y == 0) && is_inf_float<From1_Policy>(x)))) {
    return assign_nan<To_Policy>(to, V_INF_MUL_ZERO);
  }
  if (To_Policy::check_inf_sub_inf && is_inf_float<To_Policy>(to)
      && (infinite_product_sign_float<From1_Policy, From2_Policy>(x, y)
         == ((to < 0) ? -1 : 1))) {
    return assign_nan<To_Policy>(to, V_INF_SUB_INF);
  }
  prepare_inexact<To_Policy>(dir);
  if (fpu_direct_rounding(dir)) {
    to = multiply_add(x, -y, to);
  }
  else if (fpu_inverse_rounding(dir)) {
    to = multiply_add(x, y, -to);
    limit_precision(to);
#if defined(__clang__) && defined(__aarch64__)
    // Keep rounding before negation, as in add_mul_float().
    __asm__ __volatile__ ("" : "+w" (to));
#elif defined(__GNUC__) && defined(_AIX) && PPL_SIZEOF_LONG_DOUBLE == 8
    // Keep the rounded intermediate before negating binary64 long double.
    if constexpr (std::is_same<Type, long double>::value) {
      __asm__ __volatile__ ("" : "+d" (to));
    }
#endif
    to = -to;
  }
  else {
    fpu_rounding_control_word_type old
      = fpu_save_rounding_direction(round_fpu_dir(dir));
    limit_precision(x);
    limit_precision(y);
    limit_precision(to);
    to = multiply_add(x, -y, to);
    limit_precision(to);
    fpu_restore_rounding_direction(old);
  }
  if (To_Policy::check_fpu_nan_result && is_nan<To_Policy>(to)) {
    return V_NAN;
  }
  return result_relation<To_Policy>(to, dir);
}

/*!
  @satisfies PPL-SPEC-000506 Extracts an exact rational native quotient operand. */
template <typename From>
inline void
assign_mpq_numeric_float(mpq_class& to, const From from) {
  to = from;
}

/*!
  @satisfies PPL-SPEC-000506 Extracts an exact rational long-double quotient operand. */
template <>
inline void
assign_mpq_numeric_float(mpq_class& to, const long double from) {
  to = 0;
  if (from == 0.0L) {
    return;
  }
  mpz_class& num = to.get_num();
  mpz_class& den = to.get_den();
  int exp{};
  long double n = std::frexp(from, &exp);
  bool neg = false;
  if (n < 0.0L) {
    neg = true;
    n = -n;
  }
  const unsigned int bits = sizeof(unsigned long) * CHAR_BIT;
  const long double mult = std::ldexp(1.0L, static_cast<int>(bits));
  // Extract one radix-2^bits chunk at a time; the remaining fraction
  // terminates because the source has a finite binary significand.
  while (true) {
    n *= mult;
    exp -= bits;
    const long double intpart = std::floor(n);
    num += static_cast<unsigned long>(intpart);
    n -= intpart;
    if (n == 0.0L) {
      break;
    }
    num <<= bits;
  }
  if (exp < 0) {
    den <<= -exp;
  }
  else {
    num <<= exp;
  }
  if (neg) {
    to = -to;
  }
  to.canonicalize();
}

/*! \if Include_Implementation_Details
  \brief
  Writes an exact textual representation of a native floating value.

  Spell zero, signed infinities and NaN explicitly. For a finite nonzero
  value, convert its exact binary value to a canonical rational and format
  that rational. Numeric_Format and the rounding request do not select a
  different value; stream failures follow ordinary stream behavior.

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
output_float(std::ostream& os, const Type from, const Numeric_Format&,
             Rounding_Dir) {
  if (from == 0) {
    os << "0";
  }
  else if (is_minf<Policy>(from)) {
    os << "-inf";
  }
  else if (is_pinf<Policy>(from)) {
    os << "+inf";
  }
  else if (is_nan<Policy>(from)) {
    os << "nan";
  }
  else {
    mpq_class q;
    assign_mpq_numeric_float(q, from);
    std::string s = float_mpq_to_string(q);
    os << s;
  }
  return V_EQ;
}

#if PPL_SUPPORTED_FLOAT
/*!
  @satisfies PPL-SPEC-000343
*/
PPL_SPECIALIZE_ASSIGN(assign_float_float_exact, float, float)
#if PPL_SUPPORTED_DOUBLE
/*!
  @satisfies PPL-SPEC-000343
  @satisfies PPL-SPEC-000344
  @satisfies PPL-SPEC-000345
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_float, float, double)
/*!
  @satisfies PPL-SPEC-000343
*/
PPL_SPECIALIZE_ASSIGN(assign_float_float_exact, double, float)
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
/*!
  @satisfies PPL-SPEC-000343
  @satisfies PPL-SPEC-000344
  @satisfies PPL-SPEC-000345
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_float, float, long double)
/*!
  @satisfies PPL-SPEC-000343
*/
PPL_SPECIALIZE_ASSIGN(assign_float_float_exact, long double, float)
#endif
#endif

#if PPL_SUPPORTED_DOUBLE
/*!
  @satisfies PPL-SPEC-000343
*/
PPL_SPECIALIZE_ASSIGN(assign_float_float_exact, double, double)
#if PPL_SUPPORTED_LONG_DOUBLE
/*!
  @satisfies PPL-SPEC-000343
  @satisfies PPL-SPEC-000344
  @satisfies PPL-SPEC-000345
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_float, double, long double)
/*!
  @satisfies PPL-SPEC-000343
*/
PPL_SPECIALIZE_ASSIGN(assign_float_float_exact, long double, double)
#endif
#endif

#if PPL_SUPPORTED_LONG_DOUBLE
/*!
  @satisfies PPL-SPEC-000343
*/
PPL_SPECIALIZE_ASSIGN(assign_float_float_exact, long double, long double)
#endif

#if PPL_SUPPORTED_FLOAT
/*!
  @satisfies PPL-SPEC-000322
*/
PPL_SPECIALIZE_CLASSIFY(classify_float, float)
/*!
  @satisfies PPL-SPEC-000321
*/
PPL_SPECIALIZE_IS_NAN(is_nan_float, float)
/*!
  @satisfies PPL-SPEC-000321
*/
PPL_SPECIALIZE_IS_MINF(is_minf_float, float)
/*!
  @satisfies PPL-SPEC-000321
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_float, float)
/*!
  @satisfies PPL-SPEC-000324
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_float, float)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, char)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, signed char)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, signed short)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, signed int)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, signed long)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, signed long long)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, unsigned char)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, unsigned short)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, unsigned int)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, unsigned long)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, float, unsigned long long)
/*!
  @satisfies PPL-SPEC-000201
  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205
  @satisfies PPL-SPEC-000506
*/
PPL_SPECIALIZE_ASSIGN(assign_float_mpz, float, mpz_class)
/*!
  @satisfies PPL-SPEC-000201
  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000203
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_ASSIGN(assign_float_mpq, float, mpq_class)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, float)
/*!
  @satisfies PPL-SPEC-000323
*/
PPL_SPECIALIZE_IS_INT(is_int_float, float)
/*!
  @satisfies PPL-SPEC-000325
*/
PPL_SPECIALIZE_FLOOR(floor_float, float, float)
/*!
  @satisfies PPL-SPEC-000325
*/
PPL_SPECIALIZE_CEIL(ceil_float, float, float)
/*!
  @satisfies PPL-SPEC-000325
  @satisfies PPL-SPEC-000506
*/
PPL_SPECIALIZE_TRUNC(trunc_float, float, float)
/*!
  @satisfies PPL-SPEC-000326
*/
PPL_SPECIALIZE_NEG(neg_float, float, float)
/*!
  @satisfies PPL-SPEC-000326
*/
PPL_SPECIALIZE_ABS(abs_float, float, float)
/*!
  @satisfies PPL-SPEC-000481
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_ADD(add_float, float, float, float)
/*!
  @satisfies PPL-SPEC-000481
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_SUB(sub_float, float, float, float)
/*!
  @satisfies PPL-SPEC-000482
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_MUL(mul_float, float, float, float)
/*!
  @satisfies PPL-SPEC-000483
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_DIV(div_float, float, float, float)
/*!
  @satisfies PPL-SPEC-000506
*/
PPL_SPECIALIZE_IDIV(idiv_float, float, float, float)
/*!
  @satisfies PPL-SPEC-000507
  @satisfies PPL-SPEC-000508
  @satisfies PPL-SPEC-000509
*/
PPL_SPECIALIZE_REM(rem_float, float, float, float)
/*!
  @satisfies PPL-SPEC-000504
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_float, float, float)
/*!
  @satisfies PPL-SPEC-000504
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_float, float, float)
/*!
  @satisfies PPL-SPEC-000505
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_float, float, float)
/*!
  @satisfies PPL-SPEC-000505
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_float, float, float)
/*!
  @satisfies PPL-SPEC-000508
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_float, float, float)
/*!
  @satisfies PPL-SPEC-000509
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_float, float, float)
/*!
  @satisfies PPL-SPEC-000501
*/
PPL_SPECIALIZE_SQRT(sqrt_float, float, float)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, float, float, float)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact, float, float, float, float, float)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, float, float, float)
/*!
  @satisfies PPL-SPEC-000327
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_SGN(sgn_float, float)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_float, float, float)
/*!
  @satisfies PPL-SPEC-000521
  @satisfies PPL-SPEC-000523
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_float, float, float, float)
/*!
  @satisfies PPL-SPEC-000522
  @satisfies PPL-SPEC-000523
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_float, float, float, float)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, float)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_float, float)
#endif

#if PPL_SUPPORTED_DOUBLE
/*!
  @satisfies PPL-SPEC-000322
*/
PPL_SPECIALIZE_CLASSIFY(classify_float, double)
/*!
  @satisfies PPL-SPEC-000321
*/
PPL_SPECIALIZE_IS_NAN(is_nan_float, double)
/*!
  @satisfies PPL-SPEC-000321
*/
PPL_SPECIALIZE_IS_MINF(is_minf_float, double)
/*!
  @satisfies PPL-SPEC-000321
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_float, double)
/*!
  @satisfies PPL-SPEC-000324
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_float, double)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, char)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, signed char)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, signed short)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, signed int)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, signed long)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, signed long long)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, unsigned char)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, unsigned short)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, unsigned int)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, unsigned long)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, double, unsigned long long)
/*!
  @satisfies PPL-SPEC-000201
  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205
  @satisfies PPL-SPEC-000506
*/
PPL_SPECIALIZE_ASSIGN(assign_float_mpz, double, mpz_class)
/*!
  @satisfies PPL-SPEC-000201
  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000203
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_ASSIGN(assign_float_mpq, double, mpq_class)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, double)
/*!
  @satisfies PPL-SPEC-000323
*/
PPL_SPECIALIZE_IS_INT(is_int_float, double)
/*!
  @satisfies PPL-SPEC-000325
*/
PPL_SPECIALIZE_FLOOR(floor_float, double, double)
/*!
  @satisfies PPL-SPEC-000325
*/
PPL_SPECIALIZE_CEIL(ceil_float, double, double)
/*!
  @satisfies PPL-SPEC-000325
  @satisfies PPL-SPEC-000506
*/
PPL_SPECIALIZE_TRUNC(trunc_float, double, double)
/*!
  @satisfies PPL-SPEC-000326
*/
PPL_SPECIALIZE_NEG(neg_float, double, double)
/*!
  @satisfies PPL-SPEC-000326
*/
PPL_SPECIALIZE_ABS(abs_float, double, double)
/*!
  @satisfies PPL-SPEC-000481
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_ADD(add_float, double, double, double)
/*!
  @satisfies PPL-SPEC-000481
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_SUB(sub_float, double, double, double)
/*!
  @satisfies PPL-SPEC-000482
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_MUL(mul_float, double, double, double)
/*!
  @satisfies PPL-SPEC-000483
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_DIV(div_float, double, double, double)
/*!
  @satisfies PPL-SPEC-000506
*/
PPL_SPECIALIZE_IDIV(idiv_float, double, double, double)
/*!
  @satisfies PPL-SPEC-000507
  @satisfies PPL-SPEC-000508
  @satisfies PPL-SPEC-000509
*/
PPL_SPECIALIZE_REM(rem_float, double, double, double)
/*!
  @satisfies PPL-SPEC-000504
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_float, double, double)
/*!
  @satisfies PPL-SPEC-000504
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_float, double, double)
/*!
  @satisfies PPL-SPEC-000505
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_float, double, double)
/*!
  @satisfies PPL-SPEC-000505
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_float, double, double)
/*!
  @satisfies PPL-SPEC-000508
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_float, double, double)
/*!
  @satisfies PPL-SPEC-000509
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_float, double, double)
/*!
  @satisfies PPL-SPEC-000501
*/
PPL_SPECIALIZE_SQRT(sqrt_float, double, double)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, double, double, double)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact, double, double, double, double, double)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, double, double, double)
/*!
  @satisfies PPL-SPEC-000327
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_SGN(sgn_float, double)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_float, double, double)
/*!
  @satisfies PPL-SPEC-000521
  @satisfies PPL-SPEC-000523
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_float, double, double, double)
/*!
  @satisfies PPL-SPEC-000522
  @satisfies PPL-SPEC-000523
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_float, double, double, double)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, double)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_float, double)
#endif

#if PPL_SUPPORTED_LONG_DOUBLE
/*!
  @satisfies PPL-SPEC-000322
*/
PPL_SPECIALIZE_CLASSIFY(classify_float, long double)
/*!
  @satisfies PPL-SPEC-000321
*/
PPL_SPECIALIZE_IS_NAN(is_nan_float, long double)
/*!
  @satisfies PPL-SPEC-000321
*/
PPL_SPECIALIZE_IS_MINF(is_minf_float, long double)
/*!
  @satisfies PPL-SPEC-000321
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_float, long double)
/*!
  @satisfies PPL-SPEC-000324
  @satisfies PPL-SPEC-000849
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_float, long double)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, char)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, signed char)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, signed short)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, signed int)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, signed long)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, signed long long)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, unsigned char)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, unsigned short)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, unsigned int)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, unsigned long)
/*!
  @satisfies PPL-SPEC-000341
  @satisfies PPL-SPEC-000342
  @satisfies PPL-SPEC-000346
*/
PPL_SPECIALIZE_ASSIGN(assign_float_int, long double, unsigned long long)
/*!
  @satisfies PPL-SPEC-000201
  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205
  @satisfies PPL-SPEC-000506
*/
PPL_SPECIALIZE_ASSIGN(assign_float_mpz, long double, mpz_class)
/*!
  @satisfies PPL-SPEC-000201
  @satisfies PPL-SPEC-000202
  @satisfies PPL-SPEC-000203
  @satisfies PPL-SPEC-000204
  @satisfies PPL-SPEC-000205
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_ASSIGN(assign_float_mpq, long double, mpq_class)
/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, long double)
/*!
  @satisfies PPL-SPEC-000323
*/
PPL_SPECIALIZE_IS_INT(is_int_float, long double)
/*!
  @satisfies PPL-SPEC-000325
*/
PPL_SPECIALIZE_FLOOR(floor_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000325
*/
PPL_SPECIALIZE_CEIL(ceil_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000325
  @satisfies PPL-SPEC-000506
*/
PPL_SPECIALIZE_TRUNC(trunc_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000326
*/
PPL_SPECIALIZE_NEG(neg_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000326
*/
PPL_SPECIALIZE_ABS(abs_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000481
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_ADD(add_float, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000481
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_SUB(sub_float, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000482
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_MUL(mul_float, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000483
  @satisfies PPL-SPEC-000484
*/
PPL_SPECIALIZE_DIV(div_float, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000506
*/
PPL_SPECIALIZE_IDIV(idiv_float, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000507
  @satisfies PPL-SPEC-000508
  @satisfies PPL-SPEC-000509
*/
PPL_SPECIALIZE_REM(rem_float, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000504
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000504
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000505
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000505
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000508
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000509
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000501
*/
PPL_SPECIALIZE_SQRT(sqrt_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_GCD(gcd_exact, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000843
  @satisfies PPL-SPEC-001661
*/
PPL_SPECIALIZE_GCDEXT(gcdext_exact, long double, long double, long double,
                  long double, long double)
/*!
  @satisfies PPL-SPEC-000841
*/
PPL_SPECIALIZE_LCM(lcm_gcd_exact, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000327
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_SGN(sgn_float, long double)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000920
*/
PPL_SPECIALIZE_CMP(cmp_float, long double, long double)
/*!
  @satisfies PPL-SPEC-000521
  @satisfies PPL-SPEC-000523
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_float, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000522
  @satisfies PPL-SPEC-000523
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_float, long double, long double, long double)
/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, long double)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_float, long double)
#endif

} // namespace Checked

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CHECKED_FLOAT_INLINES_HH)
