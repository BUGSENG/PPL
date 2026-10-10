/* Testing linearization algorithm ad its related functions.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include "C_Expr_defs.hh"
#include <memory>
#include <cmath>
#include <limits>
#include <type_traits>

namespace {

class Test_Oracle final : public FP_Oracle<C_Expr,FP_Interval> {
public:
  Test_Oracle() : int_store(0) {}

  Test_Oracle(FP_Interval_Abstract_Store init) : int_store(init) {}

  bool get_interval(dimension_type dim, FP_Interval& result) const override {
    result = int_store.get_interval(Variable(dim));
    return true;
  }

  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>& expr,
                             FP_Interval& result) const override {
    result = FP_Interval(static_cast<const char*>(expr.value));
    return true;
  }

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
Concrete_Expression_Type FP_Type =
  Concrete_Expression_Type::floating_point(ANALYZED_FP_FORMAT);

typedef Integer_Interval Int_Interval;

// Tests division by zero.
bool
test01() {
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
bool
test02() {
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
bool
test03() {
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
bool
test04() {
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
bool
test05() {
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
bool
test06() {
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
bool
test07() {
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
bool
test08() {
  Int_Interval i(mpz_class(123456789));
  Integer_Constant<C_Expr> ic_expr(Concrete_Expression_Type::bounded_integer(BITS_32, UNSIGNED, OVERFLOW_WRAPS), i);
  Cast_Operator<C_Expr> cast(FP_Type, &ic_expr);
  FP_Linear_Form result;
  linearize(cast, Test_Oracle(),
            FP_Linear_Form_Abstract_Store(), result);

  Int_Interval approx(mpz_class(123456700));
  approx.join_assign(mpz_class(123456850));
  bool ok1 = approx.contains(result.inhomogeneous_term());

  Approximable_Reference<C_Expr> var(Concrete_Expression_Type::bounded_integer(BITS_32, UNSIGNED, OVERFLOW_WRAPS), i, 0);
  Cast_Operator<C_Expr> cast2(FP_Type, &var);
  linearize(cast2, Test_Oracle(), FP_Linear_Form_Abstract_Store(), result);

  bool ok2 = approx.contains(result.inhomogeneous_term());

  return ok1 && ok2;
}

/*
  Tests linearization of an approximable reference having more than
  one associated index.
*/
bool
test09() {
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

class Selective_Oracle final : public FP_Oracle<C_Expr, FP_Interval> {
public:
  Selective_Oracle() : delegate(FP_Interval_Abstract_Store(2)) {
    delegate.int_store.set_interval(Variable(0), FP_Interval(-2));
    delegate.int_store.set_interval(Variable(1), FP_Interval(3));
  }
  bool get_interval(dimension_type dim, FP_Interval& result) const override {
    return interval_available && delegate.get_interval(dim, result);
  }
  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>& expr,
                             FP_Interval& result) const override {
    return delegate.get_fp_constant_value(expr, result);
  }
  bool get_integer_expr_value(const Concrete_Expression<C_Expr>& expr,
                              FP_Interval& result) const override {
    return delegate.get_integer_expr_value(expr, result);
  }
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

} // namespace

BEGIN_MAIN
  DO_TEST(test01);
  DO_TEST(test02);
  DO_TEST(test03);
  DO_TEST(test04);
  DO_TEST(test05);
  DO_TEST(test06);
  DO_TEST(test07);
  DO_TEST(test08);
  DO_TEST(test09);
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
END_MAIN
