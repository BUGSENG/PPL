/* Test Octagonal_Shape::maximize(const Linear_Expression&, ...)
   and Octagonal_Shape::minimize(const Linear_Expression&, ...).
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
#include <limits>

namespace {

/*!
    @verifies PPL-SPEC-001160
*/
bool
optimize_positive_scaled_coordinate_with_negative_offset() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= -1);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B <= 1);
  oct.add_constraint(B >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(5*A - 1, num, den, included)
    && num == 4 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(5*A - 1, num, den, included)
    && num == -6 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;


  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
optimize_negative_scaled_coordinate_with_negative_offset() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= -1);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B <= 1);
  oct.add_constraint(B >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(-5*A - 1, num, den, included)
    && num == 4 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(-5*A - 1, num, den, included)
    && num == -6 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;


  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
optimize_negative_scaled_coordinate_with_positive_offset() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= -1);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B <= 1);
  oct.add_constraint(B >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(-5*A + 1, num, den, included)
    && num == 6 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(-5*A + 1, num, den, included)
    && num == -4 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;


  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
optimize_positive_scaled_coordinate_with_positive_offset() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A >= -1);
  oct.add_constraint(A <= 1);
  oct.add_constraint(B <= 1);
  oct.add_constraint(B >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = oct.maximize(5*A + 1, num, den, included)
    && num == 6 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = oct.minimize(5*A + 1, num, den, included)
    && num == -4 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
nonnegative_halfline_has_attained_minimum_only() {
  Variable A(0);

  TOctagonal_Shape oct(1);
  oct.add_constraint(A >= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A);
  bool ok = !oct.maximize(LE, num, den, included, g);

  if (!ok)
    return false;

  ok = oct.minimize(LE, num, den, included, g)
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

/*!
    @verifies PPL-SPEC-001160
*/
bool
nonpositive_halfline_has_attained_maximum_only() {
  Variable A(0);

  TOctagonal_Shape oct(1);
  oct.add_constraint(A <= 0);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A);

  bool ok = oct.maximize(LE, num, den, included, g)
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

  ok = !oct.minimize(LE, num, den, included, g);

  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
weighted_fractional_objective_returns_exact_optimal_points() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(2*A >= 1);
  oct.add_constraint(B >= 1);
  oct.add_constraint(2*A <= 3);
  oct.add_constraint(B <= 4);

  print_constraints(oct, "*** oct ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A + 4*B - 1);

  bool ok_max = oct.maximize(LE, num, den, included, g)
    && num == 33 && den == 2 && included
    && g.is_point()
    && g.coefficient(A) == 3 && g.coefficient(B) == 8
    && g.divisor() == 2;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  bool ok_min = oct.minimize(LE, num, den, included, g)
    && num == 7 && den == 2 && included
    && g.is_point()
    && g.coefficient(A) == 1 && g.coefficient(B) == 2
    && g.divisor() == 2;

  nout << (included ? "minimum" : "infinum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok_max && ok_min;
}


/*!
  @verifies PPL-SPEC-001160
*/
bool
witness_value_is(const Linear_Expression& objective, const Generator& g,
                 const Coefficient& numerator, const Coefficient& denominator) {
  Coefficient value = objective.inhomogeneous_term()*g.divisor();
  for (dimension_type i = 0; i < objective.space_dimension(); ++i)
    add_mul_assign(value, objective.coefficient(Variable(i)),
                   g.coefficient(Variable(i)));
  return value*denominator == numerator*g.divisor();
}

// Keep all input bounds exactly representable, so these checks isolate
// objective evaluation from approximation of the octagon itself.
/*!
  @verifies PPL-SPEC-001160
*/
bool
check_large_objective(int other_sign, int value, const Coefficient& scale,
                      const Coefficient& offset, unsigned denominator = 1,
                      int width = 0) {
  const Variable A(0), B(1);
  const Linear_Expression term
    = other_sign == 0 ? Linear_Expression(A)
                      : Linear_Expression(A+other_sign*B);
  Constraint_System original;
  original.insert(denominator*term >= value);
  original.insert(denominator*term <= value+width);
  if (other_sign != 0)
    original.insert(B == 0);
  const C_Polyhedron reference(original);
  TOctagonal_Shape actual(original);
  const Linear_Expression objective = scale*term+offset;
  const Coefficient expected_upper
    = scale*(scale > 0 ? value+width : value) + offset*denominator;
  const Coefficient expected_lower
    = scale*(scale > 0 ? value : value+width) + offset*denominator;

  Coefficient rn, rd, rln, rld;
  bool reference_maximum = false, reference_minimum = false;
  const bool reference_ok
    = reference.maximize(objective, rn, rd, reference_maximum)
    && reference_maximum && rn*denominator == expected_upper*rd
    && reference.minimize(objective, rln, rld, reference_minimum)
    && reference_minimum && rln*denominator == expected_lower*rld
    && C_Polyhedron(actual.constraints()) == reference;

  Coefficient n, d, ln, ld, wn, wd, lwn, lwd;
  bool maximum = false, minimum = false;
  bool witness_maximum = false, witness_minimum = false;
  Generator upper_witness = point(), lower_witness = point();
  const bool upper = actual.maximize(objective, n, d, maximum);
  const bool lower = actual.minimize(objective, ln, ld, minimum);
  const bool scalar_ok = upper && lower && maximum && minimum
    && n == rn && d == rd && ln == rln && ld == rld;
  const bool witness_upper
    = actual.maximize(objective, wn, wd, witness_maximum, upper_witness);
  const bool witness_lower
    = actual.minimize(objective, lwn, lwd, witness_minimum, lower_witness);
  const bool witness_ok = witness_upper && witness_lower
    && witness_maximum && witness_minimum
    && wn*rd == rn*wd && lwn*rld == rln*lwd
    && witness_value_is(objective, upper_witness, rn, rd)
    && witness_value_is(objective, lower_witness, rln, rld)
    && reference.relation_with(upper_witness)
         .implies(Poly_Gen_Relation::subsumes())
    && reference.relation_with(lower_witness)
         .implies(Poly_Gen_Relation::subsumes());
  nout << "other_sign=" << other_sign << ", value=" << value
       << '/' << denominator << ", width=" << width
       << ", scale=" << scale << ", offset=" << offset
       << ", expected=" << rn << '/' << rd
       << ", upper=" << n << '/' << d << ", lower=" << ln << '/' << ld
       << ", reference_ok=" << reference_ok << ", scalar_ok=" << scalar_ok
       << ", witness_ok=" << witness_ok << '\n';
  return reference_ok && scalar_ok && witness_ok && actual.OK();
}

/*!
  @verifies PPL-SPEC-001160
*/
Coefficient
large_objective_coefficient() {
  typedef TOctagonal_Shape::coefficient_type Coeff;
  const int exponent = std::numeric_limits<Coeff>::is_bounded
    ? std::numeric_limits<Coeff>::digits : 80;
  Coefficient k = 1;
  mul_2exp_assign(k, k,
                  std::numeric_limits<Coefficient>::is_bounded
                    ? 2 : exponent);
  return k+1;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
large_signed_objective_coefficients_preserve_cancellation() {
  const Coefficient k = large_objective_coefficient();
  bool ok = true;
  for (int other_sign = -1; other_sign <= 1; ++other_sign)
    for (int value = -1; value <= 1; value += 2) {
      // A rounded positive coefficient times a negative bound can give an
      // unsafe upper bound. The mirrored case gives an unsafe lower bound.
      ok = check_large_objective(other_sign, value, k, 0) && ok;
      // Large terms cancel even when neither fits the matrix coefficient
      // type. Negating the scale also selects the opposite matrix cell.
      ok = check_large_objective(other_sign, value, -k, value*(k-1)) && ok;
    }
  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
large_objective_constants_are_converted_exactly() {
  const Coefficient k = large_objective_coefficient();
  bool ok = true;
  for (int other_sign = -1; other_sign <= 1; ++other_sign)
    for (int value = -1; value <= 1; value += 2)
      // Isolate conversion of the constant: the coefficient is exactly 1.
      ok = check_large_objective(other_sign, value, 1, value*k) && ok;
  return ok;
}

/*!
    @verifies PPL-SPEC-001160
*/
bool
doubled_unary_matrix_bounds_preserve_half_integral_optima() {
  const Coefficient k = large_objective_coefficient();
  bool ok = true;
  for (int value = -1; value <= 1; value += 2) {
    // Unary matrix bounds are doubled. Odd bounds remain exact even for
    // integer storage, and must not be rounded before applying the scale.
    ok = check_large_objective(0, value, 1, 0, 2) && ok;
    ok = check_large_objective(0, value, -2, 1, 2) && ok;
    ok = check_large_objective(0, value, 2*k, -value*(k-1), 2) && ok;
  }
  // Distinct half-integral endpoints check both directions independently.
  ok = check_large_objective(0, -1, 3, 1, 2, 4) && ok;
  ok = check_large_objective(0, -1, -3, 1, 2, 4) && ok;
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(optimize_positive_scaled_coordinate_with_negative_offset);
  DO_TEST(optimize_negative_scaled_coordinate_with_negative_offset);
  DO_TEST(optimize_negative_scaled_coordinate_with_positive_offset);
  DO_TEST(optimize_positive_scaled_coordinate_with_positive_offset);
  DO_TEST(nonnegative_halfline_has_attained_minimum_only);
  DO_TEST(nonpositive_halfline_has_attained_maximum_only);
  DO_TEST(weighted_fractional_objective_returns_exact_optimal_points);
  DO_TEST(large_signed_objective_coefficients_preserve_cancellation);
  DO_TEST(large_objective_constants_are_converted_exactly);
  DO_TEST(doubled_unary_matrix_bounds_preserve_half_integral_optima);
END_MAIN
