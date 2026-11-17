/* Test Box::map_space_dimensions().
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
  @verifies PPL-SPEC-000966
*/
bool
empty_mapping_projects_universe_to_zero_dimensions() {
  Partial_Function function;

  TBox box(3);

  print_function(function, "*** function ***");
  print_constraints(box, "*** box ***");

  box.map_space_dimensions(function);

  Rational_Box known_result;

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000966
*/
bool
empty_mapping_preserves_emptiness() {
  Partial_Function function;

  TBox box(3, EMPTY);

  print_function(function, "*** function ***");
  print_constraints(box, "*** box ***");

  box.map_space_dimensions(function);

  Rational_Box known_result(0, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000966
*/
bool
permutation_mapping_resizes_empty_shape() {
  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  TBox box(3, EMPTY);

  print_function(function, "*** function ***");
  print_constraints(box, "*** box ***");

  box.map_space_dimensions(function);

  Rational_Box known_result(2, EMPTY);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000966
*/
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

  TBox box(3);
  box.add_constraints(cs);

  print_function(function, "*** function ***");
  print_constraints(box, "*** box ***");

  cs = box.minimized_constraints();
  box.map_space_dimensions(function);

  Rational_Box known_result(2);
  known_result.add_constraint(x == 1);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000966
*/
bool
project_onto_last_axis() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Partial_Function function;
  function.insert(2, 0);

  Constraint_System cs;
  cs.insert(x == 1);

  TBox box(3);
  box.add_constraints(cs);

  print_function(function, "*** function ***");
  print_constraints(box, "*** box ***");

  box.map_space_dimensions(function);

  Rational_Box known_result(1);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000966
*/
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

  TBox box(3);
  box.add_constraints(cs);

  print_function(function, "*** function ***");
  print_constraints(box, "*** box ***");

  box.map_space_dimensions(function);

  Rational_Box known_result(2);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000966
*/
bool
swap_bounded_coordinates() {
  Variable x(0);
  Variable y(1);

  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  TBox box(2);
  box.add_constraint(x <= 1);
  box.add_constraint(y <= -1);

  print_constraints(box, "*** box ***");
  print_function(function, "*** function ***");

  box.map_space_dimensions(function);

  Rational_Box known_result(2);
  known_result.add_constraint(x <= -1);
  known_result.add_constraint(y <= 1);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.map_space_dimension(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000966
*/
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
  TBox box(cs);

  Partial_Function function;
  function.insert(0, 2);
  function.insert(1, 1);
  function.insert(3, 0);

  print_function(function, "*** function ***");
  print_constraints(box, "*** box ***");

  box.map_space_dimensions(function);

  Rational_Box known_result(3);
  known_result.add_constraint(A == 0);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(C >= 0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.map_space_dimensions(function) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-000966
*/
bool
ignore_unused_mapping_entries_in_zero_dimensions() {
  Partial_Function function;
  function.insert(0, 1);
  function.insert(1, 0);

  TBox box(0);

  print_constraints(box, "*** box ***");
  print_function(function, "*** function ***");

  box.map_space_dimensions(function);

  Rational_Box known_result(0);

  bool ok = check_result(box, known_result);

  print_constraints(box, "*** box.map_space_dimension(function) ***");

  return ok;
}

/*! @verifies PPL-SPEC-000966 */
bool
box_identity_preserves_cached_values() {
  return Coordinate_Mapping_Fixture::identities<Rational_Box>();
}

/*! @verifies PPL-SPEC-000966 */
bool
box_fallbacks_match_literal_coordinates() {
  return Coordinate_Mapping_Fixture::fallback_values<Rational_Box>() &&
         Coordinate_Mapping_Fixture::fallback_values<Box<db_r_oc>>();
}

/*! @verifies PPL-SPEC-000966 */
bool
box_mapping_query_exceptions_release_temporaries() {
  return Coordinate_Mapping_Fixture::query_failures<Rational_Box>() &&
         Coordinate_Mapping_Fixture::query_failures<Box<db_r_oc>>();
}

/*! @verifies PPL-SPEC-000966 */
bool
box_identity_avoids_temporary_allocation() {
  return Coordinate_Mapping_Fixture::allocation_free_identity<Rational_Box>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(box_identity_preserves_cached_values);
  DO_TEST(box_fallbacks_match_literal_coordinates);
  DO_TEST(box_mapping_query_exceptions_release_temporaries);
  DO_TEST(box_identity_avoids_temporary_allocation);
  DO_TEST(empty_mapping_projects_universe_to_zero_dimensions);
  DO_TEST(empty_mapping_preserves_emptiness);
  DO_TEST(permutation_mapping_resizes_empty_shape);
  DO_TEST(retain_and_compact_selected_axes);
  DO_TEST(project_onto_last_axis);
  DO_TEST(project_and_reorder_remaining_axes);
  DO_TEST(swap_bounded_coordinates);
  DO_TEST(reorder_fixed_and_nonnegative_coordinates);
  DO_TEST(ignore_unused_mapping_entries_in_zero_dimensions);
END_MAIN
