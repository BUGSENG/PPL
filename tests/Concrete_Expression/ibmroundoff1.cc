/* Test modeled IBM HFP rounding against exact hexadecimal quantization.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include "C_Expr_defs.hh"
#include <array>

namespace {

/*! @satisfies PPL-SPEC-001740 */
using ITV = FP_Interval;
/*! @satisfies PPL-SPEC-001740 */
using Form = Linear_Form<ITV>;

/*! @satisfies PPL-SPEC-001740 */
mpq_class
power16(int exponent) {
  mpq_class result(1);
  if (exponent < 0) {
    result.get_den() <<= static_cast<unsigned>(-4 * exponent);
  } else {
    result.get_num() <<= static_cast<unsigned>(4 * exponent);
  }
  return result;
}

/*! @satisfies PPL-SPEC-001740 */
mpq_class
exact(ITV::boundary_type value) {
  mpq_class result;
  Checked::assign_mpq_numeric_float(result, value);
  return result;
}

// Independently encode normalized HFP arithmetic: 6 or 14 hexadecimal
// fraction digits, excess-64 exponent, toward-zero rounding, and true zero
// on exponent underflow with the interruption disabled (mask bit zero).
// IBM HLASM's normalized ranges and
// z/Architecture Principles of Operation specify these characteristics.
/*! @satisfies PPL-SPEC-001740 */
mpq_class
hfp_round(const mpq_class& value, unsigned digits) {
  const bool negative = value < 0;
  mpq_class fraction = negative ? -value : value;
  if (fraction < power16(-65)) {
    return mpq_class(0);
  }
  int exponent = 0;
  while (fraction >= 1) {
    fraction /= 16;
    ++exponent;
  }
  while (fraction < mpq_class(1, 16)) {
    fraction *= 16;
    --exponent;
  }
  PPL_ASSERT(exponent >= -64 && exponent <= 63);
  fraction *= power16(static_cast<int>(digits));
  mpz_class integral;
  mpz_fdiv_q(integral.get_mpz_t(), fraction.get_num_mpz_t(),
             fraction.get_den_mpz_t());
  mpq_class result = integral * power16(exponent - static_cast<int>(digits));
  return negative ? -result : result;
}

/*! @satisfies PPL-SPEC-001740 */
class Oracle final : public FP_Oracle<C_Expr, ITV> {
public:
  Box<ITV> store;

  /*! @satisfies PPL-SPEC-001740 */
  Oracle() : store(2) {
  }

  /*! @satisfies PPL-SPEC-001740 */
  bool
  get_interval(dimension_type dim, ITV& result) const override {
    result = store.get_interval(Variable(dim));
    return true;
  }

  /*! @satisfies PPL-SPEC-001740 */
  bool
  get_fp_constant_value(const Floating_Point_Constant<C_Expr>&,
                        ITV&) const override {
    return false;
  }

  /*! @satisfies PPL-SPEC-001740 */
  bool
  get_integer_expr_value(const Concrete_Expression<C_Expr>&,
                         ITV&) const override {
    return false;
  }

  /*! @satisfies PPL-SPEC-001740 */
  bool
  get_associated_dimensions(const Approximable_Reference<C_Expr>& expr,
                            std::set<dimension_type>& result) const override {
    result = expr.dimensions;
    return true;
  }
};

/*! @satisfies PPL-SPEC-001740 */
bool
encloses(const Form& form, const mpq_class& x, const mpq_class& y,
         const mpq_class& expected) {
  if (form.overflows()) {
    return false;
  }
  mpq_class lower = exact(form.inhomogeneous_term().lower());
  mpq_class upper = exact(form.inhomogeneous_term().upper());
  const std::array<mpq_class, 2> values = {{x, y}};
  for (unsigned i = 0; i != 2; ++i) {
    const ITV& coefficient = form.coefficient(Variable(i));
    const mpq_class a = exact(coefficient.lower()) * values[i];
    const mpq_class b = exact(coefficient.upper()) * values[i];
    lower += std::min(a, b);
    upper += std::max(a, b);
  }
  return lower <= expected && expected <= upper;
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001008
*/
template <typename Format>
bool
check(bool divide, const mpq_class& x, const mpq_class& y, unsigned digits,
      bool concrete) {
  // Each input must itself be exactly representable in the modeled format.
  if (hfp_round(x, digits) != x || hfp_round(y, digits) != y) {
    return false;
  }
  const mpq_class exact_result = divide ? mpq_class(x / y) : mpq_class(x + y);
  const mpq_class expected = hfp_round(exact_result, digits);
  Oracle oracle;
  // Rational construction also exercises a coarse analyzer (float) whose
  // minimum positive value is larger than the modeled HFP minimum.
  oracle.store.set_interval(Variable(0), ITV(x));
  oracle.store.set_interval(Variable(1), ITV(y));
  const std::map<dimension_type, Form> symbolic;
  Form result;
  bool success;
  if (concrete) {
    const Concrete_Expression_Type type =
      Concrete_Expression_Type::floating_point(IBM_SINGLE);
    const Integer_Interval zero(mpz_class(0));
    const Approximable_Reference<C_Expr> lhs(type, zero, 0),
      rhs(type, zero, 1);
    const Binary_Operator<C_Expr> expression(
      type,
      divide ? Binary_Operator<C_Expr>::DIV : Binary_Operator<C_Expr>::ADD,
      &lhs, &rhs);
    success = linearize(expression, oracle, symbolic, result);
  } else if (divide) {
    Division_Floating_Point_Expression<ITV, Format> expression(
      new Variable_Floating_Point_Expression<ITV, Format>(0),
      new Variable_Floating_Point_Expression<ITV, Format>(1));
    success = expression.linearize(oracle.store, symbolic, result);
  } else {
    Sum_Floating_Point_Expression<ITV, Format> expression(
      new Variable_Floating_Point_Expression<ITV, Format>(0),
      new Variable_Floating_Point_Expression<ITV, Format>(1));
    success = expression.linearize(oracle.store, symbolic, result);
  }
  return success && encloses(result, x, y, expected);
}

/*!
  @verifies PPL-SPEC-000991
  @verifies PPL-SPEC-000994
  @verifies PPL-SPEC-000997
  @verifies PPL-SPEC-001005
  @verifies PPL-SPEC-001008
*/
template <typename Format>
bool
arithmetic(unsigned digits, bool concrete) {
  const auto rounding = fpu_get_rounding_direction();
  const mpq_class minimum = power16(-65);
  const mpq_class ulp = power16(-static_cast<int>(digits));
  for (int sign : {-1, 1}) {
    if (!check<Format>(false, mpq_class(sign, 16), sign * ulp / 64, digits,
                       concrete) ||
        !check<Format>(false, sign * (1 - ulp), sign * 2 * ulp, digits,
                       concrete) ||
        !check<Format>(false, sign * (mpq_class(1, 16) + ulp),
                       mpq_class(-sign, 16), digits, concrete) ||
        !check<Format>(true, sign * minimum, mpq_class(16), digits,
                       concrete) ||
        !check<Format>(true, mpq_class(sign, 16), mpq_class(3), digits,
                       concrete)) {
      return false;
    }
  }
  return fpu_get_rounding_direction() == rounding;
}

/*! @verifies PPL-SPEC-001740 Checks reference quantization and underflow. */
bool
specification_oracle() {
  return hfp_round(mpq_class(1, 16) + power16(-6) / 64, 6) ==
           mpq_class(1, 16) &&
         hfp_round(-mpq_class(1, 16) - power16(-14) / 64, 14) ==
           -mpq_class(1, 16) &&
         hfp_round(power16(-65) / 16, 6) == 0 &&
         hfp_round(power16(-65) / 16, 14) == 0 &&
         hfp_round(power16(-65), 6) == power16(-65) &&
         hfp_round(power16(-65), 14) == power16(-65);
}

/*!
  @verifies PPL-SPEC-000991 Compares target-adapted arithmetic with the reference.
  @verifies PPL-SPEC-000994 Exercises addition in the short format.
  @verifies PPL-SPEC-000997 Exercises division in the short format.
  @verifies PPL-SPEC-001005 Checks the owning sum against the same reference.
  @verifies PPL-SPEC-001008 Checks the owning quotient against the same reference.
*/
bool
short_arithmetic() {
  return arithmetic<float_ibm_single>(6, true) &&
         arithmetic<float_ibm_single>(6, false);
}

/*! @verifies PPL-SPEC-001005 Checks the owning sum in the long format.
    @verifies PPL-SPEC-001008 Checks the owning quotient in the long format. */
bool
long_arithmetic() {
  return arithmetic<float_ibm_double>(14, false);
}

} // namespace

BEGIN_MAIN
DO_TEST(specification_oracle);
DO_TEST(short_arithmetic);
DO_TEST(long_arithmetic);
END_MAIN
