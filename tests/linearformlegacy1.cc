/* Testing Linear_Form on floating point intervals.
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

#include "ppl-config.h"
#ifndef ANALYZER_FP_FORMAT
#if PPL_SUPPORTED_FLOAT
#define ANALYZER_FP_FORMAT float
#define ANALYZED_FP_FORMAT IEEE754_SINGLE
#elif PPL_SUPPORTED_DOUBLE
#define ANALYZER_FP_FORMAT double
#define ANALYZED_FP_FORMAT IEEE754_DOUBLE
#elif PPL_SUPPORTED_LONG_DOUBLE
#define ANALYZER_FP_FORMAT long_double
#define ANALYZED_FP_FORMAT IEEE754_QUAD
#endif
#endif

#ifdef ANALYZER_FP_FORMAT
#include "ppl_test.hh"
#include "Concrete_Expression/C_Expr_defs.hh"
#include <cmath>
#include <initializer_list>
#include <set>
#include <limits>

namespace {

using namespace Parma_Polyhedra_Library::IO_Operators;

// Test operator-=(FP_Linear_Form& f1, const FP_Linear_Form& f2):
// in this case the dimension of f2 is strictly greater than
// the dimension of f1.
/*! @verifies PPL-SPEC-000929 */
bool
subtract_higher_dimensional_linear_form() {
  Variable A(0);
  Variable B(1);

  FP_Linear_Form f;
  FP_Linear_Form f1 = A;
  FP_Linear_Form f2 = B;

  f1 += f.coefficient(A);
  f1 -= f2;

  FP_Linear_Form known_result = A - FP_Linear_Form(B);

  bool ok = (f1 == known_result);

  nout << "*** known_result ***" << endl
       << known_result << endl;

  return ok;
}

/*! @verifies PPL-SPEC-000928
    @verifies PPL-SPEC-000930 */
bool
variable_and_linear_form_addition_overloads_agree() {
  Variable A(15);
  Variable B(0);

  FP_Linear_Form f1 = A;
  FP_Linear_Form f2 = B;

  FP_Linear_Form known_result1 = f1 + f2;

  bool ok1 = (FP_Linear_Form(A) + B == known_result1)
    && (B + FP_Linear_Form(A) == known_result1)
    && (A + FP_Linear_Form(B) == known_result1)
    && (FP_Linear_Form(B) + A == known_result1)
    && (FP_Linear_Form(B) + FP_Linear_Form(A) == known_result1);

  nout << "*** known_result1 ***" << endl
       << known_result1 << endl;

  FP_Linear_Form known_result2 = f1 + f1;

  bool ok2 = (FP_Linear_Form(A) + A == known_result2)
    && (A + FP_Linear_Form(A) == known_result2)
    && (A + FP_Linear_Form(A) == known_result2)
    && (FP_Linear_Form(A) + A == known_result2)
    && (FP_Linear_Form(A) + FP_Linear_Form(A) == known_result2);

  nout << "*** known_result2 ***" << endl
       << known_result2 << endl;

  return ok1 && ok2;
}

/*! @verifies PPL-SPEC-000929
    @verifies PPL-SPEC-000930 */
bool
variable_and_linear_form_subtraction_overloads_agree() {
  Variable A(15);
  Variable B(10);

  FP_Linear_Form f1 = A;
  FP_Linear_Form f2 = B;

  FP_Linear_Form known_result1 = f1 - f2;

  bool ok1 = (FP_Linear_Form(A) - B == known_result1)
    && (A - FP_Linear_Form(B) == known_result1)
    && (FP_Linear_Form(A) - FP_Linear_Form(B) == known_result1);

  nout << "*** known_result1 ***" << endl
       << known_result1 << endl;

  FP_Linear_Form known_result2 = f2 - f1;

  bool ok2 = (FP_Linear_Form(B) - A == known_result2)
    && (B - FP_Linear_Form(A) == known_result2)
    && (FP_Linear_Form(B) - FP_Linear_Form(A) == known_result2);

  nout << "*** known_result2 ***" << endl
       << known_result2 << endl;

  FP_Linear_Form known_result3 = f1 - f1;

  bool ok3 = (FP_Linear_Form(A) - A == known_result3)
    && (A - FP_Linear_Form(A) == known_result3)
    && (FP_Linear_Form(A) - FP_Linear_Form(A) == known_result3);

  nout << "*** known_result3 ***" << endl
       << known_result3 << endl;

  return ok1 && ok2 && ok3;
}

// Test operator+=(FP_Linear_Form& f1, const FP_Linear_Form& f2):
// in this case the dimension of f2 is strictly greater than
// the dimension of f1.
/*! @verifies PPL-SPEC-000928 */
bool
add_higher_dimensional_linear_form() {
  Variable A(0);
  Variable B(1);

  FP_Linear_Form f1 = A;
  FP_Linear_Form f2 = B;
  f1 += f2;

  FP_Linear_Form known_result = FP_Linear_Form(A) + B;

  bool ok = (f1 == known_result);

  nout << "*** known_result ***" << endl
       << known_result << endl;

  return ok;
}

// Test operator+=(FP_Linear_Form& f, Variable v):
// in this case the dimension of v is strictly greater than
// the dimension of f.
/*! @verifies PPL-SPEC-000930
    @verifies PPL-SPEC-000932 */
bool
add_variable_to_fractionally_scaled_linear_form() {
  Variable A(0);
  Variable B(1);

  FP_Linear_Form f = A;
  FP_Interval x(FP_Interval::boundary_type(2));
  x /= FP_Interval(FP_Interval::boundary_type(3));
  f *= x;

  FP_Linear_Form known_result = f + B;

  f += B;

  bool ok = (f == known_result);

  nout << "*** known_result ***" << endl
       << known_result << endl;

  return ok;
}

/*! @verifies PPL-SPEC-000923
    @verifies PPL-SPEC-000924
    @verifies PPL-SPEC-000928
    @verifies PPL-SPEC-000932 */
bool
construct_sparse_high_index_linear_combination() {
  Variable A(0);
  Variable B(1);
  Variable C(16);
  Variable D(120);

  FP_Linear_Form f = A + 2*B + 16*C + 120*D;

  FP_Linear_Form known_result = A;
  known_result += FP_Interval(2) * FP_Linear_Form(B);
  known_result += FP_Interval(16) * FP_Linear_Form(C);
  known_result += FP_Interval(120) * FP_Linear_Form(D);

  bool ok = (f == known_result);

  nout << "*** known_result ***" << endl
       << known_result << endl;

  return ok;
}

// Tests operator==(const Linear_Form<C>& x, const Linear_Form<C>& y).
/*! @verifies PPL-SPEC-000931
    @verifies PPL-SPEC-000934 */
bool
unequal_linear_forms_remain_distinct_after_constant_addition() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  FP_Linear_Form f1 = A;
  FP_Linear_Form f2;
  bool known_result = false;

  bool result1 = (f1 == f2);

  f2 += FP_Interval(FP_Interval::boundary_type(1));
  bool result2 = (f1 == f2);

  bool result3 = (f2 == f1);

  f1 += FP_Interval(FP_Interval::boundary_type(1));
  bool result4 = (f2 == f1);

  nout << "*** known_result ***" << endl
       << known_result << endl;

  return (known_result == (result1 || result2 || result3 || result4));
}


// Tests overflows of space dimension.
/*! @verifies PPL-SPEC-000923
    @verifies PPL-SPEC-000926
    @verifies PPL-SPEC-000930 */
bool
reject_linear_form_dimension_overflow() {
  FP_Linear_Form f;
  Variable A(f.max_space_dimension());

  bool ok1 = false;
  try {
    f = FP_Linear_Form(A);
  }
  catch(std::length_error&) {
      nout << "Overflow in Linear_Form(const Variable v)." << endl;
      ok1 = true;
  }

  bool ok2 = false;
  try {
    f += A;
  }
  catch(std::length_error&) {
      nout << "Overflow in operator+=(Linear_Form<C>& f, const Variable v)."
           << endl;
      ok2 = true;
  }

  bool ok3 = false;
  try {
    f -= A;
  }
  catch(std::length_error&) {
      nout << "Overflow in operator-=(Linear_Form<C>& f, const Variable v)."
           << endl;
      Variable B(1);
      Variable C(2);
      FP_Linear_Form g(B);
      g -= C;
      ok3 = true;
  }

  FP_Linear_Form g;
  bool ok4 = false;
  try {
    g = f - A;
  }
  catch(std::length_error&) {
      nout << "Overflow in operator-(Linear_Form<C>& f, const Variable v)."
           << endl;
      ok4 = true;
  }

  bool ok5 = false;
  try {
    g = A - f;
  }
  catch(std::length_error&) {
      nout << "Overflow in operator-(const Variable v, Linear_Form<C>& f)."
           << endl;
      ok5 = true;
  }

  bool ok6 = false;
  try {
    g = A + f;
  }
  catch(std::length_error&) {
      nout << "Overflow in operator+(const Variable v, Linear_Form<C>& f)."
           << endl;
      ok6 = true;
  }

  return ok1 && ok2 && ok3 && ok4 && ok5 && ok6;
}

/*! @verifies PPL-SPEC-000936 */
bool
finite_linear_form_overflow_detection() {
  Variable A(0);
  FP_Linear_Form f;
  bool ok1 = !f.overflows();
  f += A;
  bool ok2 = !f.overflows();
  FP_Interval max(std::numeric_limits<ANALYZER_FP_FORMAT>::max());
  f *= max;
  f *= max;
  bool ok3 = f.overflows();
  return ok1 && ok2 && ok3;
}

/*! @verifies PPL-SPEC-000926
    @verifies PPL-SPEC-000928
    @verifies PPL-SPEC-000929 */
bool
canceled_coefficients_preserve_declared_space_dimension() {
  Variable x5(5);
  Variable x2(2);
  FP_Interval x5_coefficient;
  x5_coefficient.lower() = FP_Interval::boundary_type(2);
  x5_coefficient.upper() = FP_Interval::boundary_type(3);
  FP_Interval inhomogeneous_term;
  inhomogeneous_term.lower() = FP_Interval::boundary_type(4);
  inhomogeneous_term.upper() = FP_Interval::boundary_type(8);
  FP_Linear_Form lf(x2);
  lf = -lf;
  lf += FP_Linear_Form(x2);
  FP_Linear_Form lx5(x5);
  lx5 *= x5_coefficient;
  lf += lx5;
  return lf.space_dimension() == 6;
}



/*!
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
FP_Interval
bounded_coefficient(FP_Interval::boundary_type lower,
                    FP_Interval::boundary_type upper) {
  FP_Interval result(lower);
  result.join_assign(upper);
  return result;
}

/*!
  @verifies PPL-SPEC-000933
  @verifies PPL-SPEC-000940
  @verifies PPL-SPEC-000941
*/
bool
literal_coefficient(const FP_Interval& actual,
                    FP_Interval::boundary_type lower,
                    FP_Interval::boundary_type upper) {
  return actual.OK() && !actual.is_empty() && actual.is_bounded()
    && actual.lower() == lower && actual.upper() == upper
    && !actual.lower_is_open() && !actual.upper_is_open();
}

// The largest coefficient magnitude is 3 and the constant magnitude is 4.
// These powers are literal relative-error units for the named FP formats.
/*!
  @verifies PPL-SPEC-000941
*/
bool
format_error_bounds(Floating_Point_Format format, int exponent) {
  using Boundary = FP_Interval::boundary_type;
  const Variable A(0);
  const Variable B(1);
  FP_Linear_Form form(A);
  form *= bounded_coefficient(Boundary(-3), Boundary(2));
  form += bounded_coefficient(Boundary(-1), Boundary(4));
  FP_Linear_Form result(B);
  result *= FP_Interval(Boundary(7));
  result += FP_Interval(Boundary(9));
  form.relative_error(format, result);
  const Boundary unit = std::ldexp(Boundary(1), exponent);
  return form.OK() && result.OK() && result.space_dimension() == 1
    && literal_coefficient(result.coefficient(A), -3*unit, 3*unit)
    && literal_coefficient(result.inhomogeneous_term(), -4*unit, 4*unit);
}

/*! @verifies PPL-SPEC-000941 */
bool
half_relative_error_bounds() {
  // Binary16 has 11 significant bits, hence relative error at most 2^-10.
  return format_error_bounds(IEEE754_HALF, -10);
}

/*! @verifies PPL-SPEC-000941 */
bool
ibm_relative_error_bounds() {
  // A six-digit hexadecimal significand has the worst relative unit 16^-5.
  return format_error_bounds(IBM_SINGLE, -20);
}

/*! @verifies PPL-SPEC-000941 */
bool
extended_relative_error_bounds() {
  // The Intel extended significand has 64 bits, hence relative unit 2^-63.
  return format_error_bounds(INTEL_DOUBLE_EXTENDED, -63);
}

/*!
  @verifies PPL-SPEC-000940
*/
class Affine_Interval_Oracle final : public FP_Oracle<C_Expr, FP_Interval> {
public:
  Box<FP_Interval> intervals;
  std::set<dimension_type> unavailable;
  /*!
    @verifies PPL-SPEC-000940
  */
  explicit Affine_Interval_Oracle(dimension_type dimension)
    : intervals(dimension) {}
  /*! \brief
    Supply an available in-range coordinate from the interval store.

    \return
    False for an unavailable or out-of-range coordinate; true after
    supplying its interval.

    \param dimension
    Coordinate to query.

    \param[out] result
    Destination for the interval on success; unchanged on refusal.

    @verifies PPL-SPEC-000940
  */
  bool get_interval(dimension_type dimension, FP_Interval& result)
      const override {
    if (unavailable.count(dimension) != 0
        || dimension >= intervals.space_dimension()) {
      return false;
    }
    result = intervals.get_interval(Variable(dimension));
    return true;
  }
  /*! \brief
    Refuse an unsupported oracle query without changing its output.

    The unnamed input and output arguments are deliberately ignored.

    \return
    False; this fixture supplies no answer to this query.

    @verifies PPL-SPEC-000940
  */
  bool get_fp_constant_value(const Floating_Point_Constant<C_Expr>&,
                             FP_Interval&) const override {
    return false;
  }
  /*! \brief
    Refuse an unsupported oracle query without changing its output.

    The unnamed input and output arguments are deliberately ignored.

    \return
    False; this fixture supplies no answer to this query.

    @verifies PPL-SPEC-000940
  */
  bool get_integer_expr_value(const Concrete_Expression<C_Expr>&,
                              FP_Interval&) const override {
    return false;
  }
  /*! \brief
    Refuse an unsupported oracle query without changing its output.

    The unnamed input and output arguments are deliberately ignored.

    \return
    False; this fixture supplies no answer to this query.

    @verifies PPL-SPEC-000940
  */
  bool get_associated_dimensions(const Approximable_Reference<C_Expr>&,
                                std::set<dimension_type>&) const override {
    return false;
  }
};

/*! @verifies PPL-SPEC-000940 */
bool
intervalize_signed_endpoints() {
  using Boundary = FP_Interval::boundary_type;
  const Variable A(0);
  const Variable B(1);
  Affine_Interval_Oracle oracle(2);
  oracle.intervals.set_interval(A,
    bounded_coefficient(Boundary(-2), Boundary(1)));
  oracle.intervals.set_interval(B,
    bounded_coefficient(Boundary(1), Boundary(3)));
  FP_Linear_Form form(A);
  form *= FP_Interval(Boundary(2));
  form -= B;
  form += FP_Interval(Boundary(-3));
  FP_Interval result;
  // The extrema of -3+2A-B are -10 at (-2,3) and -2 at (1,1).
  return form.intervalize(oracle, result)
    && literal_coefficient(result, Boundary(-10), Boundary(-2));
}

/*! @verifies PPL-SPEC-000940 */
bool
intervalize_uncertain_coefficients() {
  using Boundary = FP_Interval::boundary_type;
  const Variable A(0);
  const Variable B(1);
  Affine_Interval_Oracle oracle(2);
  oracle.intervals.set_interval(A,
    bounded_coefficient(Boundary(-2), Boundary(1)));
  oracle.intervals.set_interval(B,
    bounded_coefficient(Boundary(1), Boundary(4)));
  FP_Linear_Form form(A);
  form *= bounded_coefficient(Boundary(-2), Boundary(3));
  FP_Linear_Form second(B);
  second *= bounded_coefficient(Boundary(-3), Boundary(-1));
  form += second;
  form += bounded_coefficient(Boundary(-1), Boundary(2));
  FP_Interval result;
  // Independent products are [-6,4] and [-12,-1], plus [-1,2]: [-19,5].
  return form.intervalize(oracle, result)
    && literal_coefficient(result, Boundary(-19), Boundary(5));
}

/*! @verifies PPL-SPEC-000940 */
bool
intervalize_unavailable_coordinates() {
  const Variable A(0);
  const Variable B(1);
  const Variable C(2);
  FP_Linear_Form form(A);
  form += B;
  form -= C;
  const FP_Linear_Form saved(form);
  for (const dimension_type missing : {dimension_type(0), dimension_type(2)}) {
    Affine_Interval_Oracle oracle(3);
    oracle.unavailable.insert(missing);
    FP_Interval result(7);
    // No value of result is promised after the oracle refuses information.
    if (form.intervalize(oracle, result) || form != saved) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000933 */
bool
coefficientwise_signed_division() {
  using Boundary = FP_Interval::boundary_type;
  const Variable A(0);
  const Variable B(1);
  FP_Linear_Form original(A);
  original *= FP_Interval(Boundary(-4));
  FP_Linear_Form second(B);
  second *= FP_Interval(Boundary(8));
  original += second;
  original += bounded_coefficient(Boundary(2), Boundary(5));
  FP_Linear_Form positive(original);
  positive /= bounded_coefficient(Boundary(2), Boundary(4));
  FP_Linear_Form negative(original);
  negative /= bounded_coefficient(Boundary(-4), Boundary(-2));
  return positive.OK() && negative.OK()
    && literal_coefficient(positive.coefficient(A), Boundary(-2), Boundary(-1))
    && literal_coefficient(positive.coefficient(B), Boundary(2), Boundary(4))
    && literal_coefficient(positive.inhomogeneous_term(), Boundary(0.5),
                           Boundary(2.5))
    && literal_coefficient(negative.coefficient(A), Boundary(1), Boundary(2))
    && literal_coefficient(negative.coefficient(B), Boundary(-4), Boundary(-2))
    && literal_coefficient(negative.inhomogeneous_term(), Boundary(-2.5),
                           Boundary(-0.5));
}

/*! @verifies PPL-SPEC-000934 */
bool
zero_tail_equality_histories() {
  const Variable A(0);
  const Variable C(2);
  FP_Linear_Form short_form(A);
  short_form += FP_Interval(1);
  FP_Linear_Form long_form(short_form);
  long_form += C;
  long_form -= C;
  if (short_form != long_form || long_form != short_form) {
    return false;
  }
  long_form += C;
  if (short_form == long_form || long_form == short_form) {
    return false;
  }
  long_form -= C;
  long_form += FP_Interval(1);
  return short_form != long_form && long_form != short_form
    && short_form.OK() && long_form.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(subtract_higher_dimensional_linear_form);
  DO_TEST(variable_and_linear_form_addition_overloads_agree);
  DO_TEST(variable_and_linear_form_subtraction_overloads_agree);
  DO_TEST(add_higher_dimensional_linear_form);
  DO_TEST(add_variable_to_fractionally_scaled_linear_form);
  DO_TEST(construct_sparse_high_index_linear_combination);
  DO_TEST(unequal_linear_forms_remain_distinct_after_constant_addition);
  DO_TEST(reject_linear_form_dimension_overflow);
  DO_TEST(finite_linear_form_overflow_detection);
  DO_TEST(canceled_coefficients_preserve_declared_space_dimension);
  DO_TEST(half_relative_error_bounds);
  DO_TEST(ibm_relative_error_bounds);
  DO_TEST(extended_relative_error_bounds);
  DO_TEST(intervalize_signed_endpoints);
  DO_TEST(intervalize_uncertain_coefficients);
  DO_TEST(intervalize_unavailable_coordinates);
  DO_TEST(coefficientwise_signed_division);
  DO_TEST(zero_tail_equality_histories);
END_MAIN

#else
int main(){return 77;}
#endif
