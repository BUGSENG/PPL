/* Test finite checked Box products and literal coordinate hulls.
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
#include <type_traits>
#include <vector>

namespace {

/*!
  \brief Standard raw interval boundaries use the existing public checked
    arithmetic wrapper internally. Integers store unboundedness in interval
    metadata; IEEE boundaries already represent infinity themselves.
  \tparam Raw Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
template <typename Raw>
using Guard_Interval =
  Interval<Raw,
           typename std::conditional<std::numeric_limits<Raw>::has_infinity,
                                     Floating_Real_Open_Interval_Info,
                                     Rational_Interval_Info>::type>;
/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \tparam Raw Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
template <typename Raw>
using Guard_Box = Box<Guard_Interval<Raw>>;

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
Rational_Interval
closed_interval(const mpq_class& lower, const mpq_class& upper) {
  Rational_Interval interval(EMPTY);
  interval.build(i_constraint(GREATER_OR_EQUAL, lower, true),
                 i_constraint(LESS_OR_EQUAL, upper, true));
  return interval;
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \param lower Lower endpoint of the reference interval.
  \param upper Upper endpoint of the reference interval.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
Rational_Box
literal_box(const std::vector<mpq_class>& lower,
            const std::vector<mpq_class>& upper) {
  Rational_Box result(lower.size());
  for (dimension_type i = 0; i < lower.size(); ++i) {
    result.set_interval(Variable(i), closed_interval(lower[i], upper[i]));
  }
  return result;
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \param coordinates Literal coordinate values of the reference point.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
Rational_Box
literal_point(const std::vector<mpq_class>& coordinates) {
  return literal_box(coordinates, coordinates);
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \param status Observed numerical result/status code.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
finite_result(Result status) {
  return result_representable(status) && result_class(status) == VC_NORMAL &&
         result_overflow(status) == 0 && result_relation(status) != VR_EMPTY;
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \tparam To Scalar or control type selected for this verification family.
  \tparam From Scalar or control type selected for this verification family.
  \param destination Receiving value or reference model of the resulting
    owner.
  \param source Numerical input whose value and preservation are checked.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
template <typename To, typename From>
bool
assign_exact_finite(To& destination, const From& source,
                    const mpq_class& expected) {
  const Result assigned = assign_r(destination, source, ROUND_NOT_NEEDED);
  if (!finite_result(assigned)) {
    return false;
  }
  mpq_class back;
  const Result recovered = assign_r(back, destination, ROUND_UP);
  // ROUND_NOT_NEEDED may return V_LGE in release even for an exact integer.
  // Compare the independent exact payload rather than optional relation bits.
  return finite_result(recovered) && back == expected;
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \tparam Raw Scalar or control type selected for this verification family.
  \tparam Temp Temporary arithmetic carrier used by the control.
  \param scenario Selected independent boundary or diagnostic case.
  \param q Exact rational source or expected quotient.
  \param a First exact input of the independent arithmetic model.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
template <typename Raw, typename Temp>
bool
check_scenario(unsigned scenario, const mpq_class& q, const Coefficient& a) {
  const Variable A(0), B(1), C(2);
  // Both endpoints are finite in Raw and the coefficient is finite in the
  // actual temporary type. Only their product exceeds the temporary range.
  Temp coefficient;
  Raw endpoint, half_endpoint;
  mpq_class greatest, exact_a;
  const mpq_class half(q / 2);
  if (!finite_result(assign_r(exact_a, a, ROUND_UP)) || exact_a == 0) {
    return false;
  }
  const mpq_class ratio(q / exact_a);
  const mpq_class negative_q(-q), negative_half(-half);
  if (!assign_exact_finite(coefficient, a, exact_a) ||
      !assign_exact_finite(endpoint, q, q) ||
      !assign_exact_finite(half_endpoint, half, half) ||
      is_plus_infinity(coefficient) || is_minus_infinity(coefficient) ||
      is_plus_infinity(endpoint) || is_minus_infinity(endpoint) ||
      is_plus_infinity(half_endpoint) || is_minus_infinity(half_endpoint) ||
      !finite_result(
        assign_r(greatest, std::numeric_limits<Temp>::max(), ROUND_UP)) ||
      exact_a * q <= greatest) {
    return false;
  }

  std::vector<mpq_class> lower, upper, projection_lower, projection_upper;
  std::vector<std::vector<mpq_class>> witnesses;
  Constraint row(A >= 0);
  switch (scenario) {
  case 0:
  case 1:
  case 2:
  case 3: {
    const bool negative_target = scenario >= 2;
    const bool negative_donor = (scenario % 2) != 0;
    lower = {-1, negative_donor ? negative_q : half};
    upper = {1, negative_donor ? negative_half : q};
    const Linear_Expression expression =
      (negative_target ? -A : Linear_Expression(A)) +
      (negative_donor ? -a * B : a * B);
    row = (expression >= 0);
    // Its minimum is -1+a*q/2>0, so every input point satisfies the row.
    // Soundness and the public refinement frame force exact identity.
    projection_lower = lower;
    projection_upper = upper;
    witnesses = {lower, upper};
    break;
  }
  case 4:
    // The equality bounds the donor by |A| / a, at most q / a.
    lower = {-q, -q};
    upper = {q, q};
    projection_lower = {-q, -ratio};
    projection_upper = {q, ratio};
    row = (A + a * B == 0);
    witnesses = {{-q, ratio}, {q, -ratio}};
    break;
  case 5:
    lower = {-q, -q};
    upper = {q, q};
    projection_lower = {-q, -ratio};
    projection_upper = {q, ratio};
    row = (A - a * B == 0);
    witnesses = {{-q, -ratio}, {q, ratio}};
    break;
  case 6:
    // With A fixed at zero, the equality bounds C by |B| / a.
    lower = {0, -q, -q};
    upper = {0, q, q};
    projection_lower = {0, -q, -ratio};
    projection_upper = {0, q, ratio};
    row = (A - B + a * C == 0);
    witnesses = {{0, -q, -ratio}, {0, q, ratio}};
    break;
  case 7:
    lower = {0, -q, -q};
    upper = {0, q, q};
    projection_lower = {0, -q, -ratio};
    projection_upper = {0, q, ratio};
    row = (A - B - a * C == 0);
    witnesses = {{0, -q, ratio}, {0, q, -ratio}};
    break;
  default:
    return false;
  }
  const Rational_Box input = literal_box(lower, upper);
  const Rational_Box projection =
    literal_box(projection_lower, projection_upper);
  const Rational_Box saved_input(input), saved_projection(projection);
#if PPL_COEFFICIENT_BITS == 0
  NNC_Polyhedron exact(input);
  exact.add_constraint(row);
  if (exact.is_empty() || !exact.OK() ||
      Rational_Box(exact, ANY_COMPLEXITY) != projection) {
    return false;
  }
  // These independently supplied satisfying points attain both extremes of
  // every coordinate. No traversal or propagation output supplies an oracle.
  for (const auto& point : witnesses) {
    if (!exact.contains(NNC_Polyhedron(literal_point(point)))) {
      return false;
    }
  }
#else
  // Check the coordinate extrema using GMP rationals even when the global
  // Coefficient cannot encode the endpoints or their products. The literal
  // points attain both extrema of each coordinate of the expected hull.
  Rational_Box attained(input.space_dimension(), EMPTY);
  for (const auto& point : witnesses) {
    const Rational_Box witness = literal_point(point);
    mpq_class value, factor;
    assign_r(value, row.inhomogeneous_term(), ROUND_NOT_NEEDED);
    for (dimension_type i = 0; i < point.size(); ++i) {
      assign_r(factor, row.coefficient(Variable(i)), ROUND_NOT_NEEDED);
      value += factor * point[i];
    }
    if (!input.contains(witness) || (row.is_equality() ? value != 0 : value < 0)) {
      return false;
    }
    attained.upper_bound_assign(witness);
  }
  if (attained != projection) {
    return false;
  }
#endif
  for (Representation representation : {DENSE, SPARSE}) {
    Constraint represented(row);
    represented.set_representation(representation);
    const Constraint saved_row(represented);
    Constraint_System rows(represented);
    const Constraint_System saved_rows(rows);
    const Guard_Box<Raw> initial(input);
    const Guard_Box<Raw> saved_initial(initial);
    if (!initial.OK() || Rational_Box(initial) != input) {
      return false;
    }
    Guard_Box<Raw> direct(initial), system(initial);
    direct.propagate_constraint(represented);
    system.propagate_constraints(rows, 1);
    const Rational_Box direct_bounds(direct), system_bounds(system);
    const bool identity =
      scenario >= 4 || (direct_bounds == input && system_bounds == input);
    // A box containing the true intersection must contain its coordinate
    // hull. General propagation is not required to return the optimal hull.
    const bool sound = direct_bounds.contains(projection) &&
                       system_bounds.contains(projection);
    const bool frame =
      input.contains(direct_bounds) && input.contains(system_bounds);
    if (!identity || !sound || !frame || !direct.OK() || !system.OK() ||
        direct.space_dimension() != input.space_dimension() ||
        system.space_dimension() != input.space_dimension() ||
        initial != saved_initial || represented != saved_row ||
        rows != saved_rows || input != saved_input ||
        projection != saved_projection) {
      return false;
    }
#if PPL_COEFFICIENT_BITS == 0
    if (!NNC_Polyhedron(direct_bounds).contains(exact) ||
        !NNC_Polyhedron(system_bounds).contains(exact)) {
      return false;
    }
#endif
  }
  return true;
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \param exponent Exponent of the exact power of two.
  \return Exact value computed by the independent reference model.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
mpq_class
power_of_two_rational(unsigned exponent) {
  mpz_class numerator(1);
  mpz_mul_2exp(numerator.get_mpz_t(), numerator.get_mpz_t(), exponent);
  return mpq_class(numerator);
}

#if PPL_SUPPORTED_FLOAT && PPL_SUPPORTED_DOUBLE && PPL_COEFFICIENT_BITS == 0
/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
Coefficient
finite_double_coefficient() {
  Coefficient result(1);
  for (int i = 0; i < std::numeric_limits<double>::max_exponent - 8; ++i) {
    result *= 2;
  }
  return result;
}
#endif

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \param scenario Selected independent boundary or diagnostic case.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
check_supported_scenario(unsigned scenario) {
  // signed long long is not promoted by interval propagation. Its public
  // checked arithmetic reports outward overflow before any unrepresentable
  // temporary payload is used; propagation must retain a sound enclosure.
  const mpq_class integer_q =
    power_of_two_rational(std::numeric_limits<long long>::digits - 2);
  const Coefficient eight(8);
  if (!check_scenario<long long, long long>(scenario, integer_q, eight)) {
    return false;
  }
  // With double temporaries the raw float case needs a coefficient too large
  // for a bounded global Coefficient. The other overflow cases use only 8.
#if PPL_SUPPORTED_FLOAT && (!PPL_SUPPORTED_DOUBLE || PPL_COEFFICIENT_BITS == 0)
  const mpq_class float_q =
    power_of_two_rational(std::numeric_limits<float>::max_exponent - 2);
#if PPL_SUPPORTED_DOUBLE
  // Raw float intervals use double temporaries. This coefficient is exact
  // and finite in double, while its product with float_q exceeds double.
  const Coefficient coefficient = finite_double_coefficient();
  if (!check_scenario<float, double>(scenario, float_q, coefficient)) {
    return false;
  }
#else
  if (!check_scenario<float, float>(scenario, float_q, eight)) {
    return false;
  }
#endif
#endif
#if PPL_SUPPORTED_DOUBLE
  const mpq_class double_q =
    power_of_two_rational(std::numeric_limits<double>::max_exponent - 2);
  if (!check_scenario<double, double>(scenario, double_q, eight)) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  const mpq_class long_double_q =
    power_of_two_rational(std::numeric_limits<long double>::max_exponent - 2);
  if (!check_scenario<long double, long double>(scenario, long_double_q,
                                                eight)) {
    return false;
  }
#endif
  return true;
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
positive_target_positive_donor_redundancy() {
  return check_supported_scenario(0);
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
positive_target_negative_donor_redundancy() {
  return check_supported_scenario(1);
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
negative_target_positive_donor_redundancy() {
  return check_supported_scenario(2);
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
negative_target_negative_donor_redundancy() {
  return check_supported_scenario(3);
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
positive_donor_equality_keeps_extreme_witnesses() {
  return check_supported_scenario(4);
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
negative_donor_equality_keeps_extreme_witnesses() {
  return check_supported_scenario(5);
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
negative_target_equality_keeps_extreme_witnesses() {
  return check_supported_scenario(6);
}

/*!
  \brief Check finite-product propagation guards against exact box witnesses.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
bool
third_coordinate_equality_keeps_extreme_witnesses() {
  return check_supported_scenario(7);
}

} // namespace

BEGIN_MAIN
DO_TEST(positive_target_positive_donor_redundancy);
DO_TEST(positive_target_negative_donor_redundancy);
DO_TEST(negative_target_positive_donor_redundancy);
DO_TEST(negative_target_negative_donor_redundancy);
DO_TEST(positive_donor_equality_keeps_extreme_witnesses);
DO_TEST(negative_donor_equality_keeps_extreme_witnesses);
DO_TEST(negative_target_equality_keeps_extreme_witnesses);
DO_TEST(third_coordinate_equality_keeps_extreme_witnesses);
END_MAIN
