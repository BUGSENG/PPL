/* Declarations of some math utility functions.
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

#ifndef PPL_MATH_UTILITIES_DEFS_HH
#define PPL_MATH_UTILITIES_DEFS_HH 1

#include "Coefficient_types.hh"
#include "Checked_Number_defs.hh"
#include <gmpxx.h>
#include <type_traits>

namespace Parma_Polyhedra_Library {

/*! \if Include_Implementation_Details
  \brief
  Extracts the exact canonical rational components of a finite scalar.

  Interpret a native floating value as its exact binary rational. Copy the
  source value before assigning the numerator, then the positive
  denominator. Outputs must be distinct, with representable components in
  the configured coefficient profile. One may alias a whole integral source,
  but neither may alias a rational component subobject. A denominator-
  assignment failure may follow a completed numerator assignment.

  @satisfies PPL-SPEC-000098
  @satisfies PPL-SPEC-000919

  \endif

  \param from
  The source value to convert or copy.
  \param numer
  The numerator of the rational value.
  \param denom
  The denominator of the rational value.
*/
template <Native_Or_Checked_Number T>
void
numer_denom(const T& from, Coefficient& numer, Coefficient& denom);

/*! \if Include_Implementation_Details
  \brief
  Converts the exact ratio x/y upward into to.

  Require finite coefficients and nonzero y. Form the exact rational ratio
  before the destination conversion, admitting destination/source overlap
  when types permit. Return void without exposing Result codes or
  dispatching the destination policy handler; callers requiring a
  represented answer must satisfy its range conditions. Use serialized
  pooled scratch in a non-thread-safe build.

  @satisfies PPL-SPEC-000918

  \endif

  \param to
  The destination value, updated by the operation.
  \param x
  The coefficient operand.
  \param y
  The coefficient operand.
*/
template <Native_Or_Checked_Number T>
void
div_round_up(T& to, Coefficient_traits::const_reference x,
             Coefficient_traits::const_reference y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Assigns to \p x the minimum between \p x and \p y.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000059 Assigns the smaller integral coefficient.
    @satisfies PPL-SPEC-000913 Selects the finite minimum with receiver-preserving ties. */
template <typename N>
void
min_assign(N& x, const N& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Assigns to \p x the maximum between \p x and \p y.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000059 Assigns the larger integral coefficient.
    @satisfies PPL-SPEC-000913 Selects the finite maximum with receiver-preserving ties. */
template <typename N>
void
max_assign(N& x, const N& y);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Returns <CODE>true</CODE> if and only if \p x is an even number.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000059 Tests integral coefficient parity.
    @satisfies PPL-SPEC-000914 Tests finite scalar membership in the even integers. */
template <Native_Or_Checked_Number T>
bool
is_even(const T& x);

/*! \if Include_Implementation_Details
  \brief
  Tests finite mathematical additive inverses without overflowing negation.

  Bounded signed minima are admitted: negate only a nonnegative operand,
  selecting its opposite by sign. Unsigned operands can be additive inverses
  only when both are zero. Other supported scalar/policy combinations
  delegate to exact checked negation and comparison. Do not interpret a
  reserved special payload as a finite operand.

  @satisfies PPL-SPEC-000059
  @satisfies PPL-SPEC-000914

  \endif

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the value is additive inverse; \c false otherwise.
*/
template <Native_Or_Checked_Number T>
bool
is_additive_inverse(const T& x, const T& y);

/*! \if Include_Implementation_Details
  \brief
  Divides a nonzero coefficient pair by its positive gcd.

  Require finite x and y, not both zero, with representable nonnegative gcd
  and exact quotients. Preserve signs and reduce the pair to relatively
  prime magnitudes. Outputs must be distinct; n_x may alias x and n_y may
  alias y, with other overlap excluded.

  @satisfies PPL-SPEC-000058

  \endif

  \param x
  The coefficient operand.
  \param y
  The coefficient operand.
  \param n_x
  The number of dimensions of the first operand.
  \param n_y
  The number of dimensions of the second operand.
*/
void
normalize2(Coefficient_traits::const_reference x,
           Coefficient_traits::const_reference y,
           Coefficient& n_x, Coefficient& n_y);

/*! \if Include_Implementation_Details
  \brief
  Tests positive-denominator reduced form without changing x.

  Reject a nonpositive denominator, then canonicalize an independent copy
  and compare denominators. With a positive denominator, reduction changes
  it exactly when numerator and denominator share a nontrivial gcd.

  @satisfies PPL-SPEC-000098

  \endif

  \param x
  The rational operand.
  \return
  \c true if the value is canonical; \c false otherwise.
*/
bool
is_canonical(const mpq_class& x);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Returns a mask for the lowest \p n bits,
#endif
/*!
  @satisfies PPL-SPEC-000915 Constructs the admitted nonnegative low-bit mask. */
template <typename T>
T
low_bits_mask(unsigned n);

} // namespace Parma_Polyhedra_Library

#include "math_utilities_inlines.hh"

#endif // !defined(PPL_MATH_UTILITIES_DEFS_HH)
