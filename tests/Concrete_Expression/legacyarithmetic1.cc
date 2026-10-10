/* Test legacy arithmetic and cast expression instantiation and enclosures.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <type_traits>
#include <initializer_list>
#include <algorithm>

namespace {

using ITV = FP_Interval;
using Boundary = ITV::boundary_type;
using Form = Linear_Form<ITV>;
using Format = std::conditional_t<ANALYZED_FP_FORMAT == IEEE754_SINGLE,
  float_ieee754_single, std::conditional_t<ANALYZED_FP_FORMAT == IEEE754_DOUBLE,
  float_ieee754_double, float_ieee754_quad>>;

// The legacy interface must also work without a floating_point_format tag.
struct Descriptor {
  static const unsigned BASE = Format::BASE;
  static const int EXPONENT_BIAS = Format::EXPONENT_BIAS;
  static const unsigned MANTISSA_BITS = Format::MANTISSA_BITS;
};

using Constant = Constant_Floating_Point_Expression<ITV, Descriptor>;

mpq_class exact(ITV::boundary_type value) {
  mpq_class result;
  Checked::assign_mpq_numeric_float(result, value);
  return result;
}

bool encloses(const Form& form, const mpq_class& expected) {
  const ITV& interval = form.inhomogeneous_term();
  return form.space_dimension() == 0 && !interval.is_empty()
    && interval.is_bounded() && exact(interval.lower()) <= expected
    && expected <= exact(interval.upper());
}

bool sums() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  for (int first : {-3, 0, 3}) {
    for (int second : {-2, 0, 2}) {
      const Boundary first_value = static_cast<Boundary>(first);
      const Boundary second_value = static_cast<Boundary>(second);
      Sum_Floating_Point_Expression<ITV, Descriptor> expression(
        new Constant(first_value, first_value),
        new Constant(second_value, second_value));
      Form result;
      if (!expression.linearize(store, symbolic, result)
          || !encloses(result, mpq_class(first + second))) {
        return false;
      }
    }
  }
  return true;
}

bool differences() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  for (int first : {-3, 0, 3}) {
    for (int second : {-2, 0, 2}) {
      const Boundary first_value = static_cast<Boundary>(first);
      const Boundary second_value = static_cast<Boundary>(second);
      Difference_Floating_Point_Expression<ITV, Descriptor> expression(
        new Constant(first_value, first_value),
        new Constant(second_value, second_value));
      Form result;
      if (!expression.linearize(store, symbolic, result)
          || !encloses(result, mpq_class(first - second))) {
        return false;
      }
    }
  }
  return true;
}

bool casts() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  for (int numerator : {-3, -1, 0, 1, 3}) {
    const Boundary value = static_cast<Boundary>(numerator)/2;
    Cast_Floating_Point_Expression<ITV, Descriptor> expression(
      new Constant(value, value));
    Form result;
    if (!expression.linearize(store, symbolic, result)
        || !encloses(result, mpq_class(numerator, 2))) {
      return false;
    }
  }
  Cast_Floating_Point_Expression<ITV, Descriptor> expression(
    new Constant(Boundary(-1.5), Boundary(2.5)));
  Form result;
  return expression.linearize(store, symbolic, result)
    && encloses(result, mpq_class(-3, 2))
    && encloses(result, mpq_class(5, 2));
}

bool divisions() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  for (int numerator : {-3, 0, 3}) {
    for (int denominator : {-2, 2, 7}) {
      const Boundary numerator_value = static_cast<Boundary>(numerator);
      const Boundary denominator_value = static_cast<Boundary>(denominator);
      Division_Floating_Point_Expression<ITV, Descriptor> expression(
        new Constant(numerator_value, numerator_value),
        new Constant(denominator_value, denominator_value));
      Form result;
      mpq_class expected(numerator, denominator);
      expected.canonicalize();
      if (!expression.linearize(store, symbolic, result)
          || !encloses(result, expected)) {
        return false;
      }
    }
  }
  for (int lower : {-1, 0}) {
    Division_Floating_Point_Expression<ITV, Descriptor> expression(
      new Constant(1, 1), new Constant(static_cast<Boundary>(lower), 0));
    Form result;
    if (expression.linearize(store, symbolic, result)) {
      return false;
    }
  }
  return true;
}



using Legacy_Expression = Floating_Point_Expression<ITV, Descriptor>;
using Quotient = Division_Floating_Point_Expression<ITV, Descriptor>;
using Legacy_Variable = Variable_Floating_Point_Expression<ITV, Descriptor>;

Legacy_Expression*
unavailable_quotient() {
  // A zero denominator cannot produce a finite affine linearization.
  return new Quotient(new Constant(1, 1), new Constant(0, 0));
}

bool
rejects_invalid_arithmetic(const Legacy_Expression& expression) {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  Form result(ITV(17));
  // Result is unspecified on failure; inspect only the reported status.
  return !expression.linearize(store, symbolic, result);
}

bool
sum_rejects_left_zero_divisor() {
  Sum_Floating_Point_Expression<ITV, Descriptor> expression(
    unavailable_quotient(), new Constant(2, 2));
  return rejects_invalid_arithmetic(expression);
}

bool
sum_rejects_right_zero_divisor() {
  Sum_Floating_Point_Expression<ITV, Descriptor> expression(
    new Constant(2, 2), unavailable_quotient());
  return rejects_invalid_arithmetic(expression);
}

bool
difference_rejects_left_zero_divisor() {
  Difference_Floating_Point_Expression<ITV, Descriptor> expression(
    unavailable_quotient(), new Constant(2, 2));
  return rejects_invalid_arithmetic(expression);
}

bool
difference_rejects_right_zero_divisor() {
  Difference_Floating_Point_Expression<ITV, Descriptor> expression(
    new Constant(2, 2), unavailable_quotient());
  return rejects_invalid_arithmetic(expression);
}

bool
multiplication_rejects_left_zero_divisor() {
  Multiplication_Floating_Point_Expression<ITV, Descriptor> expression(
    unavailable_quotient(), new Constant(2, 2));
  return rejects_invalid_arithmetic(expression);
}

bool
multiplication_rejects_right_zero_divisor() {
  Multiplication_Floating_Point_Expression<ITV, Descriptor> expression(
    new Constant(2, 2), unavailable_quotient());
  return rejects_invalid_arithmetic(expression);
}

bool
division_rejects_invalid_numerator() {
  Quotient expression(unavailable_quotient(), new Constant(2, 2));
  return rejects_invalid_arithmetic(expression);
}

bool
division_rejects_invalid_denominator() {
  Quotient expression(new Constant(2, 2), unavailable_quotient());
  return rejects_invalid_arithmetic(expression);
}

bool
multiplication_unbounded_stores() {
  const Box<ITV> store(2);
  const std::map<dimension_type, Form> symbolic;
  Multiplication_Floating_Point_Expression<ITV, Descriptor> expression(
    new Legacy_Variable(0), new Legacy_Variable(1));
  Form result(ITV(17));
  // With both factors unbounded the supported interval-size strategy cannot
  // obtain a finite affine result. No failed-result payload is examined.
  return !expression.linearize(store, symbolic, result);
}

bool
symbolic_variable_substitution() {
  const Variable A(0);
  const Variable B(1);
  Box<ITV> store(2);
  ITV a_range(Boundary(-1));
  a_range.join_assign(Boundary(5));
  ITV b_range(Boundary(-1));
  b_range.join_assign(Boundary(2));
  store.set_interval(A, a_range);
  store.set_interval(B, b_range);
  Form known_a(B);
  known_a *= ITV(2);
  known_a += ITV(1);
  std::map<dimension_type, Form> symbolic;
  symbolic.emplace(0, known_a);
  Difference_Floating_Point_Expression<ITV, Descriptor> expression(
    new Legacy_Variable(0), new Legacy_Variable(1));
  Form result;
  if (!expression.linearize(store, symbolic, result)
      || !result.OK() || result.overflows()
      || result.coefficient(A) != ITV(0)) {
    return false;
  }
  // A=2B+1 makes A-B=B+1. Evaluate the returned enclosure at literal points
  // in exact rationals rather than calling its intervalization helper.
  for (const int b : {-1, 0, 2}) {
    mpq_class lower = exact(result.inhomogeneous_term().lower());
    mpq_class upper = exact(result.inhomogeneous_term().upper());
    for (dimension_type i = 0; i != result.space_dimension(); ++i) {
      mpq_class value(b);
      if (i == 0) {
        value = 2*b + 1;
      }
      const ITV& coefficient = result.coefficient(Variable(i));
      const mpq_class first = exact(coefficient.lower())*value;
      const mpq_class second = exact(coefficient.upper())*value;
      lower += std::min(first, second);
      upper += std::max(first, second);
    }
    const mpq_class expected(b + 1);
    if (lower > expected || expected > upper) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(sums);
  DO_TEST(differences);
  DO_TEST(casts);
  DO_TEST(divisions);
  DO_TEST(sum_rejects_left_zero_divisor);
  DO_TEST(sum_rejects_right_zero_divisor);
  DO_TEST(difference_rejects_left_zero_divisor);
  DO_TEST(difference_rejects_right_zero_divisor);
  DO_TEST(multiplication_rejects_left_zero_divisor);
  DO_TEST(multiplication_rejects_right_zero_divisor);
  DO_TEST(division_rejects_invalid_numerator);
  DO_TEST(division_rejects_invalid_denominator);
  DO_TEST(multiplication_unbounded_stores);
  DO_TEST(symbolic_variable_substitution);
END_MAIN
