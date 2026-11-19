/* Concrete_Expression class declaration.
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

#ifndef PPL_CONCRETE_EXPRESSION_DEFS_HH
#define PPL_CONCRETE_EXPRESSION_DEFS_HH 1

#include "Concrete_Expression_types.hh"
#include "globals_defs.hh"
#include "Interval_defs.hh"

namespace Parma_Polyhedra_Library {

/*! The type of a concrete expression.
  @satisfies PPL-SPEC-000981
  @satisfies PPL-SPEC-000982
  @satisfies PPL-SPEC-000983
*/
class Concrete_Expression_Type {
public:
  /*!
    @satisfies PPL-SPEC-000981
    \brief
    Returns the bounded integer type corresponding to \p width,
    \p representation and \p overflow.

    \param width
    The bit width of the integer representation.
    \param representation
    The sparse or dense storage representation.
    \param overflow
    The overflow semantics to use for bounded integers.
    \return
    The bounded integer type corresponding to \p width, \p representation
    and \p overflow.
  */
  static Concrete_Expression_Type
  bounded_integer(Bounded_Integer_Type_Width width,
                  Bounded_Integer_Type_Representation representation,
                  Bounded_Integer_Type_Overflow overflow);

  /*!
    @satisfies PPL-SPEC-000982
    \brief
    Returns the floating point type corresponding to \p format.

    \param format
    The native floating-point format to model.
    \return
    The floating point type corresponding to \p format.
  */
  static Concrete_Expression_Type
  floating_point(Floating_Point_Format format);

  /*!
    @satisfies PPL-SPEC-000981
    \brief
    Returns <CODE>true</CODE> if and only if \p *this is a bounded
    integer type.

    \return
    <CODE>true</CODE> if and only if \p *this is a bounded integer type.
  */
  bool is_bounded_integer() const;

  /*!
    @satisfies PPL-SPEC-000982
    \brief
    Returns <CODE>true</CODE> if and only if \p *this is a floating
    point type.

    \return
    <CODE>true</CODE> if and only if \p *this is a floating point type.
  */
  bool is_floating_point() const;

  /*!
    @satisfies PPL-SPEC-000981
    \brief
    Returns the width in bits of the bounded integer type encoded by
    \p *this.

    The behavior is undefined if \p *this does not encode a bounded
    integer type.

    \return
    The width in bits of the bounded integer type encoded by \p *this.
  */
  Bounded_Integer_Type_Width bounded_integer_type_width() const;

  /*!
    @satisfies PPL-SPEC-000981
    \brief
    Returns the representation of the bounded integer type encoded by
    \p *this.

    The behavior is undefined if \p *this does not encode a bounded
    integer type.

    \return
    The representation of the bounded integer type encoded by \p *this.
  */
  Bounded_Integer_Type_Representation
  bounded_integer_type_representation() const;

  /*!
    @satisfies PPL-SPEC-000981
    \brief
    Returns the overflow behavior of the bounded integer type encoded by
    \p *this.

    The behavior is undefined if \p *this does not encode a bounded
    integer type.

    \return
    The overflow behavior of the bounded integer type encoded by \p *this.
  */
  Bounded_Integer_Type_Overflow
  bounded_integer_type_overflow() const;

  /*!
    @satisfies PPL-SPEC-000982
    \brief
    Returns the format of the floating point type encoded by \p *this.

    The behavior is undefined if \p *this does not encode a floating
    point type.

    \return
    The format of the floating point type encoded by \p *this.
  */
  Floating_Point_Format floating_point_format() const;

  /*! \brief
    Checks active modeled attributes and the canonical inactive-field
    encoding.

    Accept named bounded widths, representations and overflow modes or named
    floating formats. Inactive fields must match their deterministic factory
    defaults. This checks metadata, not availability of host arithmetic or
    support by every numerical analysis. Diagnostic values must still be
    within their enumeration's C++ value range.

    @satisfies PPL-SPEC-000983

    \return
    \c true if the checked representation invariants hold; \c false
    otherwise.
  */
  bool OK() const;

private:
  //! Total number of bits assigned to the modeled type attributes.
  static constexpr unsigned int type_encoding_bits = 32;
  //! Bits assigned to a floating-point format identifier.
  static constexpr unsigned int floating_point_format_bits = 4;
  //! Bits remaining after the integer flag, representation, overflow and format.
  static constexpr unsigned int bounded_integer_width_bits
    = type_encoding_bits - 1 - 2 - 2 - floating_point_format_bits;

  /*!
    \brief A 32-bit word encoding the type.

    @satisfies PPL-SPEC-000981
    @satisfies PPL-SPEC-000982
    @satisfies PPL-SPEC-000983
  */
  struct Implementation {
    unsigned int bounded_integer:1 = 0U;
    unsigned int bounded_integer_type_width:bounded_integer_width_bits = 0U;
    unsigned int bounded_integer_type_representation:2 = 0U;
    unsigned int bounded_integer_type_overflow:2 = 0U;
    unsigned int floating_point_format:floating_point_format_bits = 0U;
  };

  //! Constructor from \p implementation.
  /* @satisfies PPL-SPEC-000981
     @satisfies PPL-SPEC-000982 */
  Concrete_Expression_Type(Implementation implementation);

  //! The encoding of \p *this.
  Implementation impl;
};

/*! \brief
  @satisfies PPL-SPEC-000984 Base class for all concrete expressions.
*/
template <typename Target>
class Concrete_Expression_Common {
public:
  //! Returns the type of \* this.
  /* @satisfies PPL-SPEC-000984 */
  Concrete_Expression_Type type() const;

  //! Returns the kind of \* this.
  /* @satisfies PPL-SPEC-000984 */
  Concrete_Expression_Kind kind() const;

  /*! \brief
    @satisfies PPL-SPEC-000985 Tests if \p *this has the same kind as
    <CODE>Derived\<Target\></CODE>.
  */
  template <template <typename T> class Derived>
  bool is() const;

  /*!
    @satisfies PPL-SPEC-000985
    \brief
    Returns a pointer to \p *this converted to type
    <CODE>Derived\<Target\>*</CODE>.
  */
  template <template <typename T> class Derived>
  Derived<Target>* as();

  /*!
    @satisfies PPL-SPEC-000985
    \brief
    Returns a pointer to \p *this converted to type
    <CODE>const Derived\<Target\>*</CODE>.
  */
  template <template <typename T> class Derived>
  const Derived<Target>* as() const;

};

/*! \brief
  @satisfies PPL-SPEC-000984 Base class for binary operator applied to two
  concrete expressions.
*/
template <typename Target>
class Binary_Operator_Common {
public:
  //! Returns a constant identifying the operator of \p *this.
  /*!
    \return
    A constant identifying the operator of \p *this.
  */
  /* @satisfies PPL-SPEC-000984
     @satisfies PPL-SPEC-000985 */
  Concrete_Expression_BOP binary_operator() const;

  //! Returns the left-hand side of \p *this.
  /*!
    \return
    The left-hand side of \p *this.
  */
  /* @satisfies PPL-SPEC-000984
     @satisfies PPL-SPEC-000985 */
  const Concrete_Expression<Target>* left_hand_side() const;

  //! Returns the right-hand side of \p *this.
  /*!
    \return
    The right-hand side of \p *this.
  */
  /* @satisfies PPL-SPEC-000984
     @satisfies PPL-SPEC-000985 */
  const Concrete_Expression<Target>* right_hand_side() const;
};

/*! \brief
  @satisfies PPL-SPEC-000984 Base class for unary operator applied to one
  concrete expression.
*/
template <typename Target>
class Unary_Operator_Common {
public:
  //! Returns a constant identifying the operator of \p *this.
  /*!
    \return
    A constant identifying the operator of \p *this.
  */
  /* @satisfies PPL-SPEC-000984
     @satisfies PPL-SPEC-000985 */
  Concrete_Expression_UOP unary_operator() const;

  //! Returns the argument \p *this.
  /*!
    \return
    The argument \p *this.
  */
  /* @satisfies PPL-SPEC-000984
     @satisfies PPL-SPEC-000985 */
  const Concrete_Expression<Target>* argument() const;
};

/*! \brief
  @satisfies PPL-SPEC-000984 Base class for cast operator concrete
  expressions.
*/
template <typename Target>
class Cast_Operator_Common {
  //! Returns the casted expression.
  /* @satisfies PPL-SPEC-000984
     @satisfies PPL-SPEC-000985 */
  const Concrete_Expression<Target>* argument() const;
};

/*! \brief
  @satisfies PPL-SPEC-000984 Base class for integer constant concrete
  expressions.
*/
template <typename Target>
class Integer_Constant_Common {
};

/*! \brief
  @satisfies PPL-SPEC-000984 Base class for floating-point constant concrete
  expression.
*/
template <typename Target>
class Floating_Point_Constant_Common {
};

/*! \brief
  @satisfies PPL-SPEC-000984 Base class for references to some approximable.
*/
template <typename Target>
class Approximable_Reference_Common {
};

} // namespace Parma_Polyhedra_Library

#include "Concrete_Expression_inlines.hh"

#endif // !defined(PPL_CONCRETE_EXPRESSION_DEFS_HH)
