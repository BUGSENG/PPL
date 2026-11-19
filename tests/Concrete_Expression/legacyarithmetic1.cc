/* Test legacy arithmetic and cast expression instantiation and enclosures.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <type_traits>
#include <initializer_list>
#include <algorithm>
#include <array>

namespace {

/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001001
  @verifies PPL-SPEC-001002
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
  @verifies PPL-SPEC-001015
*/
using ITV = FP_Interval;
/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001002
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
  @verifies PPL-SPEC-001015
*/
using Boundary = ITV::boundary_type;
/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001001
  @verifies PPL-SPEC-001002
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
  @verifies PPL-SPEC-001015
*/
using Form = Linear_Form<ITV>;
/* @verifies PPL-SPEC-001010
   @verifies PPL-SPEC-001012 */
using Format = std::conditional_t<
  ANALYZED_FP_FORMAT == IEEE754_SINGLE, float_ieee754_single,
  std::conditional_t<ANALYZED_FP_FORMAT == IEEE754_DOUBLE,
                     float_ieee754_double, float_ieee754_quad>>;

// The legacy interface must also work without a floating_point_format tag.
/*!
  @verifies PPL-SPEC-001002
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
struct Descriptor {
  static const unsigned BASE = Format::BASE;
  static const int EXPONENT_BIAS = Format::EXPONENT_BIAS;
  static const unsigned MANTISSA_BITS = Format::MANTISSA_BITS;
};

/*!
  @verifies PPL-SPEC-001001
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
*/
using Constant = Constant_Floating_Point_Expression<ITV, Descriptor>;

/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001001
  @verifies PPL-SPEC-001002
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
  @verifies PPL-SPEC-001015
*/
mpq_class
exact(ITV::boundary_type value) {
  mpq_class result;
  Checked::assign_mpq_numeric_float(result, value);
  return result;
}

/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001001
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
*/
bool
encloses(const Form& form, const mpq_class& expected) {
  const ITV& interval = form.inhomogeneous_term();
  return form.space_dimension() == 0 && !interval.is_empty() &&
         interval.is_bounded() && exact(interval.lower()) <= expected &&
         expected <= exact(interval.upper());
}

/*! @verifies PPL-SPEC-001005 Exercises the owning floating-expression
 * interface. */
bool
sums() {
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
      if (!expression.linearize(store, symbolic, result) ||
          !encloses(result, mpq_class(first + second))) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001006 Exercises the owning floating-expression
 * interface. */
bool
differences() {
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
      if (!expression.linearize(store, symbolic, result) ||
          !encloses(result, mpq_class(first - second))) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001004 Exercises the owning floating-expression
 * interface. */
bool
casts() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  for (int numerator : {-3, -1, 0, 1, 3}) {
    const Boundary value = static_cast<Boundary>(numerator) / 2;
    Cast_Floating_Point_Expression<ITV, Descriptor> expression(
      new Constant(value, value));
    Form result;
    if (!expression.linearize(store, symbolic, result) ||
        !encloses(result, mpq_class(numerator, 2))) {
      return false;
    }
  }
  Cast_Floating_Point_Expression<ITV, Descriptor> expression(
    new Constant(Boundary(-1.5), Boundary(2.5)));
  Form result;
  return expression.linearize(store, symbolic, result) &&
         encloses(result, mpq_class(-3, 2)) &&
         encloses(result, mpq_class(5, 2));
}

/*! @verifies PPL-SPEC-001008 Exercises the owning floating-expression
 * interface. */
bool
divisions() {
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
      if (!expression.linearize(store, symbolic, result) ||
          !encloses(result, expected)) {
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

/*!
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
using Legacy_Expression = Floating_Point_Expression<ITV, Descriptor>;
/*!
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
using Quotient = Division_Floating_Point_Expression<ITV, Descriptor>;
/*!
  @verifies PPL-SPEC-001002
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001009
  @verifies PPL-SPEC-001015
*/
using Legacy_Variable = Variable_Floating_Point_Expression<ITV, Descriptor>;

/*!
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
Legacy_Expression*
unavailable_quotient() {
  // A zero denominator cannot produce a finite affine linearization.
  return new Quotient(new Constant(1, 1), new Constant(0, 0));
}

/*!
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
bool
rejects_invalid_arithmetic(const Legacy_Expression& expression) {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  Form result(ITV(17));
  // Result is unspecified on failure; inspect only the reported status.
  return !expression.linearize(store, symbolic, result);
}

/*! @verifies PPL-SPEC-001005 Exercises the owning floating-expression
 * interface. */
bool
sum_rejects_left_zero_divisor() {
  Sum_Floating_Point_Expression<ITV, Descriptor> expression(
    unavailable_quotient(), new Constant(2, 2));
  return rejects_invalid_arithmetic(expression);
}

/*! @verifies PPL-SPEC-001005 Exercises the owning floating-expression
 * interface. */
bool
sum_rejects_right_zero_divisor() {
  Sum_Floating_Point_Expression<ITV, Descriptor> expression(
    new Constant(2, 2), unavailable_quotient());
  return rejects_invalid_arithmetic(expression);
}

/*! @verifies PPL-SPEC-001006 Exercises the owning floating-expression
 * interface. */
bool
difference_rejects_left_zero_divisor() {
  Difference_Floating_Point_Expression<ITV, Descriptor> expression(
    unavailable_quotient(), new Constant(2, 2));
  return rejects_invalid_arithmetic(expression);
}

/*! @verifies PPL-SPEC-001006 Exercises the owning floating-expression
 * interface. */
bool
difference_rejects_right_zero_divisor() {
  Difference_Floating_Point_Expression<ITV, Descriptor> expression(
    new Constant(2, 2), unavailable_quotient());
  return rejects_invalid_arithmetic(expression);
}

/*! @verifies PPL-SPEC-001007 Exercises the owning floating-expression
 * interface. */
bool
multiplication_rejects_left_zero_divisor() {
  Multiplication_Floating_Point_Expression<ITV, Descriptor> expression(
    unavailable_quotient(), new Constant(2, 2));
  return rejects_invalid_arithmetic(expression);
}

/*! @verifies PPL-SPEC-001007 Exercises the owning floating-expression
 * interface. */
bool
multiplication_rejects_right_zero_divisor() {
  Multiplication_Floating_Point_Expression<ITV, Descriptor> expression(
    new Constant(2, 2), unavailable_quotient());
  return rejects_invalid_arithmetic(expression);
}

/*! @verifies PPL-SPEC-001008 Exercises the owning floating-expression
 * interface. */
bool
division_rejects_invalid_numerator() {
  Quotient expression(unavailable_quotient(), new Constant(2, 2));
  return rejects_invalid_arithmetic(expression);
}

/*! @verifies PPL-SPEC-001008 Exercises the owning floating-expression
 * interface. */
bool
division_rejects_invalid_denominator() {
  Quotient expression(new Constant(2, 2), unavailable_quotient());
  return rejects_invalid_arithmetic(expression);
}

/*! @verifies PPL-SPEC-001007 Exercises the owning floating-expression
 * interface. */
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

/*! @verifies PPL-SPEC-001002 Exercises the owning floating-expression
 * interface. */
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
  if (!expression.linearize(store, symbolic, result) || !result.OK() ||
      result.overflows() || result.coefficient(A) != ITV(0)) {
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
        value = 2 * b + 1;
      }
      const ITV& coefficient = result.coefficient(Variable(i));
      const mpq_class first = exact(coefficient.lower()) * value;
      const mpq_class second = exact(coefficient.upper()) * value;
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

/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001009
*/
using Opposite = Opposite_Floating_Point_Expression<ITV, Descriptor>;

/*!
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
ITV
closed_interval(Boundary lower, Boundary upper) {
  ITV interval(lower);
  interval.join_assign(upper);
  return interval;
}

/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001001
  @verifies PPL-SPEC-001003
  @verifies PPL-SPEC-001009
  @verifies PPL-SPEC-001015
*/
bool
closed_interval_is(const ITV& actual, mpq_class lower, mpq_class upper) {
  // GMP rational equality requires canonical operands, including halves whose
  // numerator is even.  Canonicalize this independent expected-value oracle.
  lower.canonicalize();
  upper.canonicalize();
  return !actual.is_empty() && actual.is_bounded() &&
         !actual.lower_is_open() && !actual.upper_is_open() &&
         exact(actual.lower()) == lower && exact(actual.upper()) == upper;
}

/*! @verifies PPL-SPEC-001003 Exercises the owning floating-expression
 * interface. */
bool
opposite_singleton_signs() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  for (int twice_value : {-14, -3, -2, 0, 2, 3, 14}) {
    const Boundary value = static_cast<Boundary>(twice_value) / 2;
    Opposite expression(new Constant(value, value));
    Form result(ITV(17));
    if (!expression.linearize(store, symbolic, result) ||
        result.space_dimension() != 0 || !result.OK() ||
        !closed_interval_is(result.inhomogeneous_term(),
                            mpq_class(-twice_value, 2),
                            mpq_class(-twice_value, 2))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001003 Exercises the owning floating-expression
 * interface. */
bool
opposite_interval_endpoint_reversal() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  const std::array<std::array<int, 2>, 4> twice_bounds = {
    {{{-10, -4}}, {{-6, 8}}, {{0, 14}}, {{-3, 5}}}};
  for (const auto& bounds : twice_bounds) {
    const Boundary lower = static_cast<Boundary>(bounds[0]) / 2;
    const Boundary upper = static_cast<Boundary>(bounds[1]) / 2;
    Opposite expression(new Constant(lower, upper));
    Form result;
    // Negation is order reversing: the exact interval is [-upper,-lower].
    if (!expression.linearize(store, symbolic, result) ||
        result.space_dimension() != 0 || !result.OK() ||
        !closed_interval_is(result.inhomogeneous_term(),
                            mpq_class(-bounds[1], 2),
                            mpq_class(-bounds[0], 2))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001003 Exercises the owning floating-expression
 * interface. */
bool
opposite_variable_coefficients() {
  Box<ITV> store(3);
  const std::map<dimension_type, Form> symbolic;
  for (dimension_type i = 0; i != 3; ++i) {
    store.set_interval(Variable(i), closed_interval(-3, 5));
  }
  for (dimension_type i = 0; i != 3; ++i) {
    Opposite expression(new Legacy_Variable(i));
    Form result(ITV(17));
    if (!expression.linearize(store, symbolic, result) ||
        result.space_dimension() != i + 1 || !result.OK() ||
        !closed_interval_is(result.inhomogeneous_term(), 0, 0)) {
      return false;
    }
    for (dimension_type j = 0; j <= i; ++j) {
      const mpq_class coefficient(j == i ? -1 : 0);
      if (!closed_interval_is(result.coefficient(Variable(j)), coefficient,
                              coefficient)) {
        return false;
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001003
*/
Form
symbolic_opposite_input() {
  const Variable B(1), C(2);
  Form result(B);
  result *= closed_interval(-4, -1);
  Form c(C);
  c *= closed_interval(2, 5);
  result += c;
  result += closed_interval(-2, 3);
  return result;
}

/*!
  @verifies PPL-SPEC-001003
*/
Box<ITV>
symbolic_opposite_store() {
  const Variable A(0), B(1), C(2);
  Box<ITV> store(3);
  // [-2,3]+[-4,-1]*[-2,1]+[2,5]*[-3,2] is contained in [-21,21].
  store.set_interval(A, closed_interval(-21, 21));
  store.set_interval(B, closed_interval(-2, 1));
  store.set_interval(C, closed_interval(-3, 2));
  return store;
}

/*! @verifies PPL-SPEC-001003 Exercises the owning floating-expression
 * interface. */
bool
opposite_symbolic_interval_coefficients() {
  const Variable A(0), B(1), C(2);
  const Box<ITV> store = symbolic_opposite_store();
  std::map<dimension_type, Form> symbolic;
  symbolic.emplace(0, symbolic_opposite_input());
  Opposite expression(new Legacy_Variable(0));
  Form result;
  if (!expression.linearize(store, symbolic, result) ||
      result.space_dimension() != 3 || !result.OK() ||
      !closed_interval_is(result.inhomogeneous_term(), -3, 2) ||
      !closed_interval_is(result.coefficient(A), 0, 0) ||
      !closed_interval_is(result.coefficient(B), 1, 4) ||
      !closed_interval_is(result.coefficient(C), -5, -2)) {
    return false;
  }
  // Evaluate the returned form with exact rational arithmetic at literal
  // store points, including all endpoint choices of the original
  // coefficients.
  for (int b : {-2, 0, 1}) {
    for (int c : {-3, 0, 2}) {
      mpq_class lower = exact(result.inhomogeneous_term().lower());
      mpq_class upper = exact(result.inhomogeneous_term().upper());
      for (dimension_type variable : {dimension_type(1), dimension_type(2)}) {
        const int value = variable == 1 ? b : c;
        const ITV& coefficient = result.coefficient(Variable(variable));
        const mpq_class first = exact(coefficient.lower()) * value;
        const mpq_class second = exact(coefficient.upper()) * value;
        lower += std::min(first, second);
        upper += std::max(first, second);
      }
      for (int constant : {-2, 3}) {
        for (int b_coefficient : {-4, -1}) {
          for (int c_coefficient : {2, 5}) {
            const mpq_class expected(-constant - b_coefficient * b -
                                     c_coefficient * c);
            if (lower > expected || expected > upper) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001003 Exercises the owning floating-expression
 * interface. */
bool
opposite_nested_involution() {
  const Box<ITV> store = symbolic_opposite_store();
  std::map<dimension_type, Form> symbolic;
  const Form input = symbolic_opposite_input();
  symbolic.emplace(0, input);
  // Every node is separately allocated and transferred to precisely one
  // owner.
  Opposite expression(new Opposite(new Legacy_Variable(0)));
  Form result;
  return expression.linearize(store, symbolic, result) && result == input &&
         result.OK() && symbolic.at(0) == input;
}

/*! @verifies PPL-SPEC-001003 Exercises the owning floating-expression
 * interface. */
bool
opposite_propagates_zero_divisor_failure() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  for (int nesting : {1, 2}) {
    Legacy_Expression* child = unavailable_quotient();
    if (nesting == 2) {
      child = new Opposite(child);
    }
    Opposite expression(child);
    Form result(ITV(17));
    // Failed output is unspecified: inspect only the returned failure status.
    if (expression.linearize(store, symbolic, result)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001003 Exercises the owning floating-expression
 * interface. */
bool
opposite_propagates_unbounded_symbolic_failure() {
  const Box<ITV> store(1);
  std::map<dimension_type, Form> symbolic;
  symbolic.emplace(0, Form(ITV(UNIVERSE)));
  Opposite expression(new Legacy_Variable(0));
  Form result(ITV(17));
  // The variable has an associated interval; the valid symbolic value itself
  // cannot be represented by bounded affine coefficients in this interface.
  return !expression.linearize(store, symbolic, result);
}

/* @verifies PPL-SPEC-001000
   @verifies PPL-SPEC-001009 */
class Counted_Constant final : public Constant {
public:
  /* @verifies PPL-SPEC-001000
     @verifies PPL-SPEC-001009 */
  Counted_Constant(Boundary lower, Boundary upper, unsigned& count)
    : Constant(lower, upper), destroyed_(count) {
  }

  /* @verifies PPL-SPEC-001000
     @verifies PPL-SPEC-001009 */
  ~Counted_Constant() override {
    ++destroyed_;
  }

private:
  unsigned& destroyed_;
};

/* @verifies PPL-SPEC-001000
   @verifies PPL-SPEC-001009 */
class Counted_Opposite final : public Opposite {
public:
  /* @verifies PPL-SPEC-001000
     @verifies PPL-SPEC-001009 */
  Counted_Opposite(Legacy_Expression* operand, unsigned& count)
    : Opposite(operand), destroyed_(count) {
  }

  /* @verifies PPL-SPEC-001000
     @verifies PPL-SPEC-001009 */
  ~Counted_Opposite() override {
    ++destroyed_;
  }

private:
  unsigned& destroyed_;
};

/*! @verifies PPL-SPEC-001000
    @verifies PPL-SPEC-001009 Exercises the owning floating-expression
   interface. */
bool
opposite_swap_and_unique_child_destruction() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  unsigned destroyed = 0;
  bool ok = true;
  {
    Opposite left(new Counted_Constant(-2, -2, destroyed));
    Opposite right(new Counted_Constant(3, 5, destroyed));
    Form first, second;
    ok = left.linearize(store, symbolic, first) &&
         right.linearize(store, symbolic, second) &&
         closed_interval_is(first.inhomogeneous_term(), 2, 2) &&
         closed_interval_is(second.inhomogeneous_term(), -5, -3) &&
         destroyed == 0;
    left.m_swap(right);
    ok = left.linearize(store, symbolic, first) &&
         right.linearize(store, symbolic, second) &&
         closed_interval_is(first.inhomogeneous_term(), -5, -3) &&
         closed_interval_is(second.inhomogeneous_term(), 2, 2) &&
         destroyed == 0 && ok;
    Parma_Polyhedra_Library::swap(left, right);
    ok = left.linearize(store, symbolic, first) &&
         right.linearize(store, symbolic, second) &&
         closed_interval_is(first.inhomogeneous_term(), 2, 2) &&
         closed_interval_is(second.inhomogeneous_term(), -5, -3) &&
         destroyed == 0 && ok;
  }
  if (!ok || destroyed != 2) {
    return false;
  }
  {
    Opposite nested(new Opposite(new Counted_Constant(-3, 5, destroyed)));
    Form result;
    ok = nested.linearize(store, symbolic, result) &&
         closed_interval_is(result.inhomogeneous_term(), -3, 5) &&
         destroyed == 2;
  }
  return ok && destroyed == 3;
}

/*! @verifies PPL-SPEC-001000
    @verifies PPL-SPEC-001009 Exercises the owning floating-expression
   interface. */
bool
opposite_sibling_swaps_preserve_ownership() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  unsigned leaves_destroyed = 0;
  unsigned opposites_destroyed = 0;
  bool ok;
  {
    auto* left = new Counted_Opposite(
      new Counted_Constant(3, 3, leaves_destroyed), opposites_destroyed);
    auto* right = new Counted_Opposite(
      new Counted_Constant(-7, -7, leaves_destroyed), opposites_destroyed);
    Difference_Floating_Point_Expression<ITV, Descriptor> parent(left, right);
    // The parent owns both children; these pointers are borrowed observers.
    const auto values_are = [&](int left_value, int right_value) {
      Form first, second, difference;
      return left->linearize(store, symbolic, first) &&
             right->linearize(store, symbolic, second) &&
             parent.linearize(store, symbolic, difference) && first.OK() &&
             second.OK() && difference.OK() && first.space_dimension() == 0 &&
             second.space_dimension() == 0 &&
             closed_interval_is(first.inhomogeneous_term(), left_value,
                                left_value) &&
             closed_interval_is(second.inhomogeneous_term(), right_value,
                                right_value)
             // Subtraction includes rounding-error intervals; require
             // enclosure.
             && encloses(difference, mpq_class(left_value - right_value)) &&
             leaves_destroyed == 0 && opposites_destroyed == 0;
    };
    ok = values_are(-3, 7);
    left->m_swap(*right);
    ok = values_are(7, -3) && ok;
    left->m_swap(*left);
    ok = values_are(7, -3) && ok;
    Parma_Polyhedra_Library::swap(*left, *right);
    ok = values_are(-3, 7) && ok;
    Parma_Polyhedra_Library::swap(*right, *right);
    ok = values_are(-3, 7) && ok;
  }
  return ok && leaves_destroyed == 2 && opposites_destroyed == 2;
}

// Evaluate coefficient intervals at a literal rational point without calling
// the library's intervalization or floating-point linearization helpers.
/*!
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
bool
encloses_at(const Form& form, const std::array<mpq_class, 3>& point,
            const mpq_class& expected) {
  if (!form.OK() || form.overflows() ||
      form.space_dimension() > point.size()) {
    return false;
  }
  const ITV& constant = form.inhomogeneous_term();
  if (!constant.is_bounded() || constant.is_empty()) {
    return false;
  }
  mpq_class lower = exact(constant.lower());
  mpq_class upper = exact(constant.upper());
  for (dimension_type i = 0; i != form.space_dimension(); ++i) {
    const ITV& coefficient = form.coefficient(Variable(i));
    if (!coefficient.is_bounded() || coefficient.is_empty()) {
      return false;
    }
    const mpq_class first = exact(coefficient.lower()) * point[i];
    const mpq_class second = exact(coefficient.upper()) * point[i];
    lower += std::min(first, second);
    upper += std::max(first, second);
  }
  return lower <= expected && expected <= upper;
}

/*! @verifies PPL-SPEC-001001 Exercises the owning floating-expression
 * interface. */
bool
constant_text_dyadic_and_decimal_enclosures() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  const std::array<const char*, 6> text = {
    {"-3.5", "-0.1", "0", "0.1", "1.25", "12.5"}};
  const std::array<int, 6> numerators = {{-35, -1, 0, 1, 125, 125}};
  const std::array<int, 6> denominators = {{10, 10, 1, 10, 100, 10}};
  for (std::size_t i = 0; i != text.size(); ++i) {
    Constant expression(text[i]);
    Form result(Variable(2));
    mpq_class expected(numerators[i], denominators[i]);
    expected.canonicalize();
    if (!expression.linearize(store, symbolic, result) ||
        !encloses(result, expected)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001001
    @verifies PPL-SPEC-001009 Exercises the owning floating-expression
   interface. */
bool
constant_swap_value_snapshots() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  Constant left(-3, 1), right(2, 5);
  Form before_left, before_right, after_left, after_right;
  if (!left.linearize(store, symbolic, before_left) ||
      !right.linearize(store, symbolic, before_right)) {
    return false;
  }
  left.m_swap(right);
  if (!left.linearize(store, symbolic, after_left) ||
      !right.linearize(store, symbolic, after_right) ||
      after_left != before_right || after_right != before_left) {
    return false;
  }
  Parma_Polyhedra_Library::swap(left, right);
  left.m_swap(left);
  Parma_Polyhedra_Library::swap(right, right);
  return left.linearize(store, symbolic, after_left) &&
         right.linearize(store, symbolic, after_right) &&
         after_left == before_left && after_right == before_right &&
         closed_interval_is(before_left.inhomogeneous_term(), -3, 1) &&
         closed_interval_is(before_right.inhomogeneous_term(), 2, 5);
}

/*! @verifies PPL-SPEC-001002
    @verifies PPL-SPEC-001009 Exercises the owning floating-expression
   interface. */
bool
variable_swap_rebinds_index() {
  Box<ITV> store(3);
  const std::map<dimension_type, Form> symbolic;
  Legacy_Variable left(0), right(2);
  Form first, second;
  const auto values_are = [&](dimension_type i, dimension_type j) {
    return left.linearize(store, symbolic, first) &&
           right.linearize(store, symbolic, second) &&
           first == Form(Variable(i)) && second == Form(Variable(j));
  };
  if (!values_are(0, 2)) {
    return false;
  }
  left.m_swap(right);
  if (!values_are(2, 0)) {
    return false;
  }
  Parma_Polyhedra_Library::swap(left, right);
  left.m_swap(left);
  Parma_Polyhedra_Library::swap(right, right);
  return values_are(0, 2);
}

/*!
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
  @verifies PPL-SPEC-001015
*/
Form
affine_form(dimension_type variable, int coefficient, int constant) {
  Form result{Variable(variable)};
  result *= ITV(static_cast<Boundary>(coefficient));
  result += ITV(static_cast<Boundary>(constant));
  return result;
}

/*! @verifies PPL-SPEC-001015 Exercises the owning floating-expression
 * interface. */
bool
symbolic_assignment_invalidates_dependents() {
  // Assign A:=3B+2. Existing aliases using old A must be forgotten;
  // an unrelated B-based entry remains valid. The donor is independent.
  std::map<dimension_type, Form> symbolic;
  symbolic.emplace(0, affine_form(2, 2, 1));
  symbolic.emplace(1, affine_form(0, -2, 3));
  symbolic.emplace(2, affine_form(1, 4, -1));
  symbolic.emplace(3, affine_form(0, 1, 0));
  const Form replacement = affine_form(1, 3, 2);
  const Form preserved = symbolic.at(2);
  Legacy_Variable target(0);
  target.linear_form_assign(replacement, symbolic);
  return symbolic.size() == 2 && symbolic.count(1) == 0 &&
         symbolic.count(3) == 0 && symbolic.at(0) == replacement &&
         symbolic.at(2) == preserved && replacement == affine_form(1, 3, 2);
}

/*! @verifies PPL-SPEC-001015 Exercises the owning floating-expression
 * interface. */
bool
symbolic_assignment_replaces_target_snapshot() {
  std::map<dimension_type, Form> symbolic;
  symbolic.emplace(2, affine_form(0, 2, -1));
  Form replacement = affine_form(1, -3, 4);
  const Form snapshot = replacement;
  Legacy_Variable target(2);
  target.linear_form_assign(replacement, symbolic);
  replacement += ITV(7);
  return symbolic.size() == 1 && symbolic.at(2) == snapshot &&
         replacement != snapshot;
}

/*! @verifies PPL-SPEC-001015 Exercises the owning floating-expression
 * interface. */
bool
symbolic_assignment_retains_zero_dependencies() {
  std::map<dimension_type, Form> symbolic;
  Form independent = affine_form(2, 5, -2);
  Form cancelled = affine_form(1, 3, 2);
  cancelled -= affine_form(1, 3, 0);
  symbolic.emplace(0, independent);
  symbolic.emplace(3, cancelled);
  const Form replacement(ITV(-7));
  Legacy_Variable target(1);
  target.linear_form_assign(replacement, symbolic);
  return symbolic.size() == 3 && symbolic.at(0) == independent &&
         symbolic.at(3) == cancelled && symbolic.at(1) == replacement &&
         closed_interval_is(cancelled.coefficient(Variable(1)), 0, 0);
}

/*! @verifies PPL-SPEC-001004 Exercises the owning floating-expression
 * interface. */
bool
cast_propagates_invalid_child() {
  Cast_Floating_Point_Expression<ITV, Descriptor> expression(
    unavailable_quotient());
  return rejects_invalid_arithmetic(expression);
}

/*!
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
Box<ITV>
affine_witness_store() {
  Box<ITV> store(3);
  store.set_interval(Variable(0), closed_interval(-5, 3));
  store.set_interval(Variable(1), closed_interval(-2, 2));
  store.set_interval(Variable(2), closed_interval(2, 5));
  return store;
}

/*!
  @verifies PPL-SPEC-001004
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
std::map<dimension_type, Form>
affine_witness_symbolic() {
  std::map<dimension_type, Form> symbolic;
  // A=2B-1 is consistent with the whole declared interval store.
  symbolic.emplace(0, affine_form(1, 2, -1));
  return symbolic;
}

/*! @verifies PPL-SPEC-001004 Exercises the owning floating-expression
 * interface. */
bool
cast_symbolic_affine_enclosures() {
  const Box<ITV> store = affine_witness_store();
  const auto symbolic = affine_witness_symbolic();
  Cast_Floating_Point_Expression<ITV, Descriptor> expression(
    new Legacy_Variable(0));
  Form result;
  if (!expression.linearize(store, symbolic, result)) {
    return false;
  }
  for (int twice_b = -4; twice_b <= 4; ++twice_b) {
    mpq_class b(twice_b, 2);
    b.canonicalize();
    const mpq_class a = 2 * b - 1;
    if (!encloses_at(result, {{a, b, mpq_class(3)}}, a)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001006
  @verifies PPL-SPEC-001007
  @verifies PPL-SPEC-001008
*/
template <typename Binary, typename Oracle>
bool
affine_pair_enclosures(const Oracle& operation) {
  const Box<ITV> store = affine_witness_store();
  const auto symbolic = affine_witness_symbolic();
  Binary expression(new Legacy_Variable(0), new Legacy_Variable(2));
  Form result;
  if (!expression.linearize(store, symbolic, result)) {
    return false;
  }
  for (int twice_b = -4; twice_b <= 4; ++twice_b) {
    mpq_class b(twice_b, 2);
    b.canonicalize();
    const mpq_class a = 2 * b - 1;
    for (int twice_c = 4; twice_c <= 10; ++twice_c) {
      mpq_class c(twice_c, 2);
      c.canonicalize();
      const mpq_class expected = operation(a, c);
      if (!encloses_at(result, {{a, b, c}}, expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001005 Exercises the owning floating-expression
 * interface. */
bool
sum_symbolic_affine_enclosures() {
  return affine_pair_enclosures<
    Sum_Floating_Point_Expression<ITV, Descriptor>>(
    [](const mpq_class& a, const mpq_class& c) -> mpq_class {
      return a + c;
    });
}

/*! @verifies PPL-SPEC-001006 Exercises the owning floating-expression
 * interface. */
bool
difference_symbolic_affine_enclosures() {
  return affine_pair_enclosures<
    Difference_Floating_Point_Expression<ITV, Descriptor>>(
    [](const mpq_class& a, const mpq_class& c) -> mpq_class {
      return a - c;
    });
}

/*! @verifies PPL-SPEC-001007 Exercises the owning floating-expression
 * interface. */
bool
product_bounded_variable_enclosures() {
  return affine_pair_enclosures<
    Multiplication_Floating_Point_Expression<ITV, Descriptor>>(
    [](const mpq_class& a, const mpq_class& c) -> mpq_class {
      return a * c;
    });
}

/*! @verifies PPL-SPEC-001007 Exercises the owning floating-expression
 * interface. */
bool
product_interval_factor_enclosures() {
  const Box<ITV> store(1);
  const std::map<dimension_type, Form> symbolic;
  // Include both operand orders: multiplication is commutative, although the
  // local intervalization heuristic may choose a different affine operand.
  for (int reversed : {0, 1}) {
    Multiplication_Floating_Point_Expression<ITV, Descriptor> expression(
      new Constant(reversed ? -3 : 2, reversed ? 1 : 5),
      new Constant(reversed ? 2 : -3, reversed ? 5 : 1));
    Form result;
    if (!expression.linearize(store, symbolic, result)) {
      return false;
    }
    for (int first = -3; first <= 1; ++first) {
      for (int second = 2; second <= 5; ++second) {
        if (!encloses(result, mpq_class(first * second))) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001008 Exercises the owning floating-expression
 * interface. */
bool
division_variable_positive_denominator_enclosures() {
  return affine_pair_enclosures<Quotient>(
    [](const mpq_class& a, const mpq_class& c) -> mpq_class {
      return a / c;
    });
}

/*! @verifies PPL-SPEC-001008 Exercises the owning floating-expression
 * interface. */
bool
division_variable_negative_denominator_enclosures() {
  Box<ITV> store = affine_witness_store();
  store.set_interval(Variable(2), closed_interval(-5, -2));
  const auto symbolic = affine_witness_symbolic();
  Quotient expression(new Legacy_Variable(0), new Legacy_Variable(2));
  Form result;
  if (!expression.linearize(store, symbolic, result)) {
    return false;
  }
  for (int b = -2; b <= 2; ++b) {
    for (int c = -5; c <= -2; ++c) {
      mpq_class expected(2 * b - 1, c);
      expected.canonicalize();
      if (!encloses_at(result,
                       {{mpq_class(2 * b - 1), mpq_class(b), mpq_class(c)}},
                       expected)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001008 Exercises the owning floating-expression
 * interface. */
bool
division_zero_crossing_variable_rejection() {
  const auto symbolic = affine_witness_symbolic();
  for (const auto& endpoints :
       std::array<std::array<int, 2>, 3>{{{{-1, 1}}, {{-1, 0}}, {{0, 1}}}}) {
    Box<ITV> store = affine_witness_store();
    store.set_interval(Variable(2),
                       closed_interval(static_cast<Boundary>(endpoints[0]),
                                       static_cast<Boundary>(endpoints[1])));
    Quotient expression(new Legacy_Variable(0), new Legacy_Variable(2));
    Form result(ITV(17));
    // No specified output is inspected when a possible zero divisor rejects.
    if (expression.linearize(store, symbolic, result)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001000
  @verifies PPL-SPEC-001009
*/
template <typename Binary>
bool
binary_swap_ownership(const mpq_class& first_value,
                      const mpq_class& second_value) {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  unsigned destroyed = 0;
  bool ok;
  {
    Binary left(new Counted_Constant(2, 2, destroyed),
                new Counted_Constant(3, 3, destroyed));
    Binary right(new Counted_Constant(-4, -4, destroyed),
                 new Counted_Constant(2, 2, destroyed));
    Form first, second, current_left, current_right;
    ok = left.linearize(store, symbolic, first) &&
         right.linearize(store, symbolic, second) &&
         encloses(first, first_value) && encloses(second, second_value);
    left.m_swap(right);
    ok = left.linearize(store, symbolic, current_left) &&
         right.linearize(store, symbolic, current_right) &&
         current_left == second && current_right == first && destroyed == 0 &&
         ok;
    Parma_Polyhedra_Library::swap(left, right);
    left.m_swap(left);
    Parma_Polyhedra_Library::swap(right, right);
    ok = left.linearize(store, symbolic, current_left) &&
         right.linearize(store, symbolic, current_right) &&
         current_left == first && current_right == second && destroyed == 0 &&
         ok;
  }
  return ok && destroyed == 4;
}

/*! @verifies PPL-SPEC-001000
    @verifies PPL-SPEC-001009 Exercises the owning floating-expression
   interface. */
bool
sum_swaps_preserve_values_and_ownership() {
  return binary_swap_ownership<
    Sum_Floating_Point_Expression<ITV, Descriptor>>(5, -2);
}

/*! @verifies PPL-SPEC-001000
    @verifies PPL-SPEC-001009 Exercises the owning floating-expression
   interface. */
bool
difference_swaps_preserve_values_and_ownership() {
  return binary_swap_ownership<
    Difference_Floating_Point_Expression<ITV, Descriptor>>(-1, -6);
}

/*! @verifies PPL-SPEC-001000
    @verifies PPL-SPEC-001009 Exercises the owning floating-expression
   interface. */
bool
product_swaps_preserve_values_and_ownership() {
  return binary_swap_ownership<
    Multiplication_Floating_Point_Expression<ITV, Descriptor>>(6, -8);
}

/*! @verifies PPL-SPEC-001000
    @verifies PPL-SPEC-001009 Exercises the owning floating-expression
   interface. */
bool
division_swaps_preserve_values_and_ownership() {
  return binary_swap_ownership<Quotient>(mpq_class(2, 3), -2);
}

/*! @verifies PPL-SPEC-001005
    @verifies PPL-SPEC-001007
    @verifies PPL-SPEC-001008 Exercises the owning floating-expression
   interface. */
bool
nested_affine_quotient_product_enclosures() {
  const Box<ITV> store = affine_witness_store();
  const auto symbolic = affine_witness_symbolic();
  // ((A+C)/C)*C has exact real value A+C throughout C in [2,5].
  // Repeated intervalization is allowed to lose precision, never enclosure.
  Multiplication_Floating_Point_Expression<ITV, Descriptor> expression(
    new Quotient(new Sum_Floating_Point_Expression<ITV, Descriptor>(
                   new Legacy_Variable(0), new Legacy_Variable(2)),
                 new Legacy_Variable(2)),
    new Legacy_Variable(2));
  Form result;
  if (!expression.linearize(store, symbolic, result)) {
    return false;
  }
  for (int b = -2; b <= 2; ++b) {
    for (int c = 2; c <= 5; ++c) {
      if (!encloses_at(result,
                       {{mpq_class(2 * b - 1), mpq_class(b), mpq_class(c)}},
                       mpq_class(2 * b - 1 + c))) {
        return false;
      }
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
DO_TEST(opposite_singleton_signs);
DO_TEST(opposite_interval_endpoint_reversal);
DO_TEST(opposite_variable_coefficients);
DO_TEST(opposite_symbolic_interval_coefficients);
DO_TEST(opposite_nested_involution);
DO_TEST(opposite_propagates_zero_divisor_failure);
DO_TEST(opposite_propagates_unbounded_symbolic_failure);
DO_TEST(opposite_swap_and_unique_child_destruction);
DO_TEST(opposite_sibling_swaps_preserve_ownership);
DO_TEST(constant_text_dyadic_and_decimal_enclosures);
DO_TEST(constant_swap_value_snapshots);
DO_TEST(variable_swap_rebinds_index);
DO_TEST(symbolic_assignment_invalidates_dependents);
DO_TEST(symbolic_assignment_replaces_target_snapshot);
DO_TEST(symbolic_assignment_retains_zero_dependencies);
DO_TEST(cast_propagates_invalid_child);
DO_TEST(cast_symbolic_affine_enclosures);
DO_TEST(sum_symbolic_affine_enclosures);
DO_TEST(difference_symbolic_affine_enclosures);
DO_TEST(product_bounded_variable_enclosures);
DO_TEST(product_interval_factor_enclosures);
DO_TEST(division_variable_positive_denominator_enclosures);
DO_TEST(division_variable_negative_denominator_enclosures);
DO_TEST(division_zero_crossing_variable_rejection);
DO_TEST(sum_swaps_preserve_values_and_ownership);
DO_TEST(difference_swaps_preserve_values_and_ownership);
DO_TEST(product_swaps_preserve_values_and_ownership);
DO_TEST(division_swaps_preserve_values_and_ownership);
DO_TEST(nested_affine_quotient_product_enclosures);
END_MAIN
