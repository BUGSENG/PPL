/* Test Octagonal_Shape::map_space_dimensions().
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
#include "coordinatemappingfixture.hh"

namespace {

/*!
  @verifies PPL-SPEC-001202
*/
bool
empty_mapping_projects_universe_to_zero_dimensions() {
  Partial_Function function;

  TOctagonal_Shape oc1(3);

  print_function(function, "*** function ***");
  print_constraints(oc1, "*** oc1 ***");

  oc1.map_space_dimensions(function);

  Octagonal_Shape<mpq_class> known_result;

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.map_space_dimensions(function) ***");

return ok;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
empty_mapping_projects_empty_to_zero_dimensions() {
  Partial_Function function;

  TOctagonal_Shape oc1(3, EMPTY);

  print_function(function, "*** function ***");
  print_constraints(oc1, "*** oc1 ***");

  oc1.map_space_dimensions(function);

  Octagonal_Shape<mpq_class> known_result(0, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
permuting_empty_preserves_emptiness_and_codomain_dimension() {
  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  TOctagonal_Shape oc1(3, EMPTY);

  print_function(function, "*** function ***");
  print_constraints(oc1, "*** oc1 ***");

  oc1.map_space_dimensions(function);

  Octagonal_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
mapping_compacts_a_coordinate_gap_and_preserves_difference_bounds() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Partial_Function function;
  function.insert(0, 0);
  function.insert(2, 1);

  Constraint_System cs;
  cs.insert(x == 1);
  cs.insert(z - x <= 3);

  TOctagonal_Shape oc1(cs);

  print_function(function, "*** function ***");
  print_constraints(oc1, "*** oc1 ***");

  oc1.map_space_dimensions(function);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x == 1);
  known_result.add_constraint(y - x <= 3);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
mapping_one_retained_coordinate_keeps_implied_unary_bounds() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Partial_Function function;
  function.insert(2, 0);

  Constraint_System cs;
  cs.insert(x == 1);
  cs.insert(z - x <= 3);
  cs.insert(z - y <= 7);
  cs.insert(y - x <= 2);

  TOctagonal_Shape oc1(cs);

  print_function(function, "*** function ***");
  print_constraints(oc1, "*** oc1 ***");

  oc1.map_space_dimensions(function);

  Octagonal_Shape<mpq_class> known_result(1);
  known_result.add_constraint(x <= 4);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
mapping_projects_and_reverses_two_retained_coordinates() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Partial_Function function;
  function.insert(2, 1);
  function.insert(1, 0);


  Constraint_System cs;
  cs.insert(x == 1);
  cs.insert(z - x <= 1);
  cs.insert(z - y <= 7);
  cs.insert(y - x <= 1);

  TOctagonal_Shape oc1(cs);

  print_function(function, "*** function ***");
  print_constraints(oc1, "*** oc1 ***");

  oc1.map_space_dimensions(function);

  Octagonal_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y - x <= 7);
  known_result.add_constraint(x + y <= 4);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
empty_mapping_preserves_zero_dimensional_universe() {
  Partial_Function function;

  TOctagonal_Shape oc1;

  print_function(function, "*** function ***");
  print_constraints(oc1, "*** oc1 ***");

  oc1.map_space_dimensions(function);

  Octagonal_Shape<mpq_class> known_result;

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
permuting_an_inconsistent_cycle_preserves_emptiness() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Partial_Function function;
  function.insert(2, 1);
  function.insert(1, 0);
  function.insert(0, 2);

  Constraint_System cs;
  cs.insert(x == 1);
  cs.insert(z - x <= 1);
  cs.insert(y - z <= -3);
  cs.insert(x - y <= 1);

  TOctagonal_Shape oc1(cs);

  print_function(function, "*** function ***");
  print_constraints(oc1, "*** oc1 ***");

  Octagonal_Shape<mpq_class> known_result(3, EMPTY);

  oc1.map_space_dimensions(function);

  bool ok = (Octagonal_Shape<mpq_class>(oc1) == known_result);

  print_constraints(oc1, "*** oc1.map_space_dimensions(function) ***");

  return ok;
}

// Compare against a literal constraint system, independently of dimension maps.
/*!
  @verifies PPL-SPEC-001202
*/
template <typename Shape>
bool
map_matches(const Shape& actual, const Shape& known) {
  return actual == known
    && C_Polyhedron(actual) == C_Polyhedron(known);
}

// Mixed-sign equalities distinguish all four signed relational forms.
/*!
  @verifies PPL-SPEC-001202
*/
bool
map_reverse_and_inverse() {
  Variable A(0), B(1), C(2), D(3);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TOctagonal_Shape shape(4);
    shape.add_constraint(A >= -1);
    shape.add_constraint(A <= 2);
    shape.add_constraint(B + A == 3);
    shape.add_constraint(C - A == -2);
    shape.add_constraint(D + A == -1);
    const TOctagonal_Shape original(shape);
    if (cached != 0) {
      (void) shape.minimized_constraints();
    }
    Partial_Function reverse;
    reverse.insert(0, 3);
    reverse.insert(1, 2);
    reverse.insert(2, 1);
    reverse.insert(3, 0);
    shape.map_space_dimensions(reverse);
    TOctagonal_Shape known(4);
    known.add_constraint(D >= -1);
    known.add_constraint(D <= 2);
    known.add_constraint(C + D == 3);
    known.add_constraint(B - D == -2);
    known.add_constraint(A + D == -1);
    if (!map_matches(shape, known)) {
      return false;
    }
    shape.map_space_dimensions(reverse);
    if (!map_matches(shape, original)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
map_asymmetric_four_cycle() {
  Variable A(0), B(1), C(2), D(3);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TOctagonal_Shape shape(4);
    shape.add_constraint(A + B <= 3);
    shape.add_constraint(B - C <= 2);
    shape.add_constraint(C + D >= -1);
    shape.add_constraint(D - A <= 4);
    shape.add_constraint(A >= 0);
    if (cached != 0) {
      (void) shape.minimized_constraints();
    }
    Partial_Function cycle;
    cycle.insert(0, 1);
    cycle.insert(1, 3);
    cycle.insert(2, 0);
    cycle.insert(3, 2);
    shape.map_space_dimensions(cycle);
    TOctagonal_Shape known(4);
    known.add_constraint(B + D <= 3);
    known.add_constraint(D - A <= 2);
    known.add_constraint(A + C >= -1);
    known.add_constraint(C - B <= 4);
    known.add_constraint(B >= 0);
    if (!map_matches(shape, known)) {
      return false;
    }
  }
  return true;
}

// Eliminating B and D leaves intervals [C-2,3-A] and [E-4,5-C].
/*!
  @verifies PPL-SPEC-001202
*/
bool
map_project_two_mediators() {
  Variable A(0), B(1), C(2), D(3), E(4);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TOctagonal_Shape shape(5);
    shape.add_constraint(A + B <= 3);
    shape.add_constraint(C - B <= 2);
    shape.add_constraint(C + D <= 5);
    shape.add_constraint(E - D <= 4);
    shape.add_constraint(A >= -2);
    shape.add_constraint(E <= 8);
    if (cached != 0) {
      (void) shape.minimized_constraints();
    }
    Partial_Function project;
    project.insert(4, 0);
    project.insert(0, 1);
    project.insert(2, 2);
    shape.map_space_dimensions(project);
    TOctagonal_Shape known(3);
    known.add_constraint(B + C <= 5);
    known.add_constraint(C + A <= 9);
    known.add_constraint(B >= -2);
    known.add_constraint(A <= 8);
    if (!map_matches(shape, known)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
map_pending_signed_cycle() {
  Variable A(0), B(1), C(2);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TOctagonal_Shape shape(4);
    shape.add_constraint(A + B <= 0);
    shape.add_constraint(C - B <= 0);
    shape.add_constraint(-C - A <= -1);
    if (cached != 0) {
      (void) shape.minimized_constraints();
    }
    Partial_Function project;
    project.insert(3, 0);
    project.insert(2, 1);
    shape.map_space_dimensions(project);
    if (!map_matches(shape, TOctagonal_Shape(2, EMPTY))) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
map_all_removed_and_zero_dimensional() {
  Variable A(0), B(1), C(2);
  Partial_Function remove_all;
  TOctagonal_Shape rational_frame(3);
  rational_frame.add_constraint(2*A == 1);
  rational_frame.add_constraint(B + A == 2);
  rational_frame.map_space_dimensions(remove_all);
  if (!map_matches(rational_frame, TOctagonal_Shape(0))) {
    return false;
  }
  TOctagonal_Shape contradiction(3);
  contradiction.add_constraint(A + B <= 0);
  contradiction.add_constraint(C - B <= 0);
  contradiction.add_constraint(-C - A <= -1);
  contradiction.map_space_dimensions(remove_all);
  if (!map_matches(contradiction, TOctagonal_Shape(0, EMPTY))) {
    return false;
  }
  for (unsigned empty = 0; empty != 2; ++empty) {
    TOctagonal_Shape zero(0, empty != 0 ? EMPTY : UNIVERSE);
    const TOctagonal_Shape known(zero);
    zero.map_space_dimensions(remove_all);
    zero.map_space_dimensions(remove_all);
    if (!map_matches(zero, known)) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
map_cached_identity_then_new_constraint() {
  Variable A(0), B(1), C(2);
  TOctagonal_Shape shape(3);
  shape.add_constraint(A >= -2);
  shape.add_constraint(A <= 5);
  shape.add_constraint(B + A >= 1);
  shape.add_constraint(B + A <= 3);
  shape.add_constraint(C - B == 2);
  TOctagonal_Shape known(shape);
  Partial_Function identity;
  identity.insert(0, 0);
  identity.insert(1, 1);
  identity.insert(2, 2);
  for (unsigned repeat = 0; repeat != 2; ++repeat) {
    (void) shape.minimized_constraints();
    shape.map_space_dimensions(identity);
    if (!map_matches(shape, known)) {
      return false;
    }
  }
  shape.add_constraint(C <= 6);
  known.add_constraint(C <= 6);
  shape.map_space_dimensions(identity);
  return map_matches(shape, known);
}

// The removed B must belong to [2-C,5-D], hence D-C <= 3.
/*!
  @verifies PPL-SPEC-001202
*/
bool
map_successive_partial_projections() {
  Variable A(0), B(1), C(2), D(3);
  TOctagonal_Shape shape(5);
  shape.add_constraint(A + B == 3);
  shape.add_constraint(C - D <= 2);
  shape.add_constraint(D - C <= 4);
  shape.add_constraint(A - C <= 1);
  shape.add_constraint(B + D <= 5);
  TOctagonal_Shape direct(shape);
  Partial_Function first;
  first.insert(3, 0);
  first.insert(1, 1);
  first.insert(2, 2);
  shape.map_space_dimensions(first);
  Partial_Function second;
  second.insert(2, 1);
  second.insert(0, 0);
  shape.map_space_dimensions(second);
  Partial_Function composite;
  composite.insert(3, 0);
  composite.insert(2, 1);
  direct.map_space_dimensions(composite);
  TOctagonal_Shape known(2);
  known.add_constraint(B - A <= 2);
  known.add_constraint(A - B <= 3);
  return map_matches(shape, known) && map_matches(direct, known);
}

/*!
  @verifies PPL-SPEC-001202
*/
bool
map_sparse_source_dense_target() {
  Variable A(0), C(2), F(5), B(1);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TOctagonal_Shape shape(6);
    shape.add_constraint(A >= -2);
    shape.add_constraint(A <= 5);
    shape.add_constraint(C - A == 2);
    shape.add_constraint(C + F == 3);
    if (cached != 0) {
      (void) shape.minimized_constraints();
    }
    Partial_Function project;
    project.insert(5, 0);
    project.insert(2, 1);
    project.insert(0, 2);
    shape.map_space_dimensions(project);
    TOctagonal_Shape known(3);
    known.add_constraint(C >= -2);
    known.add_constraint(C <= 5);
    known.add_constraint(B - C == 2);
    known.add_constraint(B + A == 3);
    if (!map_matches(shape, known)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001202 */
bool
octagonal_identity_preserves_cached_values() {
  return Coordinate_Mapping_Fixture::identities<Octagonal_Shape<mpq_class>>();
}

/*! @verifies PPL-SPEC-001202 */
bool
octagonal_fallbacks_match_literal_coordinates() {
  return Coordinate_Mapping_Fixture::fallback_values<Octagonal_Shape<mpq_class>>() &&
         Coordinate_Mapping_Fixture::fallback_values<Octagonal_Shape<double>>();
}

/*! @verifies PPL-SPEC-001202 */
bool
octagonal_mapping_query_exceptions_release_temporaries() {
  return Coordinate_Mapping_Fixture::query_failures<Octagonal_Shape<mpq_class>>() &&
         Coordinate_Mapping_Fixture::query_failures<Octagonal_Shape<double>>();
}

/*! @verifies PPL-SPEC-001202 */
bool
octagonal_identity_avoids_temporary_allocation() {
  return Coordinate_Mapping_Fixture::allocation_free_identity<Octagonal_Shape<mpq_class>>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(octagonal_identity_preserves_cached_values);
  DO_TEST(octagonal_fallbacks_match_literal_coordinates);
  DO_TEST(octagonal_mapping_query_exceptions_release_temporaries);
  DO_TEST(octagonal_identity_avoids_temporary_allocation);
  DO_TEST(empty_mapping_projects_universe_to_zero_dimensions);
  DO_TEST(empty_mapping_projects_empty_to_zero_dimensions);
  DO_TEST(permuting_empty_preserves_emptiness_and_codomain_dimension);
  DO_TEST(mapping_compacts_a_coordinate_gap_and_preserves_difference_bounds);
  DO_TEST(mapping_one_retained_coordinate_keeps_implied_unary_bounds);
  DO_TEST(mapping_projects_and_reverses_two_retained_coordinates);
  DO_TEST(empty_mapping_preserves_zero_dimensional_universe);
  DO_TEST(permuting_an_inconsistent_cycle_preserves_emptiness);
  DO_TEST(map_reverse_and_inverse);
  DO_TEST(map_asymmetric_four_cycle);
  DO_TEST(map_project_two_mediators);
  DO_TEST(map_pending_signed_cycle);
  DO_TEST(map_all_removed_and_zero_dimensional);
  DO_TEST(map_cached_identity_then_new_constraint);
  DO_TEST(map_successive_partial_projections);
  DO_TEST(map_sparse_source_dense_target);
END_MAIN
