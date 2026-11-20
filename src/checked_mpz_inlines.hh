/* Specialized "checked" functions for GMP's mpz_class numbers.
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

#ifndef PPL_CHECKED_MPZ_INLINES_HH
#define PPL_CHECKED_MPZ_INLINES_HH 1

#include "C_Integer.hh"
#include <memory>
#include <cmath>
#include <sstream>

namespace Parma_Polyhedra_Library {

namespace Checked {

/*! \if Include_Implementation_Details
  \brief
  Rounds below the current unbounded integer after a negative residual.

  The exact value is strictly below the current integer. Decrement for
  downward rounding; otherwise retain it and report the exact-to-stored
  relation.

  @satisfies PPL-SPEC-000264

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy>
inline Result
round_lt_mpz(mpz_class& to, Rounding_Dir dir) {
  if (round_down(dir)) {
    --to;
    return V_GT;
  }
  return V_LT;
}

/*! \if Include_Implementation_Details
  \brief
  Rounds above the current unbounded integer after a positive residual.

  The exact value is strictly above the current integer. Increment for
  upward rounding; otherwise retain it and report the exact-to-stored
  relation.

  @satisfies PPL-SPEC-000264
  @satisfies PPL-SPEC-000519

  \endif

  \param to
  The destination value, updated by the operation.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy>
inline Result
round_gt_mpz(mpz_class& to, Rounding_Dir dir) {
  if (round_up(dir)) {
    ++to;
    return V_LT;
  }
  return V_GT;
}

//! Type of the _mp_size field of GMP's __mpz_struct.
/* @satisfies PPL-SPEC-000845 */
typedef decltype(__mpz_struct()._mp_size) mp_size_field_t;

/*!
    @satisfies PPL-SPEC-000847
*/
inline mp_size_field_t
get_mp_size(const mpz_class &v) {
  return v.get_mpz_t()->_mp_size;
}

/*!
    @satisfies PPL-SPEC-000847
*/
inline void
set_mp_size(mpz_class &v, mp_size_field_t size) {
  v.get_mpz_t()->_mp_size = size;
}

/*! \if Include_Implementation_Details
  \brief
  Classifies a GMP integer or policy-admitted special representation.

  Recognize reserved size-field values only when admitted by the source
  policy. Test requested NaN, then infinity, then sign categories; return
  V_LGE if no requested category determines the result. PPL special
  encodings must not be passed to ordinary GMP arithmetic.

  @satisfies PPL-SPEC-000847

  \endif

  \param v
  The integer operand.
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
template <typename Policy>
inline Result
classify_mpz(const mpz_class& v, bool nan, bool inf, bool sign) {
  if constexpr (Policy::has_nan || Policy::has_infinity) {
    mp_size_field_t s = get_mp_size(v);
    if (Policy::has_nan
        && (nan || sign)
        && (s == (C_Integer<mp_size_field_t>::min + 1))) {
      return V_NAN;
    }
    if (!inf && !sign) {
      return V_LGE;
    }
    if constexpr (Policy::has_infinity) {
      if (s == C_Integer<mp_size_field_t>::min) {
        return inf ? V_EQ_MINUS_INFINITY : V_LT;
      }
      if (s == C_Integer<mp_size_field_t>::max) {
        return inf ? V_EQ_PLUS_INFINITY : V_GT;
      }
    }
  }
  if (sign) {
    return static_cast<Result>(sgn<Policy>(v));
  }
  return V_LGE;
}

/*!
  @satisfies PPL-SPEC-000847
*/
PPL_SPECIALIZE_CLASSIFY(classify_mpz, mpz_class)

/*!
  @satisfies PPL-SPEC-000847 Classifies admitted GMP scalar representations. */
template <typename Policy>
inline bool
is_nan_mpz(const mpz_class& v) {
  return Policy::has_nan
    && (get_mp_size(v) == (C_Integer<mp_size_field_t>::min + 1));
}

/*!
  @satisfies PPL-SPEC-000847
*/
PPL_SPECIALIZE_IS_NAN(is_nan_mpz, mpz_class)

/*!
  @satisfies PPL-SPEC-000847 Classifies admitted GMP scalar representations. */
template <typename Policy>
inline bool
is_minf_mpz(const mpz_class& v) {
  return Policy::has_infinity
    && (get_mp_size(v) == C_Integer<mp_size_field_t>::min);
}

/*!
  @satisfies PPL-SPEC-000847
*/
PPL_SPECIALIZE_IS_MINF(is_minf_mpz, mpz_class)

/*!
  @satisfies PPL-SPEC-000847 Classifies admitted GMP scalar representations. */
template <typename Policy>
inline bool
is_pinf_mpz(const mpz_class& v) {
  return Policy::has_infinity
    && (get_mp_size(v) == C_Integer<mp_size_field_t>::max);
}

/*!
  @satisfies PPL-SPEC-000847
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_mpz, mpz_class)

/*!
  @satisfies PPL-SPEC-000847 Recognizes finite GMP integers and admitted
    signed infinities, excluding admitted NaNs.

  \param v
  The integer operand.
  \return
  \c true if the value is integral; \c false otherwise.
*/
template <typename Policy>
inline bool
is_int_mpz(const mpz_class& v) {
  return !is_nan<Policy>(v);
}

/*!
  @satisfies PPL-SPEC-000847
*/
PPL_SPECIALIZE_IS_INT(is_int_mpz, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Stores a policy-admitted GMP integer special or reports rejection.

  Encode admitted specials in the GMP size field. An unsupported infinity
  returns its class with V_UNREPRESENTABLE; unsupported NaN returns V_NAN
  without a payload promise. No finite inward endpoint exists for this
  unbounded storage. Ordinary GMP arithmetic cannot consume these special
  encodings.

  @satisfies PPL-SPEC-000845

  \endif

  \param v
  The integer operand.
  \param c
  The numeric class to assign or inspect.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy>
inline Result
assign_special_mpz(mpz_class& v, Result_Class c, Rounding_Dir) {
  switch (c) {
  case VC_NAN:
    if constexpr (Policy::has_nan) {
      set_mp_size(v, C_Integer<mp_size_field_t>::min + 1);
    }
    return V_NAN;
  case VC_MINUS_INFINITY:
    if constexpr (Policy::has_infinity) {
      set_mp_size(v, C_Integer<mp_size_field_t>::min);
      return V_EQ_MINUS_INFINITY;
    }
    return V_EQ_MINUS_INFINITY | V_UNREPRESENTABLE;
  case VC_PLUS_INFINITY:
    if constexpr (Policy::has_infinity) {
      set_mp_size(v, C_Integer<mp_size_field_t>::max);
      return V_EQ_PLUS_INFINITY;
    }
    return V_EQ_PLUS_INFINITY | V_UNREPRESENTABLE;
  default:
    PPL_UNREACHABLE;
  }
}

/*!
  @satisfies PPL-SPEC-000845
*/
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_mpz, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Copies a finite GMP integer or a source-policy special representation.

  Finite input uses ordinary value copying. A special requires the
  destination policy to admit its class and copies only the reserved size
  field; do not ask GMP to interpret the special as a limb count.

  @satisfies PPL-SPEC-000850

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
*/
template <typename To_Policy, typename From_Policy>
inline void
copy_mpz(mpz_class& to, const mpz_class& from) {
  if (is_nan_mpz<From_Policy>(from)) {
    PPL_ASSERT(To_Policy::has_nan);
  }
  else if (is_minf_mpz<From_Policy>(from) || is_pinf_mpz<From_Policy>(from)) {
    PPL_ASSERT(To_Policy::has_infinity);
  }
  else {
    to = from;
    return;
  }
  set_mp_size(to, get_mp_size(from));
}

/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_mpz, mpz_class)

/*!
    @satisfies PPL-SPEC-001636
*/
template <typename To_Policy, typename From_Policy, typename From>
inline Result
construct_mpz_base(mpz_class& to, const From from, Rounding_Dir) {
    std::construct_at(std::addressof(to), from);
    return V_EQ;
}

/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_base, mpz_class, char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_base, mpz_class, signed char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_base, mpz_class, signed short)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_base, mpz_class, signed int)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_base, mpz_class, signed long)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_base, mpz_class, unsigned char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_base, mpz_class, unsigned short)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_base, mpz_class, unsigned int)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_base, mpz_class, unsigned long)

/*! \if Include_Implementation_Details
  \brief
  Constructs an unbounded integer from a native floating value.

  The destination must denote aligned, writable storage with no live
  mpz_class; the source must not overlap it. Finite directed conversion
  selects floor or ceiling under the upward native-rounding protocol, while
  delegated conversion truncates. Special sources use construct_special().
  Normal return begins one object lifetime whose destruction belongs to the
  caller.

  @satisfies PPL-SPEC-001196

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
template <typename To_Policy, typename From_Policy, typename From>
inline Result
construct_mpz_float(mpz_class& to, const From& from, Rounding_Dir dir) {
  if (is_nan<From_Policy>(from)) {
    return construct_special<To_Policy>(to, VC_NAN, ROUND_IGNORE);
  }
  else if (is_minf<From_Policy>(from)) {
    return construct_special<To_Policy>(to, VC_MINUS_INFINITY, dir);
  }
  else if (is_pinf<From_Policy>(from)) {
    return construct_special<To_Policy>(to, VC_PLUS_INFINITY, dir);
  }
  else {
    // The source is finite; use the regular floating-to-integer construction below.
  }
  if (round_not_requested(dir)) {
    std::construct_at(std::addressof(to), from);
    if (!round_strict_relation(dir)) {
      return V_LGE;
    }
    if (round_not_needed(dir)) {
      return V_EQ;
    }
    const From truncated = std::trunc(from);
    return (from == truncated) ? V_EQ : ((from < truncated) ? V_LT : V_GT);
  }
  From n = rint(from);
  std::construct_at(std::addressof(to), n);
  if (from == n) {
    return V_EQ;
  }
  if (from < n) {
    return round_lt_mpz<To_Policy>(to, dir);
  }
  else {
    return round_gt_mpz<To_Policy>(to, dir);
  }
}

/*!
  @satisfies PPL-SPEC-001196
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_float, mpz_class, float)
/*!
  @satisfies PPL-SPEC-001196
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpz_float, mpz_class, double)

/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, mpz_class)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, signed char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, signed short)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, signed int)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, signed long)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, unsigned char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, unsigned short)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, unsigned int)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpz_class, unsigned long)

/*! \if Include_Implementation_Details
  \brief
  Assigns the exact value of a finite signed native integer.

  Use the native long accessor where sufficient; otherwise import an
  unsigned magnitude and negate the GMP result. Forming the magnitude in
  unsigned arithmetic admits the minimum signed source without an
  overflowing native negation.

  @satisfies PPL-SPEC-000261

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename From>
inline Result
assign_mpz_signed_int(mpz_class& to, const From from, Rounding_Dir) {
  if (sizeof(From) <= sizeof(signed long)) {
    to = static_cast<signed long>(from);
  }
  else {
    mpz_ptr m = to.get_mpz_t();
    if (from >= 0) {
      mpz_import(m, 1, 1, sizeof(From), 0, 0, &from);
    }
    else {
      typedef typename C_Integer<From>::other_type Unsigned;
      const Unsigned n = Unsigned(0) - static_cast<Unsigned>(from);
      mpz_import(m, 1, 1, sizeof(From), 0, 0, &n);
      mpz_neg(m, m);
    }
  }
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000261
*/
PPL_SPECIALIZE_ASSIGN(assign_mpz_signed_int, mpz_class, signed long long)

/*! \if Include_Implementation_Details
  \brief
  Assigns the exact value of a finite unsigned native integer.

  Use the native unsigned-long accessor where sufficient; otherwise import
  the entire source word. There is no configured coefficient-width limit.

  @satisfies PPL-SPEC-000261

  \endif

  \param to
  The destination value, updated by the operation.
  \param from
  The source value to convert or copy.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy, typename From>
inline Result
assign_mpz_unsigned_int(mpz_class& to, const From from, Rounding_Dir) {
  if (sizeof(From) <= sizeof(unsigned long)) {
    to = static_cast<unsigned long>(from);
  }
  else {
    mpz_import(to.get_mpz_t(), 1, 1, sizeof(From), 0, 0, &from);
  }
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000261
*/
PPL_SPECIALIZE_ASSIGN(assign_mpz_unsigned_int, mpz_class, unsigned long long)

/*! \if Include_Implementation_Details
  \brief
  Converts a native floating value to an unbounded integer bound.

  For finite float or double input, directed nonintegral conversion requires
  upward hardware rounding. Round to a native integer value, convert it
  exactly to GMP and correct by one if required. Delegated conversion
  truncates, with definite relation only when requested. Specials use the
  destination policy.

  @satisfies PPL-SPEC-000264
  @satisfies PPL-SPEC-000265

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
template <typename To_Policy, typename From_Policy, typename From>
inline Result
assign_mpz_float(mpz_class& to, const From from, Rounding_Dir dir) {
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
    // The source is finite; use the regular floating-to-integer assignment below.
  }
  if (round_not_requested(dir)) {
    to = from;
    if (!round_strict_relation(dir)) {
      return V_LGE;
    }
    if (round_not_needed(dir)) {
      return V_EQ;
    }
    const From truncated = std::trunc(from);
    return (from == truncated) ? V_EQ : ((from < truncated) ? V_LT : V_GT);
  }
  From i_from = rint(from);
  to = i_from;
  if (from == i_from) {
    return V_EQ;
  }
  if (round_direct(ROUND_UP)) {
    return round_lt_mpz<To_Policy>(to, dir);
  }
  if (round_direct(ROUND_DOWN)) {
    return round_gt_mpz<To_Policy>(to, dir);
  }
  if (from < i_from) {
    return round_lt_mpz<To_Policy>(to, dir);
  }
  if (from > i_from) {
    return round_gt_mpz<To_Policy>(to, dir);
  }
  PPL_UNREACHABLE;
}

/*!
  @satisfies PPL-SPEC-000264
  @satisfies PPL-SPEC-000265
*/
PPL_SPECIALIZE_ASSIGN(assign_mpz_float, mpz_class, float)
/*!
  @satisfies PPL-SPEC-000264
  @satisfies PPL-SPEC-000265
*/
PPL_SPECIALIZE_ASSIGN(assign_mpz_float, mpz_class, double)

/*! \if Include_Implementation_Details
  \brief
  Converts long double through its exact rational value.

  After handling specials, preserve the finite binary value as a rational
  and delegate integer rounding. This avoids narrowing through double and
  requires no particular hardware direction. The temporary pool must be
  serialized in a non-thread-safe build.

  @satisfies PPL-SPEC-000264
  @satisfies PPL-SPEC-000265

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
template <typename To_Policy, typename From_Policy, typename From>
inline Result
assign_mpz_long_double(mpz_class& to, const From& from, Rounding_Dir dir) {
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
    // The source is finite; convert through its exact rational value below.
  }
  PPL_DIRTY_TEMP(mpq_class, tmp);
  // Preserve the exact binary value before applying integer rounding.
  assign_mpq_numeric_float(tmp, from);
  return assign<To_Policy, From_Policy>(to, tmp, dir);
}

/*!
  @satisfies PPL-SPEC-000264
  @satisfies PPL-SPEC-000265
*/
PPL_SPECIALIZE_ASSIGN(assign_mpz_long_double, mpz_class, long double)

/*! \if Include_Implementation_Details
  \brief
  Converts a finite canonical rational to an unbounded integer bound.

  Require a positive denominator. The destination must not alias either
  rational component. Directed requests select floor or ceiling; delegated
  conversion truncates, and ROUND_NOT_NEEDED requires denominator one.
  Strict requests establish the exact-to-stored relation; other requests may
  retain a weak relation.

  @satisfies PPL-SPEC-000262
  @satisfies PPL-SPEC-000263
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
template <typename To_Policy, typename From_Policy>
inline Result
assign_mpz_mpq(mpz_class& to, const mpq_class& from, Rounding_Dir dir) {
  if (round_not_needed(dir)) {
    to = from.get_num();
    return round_strict_relation(dir) ? V_EQ : V_LGE;
  }
  if (round_ignore(dir)) {
    const int sign = (round_strict_relation(dir) && (from.get_den() != 1))
                       ? ::sgn(from) : 0;
    to = from;
    return !round_strict_relation(dir) ? V_LGE
           : (sign == 0) ? V_EQ : ((sign < 0) ? V_LT : V_GT);
  }
  const mpz_srcptr n = from.get_num().get_mpz_t();
  const mpz_srcptr d = from.get_den().get_mpz_t();
  if (round_down(dir)) {
    mpz_fdiv_q(to.get_mpz_t(), n, d);
    if (round_strict_relation(dir)) {
      return (mpz_divisible_p(n, d) != 0) ? V_EQ : V_GT;
    }
    return V_GE;
  }
  else {
    PPL_ASSERT(round_up(dir));
    mpz_cdiv_q(to.get_mpz_t(), n, d);
    if (round_strict_relation(dir)) {
      return (mpz_divisible_p(n, d) != 0) ? V_EQ : V_LT;
    }
    return V_LE;
  }
}

/*!
  @satisfies PPL-SPEC-000262
  @satisfies PPL-SPEC-000263
  @satisfies PPL-SPEC-000527
*/
PPL_SPECIALIZE_ASSIGN(assign_mpz_mpq, mpz_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000511 Preserves an unbounded integral floor value. */
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_FLOOR(assign_exact, mpz_class, mpz_class)
/*!
  @satisfies PPL-SPEC-000511 Preserves an unbounded integral ceiling value. */
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CEIL(assign_exact, mpz_class, mpz_class)
/*!
  @satisfies PPL-SPEC-000511 Preserves an unbounded integral truncation value. */
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_TRUNC(assign_exact, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000511 Assigns exact unbounded integer negation. */
template <typename To_Policy, typename From_Policy>
inline Result
neg_mpz(mpz_class& to, const mpz_class& from, Rounding_Dir) {
  mpz_neg(to.get_mpz_t(), from.get_mpz_t());
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000511
*/
PPL_SPECIALIZE_NEG(neg_mpz, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000511 Assigns the exact unbounded integer sum. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
add_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y, Rounding_Dir) {
  to = x + y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000511
*/
PPL_SPECIALIZE_ADD(add_mpz, mpz_class, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000511 Assigns the exact unbounded integer difference. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
sub_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y, Rounding_Dir) {
  to = x - y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000511
*/
PPL_SPECIALIZE_SUB(sub_mpz, mpz_class, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000511 Assigns the exact unbounded integer product. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
mul_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y, Rounding_Dir) {
  to = x * y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000511
*/
PPL_SPECIALIZE_MUL(mul_mpz, mpz_class, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Divides finite GMP integers with directed integer rounding.

  The divisor must be nonzero unless policy checking reports the error.
  Downward and upward requests select floor and ceiling. ROUND_IGNORE
  deliberately uses ceiling, whereas ROUND_NOT_NEEDED requires exact
  divisibility. Determine strict exactness from entry operands before
  writing an aliased destination.

  @satisfies PPL-SPEC-000502
  @satisfies PPL-SPEC-000513

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The integer operand.
  \param y
  The integer operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
div_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y,
        Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_div_zero, ::sgn(y) == 0)) {
    return assign_nan<To_Policy>(to, V_DIV_ZERO);
  }
  const mpz_srcptr n = x.get_mpz_t();
  const mpz_srcptr d = y.get_mpz_t();
  if (round_not_needed(dir)) {
    mpz_divexact(to.get_mpz_t(), n, d);
    return round_strict_relation(dir) ? V_EQ : V_LGE;
  }
  if (round_ignore(dir)) {
    if (!round_strict_relation(dir)) {
      mpz_cdiv_q(to.get_mpz_t(), n, d);
      return V_LE;
    }
    mpz_class remainder;
    mpz_cdiv_qr(to.get_mpz_t(), remainder.get_mpz_t(), n, d);
    return (remainder == 0) ? V_EQ : V_LT;
  }
  // Compute exactness before writing: the destination may alias either
  // operand, and the directed quotient may itself divide the divisor.
  const bool exact = round_strict_relation(dir) && (mpz_divisible_p(n, d) != 0);
  if (round_down(dir)) {
    mpz_fdiv_q(to.get_mpz_t(), n, d);
    if (round_strict_relation(dir)) {
      return exact ? V_EQ : V_GT;
    }
    return V_GE;
  }
  else {
    PPL_ASSERT(round_up(dir));
    mpz_cdiv_q(to.get_mpz_t(), n, d);
    if (round_strict_relation(dir)) {
      return exact ? V_EQ : V_LT;
    }
    return V_LE;
  }
}

/*!
  @satisfies PPL-SPEC-000502
  @satisfies PPL-SPEC-000513
*/
PPL_SPECIALIZE_DIV(div_mpz, mpz_class, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Stores the exact integer quotient truncated toward zero.

  The divisor must be nonzero unless policy checking reports the error. The
  direction does not select floor or ceiling, and V_EQ describes the
  specified truncated quotient rather than the rational quotient.

  @satisfies PPL-SPEC-000514

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The integer operand.
  \param y
  The integer operand.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
idiv_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y,
        Rounding_Dir) {
  if (CHECK_P(To_Policy::check_div_zero, ::sgn(y) == 0)) {
    return assign_nan<To_Policy>(to, V_DIV_ZERO);
  }
  mpz_srcptr n = x.get_mpz_t();
  mpz_srcptr d = y.get_mpz_t();
  mpz_tdiv_q(to.get_mpz_t(), n, d);
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000514
*/
PPL_SPECIALIZE_IDIV(idiv_mpz, mpz_class, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Stores the exact remainder corresponding to truncation toward zero.

  The divisor must be nonzero unless policy checking reports the error. A
  nonzero remainder has the dividend's sign; the direction does not change
  this convention.

  @satisfies PPL-SPEC-000514

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The integer operand.
  \param y
  The integer operand.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
rem_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y, Rounding_Dir) {
  if (CHECK_P(To_Policy::check_div_zero, ::sgn(y) == 0)) {
    return assign_nan<To_Policy>(to, V_MOD_ZERO);
  }
  to = x % y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000514
*/
PPL_SPECIALIZE_REM(rem_mpz, mpz_class, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Adds an unbounded positive power of two exactly.

  Form the power in scratch GMP storage, then add it using the entry source
  value. There is no native shift-width restriction on exp; available
  resources bound the operation. Serialize shared scratch pools in a non-
  thread-safe build.

  @satisfies PPL-SPEC-000515

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The integer operand.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
add_2exp_mpz(mpz_class& to, const mpz_class& x, unsigned int exp,
             Rounding_Dir) {
  PPL_DIRTY_TEMP(mpz_class, v);
  v = 1;
  mpz_mul_2exp(v.get_mpz_t(), v.get_mpz_t(), exp);
  to = x + v;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000515
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_mpz, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Subtracts an unbounded positive power of two exactly.

  Form the power in scratch GMP storage, then subtract it using the entry
  source value. There is no native shift-width restriction on exp; available
  resources bound the operation. Serialize shared scratch pools in a non-
  thread-safe build.

  @satisfies PPL-SPEC-000515

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The integer operand.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
sub_2exp_mpz(mpz_class& to, const mpz_class& x, unsigned int exp,
             Rounding_Dir) {
  PPL_DIRTY_TEMP(mpz_class, v);
  v = 1;
  mpz_mul_2exp(v.get_mpz_t(), v.get_mpz_t(), exp);
  to = x - v;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000515
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_mpz, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000502 Scales rational square-root integer intermediates.
    @satisfies PPL-SPEC-000515 Multiplies an unbounded integer by a power of two. */
template <typename To_Policy, typename From_Policy>
inline Result
mul_2exp_mpz(mpz_class& to, const mpz_class& x, unsigned int exp,
             Rounding_Dir) {
  mpz_mul_2exp(to.get_mpz_t(), x.get_mpz_t(), exp);
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000502
  @satisfies PPL-SPEC-000515
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_mpz, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Rounds an unbounded integer divided by a power of two.

  Directed requests select floor or ceiling. Unlike general GMP division
  here, ROUND_IGNORE truncates toward zero. Check discarded bits before
  writing an aliased destination when a strict relation is needed;
  ROUND_NOT_NEEDED requires exact divisibility.

  @satisfies PPL-SPEC-000515

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The integer operand.
  \param exp
  The exponent of the power of two.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
div_2exp_mpz(mpz_class& to, const mpz_class& x, unsigned int exp,
             Rounding_Dir dir) {
  const mpz_srcptr n = x.get_mpz_t();
  if (round_not_requested(dir)) {
    const int sign = (round_strict_relation(dir) && !round_not_needed(dir)
                     && (mpz_divisible_2exp_p(n, static_cast<mp_bitcnt_t>(exp)) == 0)) ? ::sgn(x) : 0;
    mpz_tdiv_q_2exp(to.get_mpz_t(), n, static_cast<mp_bitcnt_t>(exp));
    return !round_strict_relation(dir) ? V_LGE
           : (sign == 0) ? V_EQ : ((sign < 0) ? V_LT : V_GT);
  }
  const bool strict_relation = round_strict_relation(dir);
  const bool exact
    = strict_relation && (mpz_divisible_2exp_p(n, static_cast<mp_bitcnt_t>(exp)) != 0);
  if (round_down(dir)) {
    mpz_fdiv_q_2exp(to.get_mpz_t(), n, static_cast<mp_bitcnt_t>(exp));
    if (strict_relation) {
      return exact ? V_EQ : V_GT;
    }
    return V_GE;
  }
  else {
    PPL_ASSERT(round_up(dir));
    mpz_cdiv_q_2exp(to.get_mpz_t(), n, static_cast<mp_bitcnt_t>(exp));
    if (strict_relation) {
      return exact ? V_EQ : V_LT;
    }
    return V_LE;
  }
}

/*!
  @satisfies PPL-SPEC-000515
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_mpz, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Computes the exact centered integer residue modulo a power of two.

  For a positive exponent, inspect the half-modulus bit to choose a
  nonnegative floor remainder or a nonpositive ceiling remainder. The
  interval is [-m/2,m/2), with negative half-modulus ties. Modulus one gives
  zero. The direction does not alter the convention.

  @satisfies PPL-SPEC-000516

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The integer operand.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
smod_2exp_mpz(mpz_class& to, const mpz_class& x, unsigned int exp,
              Rounding_Dir) {
  if (mpz_tstbit(x.get_mpz_t(), exp - 1) != 0) {
    mpz_cdiv_r_2exp(to.get_mpz_t(), x.get_mpz_t(), exp);
  }
  else {
    mpz_fdiv_r_2exp(to.get_mpz_t(), x.get_mpz_t(), exp);
  }
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000516
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_mpz, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000516 Assigns the exact nonnegative unbounded dyadic residue. */
template <typename To_Policy, typename From_Policy>
inline Result
umod_2exp_mpz(mpz_class& to, const mpz_class& x, unsigned int exp,
              Rounding_Dir) {
  mpz_fdiv_r_2exp(to.get_mpz_t(), x.get_mpz_t(), exp);
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000516
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_mpz, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000511 Assigns the exact unbounded integer absolute value. */
template <typename To_Policy, typename From_Policy>
inline Result
abs_mpz(mpz_class& to, const mpz_class& from, Rounding_Dir) {
  to = abs(from);
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000511
*/
PPL_SPECIALIZE_ABS(abs_mpz, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000512 Accumulates the exact unbounded integer product. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
add_mul_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y,
            Rounding_Dir) {
  mpz_addmul(to.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000512
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_mpz, mpz_class, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000512 Subtracts the exact unbounded integer product. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
sub_mul_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y,
            Rounding_Dir) {
  mpz_submul(to.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000512
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_mpz, mpz_class, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000517 Assigns the nonnegative unbounded greatest common divisor. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
gcd_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y, Rounding_Dir) {
  mpz_gcd(to.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000517
*/
PPL_SPECIALIZE_GCD(gcd_mpz, mpz_class, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Computes a nonnegative gcd and a pair of Bezout coefficients.

  The three output objects must be pairwise distinct and distinct from both
  sources; the sources may alias each other. Return g, s and t with
  x*s+y*t=g, without promising a unique coefficient pair, including for two
  zero inputs.

  @satisfies PPL-SPEC-000518

  \endif

  \param to
  The destination value, updated by the operation.
  \param s
  Receives the Bezout coefficient of the first operand.
  \param t
  Receives the Bezout coefficient of the second operand.
  \param x
  The integer operand.
  \param y
  The integer operand.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To1_Policy, typename To2_Policy, typename To3_Policy,
          typename From1_Policy, typename From2_Policy>
inline Result
gcdext_mpz(mpz_class& to, mpz_class& s, mpz_class& t,
           const mpz_class& x, const mpz_class& y,
           Rounding_Dir) {
  mpz_gcdext(to.get_mpz_t(), s.get_mpz_t(), t.get_mpz_t(),
             x.get_mpz_t(), y.get_mpz_t());
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000518
*/
PPL_SPECIALIZE_GCDEXT(gcdext_mpz, mpz_class, mpz_class, mpz_class, mpz_class, mpz_class)

/*!
  @satisfies PPL-SPEC-000517 Assigns the nonnegative unbounded least common multiple. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
lcm_mpz(mpz_class& to, const mpz_class& x, const mpz_class& y, Rounding_Dir) {
  mpz_lcm(to.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000517
*/
PPL_SPECIALIZE_LCM(lcm_mpz, mpz_class, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Rounds the square root of a nonnegative unbounded integer.

  Delegated rounding selects the floor; ROUND_NOT_NEEDED requires a perfect
  square. Otherwise compute the integer root and remainder, then increment
  for an inexact upward request. The irrational-precision setting does not
  affect this integer root. Enabled checking can diagnose a negative source.

  @satisfies PPL-SPEC-000502
  @satisfies PPL-SPEC-000519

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
template <typename To_Policy, typename From_Policy>
inline Result
sqrt_mpz(mpz_class& to, const mpz_class& from, Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_sqrt_neg, from < 0)) {
    return assign_nan<To_Policy>(to, V_SQRT_NEG);
  }
  if (round_not_requested(dir)
      && (!round_strict_relation(dir) || round_not_needed(dir))) {
    to = sqrt(from);
    return round_strict_relation(dir) ? V_EQ : V_GE;
  }
  PPL_DIRTY_TEMP(mpz_class, r);
  mpz_sqrtrem(to.get_mpz_t(), r.get_mpz_t(), from.get_mpz_t());
  if (r == 0) {
    return V_EQ;
  }
  return round_gt_mpz<To_Policy>(to, dir);
}

/*!
  @satisfies PPL-SPEC-000502
  @satisfies PPL-SPEC-000519
*/
PPL_SPECIALIZE_SQRT(sqrt_mpz, mpz_class, mpz_class)

/*! \if Include_Implementation_Details
  \brief
  Maps an ordinary finite GMP sign to a Result_Relation.

  The source must not contain a PPL special encoding. Return VR_LT, VR_EQ or
  VR_GT for negative, zero or positive input.

  @satisfies PPL-SPEC-000575

  \endif

  \param x
  The first input value.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename Type>
inline Result_Relation
sgn_mp(const Type& x) {
  const int sign = ::sgn(x);
  return (sign > 0) ? VR_GT : ((sign < 0) ? VR_LT : VR_EQ);
}

/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_mp, mpz_class)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_SGN(sgn_mp, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Maps an ordinary finite GMP comparison to a Result_Relation.

  The operands must not contain PPL special encodings; rational operands
  must be canonical. Only the sign of GMP's comparison result is
  significant.

  @satisfies PPL-SPEC-000575

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy1, typename Policy2, typename Type>
inline Result_Relation
cmp_mp(const Type& x, const Type& y) {
  int i = ::cmp(x, y);
  return (i > 0) ? VR_GT : ((i < 0) ? VR_LT : VR_EQ);
}

/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_CMP(cmp_mp, mpz_class, mpz_class)
/*!
  @satisfies PPL-SPEC-000575
*/
PPL_SPECIALIZE_CMP(cmp_mp, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000529 Uses exact ordinary unbounded integer stream insertion. */
template <typename Policy>
inline Result
output_mpz(std::ostream& os, const mpz_class& from, const Numeric_Format&,
           Rounding_Dir) {
  os << from;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528
*/
PPL_SPECIALIZE_INPUT(input_generic, mpz_class)
/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_mpz, mpz_class)

} // namespace Checked

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CHECKED_MPZ_INLINES_HH)
