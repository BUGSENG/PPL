/* Test BD_Shape::maximize(const Linear_Expression&, ...)
   and BD_Shape::minimize(const Linear_Expression&, ...).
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
#include <algorithm>

namespace {

// Bounded global coefficients use representable controls, with headroom for
// the exact-polyhedron oracle. Keep combined scales small in wider bounded
// builds too; GMP retains the native precision/overflow cases.
/*!
  @verifies PPL-SPEC-001070
*/
int
fixture_exponent(int exponent, int spare_bits = 5) {
  if (std::numeric_limits<Coefficient>::is_bounded)
    return std::min(exponent,
                    std::min(3, std::numeric_limits<Coefficient>::digits
                                - spare_bits));
  return exponent;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
optimize_positive_scaled_coordinate_with_negative_offset() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= -1);
  bds.add_constraint(A <= 1);
  bds.add_constraint(B <= 1);
  bds.add_constraint(B >= 0);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = bds.maximize(5*A - 1, num, den, included)
    && num == 4 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = bds.minimize(5*A - 1, num, den, included)
    && num == -6 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;


  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
optimize_negative_scaled_coordinate_with_negative_offset() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= -1);
  bds.add_constraint(A <= 1);
  bds.add_constraint(B <= 1);
  bds.add_constraint(B >= 0);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = bds.maximize(-5*A - 1, num, den, included)
    && num == 4 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = bds.minimize(-5*A - 1, num, den, included)
    && num == -6 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;


  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
optimize_negative_scaled_coordinate_with_positive_offset() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= -1);
  bds.add_constraint(A <= 1);
  bds.add_constraint(B <= 1);
  bds.add_constraint(B >= 0);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = bds.maximize(-5*A + 1, num, den, included)
    && num == 6 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = bds.minimize(-5*A + 1, num, den, included)
    && num == -4 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;


  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
optimize_positive_scaled_coordinate_with_positive_offset() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= -1);
  bds.add_constraint(A <= 1);
  bds.add_constraint(B <= 1);
  bds.add_constraint(B >= 0);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  bool ok = bds.maximize(5*A + 1, num, den, included)
    && num == 6 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = bds.minimize(5*A + 1, num, den, included)
    && num == -4 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
constant_objective_on_universe_has_attained_extrema() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(Linear_Expression(3));
  bool ok = bds.maximize(LE, num, den, included, g)
    && num == 3 && den == 1 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = bds.minimize(LE, num, den, included, g)
    && num == 3 && den == 1 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
nonnegative_halfline_has_attained_minimum_only() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A >= 0);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A);
  bool ok = !bds.maximize(LE, num, den, included, g);

  if (!ok)
    return false;

  ok = bds.minimize(LE, num, den, included, g)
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
  @verifies PPL-SPEC-001070
*/
bool
nonpositive_halfline_has_attained_maximum_only() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A <= 0);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A);

  bool ok = bds.maximize(LE, num, den, included, g)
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

  ok = !bds.minimize(LE, num, den, included, g);

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
positive_rational_objective_reduces_extrema_denominators() {
  Variable A(0);

  BD_Shape<mpq_class> bds(1);
  bds.add_constraint(5*A <= 2);
  bds.add_constraint(5*A >= 1);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Linear_Expression LE(3*A);

  bool ok = bds.maximize(LE, num, den, included)
    && num == 6 && den == 5 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = bds.minimize(LE, num, den, included)
    && num == 3 && den == 5 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
negative_rational_objective_uses_opposite_endpoints() {
  Variable A(0);

  BD_Shape<mpq_class> bds(1);
  bds.add_constraint(5*A <= 2);
  bds.add_constraint(3*A >= 1);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Linear_Expression LE(-7*A);

  bool ok = bds.maximize(LE, num, den, included)
    && num == -7 && den == 3 && included;

  nout << (included ? "maximum" : "supremum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  if (!ok)
    return false;

  ok = bds.minimize(LE, num, den, included)
    && num == -14 && den == 5 && included;

  nout << (included ? "minimum" : "infimum") << " = " << num;
  if (den != 1)
    nout << "/" << den;
  nout << endl;

  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
weighted_fractional_objective_returns_feasible_optimal_points() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(2*A >= 1);
  bds.add_constraint(B >= 1);
  bds.add_constraint(2*A <= 3);
  bds.add_constraint(B <= 4);

  print_constraints(bds, "*** bds ***");

  Coefficient num;
  Coefficient den;
  bool included;
  Generator g(point());
  Linear_Expression LE(A + 4*B - 1);

  Checked_Number<mpq_class, Extended_Number_Policy> divisor;
  assign_r(divisor, 2, ROUND_NOT_NEEDED);
  Checked_Number<mpq_class, Extended_Number_Policy> known_max_value;
  assign_r(known_max_value, 33, ROUND_NOT_NEEDED);
  div_assign_r(known_max_value, known_max_value, divisor, ROUND_NOT_NEEDED);
  Generator known_max_location = point(3*A + 8*B, 2);

  bool ok_max = bds.maximize(LE, num, den, included, g);
  Checked_Number<mpq_class, Extended_Number_Policy> max_value;
  assign_r(max_value, num, ROUND_NOT_NEEDED);
  assign_r(divisor, den, ROUND_NOT_NEEDED);
  div_assign_r(max_value, max_value, divisor, ROUND_NOT_NEEDED);
  ok_max &= included && g.is_point()
    && check_result(max_value, known_max_value, "0.5")
    && check_result(g, known_max_location, "0.5", "0.5", "0.5");

  nout << (included ? "maximum" : "supremum") << " = " << max_value;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  Checked_Number<mpq_class, Extended_Number_Policy> known_min_value;
  assign_r(known_min_value, 7, ROUND_NOT_NEEDED);
  assign_r(divisor, 2, ROUND_NOT_NEEDED);
  div_assign_r(known_min_value, known_min_value, divisor, ROUND_NOT_NEEDED);
  Generator known_min_location = point(A + 2*B, 2);

  bool ok_min = bds.minimize(LE, num, den, included, g);
  Checked_Number<mpq_class, Extended_Number_Policy> min_value;
  assign_r(min_value, num, ROUND_NOT_NEEDED);
  assign_r(divisor, den, ROUND_NOT_NEEDED);
  div_assign_r(min_value, min_value, divisor, ROUND_NOT_NEEDED);
  ok_min &= included && g.is_point()
    && check_result(min_value, known_min_value, "0.5")
    && check_result(g, known_min_location, "0.5", "0.5", "0.5");

  nout << (included ? "minimum" : "infinum") << " = " << min_value;
  nout << " @ ";
  print_generator(g);
  nout << endl;

  return ok_max && ok_min;
}


// Use exactly representable point coordinates to isolate objective arithmetic.
// The denominator divides scale, so the expected objective value is integral.
/*!
  @verifies PPL-SPEC-001070
*/
bool
check_large_objective(bool difference, int value, const Coefficient& scale,
                      const Coefficient& offset, unsigned denominator = 1) {
  const Variable A(0), B(1);
  Constraint_System original;
  original.insert(denominator*A == value);
  original.insert(B == 0);
  const C_Polyhedron reference(original);
  TBD_Shape actual(original);
  const Linear_Expression term
    = difference ? Linear_Expression(A-B) : Linear_Expression(A);
  const Linear_Expression objective = scale*term+offset;
  Coefficient expected = scale*value;
  exact_div_assign(expected, expected, Coefficient(denominator));
  expected += offset;

  Coefficient rn, rd;
  bool reference_maximum = false;
  const bool reference_ok
    = reference.maximize(objective, rn, rd, reference_maximum)
    && reference_maximum && rn == expected*rd;

  Coefficient n, d, ln, ld, wn, wd, lwn, lwd;
  bool maximum = false, minimum = false;
  bool witness_maximum = false, witness_minimum = false;
  Generator upper_witness = point(), lower_witness = point();
  const bool upper = actual.maximize(objective, n, d, maximum);
  const bool lower = actual.minimize(objective, ln, ld, minimum);
  const bool scalar_ok = upper && lower && maximum && minimum
    && d == 1 && ld == 1 && n == expected && ln == expected;
  const bool witness_upper
    = actual.maximize(objective, wn, wd, witness_maximum, upper_witness);
  const bool witness_lower
    = actual.minimize(objective, lwn, lwd, witness_minimum, lower_witness);
  const bool witness_ok = witness_upper && witness_lower
    && witness_maximum && witness_minimum
    && wn == expected*wd && lwn == expected*lwd
    && reference.relation_with(upper_witness)
         .implies(Poly_Gen_Relation::subsumes())
    && reference.relation_with(lower_witness)
         .implies(Poly_Gen_Relation::subsumes());
  nout << "difference=" << difference << ", value=" << value
       << '/' << denominator
       << ", scale=" << scale << ", offset=" << offset
       << ", expected=" << expected << ", reference_ok=" << reference_ok
       << ", scalar_ok=" << scalar_ok << ", witness_ok=" << witness_ok
       << '\n';
  return reference_ok && scalar_ok && witness_ok && actual.OK();
}

/*!
  @verifies PPL-SPEC-001070
*/
Coefficient
large_objective_coefficient() {
  typedef TBD_Shape::coefficient_type Coeff;
  const int exponent = std::numeric_limits<Coeff>::is_bounded
    ? std::numeric_limits<Coeff>::digits : 80;
  Coefficient k = 1;
  mul_2exp_assign(k, k,
                  fixture_exponent(exponent));
  return k+1;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
large_objective_coefficients_preserve_sign_and_cancellation() {
  const Coefficient k = large_objective_coefficient();
  bool ok = true;
  for (int difference = 0; difference != 2; ++difference)
    for (int value = -1; value <= 1; value += 2) {
      // A positive rounded coefficient times a negative bound can produce
      // an unsafe upper bound. The mirrored case gives an unsafe lower bound.
      ok = check_large_objective(difference, value, k, 0) && ok;
      // The large terms cancel to -value, even when neither term fits the
      // matrix coefficient type. Exercise the opposite objective direction.
      ok = check_large_objective(difference, value, -k, value*(k-1)) && ok;
    }
  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
large_objective_constants_are_converted_exactly() {
  const Coefficient k = large_objective_coefficient();
  bool ok = true;
  for (int difference = 0; difference != 2; ++difference)
    for (int value = -1; value <= 1; value += 2)
      // Isolate conversion of the constant: the coefficient is exactly 1.
      ok = check_large_objective(difference, value, 1, value*k) && ok;
  return ok;
}

/*!
  @verifies PPL-SPEC-001070
*/
bool
fractional_coordinate_denominator_cancels_large_objective_coefficient() {
  typedef TBD_Shape::coefficient_type Coeff;
  if (std::numeric_limits<Coeff>::is_integer)
    return true;

  // Both coefficients cancel the exactly represented denominator 2. The
  // larger one also requires exact objective arithmetic for floating types.
  const Coefficient k = large_objective_coefficient();
  bool ok = true;
  for (int value = -1; value <= 1; value += 2) {
    ok = check_large_objective(false, value, 2, 0, 2) && ok;
    ok = check_large_objective(false, value, 2*k, 0, 2) && ok;
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(optimize_positive_scaled_coordinate_with_negative_offset);
  DO_TEST(optimize_negative_scaled_coordinate_with_negative_offset);
  DO_TEST(optimize_negative_scaled_coordinate_with_positive_offset);
  DO_TEST(optimize_positive_scaled_coordinate_with_positive_offset);
  DO_TEST(constant_objective_on_universe_has_attained_extrema);
  DO_TEST(nonnegative_halfline_has_attained_minimum_only);
  DO_TEST(nonpositive_halfline_has_attained_maximum_only);
  DO_TEST(positive_rational_objective_reduces_extrema_denominators);
  DO_TEST(negative_rational_objective_uses_opposite_endpoints);
  DO_TEST(weighted_fractional_objective_returns_feasible_optimal_points);
  DO_TEST(large_objective_coefficients_preserve_sign_and_cancellation);
  DO_TEST(large_objective_constants_are_converted_exactly);
  DO_TEST(fractional_coordinate_denominator_cancels_large_objective_coefficient);
END_MAIN
