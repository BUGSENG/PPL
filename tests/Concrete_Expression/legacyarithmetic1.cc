/* Test legacy arithmetic and cast expression instantiation and enclosures.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <type_traits>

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

} // namespace

BEGIN_MAIN
  DO_TEST(sums);
  DO_TEST(differences);
  DO_TEST(casts);
  DO_TEST(divisions);
END_MAIN
