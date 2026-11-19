/* Concrete-expression target adapters for interface contract tests.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#ifndef PPL_TEST_EXPRESSION_PROTOCOL_FIXTURE_HH
#define PPL_TEST_EXPRESSION_PROTOCOL_FIXTURE_HH 1

#ifndef PPL_TEST_EXPRESSION_PUBLIC_HEADER
#include "Concrete_Expression_defs.hh"
#include "Rational_Interval.hh"
#include "Float_defs.hh"
#endif
#include <set>

namespace PPL_Test_Expression {

struct Target;
}

namespace Parma_Polyhedra_Library {

/*!
  @verifies PPL-SPEC-000987
*/
template <>
class Concrete_Expression<PPL_Test_Expression::Target>
  : public Concrete_Expression_Common<PPL_Test_Expression::Target> {
  Concrete_Expression_Type expression_type;
  Concrete_Expression_Kind expression_kind;

public:
  /*! \brief
    Store the expression classifications used by the protocol fixture.

    \param type
    Concrete expression type.

    \param kind
    Concrete expression kind.

    @verifies PPL-SPEC-000987
  */
  Concrete_Expression(Concrete_Expression_Type type,
                      Concrete_Expression_Kind kind)
    : expression_type(type), expression_kind(kind) {
  }

  /*!
    \brief Expose the independently selected expression classification tags.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000984
  */
  Concrete_Expression_Type
  type() const {
    return expression_type;
  }

  /*!
    \brief Expose the independently selected expression classification tags.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000984
  */
  Concrete_Expression_Kind
  kind() const {
    return expression_kind;
  }
};

/*!
  \brief Binary concrete-expression protocol fixture with independent
    operator tags.
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
*/
template <>
class Binary_Operator<PPL_Test_Expression::Target>
  : public Concrete_Expression<PPL_Test_Expression::Target>,
    public Binary_Operator_Common<PPL_Test_Expression::Target> {
  Concrete_Expression_BOP operation;
  const Concrete_Expression* left;
  const Concrete_Expression* right;

public:
  /*!
    \brief Binary concrete-expression protocol fixture with independent
      operator tags.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  enum {
    KIND = 11,
    ADD = 17,
    SUB = 31,
    MUL = 43,
    DIV = 59,
    REM = 61,
    BAND = 73,
    BOR = 79,
    BXOR = 83,
    LSHIFT = 97,
    RSHIFT = 101
  };

  /*!
    \brief Binary concrete-expression protocol fixture with independent
      operator tags.
    \param type Selected expression, scalar or protocol classification.
    \param op Selected arithmetic or structural operation.
    \param a First exact input of the independent arithmetic model.
    \param b Second exact input of the independent arithmetic model.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  Binary_Operator(Concrete_Expression_Type type, Concrete_Expression_BOP op,
                  const Concrete_Expression* a, const Concrete_Expression* b)
    : Concrete_Expression(type, KIND), operation(op), left(a), right(b) {
  }

  /*!
    \brief Binary concrete-expression protocol fixture with independent
      operator tags.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  Concrete_Expression_BOP
  binary_operator() const {
    return operation;
  }

  /*!
    \brief Binary concrete-expression protocol fixture with independent
      operator tags.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  const Concrete_Expression*
  left_hand_side() const {
    return left;
  }

  /*!
    \brief Binary concrete-expression protocol fixture with independent
      operator tags.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  const Concrete_Expression*
  right_hand_side() const {
    return right;
  }
};

/*!
  \brief Unary concrete-expression protocol fixture with explicit operand
    identity.
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
*/
template <>
class Unary_Operator<PPL_Test_Expression::Target>
  : public Concrete_Expression<PPL_Test_Expression::Target>,
    public Unary_Operator_Common<PPL_Test_Expression::Target> {
  Concrete_Expression_UOP operation;
  const Concrete_Expression* operand;

public:
  /*!
    \brief Unary concrete-expression protocol fixture with explicit operand
      identity.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  enum {
    KIND = 23,
    UPLUS = 5,
    UMINUS = 9,
    BNOT = 27
  };

  /*!
    \brief Unary concrete-expression protocol fixture with explicit operand
      identity.
    \param type Selected expression, scalar or protocol classification.
    \param op Selected arithmetic or structural operation.
    \param value Input value inspected or supplied by this control.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  Unary_Operator(Concrete_Expression_Type type, Concrete_Expression_UOP op,
                 const Concrete_Expression* value)
    : Concrete_Expression(type, KIND), operation(op), operand(value) {
  }

  /*!
    \brief Unary concrete-expression protocol fixture with explicit operand
      identity.
    \return Value or reference-model result used by the selected control.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  Concrete_Expression_UOP
  unary_operator() const {
    return operation;
  }

  /*!
    \brief Unary concrete-expression protocol fixture with explicit operand
      identity.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  const Concrete_Expression*
  argument() const {
    return operand;
  }
};

/*!
  \brief Cast-expression protocol fixture with an explicit borrowed argument.
  @verifies PPL-SPEC-000984
  @verifies PPL-SPEC-000985
*/
template <>
class Cast_Operator<PPL_Test_Expression::Target>
  : public Concrete_Expression<PPL_Test_Expression::Target>,
    public Cast_Operator_Common<PPL_Test_Expression::Target> {
  const Concrete_Expression* operand;

public:
  /*!
    \brief Cast-expression protocol fixture with an explicit borrowed
      argument.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  enum {
    KIND = 37
  };

  /*!
    \brief Cast-expression protocol fixture with an explicit borrowed
      argument.
    \param type Selected expression, scalar or protocol classification.
    \param value Input value inspected or supplied by this control.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  Cast_Operator(Concrete_Expression_Type type,
                const Concrete_Expression* value)
    : Concrete_Expression(type, KIND), operand(value) {
  }

  /*!
    \brief Cast-expression protocol fixture with an explicit borrowed
      argument.
    \return Borrowed position, value or control object selected by this
      fixture.
    @verifies PPL-SPEC-000984
    @verifies PPL-SPEC-000985
  */
  const Concrete_Expression*
  argument() const {
    return operand;
  }
};

/*!
  @verifies PPL-SPEC-000986
*/
template <>
class Integer_Constant<PPL_Test_Expression::Target>
  : public Concrete_Expression<PPL_Test_Expression::Target>,
    public Integer_Constant_Common<PPL_Test_Expression::Target> {
public:
  /*!
    \brief Constant-expression kind tags used by oracle value controls.
    @verifies PPL-SPEC-000986
  */
  enum {
    KIND = 41
  };

  mpz_class value;

  /*! \brief
    Construct an integer-constant protocol fixture.

    \param type
    Concrete expression type.

    \param number
    Integer value copied into the fixture.

    @verifies PPL-SPEC-000986
  */
  Integer_Constant(Concrete_Expression_Type type, const mpz_class& number)
    : Concrete_Expression(type, KIND), value(number) {
  }
};

/*!
  @verifies PPL-SPEC-000986
*/
template <>
class Floating_Point_Constant<PPL_Test_Expression::Target>
  : public Concrete_Expression<PPL_Test_Expression::Target>,
    public Floating_Point_Constant_Common<PPL_Test_Expression::Target> {
public:
  /*!
    \brief Constant-expression kind tags used by oracle value controls.
    @verifies PPL-SPEC-000986
  */
  enum {
    KIND = 53
  };

  Rational_Interval value;

  /*! \brief
    Construct a floating-constant protocol fixture.

    \param type
    Concrete expression type.

    \param number
    Rational interval copied into the fixture.

    @verifies PPL-SPEC-000986
  */
  Floating_Point_Constant(Concrete_Expression_Type type,
                          const Rational_Interval& number)
    : Concrete_Expression(type, KIND), value(number) {
  }
};

/*!
  @verifies PPL-SPEC-000987
*/
template <>
class Approximable_Reference<PPL_Test_Expression::Target>
  : public Concrete_Expression<PPL_Test_Expression::Target>,
    public Approximable_Reference_Common<PPL_Test_Expression::Target> {
public:
  /*!
    \brief Reference-expression tag for oracle coordinate association
      controls.
    @verifies PPL-SPEC-000987
  */
  enum {
    KIND = 67
  };

  std::set<dimension_type> dimensions;

  /*!
    @verifies PPL-SPEC-000987
  */
  Approximable_Reference(Concrete_Expression_Type type,
                         std::set<dimension_type> values)
    : Concrete_Expression(type, KIND), dimensions(std::move(values)) {
  }
};
} // namespace Parma_Polyhedra_Library
#endif // !defined(PPL_TEST_EXPRESSION_PROTOCOL_FIXTURE_HH)
