/* Abstract checked arithmetic functions: fall-backs.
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

#ifndef PPL_CHECKED_INLINES_HH
#define PPL_CHECKED_INLINES_HH 1

#include "globals_types.hh"
#include <memory>
#include "C_Integer.hh"
#include "assertions.hh"
#include <cmath>
#include <limits>
#include <type_traits>

/*! \brief
  Performs the ordinary comparisons <CODE>a < b</CODE> and
  <CODE>a > b</CODE> used by integer range checks.

  The legacy SILENT names do not imply local diagnostic suppression.
  Configure supplies GCC's <CODE>-Wno-type-limits</CODE> for comparisons
  whose outcome is fixed by the instantiated types' ranges. Keep their
  ordinary comparison semantics independent of that warning policy.
*/
#define PPL_LT_SILENT(a, b) ((a) < (b))
#define PPL_GT_SILENT(a, b) ((a) > (b))

namespace Parma_Polyhedra_Library {

namespace Checked {

/*!
  @satisfies PPL-SPEC-001708
*/
template <typename T1, typename T2>
struct Safe_Conversion : public std::false_type {};

/*!
  @satisfies PPL-SPEC-001708
*/
template <typename T>
struct Safe_Conversion<T, T> : public std::true_type {};

#define PPL_SAFE_CONVERSION(To, From)                        \
  template <> struct Safe_Conversion<PPL_U(To), PPL_U(From)> \
    : public std::true_type { }

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed short, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed short, signed char);
#if PPL_SIZEOF_CHAR < PPL_SIZEOF_SHORT
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed short, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed short, unsigned char);
#endif

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed int, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed int, signed char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed int, signed short);
#if PPL_SIZEOF_CHAR < PPL_SIZEOF_INT
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed int, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed int, unsigned char);
#endif
#if PPL_SIZEOF_SHORT < PPL_SIZEOF_INT
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed int, unsigned short);
#endif

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long, signed char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long, signed short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long, signed int);
#if PPL_SIZEOF_CHAR < PPL_SIZEOF_LONG
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long, unsigned char);
#endif
#if PPL_SIZEOF_SHORT < PPL_SIZEOF_LONG
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long, unsigned short);
#endif
#if PPL_SIZEOF_INT < PPL_SIZEOF_LONG
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long, unsigned int);
#endif

#if PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, signed char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, signed short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, signed int);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, signed long);
#if PPL_SIZEOF_CHAR < PPL_SIZEOF_LONG_LONG
#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, unsigned char);
#endif
#if PPL_SIZEOF_SHORT < PPL_SIZEOF_LONG_LONG
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, unsigned short);
#endif
#if PPL_SIZEOF_INT < PPL_SIZEOF_LONG_LONG
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, unsigned int);
#endif
#if PPL_SIZEOF_LONG < PPL_SIZEOF_LONG_LONG
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(signed long long, unsigned long);
#endif

#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned short, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned short, unsigned char);

#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned int, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned int, unsigned char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned int, unsigned short);

#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned long, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned long, unsigned char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned long, unsigned short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned long, unsigned int);

#if !PPL_CXX_PLAIN_CHAR_IS_SIGNED
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned long long, char);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned long long, unsigned char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned long long, unsigned short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned long long, unsigned int);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(unsigned long long, unsigned long);


#if PPL_SIZEOF_CHAR <= (PPL_SIZEOF_FLOAT - 2)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, signed char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, unsigned char);
#endif
#if PPL_SIZEOF_SHORT <= (PPL_SIZEOF_FLOAT - 2)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, signed short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, unsigned short);
#endif
#if PPL_SIZEOF_INT <= (PPL_SIZEOF_FLOAT - 2)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, signed int);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, unsigned int);
#endif
#if PPL_SIZEOF_LONG <= (PPL_SIZEOF_FLOAT - 2)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, signed long);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, unsigned long);
#endif
#if PPL_SIZEOF_LONG_LONG <= (PPL_SIZEOF_FLOAT - 2)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, signed long long);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(float, unsigned long long);
#endif

#if PPL_SIZEOF_CHAR <= (PPL_SIZEOF_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, signed char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, unsigned char);
#endif
#if PPL_SIZEOF_SHORT <= (PPL_SIZEOF_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, signed short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, unsigned short);
#endif
#if PPL_SIZEOF_INT <= (PPL_SIZEOF_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, signed int);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, unsigned int);
#endif
#if PPL_SIZEOF_LONG <= (PPL_SIZEOF_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, signed long);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, unsigned long);
#endif
#if PPL_SIZEOF_LONG_LONG <= (PPL_SIZEOF_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, signed long long);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, unsigned long long);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(double, float);

#if PPL_SIZEOF_CHAR <= (PPL_SIZEOF_LONG_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, signed char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, unsigned char);
#endif
#if PPL_SIZEOF_SHORT <= (PPL_SIZEOF_LONG_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, signed short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, unsigned short);
#endif
#if PPL_SIZEOF_INT <= (PPL_SIZEOF_LONG_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, signed int);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, unsigned int);
#endif
#if PPL_SIZEOF_LONG <= (PPL_SIZEOF_LONG_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, signed long);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, unsigned long);
#endif
#if PPL_SIZEOF_LONG_LONG <= (PPL_SIZEOF_LONG_DOUBLE - 4)
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, signed long long);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, unsigned long long);
#endif
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, float);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(long double, double);

/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpz_class, char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpz_class, signed char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpz_class, signed short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpz_class, signed int);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpz_class, signed long);
// GMP's API does not support signed long long.
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpz_class, unsigned char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpz_class, unsigned short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpz_class, unsigned int);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpz_class, unsigned long);
// GMP's API does not support unsigned long long.

/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, signed char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, signed short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, signed int);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, signed long);
// GMP's API does not support signed long long.
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, unsigned char);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, unsigned short);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, unsigned int);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, unsigned long);
// GMP's API does not support unsigned long long.
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, float);
/*!
  @satisfies PPL-SPEC-001708
*/
PPL_SAFE_CONVERSION(mpq_class, double);
// GMP's API does not support long double.

#undef PPL_SAFE_CONVERSION

/*! \brief Selects exact same-policy copy construction.
  @satisfies PPL-SPEC-001636
*/
template <typename Policy, typename Type>
struct PPL_FUNCTION_CLASS(construct)<Policy, Policy, Type, Type> {
  /*! \brief
    Copy-constructs same-policy storage and reports exact representation.

    to must designate suitably aligned storage without a live Type object.
    The source remains live and valid for copying. Construction may
    propagate the selected type's exception; no result handler is
    dispatched. The rounding argument is unused because copying is exact.

    \param to Aligned storage in which to start the destination lifetime.
    \param from Live source value to copy.
    \return V_EQ after successful copy construction.
    @satisfies PPL-SPEC-001636
  */
  static inline Result function(Type& to, const Type& from, Rounding_Dir) {
    std::construct_at(std::addressof(to), from);
    return V_EQ;
  }
};

/*!
  @satisfies PPL-SPEC-001636
*/
template <typename To_Policy, typename From_Policy, typename To, typename From>
struct PPL_FUNCTION_CLASS(construct) {
  /*! \brief
    Begins the destination lifetime before checked value assignment.

    to must designate unconstructed To storage. Default-construct it, then
    convert from using the supplied policies and rounding. The returned
    Result describes assignment; a reported conversion failure does not undo
    the completed default construction.

    \param to Storage in which to construct and assign the destination.
    \param from Source value passed to checked assignment.
    \param dir Rounding direction passed to checked assignment.
    \return The checked assignment's result.
    @satisfies PPL-SPEC-001636
  */
  static inline Result function(To& to, const From& from, Rounding_Dir dir) {
    std::construct_at(std::addressof(to));
    return assign<To_Policy, From_Policy>(to, from, dir);
  }
};

/*!
  @satisfies PPL-SPEC-000849 Begins the native scalar lifetime before special-value assignment. */
template <typename To_Policy, typename To>
struct PPL_FUNCTION_CLASS(construct_special) {
  /*! \brief
    Begins the destination lifetime and assigns a policy-selected special
    value.

    to must designate unconstructed To storage. Default construction
    precedes special-value assignment; r selects the requested value class,
    and the policy determines whether its representation is supported.

    \param to Storage in which to construct and assign the destination.
    \param r Requested special-value class.
    \param dir Rounding direction passed to special-value assignment.
    \return The policy-selected special-value assignment's result.
    @satisfies PPL-SPEC-001636
  */
  static inline Result function(To& to, Result_Class r, Rounding_Dir dir) {
    std::construct_at(std::addressof(to));
    return assign_special<To_Policy>(to, r, dir);
  }
};

/*!
    @satisfies PPL-SPEC-001636
*/
template <typename To_Policy, typename From_Policy, typename To, typename From>
inline Result
assign_exact(To& to, const From& from, Rounding_Dir) {
  to = from;
  return V_EQ;
}

/*!
  @satisfies PPL-SPEC-000850 Copies same-policy special representations independently. */
template <typename To_Policy, typename From_Policy, typename Type>
  requires std::is_same_v<To_Policy, From_Policy>
inline void
copy_generic(Type& to, const Type& from) {
  to = from;
}

/*! \if Include_Implementation_Details
  \brief
  Assigns the magnitude using checked negation or direct conversion.

  Finite input is selected by the calling specialization. Negative values
  delegate to neg; nonnegative values delegate to assign. Preserve those
  operations' range, rounding and result-relation behavior, including a
  signed minimum whose positive magnitude may not fit.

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
template <typename To_Policy, typename From_Policy, typename To, typename From>
inline Result
abs_generic(To& to, const From& from, Rounding_Dir dir) {
  if (from < 0) {
    return neg<To_Policy, From_Policy>(to, from, dir);
  }
  else {
    return assign<To_Policy, From_Policy>(to, from, dir);
  }
}

/*! \if Include_Implementation_Details
  \brief
  Runs the Euclidean remainder recurrence without sign normalization.

  Require finite integral inputs exactly representable in To and exact
  representable remainder steps. Copy both inputs before writing to,
  admitting output/source overlap under these prerequisites. The last
  nonzero remainder may be negative; gcd_exact performs the final absolute-
  value conversion.

  @satisfies PPL-SPEC-000841

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param y
  The other input value.
*/
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From>
inline void
gcd_exact_no_abs(To& to, const From& x, const From& y) {
  To w_x = x;
  To w_y = y;
  To remainder;
  while (w_y != 0) {
    // The following is derived from the assumption that w_x % w_y
    // is always representable. This is true for both native integers
    // and IEC 559 floating point numbers.
    rem<To_Policy, From1_Policy, From2_Policy>(remainder, w_x, w_y,
                                               ROUND_NOT_NEEDED);
    w_x = w_y;
    w_y = remainder;
  }
  to = w_x;
}

/*!
  @satisfies PPL-SPEC-000841 Computes the native integer gcd or lcm. */
template <typename To_Policy, typename From1_Policy, typename From2_Policy,
          typename To, typename From1, typename From2>
inline Result
gcd_exact(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  gcd_exact_no_abs<To_Policy, From1_Policy, From2_Policy>(to, x, y);
  return abs<To_Policy, To_Policy>(to, to, dir);
}

/*! \if Include_Implementation_Details
  \brief
  Computes a nonnegative gcd and signed Bezout coefficients.

  Require finite integral inputs, three independent outputs disjoint from
  input storage, and representable conversions and recurrence intermediates.
  The Euclidean coefficient pairs track the current gcd candidate and
  remainder; restore the signs of the original operands at the end.
  Floating storage needs an integer quotient: divide nonnegative magnitudes
  downward before truncation, preserving the exact representable Euclidean
  quotient even at a rounding boundary. Integer storage keeps native division.
  The zero/zero convention is gcd = 0, s = 0, t = 1. A failed magnitude or sign
  conversion returns its Result without general rollback. Successful
  coefficient choices need not be unique.

  @satisfies PPL-SPEC-001661 Uses integer quotients in floating storage.
  @satisfies PPL-SPEC-000843

  \endif

  \param to
  The destination value, updated by the operation.
  \param s
  Receives the Bezout coefficient of the first operand.
  \param t
  Receives the Bezout coefficient of the second operand.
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
template <typename To1_Policy, typename To2_Policy, typename To3_Policy,
          typename From1_Policy, typename From2_Policy,
          typename To1, typename To2, typename To3,
          typename From1, typename From2>
inline Result
gcdext_exact(To1& to, To2& s, To3& t, const From1& x, const From2& y,
             Rounding_Dir dir) {
  // Track the Euclidean remainder pair together with its two Bezout
  // coefficient pairs. Each quotient step preserves the linear identities;
  // restore the original operand signs after finding the nonnegative gcd.
  // In case this becomes a bottleneck, we may consider using the
  // Stehle'-Zimmermann algorithm (see R. Crandall and C. Pomerance,
  // Prime Numbers - A Computational Perspective, Second Edition,
  // Springer, 2005).
  if (y == 0) {
    if (x == 0) {
      to = 0;
      s = 0;
      t = 1;
      return V_EQ;
    }
    else {
      if (x < 0) {
        s = -1;
      }
      else {
        s = 1;
      }
      t = 0;
      return abs<To1_Policy, From1_Policy>(to, x, dir);
    }
  }

  s = 1;
  t = 0;
  bool negative_x = x < 0;
  bool negative_y = y < 0;

  Result r;
  r = abs<To1_Policy, From1_Policy>(to, x, dir);
  if (r != V_EQ) {
    return r;
  }

  From2 a_y;
  r = abs<To1_Policy, From2_Policy>(a_y, y, dir);
  if (r != V_EQ) {
    return r;
  }

  // If PPL_MATCH_GMP_GCDEXT is defined then s is favored when the absolute
  // values of the given numbers are equal.  For instance if x and y
  // are both 5 then s will be 1 and t will be 0, instead of the other
  // way round.  This is to match the behavior of GMP.
#define PPL_MATCH_GMP_GCDEXT 1
#ifdef PPL_MATCH_GMP_GCDEXT
  if (to == a_y) {
    goto sign_check;
  }
#endif

  {
    To2 v1 = 0;
    To3 v2 = 1;
    To1 v3 = static_cast<To1>(a_y);
    while (true) {
      To1 q(0);
      if constexpr (std::is_floating_point_v<To1>) {
        // Both magnitudes are positive. Round down before truncation so
        // a quotient just below an integer cannot round across it.
        (void) div<To1_Policy, To1_Policy, To1_Policy>
          (q, to, v3, ROUND_DOWN);
        q = std::trunc(q);
      }
      else {
        q = to / v3;
      }
      // Remainder, next candidate GCD.
      To1 t3 = to - q*v3;
      To2 t1 = s - static_cast<To2>(q)*v1;
      To3 t2 = t - static_cast<To3>(q)*v2;
      s = v1;
      t = v2;
      to = v3;
      if (t3 == 0) {
        break;
      }
      v1 = t1;
      v2 = t2;
      v3 = t3;
    }
  }

#ifdef PPL_MATCH_GMP_GCDEXT
 sign_check:
#endif
  if (negative_x) {
    r = neg<To2_Policy, To2_Policy>(s, s, dir);
    if (r != V_EQ) {
      return r;
    }
  }
  if (negative_y) {
    return neg<To3_Policy, To3_Policy>(t, t, dir);
  }
  return V_EQ;
#undef PPL_MATCH_GMP_GCDEXT
}

/*! \if Include_Implementation_Details
  \brief
  Computes a least common multiple after dividing out the gcd.

  Zero in either input gives exact zero. Otherwise form nonnegative
  magnitudes, divide one by their gcd exactly, then multiply with the
  requested rounding. Dividing first avoids an unnecessary large product;
  every conversion and evaluated intermediate must remain admitted by its
  selected policy. Return the delegated range or arithmetic Result.

  @satisfies PPL-SPEC-000841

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
          typename To, typename From1, typename From2>
inline Result
lcm_gcd_exact(To& to, const From1& x, const From2& y, Rounding_Dir dir) {
  if ((x == 0) || (y == 0)) {
    to = 0;
    return V_EQ;
  }
  To a_x;
  To a_y;
  Result r;
  r = abs<To_Policy, From1_Policy>(a_x, x, dir);
  if (r != V_EQ) {
    return abs<To_Policy, From1_Policy>(to, x, dir);
  }
  r = abs<To_Policy, From2_Policy>(a_y, y, dir);
  if (r != V_EQ) {
    return abs<To_Policy, From2_Policy>(to, y, dir);
  }
  To gcd;
  gcd_exact_no_abs<To_Policy, To_Policy, To_Policy>(gcd, a_x, a_y);
  // The following is derived from the assumption that a_x / gcd(a_x, a_y)
  // is always representable. This is true for both native integers
  // and IEC 559 floating point numbers.
  div<To_Policy, To_Policy, To_Policy>(to, a_x, gcd, ROUND_NOT_NEEDED);
  return mul<To_Policy, To_Policy, To_Policy>(to, to, a_y, dir);
}

/*!
  @satisfies PPL-SPEC-000575 Returns the exact scalar sign by comparison
    with mathematical zero.

  \param x
  The first input value.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
template <typename Policy, typename Type>
inline Result_Relation
sgn_generic(const Type& x) {
  if (x > 0) {
    return VR_GT;
  }
  if (x == 0) {
    return VR_EQ;
  }
  return VR_LT;
}

/*!
  @satisfies PPL-SPEC-000575
*/
template <typename T1, typename T2, typename Enable = void>
struct Safe_Int_Comparison : public std::false_type {};

/*!
  @satisfies PPL-SPEC-000575
*/
template <C_Integer_Type T1, C_Integer_Type T2>
struct Safe_Int_Comparison<T1, T2>
  : public std::bool_constant<(
      C_Integer<T1>::is_signed
        ? (C_Integer<T2>::is_signed || (sizeof(T2) < sizeof(T1)) ||
           (sizeof(T2) < sizeof(int)))
        : (!C_Integer<T2>::is_signed || (sizeof(T1) < sizeof(T2)) ||
           (sizeof(T1) < sizeof(int))))> {};

// Type pairs that can use their native comparison without a lossy conversion.
template <typename T1, typename T2>
concept Direct_Scalar_Comparison = Safe_Int_Comparison<T1, T2>::value ||
  Safe_Conversion<T1, T2>::value || Safe_Conversion<T2, T1>::value;

// Mixed integer pairs needing a sign check before unsigned comparison.
template <typename S, typename U>
concept Mixed_Integer_Comparison = !Safe_Int_Comparison<S, U>::value &&
  C_Integer<U>::value && C_Integer<S>::is_signed;

// Remaining non-integral pairs use directed checked conversion.
template <typename T1, typename T2>
concept Converted_Scalar_Comparison = !Safe_Conversion<T1, T2>::value &&
  !Safe_Conversion<T2, T1>::value &&
  (!C_Integer<T1>::value || !C_Integer<T2>::value);

/*! \if Include_Implementation_Details
  \brief
  Tests strict scalar ordering for an admitted safe type pairing.

  Use a common native floating type where both operands are floating. For
  floating/GMP pairs, intercept NaN and infinity before GMP's finite-only
  exact conversion. NaN is unordered; finite exact/native comparisons retain
  their mathematical ordering.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is less than the second; \c false otherwise.
*/
template <typename T1, typename T2>
  requires Direct_Scalar_Comparison<T1, T2>
inline bool
lt(const T1& x, const T2& y) {
  if constexpr (std::is_floating_point<T1>::value
                && std::is_floating_point<T2>::value) {
    using Common = std::common_type_t<T1, T2>;
    return static_cast<Common>(x) < static_cast<Common>(y);
  }
  else {
    // GMP comparisons convert a floating operand to an exact rational;
    // GMP cannot perform that conversion for NaN or infinity.
    if constexpr (std::is_floating_point<T1>::value
                  && (std::is_same<T2, mpq_class>::value
                      || std::is_same<T2, mpz_class>::value)) {
      if (!std::isfinite(x)) {
        return x < 0;
      }
    }
    else if constexpr (std::is_floating_point<T2>::value
                       && (std::is_same<T1, mpq_class>::value
                           || std::is_same<T1, mpz_class>::value)) {
      if (!std::isfinite(y)) {
        return y > 0;
      }
    }
    else {
      // This type pair needs no floating/GMP special-value guard.
    }
    return x < y;
  }
}
/*! \if Include_Implementation_Details
  \brief
  Tests non-strict scalar ordering for an admitted safe type pairing.

  Use a common floating type for two floating operands. Intercept floating
  NaN and infinity before any GMP finite rational conversion. NaN does not
  satisfy the ordering; finite values retain exact comparison semantics.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is less than or equal to the second; \c false
  otherwise.
*/
template <typename T1, typename T2>
  requires Direct_Scalar_Comparison<T1, T2>
inline bool
le(const T1& x, const T2& y) {
  if constexpr (std::is_floating_point<T1>::value
                && std::is_floating_point<T2>::value) {
    using Common = std::common_type_t<T1, T2>;
    return static_cast<Common>(x) <= static_cast<Common>(y);
  }
  else {
    if constexpr (std::is_floating_point<T1>::value
                  && (std::is_same<T2, mpq_class>::value
                      || std::is_same<T2, mpz_class>::value)) {
      if (!std::isfinite(x)) {
        return x < 0;
      }
    }
    else if constexpr (std::is_floating_point<T2>::value
                       && (std::is_same<T1, mpq_class>::value
                           || std::is_same<T1, mpz_class>::value)) {
      if (!std::isfinite(y)) {
        return y > 0;
      }
    }
    else {
      // This type pair needs no floating/GMP special-value guard.
    }
    return x <= y;
  }
}
/*! \if Include_Implementation_Details
  \brief
  Tests scalar equality for an admitted safe type pairing.

  Native NaN compares unequal. A nonfinite floating value cannot equal a
  finite GMP integer or canonical rational, so reject it before GMP
  conversion. Otherwise compare using the supported native or exact mixed
  operation.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is equal to the second; \c false otherwise.
*/
template <typename T1, typename T2>
  requires Direct_Scalar_Comparison<T1, T2>
inline bool
eq(const T1& x, const T2& y) {
  if constexpr (std::is_floating_point<T1>::value
                && std::is_floating_point<T2>::value) {
    using Common = std::common_type_t<T1, T2>;
    return static_cast<Common>(x) == static_cast<Common>(y);
  }
  else {
    if constexpr (std::is_floating_point<T1>::value
                  && (std::is_same<T2, mpq_class>::value
                      || std::is_same<T2, mpz_class>::value)) {
      if (!std::isfinite(x)) {
        return false;
      }
    }
    else if constexpr (std::is_floating_point<T2>::value
                       && (std::is_same<T1, mpq_class>::value
                           || std::is_same<T1, mpz_class>::value)) {
      if (!std::isfinite(y)) {
        return false;
      }
    }
    else {
      // This type pair needs no floating/GMP special-value guard.
    }
    return x == y;
  }
}

/*!
  @satisfies PPL-SPEC-000575 Preserves exact signed/unsigned integer ordering. */
template <typename S, typename U>
  requires Mixed_Integer_Comparison<S, U>
inline bool
lt(const S& x, const U& y) {
  return (x < 0) || (static_cast<typename C_Integer<S>::other_type>(x) < y);
}

/*!
  @satisfies PPL-SPEC-000575 Preserves exact signed/unsigned integer ordering. */
template <typename U, typename S>
  requires Mixed_Integer_Comparison<S, U>
inline bool
lt(const U& x, const S& y) {
  return (y >= 0) && (x < static_cast<typename C_Integer<S>::other_type>(y));
}

/*!
  @satisfies PPL-SPEC-000575 Preserves exact signed/unsigned integer ordering. */
template <typename S, typename U>
  requires Mixed_Integer_Comparison<S, U>
inline bool
le(const S& x, const U& y) {
  return (x < 0) || (static_cast<typename C_Integer<S>::other_type>(x) <= y);
}

/*!
  @satisfies PPL-SPEC-000575 Preserves exact signed/unsigned integer ordering. */
template <typename U, typename S>
  requires Mixed_Integer_Comparison<S, U>
inline bool
le(const U& x, const S& y) {
  return (y >= 0) && (x <= static_cast<typename C_Integer<S>::other_type>(y));
}

/*!
  @satisfies PPL-SPEC-000575 Preserves exact signed/unsigned integer ordering. */
template <typename S, typename U>
  requires Mixed_Integer_Comparison<S, U>
inline bool
eq(const S& x, const U& y) {
  return (x >= 0) && (static_cast<typename C_Integer<S>::other_type>(x) == y);
}

/*!
  @satisfies PPL-SPEC-000575 Preserves exact signed/unsigned integer ordering. */
template <typename U, typename S>
  requires Mixed_Integer_Comparison<S, U>
inline bool
eq(const U& x, const S& y) {
  return (y >= 0) && (x == static_cast<typename C_Integer<S>::other_type>(y));
}

/*!
  @satisfies PPL-SPEC-000575 Preserves exact scalar mathematical ordering.
    @satisfies PPL-SPEC-000576 Preserves mixed finite floating/exact ordering.
    @satisfies PPL-SPEC-000920 Compares native special values without unsafe exact-type conversion. */
template <typename T1, typename T2>
  requires Converted_Scalar_Comparison<T1, T2>
inline bool
eq(const T1& x, const T2& y) {
  if constexpr (std::is_floating_point<T1>::value && C_Integer<T2>::value) {
    T1 rounded;
    assign_r(rounded, y, ROUND_UP);
    T2 back;
    // The checked conversion back guards integer range limits. It also
    // determines exactness without an FPU flag that an optimizer may lose
    // by reusing the same integer-to-floating conversion.
    const Result r = assign_r(back, rounded, ROUND_CHECK);
    return (r == V_EQ) && (back == y) && (x == rounded);
  }
  PPL_DIRTY_TEMP(T1, tmp);
  Result r = assign_r(tmp, y, ROUND_CHECK);
  // Safe type pairs use the direct comparisons above. Here a lossy
  // conversion may overflow, underflow or encounter a special value.
  // An unchecked conversion back can be undefined for integer targets;
  // retain the checked exactness result rather than assuming a universal
  // round-trip test for these remaining type pairs.
  PPL_ASSERT(r != V_LE && r != V_GE && r != V_LGE);
  return (r == V_EQ) && (x == tmp);
}

/*! \if Include_Implementation_Details
  \brief
  Tests strict ordering through an upward-converted comparison bound.

  Convert y into a temporary of x's type with ROUND_UP. A positive
  unrepresentable outcome lies above representable x; negative infinity and
  NaN do not. For a representable upper bound, x < tmp is decisive only for
  the returned equality/less-than relation classes. The conversion must
  retain its requested comparison precision.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the first operand is less than the second; \c false otherwise.
*/
template <typename T1, typename T2>
  requires Converted_Scalar_Comparison<T1, T2>
inline bool
lt(const T1& x, const T2& y) {
  PPL_DIRTY_TEMP(T1, tmp);
  Result r = assign_r(tmp, y, ROUND_UP);
  if (!result_representable(r)) {
    // Positive overflow or infinity is above every representable x.
    // Negative infinity and unordered NaN do not satisfy this comparison.
    return result_class(r) == VC_PLUS_INFINITY;
  }
  switch (result_relation(r)) {
  case VR_EQ:
  case VR_LT:
  case VR_LE:
    return x < tmp;
  default:
    return false;
  }
}

/*!
  @satisfies PPL-SPEC-000575 Preserves exact scalar mathematical ordering.
    @satisfies PPL-SPEC-000576 Preserves mixed finite floating/exact ordering.
    @satisfies PPL-SPEC-000920 Compares native special values without unsafe exact-type conversion. */
template <typename T1, typename T2>
  requires Converted_Scalar_Comparison<T1, T2>
inline bool
le(const T1& x, const T2& y) {
  if constexpr (std::is_floating_point<T1>::value && C_Integer<T2>::value) {
    T1 rounded;
    assign_r(rounded, y, ROUND_UP);
    // There is no representable floating value between y and its upward
    // rounding. A smaller x is therefore <= y; equality needs exactness.
    // NaN fails both ordered tests, without any conversion back.
    if (x < rounded) {
      return true;
    }
    if (x != rounded) {
      return false;
    }
    T2 back;
    const Result r = assign_r(back, rounded, ROUND_CHECK);
    return (r == V_EQ) && (back == y);
  }
  PPL_DIRTY_TEMP(T1, tmp);
  Result r = assign_r(tmp, y, (ROUND_UP | ROUND_STRICT_RELATION));
  // This needs the strict relation of the upward conversion, not just
  // equality of a round trip. Overflow and special values also require
  // checked handling. Keep the generic path until a particular type pair
  // has a proved, measured alternative; safe pairs already compare directly.
  PPL_ASSERT(r != V_LE && r != V_GE && r != V_LGE);
  if (!result_representable(r)) {
    return result_class(r) == VC_PLUS_INFINITY;
  }
  switch (result_relation(r)) {
  case VR_EQ:
    return x <= tmp;
  case VR_LT:
    return x < tmp;
  case VR_LE:
  case VR_GE:
  case VR_LGE:
    // See comment above.
    PPL_UNREACHABLE;
  default:
    return false;
  }
}

/*!
    @satisfies PPL-SPEC-000575
    @satisfies PPL-SPEC-000576
    @satisfies PPL-SPEC-000920
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
lt_p(const Type1& x, const Type2& y) {
  return lt(x, y);
}

/*!
    @satisfies PPL-SPEC-000575
    @satisfies PPL-SPEC-000576
    @satisfies PPL-SPEC-000920
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
le_p(const Type1& x, const Type2& y) {
  return le(x, y);
}

/*!
    @satisfies PPL-SPEC-000575
    @satisfies PPL-SPEC-000576
    @satisfies PPL-SPEC-000920
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline bool
eq_p(const Type1& x, const Type2& y) {
  return eq(x, y);
}

/*! \if Include_Implementation_Details
  \brief
  Returns the scalar comparison relation, with NaN unordered.

  Honor each operand policy's NaN classification first, returning VR_EMPTY
  for an unordered pair. Otherwise use both strict orderings to select
  VR_LT, VR_GT or VR_EQ. This is an arithmetic relation code, not an integer
  three-way comparison.

  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  The scalar comparison relation, with NaN unordered.
*/
template <typename Policy1, typename Policy2,
          typename Type1, typename Type2>
inline Result_Relation
cmp_generic(const Type1& x, const Type2& y) {
  if (is_nan<Policy1>(x) || is_nan<Policy2>(y)) {
    return VR_EMPTY;
  }
  if (lt(y, x)) {
    return VR_GT;
  }
  if (lt(x, y)) {
    return VR_LT;
  }
  return VR_EQ;
}

/*!
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
template <typename Policy1, typename Policy2, typename Type1, typename Type2>
struct cmp_function_struct {
  /*!
      @satisfies PPL-SPEC-000575
      @satisfies PPL-SPEC-000576
      @satisfies PPL-SPEC-000920
  */
  static inline Result_Relation
  function(const Type1& x, const Type2& y) {
    return cmp_generic<Policy1, Policy2>(x, y);
  }
};

/*!
    @satisfies PPL-SPEC-000324
    @satisfies PPL-SPEC-000844
    @satisfies PPL-SPEC-000845
*/
template <typename Policy, typename Type>
inline Result
assign_nan(Type& to, Result r) {
  (void) assign_special<Policy>(to, VC_NAN, ROUND_IGNORE);
  return r;
}

template <typename Policy, typename Type>
inline Result set_neg_overflow_int(Type& to, Rounding_Dir dir);
template <typename Policy, typename Type>
inline Result set_pos_overflow_int(Type& to, Rounding_Dir dir);
template <typename Policy, typename Type>
inline Result set_neg_overflow_float(Type& to, Rounding_Dir dir);
template <typename Policy, typename Type>
inline Result set_pos_overflow_float(Type& to, Rounding_Dir dir);

/*! \if Include_Implementation_Details
  \brief
  Converts a token using its exact value and the destination's range.

  Use pooled rational scratch so token precision is independent of
  Coefficient and native floating width. Check native magnitude before
  expanding powers. Apply the regular checked bounds to finite overflow
  and use rational conversion in the remaining finite cases. Infinity and
  NaN outcomes delegate to policy-selected special assignment. Return the numeric outcome without result-handler
  dispatch. A consumed token is not restored if destination conversion
  fails. Serialize shared scratch use in a non-thread-safe build.

  @satisfies PPL-SPEC-000527
  @satisfies PPL-SPEC-000528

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
template <typename Policy, typename Type>
inline Result
input_generic(Type& to, std::istream& is, Rounding_Dir dir) {
  PPL_DIRTY_TEMP(mpq_class, q);
  Result r;
  using Limits = std::numeric_limits<Type>;
  if constexpr (std::is_integral_v<Type>) {
    // The extra bit also covers the magnitude of a signed minimum.
    r = input_mpq(q, is, 0, Limits::digits + 1);
    if (r == V_GT_SUP) {
      return set_pos_overflow_int<Policy>(to, dir);
    }
    if (r == V_LT_INF) {
      return set_neg_overflow_int<Policy>(to, dir);
    }
  }
  else if constexpr (std::is_floating_point_v<Type>) {
    // Keep the entire finite/subnormal boundary region on the exact path.
    r = input_mpq(q, is, Limits::min_exponent - Limits::digits - 1,
                  Limits::max_exponent);
    if (r == V_GT_SUP) {
      return set_pos_overflow_float<Policy>(to, dir);
    }
    if (r == V_LT_INF) {
      return set_neg_overflow_float<Policy>(to, dir);
    }
  }
  else {
    r = input_mpq(q, is);
  }
  Result_Class c = result_class(r);
  switch (c) {
  case VC_MINUS_INFINITY:
  case VC_PLUS_INFINITY:
    return assign_special<Policy>(to, c, dir);
  case VC_NAN:
    return assign_nan<Policy>(to, r);
  default:
    break;
  }
  PPL_ASSERT(r == V_EQ);
  return assign<Policy, void>(to, q, dir);
}

} // namespace Checked

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CHECKED_INLINES_HH)
