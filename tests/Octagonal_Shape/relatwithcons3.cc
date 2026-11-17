/* Test Octagonal_Shape::relation_with().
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
#include "rationalreference.hh"
#include <algorithm>
#include <array>
#include <sstream>
#include <limits>

namespace {

// Keep bounded-coefficient controls within the exact oracle's range. GMP
// retains the original native precision, overflow and multilimb fixtures.
/*!
  @verifies PPL-SPEC-001158
*/
int
fixture_exponent(int exponent) {
  return std::numeric_limits<Coefficient>::is_bounded
    ? std::min(exponent, 2) : exponent;
}


/*!
    @verifies PPL-SPEC-001157
*/
bool
positive_weighted_sum_implies_attained_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A - B <= 3);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(A + 2*B >= 1);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(A + 2*B >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
positive_weighted_sum_excludes_zero_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A - B <= 3);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(A + 2*B == 0);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(A + 2*B == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
signed_weighted_sum_crosses_zero_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= -1);
  cs.insert(B >= 0);
  cs.insert(A - B <= 3);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(A + 2*B == 0);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(A + 2*B >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
mixed_weight_objective_crosses_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 2);
  cs.insert(B <= 3);
  cs.insert(A - B >= -2);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(B - 4*A >= 1);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(B - 4*A >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
positive_weight_objective_crosses_lower_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 2);
  cs.insert(B <= 3);
  cs.insert(A - B >= -2);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(B + 4*A >= 1);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(B + 4*A >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
positive_weight_objective_crosses_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 2);
  cs.insert(B <= 3);
  cs.insert(A - B >= -2);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(B + 4*A == 5);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(B + 4*A == 5) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_upper_bounds_cross_intermediate_lower_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 2);
  cs.insert(B <= 3);
  cs.insert(A - B >= -2);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(B + 4*A >= 6);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(B + 4*A >= 6) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}


/*!
    @verifies PPL-SPEC-001157
*/
bool
rectangle_weighted_sum_implies_strictly_weaker_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 2);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(A + 2*B >= 1);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(A + 2*B >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
  rectangle_weighted_sum_excludes_smaller_equality() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 2);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(A + 2*B == 1);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(A + 2*B == 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
rectangle_weighted_sum_implies_attained_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 1);
  cs.insert(B <= 3);
  cs.insert(B >= 0);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(A + 2*B >= 1);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(A + 2*B >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
singleton_weighted_difference_saturates_closed_boundary() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 3);
  cs.insert(B <= 3);
  cs.insert(B >= 3);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(2*A - B >= 3);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(2*A - B >= 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
rectangle_corner_touches_weighted_sum_lower_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 1);
  cs.insert(B <= 3);
  cs.insert(B >= 1);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(2*A + B >= 9);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(2*A + B >= 9) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
rectangle_weighted_sum_excludes_larger_lower_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(A >= 1);
  cs.insert(B <= 3);
  cs.insert(B >= 1);

  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(2*A + B >= 10);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(2*A + B >= 10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
fixed_difference_objective_saturates_excluded_strict_boundary() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs;
  cs.insert(A - B == 3);
  cs.insert(B == 1);
  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(A - 2*B > 2);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(A - 2*B > 2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint()
    && Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
upper_bounded_objective_excludes_strictly_larger_threshold() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A - B <= 3);
  cs.insert(A <= 1);
  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(2*A - B > 4);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(2*A - B > 4) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
lower_bounded_objective_excludes_strictly_smaller_threshold() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A - B >= 3);
  cs.insert(A >= 1);
  TOctagonal_Shape oct(cs);

  Poly_Con_Relation rel = oct.relation_with(2*A - B < 4);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(2*A - B < 4) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
lower_bounded_fractional_region_intersects_lattice() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(2*A >= 1);
  oc.add_constraint(B >= 1);

  Congruence cg((A + 4*B %= 1) / 2);
  Poly_Con_Relation rel = oc.relation_with(cg);

  print_constraints(oc, "--- oc ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "oc.relation_with((A + 4*B %= 1)/2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
bounded_coordinate_sum_misses_periodic_layer() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 1);
  oc.add_constraint(A <= 2);
  oc.add_constraint(B >= 1);
  oc.add_constraint(B <= 2);

  Congruence cg((A + 4*B %= 1) / 10);
  Poly_Con_Relation rel = oc.relation_with(cg);

  print_constraints(oc, "--- oc ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "oc.relation_with((A + 4*B %= 1)/10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
upper_bounded_fractional_region_intersects_lattice() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(2*A <= 1);
  oc.add_constraint(B <= 1);

  Congruence cg((A + 4*B %= 1) / 2);
  Poly_Con_Relation rel = oc.relation_with(cg);

  print_constraints(oc, "--- oc ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "oc.relation_with((A + 4*B %= 1)/2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
bounded_difference_region_intersects_shifted_lattice() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 0);
  oc.add_constraint(B >= 0);
  oc.add_constraint(B <= 2);
  oc.add_constraint(A - B <= 1);

  Congruence cg((A + 3*B %= 1) / 10);
  Poly_Con_Relation rel = oc.relation_with(cg);

  print_constraints(oc, "--- oc ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "oc.relation_with((A + 3*B %= 1)/10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}


// The bounds and expected relations below are exact. Use only linear
// optimization on the reference polyhedron, not its congruence query.
/*!
  @verifies PPL-SPEC-001158
*/
bool
check_congruence_interval(int lower, int upper, unsigned denominator,
                          int scale, int residue, unsigned modulus,
                          const Poly_Con_Relation& expected,
                          bool difference = false) {
  const Variable A(0), B(1);
  const Linear_Expression term
    = difference ? Linear_Expression(A-B) : Linear_Expression(A);
  Constraint_System cs;
  cs.insert(denominator*term >= lower);
  cs.insert(denominator*term <= upper);
  const Rational_Reference::Polyhedron reference(cs);
  TOctagonal_Shape actual(cs);
  const Congruence cg = (scale*term %= residue) / modulus;
  const Poly_Con_Relation result = actual.relation_with(cg);
  Coefficient ln, ld, un, ud;
  bool minimum = false, maximum = false;
  const bool reference_ok = reference.minimize(term, ln, ld, minimum)
    && reference.maximize(term, un, ud, maximum) && minimum && maximum
    && ln*denominator == lower*ld && un*denominator == upper*ud
    && Rational_Reference::Polyhedron(actual.constraints()) == reference;
  using namespace IO_Operators;
  nout << "interval=[" << lower << ',' << upper << "]/" << denominator
       << ", scale=" << scale << ", residue=" << residue
       << ", modulus=" << modulus << ", difference=" << difference
       << ", relation=" << result << ", expected=" << expected
       << ", reference_ok=" << reference_ok << '\n';
  return reference_ok && result == expected && actual.OK();
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
fixed_unary_and_difference_values_saturate_lattice_hyperplanes() {
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  bool ok = true;
  for (int value = -3; value <= 3; value += 3) {
    // Inclusion on negative, zero and positive lattice hyperplanes, for
    // unary points and lines with a fixed difference.
    ok = check_congruence_interval(value, value, 1, 1, 0, 3,
                                    included) && ok;
    ok = check_congruence_interval(value, value, 1, -2, 0, 6,
                                    included, true) && ok;
  }
  ok = check_congruence_interval(-2, -2, 1, 2, 2, 6, included) && ok;
  ok = check_congruence_interval(4, 4, 1, 1, 1, 3, included) && ok;
  return ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
lattice_relation_distinguishes_touching_and_between_intervals() {
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    // [3,4] touches a multiple of 3; [4,5] lies between two multiples.
    const int touching_lower = sign < 0 ? -4 : 3;
    const int touching_upper = sign < 0 ? -3 : 4;
    const int gap_lower = sign < 0 ? -5 : 4;
    const int gap_upper = sign < 0 ? -4 : 5;
    ok = check_congruence_interval(touching_lower, touching_upper, 1,
                                    1, 0, 3, intersects) && ok;
    ok = check_congruence_interval(gap_lower, gap_upper, 1,
                                    1, 0, 3, disjoint) && ok;
    ok = check_congruence_interval(sign, sign, 1,
                                    1, 0, 3, disjoint) && ok;
  }
  ok = check_congruence_interval(-1, 1, 1, 1, 0, 3, intersects) && ok;
  {
    // These half-integral bounds are represented exactly.
    ok = check_congruence_interval(-1, 1, 2, 1, 0, 1, intersects) && ok;
    ok = check_congruence_interval(1, 1, 2, 1, 0, 1, disjoint) && ok;
    ok = check_congruence_interval(1, 1, 2, 2, 1, 3,
                                    Poly_Con_Relation::is_included()
                                    && Poly_Con_Relation::saturates()) && ok;
  }
  return ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
congruence_relations_handle_degenerate_and_dimension_cases() {
  const Variable A(0), B(1);
  const Congruence cg = (A %= 0) / 3;
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  bool ok = TOctagonal_Shape(1).relation_with(cg) == intersects;
  for (dimension_type dim = 0; dim <= 1; ++dim) {
    const TOctagonal_Shape universe(dim), empty(dim, EMPTY);
    const Congruence tautology = (Linear_Expression(0) %= 0) / 3;
    const Congruence inconsistent = (Linear_Expression(0) %= 1) / 3;
    ok = universe.relation_with(tautology) == included && ok;
    ok = universe.relation_with(inconsistent) == disjoint && ok;
    ok = empty.relation_with(tautology) == (included && disjoint) && ok;
  }
  TOctagonal_Shape shape(1);
  shape.add_constraint(A >= 1);
  ok = shape.relation_with(cg) == intersects && ok;
  shape.add_constraint(A <= 0);
  ok = shape.relation_with(cg) == (included && disjoint) && ok;
  TOctagonal_Shape point_shape(1);
  point_shape.add_constraint(A == 0);
  ok = point_shape.relation_with((A %= 0) / 0) == included && ok;
  try {
    point_shape.relation_with((B %= 0) / 3);
    return false;
  }
  catch (const std::invalid_argument&) {
  }
  return ok;
}


// Cached bounds may be weaker than the exact image of the represented set.
// The polyhedron oracle uses linear optimization only.
/*!
  @verifies PPL-SPEC-001158
*/
bool
check_cached_congruence(const Constraint_System& cs,
                        const Linear_Expression& expression,
                        const Coefficient& lower, const Coefficient& upper,
                        unsigned denominator, const Congruence& cg,
                        const Poly_Con_Relation& expected) {
  const Rational_Reference::Polyhedron reference(cs);
  TOctagonal_Shape actual(cs);
  const Poly_Con_Relation result = actual.relation_with(cg);
  Coefficient ln, ld, un, ud;
  bool minimum = false, maximum = false;
  const bool oracle_ok
    = reference.minimize(expression, ln, ld, minimum)
      && reference.maximize(expression, un, ud, maximum)
      && minimum && maximum
      && ln*denominator == lower*ld && un*denominator == upper*ud;
  // Querying the relation must preserve the entire represented set.
  const bool geometry_ok = Rational_Reference::Polyhedron(actual.constraints()) == reference;
  using namespace IO_Operators;
  nout << "exact range=[" << lower << ',' << upper << "]/" << denominator
       << ", congruence=" << cg << ", relation=" << result
       << ", expected=" << expected << ", oracle_ok=" << oracle_ok
       << ", geometry_ok=" << geometry_ok << '\n';
  return oracle_ok && geometry_ok && result == expected;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
large_difference_chains_use_exact_congruence_values() {
  typedef TOctagonal_Shape::coefficient_type Coeff;
  const bool bounded_integer = std::numeric_limits<Coeff>::is_integer
    && std::numeric_limits<Coeff>::is_bounded;
  const int exponent = std::numeric_limits<Coeff>::is_bounded
    ? std::numeric_limits<Coeff>::digits - (bounded_integer ? 1 : 0) : 24;
  Coefficient k = 1;
  mul_2exp_assign(k, k,
                    fixture_exponent(exponent));
  const Coefficient step = bounded_integer ? k : Coefficient(1);
  const Coefficient value = k+step;
  const Variable A(0), B(1), C(2);
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    // The individual differences are exact, while their sum can round or
    // overflow. Negating the direction also exercises canonicalization.
    const Linear_Expression expression = sign*(A-C);
    Constraint_System point_cs;
    point_cs.insert(A-B == sign*k);
    point_cs.insert(B-C == sign*step);
    ok = check_cached_congruence(point_cs, expression, value, value, 1,
                                 (expression %= value+1) / 2,
                                 Poly_Con_Relation::is_disjoint()) && ok;
    ok = check_cached_congruence(point_cs, expression, value, value, 1,
                                 (expression %= value) / 2, included) && ok;

    Constraint_System interval_cs;
    interval_cs.insert(A-B == sign*k);
    interval_cs.insert(sign*(B-C) >= step);
    interval_cs.insert(sign*(B-C) <= step+1);
    // The image [value,value+1] touches one congruent hyperplane and also
    // contains noncongruent points, so this is a genuine intersection.
    ok = check_cached_congruence(interval_cs, expression, value, value+1, 1,
                                 (expression %= value) / 2,
                                 Poly_Con_Relation::strictly_intersects()) && ok;
  }
  return ok;
}


/*!
    @verifies PPL-SPEC-001158
*/
bool
doubled_unary_bounds_preserve_half_integral_lattice_relations() {
  const Variable A(0), B(1);
  const Linear_Expression sum = A+B;
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    Constraint_System point_cs;
    point_cs.insert(2*A == sign);
    point_cs.insert(B == 0);
    // Unary doubled bounds retain this half-point exactly, even when
    // integral storage rounds the cached binary bound for A+B.
    ok = check_cached_congruence(point_cs, sum, sign, sign, 2,
                                 (sum %= 0) / 1,
                                 Poly_Con_Relation::is_disjoint()) && ok;
    ok = check_cached_congruence(point_cs, sum, sign, sign, 2,
                                 (2*sum %= sign) / 3, included) && ok;
    Constraint_System interval_cs;
    interval_cs.insert(2*sign*A >= 0);
    interval_cs.insert(2*sign*A <= 1);
    interval_cs.insert(B == 0);
    ok = check_cached_congruence(interval_cs, sum,
                                 sign < 0 ? -1 : 0, sign < 0 ? 0 : 1, 2,
                                 (sum %= 0) / 1,
                                 Poly_Con_Relation::strictly_intersects()) && ok;
  }
  return ok;
}


/*!
    @verifies PPL-SPEC-001158
*/
bool
rounded_negative_cycle_has_empty_congruence_relations() {
  typedef TOctagonal_Shape::coefficient_type Coeff;
  if (std::numeric_limits<Coeff>::is_integer
      && std::numeric_limits<Coeff>::is_bounded)
    return true;

  const int exponent = std::numeric_limits<Coeff>::is_bounded
    ? std::numeric_limits<Coeff>::digits+1 : 25;
  Coefficient k = 1;
  mul_2exp_assign(k, k,
                    fixture_exponent(exponent));
  const Variable A(0), B(1), C(2), D(3);
  Constraint_System cs;
  cs.insert(A-D <= k);
  cs.insert(B-A <= 1);
  cs.insert(C-B <= -k);
  cs.insert(D-C <= -2);
  // Adding the four inequalities gives 0 <= -1. Floating closure can
  // nevertheless miss this contradiction through cancellation around k.
  if (!Rational_Reference::Polyhedron(cs).is_empty())
    return false;
  const Poly_Con_Relation expected = Poly_Con_Relation::is_disjoint()
    && Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  bool ok = true;
  for (unsigned kind = 0; kind != 3; ++kind) {
    // constraints() exports the raw bounds without closing this octagon.
    // Each query receives a fresh shape, independent of previous results.
    TOctagonal_Shape actual(cs);
    const bool represented_empty = Rational_Reference::Polyhedron(actual.constraints()).is_empty();
    Congruence cg = (D %= 0) / 3;
    if (kind == 0)
      cg = (Linear_Expression(0) %= 0) / 3;
    else if (kind == 1)
      cg = (Linear_Expression(0) %= 1) / 3;
    const Poly_Con_Relation result = actual.relation_with(cg);
    const bool still_empty = Rational_Reference::Polyhedron(actual.constraints()).is_empty();
    using namespace IO_Operators;
    nout << "empty cycle, kind=" << kind << ", relation=" << result
         << ", represented_empty=" << represented_empty
         << ", still_empty=" << still_empty << '\n';
    ok = represented_empty && still_empty && result == expected && ok;
  }
  return ok;
}


// Check a hand-derived one-dimensional image using exact linear optimization.
// This also covers empty images and missing lower or upper bounds, without
// using the polyhedron's proper-congruence classification as an oracle.
/*!
  @verifies PPL-SPEC-001158
*/
bool
check_congruence_projection(const char* label, const Constraint_System& cs,
                            const Linear_Expression& expression,
                            const Rational_Reference::Polyhedron& expected_image,
                            const Congruence& cg,
                            const Poly_Con_Relation& expected) {
  TOctagonal_Shape actual(cs);
  const Rational_Reference::Polyhedron reference(actual.constraints());
  const bool represented_ok = reference == Rational_Reference::Polyhedron(cs);
  Rational_Reference::Polyhedron image(1, reference.is_empty() ? EMPTY : UNIVERSE);
  bool extrema_ok = true;
  if (!reference.is_empty()) {
    Coefficient n, d;
    bool attained = false;
    const Variable X(0);
    if (reference.minimize(expression, n, d, attained)) {
      image.add_constraint(d*X >= n);
      extrema_ok = attained;
    }
    if (reference.maximize(expression, n, d, attained)) {
      image.add_constraint(d*X <= n);
      extrema_ok = attained && extrema_ok;
    }
  }
  const bool image_ok = image == expected_image;
  const Poly_Con_Relation result = actual.relation_with(cg);
  const bool geometry_ok = Rational_Reference::Polyhedron(actual.constraints()) == reference;
  using namespace IO_Operators;
  nout << label << ": relation=" << result << ", expected=" << expected
       << ", represented_ok=" << represented_ok << ", image_ok=" << image_ok
       << ", extrema_ok=" << extrema_ok << ", geometry_ok=" << geometry_ok
       << '\n';
  return represented_ok && image_ok && extrema_ok && geometry_ok
    && result == expected;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
unbounded_and_half_sum_objectives_require_exact_global_feasibility() {
  const Variable A(0), B(1), C(2), D(3), E(4);
  const Congruence cg = (A %= 0) / 3;
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  bool ok = true;
  for (int sign = -1; sign <= 1; sign += 2) {
    Constraint_System cs;
    cs.insert(sign*A >= 0);
    Rational_Reference::Polyhedron image(1);
    image.add_constraint(sign*A >= 0);
    // Exactly one axis direction from the origin stays in this half-line.
    ok = check_congruence_projection("one axis direction", cs, A, image,
                                     cg, intersects) && ok;
  }
  Constraint_System fixed;
  fixed.set_space_dimension(2);
  fixed.insert(A == 0);
  Rational_Reference::Polyhedron point_image(1);
  point_image.add_constraint(A == 0);
  ok = check_congruence_projection("both axis directions blocked", fixed, A,
                                   point_image, cg, included) && ok;
  fixed.insert(B >= 1);
  // A blocked objective axis does not make the origin feasible: another
  // coordinate still has a strictly positive lower bound.
  ok = check_congruence_projection("blocked axis, translated set", fixed, A,
                                   point_image, cg, included) && ok;
  Rational_Reference::Polyhedron ray_image(1);
  ray_image.add_constraint(A >= 2);
  const Linear_Expression non_native = A+2*B;
  ok = check_congruence_projection("non-native unbounded image", fixed,
                                   non_native, ray_image,
                                   (non_native %= 0) / 3, intersects) && ok;
  Constraint_System free_axis;
  free_axis.insert(B >= 1);
  const Rational_Reference::Polyhedron line_image(1);
  ok = check_congruence_projection("unbounded native image", free_axis, A,
                                   line_image, cg, intersects) && ok;
  Constraint_System translated;
  translated.insert(A >= 1);
  translated.insert(A <= 2);
  translated.insert(B >= 3);
  translated.insert(B <= 4);
  Rational_Reference::Polyhedron unary_image(1);
  unary_image.add_constraint(A >= 1);
  unary_image.add_constraint(A <= 2);
  // The origin is infeasible; a congruent endpoint witnesses intersection.
  ok = check_congruence_projection("translated unary endpoint", translated,
                                   A, unary_image, (A %= 2) / 3,
                                   intersects) && ok;
  Rational_Reference::Polyhedron binary_image(1);
  binary_image.add_constraint(A >= 4);
  binary_image.add_constraint(A <= 6);
  // Neither the center of this box nor its origin lies on this layer.
  ok = check_congruence_projection("translated binary endpoint", translated,
                                   A+B, binary_image,
                                   (A+B %= 6) / 7,
                                   intersects) && ok;
  translated.insert(A == 1);
  Rational_Reference::Polyhedron fixed_image(1);
  fixed_image.add_constraint(A == 1);
  ok = check_congruence_projection("translated endpoint inclusion", translated,
                                   A, fixed_image, (A %= 1) / 3,
                                   included) && ok;
  for (int sign = -1; sign <= 1; sign += 2) {
    const Linear_Expression sum = sign*(A+B);
    Constraint_System strip;
    strip.insert(sum >= 1);
    strip.insert(sum <= 2);
    Rational_Reference::Polyhedron image(1);
    image.add_constraint(A >= 1);
    image.add_constraint(A <= 2);
    // Neither individual variable is bounded, but their signed sum is.
    ok = check_congruence_projection("signed strip", strip, sum, image,
                                     (sum %= 0) / 3,
                                     Poly_Con_Relation::is_disjoint()) && ok;
  }
  {
    typedef TOctagonal_Shape::coefficient_type Coeff;
    Coefficient k = 4;
    if (std::numeric_limits<Coeff>::is_integer
        && std::numeric_limits<Coeff>::is_bounded) {
      k = 1;
      mul_2exp_assign(k, k,
                    fixture_exponent(std::numeric_limits<Coeff>::digits-1));
    }
    Constraint_System box;
    box.insert(A >= 0);
    box.insert(B >= 0);
    box.insert(2*A <= k);
    box.insert(2*B <= k);
    Rational_Reference::Polyhedron image(1);
    image.add_constraint(A >= 0);
    image.add_constraint(A <= k);
    // The exact sum bound is k. Adding its two doubled unary bounds can
    // overflow bounded storage before the subsequent division by two.
    ok = check_congruence_projection("finite half-sum bound", box, A+B, image,
                                     (A+B %= k+1) / (2*k+2),
                                     Poly_Con_Relation::is_disjoint()) && ok;
    Constraint_System upper_only;
    upper_only.insert(2*A <= k);
    upper_only.insert(2*B <= k);
    Rational_Reference::Polyhedron upper_image(1);
    upper_image.add_constraint(A <= k);
    // The finite upper bound still comes from the half-sum; the opposite
    // direction is now unbounded and reaches congruent layers below zero.
    ok = check_congruence_projection("upper-only half-sum bound", upper_only,
                                     A+B, upper_image,
                                     (A+B %= k+1) / (2*k+2), intersects) && ok;
  }
  {
    typedef TOctagonal_Shape::coefficient_type Coeff;
    Coefficient k = 4;
    if (std::numeric_limits<Coeff>::is_bounded
        && !std::numeric_limits<Coeff>::is_integer) {
      k = 1;
      mul_2exp_assign(k, k,
                    fixture_exponent(std::numeric_limits<Coeff>::digits));
      k += 2;
    }
    Constraint_System half_point;
    half_point.insert(2*A == k);
    half_point.insert(2*B == 1);
    Rational_Reference::Polyhedron image(1);
    image.add_constraint(2*A == k+1);
    // The exact image is a half-integer. At this significand boundary a
    // finite binary bound can round to an integer, while the doubled unary
    // bounds still retain the exact endpoint through their half-sum.
    ok = check_congruence_projection("half-sum improves finite bound",
                                     half_point, A+B, image,
                                     (A+B %= 0) / 1,
                                     Poly_Con_Relation::is_disjoint()) && ok;
  }

  typedef TOctagonal_Shape::coefficient_type Coeff;
  if (!(std::numeric_limits<Coeff>::is_integer
        && std::numeric_limits<Coeff>::is_bounded)) {
    Coefficient k = 1;
    mul_2exp_assign(k, k,
                    fixture_exponent(std::numeric_limits<Coeff>::is_bounded
                      ? std::numeric_limits<Coeff>::digits+1 : 25));
    Constraint_System cycle;
    cycle.set_space_dimension(5);
    cycle.insert(A-D <= k);
    cycle.insert(B-A <= 1);
    cycle.insert(C-B <= -k);
    cycle.insert(D-C <= -2);
    const Rational_Reference::Polyhedron empty_image(1, EMPTY);
    const Poly_Con_Relation empty_relation
      = included && Poly_Con_Relation::is_disjoint();
    // The objective's free coordinate is disconnected from this negative
    // cycle. Feasibility must be checked globally, also for general objectives.
    ok = check_congruence_projection("disconnected negative cycle", cycle, E,
                                     empty_image, (E %= 0) / 3,
                                     empty_relation) && ok;
    const Linear_Expression general = A+2*E;
    ok = check_congruence_projection("non-native empty image", cycle, general,
                                     empty_image, (general %= 0) / 3,
                                     empty_relation) && ok;

    Constraint_System blocked_cycle;
    blocked_cycle.insert(A == 0);
    blocked_cycle.insert(B-E <= k);
    blocked_cycle.insert(C-B <= 1);
    blocked_cycle.insert(D-C <= -k);
    blocked_cycle.insert(E-D <= -2);
    // Both directions of A are blocked before any edge of the disconnected
    // negative cycle. Stopping that axis scan cannot prove nonemptiness.
    ok = check_congruence_projection("blocked axis, disconnected cycle",
                                     blocked_cycle, A, empty_image, cg,
                                     empty_relation) && ok;
    Constraint_System feasible;
    feasible.set_space_dimension(5);
    feasible.insert(A-D <= k);
    feasible.insert(B-A <= 1);
    feasible.insert(C-B <= -k);
    feasible.insert(D-C <= -1);
    // Increasing the last bound by one removes the contradiction exactly;
    // the independent coordinate still has every real value available.
    ok = check_congruence_projection("feasible zero cycle", feasible, E,
                                     line_image, (E %= 0) / 3,
                                     intersects) && ok;
  }
  return ok;
}

// Integral coefficients still describe rational points. Use exact linear
// optimization and GMP ceiling division to classify the image independently
// of the shape's cached endpoints and congruence-query helpers.
/*!
  @verifies PPL-SPEC-001158
*/
bool
check_integer_cached_congruence(const char* label,
                                Octagonal_Shape<mpz_class>& actual,
                                const Congruence& cg,
                                const Poly_Con_Relation& expected) {
  const Rational_Reference::Polyhedron reference(actual.constraints());
  const Linear_Expression expression(cg.expression());
  Coefficient ln, ld, un, ud;
  bool minimum = false, maximum = false;
  if (!reference.minimize(expression, ln, ld, minimum)
      || !reference.maximize(expression, un, ud, maximum)
      || !minimum || !maximum)
    return false;
  mpq_class lower, upper, denominator, modulus;
  assign_r(lower, ln, ROUND_NOT_NEEDED);
  assign_r(denominator, ld, ROUND_NOT_NEEDED);
  lower /= denominator;
  assign_r(upper, un, ROUND_NOT_NEEDED);
  assign_r(denominator, ud, ROUND_NOT_NEEDED);
  upper /= denominator;
  assign_r(modulus, cg.modulus(), ROUND_NOT_NEEDED);
  const mpq_class quotient = lower/modulus;
  mpz_class index;
  mpz_cdiv_q(index.get_mpz_t(), quotient.get_num_mpz_t(),
             quotient.get_den_mpz_t());
  const mpq_class first = index*modulus;
  Poly_Con_Relation oracle = Poly_Con_Relation::strictly_intersects();
  if (first > upper)
    oracle = Poly_Con_Relation::is_disjoint();
  else if (lower == upper)
    oracle = Poly_Con_Relation::is_included()
      && Poly_Con_Relation::saturates();
  const Poly_Con_Relation result = actual.relation_with(cg);
  const bool stable = actual.relation_with(cg) == result;
  const bool geometry_ok = Rational_Reference::Polyhedron(actual.constraints()) == reference;
  using namespace IO_Operators;
  nout << label << ": relation=" << result << ", oracle=" << oracle
       << ", expected=" << expected << ", stable=" << stable
       << ", geometry_ok=" << geometry_ok << '\n';
  return result == oracle && oracle == expected && stable && geometry_ok
    && actual.OK();
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
integer_storage_congruence_relations_survive_public_mutations() {
  // This group exercises integer storage even in the default rational build.
  typedef Octagonal_Shape<mpz_class> Integer_Octagon;
  const Variable A(0), B(1), C(2);
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  Constraint_System box;
  box.insert(A >= 1);
  box.insert(A <= 3);
  box.insert(B >= 2);
  box.insert(B <= 4);
  Integer_Octagon even(box);
  const Congruence cg = (A+B %= 6) / 7;
  bool ok = check_integer_cached_congruence("even unary bounds", even, cg,
                                           intersects);

  Constraint_System odd;
  odd.insert(2*A >= 3);
  odd.insert(2*A <= 7);
  odd.insert(2*B >= 5);
  odd.insert(2*B <= 9);
  Integer_Octagon half_box(odd);
  ok = check_integer_cached_congruence("odd unary bounds", half_box,
                                       (A+B %= 7) / 9, intersects) && ok;

  Coefficient k = 4;
  if (!std::numeric_limits<Coefficient>::is_bounded)
    mul_2exp_assign(k, k,
                    fixture_exponent(170));
  Constraint_System large;
  large.insert(A >= -k-3);
  large.insert(A <= -k-1);
  large.insert(B >= -2);
  large.insert(B <= -1);
  Integer_Octagon negative(large);
  ok = check_integer_cached_congruence("negative multilimb bounds", negative,
                                       (A+B %= -k-3) / 7, intersects) && ok;

  Constraint_System half_point;
  half_point.insert(2*A == 1);
  half_point.insert(B == 0);
  Integer_Octagon point_shape(half_point);
  // The rounded binary endpoint is unattainable: retain exact fallback.
  ok = check_integer_cached_congruence("half-point", point_shape,
                                       (A+B %= 0) / 1,
                                       Poly_Con_Relation::is_disjoint()) && ok;

  Integer_Octagon translated(box);
  translated.affine_image(A, 2*A+1, 2);
  ok = check_integer_cached_congruence("rational self-translation", translated,
                                       (A+B %= 6) / 9, intersects) && ok;

  Generator_System gs;
  gs.insert(point(3*A+5*B, 2));
  gs.insert(point(7*A+9*B, 2));
  Integer_Octagon generated(gs);
  ok = check_integer_cached_congruence("generator support bounds", generated,
                                       (A+B %= 7) / 9, intersects) && ok;
  Integer_Octagon optimized(Parma_Polyhedra_Library::C_Polyhedron(odd), SIMPLEX_COMPLEXITY);
  ok = check_integer_cached_congruence("polyhedron support bounds", optimized,
                                       (A+B %= 7) / 9, intersects) && ok;

  Integer_Octagon joined(box), other(box);
  other.affine_image(A, A+2);
  other.affine_image(B, B+2);
  joined.upper_bound_assign(other);
  Partial_Function mapping;
  mapping.insert(0, 1);
  mapping.insert(1, 0);
  joined.map_space_dimensions(mapping);
  ok = check_integer_cached_congruence("closed join and permutation", joined,
                                       (A+B %= 8) / 12, intersects) && ok;

  Constraint_System three_dimensional(box);
  three_dimensional.insert(C >= 5);
  three_dimensional.insert(C <= 6);
  Integer_Octagon folded(three_dimensional);
  Variables_Set removed;
  removed.insert(C);
  folded.fold_space_dimensions(removed, A);
  ok = check_integer_cached_congruence("fold and projection", folded,
                                       (A+B %= 8) / 11, intersects) && ok;

  Integer_Octagon incremental(box);
  incremental.affine_image(A, B+1);
  ok = check_integer_cached_congruence("incremental closure", incremental,
                                       (A+B %= 8) / 11, intersects) && ok;

  std::stringstream stream;
  // The first check closed 'even', so this also loads a cached closure flag.
  even.ascii_dump(stream);
  Integer_Octagon loaded;
  if (!loaded.ascii_load(stream))
    return false;
  ok = check_integer_cached_congruence("integer dump roundtrip", loaded,
                                       cg, intersects) && ok;

  Integer_Octagon disconnected(box);
  disconnected.add_space_dimensions_and_embed(1);
  // A free component prevents a finite row potential: retain graph fallback.
  ok = check_integer_cached_congruence("disconnected free coordinate",
                                       disconnected, cg, intersects) && ok;
  return ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
negative_high_index_coefficient_normalizes_half_integral_difference() {
  typedef TOctagonal_Shape::coefficient_type Coeff;
  Coefficient k = 4;
  if (std::numeric_limits<Coeff>::is_bounded
      && !std::numeric_limits<Coeff>::is_integer) {
    const int digits = std::numeric_limits<Coeff>::digits;
    if constexpr (std::numeric_limits<Coefficient>::is_bounded) {
      // Leave room for doubled endpoints in a bounded library Coefficient.
      if (digits >= std::numeric_limits<Coefficient>::digits-1)
        return true;
    }
    k = 1;
    mul_2exp_assign(k, k,
                    fixture_exponent(digits));
    k += 2;
  }
  const Variable A(0), B(1);
  const Linear_Expression difference = A-B;
  Constraint_System half_point;
  half_point.insert(2*A == k);
  half_point.insert(2*B == 1);
  Rational_Reference::Polyhedron image(1);
  image.add_constraint(2*A == k-1);
  // The negative higher-index coefficient needs magnitude normalization.
  // Rounded binary bounds can contain integers, but the exact difference
  // remains the half-integer (k-1)/2 retained by the doubled unary bounds.
  bool ok = check_congruence_projection("signed half-point, disjoint",
                                        half_point, difference, image,
                                        (difference %= 0) / 1,
                                        Poly_Con_Relation::is_disjoint());
  Rational_Reference::Polyhedron doubled_image(1);
  doubled_image.add_constraint(A == k-1);
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  ok = check_congruence_projection("signed half-point, included",
                                   half_point, 2*difference, doubled_image,
                                   (2*difference %= k-1) / 3, included) && ok;
  return ok;
}

} // namespace


namespace {

/*!
  @verifies PPL-SPEC-001158
*/
enum Native_Strip_Query {
  NATIVE_STRIP_ENDPOINTS,
  NATIVE_STRIP_SHIFTED_PHASE,
  NATIVE_STRIP_GAP,
  NATIVE_STRIP_SINGLE_LAYER,
  NATIVE_STRIP_ROUNDTRIP_PERMUTATION,
  NATIVE_STRIP_LATE_EMPTY
};

// In exact arithmetic q=sign*large+fixed has image [4k,5k] and
// sign*large>=-7k. With k=2^(emax-4), the cached bounds 14k and -4k
// are finite but their certificate subtraction 18k overflows. The same
// model at significand scale supplies an ordinary finite control.
/*!
  @verifies PPL-SPEC-001158
*/
template <typename Raw>
bool
native_strip_query_history(Native_Strip_Query kind) {
  for (bool near_limit : {false, true}) {
    // Bounded controls use scales 1 and 2. GMP retains the finite and
    // certificate-overflow boundaries for every native floating format.
    const int exponent = std::numeric_limits<Coefficient>::is_bounded
      ? (near_limit ? 1 : 0)
      : (near_limit ? std::numeric_limits<Raw>::max_exponent - 4
                    : std::numeric_limits<Raw>::digits + 2);
    Coefficient k = 1;
    mul_2exp_assign(k, k,
                    fixture_exponent(exponent));
    for (unsigned axis = 0; axis != 2; ++axis) {
      const Variable large(axis), fixed(1 - axis);
      for (int sign : {-1, 1}) {
        const Linear_Expression q(sign*large + fixed);
        Constraint_System rows;
        rows.insert(sign*large >= -7*k);
        rows.insert(q >= 4*k);
        rows.insert(q <= (kind == NATIVE_STRIP_SINGLE_LAYER ? 4*k : 5*k));
        for (int query_sign : {-1, 1}) {
          const Linear_Expression expression(query_sign*q);
          Octagonal_Shape<Raw> actual(rows);
          Congruence query = (expression %= 0) / k;
          Poly_Con_Relation expected = Poly_Con_Relation::strictly_intersects();
          if (kind == NATIVE_STRIP_SHIFTED_PHASE) {
            // Every interval of length k contains the shifted layer k/2+kZ.
            query = (2*expression %= k) / (2*k);
          }
          else if (kind == NATIVE_STRIP_GAP) {
            // Neither [4k,5k] nor [-5k,-4k] meets 2k+4kZ.
            query = (expression %= 2*k) / (4*k);
            expected = Poly_Con_Relation::is_disjoint();
          }
          else if (kind == NATIVE_STRIP_SINGLE_LAYER) {
            expected = Poly_Con_Relation::is_included()
              && Poly_Con_Relation::saturates();
          }
          else if (kind == NATIVE_STRIP_LATE_EMPTY) {
            // Do not ask is_empty first: the public relation query must
            // discover this explicit contradictory strip itself.
            actual.add_constraint(q <= 3*k);
            expected = Poly_Con_Relation::is_included()
              && Poly_Con_Relation::is_disjoint()
              && Poly_Con_Relation::saturates();
          }
          const Poly_Con_Relation result = actual.relation_with(query);
          if (result != expected || !actual.OK()) {
            nout << "native strip: kind=" << kind << " axis=" << axis
                 << " sign=" << sign << " query_sign=" << query_sign
                 << " near_limit=" << near_limit << '\n';
            return false;
          }
          if (kind == NATIVE_STRIP_LATE_EMPTY) {
            if (!Rational_Reference::Polyhedron(actual.constraints()).is_empty()) {
              return false;
            }
          }
          else if (Rational_Reference::Polyhedron(actual.constraints()) != Rational_Reference::Polyhedron(rows)) {
            return false;
          }
          if (kind == NATIVE_STRIP_SINGLE_LAYER) {
            const Congruence excluded = (2*expression %= k) / (2*k);
            if (actual.relation_with(excluded)
                != Poly_Con_Relation::is_disjoint()) {
              return false;
            }
          }
          if (kind == NATIVE_STRIP_ROUNDTRIP_PERMUTATION) {
            const Octagonal_Shape<Raw> saved(actual);
            Partial_Function permutation;
            permutation.insert(0, 1);
            permutation.insert(1, 0);
            actual.map_space_dimensions(permutation);
            const Linear_Expression permuted_q(sign*fixed + large);
            Constraint_System permuted_rows;
            permuted_rows.insert(sign*fixed >= -7*k);
            permuted_rows.insert(permuted_q >= 4*k);
            permuted_rows.insert(permuted_q <= 5*k);
            std::ostringstream dump;
            actual.ascii_dump(dump);
            Octagonal_Shape<Raw> loaded;
            std::istringstream input(dump.str());
            if (!loaded.ascii_load(input)
                || loaded.relation_with((query_sign*permuted_q %= 0) / k)
                     != expected
                || !loaded.OK()
                || Rational_Reference::Polyhedron(loaded.constraints())
                     != Rational_Reference::Polyhedron(permuted_rows)
                || Rational_Reference::Polyhedron(saved.constraints()) != Rational_Reference::Polyhedron(rows)) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001158
*/
bool
native_strip_all_formats(Native_Strip_Query kind) {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = native_strip_query_history<float>(kind) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = native_strip_query_history<double>(kind) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = native_strip_query_history<long double>(kind) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
native_coupled_strips_keep_exact_congruence_endpoints_after_certificate_overflow() {
  return native_strip_all_formats(NATIVE_STRIP_ENDPOINTS);
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
native_translated_strips_preserve_the_congruence_phase() {
  return native_strip_all_formats(NATIVE_STRIP_SHIFTED_PHASE);
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
native_coupled_strips_reject_layers_beyond_both_closed_endpoints() {
  return native_strip_all_formats(NATIVE_STRIP_GAP);
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
native_coupled_singletons_saturate_only_their_affine_layer() {
  return native_strip_all_formats(NATIVE_STRIP_SINGLE_LAYER);
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
native_coupled_queries_preserve_roundtrips_and_axis_permutations() {
  return native_strip_all_formats(NATIVE_STRIP_ROUNDTRIP_PERMUTATION);
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
native_coupled_congruence_queries_discover_late_empty_intersections() {
  return native_strip_all_formats(NATIVE_STRIP_LATE_EMPTY);
}


/*!
  @verifies PPL-SPEC-001158
*/
struct Literal_Query_Interval {
  int lower;
  int upper;
  int denominator;
};

// Every interval is closed. Unary octagonal storage represents halves exactly,
// including with integer coefficients, because its unary bounds are doubled.
/*!
  @verifies PPL-SPEC-001158
*/
const std::array<std::array<Literal_Query_Interval, 2>, 4> unary_query_intervals = {{
  {{{1, 2, 1}, {1, 3, 2}}},
  {{{-3, -1, 1}, {-3, -1, 2}}},
  {{{-1, 1, 1}, {-1, 1, 2}}},
  {{{1, 1, 1}, {1, 1, 2}}}
}};
/*!
  @verifies PPL-SPEC-001158
*/
const std::array<std::array<Literal_Query_Interval, 2>, 4> binary_query_intervals = {{
  {{{1, 2, 1}, {4, 7, 1}}},
  {{{-3, -1, 1}, {-7, -4, 1}}},
  {{{-2, 2, 1}, {-1, 3, 1}}},
  {{{1, 1, 1}, {-2, -2, 1}}}
}};

/*!
  @verifies PPL-SPEC-001158
*/
Poly_Con_Relation
literal_periodic_interval_relation(const Literal_Query_Interval& interval,
                                    int scale, int residue, int period) {
  const int denominator = interval.denominator;
  const int lower = scale*(scale < 0 ? interval.upper : interval.lower);
  const int upper = scale*(scale < 0 ? interval.lower : interval.upper);
  // The first member of residue+period*Z not below lower/denominator
  // has index ceil((lower-residue*denominator)/(period*denominator)).
  const int numerator = lower - residue*denominator;
  const int divisor = period*denominator;
  int index = numerator/divisor;
  if (numerator%divisor > 0)
    ++index;
  const int first = (residue + period*index)*denominator;
  if (first > upper)
    return Poly_Con_Relation::is_disjoint();
  if (lower == upper)
    return Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  return Poly_Con_Relation::strictly_intersects();
}

/*!
  @verifies PPL-SPEC-001158
*/
template <typename Raw>
bool
check_literal_congruence_interval(Octagonal_Shape<Raw>& actual,
                                 const Linear_Expression& expression,
                                 const Literal_Query_Interval& interval) {
  for (int scale : {-3, -1, 1, 2}) {
    for (int period : {2, 3, 5}) {
      for (int residue : {-1, 0, 1, 4}) {
        const Poly_Con_Relation expected
          = literal_periodic_interval_relation(interval, scale, residue, period);
        const Congruence query = (scale*expression %= residue) / period;
        if (actual.relation_with(query) != expected
            || actual.relation_with(query) != expected) {
          nout << "literal interval query: lower=" << interval.lower
               << " upper=" << interval.upper
               << " denominator=" << interval.denominator
               << " scale=" << scale << " residue=" << residue
               << " period=" << period << '\n';
          return false;
        }
      }
    }
  }
  // Exact rational optimization verifies the complete projection separately;
  // no other proper-congruence classifier supplies an expected relation.
  const Rational_Reference::Polyhedron reference(actual.constraints());
  Coefficient numerator, denominator;
  bool attained = false;
  return reference.minimize(expression, numerator, denominator, attained)
    && interval.denominator*numerator == interval.lower*denominator && attained
    && reference.maximize(expression, numerator, denominator, attained)
    && interval.denominator*numerator == interval.upper*denominator && attained
    && actual.OK();
}

/*!
  @verifies PPL-SPEC-001158
*/
template <typename Raw>
bool
unary_free_coordinate_matrix(unsigned kind) {
  for (const Literal_Query_Interval& interval : unary_query_intervals.at(kind)) {
    for (dimension_type dimension : {2U, 4U}) {
      for (dimension_type axis : {dimension_type(0), dimension - 1}) {
        const Variable A(axis);
        for (int sign : {-1, 1}) {
          const Linear_Expression expression(sign*A);
          Constraint_System rows;
          rows.set_space_dimension(dimension);
          rows.insert(interval.denominator*expression >= interval.lower);
          rows.insert(interval.denominator*expression <= interval.upper);
          Octagonal_Shape<Raw> actual(rows);
          if (!check_literal_congruence_interval(actual, expression, interval)
              || Rational_Reference::Polyhedron(actual.constraints()) != Rational_Reference::Polyhedron(rows))
            return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001158
*/
template <typename Raw>
bool
binary_one_sided_strip_matrix(unsigned kind) {
  for (const Literal_Query_Interval& interval : binary_query_intervals.at(kind)) {
    for (unsigned axis = 0; axis != 2; ++axis) {
      const Variable A(axis), B(1 - axis);
      for (int sign : {-1, 1}) {
        for (int second_sign : {-1, 1}) {
          for (int side : {-1, 1}) {
            const Linear_Expression expression(sign*(A + second_sign*B));
            Constraint_System rows;
            rows.set_space_dimension(3);
            rows.insert(side*A <= 0);
            rows.insert(expression >= interval.lower);
            rows.insert(expression <= interval.upper);
            Octagonal_Shape<Raw> actual(rows);
            if (!check_literal_congruence_interval(actual, expression, interval)
                || Rational_Reference::Polyhedron(actual.constraints()) != Rational_Reference::Polyhedron(rows))
              return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001158
*/
template <typename Raw, bool binary>
bool
congruence_projection_cache_and_coordinate_history() {
  const Variable A(0), B(1);
  for (int sign : {-1, 1}) {
    for (int second_sign : {-1, 1}) {
      Linear_Expression expression = binary
        ? sign*(A + second_sign*B) : sign*A;
      Literal_Query_Interval interval = {1, 2, 1};
      Constraint_System rows;
      rows.set_space_dimension(3);
      rows.insert(expression >= interval.lower);
      rows.insert(expression <= interval.upper);
      if (binary)
        rows.insert(A <= 0);
      Octagonal_Shape<Raw> actual(rows);
      if (!check_literal_congruence_interval(actual, expression, interval))
        return false;
      actual.add_space_dimensions_and_embed(1);
      if (!check_literal_congruence_interval(actual, expression, interval))
        return false;
      actual.add_space_dimensions_and_project(1);
      if (!check_literal_congruence_interval(actual, expression, interval))
        return false;
      actual.affine_image(A, A + 1);
      interval.lower += sign;
      interval.upper += sign;
      if (!check_literal_congruence_interval(actual, expression, interval))
        return false;
      Partial_Function permutation;
      permutation.insert(0, 1);
      permutation.insert(1, 0);
      for (dimension_type i = 2; i != actual.space_dimension(); ++i)
        permutation.insert(i, i);
      actual.map_space_dimensions(permutation);
      expression = binary ? sign*(B + second_sign*A) : sign*B;
      if (!check_literal_congruence_interval(actual, expression, interval))
        return false;
      std::stringstream stream;
      actual.ascii_dump(stream);
      Octagonal_Shape<Raw> restored;
      if (!restored.ascii_load(stream)
          || !check_literal_congruence_interval(restored, expression, interval)
          || Rational_Reference::Polyhedron(restored.constraints())
               != Rational_Reference::Polyhedron(actual.constraints()))
        return false;
      restored.unconstrain(B);
      // B occurs with nonzero coefficient and is now independent of every
      // other coordinate. The objective image is the complete real line.
      for (int residue : {-1, 0, 1}) {
        if (restored.relation_with((expression %= residue) / 3)
            != Poly_Con_Relation::strictly_intersects())
          return false;
      }
      restored.remove_higher_space_dimensions(2);
      if (restored.relation_with((expression %= 1) / 5)
            != Poly_Con_Relation::strictly_intersects() || !restored.OK())
        return false;
    }
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
unary_free_coordinate_positive_congruence_relations_match_literal_intervals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = unary_free_coordinate_matrix<float>(0) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = unary_free_coordinate_matrix<double>(0) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = unary_free_coordinate_matrix<long double>(0) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return unary_free_coordinate_matrix<mpz_class>(0) && ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
unary_free_coordinate_negative_congruence_relations_match_literal_intervals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = unary_free_coordinate_matrix<float>(1) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = unary_free_coordinate_matrix<double>(1) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = unary_free_coordinate_matrix<long double>(1) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return unary_free_coordinate_matrix<mpz_class>(1) && ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
unary_free_coordinate_crossing_zero_congruence_relations_match_literal_intervals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = unary_free_coordinate_matrix<float>(2) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = unary_free_coordinate_matrix<double>(2) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = unary_free_coordinate_matrix<long double>(2) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return unary_free_coordinate_matrix<mpz_class>(2) && ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
unary_free_coordinate_singleton_congruence_relations_match_literal_intervals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = unary_free_coordinate_matrix<float>(3) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = unary_free_coordinate_matrix<double>(3) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = unary_free_coordinate_matrix<long double>(3) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return unary_free_coordinate_matrix<mpz_class>(3) && ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
binary_one_sided_strip_positive_congruence_relations_match_literal_intervals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = binary_one_sided_strip_matrix<float>(0) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = binary_one_sided_strip_matrix<double>(0) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = binary_one_sided_strip_matrix<long double>(0) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return binary_one_sided_strip_matrix<mpz_class>(0) && ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
binary_one_sided_strip_negative_congruence_relations_match_literal_intervals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = binary_one_sided_strip_matrix<float>(1) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = binary_one_sided_strip_matrix<double>(1) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = binary_one_sided_strip_matrix<long double>(1) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return binary_one_sided_strip_matrix<mpz_class>(1) && ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
binary_one_sided_strip_crossing_zero_congruence_relations_match_literal_intervals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = binary_one_sided_strip_matrix<float>(2) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = binary_one_sided_strip_matrix<double>(2) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = binary_one_sided_strip_matrix<long double>(2) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return binary_one_sided_strip_matrix<mpz_class>(2) && ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
binary_one_sided_strip_singleton_congruence_relations_match_literal_intervals() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = binary_one_sided_strip_matrix<float>(3) && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = binary_one_sided_strip_matrix<double>(3) && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = binary_one_sided_strip_matrix<long double>(3) && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return binary_one_sided_strip_matrix<mpz_class>(3) && ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
unary_congruence_endpoints_survive_cache_and_coordinate_histories() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = congruence_projection_cache_and_coordinate_history<float, false>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = congruence_projection_cache_and_coordinate_history<double, false>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = congruence_projection_cache_and_coordinate_history<long double, false>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return congruence_projection_cache_and_coordinate_history<mpz_class, false>() && ok;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
binary_congruence_endpoints_survive_cache_and_coordinate_histories() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = congruence_projection_cache_and_coordinate_history<float, true>() && ok;
#endif // PPL_SUPPORTED_FLOAT
#if PPL_SUPPORTED_DOUBLE
  ok = congruence_projection_cache_and_coordinate_history<double, true>() && ok;
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = congruence_projection_cache_and_coordinate_history<long double, true>() && ok;
#endif // PPL_SUPPORTED_LONG_DOUBLE
  return congruence_projection_cache_and_coordinate_history<mpz_class, true>() && ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(positive_weighted_sum_implies_attained_lower_bound);
  DO_TEST(positive_weighted_sum_excludes_zero_equality);
  DO_TEST(signed_weighted_sum_crosses_zero_equality);
  DO_TEST(mixed_weight_objective_crosses_halfspace);
  DO_TEST(positive_weight_objective_crosses_lower_halfspace);
  DO_TEST(positive_weight_objective_crosses_equality);
  DO_TEST(weighted_upper_bounds_cross_intermediate_lower_halfspace);
  DO_TEST(rectangle_weighted_sum_implies_strictly_weaker_lower_bound);
  DO_TEST(rectangle_weighted_sum_excludes_smaller_equality);
  DO_TEST(rectangle_weighted_sum_implies_attained_lower_bound);
  DO_TEST(singleton_weighted_difference_saturates_closed_boundary);
  DO_TEST(rectangle_corner_touches_weighted_sum_lower_halfspace);
  DO_TEST(rectangle_weighted_sum_excludes_larger_lower_halfspace);
  DO_TEST(fixed_difference_objective_saturates_excluded_strict_boundary);
  DO_TEST(upper_bounded_objective_excludes_strictly_larger_threshold);
  DO_TEST(lower_bounded_objective_excludes_strictly_smaller_threshold);
  DO_TEST(lower_bounded_fractional_region_intersects_lattice);
  DO_TEST(bounded_coordinate_sum_misses_periodic_layer);
  DO_TEST(upper_bounded_fractional_region_intersects_lattice);
  DO_TEST(bounded_difference_region_intersects_shifted_lattice);
  DO_TEST(fixed_unary_and_difference_values_saturate_lattice_hyperplanes);
  DO_TEST(lattice_relation_distinguishes_touching_and_between_intervals);
  DO_TEST(congruence_relations_handle_degenerate_and_dimension_cases);
  DO_TEST(large_difference_chains_use_exact_congruence_values);
  DO_TEST(doubled_unary_bounds_preserve_half_integral_lattice_relations);
  DO_TEST(rounded_negative_cycle_has_empty_congruence_relations);
  DO_TEST(unbounded_and_half_sum_objectives_require_exact_global_feasibility);
  DO_TEST(integer_storage_congruence_relations_survive_public_mutations);
  DO_TEST(negative_high_index_coefficient_normalizes_half_integral_difference);
  DO_TEST(native_coupled_strips_keep_exact_congruence_endpoints_after_certificate_overflow);
  DO_TEST(native_translated_strips_preserve_the_congruence_phase);
  DO_TEST(native_coupled_strips_reject_layers_beyond_both_closed_endpoints);
  DO_TEST(native_coupled_singletons_saturate_only_their_affine_layer);
  DO_TEST(native_coupled_queries_preserve_roundtrips_and_axis_permutations);
  DO_TEST(native_coupled_congruence_queries_discover_late_empty_intersections);
  DO_TEST(unary_free_coordinate_positive_congruence_relations_match_literal_intervals);
  DO_TEST(unary_free_coordinate_negative_congruence_relations_match_literal_intervals);
  DO_TEST(unary_free_coordinate_crossing_zero_congruence_relations_match_literal_intervals);
  DO_TEST(unary_free_coordinate_singleton_congruence_relations_match_literal_intervals);
  DO_TEST(binary_one_sided_strip_positive_congruence_relations_match_literal_intervals);
  DO_TEST(binary_one_sided_strip_negative_congruence_relations_match_literal_intervals);
  DO_TEST(binary_one_sided_strip_crossing_zero_congruence_relations_match_literal_intervals);
  DO_TEST(binary_one_sided_strip_singleton_congruence_relations_match_literal_intervals);
  DO_TEST(unary_congruence_endpoints_survive_cache_and_coordinate_histories);
  DO_TEST(binary_congruence_endpoints_survive_cache_and_coordinate_histories);
END_MAIN
