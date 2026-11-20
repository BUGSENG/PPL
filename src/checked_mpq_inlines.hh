/* Specialized "checked" functions for GMP's mpq_class numbers.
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

#ifndef PPL_CHECKED_MPQ_INLINES_HH
#define PPL_CHECKED_MPQ_INLINES_HH 1

#include "C_Integer.hh"
#include <memory>
#include <sstream>
#include <climits>
#include <stdexcept>

namespace Parma_Polyhedra_Library {

namespace Checked {

/*! \if Include_Implementation_Details
  \brief
  Classifies a canonical rational or policy-admitted special encoding.

  A zero denominator encodes a PPL special: numerator sign distinguishes
  negative infinity, NaN and positive infinity. Recognize only source-
  policy-admitted classes, in requested NaN, infinity and sign order;
  otherwise return V_LGE. Ordinary finite inputs must be canonical with a
  positive denominator.

  @satisfies PPL-SPEC-000847

  \endif

  \param v
  The rational operand.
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
classify_mpq(const mpq_class& v, bool nan, bool inf, bool sign) {
  if ((Policy::has_nan || Policy::has_infinity)
      && (::sgn(v.get_den()) == 0)) {
    int s = ::sgn(v.get_num());
    if (Policy::has_nan && (nan || sign) && (s == 0)) {
      return V_NAN;
    }
    if (!inf && !sign) {
      return V_LGE;
    }
    if constexpr (Policy::has_infinity) {
      if (s < 0) {
        return inf ? V_EQ_MINUS_INFINITY : V_LT;
      }
      if (s > 0) {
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
PPL_SPECIALIZE_CLASSIFY(classify_mpq, mpq_class)

/*!
  @satisfies PPL-SPEC-000099 Recognizes that a finite canonical rational is not NaN.
    @satisfies PPL-SPEC-000847 Classifies admitted GMP scalar representations. */
template <typename Policy>
inline bool
is_nan_mpq(const mpq_class& v) {
  return Policy::has_nan
    && (::sgn(v.get_den()) == 0)
    && (::sgn(v.get_num()) == 0);
}

/*!
  @satisfies PPL-SPEC-000099
  @satisfies PPL-SPEC-000847
*/
PPL_SPECIALIZE_IS_NAN(is_nan_mpq, mpq_class)

/*!
  @satisfies PPL-SPEC-000099 Recognizes that a finite canonical rational is not minus infinity.
    @satisfies PPL-SPEC-000847 Classifies admitted GMP scalar representations. */
template <typename Policy>
inline bool
is_minf_mpq(const mpq_class& v) {
  return Policy::has_infinity
    && (::sgn(v.get_den()) == 0)
    && (::sgn(v.get_num()) < 0);
}

/*!
  @satisfies PPL-SPEC-000099
  @satisfies PPL-SPEC-000847
*/
PPL_SPECIALIZE_IS_MINF(is_minf_mpq, mpq_class)

/*!
  @satisfies PPL-SPEC-000099 Recognizes that a finite canonical rational is not plus infinity.
    @satisfies PPL-SPEC-000847 Classifies admitted GMP scalar representations. */
template <typename Policy>
inline bool
is_pinf_mpq(const mpq_class& v) {
  return Policy::has_infinity
    && (::sgn(v.get_den()) == 0)
    && (::sgn(v.get_num()) > 0);
}

/*!
  @satisfies PPL-SPEC-000099
  @satisfies PPL-SPEC-000847
*/
PPL_SPECIALIZE_IS_PINF(is_pinf_mpq, mpq_class)

/*!
  @satisfies PPL-SPEC-000099 Classifies finite canonical rational integrality.
    @satisfies PPL-SPEC-000847 Recognizes admitted signed infinities and
    excludes admitted NaNs from extended rational integrality.

  \param v
  The rational operand.
  \return
  \c true if the value is integral; \c false otherwise.
*/
template <typename Policy>
inline bool
is_int_mpq(const mpq_class& v) {
  if ((Policy::has_infinity || Policy::has_nan)
      && (::sgn(v.get_den()) == 0)) {
    return !(Policy::has_nan && (::sgn(v.get_num()) == 0));
  }
  else {
    return v.get_den() == 1;
  }
}

/*!
  @satisfies PPL-SPEC-000099
  @satisfies PPL-SPEC-000847
*/
PPL_SPECIALIZE_IS_INT(is_int_mpq, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Stores a policy-admitted rational special or reports rejection.

  Use denominator zero and numerator minus one, zero or one for admitted
  negative infinity, NaN or positive infinity. Unsupported infinity returns
  V_UNREPRESENTABLE; unsupported NaN has no payload promise despite that
  flag's absence. These encodings must not be passed to ordinary GMP
  rational arithmetic.

  @satisfies PPL-SPEC-000845

  \endif

  \param v
  The rational operand.
  \param c
  The numeric class to assign or inspect.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy>
inline Result
assign_special_mpq(mpq_class& v, Result_Class c, Rounding_Dir) {
  switch (c) {
  case VC_NAN:
    if constexpr (Policy::has_nan) {
      v.get_num() = 0;
      v.get_den() = 0;
      return V_NAN;
    }
    return V_NAN;
  case VC_MINUS_INFINITY:
    if constexpr (Policy::has_infinity) {
      v.get_num() = -1;
      v.get_den() = 0;
      return V_EQ_MINUS_INFINITY;
    }
    return V_EQ_MINUS_INFINITY | V_UNREPRESENTABLE;
  case VC_PLUS_INFINITY:
    if constexpr (Policy::has_infinity) {
      v.get_num() = 1;
      v.get_den() = 0;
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
PPL_SPECIALIZE_ASSIGN_SPECIAL(assign_special_mpq, mpq_class)

/*!
  @satisfies PPL-SPEC-000850
*/
PPL_SPECIALIZE_COPY(copy_generic, mpq_class)

/*!
    @satisfies PPL-SPEC-001636
*/
template <typename To_Policy, typename From_Policy, typename From>
inline Result
construct_mpq_base(mpq_class& to, const From& from, Rounding_Dir) {
  std::construct_at(std::addressof(to), from);
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, mpz_class)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, signed char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, signed short)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, signed int)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, signed long)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, unsigned char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, unsigned short)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, unsigned int)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_base, mpq_class, unsigned long)

/*! \if Include_Implementation_Details
  \brief
  Constructs a rational from a native floating source.

  The destination must denote aligned, writable storage with no live
  mpq_class and must not overlap the source. A finite source is stored
  exactly, without a decimal approximation; specials use
  construct_special(). Normal return begins one object lifetime whose
  destruction belongs to the caller.

  @satisfies PPL-SPEC-001636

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
construct_mpq_float(mpq_class& to, const From& from, const Rounding_Dir dir) {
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
    // The source is finite; construct its exact rational value below.
  }
  std::construct_at(std::addressof(to), from);
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_float, mpq_class, float)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_CONSTRUCT(construct_mpq_float, mpq_class, double)

/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, mpq_class)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, mpz_class)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, signed char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, signed short)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, signed int)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, signed long)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, unsigned char)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, unsigned short)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, unsigned int)
/*!
  @satisfies PPL-SPEC-001636
*/
PPL_SPECIALIZE_ASSIGN(assign_exact, mpq_class, unsigned long)

/*! \if Include_Implementation_Details
  \brief
  Assigns the exact rational value of a native floating source.

  For finite input preserve the represented binary value as a canonical
  rational, independently of hardware direction. Both zero signs become
  rational zero. Handle specials through the selected destination policy.

  @satisfies PPL-SPEC-000092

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
assign_mpq_float(mpq_class& to, const From& from, const Rounding_Dir dir) {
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
    // The source is finite; assign its exact rational value below.
  }
  assign_mpq_numeric_float(to, from);
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000092
*/
PPL_SPECIALIZE_ASSIGN(assign_mpq_float, mpq_class, float)
/*!
  @satisfies PPL-SPEC-000092
*/
PPL_SPECIALIZE_ASSIGN(assign_mpq_float, mpq_class, double)
/*!
  @satisfies PPL-SPEC-000092
*/
PPL_SPECIALIZE_ASSIGN(assign_mpq_float, mpq_class, long double)

/*! \if Include_Implementation_Details
  \brief
  Assigns a signed native integer as a canonical rational.

  Use a denominator of one. Import wide sources through an unsigned
  magnitude so that the minimum signed integer never needs an overflowing
  native negation.

  @satisfies PPL-SPEC-000091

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
assign_mpq_signed_int(mpq_class& to, const From from, Rounding_Dir) {
  if (sizeof(From) <= sizeof(signed long)) {
    to = static_cast<signed long>(from);
  }
  else {
    mpz_ptr m = to.get_num().get_mpz_t();
    if (from >= 0) {
      mpz_import(m, 1, 1, sizeof(From), 0, 0, &from);
    }
    else {
      typedef typename C_Integer<From>::other_type Unsigned;
      const Unsigned n = Unsigned(0) - static_cast<Unsigned>(from);
      mpz_import(m, 1, 1, sizeof(From), 0, 0, &n);
      mpz_neg(m, m);
    }
    to.get_den() = 1;
  }
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000091
*/
PPL_SPECIALIZE_ASSIGN(assign_mpq_signed_int, mpq_class, signed long long)

/*! \if Include_Implementation_Details
  \brief
  Assigns an unsigned native integer as a canonical rational.

  Use the native accessor or import the complete source word, according to
  width, and establish denominator one. No configured coefficient-width
  bound is imposed.

  @satisfies PPL-SPEC-000091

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
assign_mpq_unsigned_int(mpq_class& to, const From from, Rounding_Dir) {
  if (sizeof(From) <= sizeof(unsigned long)) {
    to = static_cast<unsigned long>(from);
  }
  else {
    mpz_import(to.get_num().get_mpz_t(), 1, 1, sizeof(From), 0, 0, &from);
    to.get_den() = 1;
  }
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000091
*/
PPL_SPECIALIZE_ASSIGN(assign_mpq_unsigned_int, mpq_class, unsigned long long)

/*!
  @satisfies PPL-SPEC-000094 Computes the integral floor of the rational exactly. */
template <typename To_Policy, typename From_Policy>
inline Result
floor_mpq(mpq_class& to, const mpq_class& from, Rounding_Dir) {
  mpz_fdiv_q(to.get_num().get_mpz_t(),
             from.get_num().get_mpz_t(), from.get_den().get_mpz_t());
  to.get_den() = 1;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000094
*/
PPL_SPECIALIZE_FLOOR(floor_mpq, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000094 Computes the integral ceiling of the rational exactly. */
template <typename To_Policy, typename From_Policy>
inline Result
ceil_mpq(mpq_class& to, const mpq_class& from, Rounding_Dir) {
  mpz_cdiv_q(to.get_num().get_mpz_t(),
             from.get_num().get_mpz_t(), from.get_den().get_mpz_t());
  to.get_den() = 1;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000094
*/
PPL_SPECIALIZE_CEIL(ceil_mpq, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000094 Truncates the rational toward zero exactly. */
template <typename To_Policy, typename From_Policy>
inline Result
trunc_mpq(mpq_class& to, const mpq_class& from, Rounding_Dir) {
  mpz_tdiv_q(to.get_num().get_mpz_t(),
             from.get_num().get_mpz_t(), from.get_den().get_mpz_t());
  to.get_den() = 1;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000094
*/
PPL_SPECIALIZE_TRUNC(trunc_mpq, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000094 Negates the finite rational exactly. */
template <typename To_Policy, typename From_Policy>
inline Result
neg_mpq(mpq_class& to, const mpq_class& from, Rounding_Dir) {
  mpq_neg(to.get_mpq_t(), from.get_mpq_t());
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000094
*/
PPL_SPECIALIZE_NEG(neg_mpq, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000093 Computes the exact finite rational sum. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
add_mpq(mpq_class& to, const mpq_class& x, const mpq_class& y, Rounding_Dir) {
  to = x + y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000093
*/
PPL_SPECIALIZE_ADD(add_mpq, mpq_class, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000093 Computes the exact finite rational difference. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
sub_mpq(mpq_class& to, const mpq_class& x, const mpq_class& y, Rounding_Dir) {
  to = x - y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000093
*/
PPL_SPECIALIZE_SUB(sub_mpq, mpq_class, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000093 Computes the exact finite rational product. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
mul_mpq(mpq_class& to, const mpq_class& x, const mpq_class& y, Rounding_Dir) {
  to = x * y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000093
*/
PPL_SPECIALIZE_MUL(mul_mpq, mpq_class, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Computes the exact quotient of finite canonical rationals.

  The divisor must be nonzero unless policy checking reports the error.
  Ordinary GMP arithmetic preserves canonical form and admits
  destination/source aliasing.

  @satisfies PPL-SPEC-000093

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The rational operand.
  \param y
  The rational operand.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
div_mpq(mpq_class& to, const mpq_class& x, const mpq_class& y, Rounding_Dir) {
  if (CHECK_P(To_Policy::check_div_zero, sgn(y) == 0)) {
    return assign_nan<To_Policy>(to, V_DIV_ZERO);
  }
  to = x / y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000093
*/
PPL_SPECIALIZE_DIV(div_mpq, mpq_class, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Stores the exact truncated quotient as a denominator-one rational.

  Divide the canonical operands, then truncate toward zero. The direction
  does not change the truncation convention; V_EQ describes the specified
  integer-valued operation. A zero divisor requires enabled checking or is
  outside the valid domain.

  @satisfies PPL-SPEC-000095

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The rational operand.
  \param y
  The rational operand.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
idiv_mpq(mpq_class& to, const mpq_class& x, const mpq_class& y, const Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_div_zero, sgn(y) == 0)) {
    return assign_nan<To_Policy>(to, V_DIV_ZERO);
  }
  to = x / y;
  return trunc<To_Policy, To_Policy>(to, to, dir);
}

/*!
  @satisfies PPL-SPEC-000095
*/
PPL_SPECIALIZE_IDIV(idiv_mpq, mpq_class, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Computes the exact rational remainder from truncation toward zero.

  In a temporary, divide x by y and retain the numerator's integer remainder
  modulo its denominator. Multiplying this fractional part by y gives
  x-trunc(x/y)*y, preserving the dividend's sign. Use the temporary before
  writing an aliased destination. The divisor must be nonzero unless
  checked.

  @satisfies PPL-SPEC-000095

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The rational operand.
  \param y
  The rational operand.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
rem_mpq(mpq_class& to, const mpq_class& x, const mpq_class& y, Rounding_Dir) {
  if (CHECK_P(To_Policy::check_div_zero, sgn(y) == 0)) {
    return assign_nan<To_Policy>(to, V_MOD_ZERO);
  }
  PPL_DIRTY_TEMP(mpq_class, tmp);
  tmp = x / y;
  tmp.get_num() %= tmp.get_den();
  to = tmp * y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000095
*/
PPL_SPECIALIZE_REM(rem_mpq, mpq_class, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Adds an exact positive power of two to a canonical rational.

  Form the power in scratch GMP integer storage, without a native shift-
  width limit. Serialize the shared temporary pool in a non-thread-safe
  build; available resources bound exp.

  @satisfies PPL-SPEC-000096

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The rational operand.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
add_2exp_mpq(mpq_class& to, const mpq_class& x, unsigned int exp,
             Rounding_Dir) {
  PPL_DIRTY_TEMP(mpz_class, v);
  v = 1;
  mpz_mul_2exp(v.get_mpz_t(), v.get_mpz_t(), exp);
  to = x + v;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000096
*/
PPL_SPECIALIZE_ADD_2EXP(add_2exp_mpq, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Subtracts an exact positive power of two from a canonical rational.

  Form the power in scratch GMP integer storage, without a native shift-
  width limit. Serialize the shared temporary pool in a non-thread-safe
  build; available resources bound exp.

  @satisfies PPL-SPEC-000096

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The rational operand.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
sub_2exp_mpq(mpq_class& to, const mpq_class& x, unsigned int exp,
             Rounding_Dir) {
  PPL_DIRTY_TEMP(mpz_class, v);
  v = 1;
  mpz_mul_2exp(v.get_mpz_t(), v.get_mpz_t(), exp);
  to = x - v;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000096
*/
PPL_SPECIALIZE_SUB_2EXP(sub_2exp_mpq, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Scales a canonical rational by an exact positive power of two.

  Shift the numerator and retain the denominator, then canonicalize to
  cancel any newly common factor. Destination/source aliasing is admitted.

  @satisfies PPL-SPEC-000096

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The rational operand.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
mul_2exp_mpq(mpq_class& to, const mpq_class& x, unsigned int exp,
             Rounding_Dir) {
  mpz_mul_2exp(to.get_num().get_mpz_t(), x.get_num().get_mpz_t(), exp);
  to.get_den() = x.get_den();
  to.canonicalize();
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000096
*/
PPL_SPECIALIZE_MUL_2EXP(mul_2exp_mpq, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Divides a canonical rational by an exact positive power of two.

  Retain the numerator and shift the denominator, then canonicalize to
  cancel any newly common factor. Destination/source aliasing is admitted.

  @satisfies PPL-SPEC-000096

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The rational operand.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
div_2exp_mpq(mpq_class& to, const mpq_class& x, unsigned int exp,
             Rounding_Dir) {
  to.get_num() = x.get_num();
  mpz_mul_2exp(to.get_den().get_mpz_t(), x.get_den().get_mpz_t(), exp);
  to.canonicalize();
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000096
*/
PPL_SPECIALIZE_DIV_2EXP(div_2exp_mpq, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Computes the exact centered rational residue modulo a power of two.

  First reduce the numerator modulo denominator*2^exp. Compare the residue
  against the exact half-modulus, accounting for an odd integer modulus so
  that half-period ties select the negative endpoint. Restore the
  denominator, rescale the numerator and canonicalize. Fractional parts are
  preserved; exp zero means modulus one.

  @satisfies PPL-SPEC-000096

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The rational operand.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
smod_2exp_mpq(mpq_class& to, const mpq_class& x, unsigned int exp,
              Rounding_Dir) {
  mpz_mul_2exp(to.get_den().get_mpz_t(), x.get_den().get_mpz_t(), exp);
  mpz_fdiv_r(to.get_num().get_mpz_t(), x.get_num().get_mpz_t(), to.get_den().get_mpz_t());
  const bool odd = mpz_odd_p(to.get_den().get_mpz_t()) != 0;
  mpz_fdiv_q_2exp(to.get_den().get_mpz_t(), to.get_den().get_mpz_t(), 1);
  const int comparison = mpz_cmp(to.get_num().get_mpz_t(),
                                 to.get_den().get_mpz_t());
  bool neg = comparison >= static_cast<int>(odd);
  mpz_mul_2exp(to.get_den().get_mpz_t(), to.get_den().get_mpz_t(), 1);
  if (odd) {
    mpz_setbit(to.get_den().get_mpz_t(), 0);
  }
  if (neg) {
    to.get_num() -= to.get_den();
  }
  mpz_mul_2exp(to.get_num().get_mpz_t(), to.get_num().get_mpz_t(), exp);
  to.canonicalize();
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000096
*/
PPL_SPECIALIZE_SMOD_2EXP(smod_2exp_mpq, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Computes the exact nonnegative rational residue modulo a power of two.

  Reduce the numerator modulo denominator*2^exp, then rescale and
  canonicalize. The result lies in [0,2^exp), including its fractional part;
  exp zero means modulus one.

  @satisfies PPL-SPEC-000096

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The rational operand.
  \param exp
  The exponent of the power of two.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename To_Policy, typename From_Policy>
inline Result
umod_2exp_mpq(mpq_class& to, const mpq_class& x, unsigned int exp,
              Rounding_Dir) {
  mpz_mul_2exp(to.get_den().get_mpz_t(), x.get_den().get_mpz_t(), exp);
  mpz_fdiv_r(to.get_num().get_mpz_t(), x.get_num().get_mpz_t(), to.get_den().get_mpz_t());
  mpz_mul_2exp(to.get_num().get_mpz_t(), to.get_num().get_mpz_t(), exp);
  to.canonicalize();
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000096
*/
PPL_SPECIALIZE_UMOD_2EXP(umod_2exp_mpq, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000094 Computes the finite rational absolute value exactly. */
template <typename To_Policy, typename From_Policy>
inline Result
abs_mpq(mpq_class& to, const mpq_class& from, Rounding_Dir) {
  to = abs(from);
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000094
*/
PPL_SPECIALIZE_ABS(abs_mpq, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000097 Accumulates the exact rational product. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
add_mul_mpq(mpq_class& to, const mpq_class& x, const mpq_class& y,
            Rounding_Dir) {
  to += x * y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000097
*/
PPL_SPECIALIZE_ADD_MUL(add_mul_mpq, mpq_class, mpq_class, mpq_class)

/*!
  @satisfies PPL-SPEC-000097 Subtracts the exact rational product. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy>
inline Result
sub_mul_mpq(mpq_class& to, const mpq_class& x, const mpq_class& y,
            Rounding_Dir) {
  to -= x * y;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000097
*/
PPL_SPECIALIZE_SUB_MUL(sub_mul_mpq, mpq_class, mpq_class, mpq_class)

extern PPL_TLS unsigned irrational_precision;

/*! \if Include_Implementation_Details
  \brief
  Bounds a nonnegative rational square root on the selected precision grid.

  Let S=2^irrational_precision. Above one, bound S*sqrt(x) by an integer and
  divide by S. At or below one, bound S/sqrt(x), invert the rounding
  direction and take the reciprocal; reverse the returned relation as well.
  Zero is exact. The canonical positive source and precision must remain
  valid throughout the call. Exactness requests require the root to lie on
  the selected grid, not merely to be rational.

  @satisfies PPL-SPEC-000502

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
sqrt_mpq(mpq_class& to, const mpq_class& from, const Rounding_Dir dir) {
  if (CHECK_P(To_Policy::check_sqrt_neg, from < 0)) {
    return assign_nan<To_Policy>(to, V_SQRT_NEG);
  }
  if (from == 0) {
    to = 0;
    return V_EQ;
  }
  bool gt1 = from.get_num() > from.get_den();
  const mpz_class& from_a = gt1 ? from.get_num() : from.get_den();
  const mpz_class& from_b = gt1 ? from.get_den() : from.get_num();
  mpz_class& to_a = gt1 ? to.get_num() : to.get_den();
  mpz_class& to_b = gt1 ? to.get_den() : to.get_num();
  Rounding_Dir rdir = (gt1 || round_not_needed(dir)) ? dir : inverse(dir);
  mul_2exp<To_Policy, From_Policy>(to_a, from_a,
                                   2*irrational_precision, ROUND_IGNORE);
  Result r_div
    = div<To_Policy, To_Policy, To_Policy>(to_a, to_a, from_b, rdir);
  Result r_sqrt = sqrt<To_Policy, To_Policy>(to_a, to_a, rdir);
  to_b = 1;
  mul_2exp<To_Policy, To_Policy>(to_b, to_b,
                                 irrational_precision, ROUND_IGNORE);
  to.canonicalize();
  Result result;
  if (round_ignore(dir)) {
    if (!round_strict_relation(dir)) {
      return V_LGE;
    }
    // A non-square ceiling quotient has the same lower root as the exact
    // quotient; an exact square instead retains the division relation.
    result = (r_sqrt == V_EQ) ? r_div : V_GT;
  }
  else {
    result = (r_div != V_EQ) ? r_div : r_sqrt;
  }
  // Taking a reciprocal reverses the relation to the exact square root.
  if (!gt1) {
    switch (result) {
    case V_LT: return V_GT;
    case V_GT: return V_LT;
    case V_LE: return V_GE;
    case V_GE: return V_LE;
    default: break;
    }
  }
  return result;
}

/*!
  @satisfies PPL-SPEC-000502
*/
PPL_SPECIALIZE_SQRT(sqrt_mpq, mpq_class, mpq_class)

/*! \if Include_Implementation_Details
  \brief
  Loads a rational token and adapts special outcomes to the policy.

  Delegate token parsing to the non-template input_mpq overload. Reassign
  signed infinity through assign_special() and NaN through assign_nan();
  finite or other parser results are returned unchanged.

  @satisfies PPL-SPEC-000526

  \endif

  \param to
  The destination value, updated by the operation.
  \param is
  The stream from which the representation is read.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy>
inline Result
input_mpq(mpq_class& to, std::istream& is, const Rounding_Dir dir) {
  Result r = input_mpq(to, is);
  Result_Class c = result_class(r);
  switch (c) {
  case VC_MINUS_INFINITY:
  case VC_PLUS_INFINITY:
    return assign_special<Policy>(to, c, dir);
  case VC_NAN:
    return assign_nan<Policy>(to, r);
  default:
    return r;
  }
}

/*!
  @satisfies PPL-SPEC-000525
  @satisfies PPL-SPEC-000526
*/
PPL_SPECIALIZE_INPUT(input_mpq, mpq_class)

/*!
  @satisfies PPL-SPEC-000529 Uses exact ordinary rational stream insertion. */
template <typename Policy>
inline Result
output_mpq(std::ostream& os,
           const mpq_class& from,
           const Numeric_Format&,
           Rounding_Dir) {
  os << from;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000529
*/
PPL_SPECIALIZE_OUTPUT(output_mpq, mpq_class)

} // namespace Checked

//! Returns the precision parameter used for irrational calculations.
/*!
  @satisfies PPL-SPEC-000503 Reads the calling context's rational precision.

  \return
  The precision parameter used for irrational calculations.
*/
inline unsigned
irrational_precision() {
  return Checked::irrational_precision;
}

//! Sets the precision parameter used for irrational calculations.
/*! The lesser between numerator and denominator is limited to \f$2^p\f$.

  @satisfies PPL-SPEC-000503 Validates and sets rational irrational precision.

  If \p p is less than or equal to <CODE>INT_MAX</CODE>, sets the
  precision parameter used for irrational calculations to \p p.

  \exception std::invalid_argument
  Thrown if \p p is greater than <CODE>INT_MAX</CODE>.

  \param p
  The precision parameter limiting irrational rational calculations.
*/
inline void
set_irrational_precision(const unsigned p) {
  if (p <= INT_MAX) {
    Checked::irrational_precision = p;
  }
  else {
    throw std::invalid_argument("PPL::set_irrational_precision(p)"
                                " with p > INT_MAX");
  }
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CHECKED_MPQ_INLINES_HH)
