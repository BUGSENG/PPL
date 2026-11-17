/* Test Box::maximize(const Linear_Expression&, ...)
   and Box::minimize(const Linear_Expression&, ...).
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
#include <cmath>
#include <type_traits>
#include <vector>

namespace {

// Decode a finite native binary value without using the PPL conversions
// exercised by the optimizer, or narrowing a long double through double.
/*!
  @verifies PPL-SPEC-001032
*/
template <typename Boundary>
mpq_class
represented_value(const Boundary& value) {
  if constexpr (std::is_same<Boundary, mpq_class>::value) {
    return value;
  }
  else {
    static_assert(std::numeric_limits<Boundary>::radix == 2,
                  "The native boundary oracle requires a binary format.");
    if (value == 0) return 0;
    const bool negative = value < 0;
    int exponent;
    Boundary fraction = std::frexp(negative ? -value : value, &exponent);
    mpz_class bits(0);
    const int digits = std::numeric_limits<Boundary>::digits;
    for (int i = 0; i != digits; ++i) {
      bits <<= 1;
      fraction = std::ldexp(fraction, 1);
      if (fraction >= 1) {
        ++bits;
        fraction -= 1;
      }
    }
    mpq_class result(negative ? -bits : bits);
    if (exponent >= digits) {
      result.get_num() <<= static_cast<unsigned>(exponent - digits);
    }
    else {
      result.get_den() <<= static_cast<unsigned>(digits - exponent);
    }
    result.canonicalize();
    return result;
  }
}

/*!
  @verifies PPL-SPEC-001032
*/
mpq_class
coefficient_value(const Coefficient& value) {
  mpq_class result;
  assign_r(result, value, ROUND_NOT_NEEDED);
  return result;
}

/*!
  @verifies PPL-SPEC-001032
*/
bool
check_attained_witness(const TBox& box, const Linear_Expression& expr,
                       const Generator& g, const mpq_class& expected) {
  if (!g.is_point() || g.divisor() <= 0
      || g.space_dimension() > box.space_dimension()) return false;
  mpq_class objective = coefficient_value(expr.inhomogeneous_term());
  const mpq_class divisor = coefficient_value(g.divisor());
  for (dimension_type i = 0; i != box.space_dimension(); ++i) {
    const Variable var(i);
    const mpq_class coordinate = i < g.space_dimension()
      ? coefficient_value(g.coefficient(var))/divisor : mpq_class(0);
    const auto& interval = box.get_interval(var);
    if (!interval.lower_is_boundary_infinity()) {
      const mpq_class lower = represented_value(interval.lower());
      if (coordinate < lower
          || (coordinate == lower && interval.lower_is_open())) return false;
    }
    if (!interval.upper_is_boundary_infinity()) {
      const mpq_class upper = represented_value(interval.upper());
      if (coordinate > upper
          || (coordinate == upper && interval.upper_is_open())) return false;
    }
    if (i < expr.space_dimension()) {
      objective += coefficient_value(expr.coefficient(var))*coordinate;
    }
  }
  return objective == expected
    && box.relation_with(g).implies(Poly_Gen_Relation::subsumes());
}

/*!
  @verifies PPL-SPEC-001032
*/
bool
check_optimum(const TBox& box, const Linear_Expression& expr, bool maximize,
              const mpq_class& expected, bool expected_included) {
  Coefficient num(17), den(19);
  bool included = !expected_included;
  const bool success = maximize
    ? box.maximize(expr, num, den, included)
    : box.minimize(expr, num, den, included);
  nout << (maximize ? "supremum" : "infimum") << " = " << num
       << '/' << den << ", included=" << included
       << "; expected " << expected
       << ", included=" << expected_included << endl;
  if (!success || den <= 0 || included != expected_included
      || coefficient_value(num) != expected*coefficient_value(den)) {
    return false;
  }
  // Also check a feasible point when the extremum is attained. The
  // value-only checks above cover nonattained extrema as well.
  if (expected_included) {
    Generator g(point());
    included = false;
    const bool witness_success = maximize
      ? box.maximize(expr, num, den, included, g)
      : box.minimize(expr, num, den, included, g);
    print_generator(g);
    nout << endl;
    if (!witness_success || !included || den <= 0
        || coefficient_value(num) != expected*coefficient_value(den)
        || !check_attained_witness(box, expr, g, expected)) return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001032
*/
bool
check_scaled_coordinate(const TBox& box, int scale, int offset) {
  const Variable A(0);
  const auto& interval = box.get_interval(A);
  const mpq_class lower = represented_value(interval.lower());
  const mpq_class upper = represented_value(interval.upper());
  const Linear_Expression expr(scale*A + offset);
  const bool positive = scale > 0;
  return check_optimum(box, expr, false,
                       scale*(positive ? lower : upper) + offset,
                       !(positive ? interval.lower_is_open()
                                  : interval.upper_is_open()))
    && check_optimum(box, expr, true,
                     scale*(positive ? upper : lower) + offset,
                     !(positive ? interval.upper_is_open()
                                : interval.lower_is_open()));
}

/*! @verifies PPL-SPEC-001032 */
bool
universe_nonconstant_objective_is_unbounded() {
  Variable x1(0);
  Variable x2(1);

  TBox box(2);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  bool ok = !box.maximize(x1-2*x2, num, den, included, g);

  if (!ok)
    return false;

  ok = !box.minimize(x1-2*x2, num, den, included, g);

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
empty_shape_has_no_optimum() {
  Variable x1(0);
  Variable x2(1);

  TBox box(2, EMPTY);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  bool ok = !box.maximize(-10*x1-6*x2+4, num, den, included, g);

  if (!ok)
    return false;

  ok = !box.minimize(-10*x1-6*x2+4, num, den, included, g);

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
zero_dimensional_zero_objective_has_point_witness() {

  TBox box(0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le;
  bool ok = box.maximize(le, num, den, included, g)
    && num == 0 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(le, num, den, included, g)
    && num == 0 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
nonnegative_sum_has_attained_minimum() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(B >= 1);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(A + B);
  bool ok = !box.maximize(le, num, den, included, g);

  if (!ok)
    return false;

  ok = box.minimize(le, num, den, included, g)
    && num == 2 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
nonpositive_difference_has_attained_maximum() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A <= 0);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(A - B);
  bool ok = box.maximize(le, num, den, included, g)
    && num == 0 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  ok = !box.minimize(le, num, den, included, g);

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
nonpositive_three_axis_expression_has_attained_maximum() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A <= 0);
  box.add_constraint(B <= 0);
  box.add_constraint(C >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(A + B - C);
  bool ok = box.maximize(le, num, den, included, g)
    && num == 0 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  ok = !box.minimize(le, num, den, included, g);

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
scaled_fractional_coordinate_ignores_open_independent_interval() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(3*A == 1);
  box.add_constraint(B < 5);
  box.add_constraint(B > 0);

  print_constraints(box, "*** box ***");

  // Optimize the represented interval: floating endpoints surrounding 1/3
  // need not give exactly 4, and their openness determines attainment.
  return check_scaled_coordinate(box, 12, 0);
}

/*! @verifies PPL-SPEC-001032 */
bool
scaled_fractional_coordinate_ignores_unbounded_independent_axis() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(3*A == 1);
  box.add_constraint(B > 0);

  print_constraints(box, "*** box ***");

  return check_scaled_coordinate(box, 12, 0);
}

/*! @verifies PPL-SPEC-001032 */
bool
free_objective_coordinates_prevent_both_extrema() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(A + B - C + 2*E - 2*D);
  bool ok = !box.maximize(le, num, den, included, g)
    && ! box.minimize(le, num, den, included, g);

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
constant_objective_has_equal_attained_extrema() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  TBox box(5);
  box.add_constraint(A >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(Linear_Expression(3));
  bool ok = box.maximize(le, num, den, included, g)
    && num == 3 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(le, num, den, included, g)
    && num == 3 && den == 1 && included
    && g.is_point()
    && g.divisor() == 1;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
reject_minimum_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(2);

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(z);

  try {
    // This is an incorrect use of the method
    // Box::minimize(le, num, den, included, g): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the BOXS.
    box.minimize(le, num, den, included, g);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001032 */
bool
reject_maximum_expression_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box(2);

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression le(z);

  try {
    // This is an incorrect use of the method
    // Box::maximize(le, num, den, included, g): it is illegal
    // to apply it to an expression whose space dimension is
    // greater than the space dimension of the BOXS.
    box.maximize(le, num, den, included, g);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001032 */
bool
optimize_coordinate_with_negative_constant() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 5);
  box.add_constraint(B <= 3);
  box.add_constraint(B >= -5);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(A-2, num, den, included)
    && num == 3 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(A-2, num, den, included)
    && num == -1 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
optimize_coordinate_with_positive_constant() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 5);
  box.add_constraint(B <= 3);
  box.add_constraint(B >= -5);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(A+2, num, den, included)
    && num == 7 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(A+2, num, den, included)
    && num == 3 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
optimize_negated_coordinate_with_positive_constant() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 100);
  box.add_constraint(B <= 55);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(-A+2, num, den, included)
    && num == 2 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(-A+2, num, den, included)
    && num == -98 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
optimize_negated_coordinate_with_negative_constant() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 100);
  box.add_constraint(B <= 55);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(-A-2, num, den, included)
    && num == -2 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(-A-2, num, den, included)
    && num == -102 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
optimize_difference_with_negative_constant() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 5);
  box.add_constraint(B <= 3);
  box.add_constraint(B >= -5);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(A - B - 2, num, den, included)
    && num == 8 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(A - B - 2, num, den, included)
    && num == -4 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
optimize_difference_with_positive_constant() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 5);
  box.add_constraint(B <= 3);
  box.add_constraint(B >= -5);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(A - B + 2, num, den, included)
    && num == 12 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(A - B + 2, num, den, included)
    && num == 0 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
optimize_reversed_difference_with_positive_constant() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 100);
  box.add_constraint(B <= 55);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(-A + B + 2, num, den, included)
    && num == 57 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(-A + B + 2, num, den, included)
    && num == -98 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001032 */
bool
optimize_reversed_difference_with_negative_constant() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);
  box.add_constraint(A <= 100);
  box.add_constraint(B <= 55);
  box.add_constraint(B >= 0);

  print_constraints(box, "*** box ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = box.maximize(-A + B - 2, num, den, included)
    && num == 53 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = box.minimize(-A + B - 2, num, den, included)
    && num == -102 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

// Coordinates absent from the objective still need a feasible value in
// the returned witness, including when their intervals exclude zero.
/*! @verifies PPL-SPEC-001032 */
bool
optimization_witness_assigns_feasible_values_to_unused_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);
  Variable G(6);

  TBox box(8);
  box.add_constraint(2*A >= 1);
  box.add_constraint(2*A <= 3);
  // Closed lower endpoint, excluding zero.
  box.add_constraint(4*B >= 1);
  box.add_constraint(4*B <= 3);
  // Open lower endpoint and closed upper endpoint.
  box.add_constraint(4*C > 1);
  box.add_constraint(4*C <= 3);
  // Two open finite endpoints.
  box.add_constraint(4*D > 1);
  box.add_constraint(4*D < 3);
  // Half-lines excluding zero, with open and closed endpoints.
  box.add_constraint(4*E > 1);
  box.add_constraint(4*F <= -1);
  box.add_constraint(4*G < -1);
  // The last coordinate is unconstrained and may be zero.
  const Linear_Expression expr(2*A + 3);

  print_constraints(box, "*** box ***");
  for (unsigned direction = 0; direction != 2; ++direction) {
    const bool maximize = direction != 0;
    Coefficient num;
    Coefficient den;
    bool included = false;
    Generator g(point());
    const bool success = maximize
      ? box.maximize(expr, num, den, included, g)
      : box.minimize(expr, num, den, included, g);
    nout << (maximize ? "maximum" : "minimum") << " witness: ";
    print_generator(g);
    nout << endl;
    const int expected = maximize ? 6 : 4;
    if (!success || !included || den <= 0 || num != expected*den
        || !g.is_point()
        || !box.relation_with(g).implies(Poly_Gen_Relation::subsumes())
        || (2*g.coefficient(A) + 3*g.divisor())*den != num*g.divisor()) {
      return false;
    }
  }
  return true;
}

// Enumerate endpoints and midpoints in the closure of a bounded box. Linear
// extrema occur at vertices; midpoints also detect attainment on faces whose
// inactive coordinates have open endpoints. This avoids the optimizer's
// coefficient-sign selection rule in the expected-result calculation.
/*!
  @verifies PPL-SPEC-001032
*/
bool
check_finite_grid(const TBox& box, const Linear_Expression& expr) {
  const dimension_type dimension = box.space_dimension();
  std::vector<mpq_class> lower(dimension), upper(dimension);
  unsigned samples = 1;
  for (dimension_type i = 0; i != dimension; ++i) {
    const auto& interval = box.get_interval(Variable(i));
    if (interval.lower_is_boundary_infinity()
        || interval.upper_is_boundary_infinity()) return false;
    lower.at(i) = represented_value(interval.lower());
    upper.at(i) = represented_value(interval.upper());
    samples *= 3;
  }
  mpq_class minimum, maximum;
  bool minimum_included = false, maximum_included = false;
  for (unsigned sample = 0; sample != samples; ++sample) {
    unsigned position = sample;
    mpq_class value = coefficient_value(expr.inhomogeneous_term());
    bool member = true;
    for (dimension_type i = 0; i != dimension; ++i) {
      const unsigned choice = position % 3;
      position /= 3;
      const auto& interval = box.get_interval(Variable(i));
      mpq_class coordinate;
      if (choice == 0) {
        coordinate = lower.at(i);
        member = member && !interval.lower_is_open();
      }
      else if (choice == 1) {
        coordinate = (lower.at(i) + upper.at(i))/2;
      }
      else {
        coordinate = upper.at(i);
        member = member && !interval.upper_is_open();
      }
      if (i < expr.space_dimension()) {
        value += coefficient_value(expr.coefficient(Variable(i)))*coordinate;
      }
    }
    if (sample == 0 || value < minimum) {
      minimum = value;
      minimum_included = member;
    }
    else if (value == minimum) minimum_included = minimum_included || member;
    if (sample == 0 || value > maximum) {
      maximum = value;
      maximum_included = member;
    }
    else if (value == maximum) maximum_included = maximum_included || member;
  }
  return check_optimum(box, expr, false, minimum, minimum_included)
    && check_optimum(box, expr, true, maximum, maximum_included);
}

/*! @verifies PPL-SPEC-001032 */
bool
finite_corner_and_face_optima() {
  const Variable A(0), B(1);
  // All endpoints are dyadic, hence exact in each registered boundary type.
  for (unsigned opens = 0; opens != 16; ++opens) {
    TBox box(2);
    box.add_constraint((opens & 1) ? 4*A > -3 : 4*A >= -3);
    box.add_constraint((opens & 2) ? 2*A < 3 : 2*A <= 3);
    box.add_constraint((opens & 4) ? 2*B > -1 : 2*B >= -1);
    box.add_constraint((opens & 8) ? 4*B < 5 : 4*B <= 5);
    print_constraints(box, "*** finite box ***");
    for (const auto& expr : {Linear_Expression(A), Linear_Expression(-B),
                            Linear_Expression(3*A - 2*B + 1),
                            Linear_Expression(-2*A + 3*B - 1),
                            Linear_Expression(7)}) {
      if (!check_finite_grid(box, expr)) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001032 */
bool
active_endpoint_openness_history() {
  const Variable A(0), B(1);
  TBox box(2);
  box.add_constraint(4*A >= 1);
  box.add_constraint(4*A <= 3);
  box.add_constraint(B > 1);
  box.add_constraint(B < 3);
  if (!check_scaled_coordinate(box, 12, 2)
      || !check_scaled_coordinate(box, -12, -2)) return false;
  box.add_constraint(4*A > 1);
  if (!check_scaled_coordinate(box, 12, 2)
      || !check_scaled_coordinate(box, -12, -2)) return false;
  box.add_constraint(4*A < 3);
  if (!check_scaled_coordinate(box, 12, 2)
      || !check_scaled_coordinate(box, -12, -2)) return false;
  box.topological_closure_assign();
  return check_scaled_coordinate(box, 12, 2)
    && check_scaled_coordinate(box, -12, -2);
}

/*! @verifies PPL-SPEC-001032 */
bool
constant_objectives_over_open_and_unbounded_coordinates() {
  const Variable A(0), B(1), C(2);
  TBox box(3);
  box.add_constraint(A > 0);
  box.add_constraint(A < 1);
  box.add_constraint(B > 2);
  box.add_constraint(C < -1);
  print_constraints(box, "*** open product with half-lines ***");
  for (int constant : {0, 7, -3}) {
    const Linear_Expression expr(constant);
    if (!check_optimum(box, expr, false, mpq_class(constant), true)
        || !check_optimum(box, expr, true, mpq_class(constant), true)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001032
*/
bool
check_failure_sentinels(const TBox& box, const Linear_Expression& expr) {
  const Generator sentinel = point(7*Variable(0) - 5*Variable(1), 3);
  for (bool maximize : {false, true}) {
    for (bool original_included : {false, true}) {
      Coefficient num(17), den(19);
      bool included = original_included;
      Generator g(sentinel);
      const bool success = maximize
        ? box.maximize(expr, num, den, included, g)
        : box.minimize(expr, num, den, included, g);
      nout << "failure preserves outputs: maximize=" << maximize
           << ", included=" << original_included
           << ", success=" << success << endl;
      if (success || num != 17 || den != 19
          || included != original_included || g != sentinel) return false;
      const bool value_success = maximize
        ? box.maximize(expr, num, den, included)
        : box.minimize(expr, num, den, included);
      if (value_success || num != 17 || den != 19
          || included != original_included) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001032 */
bool
unbounded_objective_history_preserves_failure_outputs() {
  const Variable A(0), B(1);
  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(A <= 3);
  box.add_constraint(B == -2);
  box.unconstrain(B);
  if (!check_scaled_coordinate(box, 2, -1)
      || !check_failure_sentinels(box, B)) return false;
  box.add_constraint(B >= -2);
  box.add_constraint(B <= 2);
  if (!check_finite_grid(box, A - B)) return false;
  box.unconstrain(A);
  return check_failure_sentinels(box, A - B);
}

/*! @verifies PPL-SPEC-001032 */
bool
empty_objective_history_preserves_failure_outputs() {
  const Variable A(0), B(1);
  TBox box(2);
  box.add_constraint(A > 0);
  box.add_constraint(A < 1);
  box.add_constraint(A <= 0);
  // Query before explicitly asking is_empty(): exercise lazy empty detection.
  if (!check_failure_sentinels(box, A + B)
      || !check_failure_sentinels(box, Linear_Expression(5))) return false;
  return check_failure_sentinels(TBox(0, EMPTY), Linear_Expression(0))
    && check_failure_sentinels(TBox(2, EMPTY), A - B);
}

} // namespace

BEGIN_MAIN
  DO_TEST(universe_nonconstant_objective_is_unbounded);
  DO_TEST(empty_shape_has_no_optimum);
  DO_TEST(zero_dimensional_zero_objective_has_point_witness);
  DO_TEST(nonnegative_sum_has_attained_minimum);
  DO_TEST(nonpositive_difference_has_attained_maximum);
  DO_TEST(nonpositive_three_axis_expression_has_attained_maximum);
  DO_TEST_MAY_OVERFLOW_IF_INEXACT(scaled_fractional_coordinate_ignores_open_independent_interval, TBox);
  DO_TEST_MAY_OVERFLOW_IF_INEXACT(scaled_fractional_coordinate_ignores_unbounded_independent_axis, TBox);
  DO_TEST(free_objective_coordinates_prevent_both_extrema);
  DO_TEST(constant_objective_has_equal_attained_extrema);
  DO_TEST(reject_minimum_expression_outside_space);
  DO_TEST(reject_maximum_expression_outside_space);
  DO_TEST(optimize_coordinate_with_negative_constant);
  DO_TEST(optimize_coordinate_with_positive_constant);
  DO_TEST(optimize_negated_coordinate_with_positive_constant);
  DO_TEST(optimize_negated_coordinate_with_negative_constant);
  DO_TEST(optimize_difference_with_negative_constant);
  DO_TEST(optimize_difference_with_positive_constant);
  DO_TEST(optimize_reversed_difference_with_positive_constant);
  DO_TEST(optimize_reversed_difference_with_negative_constant);
  DO_TEST(optimization_witness_assigns_feasible_values_to_unused_coordinates);
  DO_TEST(finite_corner_and_face_optima);
  DO_TEST(active_endpoint_openness_history);
  DO_TEST(constant_objectives_over_open_and_unbounded_coordinates);
  DO_TEST(unbounded_objective_history_preserves_failure_outputs);
  DO_TEST(empty_objective_history_preserves_failure_outputs);
END_MAIN
