/* Test raw long-long Box asymmetric-range histories.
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
#include <vector>

// These histories require a global coefficient of +2^63 as well as
// the most negative long long boundary.
#if PPL_COEFFICIENT_BITS == 0
namespace {

/*!
  \brief Check asymmetric native coefficient bounds in generalized box
    preimages.
  @verifies PPL-SPEC-001024
*/
using Integer_Box = Box<Interval<long long, Rational_Interval_Info>>;

/*!
  \brief Check asymmetric native coefficient bounds in generalized box
    preimages.
  \param scenario Selected independent boundary or diagnostic case.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
literal_asymmetric_history(unsigned scenario) {
  // Global PPL coefficients can express H, although the selected raw LL
  // temporary cannot. LL itself retains its full asymmetric finite range.
  Coefficient high(1);
  for (int i = 0; i < std::numeric_limits<long long>::digits; ++i) {
    high *= 2;
  }
  const Coefficient minimum(-high), maximum(high - 1);
  const bool anchored = scenario == 1 || scenario == 3;
  const dimension_type dimension = anchored ? 3 : 2;
  const Variable X(0), target(anchored ? 1 : 0), donor(anchored ? 2 : 1);
  const int donor_value = scenario < 2 ? 0 : 1;
  Rational_Box input(dimension);
  if (anchored) {
    input.add_constraint(X == 0);
  }
  input.add_constraint(donor == donor_value);
  Constraint row(target >= 0);
  switch (scenario) {
  case 0:
    row = (target + donor + minimum == 0);
    break;
  case 1:
    // A positive earlier anchor prevents equality sign-normalization from
    // flipping the negative target coefficient and the LL_MIN constant.
    row = (X - target + donor + minimum == 0);
    break;
  case 2:
    row = (-target + donor + maximum >= 0);
    break;
  case 3:
    row = (X - target + donor + maximum == 0);
    break;
  default:
    return false;
  }
  // Inspect the factory's actual stored row before using it. In particular,
  // the earlier positive X coefficient must preserve the negative target
  // equality instead of sign-normalizing it into a different numeric route.
  const auto has_literal_row = [&](const Constraint& actual) {
    if (!actual.OK() || actual.space_dimension() != dimension ||
        actual.is_equality() != (scenario != 2) ||
        actual.is_nonstrict_inequality() != (scenario == 2) ||
        actual.coefficient(target) != (scenario == 0 ? 1 : -1) ||
        actual.coefficient(donor) != 1 ||
        actual.inhomogeneous_term() != (scenario < 2 ? minimum : maximum)) {
      return false;
    }
    return !anchored || actual.coefficient(X) == 1;
  };
  if (!has_literal_row(row)) {
    return false;
  }
  Rational_Box projection(input);
  if (scenario == 2) {
    projection.add_constraint(target <= high);
  } else {
    projection.add_constraint(target == (scenario == 1 ? minimum : high));
  }
  NNC_Polyhedron exact(input);
  exact.add_constraint(row);
  if (exact.is_empty() || !exact.OK() ||
      Rational_Box(exact, ANY_COMPLEXITY) != projection) {
    return false;
  }
  // Literal satisfying points include the out-of-LL-range positive endpoint.
  // The inequality also retains an unbounded negative ray, not a singleton.
  std::vector<Coefficient> target_points;
  if (scenario == 2) {
    target_points = {minimum, Coefficient_zero(), high};
  } else {
    target_points = {scenario == 1 ? minimum : high};
  }
  for (const Coefficient& value : target_points) {
    Rational_Box witness(input);
    witness.add_constraint(target == value);
    if (!exact.contains(NNC_Polyhedron(witness))) {
      return false;
    }
  }
  const Rational_Box saved_input(input), saved_projection(projection);
  for (Representation representation : {DENSE, SPARSE}) {
    Constraint represented(row);
    represented.set_representation(representation);
    if (!has_literal_row(represented)) {
      return false;
    }
    const Constraint saved_row(represented);
    Constraint_System rows(represented);
    const Constraint_System saved_rows(rows);
    const Integer_Box initial(input);
    const Integer_Box saved_initial(initial);
    if (!initial.OK() || Rational_Box(initial) != input) {
      return false;
    }
    Integer_Box direct(initial), system(initial);
    direct.propagate_constraint(represented);
    system.propagate_constraints(rows, 1);
    const Rational_Box direct_bounds(direct), system_bounds(system);
    // No optimal-enclosure assertion: the positive endpoint H is outside
    // raw LL, and a coarse unbounded endpoint can be the valid enclosure.
    if (!direct.OK() || !system.OK() || !direct_bounds.contains(projection) ||
        !system_bounds.contains(projection) ||
        !input.contains(direct_bounds) || !input.contains(system_bounds) ||
        !NNC_Polyhedron(direct_bounds).contains(exact) ||
        !NNC_Polyhedron(system_bounds).contains(exact)) {
      return false;
    }
    // Overwrite only a copy's target with a representable constant. This
    // result is independent of how coarse the earlier target interval was.
    const Integer_Box saved_direct(direct);
    Integer_Box reset(direct);
    reset.affine_image(target, Linear_Expression(0));
    Rational_Box reset_expected(input);
    reset_expected.add_constraint(target == 0);
    if (!reset.OK() || Rational_Box(reset) != reset_expected ||
        direct != saved_direct || initial != saved_initial ||
        represented != saved_row || rows != saved_rows ||
        input != saved_input || projection != saved_projection) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check asymmetric native coefficient bounds in generalized box
    preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
positive_target_minimum_negation_preserves_out_of_range_point() {
  return literal_asymmetric_history(0);
}

/*!
  \brief Check asymmetric native coefficient bounds in generalized box
    preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
negative_target_anchor_preserves_minimum_negation_point() {
  return literal_asymmetric_history(1);
}

/*!
  \brief Check asymmetric native coefficient bounds in generalized box
    preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
minimum_over_negative_one_preserves_literal_upper_half_line() {
  return literal_asymmetric_history(2);
}

/*!
  \brief Check asymmetric native coefficient bounds in generalized box
    preimages.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001024
*/
bool
anchored_equality_preserves_out_of_range_boundary_point() {
  return literal_asymmetric_history(3);
}

} // namespace

BEGIN_MAIN
DO_TEST(positive_target_minimum_negation_preserves_out_of_range_point);
DO_TEST(negative_target_anchor_preserves_minimum_negation_point);
DO_TEST(minimum_over_negative_one_preserves_literal_upper_half_line);
DO_TEST(anchored_equality_preserves_out_of_range_boundary_point);
END_MAIN
#else
int
main() {
  std::cout << "The long long boundary fixture requires unbounded PPL coefficients.\n";
  return 77;
}
#endif
