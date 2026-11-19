/* Declarations for the C_Expr class and its subclasses.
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

#ifndef PPL_C_Expr_defs_hh
#define PPL_C_Expr_defs_hh 1

#include "Concrete_Expression_defs.hh"

namespace Parma_Polyhedra_Library {

struct C_Expr;

/* @verifies PPL-SPEC-000984 */
enum C_Expr_Kind {
  BOP,
  UOP,
  CAST,
  INT_CON,
  FP_CON,
  APPROX_REF
};

//! Toy class for testing analysis of floating point computations.
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
template <>
class Concrete_Expression<C_Expr> : public Concrete_Expression_Common<C_Expr> {
public:
  //! Builds a concrete expression of the given kind.
  /* @verifies PPL-SPEC-000984
     @verifies PPL-SPEC-000985 */
  Concrete_Expression(Concrete_Expression_Type type, C_Expr_Kind KIND);

  //! Returns the type of \* this.
  /* @verifies PPL-SPEC-000984
     @verifies PPL-SPEC-000985 */
  Concrete_Expression_Type type() const;

  //! Returns the kind of \* this.
  /* @verifies PPL-SPEC-000984
     @verifies PPL-SPEC-000985 */
  Concrete_Expression_Kind kind() const;

  //! The expression's type.
  Concrete_Expression_Type expr_type;

  //! The expression's kind.
  C_Expr_Kind expr_kind;
};

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
template <>
class Binary_Operator<C_Expr> : public Concrete_Expression<C_Expr>,
                                public Binary_Operator_Common<C_Expr> {
public:
  //! Constructor from operator, lhs and rhs.
  /* @verifies PPL-SPEC-000984 */
  Binary_Operator(Concrete_Expression_Type type,
                  Concrete_Expression_BOP binary_operator,
                  const Concrete_Expression<C_Expr>* left_hand_side,
                  const Concrete_Expression<C_Expr>* right_hand_side);

  //! Do-nothing destructor.
  /* @verifies PPL-SPEC-000984 */
  ~Binary_Operator();

  //! Returns the type of \p *this.
  /* @verifies PPL-SPEC-000984 */
  Concrete_Expression_Type type() const;

  //! Returns the binary operator of \p *this.
  /* @verifies PPL-SPEC-000984 */
  Concrete_Expression_BOP binary_operator() const;

  //! Returns the left-hand side of \p *this.
  /* @verifies PPL-SPEC-000984 */
  const Concrete_Expression<C_Expr>* left_hand_side() const;

  //! Returns the right-hand side of \p *this.
  /* @verifies PPL-SPEC-000984 */
  const Concrete_Expression<C_Expr>* right_hand_side() const;

  //! Constant identifying binary operator nodes.
  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  enum Kind {
    KIND = BOP
  };

  //! Constants encoding the different binary operators.
  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  enum Operation {
    ADD,
    SUB,
    MUL,
    DIV,
    REM,
    BAND,
    BOR,
    BXOR,
    LSHIFT,
    RSHIFT
  };

  //! The operator of \p *this.
  const Concrete_Expression_BOP bop;

  //! The left-hand side of \p *this.
  const Concrete_Expression<C_Expr>* lhs;

  //! The right-hand side of \p *this.
  const Concrete_Expression<C_Expr>* rhs;
};

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
template <>
class Unary_Operator<C_Expr> : public Concrete_Expression<C_Expr>,
                               public Unary_Operator_Common<C_Expr> {
public:
  //! Constructor from operator and argument.
  /* @verifies PPL-SPEC-000984 */
  Unary_Operator(Concrete_Expression_Type type,
                 Concrete_Expression_UOP unary_operator,
                 const Concrete_Expression<C_Expr>* argument);

  //! Do-nothing destructor.
  /* @verifies PPL-SPEC-000984 */
  ~Unary_Operator();

  //! Returns the type of \p *this.
  /* @verifies PPL-SPEC-000984 */
  Concrete_Expression_Type type() const;

  //! Returns the unary operator of \p *this.
  /* @verifies PPL-SPEC-000984 */
  Concrete_Expression_UOP unary_operator() const;

  //! Returns the argument of \p *this.
  /* @verifies PPL-SPEC-000984 */
  const Concrete_Expression<C_Expr>* argument() const;

  //! Constant identifying unary operator nodes.
  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  enum Kind {
    KIND = UOP
  };

  //! Constants encoding the different unary operators.
  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  enum Operation {
    UPLUS,
    UMINUS,
    BNOT
  };

  //! The operator of \p *this.
  const Concrete_Expression_UOP uop;

  //! The argument of \p *this.
  const Concrete_Expression<C_Expr>* arg;
};

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
template <>
class Cast_Operator<C_Expr>
  : public Concrete_Expression<C_Expr>,
    public Cast_Operator_Common<C_Expr> {
public:
  //! Constructor from cast type and argument.
  /* @verifies PPL-SPEC-000984 */
  Cast_Operator(Concrete_Expression_Type type,
                const Concrete_Expression<C_Expr>* ar);

  //! Do-nothing destructor.
  /* @verifies PPL-SPEC-000984 */
  ~Cast_Operator();

  //! Returns the type of \p *this.
  /* @verifies PPL-SPEC-000984 */
  Concrete_Expression_Type type() const;

  //! Returns the casted expression.
  /* @verifies PPL-SPEC-000984 */
  const Concrete_Expression<C_Expr>* argument() const;

  //! Constant identifying cast nodes.
  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  enum Kind { KIND = CAST };

  //! The casted expression.
  const Concrete_Expression<C_Expr>* arg;
};

/*!
  @verifies PPL-SPEC-000998
*/
template <>
class Integer_Constant<C_Expr>
  : public Concrete_Expression<C_Expr>,
    public Integer_Constant_Common<C_Expr> {
public:
  //! Constructor from type and value.
  /* @verifies PPL-SPEC-000984 */
  Integer_Constant(Concrete_Expression_Type type,
                   const Integer_Interval& val);

  //! Do-nothing destructor.
  /* @verifies PPL-SPEC-000984 */
  ~Integer_Constant();

  //! Returns the type of \p *this.
  /* @verifies PPL-SPEC-000984 */
  Concrete_Expression_Type type() const;

  //! Constant identifying integer constant nodes.
  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  enum Kind { KIND = INT_CON };

  //! An interval in which the value of the constant falls.
  Integer_Interval value;
};

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
*/
template <>
class Floating_Point_Constant<C_Expr>
  : public Concrete_Expression<C_Expr>,
    public Floating_Point_Constant_Common<C_Expr> {
public:
  //! Constructor from value.
  /* @verifies PPL-SPEC-000984 */
  Floating_Point_Constant(const char* value_string,
                          unsigned int string_size);

  //! Do-nothing destructor.
  /* @verifies PPL-SPEC-000984 */
  ~Floating_Point_Constant();

  //! Returns the type of \p *this.
  /* @verifies PPL-SPEC-000984 */
  Concrete_Expression_Type type() const;

  //! Constant identifying floating constant nodes.
  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  enum Kind { KIND = FP_CON };

  //! The floating point constant as written.
  char* value;
};

// The use of Integer_Interval here is for simplicity only.
/*!
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
template <>
class Approximable_Reference<C_Expr>
  : public Concrete_Expression<C_Expr>,
    public Approximable_Reference_Common<C_Expr> {
public:
  //! Builds a reference to the entity having the given index.
  /* @verifies PPL-SPEC-000984 */
  Approximable_Reference(Concrete_Expression_Type type,
                         const Integer_Interval& val,
                         dimension_type index);

  //! Do-nothing destructor.
  /* @verifies PPL-SPEC-000984 */
  ~Approximable_Reference();

  //! Returns the type of \p *this.
  /* @verifies PPL-SPEC-000984 */
  Concrete_Expression_Type type() const;

  //! Constant identifying approximable reference nodes.
  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  enum Kind { KIND = APPROX_REF };

  //! An interval in which the referenced entity's value falls.
  Integer_Interval value;

  //! The set of possible indexes for the referenced entity.
  std::set<dimension_type> dimensions;
};

} // namespace Parma_Polyhedra_Library

#include "C_Expr_inlines.hh"
//#include "C_Expr_templates.hh"

#endif // !defined(PPL_C_Expr_defs_hh)
