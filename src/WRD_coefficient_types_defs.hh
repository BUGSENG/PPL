/* Coefficient types of weakly-relational domains: declarations.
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

#ifndef PPL_WRD_COEFFICIENT_TYPES_DEFS_HH
#define PPL_WRD_COEFFICIENT_TYPES_DEFS_HH 1

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface
    \brief
  The production policy for checked numbers used in weakly-relational
  domains.
 */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-001641 */
struct WRD_Extended_Number_Policy {
  //! Check for overflowed result.
  static constexpr bool check_overflow = true;

  //! Do not check for attempts to add infinities with different sign.
  static constexpr bool check_inf_add_inf = false;

  //! Do not check for attempts to subtract infinities with same sign.
  static constexpr bool check_inf_sub_inf = false;

  //! Do not check for attempts to multiply infinities by zero.
  static constexpr bool check_inf_mul_zero = false;

  //! Do not check for attempts to divide by zero.
  static constexpr bool check_div_zero = false;

  //! Do not check for attempts to divide infinities.
  static constexpr bool check_inf_div_inf = false;

  //! Do not check for attempts to compute remainder of infinities.
  static constexpr bool check_inf_mod = false;

  //! Do not check for attempts to take the square root of a negative number.
  static constexpr bool check_sqrt_neg = false;

  //! Handle not-a-number special value.
  static constexpr bool has_nan = true;

  //! Handle infinity special values.
  static constexpr bool has_infinity = true;

  // `convertible' is intentionally not defined: the compile time
  // error on conversions is the expected behavior.

  //! Honor requests to check for FPU inexact results.
  static constexpr bool check_fpu_inexact = true;

  //! Do not make extra checks to detect FPU NaN results.
  static constexpr bool check_fpu_nan_result = false;

  // ROUND_DEFAULT_CONSTRUCTOR is intentionally not defined.
  // ROUND_DEFAULT_OPERATOR is intentionally not defined.
  // ROUND_DEFAULT_FUNCTION is intentionally not defined.
  // ROUND_DEFAULT_INPUT is intentionally not defined.
  // ROUND_DEFAULT_OUTPUT is intentionally not defined.

  /*! \brief
    Handles \p r: called by constructors, operators and functions that
    do not return a Result value.

    If the result has class \c VC_NAN, forwards it to
    \c throw_result_exception(). Normal and infinity results are accepted.
    Functions returning a Result leave policy handling to the caller.
  */
  static void handle_result(Result r);
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface
    \brief
  The debugging policy for checked numbers used in weakly-relational
  domains.
 */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-001641 */
struct Debug_WRD_Extended_Number_Policy {
  //! Check for overflowed result.
  static constexpr bool check_overflow = true;

  //! Check for attempts to add infinities with different sign.
  static constexpr bool check_inf_add_inf = true;

  //! Check for attempts to subtract infinities with same sign.
  static constexpr bool check_inf_sub_inf = true;

  //! Check for attempts to multiply infinities by zero.
  static constexpr bool check_inf_mul_zero = true;

  //! Check for attempts to divide by zero.
  static constexpr bool check_div_zero = true;

  //! Check for attempts to divide infinities.
  static constexpr bool check_inf_div_inf = true;

  //! Check for attempts to compute remainder of infinities.
  static constexpr bool check_inf_mod = true;

  //! Checks for attempts to take the square root of a negative number.
  static constexpr bool check_sqrt_neg = true;

  //! Handle not-a-number special value.
  static constexpr bool has_nan = true;

  //! Handle infinity special values.
  static constexpr bool has_infinity = true;

  // `convertible' is intentionally not defined: the compile time
  // error on conversions is the expected behavior.

  //! Honor requests to check for FPU inexact results.
  static constexpr bool check_fpu_inexact = true;

  //! Make extra checks to detect FPU NaN results.
  static constexpr bool check_fpu_nan_result = true;

  // ROUND_DEFAULT_CONSTRUCTOR is intentionally not defined.
  // ROUND_DEFAULT_OPERATOR is intentionally not defined.
  // ROUND_DEFAULT_FUNCTION is intentionally not defined.
  // ROUND_DEFAULT_INPUT is intentionally not defined.
  // ROUND_DEFAULT_OUTPUT is intentionally not defined.

  /*! \brief
    Handles \p r: called by constructors, operators and functions that
    do not return a Result value.

    If the result has class \c VC_NAN, forwards it to
    \c throw_result_exception(). Normal and infinity results are accepted.
    Functions returning a Result leave policy handling to the caller.
  */
  static void handle_result(Result r);
};

} // namespace Parma_Polyhedra_Library

#include "WRD_coefficient_types_inlines.hh"

#endif // !defined(PPL_WRD_COEFFICIENT_TYPES_DEFS_HH)
