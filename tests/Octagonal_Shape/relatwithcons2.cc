/* Test Octagonal_Shape::relation_with(c).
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

namespace {

/*!
    @verifies PPL-SPEC-001157
*/
bool
zero_dimensional_universe_saturates_false_strict_zero_constraint() {
  // The zero-dim universe octagon.
  TOctagonal_Shape oct(0);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(0) > 0);

  using namespace IO_Operators;
  nout << "oct.relation_with(0 > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
zero_dimensional_universe_excludes_false_strict_constant() {
  // The zero-dim universe octagon.
  TOctagonal_Shape oct(0);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(0) > 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(0 > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
zero_dimensional_universe_implies_true_strict_constant() {
  // The zero-dim universe octagon.
  TOctagonal_Shape oct(0);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(1) > 0);

  using namespace IO_Operators;
  nout << "oct.relation_with(1 > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
empty_octagon_has_all_strict_constraint_flags() {
  Variable A(0);

  // An empty octagon.
  TOctagonal_Shape oct(1, EMPTY);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A > 0);

  using namespace IO_Operators;
  nout << "oct.relation_with(A > 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
sum_equality_saturates_excluded_strict_halfspace() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A + B == 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A + B > 3);

  using namespace IO_Operators;
  nout << "oct.relation_with(A + B > 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
separated_sum_equality_excludes_strict_halfspace() {
  Variable A(0);
  Variable B(1);
  Constraint_System cs(A + B <= 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A + B > 3);

  using namespace IO_Operators;
  nout << "oct.relation_with(A + B > 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
triangle_implies_weaker_strict_sum_upper_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A + B <= 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A + B < 10);

  using namespace IO_Operators;
  nout << "oct.relation_with(A + B < 10) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
triangle_crosses_strict_sum_lower_bound() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A + B <= 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(A + B > 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(A + B > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
triangle_excludes_strict_difference_above_maximum() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs;
  cs.insert(A >= 1);
  cs.insert(B >= 0);
  cs.insert(A + B <= 3);
  TOctagonal_Shape oct(cs);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(B - A > 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(B - A > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
nonempty_octagon_saturates_constant_nonstrict_equality() {
  Variable A(0);

  TOctagonal_Shape oct(1);
  oct.add_constraint(A >= 0);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(1) >= 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(1 >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
nonempty_octagon_saturates_false_strict_constant() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A == 1);
  oct.add_constraint(B >= 2);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(1) > 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(1 > 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
nonempty_octagon_saturates_constant_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oct(3);
  oct.add_constraint(A == 1);
  oct.add_constraint(B >= 2);
  oct.add_constraint(C <= 1);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(1) == 1);

  using namespace IO_Operators;
  nout << "oct.relation_with(1 == 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
halfspace_implies_positive_constant_tautology() {
  Variable A(0);

  TOctagonal_Shape oct(1);
  oct.add_constraint(A >= 0);

  print_constraints(oct, "*** oct ***");

  Poly_Con_Relation rel = oct.relation_with(Linear_Expression(0) >= -1);

  using namespace IO_Operators;
  nout << "oct.relation_with(0 >= -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
reject_constraint_relation_outside_space() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 1);

  try {
    // This is an incorrect use of method
    // Octagon::relation_with(c):
    // it is illegal to use a constraint that is not dimension-compatible
    // with the octagon.
    Poly_Con_Relation rel = oc.relation_with(-C - B <= 2);
    (void) rel;
  }
  catch (std::invalid_argument& e) {
    nout << "std::invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
    return false;
  }
  return false;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
sum_equality_with_other_bounds_saturates_itself() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oct(2);
  oct.add_constraint(A + B == 3);
  oct.add_constraint(A <= 4);
  oct.add_constraint(B >= 2);

  print_constraints(oct, "*** oct ***");

  Constraint c(A + B == 3);

  print_constraint(c, "*** c ***");

  Poly_Con_Relation rel = oct.relation_with(c);

  using namespace IO_Operators;
  nout << "oct.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
negative_singleton_excludes_zero_equality() {
  Variable A(0);

  TOctagonal_Shape oct(1);
  oct.add_constraint(A == -1);

  Poly_Con_Relation rel = oct.relation_with(A == 0);

  print_constraints(oct, "*** oct ***");
  using namespace IO_Operators;
  nout << "oct.relation_with(A == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
unit_interval_crosses_fractional_equality() {
  // A single point does not subsume another (different) point.
  Variable A(0);

  Octagonal_Shape<mpz_class> oc(1);
  oc.add_constraint(A >= 0);
  oc.add_constraint(A <= 1);

  Constraint c(2*A == 1);
  Poly_Con_Relation rel = oc.relation_with(c);

  print_constraints(oc, "--- oc ---");
  print_constraint(c, "--- c ---");
  using namespace IO_Operators;
  nout << "oc.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
unit_interval_excludes_false_constant_equality() {
  Variable A(0);

  TOctagonal_Shape oc(1);
  oc.add_constraint(A >= 0);
  oc.add_constraint(A <= 1);

  Constraint c(Linear_Expression(1) == 0);
  Poly_Con_Relation rel = oc.relation_with(c);

  print_constraints(oc, "--- oc ---");
  print_constraint(c, "--- c ---");
  using namespace IO_Operators;
  nout << "oc.relation_with(1 == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
unit_interval_intersects_integer_congruence() {
  Variable A(0);

  TOctagonal_Shape oc(1);
  oc.add_constraint(A >= 0);
  oc.add_constraint(A <= 1);

  Congruence cg((A %= 0) / 0);
  Poly_Con_Relation rel = oc.relation_with(cg);

  print_constraints(oc, "--- oc ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "oc.relation_with(A == 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*!
    @verifies PPL-SPEC-001158
*/
bool
unbounded_difference_region_intersects_periodic_layer() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape oc(2);
  oc.add_constraint(A >= 0);
  oc.add_constraint(A - B <= 1);

  Congruence cg((A + 3*B %= 0) / 1);
  Poly_Con_Relation rel = oc.relation_with(cg);

  print_constraints(oc, "--- oc ---");
  print_congruence(cg, "--- cg ---");
  using namespace IO_Operators;
  nout << "oc.relation_with((A + 3*B %= 0)/1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}




// The generators below independently parameterize a one-dimensional set.
// Each weighted expression has three nonzero variable coefficients, so the
// native relation query must handle a general linear constraint. The small
// integral frame and bounds are represented exactly by every normal type.
/*!
  @verifies PPL-SPEC-001157
*/
C_Polyhedron
weighted_reference(bool has_lower, int lower, bool has_upper, int upper) {
  const Variable A(0), B(1), C(2);
  const int anchor = has_lower ? lower : has_upper ? upper : 0;
  Generator_System generators;
  generators.set_space_dimension(3);
  generators.insert(point((1 - anchor)*A + anchor*B + (anchor - 2)*C));
  if (has_lower && has_upper) {
    if (lower != upper) {
      generators.insert(point((1 - upper)*A + upper*B + (upper - 2)*C));
    }
  }
  else if (has_lower) {
    generators.insert(ray(-A + B + C));
  }
  else if (has_upper) {
    generators.insert(ray(-(-A + B + C)));
  }
  else {
    generators.insert(line(-A + B + C));
  }
  return C_Polyhedron(generators);
}

/*!
  @verifies PPL-SPEC-001157
*/
Constraint_System
weighted_frame() {
  const Variable A(0), B(1), C(2);
  Constraint_System frame;
  frame.insert(A + B == 1);
  frame.insert(C - B == -2);
  return frame;
}

/*!
  @verifies PPL-SPEC-001157
*/
Linear_Expression
weighted_expression() {
  const Variable A(0), B(1), C(2);
  return Linear_Expression(2*A + 2*B + C);
}

// Feasibility of the two strict complementary halfspaces and the equality
// distinguishes inclusion, disjointness, saturation and strict intersection.
// This uses exact polyhedral feasibility, not another native relation query.
/*!
  @verifies PPL-SPEC-001157
*/
Poly_Con_Relation
weighted_feasibility_relation(const C_Polyhedron& reference,
                             const Constraint& query) {
  const Linear_Expression expression(query.expression());
  NNC_Polyhedron satisfying(reference), below(reference), above(reference),
    zero(reference);
  satisfying.add_constraint(query);
  below.add_constraint(expression < 0);
  above.add_constraint(expression > 0);
  zero.add_constraint(expression == 0);
  const bool saturated = below.is_empty() && above.is_empty();
  const bool included = query.is_equality() ? saturated
    : below.is_empty() && (!query.is_strict_inequality() || zero.is_empty());
  const bool disjoint = satisfying.is_empty();
  if (saturated) {
    return Poly_Con_Relation::saturates()
      && (included ? Poly_Con_Relation::is_included()
                   : Poly_Con_Relation::is_disjoint());
  }
  if (included) {
    return Poly_Con_Relation::is_included();
  }
  if (disjoint) {
    return Poly_Con_Relation::is_disjoint();
  }
  return Poly_Con_Relation::strictly_intersects();
}

/*!
  @verifies PPL-SPEC-001157
*/
bool
check_weighted_query(const TOctagonal_Shape& shape, const C_Polyhedron& reference,
                     const Constraint& query,
                     const Poly_Con_Relation& expected) {
  const Poly_Con_Relation actual = shape.relation_with(query);
  const Poly_Con_Relation independent
    = weighted_feasibility_relation(reference, query);
  using namespace IO_Operators;
  nout << "weighted query " << query << ": actual=" << actual
       << ", literal=" << expected << ", feasibility=" << independent
       << '\n';
  return actual == expected && independent == expected;
}

/*!
  @verifies PPL-SPEC-001157
*/
bool
check_weighted_bounds(const TOctagonal_Shape& shape,
                      const Linear_Expression& expression,
                      bool has_lower, int lower,
                      bool has_upper, int upper) {
  // Distinct sentinels must themselves fit every coefficient profile.
  Coefficient ln = 17, ld = 19, un = 23, ud = 29;
  bool minimum = false, maximum = false;
  const bool bounded_below = shape.minimize(expression, ln, ld, minimum);
  const bool bounded_above = shape.maximize(expression, un, ud, maximum);
  // A failed optimization must leave every output untouched. Successful
  // extrema are attained on these closed, exactly represented sets.
  const bool lower_ok = bounded_below == has_lower
    && (bounded_below ? ld > 0 && ln == lower*ld && minimum
                      : ln == 17 && ld == 19 && !minimum);
  const bool upper_ok = bounded_above == has_upper
    && (bounded_above ? ud > 0 && un == upper*ud && maximum
                      : un == 23 && ud == 29 && !maximum);
  nout << "weighted bounds: below=" << bounded_below
       << ", above=" << bounded_above << ", lower_ok=" << lower_ok
       << ", upper_ok=" << upper_ok << '\n';
  return lower_ok && upper_ok;
}

/*!
  @verifies PPL-SPEC-001157
*/
bool
check_weighted_range(const TOctagonal_Shape& shape,
                     bool has_lower, int lower, bool has_upper, int upper,
                     const Poly_Con_Relation& nonstrict,
                     const Poly_Con_Relation& strict,
                     const Poly_Con_Relation& equality,
                     int shift = 0) {
  const C_Polyhedron reference
    = weighted_reference(has_lower, lower, has_upper, upper);
  if (reference.is_empty()) {
    return false;
  }
  const Linear_Expression expression = weighted_expression() + shift;
  bool ok = check_weighted_query(shape, reference, expression >= 0,
                                nonstrict);
  ok = check_weighted_query(shape, reference, expression > 0, strict) && ok;
  ok = check_weighted_query(shape, reference, expression == 0, equality) && ok;
  ok = check_weighted_bounds(shape, expression,
                            has_lower, lower + shift,
                            has_upper, upper + shift) && ok;
  // Constraint conversion after the queries also checks that closure and
  // optimization preserve the complete represented set.
  return C_Polyhedron(shape.constraints()) == reference && shape.OK() && ok;
}

/*!
  @verifies PPL-SPEC-001157
*/
bool
check_weighted_case(bool has_lower, int lower, bool has_upper, int upper,
                    const Poly_Con_Relation& nonstrict,
                    const Poly_Con_Relation& strict,
                    const Poly_Con_Relation& equality,
                    int shift = 0) {
  const Variable B(1);
  TOctagonal_Shape shape(weighted_frame());
  if (has_lower) {
    shape.add_constraint(B >= lower);
  }
  if (has_upper) {
    shape.add_constraint(B <= upper);
  }
  return check_weighted_range(shape, has_lower, lower, has_upper, upper,
                              nonstrict, strict, equality, shift);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_lower_positive_ray() {
  const Poly_Con_Relation included = Poly_Con_Relation::is_included();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  return check_weighted_case(true, 1, false, 0,
                             included, included, disjoint);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_lower_boundary_ray() {
  const Poly_Con_Relation included = Poly_Con_Relation::is_included();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  return check_weighted_case(true, 0, false, 0,
                             included, intersects, intersects);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_lower_crossing_ray() {
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  return check_weighted_case(true, -1, false, 0,
                             intersects, intersects, intersects);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_upper_crossing_ray() {
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  return check_weighted_case(false, 0, true, 1,
                             intersects, intersects, intersects);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_upper_boundary_ray() {
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  return check_weighted_case(false, 0, true, 0,
                             intersects, disjoint, intersects);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_upper_negative_ray() {
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  return check_weighted_case(false, 0, true, -1,
                             disjoint, disjoint, disjoint);
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_positive_segment_and_shift() {
  const Poly_Con_Relation included = Poly_Con_Relation::is_included();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  bool ok = check_weighted_case(true, 1, true, 3,
                                included, included, disjoint);
  // The same segment has a negative expression range after subtracting 4.
  ok = check_weighted_case(true, 1, true, 3,
                           disjoint, disjoint, disjoint, -4) && ok;
  return ok;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_lower_boundary_segment() {
  const Poly_Con_Relation included = Poly_Con_Relation::is_included();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  bool ok = check_weighted_case(true, 0, true, 2,
                                included, intersects, intersects);
  ok = check_weighted_case(true, 0, true, 2,
                           intersects, intersects, intersects, -1) && ok;
  return ok;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_upper_boundary_segment() {
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  bool ok = check_weighted_case(true, -2, true, 0,
                                intersects, disjoint, intersects);
  ok = check_weighted_case(true, -2, true, 0,
                           intersects, intersects, intersects, 1) && ok;
  return ok;
}

/*!
    @verifies PPL-SPEC-001157
*/
bool
weighted_cached_constraint_history() {
  const Variable B(1);
  TOctagonal_Shape shape(weighted_frame());
  const Poly_Con_Relation intersects = Poly_Con_Relation::strictly_intersects();
  const Poly_Con_Relation included = Poly_Con_Relation::is_included();
  const Poly_Con_Relation disjoint = Poly_Con_Relation::is_disjoint();
  const Poly_Con_Relation included_saturated
    = included && Poly_Con_Relation::saturates();
  const Poly_Con_Relation disjoint_saturated
    = disjoint && Poly_Con_Relation::saturates();
  bool ok = check_weighted_range(shape, false, 0, false, 0,
                                 intersects, intersects, intersects);
  shape.add_constraint(B >= 0);
  ok = check_weighted_range(shape, true, 0, false, 0,
                            included, intersects, intersects) && ok;
  shape.add_constraint(B <= 0);
  ok = check_weighted_range(shape, true, 0, true, 0,
                            included_saturated, disjoint_saturated,
                            included_saturated) && ok;
  ok = check_weighted_range(shape, true, 0, true, 0,
                            included, included, disjoint, 1) && ok;
  ok = check_weighted_range(shape, true, 0, true, 0,
                            disjoint, disjoint, disjoint, -1) && ok;
  // Invalidate the previously queried singleton by a contradictory meet.
  shape.add_constraint(B >= 1);
  const Poly_Con_Relation empty_relation
    = included_saturated && disjoint;
  const Linear_Expression expression = weighted_expression();
  ok = shape.is_empty() && shape.relation_with(expression >= 0) == empty_relation
    && shape.relation_with(expression > 0) == empty_relation
    && shape.relation_with(expression == 0) == empty_relation && ok;
  ok = check_weighted_bounds(shape, expression, false, 0, false, 0) && ok;
  return shape.OK() && ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_universe_saturates_false_strict_zero_constraint);
  DO_TEST(zero_dimensional_universe_excludes_false_strict_constant);
  DO_TEST(zero_dimensional_universe_implies_true_strict_constant);
  DO_TEST(empty_octagon_has_all_strict_constraint_flags);
  DO_TEST(sum_equality_saturates_excluded_strict_halfspace);
  DO_TEST(separated_sum_equality_excludes_strict_halfspace);
  DO_TEST(triangle_implies_weaker_strict_sum_upper_bound);
  DO_TEST(triangle_crosses_strict_sum_lower_bound);
  DO_TEST(triangle_excludes_strict_difference_above_maximum);
  DO_TEST(nonempty_octagon_saturates_constant_nonstrict_equality);
  DO_TEST(nonempty_octagon_saturates_false_strict_constant);
  DO_TEST(nonempty_octagon_saturates_constant_equality);
  DO_TEST(halfspace_implies_positive_constant_tautology);
  DO_TEST(reject_constraint_relation_outside_space);
  DO_TEST(sum_equality_with_other_bounds_saturates_itself);
  DO_TEST(negative_singleton_excludes_zero_equality);
  DO_TEST(unit_interval_crosses_fractional_equality);
  DO_TEST(unit_interval_excludes_false_constant_equality);
  DO_TEST(unit_interval_intersects_integer_congruence);
  DO_TEST(unbounded_difference_region_intersects_periodic_layer);
  DO_TEST(weighted_lower_positive_ray);
  DO_TEST(weighted_lower_boundary_ray);
  DO_TEST(weighted_lower_crossing_ray);
  DO_TEST(weighted_upper_crossing_ray);
  DO_TEST(weighted_upper_boundary_ray);
  DO_TEST(weighted_upper_negative_ray);
  DO_TEST(weighted_positive_segment_and_shift);
  DO_TEST(weighted_lower_boundary_segment);
  DO_TEST(weighted_upper_boundary_segment);
  DO_TEST(weighted_cached_constraint_history);
END_MAIN

