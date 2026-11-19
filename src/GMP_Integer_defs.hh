/* GMP_Integer class declaration.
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

#ifndef PPL_GMP_INTEGER_DEFS_HH
#define PPL_GMP_INTEGER_DEFS_HH 1

#include "GMP_Integer_types.hh"
#include "globals_types.hh"
#include <cstddef>

namespace Parma_Polyhedra_Library {

//! \name Accessor Functions
//@{

//! Returns a const reference to the underlying integer value.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000051 Exposes the underlying integral coefficient storage.

  \param x
  The first input value.
  \return
  A const reference to the underlying integer value.
*/
const mpz_class& raw_value(const GMP_Integer& x);

//! Returns a reference to the underlying integer value.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000051 Exposes the underlying integral coefficient storage.

  \param x
  The first input value.
  \return
  A reference to the underlying integer value.
*/
mpz_class& raw_value(GMP_Integer& x);

//@} // Accessor Functions

//! \name Arithmetic Operators
//@{

//! Assigns to \p x its negation.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000052 Assigns the mathematical integer negation.

  \param x
  The first input value.
*/
void neg_assign(GMP_Integer& x);

//! Assigns to \p x the negation of \p y.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000052 Assigns the mathematical integer negation.

  \param x
  The first input value.
  \param y
  The other input value.
*/
void neg_assign(GMP_Integer& x, const GMP_Integer& y);

//! Assigns to \p x its absolute value.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000052 Assigns the mathematical integer absolute value.

  \param x
  The first input value.
*/
void abs_assign(GMP_Integer& x);

//! Assigns to \p x the absolute value of \p y.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000052 Assigns the mathematical integer absolute value.

  \param x
  The first input value.
  \param y
  The other input value.
*/
void abs_assign(GMP_Integer& x, const GMP_Integer& y);

//! Assigns to \p x the remainder of the division of \p y by \p z.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000053 Assigns the truncated-division remainder.

  \param x
  The first input value.
  \param y
  The other input value.
  \param z
  The third input value.
*/
void rem_assign(GMP_Integer& x,
                const GMP_Integer& y, const GMP_Integer& z);

//! Assigns to \p x the greatest common divisor of \p y and \p z.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000054 Assigns the nonnegative integral greatest common divisor.

  \param x
  The first input value.
  \param y
  The other input value.
  \param z
  The third input value.
*/
void gcd_assign(GMP_Integer& x,
                const GMP_Integer& y, const GMP_Integer& z);

//! Extended GCD.
/*! \ingroup PPL_CXX_interface
  Assigns to \p x the greatest common divisor of \p y and \p z, and to
  \p s and \p t the values such that \p y * \p s + \p z * \p t = \p x.
  @satisfies PPL-SPEC-000055 Assigns the greatest common divisor and Bezout coefficients.

  \param x
  The first input value.
  \param s
  Receives the Bezout coefficient of the first operand.
  \param t
  Receives the Bezout coefficient of the second operand.
  \param y
  The other input value.
  \param z
  The third input value.
*/
void gcdext_assign(GMP_Integer& x, GMP_Integer& s, GMP_Integer& t,
                   const GMP_Integer& y, const GMP_Integer& z);

//! Assigns to \p x the least common multiple of \p y and \p z.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000054 Assigns the nonnegative integral least common multiple.

  \param x
  The first input value.
  \param y
  The other input value.
  \param z
  The third input value.
*/
void lcm_assign(GMP_Integer& x,
                const GMP_Integer& y, const GMP_Integer& z);

//! Assigns to \p x the value <CODE>x + y * z</CODE>.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000056 Adds an integral product to the entry destination value.

  \param x
  The first input value.
  \param y
  The other input value.
  \param z
  The third input value.
*/
void add_mul_assign(GMP_Integer& x,
                    const GMP_Integer& y, const GMP_Integer& z);

//! Assigns to \p x the value <CODE>x - y * z</CODE>.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000056 Subtracts an integral product from the entry destination value.

  \param x
  The first input value.
  \param y
  The other input value.
  \param z
  The third input value.
*/
void sub_mul_assign(GMP_Integer& x,
                    const GMP_Integer& y, const GMP_Integer& z);

//! Assigns to \p x the value \f$ y \cdot 2^\mathtt{exp} \f$.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000048 Multiplies an integer coefficient by a power of two.

  \param x
  The first input value.
  \param y
  The other input value.
  \param exp
  The exponent of the power of two.
*/
void mul_2exp_assign(GMP_Integer& x, const GMP_Integer& y, unsigned int exp);

//! Assigns to \p x the integer quotient of \f$ y / 2^\mathtt{exp} \f$,
//! truncated toward zero.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000048 Divides an integer coefficient by a power of two with truncation toward zero.

  \param x
  The first input value.
  \param y
  The other input value.
  \param exp
  The exponent of the power of two.
*/
void div_2exp_assign(GMP_Integer& x, const GMP_Integer& y, unsigned int exp);

/*! \brief
  If \p z divides \p y, assigns to \p x the quotient of the integer
  division of \p y and \p z.

  \ingroup PPL_CXX_interface
  The behavior is undefined if \p z does not divide \p y.
  @satisfies PPL-SPEC-000053 Assigns the exact integral quotient.

  \param x
  The first input value.
  \param y
  The other input value.
  \param z
  The third input value.
*/
void exact_div_assign(GMP_Integer& x,
                      const GMP_Integer& y, const GMP_Integer& z);

//! Assigns to \p x the floor of the square root of nonnegative \p y.
/*! \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000057 Assigns the nonnegative floor square root.

  \param x
  The first input value.
  \param y
  The other input value.
*/
void sqrt_assign(GMP_Integer& x, const GMP_Integer& y);

/*! \brief
  Returns a negative, zero or positive value depending on whether
  \p x is lower than, equal to or greater than \p y, respectively.

  \ingroup PPL_CXX_interface
  @satisfies PPL-SPEC-000051 Compares finite integral coefficient values.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  A negative, zero or positive value depending on whether \p x is lower
  than, equal to or greater than \p y, respectively.
*/
int cmp(const GMP_Integer& x, const GMP_Integer& y);

//@} // Arithmetic Operators

} // namespace Parma_Polyhedra_Library

#include "GMP_Integer_inlines.hh"

#endif // !defined(PPL_GMP_INTEGER_DEFS_HH)
