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


using Opposite = Opposite_Floating_Point_Expression<ITV, Descriptor>;

ITV
closed_interval(Boundary lower, Boundary upper) {
  ITV interval(lower);
  interval.join_assign(upper);
  return interval;
}

bool
closed_interval_is(const ITV& actual, mpq_class lower, mpq_class upper) {
  // GMP rational equality requires canonical operands, including halves whose
  // numerator is even.  Canonicalize this independent expected-value oracle.
  lower.canonicalize();
  upper.canonicalize();
  return !actual.is_empty() && actual.is_bounded()
    && !actual.lower_is_open() && !actual.upper_is_open()
    && exact(actual.lower()) == lower && exact(actual.upper()) == upper;
}

bool
opposite_singleton_signs() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  for (int twice_value : {-14, -3, -2, 0, 2, 3, 14}) {
    const Boundary value = static_cast<Boundary>(twice_value) / 2;
    Opposite expression(new Constant(value, value));
    Form result(ITV(17));
    if (!expression.linearize(store, symbolic, result)
        || result.space_dimension() != 0 || !result.OK()
        || !closed_interval_is(result.inhomogeneous_term(),
                               mpq_class(-twice_value, 2),
                               mpq_class(-twice_value, 2)))
      return false;
  }
  return true;
}

bool
opposite_interval_endpoint_reversal() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  const std::array<std::array<int, 2>, 4> twice_bounds = {{{{-10, -4}},
    {{-6, 8}}, {{0, 14}}, {{-3, 5}}}};
  for (const auto& bounds : twice_bounds) {
    const Boundary lower = static_cast<Boundary>(bounds[0]) / 2;
    const Boundary upper = static_cast<Boundary>(bounds[1]) / 2;
    Opposite expression(new Constant(lower, upper));
    Form result;
    // Negation is order reversing: the exact interval is [-upper,-lower].
    if (!expression.linearize(store, symbolic, result)
        || result.space_dimension() != 0 || !result.OK()
        || !closed_interval_is(result.inhomogeneous_term(),
                               mpq_class(-bounds[1], 2),
                               mpq_class(-bounds[0], 2)))
      return false;
  }
  return true;
}

bool
opposite_variable_coefficients() {
  Box<ITV> store(3);
  const std::map<dimension_type, Form> symbolic;
  for (dimension_type i = 0; i != 3; ++i)
    store.set_interval(Variable(i), closed_interval(-3, 5));
  for (dimension_type i = 0; i != 3; ++i) {
    Opposite expression(new Legacy_Variable(i));
    Form result(ITV(17));
    if (!expression.linearize(store, symbolic, result)
        || result.space_dimension() != i + 1 || !result.OK()
        || !closed_interval_is(result.inhomogeneous_term(), 0, 0))
      return false;
    for (dimension_type j = 0; j <= i; ++j) {
      const mpq_class coefficient(j == i ? -1 : 0);
      if (!closed_interval_is(result.coefficient(Variable(j)),
                              coefficient, coefficient))
        return false;
    }
  }
  return true;
}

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

bool
opposite_symbolic_interval_coefficients() {
  const Variable A(0), B(1), C(2);
  const Box<ITV> store = symbolic_opposite_store();
  std::map<dimension_type, Form> symbolic;
  symbolic.emplace(0, symbolic_opposite_input());
  Opposite expression(new Legacy_Variable(0));
  Form result;
  if (!expression.linearize(store, symbolic, result)
      || result.space_dimension() != 3 || !result.OK()
      || !closed_interval_is(result.inhomogeneous_term(), -3, 2)
      || !closed_interval_is(result.coefficient(A), 0, 0)
      || !closed_interval_is(result.coefficient(B), 1, 4)
      || !closed_interval_is(result.coefficient(C), -5, -2))
    return false;
  // Evaluate the returned form with exact rational arithmetic at literal
  // store points, including all endpoint choices of the original coefficients.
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
      for (int constant : {-2, 3})
        for (int b_coefficient : {-4, -1})
          for (int c_coefficient : {2, 5}) {
            const mpq_class expected(-constant - b_coefficient*b
                                     - c_coefficient*c);
            if (lower > expected || expected > upper)
              return false;
          }
    }
  }
  return true;
}

bool
opposite_nested_involution() {
  const Box<ITV> store = symbolic_opposite_store();
  std::map<dimension_type, Form> symbolic;
  const Form input = symbolic_opposite_input();
  symbolic.emplace(0, input);
  // Every node is separately allocated and transferred to precisely one owner.
  Opposite expression(new Opposite(new Legacy_Variable(0)));
  Form result;
  return expression.linearize(store, symbolic, result) && result == input
    && result.OK() && symbolic.at(0) == input;
}

bool
opposite_propagates_zero_divisor_failure() {
  const Box<ITV> store(0);
  const std::map<dimension_type, Form> symbolic;
  for (int nesting : {1, 2}) {
    Legacy_Expression* child = unavailable_quotient();
    if (nesting == 2)
      child = new Opposite(child);
    Opposite expression(child);
    Form result(ITV(17));
    // Failed output is unspecified: inspect only the returned failure status.
    if (expression.linearize(store, symbolic, result))
      return false;
  }
  return true;
}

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

class Counted_Constant final : public Constant {
public:
  Counted_Constant(Boundary lower, Boundary upper, unsigned& count)
    : Constant(lower, upper), destroyed_(count) {
  }

  ~Counted_Constant() override {
    ++destroyed_;
  }

private:
  unsigned& destroyed_;
};

class Counted_Opposite final : public Opposite {
public:
  Counted_Opposite(Legacy_Expression* operand, unsigned& count)
    : Opposite(operand), destroyed_(count) {
  }

  ~Counted_Opposite() override {
    ++destroyed_;
  }

private:
  unsigned& destroyed_;
};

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
    ok = left.linearize(store, symbolic, first)
      && right.linearize(store, symbolic, second)
      && closed_interval_is(first.inhomogeneous_term(), 2, 2)
      && closed_interval_is(second.inhomogeneous_term(), -5, -3)
      && destroyed == 0;
    left.m_swap(right);
    ok = left.linearize(store, symbolic, first)
      && right.linearize(store, symbolic, second)
      && closed_interval_is(first.inhomogeneous_term(), -5, -3)
      && closed_interval_is(second.inhomogeneous_term(), 2, 2)
      && destroyed == 0 && ok;
    Parma_Polyhedra_Library::swap(left, right);
    ok = left.linearize(store, symbolic, first)
      && right.linearize(store, symbolic, second)
      && closed_interval_is(first.inhomogeneous_term(), 2, 2)
      && closed_interval_is(second.inhomogeneous_term(), -5, -3)
      && destroyed == 0 && ok;
  }
  if (!ok || destroyed != 2)
    return false;
  {
    Opposite nested(new Opposite(new Counted_Constant(-3, 5, destroyed)));
    Form result;
    ok = nested.linearize(store, symbolic, result)
      && closed_interval_is(result.inhomogeneous_term(), -3, 5)
      && destroyed == 2;
  }
  return ok && destroyed == 3;
}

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
      return left->linearize(store, symbolic, first)
        && right->linearize(store, symbolic, second)
        && parent.linearize(store, symbolic, difference)
        && first.OK() && second.OK() && difference.OK()
        && first.space_dimension() == 0 && second.space_dimension() == 0
        && closed_interval_is(first.inhomogeneous_term(),
                              left_value, left_value)
        && closed_interval_is(second.inhomogeneous_term(),
                              right_value, right_value)
        // Subtraction includes rounding-error intervals; require enclosure.
        && encloses(difference, mpq_class(left_value - right_value))
        && leaves_destroyed == 0 && opposites_destroyed == 0;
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
END_MAIN
