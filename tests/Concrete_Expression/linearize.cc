/* Testing linearization algorithm ad its related functions.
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

#include "ppl_test.hh"
#include "C_Expr_defs.hh"
#include <memory>
#include <cmath>
#include <limits>
#include <type_traits>
#include <array>
#include <utility>

namespace {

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
class Test_Oracle final : public FP_Oracle<C_Expr,FP_Interval> {
public:
  /*!
    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  Test_Oracle() : int_store(0) {}

  /*!
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000999
  */
  Test_Oracle(FP_Interval_Abstract_Store init) : int_store(init) {}

  /*! \brief
    Supply the interval-store entry for a coordinate.

    \return
    True; the fixture supplies the store entry.

    \param dim
    Coordinate to look up.

    \param[out] result
    Destination for the interval at Variable(dim).

    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  bool get_interval(dimension_type dim, FP_Interval& result) const override {
    result = int_store.get_interval(Variable(dim));
    return true;
  }

  /*! \brief
    Parse the textual value carried by a floating-constant fixture.

    \return
    True; the fixture supplies the parsed value.

    \param expr
    Fixture whose value points to the numeric text.

    \param[out] result
    Destination for the parsed interval.

    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>& expr,
                             FP_Interval& result) const override {
    result = FP_Interval(static_cast<const char*>(expr.value));
    return true;
  }

  /*! \brief
    Supply the value of an integer constant or approximable reference
    fixture.

    The expression kind selects the test representation used to recover its
    value.

    \return
    True; this fixture supplies either supported value.

    \param expr
    Fixture expression, classified as an integer constant or reference.

    \param[out] result
    Destination for the corresponding value interval.

    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  bool get_integer_expr_value(const Concrete_Expression<C_Expr>& expr,
                              FP_Interval& result) const override {
    if (expr.kind() == INT_CON) {
      const Integer_Constant<C_Expr>* ic_expr =
        reinterpret_cast< const Integer_Constant<C_Expr>* >(&expr);
      result = FP_Interval(ic_expr->value);
    }
    else {
      const Approximable_Reference<C_Expr>* ar_expr =
        reinterpret_cast< const Approximable_Reference<C_Expr>* >(&expr);
      result = FP_Interval(ar_expr->value);
    }

    return true;
  }

  /*! \brief
    Copy the dimension set carried by the expression fixture.

    \return
    True; this fixture always supplies the dimension set.

    \param expr
    Reference whose dimensions are queried.

    \param[out] result
    Destination for expr.dimensions.

    @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000993
    @verifies PPL-SPEC-000994
    @verifies PPL-SPEC-000995
    @verifies PPL-SPEC-000996
    @verifies PPL-SPEC-000997
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  bool get_associated_dimensions(
       const Approximable_Reference<C_Expr>& expr,
       std::set<dimension_type>& result) const override {
    result = expr.dimensions;
    return true;
  }

  FP_Interval_Abstract_Store int_store;
};

static_assert(!std::is_destructible<FP_Oracle<C_Expr, FP_Interval>>::value,
              "Oracle ownership must remain with the concrete implementation.");

using namespace Parma_Polyhedra_Library::IO_Operators;
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000992
  @verifies PPL-SPEC-000993
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000995
  @verifies PPL-SPEC-000996
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
Concrete_Expression_Type FP_Type =
  Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);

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
typedef Integer_Interval Int_Interval;

// Tests division by zero.
/*! @verifies PPL-SPEC-000997 */
bool
linearization_rejects_division_by_zero() {
  Floating_Point_Constant<C_Expr> num("3", 2);
  Floating_Point_Constant<C_Expr> den("0", 2);
  Binary_Operator<C_Expr> div(FP_Type, Binary_Operator<C_Expr>::DIV, &num, &den);
  FP_Linear_Form result;
  if (!linearize(div, Test_Oracle(), FP_Linear_Form_Abstract_Store(),
                 result)) {
    nout << "*** Linearization failed due to division by zero. ***" << endl;
    return true;
  }
  return false;
}

// Tests multiplication by zero.
/*! @verifies PPL-SPEC-000996 */
bool
linearization_multiplies_by_known_zero() {
  Test_Oracle oracle(FP_Interval_Abstract_Store(2));
  oracle.int_store.set_interval(Variable(0), FP_Interval(0));
  oracle.int_store.set_interval(Variable(1), FP_Interval(10));
  Floating_Point_Constant<C_Expr> con("5.5", 4);
  Approximable_Reference<C_Expr> var0(FP_Type, Int_Interval(mpz_class(0)), 0);
  Approximable_Reference<C_Expr> var1(FP_Type, Int_Interval(mpz_class(0)), 1);
  Binary_Operator<C_Expr> dif(FP_Type, Binary_Operator<C_Expr>::SUB, &var1, &con);
  Binary_Operator<C_Expr> mul(FP_Type, Binary_Operator<C_Expr>::MUL, &dif, &var0);
  FP_Linear_Form result;
  if (!linearize(mul, oracle, FP_Linear_Form_Abstract_Store(), result))
    return false;

  FP_Linear_Form known_result(compute_absolute_error<FP_Interval>(ANALYZED_FP_FORMAT));

  nout << "*** result ***" << endl
       << result << endl;
  nout << "*** known_result ***" << endl
       << known_result << endl;
  bool ok = (result == known_result);

  return ok;
}

// Tests linearization of variables in a given linear form abstract store.
/*! @verifies PPL-SPEC-000999 */
bool
variable_linearization_uses_linear_form_store() {
  FP_Linear_Form_Abstract_Store store;
  Variable A(0);
  FP_Linear_Form known_result = FP_Linear_Form(A);
  store[0] = known_result;
  Approximable_Reference<C_Expr> var(FP_Type, Int_Interval(mpz_class(0)), 0);
  FP_Linear_Form result;
  linearize(var, Test_Oracle(), store, result);

  nout << "*** known_result ***" << endl
       << known_result << endl;
  bool ok = (result == known_result);

  return ok;
}

// Tests linearization of A + B.
/*! @verifies PPL-SPEC-000994 */
bool
addition_linearization_includes_rounding_error() {
  FP_Interval tmp(0);
  Test_Oracle oracle(FP_Interval_Abstract_Store(2));
  oracle.int_store.set_interval(Variable(0), tmp);
  oracle.int_store.set_interval(Variable(1), tmp);
  Approximable_Reference<C_Expr> var0(FP_Type, Int_Interval(mpz_class(0)), 0);
  Approximable_Reference<C_Expr> var1(FP_Type, Int_Interval(mpz_class(0)), 1);
  Binary_Operator<C_Expr> sum(FP_Type, Binary_Operator<C_Expr>::ADD,
                              &var0, &var1);
  FP_Linear_Form result;
  linearize(sum, oracle, FP_Linear_Form_Abstract_Store(), result);

  Variable A(0);
  Variable B(1);
  FP_Linear_Form known_result = FP_Linear_Form(A);
  FP_Linear_Form rel_err1;
  known_result.relative_error(ANALYZED_FP_FORMAT, rel_err1);
  known_result += rel_err1;
  FP_Linear_Form lb = FP_Linear_Form(B);
  known_result += lb;
  FP_Linear_Form rel_err2;
  lb.relative_error(ANALYZED_FP_FORMAT, rel_err2);
  known_result += rel_err2;
  known_result += compute_absolute_error<FP_Interval>(ANALYZED_FP_FORMAT);

  bool ok = result == known_result;

  return ok;
}

// Tests the linearization of A - B.
/*! @verifies PPL-SPEC-000995 */
bool
subtraction_linearization_includes_rounding_error() {
  FP_Interval tmp(0);
  Test_Oracle oracle(FP_Interval_Abstract_Store(2));
  oracle.int_store.set_interval(Variable(0), tmp);
  oracle.int_store.set_interval(Variable(1), tmp);
  Approximable_Reference<C_Expr> var0(FP_Type, Int_Interval(mpz_class(0)), 0);
  Approximable_Reference<C_Expr> var1(FP_Type, Int_Interval(mpz_class(0)), 1);
  Binary_Operator<C_Expr> dif(FP_Type, Binary_Operator<C_Expr>::SUB,
                              &var0, &var1);
  FP_Linear_Form result;
  linearize(dif, oracle, FP_Linear_Form_Abstract_Store(), result);

  Variable A(0);
  Variable B(1);
  FP_Linear_Form known_result = FP_Linear_Form(A);
  FP_Linear_Form rel_err1;
  known_result.relative_error(ANALYZED_FP_FORMAT, rel_err1);
  known_result += rel_err1;
  FP_Linear_Form lb = FP_Linear_Form(B);
  lb.negate();
  known_result += lb;
  FP_Linear_Form rel_err2;
  lb.relative_error(ANALYZED_FP_FORMAT, rel_err2);
  known_result += rel_err2;
  known_result += compute_absolute_error<FP_Interval>(ANALYZED_FP_FORMAT);

  bool ok = result == known_result;

  return ok;
}

// Tests linearization of A * B where A in [0, 1] and B in [2, 2].
/*! @verifies PPL-SPEC-000996 */
bool
multiplication_linearization_uses_singleton_factor() {
  FP_Interval tmp(0);
  tmp.join_assign(1);
  Test_Oracle oracle(FP_Interval_Abstract_Store(2));
  oracle.int_store.set_interval(Variable(0), tmp);
  oracle.int_store.set_interval(Variable(1), FP_Interval(2));
  Approximable_Reference<C_Expr> var0(FP_Type, Int_Interval(mpz_class(0)), 0);
  Approximable_Reference<C_Expr> var1(FP_Type, Int_Interval(mpz_class(0)), 1);
  Binary_Operator<C_Expr> mul(FP_Type, Binary_Operator<C_Expr>::MUL,
                              &var0, &var1);
  FP_Linear_Form result;
  linearize(mul, oracle, FP_Linear_Form_Abstract_Store(), result);

  Variable A(0);
  FP_Interval coeff = FP_Interval(2);
  FP_Linear_Form known_result = FP_Linear_Form(A);
  FP_Linear_Form rel_err;
  known_result.relative_error(ANALYZED_FP_FORMAT, rel_err);
  known_result *= coeff;
  known_result += coeff * rel_err;
  known_result += compute_absolute_error<FP_Interval>(ANALYZED_FP_FORMAT);

  bool ok = (result == known_result);

  return ok;
}

// Tests the linearization of A / B where A = [0, 1] and B = [2, 2].
/*! @verifies PPL-SPEC-000997 */
bool
division_linearization_uses_singleton_divisor() {
  FP_Interval tmp(0);
  tmp.join_assign(1);
  Test_Oracle oracle(FP_Interval_Abstract_Store(2));
  oracle.int_store.set_interval(Variable(0), tmp);
  oracle.int_store.set_interval(Variable(1), FP_Interval(2));
  Approximable_Reference<C_Expr> var0(FP_Type, Int_Interval(mpz_class(0)), 0);
  Approximable_Reference<C_Expr> var1(FP_Type, Int_Interval(mpz_class(0)), 1);
  Binary_Operator<C_Expr> div(FP_Type, Binary_Operator<C_Expr>::DIV,
                              &var0, &var1);
  FP_Linear_Form result;
  linearize(div, oracle, FP_Linear_Form_Abstract_Store(), result);

  Variable A(0);
  FP_Interval coeff(FP_Interval::boundary_type(1 / 2.0));
  FP_Linear_Form known_result(A);
  FP_Linear_Form rel_err;
  known_result.relative_error(ANALYZED_FP_FORMAT, rel_err);
  known_result *= coeff;
  known_result += rel_err * coeff;
  known_result += compute_absolute_error<FP_Interval>(ANALYZED_FP_FORMAT);

  bool ok = (result == known_result);

  return ok;
}

// Tests linearization of cast expressions.
/*! @verifies PPL-SPEC-000998 */
bool
cast_linearization_bounds_integer_rounding() {
  Int_Interval i(mpz_class(123456789));
  Integer_Constant<C_Expr> ic_expr(Concrete_Expression_Type::bounded_integer(BITS_32, UNSIGNED, OVERFLOW_WRAPS), i);
  Cast_Operator<C_Expr> cast(FP_Type, &ic_expr);
  FP_Linear_Form result;
  if (!linearize(cast, Test_Oracle(),
                 FP_Linear_Form_Abstract_Store(), result)
      || result.space_dimension() != 0
      || result.inhomogeneous_term().is_empty()
      || !result.inhomogeneous_term().is_bounded()) {
    return false;
  }

  Int_Interval approx(mpz_class(123456700));
  approx.join_assign(mpz_class(123456850));
  bool ok1 = approx.contains(result.inhomogeneous_term());

  Approximable_Reference<C_Expr> var(Concrete_Expression_Type::bounded_integer(BITS_32, UNSIGNED, OVERFLOW_WRAPS), i, 0);
  Cast_Operator<C_Expr> cast2(FP_Type, &var);
  if (!linearize(cast2, Test_Oracle(), FP_Linear_Form_Abstract_Store(), result)
      || result.space_dimension() != 0
      || result.inhomogeneous_term().is_empty()
      || !result.inhomogeneous_term().is_bounded()) {
    return false;
  }

  bool ok2 = approx.contains(result.inhomogeneous_term());

  return ok1 && ok2;
}

/*
  Tests linearization of an approximable reference having more than
  one associated index.
*/
/*! @verifies PPL-SPEC-000999 */
bool
reference_linearization_joins_possible_dimensions() {
  Test_Oracle oracle(FP_Interval_Abstract_Store(4));
  oracle.int_store.set_interval(Variable(0), FP_Interval(0));
  oracle.int_store.set_interval(Variable(1), FP_Interval(10));
  oracle.int_store.set_interval(Variable(2), FP_Interval(20));
  oracle.int_store.set_interval(Variable(3), FP_Interval(5));
  Approximable_Reference<C_Expr> ref(FP_Type, Int_Interval(mpz_class(0)), 0);
  ref.dimensions.insert(1);
  ref.dimensions.insert(3);
  FP_Linear_Form result;
  if (!linearize(ref, oracle, FP_Linear_Form_Abstract_Store(), result))
    return false;

  FP_Interval known_int(FP_Interval(0));
  known_int.join_assign(FP_Interval(10));
  FP_Linear_Form known_result(known_int);

  nout << "*** result ***" << endl
       << result << endl;
  nout << "*** known_result ***" << endl
       << known_result << endl;
  bool ok = (result == known_result);

  return ok;
}

// Every query is usable through a const oracle with const expressions.
/*!
  \brief Check const oracle queries.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000986
  @verifies PPL-SPEC-000987
*/
bool
const_oracle_queries() {
  FP_Interval_Abstract_Store intervals(1);
  intervals.set_interval(Variable(0), FP_Interval(4));
  const Test_Oracle oracle(intervals);
  const FP_Oracle<C_Expr, FP_Interval>& borrowed = oracle;
  const Floating_Point_Constant<C_Expr> fp_constant("3", 2);
  const Integer_Constant<C_Expr> integer_constant(
    Concrete_Expression_Type::bounded_integer(BITS_32, UNSIGNED,
                                              OVERFLOW_WRAPS),
    Int_Interval(mpz_class(1)));
  const Approximable_Reference<C_Expr> reference(
    FP_Type, Int_Interval(mpz_class(0)), 0);
  FP_Interval interval;
  std::set<dimension_type> dimensions;
  if (!borrowed.get_interval(0, interval) || interval != FP_Interval(4)
      || !borrowed.get_fp_constant_value(fp_constant, interval)
      || interval != FP_Interval(3)
      || !borrowed.get_integer_expr_value(integer_constant, interval)
      || interval != FP_Interval(1)
      || !borrowed.get_associated_dimensions(reference, dimensions)
      || dimensions != std::set<dimension_type>{0}) {
    return false;
  }

  const Cast_Operator<C_Expr> cast(FP_Type, &integer_constant);
  FP_Linear_Form result;
  return linearize(fp_constant, borrowed, FP_Linear_Form_Abstract_Store(),
                   result)
    && result == FP_Linear_Form(FP_Interval(3))
    && linearize(cast, borrowed, FP_Linear_Form_Abstract_Store(), result)
    && result == FP_Linear_Form(FP_Interval(1));
}

// A caller-owned map need not contain only forms with bounded coefficients.
/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000999 */
bool
caller_store_unbounded_forms() {
  const Variable A(0);
  const Approximable_Reference<C_Expr> reference(
    FP_Type, Int_Interval(mpz_class(0)), 0);
  const Test_Oracle oracle;
  FP_Linear_Form_Abstract_Store store;
  FP_Linear_Form result;
  const FP_Linear_Form bounded = FP_Linear_Form(A) + FP_Interval(2);
  store[0] = bounded;
  if (!linearize(reference, oracle, store, result) || result != bounded) {
    return false;
  }

  const FP_Interval unbounded(UNIVERSE);
  const FP_Linear_Form unbounded_constant(unbounded);
  FP_Linear_Form unbounded_coefficient(A);
  unbounded_coefficient *= unbounded;
  if (!unbounded_constant.overflows() || !unbounded_coefficient.overflows()
      || !unbounded_coefficient.inhomogeneous_term().is_bounded()) {
    return false;
  }
  for (const FP_Linear_Form& form : {unbounded_constant,
                                    unbounded_coefficient}) {
    store[0] = form;
    if (linearize(reference, oracle, store, result)
        || result != form || store[0] != form) {
      return false;
    }
  }
  return true;
}

// Both expression interfaces keep their public helpers' existing semantics.
/*!
  \brief Check floating expression helpers.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000936
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
  @verifies PPL-SPEC-001010
*/
bool
floating_expression_helpers() {
  typedef Floating_Point_Expression<FP_Interval, float_ieee754_single>
    Expression;
  const Variable A(0);
  FP_Interval constant(-2);
  constant.join_assign(3);
  FP_Interval coefficient(-1);
  coefficient.join_assign(2);
  FP_Linear_Form form(A);
  form *= coefficient;
  form += constant;
  if (Expression::overflows(form) || form.overflows()) {
    return false;
  }
  const FP_Linear_Form unbounded_constant{FP_Interval(UNIVERSE)};
  FP_Linear_Form unbounded_coefficient(A);
  unbounded_coefficient *= FP_Interval(UNIVERSE);
  if (!Expression::overflows(unbounded_constant)
      || !Expression::overflows(unbounded_coefficient)) {
    return false;
  }

  // Single precision has 23 fraction bits: max(abs(c))*[-2^-23, 2^-23].
  const FP_Interval::boundary_type unit
    = std::ldexp(FP_Interval::boundary_type(1), -23);
  FP_Interval constant_error(-3*unit);
  constant_error.join_assign(3*unit);
  FP_Interval coefficient_error(-2*unit);
  coefficient_error.join_assign(2*unit);
  FP_Linear_Form expected_error(A);
  expected_error *= coefficient_error;
  expected_error += constant_error;
  FP_Linear_Form actual_error;
  Expression::relative_error(form, actual_error);
  // The scalar pow() result can have outward rounding slack.
  // Require sound dyadic bounds and allow only four binary64 steps of slack.
  const auto tight_error_enclosure = [](const FP_Interval& actual,
                                       const FP_Interval& expected) {
    double outer = static_cast<double>(expected.upper());
    for (unsigned int step = 0; step != 4; ++step) {
      outer = std::nextafter(outer, std::numeric_limits<double>::infinity());
    }
    const FP_Interval::boundary_type bound
      = static_cast<FP_Interval::boundary_type>(outer);
    return !actual.is_empty() && actual.is_bounded()
      && actual.lower() <= expected.lower()
      && actual.upper() >= expected.upper()
      && actual.lower() >= -bound
      && actual.upper() <= bound;
  };
  if (actual_error.space_dimension() != expected_error.space_dimension()
      || !tight_error_enclosure(actual_error.inhomogeneous_term(),
                                expected_error.inhomogeneous_term())
      || !tight_error_enclosure(actual_error.coefficient(A),
                               expected_error.coefficient(A))) {
    return false;
  }
  form.relative_error(IEEE754_SINGLE, actual_error);
  if (actual_error != expected_error) {
    return false;
  }

  FP_Interval value(4);
  value.join_assign(5);
  FP_Interval_Abstract_Store intervals(1);
  intervals.set_interval(A, value);
  FP_Interval expected(-7);
  expected.join_assign(13);
  FP_Interval actual;
  Expression::intervalize(form, intervals, actual);
  return actual == expected
    && form.intervalize(Test_Oracle(intervals), actual) && actual == expected;
}

// Joining stores keeps equal forms as well as equal variable associations.
/*! @verifies PPL-SPEC-000988
    @verifies PPL-SPEC-000989
    @verifies PPL-SPEC-000990 */
bool
linear_form_store_helpers() {
  const Variable A(0);
  const Variable B(1);
  FP_Linear_Form_Abstract_Store store;
  store[0] = FP_Linear_Form(A);
  store[1] = FP_Linear_Form(A) + FP_Interval(1);
  store[2] = FP_Linear_Form(B);
  store[3] = FP_Linear_Form(FP_Interval(5));
  const FP_Linear_Form assigned = FP_Linear_Form(B) + FP_Interval(2);
  affine_form_image(store, A, assigned);
  if (store.size() != 3 || store[0] != assigned || store.count(1) != 0) {
    return false;
  }
  discard_occurrences(store, B);
  if (store.size() != 1 || store[3] != FP_Linear_Form(FP_Interval(5))) {
    return false;
  }

  store[0] = assigned;
  store[1] = FP_Linear_Form(A);
  FP_Linear_Form_Abstract_Store other;
  other[0] = assigned;
  other[1] = FP_Linear_Form(A) + FP_Interval(1);
  other[2] = FP_Linear_Form(B);
  upper_bound_assign(store, other);
  return store.size() == 1 && store[0] == assigned && other.size() == 3;
}

// The caller owns the oracle across a real borrowed-interface operation.
/*! @verifies PPL-SPEC-000991 */
bool
oracle_borrowed_lifetime() {
  bool destroyed = false;
  auto delete_oracle = [&destroyed](Test_Oracle* oracle) {
    delete oracle;
    destroyed = true;
  };
  std::unique_ptr<Test_Oracle, decltype(delete_oracle)>
    owner(new Test_Oracle(), delete_oracle);
  const FP_Oracle<C_Expr, FP_Interval>& borrowed = *owner;
  Floating_Point_Constant<C_Expr> constant("3", 2);
  FP_Linear_Form result;
  const bool ok
    = linearize(constant, borrowed, FP_Linear_Form_Abstract_Store(), result)
      && result == FP_Linear_Form(FP_Interval(3)) && !destroyed;
  owner.reset();
  return ok && destroyed;
}


// Unary signs preserve literal values without adding a rounding error.
/*! @verifies PPL-SPEC-000992
    @verifies PPL-SPEC-000993 */
bool
unary_constant_signs() {
  const Floating_Point_Constant<C_Expr> half("0.5", 4);
  const Unary_Operator<C_Expr> plus(FP_Type, Unary_Operator<C_Expr>::UPLUS,
                                  &half);
  const Unary_Operator<C_Expr> minus(FP_Type, Unary_Operator<C_Expr>::UMINUS,
                                   &half);
  const Unary_Operator<C_Expr> twice(FP_Type, Unary_Operator<C_Expr>::UMINUS,
                                   &minus);
  FP_Linear_Form result;
  const Test_Oracle oracle;
  const FP_Linear_Form_Abstract_Store store;
  return linearize(plus, oracle, store, result)
    && result == FP_Linear_Form(FP_Interval(0.5))
    && linearize(minus, oracle, store, result)
    && result == FP_Linear_Form(FP_Interval(-0.5))
    && linearize(twice, oracle, store, result)
    && result == FP_Linear_Form(FP_Interval(0.5));
}

// Negating a stored form changes each interval coefficient and constant.
/*! @verifies PPL-SPEC-000993 */
bool
unary_stored_affine_forms() {
  const Variable A(0), B(1);
  const Approximable_Reference<C_Expr> ref(
    FP_Type, Int_Interval(mpz_class(0)), 0);
  FP_Interval constant(-2);
  constant.join_assign(3);
  FP_Linear_Form original(A);
  original *= FP_Interval(2);
  FP_Linear_Form second(B);
  second *= FP_Interval(-0.5);
  original += second;
  original += constant;
  FP_Linear_Form_Abstract_Store store;
  store[0] = original;
  const Unary_Operator<C_Expr> plus(FP_Type, Unary_Operator<C_Expr>::UPLUS,
                                  &ref);
  const Unary_Operator<C_Expr> minus(FP_Type, Unary_Operator<C_Expr>::UMINUS,
                                   &ref);
  FP_Linear_Form expected(A);
  expected *= FP_Interval(-2);
  second = FP_Linear_Form(B);
  second *= FP_Interval(0.5);
  expected += second;
  FP_Interval negated_constant(-3);
  negated_constant.join_assign(2);
  expected += negated_constant;
  FP_Linear_Form result;
  const Test_Oracle oracle;
  return linearize(plus, oracle, store, result) && result == original
    && linearize(minus, oracle, store, result) && result == expected
    && store.size() == 1 && store[0] == original;
}

// Same-format and widening casts of exact dyadics retain the literal form.
/*! @verifies PPL-SPEC-000998 */
bool
same_and_wider_floating_casts() {
  const Concrete_Expression_Type single
    = Concrete_Expression_Type::floating_point(IEEE754_SINGLE);
  const Concrete_Expression_Type double_type
    = Concrete_Expression_Type::floating_point(IEEE754_DOUBLE);
  Floating_Point_Constant<C_Expr> half("0.5", 4);
  half.expr_type = single;
  const Cast_Operator<C_Expr> same(single, &half);
  const Cast_Operator<C_Expr> wider(double_type, &half);
  FP_Linear_Form result;
  const Test_Oracle oracle;
  const FP_Linear_Form_Abstract_Store store;
  if (!linearize(same, oracle, store, result)
      || result != FP_Linear_Form(FP_Interval(0.5))
      || !linearize(wider, oracle, store, result)
      || result != FP_Linear_Form(FP_Interval(0.5))) {
    return false;
  }
  Floating_Point_Constant<C_Expr> minus_one("-1", 3);
  minus_one.expr_type = double_type;
  const Cast_Operator<C_Expr> same_negative(double_type, &minus_one);
  return linearize(same_negative, oracle, store, result)
    && result == FP_Linear_Form(FP_Interval(-1));
}

// The two documented definitely safe narrowing constants are exact.
/*! @verifies PPL-SPEC-000998 */
bool
narrowing_zero_and_one() {
  const Concrete_Expression_Type single
    = Concrete_Expression_Type::floating_point(IEEE754_SINGLE);
  const Concrete_Expression_Type double_type
    = Concrete_Expression_Type::floating_point(IEEE754_DOUBLE);
  Floating_Point_Constant<C_Expr> zero("0", 2);
  Floating_Point_Constant<C_Expr> one("1", 2);
  zero.expr_type = double_type;
  one.expr_type = double_type;
  const Cast_Operator<C_Expr> cast_zero(single, &zero);
  const Cast_Operator<C_Expr> cast_one(single, &one);
  FP_Linear_Form result;
  const Test_Oracle oracle;
  const FP_Linear_Form_Abstract_Store store;
  return linearize(cast_zero, oracle, store, result)
    && result == FP_Linear_Form(FP_Interval(0))
    && linearize(cast_one, oracle, store, result)
    && result == FP_Linear_Form(FP_Interval(1));
}

// 1+2^-24 is the binary64 midpoint of adjacent binary32 numbers 1 and
// 1+2^-23. The approximation must contain both directed rounding results;
// it need not be the narrowest possible enclosure.
/*! @verifies PPL-SPEC-000998 Checks independent directed binary32 neighbors of a midpoint. */
bool
narrowing_adjacent_binary32_enclosure() {
  Floating_Point_Constant<C_Expr> midpoint("1.000000059604644775390625", 27);
  midpoint.expr_type
    = Concrete_Expression_Type::floating_point(IEEE754_DOUBLE);
  const Cast_Operator<C_Expr> cast(
    Concrete_Expression_Type::floating_point(IEEE754_SINGLE), &midpoint);
  FP_Linear_Form result;
  if (!linearize(cast, Test_Oracle(), FP_Linear_Form_Abstract_Store(), result)
      || result.space_dimension() != 0) {
    return false;
  }
  typedef FP_Interval::boundary_type Boundary;
  const Boundary step = std::ldexp(Boundary(1), -23);
  FP_Interval required(1);
  required.join_assign(Boundary(1) + step);
  FP_Interval outer(Boundary(1) - 8*step);
  outer.join_assign(Boundary(1) + 8*step);
  return result.inhomogeneous_term().contains(required)
    && outer.contains(result.inhomogeneous_term())
    && result.inhomogeneous_term().is_bounded();
}

/*!
  @verifies PPL-SPEC-000998
  @verifies PPL-SPEC-000999
*/
class Selective_Oracle final : public FP_Oracle<C_Expr, FP_Interval> {
public:
  /*!
    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  Selective_Oracle() : delegate(FP_Interval_Abstract_Store(2)) {
    delegate.int_store.set_interval(Variable(0), FP_Interval(-2));
    delegate.int_store.set_interval(Variable(1), FP_Interval(3));
  }
  /*! \brief
    Gate the delegated coordinate-interval query.

    A disabled query leaves result unchanged and does not call the delegate.

    \return
    False when interval_available is false; otherwise the delegate result.

    \param dim
    Coordinate whose interval is requested.

    \param[out] result
    Destination for the interval when the query succeeds.

    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  bool get_interval(dimension_type dim, FP_Interval& result) const override {
    return interval_available && delegate.get_interval(dim, result);
  }
  /*! \brief
    Forward a floating-constant query to the value oracle.

    \return
    The availability result of the delegated query.

    \param expr
    Floating constant whose interval is requested.

    \param[out] result
    Destination for the delegated interval.

    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>& expr,
                             FP_Interval& result) const override {
    return delegate.get_fp_constant_value(expr, result);
  }
  /*! \brief
    Forward an integer-expression query to the value oracle.

    \return
    The availability result of the delegated query.

    \param expr
    Integer expression whose interval is requested.

    \param[out] result
    Destination for the delegated interval.

    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  bool get_integer_expr_value(const Concrete_Expression<C_Expr>& expr,
                              FP_Interval& result) const override {
    return delegate.get_integer_expr_value(expr, result);
  }
  /*! \brief
    Gate the delegated dimension-set query.

    A disabled query leaves result unchanged and does not call the delegate.

    \return
    False when dimensions_available is false; otherwise the delegate result.

    \param expr
    Reference whose dimensions are queried.

    \param[out] result
    Destination for the set when the query succeeds.

    @verifies PPL-SPEC-000998
    @verifies PPL-SPEC-000999
  */
  bool get_associated_dimensions(const Approximable_Reference<C_Expr>& expr,
                                 std::set<dimension_type>& result)
    const override {
    return dimensions_available
      && delegate.get_associated_dimensions(expr, result);
  }
  Test_Oracle delegate;
  bool interval_available = true;
  bool dimensions_available = true;
};

// Missing reference information fails cleanly, without a result-payload
// promise. Available independent dimensions contribute their interval hull.
/*! @verifies PPL-SPEC-000999 */
bool
reference_information_and_hull() {
  Selective_Oracle oracle;
  Approximable_Reference<C_Expr> ref(FP_Type, Int_Interval(mpz_class(0)), 0);
  ref.dimensions.insert(1);
  FP_Linear_Form result;
  const FP_Linear_Form_Abstract_Store store;
  FP_Interval hull(-2);
  hull.join_assign(3);
  if (!linearize(ref, oracle, store, result)
      || result != FP_Linear_Form(hull)) {
    return false;
  }
  oracle.interval_available = false;
  if (linearize(ref, oracle, store, result)) {
    return false;
  }
  oracle.interval_available = true;
  oracle.dimensions_available = false;
  if (linearize(ref, oracle, store, result)) {
    return false;
  }
  oracle.dimensions_available = true;
  ref.dimensions.clear();
  if (linearize(ref, oracle, store, result)) {
    return false;
  }
  ref.dimensions.insert(1);
  return linearize(ref, oracle, store, result)
    && result == FP_Linear_Form(Variable(1)) && store.empty();
}


// Decode finite native interval endpoints through exact binary scaling,
// independently of PPL's checked-conversion and rounding-error helpers.
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000998
*/
mpq_class
exact_boundary_value(FP_Interval::boundary_type value) {
  typedef FP_Interval::boundary_type Boundary;
  if (value == Boundary(0)) {
    return mpq_class(0);
  }
  const bool negative = value < Boundary(0);
  int exponent = 0;
  Boundary fraction = std::frexp(std::fabs(value), &exponent);
  mpz_class significand(0);
  const int digits = std::numeric_limits<Boundary>::digits;
  for (int i = 0; i != digits; ++i) {
    significand <<= 1;
    fraction = std::ldexp(fraction, 1);
    if (fraction >= Boundary(1)) {
      ++significand;
      fraction -= Boundary(1);
    }
  }
  mpq_class result(significand);
  const int shift = exponent - digits;
  if (shift >= 0) {
    result.get_num() <<= static_cast<unsigned>(shift);
  }
  else {
    result.get_den() <<= static_cast<unsigned>(-shift);
  }
  result.canonicalize();
  return negative ? -result : result;
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000998
*/
mpq_class
exact_binary_power(int exponent) {
  mpq_class result(1);
  if (exponent >= 0) {
    result.get_num() <<= static_cast<unsigned>(exponent);
  }
  else {
    result.get_den() <<= static_cast<unsigned>(-exponent);
  }
  return result;
}

// Binary32 has 24 significant bits. In binade [2^e,2^(e+1)), its normal
// spacing is 2^(e-23), with a minimum subnormal spacing of 2^-149.
// Integer division in exact rational units produces the two directed
// rounding neighbors, without using a native cast or PPL's error model.
/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000998
*/
std::pair<mpq_class, mpq_class>
binary32_directed_neighbors(const mpq_class& value) {
  if (value == 0) {
    return {mpq_class(0), mpq_class(0)};
  }
  const mpq_class magnitude = value < 0 ? -value : value;
  int exponent = static_cast<int>(mpz_sizeinbase(magnitude.get_num_mpz_t(), 2))
    - static_cast<int>(mpz_sizeinbase(magnitude.get_den_mpz_t(), 2));
  if (magnitude < exact_binary_power(exponent)) {
    --exponent;
  }
  const mpq_class step = exact_binary_power(std::max(exponent-23, -149));
  const mpq_class units = magnitude / step;
  mpz_class quotient, remainder;
  mpz_fdiv_qr(quotient.get_mpz_t(), remainder.get_mpz_t(),
               units.get_num_mpz_t(), units.get_den_mpz_t());
  const mpq_class lower = mpq_class(quotient)*step;
  const mpq_class upper = mpq_class(quotient + (remainder != 0))*step;
  return value < 0 ? std::make_pair(-upper, -lower)
                  : std::make_pair(lower, upper);
}

/*!
  @verifies PPL-SPEC-000998
*/
bool
constant_contains_neighbors(const FP_Linear_Form& form,
                            const mpq_class& first,
                            const mpq_class& last) {
  const FP_Interval& interval = form.inhomogeneous_term();
  if (form.space_dimension() != 0 || interval.is_empty()
      || !interval.is_bounded()) {
    return false;
  }
  const auto lower = binary32_directed_neighbors(first);
  const auto upper = binary32_directed_neighbors(last);
  return exact_boundary_value(interval.lower()) <= lower.first
    && exact_boundary_value(interval.upper()) >= upper.second;
}

/*!
  @verifies PPL-SPEC-000998
*/
Concrete_Expression_Type
signed_integer_type() {
  return Concrete_Expression_Type::bounded_integer(BITS_32,
    SIGNED_2_COMPLEMENT, OVERFLOW_WRAPS);
}

/*! @verifies PPL-SPEC-000998 */
bool
integer_cast_rounding_lattice() {
  const Concrete_Expression_Type destination
    = Concrete_Expression_Type::floating_point(IEEE754_SINGLE);
  const mpz_class seam = mpz_class(1) << 24;
  const mpz_class limit = (mpz_class(1) << 31) - 1;
  const std::array<mpz_class, 11> positives
    = {{0, 1, 2, seam-1, seam, seam+1, seam+2, seam+3,
        2*seam-1, 2*seam+1, limit}};
  const Test_Oracle oracle;
  const FP_Linear_Form_Abstract_Store store;
  for (const mpz_class& magnitude : positives) {
    for (int sign : {-1, 1}) {
      const mpz_class value = sign*magnitude;
      const Integer_Constant<C_Expr> source(signed_integer_type(),
                                            Int_Interval(value));
      const Cast_Operator<C_Expr> cast(destination, &source);
      FP_Linear_Form result;
      if (!linearize(cast, oracle, store, result)
          || !constant_contains_neighbors(result, mpq_class(value),
                                          mpq_class(value))) {
        nout << "integer cast did not enclose directed neighbors of "
             << value << endl;
        return false;
      }
    }
  }
  return store.empty();
}

/*! @verifies PPL-SPEC-000998 */
bool
integer_interval_cast_rounding_lattice() {
  const Concrete_Expression_Type destination
    = Concrete_Expression_Type::floating_point(IEEE754_SINGLE);
  const mpz_class seam = mpz_class(1) << 24;
  const std::array<std::pair<mpz_class, mpz_class>, 4> ranges
    = {{{-7, 9}, {seam-1, seam+3}, {-seam-3, -seam+1},
        {-(mpz_class(1) << 31), (mpz_class(1) << 31)-1}}};
  const Test_Oracle oracle;
  const FP_Linear_Form_Abstract_Store store;
  for (const auto& range : ranges) {
    Int_Interval values(range.first);
    values.join_assign(range.second);
    const Integer_Constant<C_Expr> source(signed_integer_type(), values);
    const Cast_Operator<C_Expr> cast(destination, &source);
    FP_Linear_Form result;
    if (!linearize(cast, oracle, store, result)
        || !constant_contains_neighbors(result, mpq_class(range.first),
                                        mpq_class(range.second))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000998 */
bool
integer_cast_reference_without_float_dimensions() {
  const Concrete_Expression_Type destination
    = Concrete_Expression_Type::floating_point(IEEE754_SINGLE);
  Int_Interval values(mpz_class(-5));
  values.join_assign(mpz_class(6));
  Approximable_Reference<C_Expr> source(signed_integer_type(), values, 7);
  source.dimensions.clear();
  const Cast_Operator<C_Expr> cast(destination, &source);
  Selective_Oracle oracle;
  oracle.interval_available = false;
  oracle.dimensions_available = false;
  const FP_Linear_Form_Abstract_Store store;
  FP_Linear_Form result;
  // Integer-expression values are available independently of the floating
  // reference-to-dimension associations. No float-store query is needed.
  return linearize(cast, oracle, store, result)
    && constant_contains_neighbors(result, mpq_class(-5), mpq_class(6));
}

/*!
  @verifies PPL-SPEC-000998
*/
std::string
dyadic_decimal(const mpq_class& value) {
  const mpz_class& denominator = value.get_den();
  const unsigned exponent
    = static_cast<unsigned>(mpz_sizeinbase(denominator.get_mpz_t(), 2) - 1);
  mpz_class power_five;
  mpz_ui_pow_ui(power_five.get_mpz_t(), 5, exponent);
  const mpz_class scaled = abs(value.get_num()) * power_five;
  std::string text = scaled.get_str();
  if (exponent != 0) {
    if (text.size() <= exponent) {
      text.insert(0, exponent + 1 - text.size(), '0');
    }
    text.insert(text.size()-exponent, 1, '.');
  }
  if (value < 0) {
    text.insert(0, 1, '-');
  }
  return text;
}

/*! @verifies PPL-SPEC-000998 */
bool
signed_dyadic_narrowing_neighbors() {
  const std::array<mpq_class, 7> magnitudes
    = {{mpq_class(0), mpq_class(1), 1 + exact_binary_power(-24),
        1 - exact_binary_power(-25), exact_binary_power(-150),
        3*exact_binary_power(-150),
        exact_binary_power(-126) - exact_binary_power(-150)}};
  const Test_Oracle oracle;
  const FP_Linear_Form_Abstract_Store store;
  const Concrete_Expression_Type destination
    = Concrete_Expression_Type::floating_point(IEEE754_SINGLE);
  for (const mpq_class& magnitude : magnitudes) {
    for (int sign : {-1, 1}) {
      const mpq_class value = sign*magnitude;
      const std::string text = dyadic_decimal(value);
      Floating_Point_Constant<C_Expr> source(text.c_str(),
        static_cast<unsigned>(text.size()+1));
      source.expr_type
        = Concrete_Expression_Type::floating_point(IEEE754_DOUBLE);
      const Cast_Operator<C_Expr> cast(destination, &source);
      FP_Linear_Form result;
      if (!linearize(cast, oracle, store, result)
          || !constant_contains_neighbors(result, value, value)) {
        nout << "dyadic cast did not enclose directed neighbors of "
             << value << endl;
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000998
*/
class Cast_Failure_Oracle final : public FP_Oracle<C_Expr, FP_Interval> {
public:
  /*! \brief
    Forward a coordinate-interval query without adding a failure gate.

    \return
    The availability result of the delegated query.

    \param dim
    Coordinate whose interval is requested.

    \param[out] result
    Destination for the delegated interval.

    @verifies PPL-SPEC-000998
  */
  bool get_interval(dimension_type dim, FP_Interval& result) const override {
    return delegate.get_interval(dim, result);
  }
  /*! \brief
    Gate the delegated floating-constant query.

    A disabled query leaves result unchanged and does not call the delegate.

    \return
    False when floating_available is false; otherwise the delegate result.

    \param expr
    Floating constant whose interval is requested.

    \param[out] result
    Destination for the interval when the query succeeds.

    @verifies PPL-SPEC-000998
  */
  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>& expr,
                             FP_Interval& result) const override {
    return floating_available && delegate.get_fp_constant_value(expr, result);
  }
  /*! \brief
    Gate the delegated integer-expression query.

    A disabled query leaves result unchanged and does not call the delegate.

    \return
    False when integer_available is false; otherwise the delegate result.

    \param expr
    Integer expression whose interval is requested.

    \param[out] result
    Destination for the interval when the query succeeds.

    @verifies PPL-SPEC-000998
  */
  bool get_integer_expr_value(const Concrete_Expression<C_Expr>& expr,
                              FP_Interval& result) const override {
    return integer_available && delegate.get_integer_expr_value(expr, result);
  }
  /*! \brief
    Forward a dimension-set query without adding a failure gate.

    \return
    The availability result of the delegated query.

    \param expr
    Reference whose dimensions are requested.

    \param[out] result
    Destination for the delegated dimension set.

    @verifies PPL-SPEC-000998
  */
  bool get_associated_dimensions(const Approximable_Reference<C_Expr>& expr,
                                 std::set<dimension_type>& result)
    const override {
    return delegate.get_associated_dimensions(expr, result);
  }
  Test_Oracle delegate;
  bool floating_available = true;
  bool integer_available = true;
};

/*! @verifies PPL-SPEC-000998 */
bool
cast_oracle_unavailable_and_recovery() {
  const Integer_Constant<C_Expr> integer(signed_integer_type(),
                                         Int_Interval(mpz_class(3)));
  const Floating_Point_Constant<C_Expr> floating("1.5", 4);
  const Cast_Operator<C_Expr> integer_cast(FP_Type, &integer);
  const Cast_Operator<C_Expr> floating_cast(FP_Type, &floating);
  Cast_Failure_Oracle oracle;
  FP_Linear_Form result;
  const FP_Linear_Form_Abstract_Store store;
  oracle.integer_available = false;
  if (linearize(integer_cast, oracle, store, result)) {
    return false;
  }
  oracle.integer_available = true;
  oracle.floating_available = false;
  if (linearize(floating_cast, oracle, store, result)) {
    return false;
  }
  oracle.floating_available = true;
  if (!linearize(integer_cast, oracle, store, result)
      || result.space_dimension() != 0
      || !result.inhomogeneous_term().contains(FP_Interval(3))) {
    return false;
  }
  return linearize(floating_cast, oracle, store, result)
    && result.space_dimension() == 0
    && result.inhomogeneous_term().contains(FP_Interval(1.5));
}

/*! @verifies PPL-SPEC-000991
    @verifies PPL-SPEC-000998 */
bool
nested_cast_of_stored_affine_history() {
  const Variable A(0), B(1);
  const mpq_class offset = exact_binary_power(24) + mpq_class(1, 2);
  FP_Linear_Form stored(A);
  stored *= FP_Interval(3);
  FP_Linear_Form second(B);
  second *= FP_Interval(-2);
  stored += second;
  stored += FP_Interval(offset);
  FP_Linear_Form_Abstract_Store history;
  history[2] = stored;
  const FP_Linear_Form_Abstract_Store before(history);
  const Approximable_Reference<C_Expr> reference(
    Concrete_Expression_Type::floating_point(IEEE754_DOUBLE),
    Int_Interval(mpz_class(0)), 2);
  const Cast_Operator<C_Expr> narrow(
    Concrete_Expression_Type::floating_point(IEEE754_SINGLE), &reference);
  const Cast_Operator<C_Expr> widen(
    Concrete_Expression_Type::floating_point(IEEE754_DOUBLE), &narrow);
  const Test_Oracle oracle;
  FP_Linear_Form result;
  if (!linearize(widen, oracle, history, result)
      || history != before || result.space_dimension() != 2
      || result.overflows()) {
    return false;
  }
  for (int a : {-2, 0, 3}) {
    for (int b : {-1, 0, 2}) {
      const std::array<int, 2> coordinates = {{a, b}};
      mpq_class lower = exact_boundary_value(result.inhomogeneous_term().lower());
      mpq_class upper = exact_boundary_value(result.inhomogeneous_term().upper());
      for (dimension_type dim = 0; dim != 2; ++dim) {
        const FP_Interval& coefficient = result.coefficient(Variable(dim));
        mpq_class lo = exact_boundary_value(coefficient.lower());
        mpq_class hi = exact_boundary_value(coefficient.upper());
        const int value = coordinates.at(dim);
        if (value < 0) {
          std::swap(lo, hi);
        }
        lower += value*lo;
        upper += value*hi;
      }
      const auto expected = binary32_directed_neighbors(offset + 3*a - 2*b);
      if (lower > expected.first || upper < expected.second) {
        return false;
      }
    }
  }
  return true;
}


// A reference can have bounded symbolic coefficients while its oracle value
// is unbounded.  This exercises division's intervalized denominator check.
/*!
  @verifies PPL-SPEC-000997
*/
class Division_Interval_Oracle final : public FP_Oracle<C_Expr, FP_Interval> {
public:
  /*!
    @verifies PPL-SPEC-000997
  */
  explicit Division_Interval_Oracle(const FP_Interval& denominator)
    : denominator_value(denominator) {
  }

  /*! \brief
    Count a denominator query and supply only the enabled coordinate zero.

    \return
    True exactly when dim is zero and interval_available is true.

    \param dim
    Coordinate requested by the denominator lookup.

    \param[out] result
    Destination for denominator_value on success; unchanged on refusal.

    @verifies PPL-SPEC-000997
  */
  bool get_interval(dimension_type dim, FP_Interval& result) const override {
    ++interval_queries;
    if (dim != 0 || !interval_available)
      return false;
    result = denominator_value;
    return true;
  }

  /*! \brief
    Count the numerator query before delegating its floating value.

    \return
    The availability result of the delegated query.

    \param expr
    Numerator constant whose interval is requested.

    \param[out] result
    Destination for the delegated interval.

    @verifies PPL-SPEC-000997
  */
  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>& expr,
                             FP_Interval& result) const override {
    ++numerator_queries;
    return delegate.get_fp_constant_value(expr, result);
  }

  /*! \brief
    Refuse the unsupported integer-expression query.

    The unnamed expression and output arguments are ignored; the output is
    unchanged.

    \return
    False; no integer-expression value is supplied.

    @verifies PPL-SPEC-000997
  */
  bool get_integer_expr_value(const Concrete_Expression<C_Expr>&,
                              FP_Interval&) const override {
    return false;
  }

  /*! \brief
    Copy the dimension set carried by the expression fixture.

    \return
    True; this fixture always supplies the dimension set.

    \param expr
    Reference whose dimensions are queried.

    \param[out] result
    Destination for expr.dimensions.

    @verifies PPL-SPEC-000997
  */
  bool get_associated_dimensions(const Approximable_Reference<C_Expr>& expr,
                                 std::set<dimension_type>& result)
    const override {
    result = expr.dimensions;
    return true;
  }

  FP_Interval denominator_value;
  bool interval_available = true;
  mutable unsigned interval_queries = 0;
  mutable unsigned numerator_queries = 0;
  Test_Oracle delegate;
};

/*!
  @verifies PPL-SPEC-000997
*/
bool
division_interval_oracle_case(const FP_Interval& denominator,
                              bool expect_success,
                              std::initializer_list<mpq_class> samples) {
  const FP_Interval saved_denominator(denominator);
  Division_Interval_Oracle oracle(denominator);
  const Floating_Point_Constant<C_Expr> numerator("3", 2);
  const Approximable_Reference<C_Expr> reference(FP_Type,
                                                Int_Interval(mpz_class(0)), 0);
  const Binary_Operator<C_Expr> quotient(FP_Type, Binary_Operator<C_Expr>::DIV,
                                        &numerator, &reference);
  const FP_Linear_Form_Abstract_Store history;
  FP_Linear_Form result;
  const bool success = linearize(quotient, oracle, history, result);
  if (success != expect_success || oracle.interval_queries != 1
      || oracle.numerator_queries != (expect_success ? 1u : 0u)
      || oracle.denominator_value != saved_denominator || !history.empty()) {
    nout << "division oracle success = " << success
         << ", expected = " << expect_success
         << ", numerator queries = " << oracle.numerator_queries << endl;
    return false;
  }
  // No result-payload promise is imposed after failed linearization.
  if (!success)
    return true;
  if (result.space_dimension() != 0 || result.overflows())
    return false;
  const FP_Interval& actual = result.inhomogeneous_term();
  for (const mpq_class& sample : samples) {
    if (!actual.contains(FP_Interval(sample))) {
      nout << "linearized quotient excludes exact rational sample "
           << sample << endl;
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000997 */
bool
division_rejects_zero_in_bounded_and_unbounded_oracle_intervals() {
  FP_Interval lower_halfline(0), upper_halfline(0), crossing(-1);
  lower_halfline.lower_extend();
  upper_halfline.upper_extend();
  crossing.join_assign(1);
  for (const FP_Interval& denominator : {FP_Interval(0), crossing,
                                        lower_halfline, upper_halfline,
                                        FP_Interval(UNIVERSE)}) {
    if (!denominator.contains(FP_Interval(0))
        || !division_interval_oracle_case(denominator, false, {}))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-000997 */
bool
division_by_positive_unbounded_oracle_intervals_encloses_exact_samples() {
  FP_Interval denominator(1);
  denominator.upper_extend();
  // For d in [1,+infinity), 3/d is in (0,3]. Zero is the limiting endpoint
  // of its interval hull; the other samples have d=1,2,4,64.
  return denominator.lower() == 1 && denominator.upper_is_boundary_infinity()
    && division_interval_oracle_case(denominator, true,
                                     {0, 3, mpq_class(3, 2),
                                      mpq_class(3, 4), mpq_class(3, 64)});
}

/*! @verifies PPL-SPEC-000997 */
bool
division_by_negative_unbounded_oracle_intervals_encloses_exact_samples() {
  FP_Interval denominator(-1);
  denominator.lower_extend();
  // Reflection gives [-3,0), with the same limiting endpoint.
  return denominator.lower_is_boundary_infinity() && denominator.upper() == -1
    && division_interval_oracle_case(denominator, true,
                                     {0, -3, mpq_class(-3, 2),
                                      mpq_class(-3, 4), mpq_class(-3, 64)});
}

/*! @verifies PPL-SPEC-000997 */
bool
division_by_finite_oracle_bands_preserves_both_signs() {
  FP_Interval positive(1), negative(-2);
  positive.join_assign(2);
  negative.join_assign(-1);
  // [1,2] gives [3/2,3]; [-2,-1] gives [-3,-3/2]. All samples are dyadic,
  // so the expected values do not depend on a decimal parser or FPU mode.
  return division_interval_oracle_case(positive, true,
                                       {mpq_class(3, 2), 2, 3})
    && division_interval_oracle_case(negative, true,
                                     {-3, -2, mpq_class(-3, 2)});
}

/*! @verifies PPL-SPEC-000997 */
bool
division_oracle_recovers_after_unavailable_and_zero_containing_values() {
  FP_Interval positive(1);
  positive.upper_extend();
  Division_Interval_Oracle oracle(positive);
  const Floating_Point_Constant<C_Expr> numerator("3", 2);
  const Approximable_Reference<C_Expr> reference(FP_Type,
                                                Int_Interval(mpz_class(0)), 0);
  const Binary_Operator<C_Expr> quotient(FP_Type, Binary_Operator<C_Expr>::DIV,
                                        &numerator, &reference);
  const FP_Linear_Form_Abstract_Store history;
  FP_Linear_Form result;
  oracle.interval_available = false;
  if (linearize(quotient, oracle, history, result)
      || oracle.interval_queries != 1 || oracle.numerator_queries != 0)
    return false;
  oracle.interval_available = true;
  oracle.denominator_value.assign(UNIVERSE);
  if (linearize(quotient, oracle, history, result)
      || oracle.interval_queries != 2 || oracle.numerator_queries != 0)
    return false;
  oracle.denominator_value = positive;
  return linearize(quotient, oracle, history, result)
    && oracle.interval_queries == 3 && oracle.numerator_queries == 1
    && result.space_dimension() == 0 && !result.overflows()
    && result.inhomogeneous_term().contains(FP_Interval(3))
    && result.inhomogeneous_term().contains(FP_Interval(mpq_class(3, 2)))
    && history.empty();
}

} // namespace

BEGIN_MAIN
  DO_TEST(linearization_rejects_division_by_zero);
  DO_TEST(linearization_multiplies_by_known_zero);
  DO_TEST(variable_linearization_uses_linear_form_store);
  DO_TEST(addition_linearization_includes_rounding_error);
  DO_TEST(subtraction_linearization_includes_rounding_error);
  DO_TEST(multiplication_linearization_uses_singleton_factor);
  DO_TEST(division_linearization_uses_singleton_divisor);
  DO_TEST(cast_linearization_bounds_integer_rounding);
  DO_TEST(reference_linearization_joins_possible_dimensions);
  DO_TEST(const_oracle_queries);
  DO_TEST(caller_store_unbounded_forms);
  DO_TEST(floating_expression_helpers);
  DO_TEST(linear_form_store_helpers);
  DO_TEST(oracle_borrowed_lifetime);
  DO_TEST(unary_constant_signs);
  DO_TEST(unary_stored_affine_forms);
  DO_TEST(same_and_wider_floating_casts);
  DO_TEST(narrowing_zero_and_one);
  DO_TEST(narrowing_adjacent_binary32_enclosure);
  DO_TEST(reference_information_and_hull);
  DO_TEST(integer_cast_rounding_lattice);
  DO_TEST(integer_interval_cast_rounding_lattice);
  DO_TEST(integer_cast_reference_without_float_dimensions);
  DO_TEST(signed_dyadic_narrowing_neighbors);
  DO_TEST(cast_oracle_unavailable_and_recovery);
  DO_TEST(nested_cast_of_stored_affine_history);
  DO_TEST(division_rejects_zero_in_bounded_and_unbounded_oracle_intervals);
  DO_TEST(division_by_positive_unbounded_oracle_intervals_encloses_exact_samples);
  DO_TEST(division_by_negative_unbounded_oracle_intervals_encloses_exact_samples);
  DO_TEST(division_by_finite_oracle_bands_preserves_both_signs);
  DO_TEST(division_oracle_recovers_after_unavailable_and_zero_containing_values);
END_MAIN
