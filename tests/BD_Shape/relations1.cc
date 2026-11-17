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

namespace {

/*! @verifies PPL-SPEC-001067 */
bool
empty_shape_has_all_constraint_relation_flags() {
  Variable A(0);

  TBD_Shape bds(2, EMPTY);

  Poly_Con_Relation rel = bds.relation_with(A >= 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(A >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
separated_unary_halfspaces_are_disjoint() {
  // Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(y <= -1);

  Constraint c(y >= 0);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
overlapping_unary_halfspaces_strictly_intersect() {
  // Variable x(0);
  Variable y(1);
  // Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(y <= 1);

  Constraint c(y >= 0);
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
stronger_lower_bound_implies_weaker_halfspace() {
  // Variable x(0);
  // Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(z >= 1);

  Constraint c(z >= 0);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
fixed_coordinate_saturates_closed_halfspace() {
  Variable x(0);
  // Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x == 1);

  Constraint c(x >= 1);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
fixed_coordinate_saturates_equality_among_other_bounds() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(x == 1);
  bds.add_constraint(y <= 0);
  bds.add_constraint(z >= 2);

  Constraint c(x == 1);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
lower_halfspace_is_disjoint_from_external_equality() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(x >= 3);
  bds.add_constraint(y <= 0);
  bds.add_constraint(z >= 2);

  Constraint c(x == 2);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
upper_halfspace_crosses_interior_equality() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 3);
  bds.add_constraint(y <= 0);
  bds.add_constraint(z >= 2);

  Constraint c(x == 2);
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
negated_unary_halfspace_crosses_upper_bounded_axis() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(x <= 3);
  bds.add_constraint(y <= 0);
  bds.add_constraint(z >= 2);

  Constraint c(-x >= 2);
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
zero_dimensional_universe_saturates_tautological_inequality() {
  // The zero-dim universe BDS.
  TBD_Shape bds(0);
  Poly_Con_Relation rel = bds.relation_with(Linear_Expression(0) >= 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(0 >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included()
    && Poly_Con_Relation::saturates();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
zero_dimensional_universe_rejects_false_inequality() {
  // The zero-dim universe BDS.
  TBD_Shape bds(0);
  Poly_Con_Relation rel = bds.relation_with(Linear_Expression(0) >= 1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(0 >= 1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
zero_dimensional_universe_implies_strictly_positive_constant() {
  // The zero-dim universe BDS.
  TBD_Shape bds;
  Poly_Con_Relation rel = bds.relation_with(Linear_Expression(1) >= 0);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(1 >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
boundary_singleton_saturates_and_excludes_strict_halfspace() {
  Variable x(0);
  // Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x == 1);

  Constraint c(x > 1);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
fixed_axis_with_other_bounds_excludes_strict_boundary() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);
  bds.add_constraint(x == 1);
  bds.add_constraint(y <= 0);
  bds.add_constraint(z >= 2);

  Constraint c(x > 1);
  Poly_Con_Relation rel = bds.relation_with(c);

  print_constraints(bds, "*** bds ***");
  print_constraint(c, "*** c ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(c) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::saturates()
    && Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
lower_halfline_touches_opposite_closed_halfspace() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds(2);
  bds.add_constraint(x == 0);
  bds.add_constraint(y >= 1);

  Poly_Con_Relation rel = bds.relation_with(-y >= -1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(-y >= -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::strictly_intersects();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
upper_bound_excludes_strictly_larger_values() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);

  bds.add_constraint(x - y <= 2);
  bds.add_constraint(x - z >= -1);
  bds.add_constraint(y <= 3);

  Poly_Con_Relation rel = bds.relation_with(y > 3);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(y > 3) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_disjoint();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
stronger_upper_bound_implies_negated_lower_form() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds(3);

  bds.add_constraint(x - y <= 2);
  bds.add_constraint(x - z >= -1);
  bds.add_constraint(y <= 3);

  Poly_Con_Relation rel = bds.relation_with(-y >= -4);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(1 >= 0) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001067 */
bool
positive_dimensional_shape_implies_constant_tautology() {
  Variable A(0);

  TBD_Shape bds(1);
  bds.add_constraint(A <= 0);
  bds.add_constraint(A >= -2);

  Poly_Con_Relation rel = bds.relation_with(Linear_Expression(0) >= -1);

  print_constraints(bds, "*** bds ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(0 >= -1) == " << rel << endl;

  Poly_Con_Relation known_result = Poly_Con_Relation::is_included();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001069 */
bool
empty_shape_subsumes_no_point() {
  // We verify that a generator is not subsumed by an empty BDS.
  Variable x(0);

  TBD_Shape bds(2, EMPTY);

  Generator g = point(x);
  Poly_Gen_Relation rel = bds.relation_with(g);

  print_constraints(bds, "*** bds ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(v(A)) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::nothing();

  return rel == known_result;
}

/*! @verifies PPL-SPEC-001069 */
bool
zero_dimensional_universe_subsumes_empty_tuple_point() {
  // We verify that a zero-dimensional generator is subsumed
  // by a zero-dimensional, universal BDS.
  TBD_Shape bds;

  Generator g = point();
  Poly_Gen_Relation rel = bds.relation_with(g);

  print_constraints(bds, "*** bds ***");
  print_generator(g, "*** g ***");
  using namespace IO_Operators;
  nout << "bds.relation_with(v()) == " << rel << endl;

  Poly_Gen_Relation known_result = Poly_Gen_Relation::subsumes();

  return rel == known_result;
}


// This oracle concerns the image of a nonempty set under one scalar linear
// functional: a closed finite interval, a closed ray, or all of R. It does
// not inspect a DBM or ask another numerical abstraction for a relation.
/*!
  @verifies PPL-SPEC-001067
*/
Poly_Con_Relation literal_scalar_relation(bool has_lower, int lower,
                                         bool has_upper, int upper,
                                         Relation_Symbol relation, int cut) {
  const bool saturates = has_lower && has_upper && lower == cut && upper == cut;
  bool included, disjoint;
  if (relation == EQUAL) {
    included = saturates;
    disjoint = (has_lower && lower > cut) || (has_upper && upper < cut);
  }
  else if (relation == GREATER_THAN) {
    included = has_lower && lower > cut;
    disjoint = has_upper && upper <= cut;
  }
  else {
    included = has_lower && lower >= cut;
    disjoint = has_upper && upper < cut;
  }
  Poly_Con_Relation result = included ? Poly_Con_Relation::is_included()
    : disjoint ? Poly_Con_Relation::is_disjoint()
               : Poly_Con_Relation::strictly_intersects();
  if (saturates) result = result && Poly_Con_Relation::saturates();
  return result;
}
/*!
  @verifies PPL-SPEC-001067
*/
bool check_literal_scalar_relations(const TBD_Shape& source,
                                    const Linear_Expression& expression,
                                    bool has_lower, int lower,
                                    bool has_upper, int upper) {
  const TBD_Shape saved(source);
  for (int cut : {-11, -10, -4, -3, -2, 0, 3, 8, 12, 13})
    for (Relation_Symbol relation : {EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
      const Constraint query = relation == EQUAL ? expression == cut
        : relation == GREATER_THAN ? expression > cut : expression >= cut;
      if (source.relation_with(query) != literal_scalar_relation(
             has_lower, lower, has_upper, upper, relation, cut)) return false;
    }
  return source.OK() && source == saved;
}
/*!
  @verifies PPL-SPEC-001067
*/
bool positive_dimensional_constant_constraints_obey_vacuous_and_literal_truth() {
  const Variable A(0), B(1), D(3);
  TBD_Shape universe(4), slice(4), empty(4, EMPTY);
  slice.add_constraint(A - B == 2); slice.add_constraint(B >= -1);
  const Poly_Con_Relation empty_relation = Poly_Con_Relation::is_disjoint()
    && Poly_Con_Relation::is_included() && Poly_Con_Relation::saturates();
  for (int value : {-1, 0, 1}) {
    const Linear_Expression expression(value + 0*D);
    for (Relation_Symbol relation : {EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
      const Constraint query = relation == EQUAL ? expression == 0
        : relation == GREATER_THAN ? expression > 0 : expression >= 0;
      const Poly_Con_Relation expected = literal_scalar_relation(
        true, value, true, value, relation, 0);
      if (universe.relation_with(query) != expected
          || slice.relation_with(query) != expected
          || empty.relation_with(query) != empty_relation) return false;
    }
  }
  return universe.is_universe() && !slice.is_empty() && empty.is_empty();
}
/*!
  @verifies PPL-SPEC-001067
*/
bool finite_binary_strips_distinguish_strict_boundary_disjointness() {
  const Variable A(0), B(1), D(3);
  TBD_Shape source(4);
  source.add_constraint(A - B >= -2); source.add_constraint(A - B <= 3);
  source.add_constraint(D == 0);
  // All values in[-2,3] occur, with both endpoints attained. Strict cuts
  // exactly at an endpoint exclude that face rather than its hyperplane.
  return check_literal_scalar_relations(source, A - B, true, -2, true, 3);
}
/*!
  @verifies PPL-SPEC-001067
*/
bool three_term_functional_has_literal_box_vertex_extrema() {
  const Variable A(0), B(1), C(2);
  TBD_Shape source(4);
  source.add_constraint(A >= -1); source.add_constraint(A <= 2);
  source.add_constraint(B >= 0); source.add_constraint(B <= 2);
  source.add_constraint(C >= -2); source.add_constraint(C <= 1);
  //2A+3B-C is minimized at(-1,0,1), maximized at(2,2,-2).
  return check_literal_scalar_relations(source, 2*A + 3*B - C,
                                         true, -3, true, 12);
}
/*!
  @verifies PPL-SPEC-001067
*/
bool three_term_functionals_distinguish_two_real_rays_and_free_support() {
  const Variable A(0), B(1), C(2);
  TBD_Shape lower_ray(4), upper_ray(4), all(4);
  lower_ray.add_constraint(A >= -1); lower_ray.add_constraint(B >= 0);
  lower_ray.add_constraint(C <= 1);
  upper_ray.add_constraint(A <= 2); upper_ray.add_constraint(B <= 2);
  upper_ray.add_constraint(C >= -2);
  return check_literal_scalar_relations(lower_ray, 2*A + 3*B - C,
                                         true, -3, false, 0)
    && check_literal_scalar_relations(upper_ray, 2*A + 3*B - C,
                                       false, 0, true, 12)
    && check_literal_scalar_relations(all, 2*A + 3*B - C,
                                       false, 0, false, 0);
}

// A zero-dimensional nonempty shape consists of the unique empty tuple.
// A constant expression is true or false there by its literal integer value;
// saturation means that value is zero, independently of strictness.
/*!
  @verifies PPL-SPEC-001067
*/
bool
constant_relation_matrix(unsigned kind, bool empty) {
  for (dimension_type dim : {dimension_type(0), dimension_type(1),
                             dimension_type(3)}) {
    for (int constant : {-11, -1, 0, 1, 13}) {
      TBD_Shape shape(dim, empty ? EMPTY : UNIVERSE);
      const TBD_Shape original(shape);
      const Linear_Expression expression(constant);
      Constraint constraint(expression == 0);
      if (kind == 1)
        constraint = (expression >= 0);
      else if (kind == 2)
        constraint = (expression > 0);
      const bool truth = kind == 0 ? constant == 0
                        : kind == 1 ? constant >= 0 : constant > 0;
      Poly_Con_Relation expected = empty
        ? Poly_Con_Relation::is_included()
            && Poly_Con_Relation::is_disjoint()
            && Poly_Con_Relation::saturates()
        : truth ? Poly_Con_Relation::is_included()
                : Poly_Con_Relation::is_disjoint();
      if (!empty && constant == 0)
        expected = expected && Poly_Con_Relation::saturates();
      for (unsigned repetition = 0; repetition != 2; ++repetition) {
        const Poly_Con_Relation actual = shape.relation_with(constraint);
        if (actual != expected || !shape.OK() || shape != original) {
          nout << "constant relation kind=" << kind << " dimension=" << dim
               << " constant=" << constant << " empty=" << empty << '\n';
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001067 */
bool
constant_equalities_use_literal_truth_and_zero_saturation() {
  return constant_relation_matrix(0, false);
}

/*! @verifies PPL-SPEC-001067 */
bool
constant_weak_inequalities_use_literal_truth_and_zero_saturation() {
  return constant_relation_matrix(1, false);
}

/*! @verifies PPL-SPEC-001067 */
bool
constant_strict_inequalities_separate_saturation_from_inclusion() {
  return constant_relation_matrix(2, false);
}

/*! @verifies PPL-SPEC-001067 */
bool
empty_shapes_satisfy_every_constant_constraint_relation() {
  return constant_relation_matrix(0, true)
    && constant_relation_matrix(1, true)
    && constant_relation_matrix(2, true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_shape_has_all_constraint_relation_flags);
  DO_TEST(separated_unary_halfspaces_are_disjoint);
  DO_TEST(overlapping_unary_halfspaces_strictly_intersect);
  DO_TEST(stronger_lower_bound_implies_weaker_halfspace);
  DO_TEST(fixed_coordinate_saturates_closed_halfspace);
  DO_TEST(fixed_coordinate_saturates_equality_among_other_bounds);
  DO_TEST(lower_halfspace_is_disjoint_from_external_equality);
  DO_TEST(upper_halfspace_crosses_interior_equality);
  DO_TEST(negated_unary_halfspace_crosses_upper_bounded_axis);
  DO_TEST(zero_dimensional_universe_saturates_tautological_inequality);
  DO_TEST(zero_dimensional_universe_rejects_false_inequality);
  DO_TEST(zero_dimensional_universe_implies_strictly_positive_constant);
  DO_TEST(boundary_singleton_saturates_and_excludes_strict_halfspace);
  DO_TEST(fixed_axis_with_other_bounds_excludes_strict_boundary);
  DO_TEST(lower_halfline_touches_opposite_closed_halfspace);
  DO_TEST(upper_bound_excludes_strictly_larger_values);
  DO_TEST(stronger_upper_bound_implies_negated_lower_form);
  DO_TEST(positive_dimensional_shape_implies_constant_tautology);
  DO_TEST(empty_shape_subsumes_no_point);
  DO_TEST(zero_dimensional_universe_subsumes_empty_tuple_point);
  DO_TEST(positive_dimensional_constant_constraints_obey_vacuous_and_literal_truth);
  DO_TEST(finite_binary_strips_distinguish_strict_boundary_disjointness);
  DO_TEST(three_term_functional_has_literal_box_vertex_extrema);
  DO_TEST(three_term_functionals_distinguish_two_real_rays_and_free_support);
  DO_TEST(constant_equalities_use_literal_truth_and_zero_saturation);
  DO_TEST(constant_weak_inequalities_use_literal_truth_and_zero_saturation);
  DO_TEST(constant_strict_inequalities_separate_saturation_from_inclusion);
  DO_TEST(empty_shapes_satisfy_every_constant_constraint_relation);
END_MAIN
