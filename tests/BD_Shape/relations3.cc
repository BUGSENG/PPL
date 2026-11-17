/* Test BD_Shape::relation_with().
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

namespace {

/*! @verifies PPL-SPEC-001067 */
bool
reject_constraint_relation_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // BD_Shape::relation_with(c):
    // it is illegal to use a constraint that is
    // dimensional incompatible with the BDS.
    Poly_Con_Relation rel = bds.relation_with(C - B <= 2);
    (void) rel;
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001067 */
bool
non_difference_halfspace_strictly_intersects() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(3);
  bds.add_constraint(A >= 1);

  Poly_Con_Relation rel = bds.relation_with(A - 2*B <= 2);
  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();
  print_constraints(bds, "*** bds ***");

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001069 */
bool
reject_generator_relation_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // BD_Shape::relation_with(c):
    // it is illegal to use a generator that is
    // dimensional incompatible with the BDS.
    Poly_Gen_Relation rel = bds.relation_with(ray(C));
    (void) rel;
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001067 */
bool
negative_singleton_excludes_zero_hyperplane() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == -1);

  Poly_Con_Relation rel = bds.relation_with(A == 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
negative_singleton_excludes_nonnegative_halfspace() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == -1);

  Poly_Con_Relation rel = bds.relation_with(A >= 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
negative_singleton_excludes_smaller_upper_halfspace() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == -1);

  Poly_Con_Relation rel = bds.relation_with(A <= -2);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A <= -2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
negative_singleton_saturates_its_equality() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == -1);

  Poly_Con_Relation rel = bds.relation_with(A == -1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included() &&
    Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
offset_difference_line_excludes_zero_difference() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B == 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
negative_difference_line_excludes_nonnegative_difference() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B >= 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
negative_difference_line_excludes_smaller_difference() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B <= -2);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A <= -2) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
offset_difference_line_saturates_its_equality() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B == -1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included() &&
    Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
offset_difference_line_excludes_parallel_equality() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A - B == -1);

  Poly_Con_Relation rel = bds.relation_with(A - B == -2);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001069 */
bool
hidden_empty_shape_does_not_subsume_origin() {
  // A 1D empty BDS that is not in minimal form and the point is the origin.
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A <= 0);
  bds.add_constraint(A >= 1);

  Generator g = point();
  Poly_Gen_Relation rel = bds.relation_with(g);

  print_constraints(bds, "*** bds ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001069 */
bool
nonzero_singleton_does_not_subsume_origin() {
  // A single point does not subsume another (different) point.
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == 1);

  Generator g = point();
  Poly_Gen_Relation rel = bds.relation_with(g);

  print_constraints(bds, "*** bds ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001069 */
bool
singleton_does_not_subsume_distinct_fractional_point() {
  // A single point does not subsume another (different) point.
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A == 1);

  Generator g = point(3*A, 2);
  Poly_Gen_Relation rel = bds.relation_with(g);

  print_constraints(bds, "*** bds ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
unit_interval_strictly_intersects_fractional_equality() {
  // A single point does not subsume another (different) point.
  Variable A(0);

  BD_Shape<mpz_class> bds(1);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 1);

  Constraint c(2*A == 1);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
unit_interval_excludes_false_constant_equality() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 1);

  Constraint c(Linear_Expression(1) == 0);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001068 */
bool
unit_interval_intersects_integer_congruence() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A >= 0);
  bds.add_constraint(A <= 1);

  Congruence cg((A %= 0) / 0);
  Poly_Con_Relation rel = bds.relation_with(cg);

  print_constraints(bds, "--- bds ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "bds.relation_with(A == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001068 */
bool
bounded_difference_region_intersects_lattice_layer() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B >= 0);
  bds.add_constraint(B <= 2);
  bds.add_constraint(A - B <= 1);

  Congruence cg((A + 3*B %= 1) / 10);
  Poly_Con_Relation rel = bds.relation_with(cg);

  print_constraints(bds, "--- bds ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "bds.relation_with((A + 3*B %= 1)/10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001068 */
bool
bounded_difference_region_excludes_external_lattice_layer() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds(2);
  bds.add_constraint(A >= 0);
  bds.add_constraint(B >= 0);
  bds.add_constraint(B <= 2);
  bds.add_constraint(A - B <= 1);

  Congruence cg((A + 3*B %= 10) / 11);
  Poly_Con_Relation rel = bds.relation_with(cg);

  print_constraints(bds, "--- bds ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "bds.relation_with((A + 3*B %= 1)/10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}


// The bounds and expected relations below are exact. Use only linear
// optimization on the reference polyhedron, not its congruence query.
/*!
  @verifies PPL-SPEC-001068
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
  const C_Polyhedron reference(cs);
  TBD_Shape actual(cs);
  const Congruence cg = (scale*term %= residue) / modulus;
  const Poly_Con_Relation result = actual.relation_with(cg);
  Coefficient ln, ld, un, ud;
  bool minimum = false, maximum = false;
  const bool reference_ok = reference.minimize(term, ln, ld, minimum)
    && reference.maximize(term, un, ud, maximum) && minimum && maximum
    && ln*denominator == lower*ld && un*denominator == upper*ud
    && C_Polyhedron(actual.constraints()) == reference;
  using namespace IO_Operators;
  nout << "interval=[" << lower << ',' << upper << "]/" << denominator
       << ", scale=" << scale << ", residue=" << residue
       << ", modulus=" << modulus << ", difference=" << difference
       << ", relation=" << result << ", expected=" << expected
       << ", reference_ok=" << reference_ok << '\n';
  return reference_ok && result == expected && actual.OK();
}

/*! @verifies PPL-SPEC-001067 */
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

/*! @verifies PPL-SPEC-001067 */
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
  if (!std::numeric_limits<TBD_Shape::coefficient_type>::is_integer) {
    // These half-integral bounds are represented exactly.
    ok = check_congruence_interval(-1, 1, 2, 1, 0, 1, intersects) && ok;
    ok = check_congruence_interval(1, 1, 2, 1, 0, 1, disjoint) && ok;
    ok = check_congruence_interval(1, 1, 2, 2, 1, 3,
                                    Poly_Con_Relation::is_included()
                                    && Poly_Con_Relation::saturates()) && ok;
  }
  return ok;
}

/*! @verifies PPL-SPEC-001068 */
bool
congruence_relations_handle_degenerate_and_dimension_cases() {
  const Variable A(0), B(1);
  const Congruence cg = (A %= 0) / 3;
  const Poly_Con_Relation included = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  bool ok = TBD_Shape(1).relation_with(cg) == intersects;
  for (dimension_type dim = 0; dim <= 1; ++dim) {
    const TBD_Shape universe(dim), empty(dim, EMPTY);
    const Congruence tautology = (Linear_Expression(0) %= 0) / 3;
    const Congruence inconsistent = (Linear_Expression(0) %= 1) / 3;
    ok = universe.relation_with(tautology) == included && ok;
    ok = universe.relation_with(inconsistent) == disjoint && ok;
    ok = empty.relation_with(tautology) == (included && disjoint) && ok;
  }
  TBD_Shape shape(1);
  shape.add_constraint(A >= 1);
  ok = shape.relation_with(cg) == intersects && ok;
  shape.add_constraint(A <= 0);
  ok = shape.relation_with(cg) == (included && disjoint) && ok;
  TBD_Shape point_shape(1);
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
  @verifies PPL-SPEC-001068
*/
bool
check_cached_congruence(const Constraint_System& cs,
                        const Linear_Expression& expression,
                        const Coefficient& lower, const Coefficient& upper,
                        unsigned denominator, const Congruence& cg,
                        const Poly_Con_Relation& expected) {
  const Rational_Reference::Polyhedron reference(cs);
  TBD_Shape actual(cs);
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

/*! @verifies PPL-SPEC-001068 */
bool
large_difference_chains_use_exact_congruence_values() {
  typedef TBD_Shape::coefficient_type Coeff;
  const bool bounded_integer = std::numeric_limits<Coeff>::is_integer
    && std::numeric_limits<Coeff>::is_bounded;
  const int native_exponent = std::numeric_limits<Coeff>::is_bounded
    ? std::numeric_limits<Coeff>::digits - (bounded_integer ? 1 : 0) : 24;
  // Congruence residues are public Coefficient arguments, unlike native
  // matrix bounds. Keep them and value+1 representable in compact profiles.
  const int exponent = std::numeric_limits<Coefficient>::is_bounded
    ? std::min(native_exponent, std::numeric_limits<Coefficient>::digits - 3)
    : native_exponent;
  Coefficient k = 1;
  mul_2exp_assign(k, k, exponent);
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


// Check a hand-derived one-dimensional image using exact linear optimization.
// This also covers empty images and missing lower or upper bounds, without
// using the polyhedron's proper-congruence classification as an oracle.
/*!
  @verifies PPL-SPEC-001068
*/
bool
check_congruence_projection(const char* label, const Constraint_System& cs,
                            const Linear_Expression& expression,
                            const Rational_Reference::Polyhedron& expected_image,
                            const Congruence& cg,
                            const Poly_Con_Relation& expected) {
  TBD_Shape actual(cs);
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

/*! @verifies PPL-SPEC-001068 */
bool
unbounded_objectives_still_require_global_feasibility() {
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
  binary_image.add_constraint(A >= -3);
  binary_image.add_constraint(A <= -1);
  // Neither the center of this box nor its origin lies on this layer.
  ok = check_congruence_projection("translated binary endpoint", translated,
                                   A-B, binary_image,
                                   (A-B %= -1) / 5,
                                   intersects) && ok;
  translated.insert(A == 1);
  Rational_Reference::Polyhedron fixed_image(1);
  fixed_image.add_constraint(A == 1);
  ok = check_congruence_projection("translated endpoint inclusion", translated,
                                   A, fixed_image, (A %= 1) / 3,
                                   included) && ok;

  typedef TBD_Shape::coefficient_type Coeff;
  if (!(std::numeric_limits<Coeff>::is_integer
        && std::numeric_limits<Coeff>::is_bounded)) {
    Coefficient k = 1;
    const int native_exponent = std::numeric_limits<Coeff>::is_bounded
      ? std::numeric_limits<Coeff>::digits + 1 : 25;
    const int exponent = std::numeric_limits<Coefficient>::is_bounded
      ? std::min(native_exponent, std::numeric_limits<Coefficient>::digits - 3)
      : native_exponent;
    mul_2exp_assign(k, k, exponent);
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
    for (int residue = 0; residue <= 1; ++residue)
      ok = check_congruence_projection("constant empty image", cycle,
                                       Linear_Expression(0), empty_image,
                                       (Linear_Expression(0) %= residue) / 3,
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

} // namespace

BEGIN_MAIN
  DO_TEST(reject_constraint_relation_outside_space);
  DO_TEST(non_difference_halfspace_strictly_intersects);
  DO_TEST(reject_generator_relation_outside_space);
  DO_TEST(negative_singleton_excludes_zero_hyperplane);
  DO_TEST(negative_singleton_excludes_nonnegative_halfspace);
  DO_TEST(negative_singleton_excludes_smaller_upper_halfspace);
  DO_TEST(negative_singleton_saturates_its_equality);
  DO_TEST(offset_difference_line_excludes_zero_difference);
  DO_TEST(negative_difference_line_excludes_nonnegative_difference);
  DO_TEST(negative_difference_line_excludes_smaller_difference);
  DO_TEST(offset_difference_line_saturates_its_equality);
  DO_TEST(offset_difference_line_excludes_parallel_equality);
  DO_TEST(hidden_empty_shape_does_not_subsume_origin);
  DO_TEST(nonzero_singleton_does_not_subsume_origin);
  DO_TEST(singleton_does_not_subsume_distinct_fractional_point);
  DO_TEST(unit_interval_strictly_intersects_fractional_equality);
  DO_TEST(unit_interval_excludes_false_constant_equality);
  DO_TEST(unit_interval_intersects_integer_congruence);
  DO_TEST(bounded_difference_region_intersects_lattice_layer);
  DO_TEST(bounded_difference_region_excludes_external_lattice_layer);
  DO_TEST(fixed_unary_and_difference_values_saturate_lattice_hyperplanes);
  DO_TEST(lattice_relation_distinguishes_touching_and_between_intervals);
  DO_TEST(congruence_relations_handle_degenerate_and_dimension_cases);
  DO_TEST(large_difference_chains_use_exact_congruence_values);
  DO_TEST(unbounded_objectives_still_require_global_feasibility);
END_MAIN
