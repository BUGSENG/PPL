/* Test BD_Shape::map_space_dimensions().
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

/*! @verifies PPL-SPEC-001106 */
bool
empty_mapping_projects_universe_to_zero_dimensions() {
  Partial_Function function;

  TBD_Shape bds(3);

  print_function(function, "*** function ***");
  print_constraints(bds, "*** bds ***");

  bds.map_space_dimensions(function);

  BD_Shape<mpq_class> known_result;

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.map_space_dimensions(function) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001106 */
bool
empty_mapping_preserves_emptiness() {
  Partial_Function function;

  TBD_Shape bds(3, EMPTY);

  print_function(function, "*** function ***");
  print_constraints(bds, "*** bds ***");

  bds.map_space_dimensions(function);

  BD_Shape<mpq_class> known_result(0, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.map_space_dimensions(function) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001106 */
bool
permutation_mapping_resizes_empty_shape() {
  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  TBD_Shape bds(3, EMPTY);

  print_function(function, "*** function ***");
  print_constraints(bds, "*** bds ***");

  bds.map_space_dimensions(function);

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.map_space_dimensions(function) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001106 */
bool
retain_and_compact_selected_axes() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Partial_Function function;
  function.insert(0, 0);
  function.insert(2, 1);

  Constraint_System cs;
  cs.insert(x == 1);
  cs.insert(z - x <= 3);

  TBD_Shape bds(cs);

  print_function(function, "*** function ***");
  print_constraints(bds, "*** bds ***");

  cs = bds.minimized_constraints();
  bds.map_space_dimensions(function);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x == 1);
  known_result.add_constraint(y - x <= 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.map_space_dimensions(function) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001106 */
bool
project_onto_last_axis() {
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

  TBD_Shape bds(cs);

  print_function(function, "*** function ***");
  print_constraints(bds, "*** bds ***");

  bds.map_space_dimensions(function);

  BD_Shape<mpq_class> known_result(1);
  known_result.add_constraint(x <= 4);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.map_space_dimensions(function) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001106 */
bool
project_and_reorder_remaining_axes() {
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

  TBD_Shape bds(cs);

  print_function(function, "*** function ***");
  print_constraints(bds, "*** bds ***");

  bds.map_space_dimensions(function);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 2);
  known_result.add_constraint(y <= 2);
  known_result.add_constraint(y - x <= 7);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.map_space_dimensions(function) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001106 */
bool
swap_bounded_coordinates() {
  Variable x(0);
  Variable y(1);

  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  TBD_Shape bds(2);
  bds.add_constraint(x <= 1);
  bds.add_constraint(y <= -1);
  bds.add_constraint(y - x <= 3);

  print_constraints(bds, "*** bds ***");
  print_function(function, "*** function ***");

  bds.map_space_dimensions(function);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= -1);
  known_result.add_constraint(y <= 1);
  known_result.add_constraint(x - y <= 3);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.map_space_dimension(function) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001106 */
bool
reorder_fixed_and_nonnegative_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(B >= 0);
  cs.insert(C >= 0);
  cs.insert(D == 0);
  cs.insert(B - A == 0);
  TBD_Shape bds(cs);

  Partial_Function function;
  function.insert(0, 2);
  function.insert(1, 1);
  function.insert(3, 0);

  print_function(function, "*** function ***");
  print_constraints(bds, "*** bds ***");

  bds.map_space_dimensions(function);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);
  known_result.add_constraint(B - C == 0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.map_space_dimensions(function) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001106 */
bool
ignore_unused_mapping_entries_in_zero_dimensions() {
  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  TBD_Shape bds(0);

  print_constraints(bds, "*** bds ***");
  print_function(function, "*** function ***");

  bds.map_space_dimensions(function);

  BD_Shape<mpq_class> known_result(0);

  bool ok = check_result(bds, known_result);

  print_constraints(bds, "*** bds.map_space_dimension(function) ***");

  return ok;
}

// Compare against a literal constraint system, independently of dimension maps.
/*!
  @verifies PPL-SPEC-001106
*/
template <typename Shape>
bool
map_matches(const Shape& actual, const Shape& known) {
  return actual == known
    && C_Polyhedron(actual) == C_Polyhedron(known);
}

// Reversal moves every unary bound and both directed relational cells.
/*! @verifies PPL-SPEC-001106 */
bool
map_reverse_and_inverse() {
  Variable A(0), B(1), C(2), D(3);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TBD_Shape shape(4);
    shape.add_constraint(A >= 0);
    shape.add_constraint(A <= 2);
    shape.add_constraint(B - A == 1);
    shape.add_constraint(C - B == 2);
    shape.add_constraint(D - C == 3);
    const TBD_Shape original(shape);
    if (cached != 0) {
      (void) shape.minimized_constraints();
    }
    Partial_Function reverse;
    reverse.insert(0, 3);
    reverse.insert(1, 2);
    reverse.insert(2, 1);
    reverse.insert(3, 0);
    shape.map_space_dimensions(reverse);
    TBD_Shape known(4);
    known.add_constraint(D >= 0);
    known.add_constraint(D <= 2);
    known.add_constraint(C - D == 1);
    known.add_constraint(B - C == 2);
    known.add_constraint(A - B == 3);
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

/*! @verifies PPL-SPEC-001106 */
bool
map_asymmetric_four_cycle() {
  Variable A(0), B(1), C(2), D(3);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TBD_Shape shape(4);
    shape.add_constraint(A - B <= 1);
    shape.add_constraint(B - C <= 2);
    shape.add_constraint(C - D <= 3);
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
    TBD_Shape known(4);
    known.add_constraint(B - D <= 1);
    known.add_constraint(D - A <= 2);
    known.add_constraint(A - C <= 3);
    known.add_constraint(C - B <= 4);
    known.add_constraint(B >= 0);
    if (!map_matches(shape, known)) {
      return false;
    }
  }
  return true;
}

// Eliminating B and D leaves intervals [A-1,C+2] and [C-3,E+4].
/*! @verifies PPL-SPEC-001106 */
bool
map_project_two_mediators() {
  Variable A(0), B(1), C(2), D(3), E(4);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TBD_Shape shape(5);
    shape.add_constraint(A - B <= 1);
    shape.add_constraint(B - C <= 2);
    shape.add_constraint(C - D <= 3);
    shape.add_constraint(D - E <= 4);
    shape.add_constraint(E >= -2);
    shape.add_constraint(A <= 8);
    if (cached != 0) {
      (void) shape.minimized_constraints();
    }
    Partial_Function project;
    project.insert(4, 0);
    project.insert(0, 1);
    project.insert(2, 2);
    shape.map_space_dimensions(project);
    TBD_Shape known(3);
    known.add_constraint(B - C <= 3);
    known.add_constraint(C - A <= 7);
    known.add_constraint(A >= -2);
    known.add_constraint(B <= 8);
    if (!map_matches(shape, known)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001106 */
bool
map_pending_negative_cycle() {
  Variable A(0), B(1), C(2);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TBD_Shape shape(4);
    shape.add_constraint(A - B <= 0);
    shape.add_constraint(B - C <= 0);
    shape.add_constraint(C - A <= -1);
    if (cached != 0) {
      (void) shape.minimized_constraints();
    }
    Partial_Function project;
    project.insert(3, 0);
    project.insert(2, 1);
    shape.map_space_dimensions(project);
    if (!map_matches(shape, TBD_Shape(2, EMPTY))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001106 */
bool
map_all_removed_and_zero_dimensional() {
  Variable A(0), B(1), C(2);
  Partial_Function remove_all;
  TBD_Shape rational_frame(3);
  rational_frame.add_constraint(2*A == 1);
  rational_frame.add_constraint(B - A == 2);
  rational_frame.map_space_dimensions(remove_all);
  if (!map_matches(rational_frame, TBD_Shape(0))) {
    return false;
  }
  TBD_Shape contradiction(3);
  contradiction.add_constraint(A - B <= 0);
  contradiction.add_constraint(B - C <= 0);
  contradiction.add_constraint(C - A <= -1);
  contradiction.map_space_dimensions(remove_all);
  if (!map_matches(contradiction, TBD_Shape(0, EMPTY))) {
    return false;
  }
  for (unsigned empty = 0; empty != 2; ++empty) {
    TBD_Shape zero(0, empty != 0 ? EMPTY : UNIVERSE);
    const TBD_Shape known(zero);
    zero.map_space_dimensions(remove_all);
    zero.map_space_dimensions(remove_all);
    if (!map_matches(zero, known)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001106 */
bool
map_reduced_identity_then_new_constraint() {
  Variable A(0), B(1), C(2);
  TBD_Shape shape(3);
  shape.add_constraint(A >= -2);
  shape.add_constraint(A <= 5);
  shape.add_constraint(B - A >= 1);
  shape.add_constraint(B - A <= 3);
  shape.add_constraint(C - B == 2);
  TBD_Shape known(shape);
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

/*! @verifies PPL-SPEC-001106 */
bool
map_successive_partial_projections() {
  Variable A(0), B(1), C(2), D(3), E(4);
  TBD_Shape shape(5);
  shape.add_constraint(A - B <= 1);
  shape.add_constraint(B - C <= 2);
  shape.add_constraint(C - D <= 3);
  shape.add_constraint(D - E <= 4);
  shape.add_constraint(E >= -2);
  shape.add_constraint(A <= 8);
  TBD_Shape direct(shape);
  Partial_Function first;
  first.insert(3, 0);
  first.insert(0, 1);
  first.insert(2, 2);
  shape.map_space_dimensions(first);
  Partial_Function second;
  second.insert(2, 0);
  second.insert(0, 1);
  shape.map_space_dimensions(second);
  Partial_Function composite;
  composite.insert(2, 0);
  composite.insert(3, 1);
  direct.map_space_dimensions(composite);
  TBD_Shape known(2);
  known.add_constraint(A - B <= 3);
  return map_matches(shape, known) && map_matches(direct, known);
}

/*! @verifies PPL-SPEC-001106 */
bool
map_sparse_source_dense_target() {
  Variable A(0), C(2), F(5), B(1);
  for (unsigned cached = 0; cached != 2; ++cached) {
    TBD_Shape shape(6);
    shape.add_constraint(A >= -2);
    shape.add_constraint(A <= 5);
    shape.add_constraint(C - A == 2);
    shape.add_constraint(F - C >= -3);
    shape.add_constraint(F - C <= 4);
    if (cached != 0) {
      (void) shape.minimized_constraints();
    }
    Partial_Function project;
    project.insert(5, 0);
    project.insert(2, 1);
    project.insert(0, 2);
    shape.map_space_dimensions(project);
    TBD_Shape known(3);
    known.add_constraint(C >= -2);
    known.add_constraint(C <= 5);
    known.add_constraint(B - C == 2);
    known.add_constraint(A - B >= -3);
    known.add_constraint(A - B <= 4);
    if (!map_matches(shape, known)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001106 */
bool
bd_identity_preserves_cached_values() {
  return Coordinate_Mapping_Fixture::identities<BD_Shape<mpq_class>>() &&
         Coordinate_Mapping_Fixture::identities<BD_Shape<double>>();
}

/*! @verifies PPL-SPEC-001106 */
bool
bd_fallbacks_match_literal_coordinates() {
  return Coordinate_Mapping_Fixture::fallback_values<BD_Shape<mpq_class>>() &&
         Coordinate_Mapping_Fixture::fallback_values<BD_Shape<double>>();
}

/*! @verifies PPL-SPEC-001106 */
bool
bd_mapping_query_exceptions_release_temporaries() {
  return Coordinate_Mapping_Fixture::query_failures<BD_Shape<mpq_class>>() &&
         Coordinate_Mapping_Fixture::query_failures<BD_Shape<double>>();
}

/*! @verifies PPL-SPEC-001106 */
bool
bd_identity_avoids_temporary_allocation() {
  return Coordinate_Mapping_Fixture::allocation_free_identity<BD_Shape<mpq_class>>() &&
         Coordinate_Mapping_Fixture::allocation_free_identity<BD_Shape<double>>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(bd_identity_preserves_cached_values);
  DO_TEST(bd_fallbacks_match_literal_coordinates);
  DO_TEST(bd_mapping_query_exceptions_release_temporaries);
  DO_TEST(bd_identity_avoids_temporary_allocation);
  DO_TEST(empty_mapping_projects_universe_to_zero_dimensions);
  DO_TEST(empty_mapping_preserves_emptiness);
  DO_TEST(permutation_mapping_resizes_empty_shape);
  DO_TEST(retain_and_compact_selected_axes);
  DO_TEST(project_onto_last_axis);
  DO_TEST(project_and_reorder_remaining_axes);
  DO_TEST(swap_bounded_coordinates);
  DO_TEST(reorder_fixed_and_nonnegative_coordinates);
  DO_TEST(ignore_unused_mapping_entries_in_zero_dimensions);
  DO_TEST(map_reverse_and_inverse);
  DO_TEST(map_asymmetric_four_cycle);
  DO_TEST(map_project_two_mediators);
  DO_TEST(map_pending_negative_cycle);
  DO_TEST(map_all_removed_and_zero_dimensional);
  DO_TEST(map_reduced_identity_then_new_constraint);
  DO_TEST(map_successive_partial_projections);
  DO_TEST(map_sparse_source_dense_target);
END_MAIN
