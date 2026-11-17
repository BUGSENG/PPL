/* Test Box::CC76_narrowing_assign().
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
#include <array>

namespace {

/*! @verifies PPL-SPEC-001037 */
bool
narrowing_replaces_finite_endpoints_from_larger_operand() {
  Variable x(0);
  Variable y(1);

  TBox box1(3);
  box1.add_constraint(x <= 1);
  box1.add_constraint(y <= 7);
  box1.add_constraint(-y <= 6);

  TBox box2(3);
  box2.add_constraint(-x <= 3);
  box2.add_constraint(y <= 2);
  box2.add_constraint(-y <= 5);
  box2.add_constraint(x <= 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box2.CC76_narrowing_assign(box1);

  Rational_Box known_result(3);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(-x <= 3);
  known_result.add_constraint(-y <= 6);
  known_result.add_constraint(y <= 7);

  bool ok = check_result(box2, known_result);

  print_constraints(box2, "*** box2.CC76_narrowing_assign(box1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001037 */
bool
narrowing_keeps_unbounded_operand_coordinates() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box1(4);
  box1.add_constraint(z <= 1);

  TBox box2(4);
  box2.add_constraint(-y <= 3);
  box2.add_constraint(-x <= 2);
  box2.add_constraint(x <= 3);
  box2.add_constraint(z <= 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box2.CC76_narrowing_assign(box1);

  Rational_Box known_result(4);
  known_result.add_constraint(z <= 1);
  known_result.add_constraint(-y <= 3);
  known_result.add_constraint(-x <= 2);
  known_result.add_constraint(x <= 3);

  bool ok = check_result(box2, known_result);

  print_constraints(box2, "*** box2.CC76_narrowing_assign(box1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001037 */
bool
narrowing_preserves_hidden_empty_receiver() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box1(3);
  TBox box2(3);

  box1.add_constraint(z <= 1);
  Rational_Box known_result(3, EMPTY);

  box2.add_constraint(-y <= 3);
  box2.add_constraint(x >= 4);
  box2.add_constraint(x <= 3);
  box2.add_constraint(z <= 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box2.CC76_narrowing_assign(box1);

  bool ok = check_result(box2, known_result);

  print_constraints(box2, "*** box2.CC76_narrowing_assign(box1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001037 */
bool
narrowing_of_two_inconsistent_shapes_is_empty() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBox box1(3);
  box1.add_constraint(z <= 1);
  box1.add_constraint(z >= 3);

  TBox box2(3);
  box2.add_constraint(-y <= 3);
  box2.add_constraint(x >= 4);
  box2.add_constraint(x <= 3);
  box2.add_constraint(z <= 0);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box2.CC76_narrowing_assign(box1);

  Rational_Box known_result(3, EMPTY);

  bool ok = check_result(box2, known_result);

  print_constraints(box2, "*** box2.CC76_narrowing_assign(box1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001037 */
bool
narrowing_zero_dimensional_empty_receiver() {
  TBox box1;
  TBox box2(0, EMPTY);
  Rational_Box known_result(box2);

  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  box2.CC76_narrowing_assign(box1);

  bool ok = check_result(box2, known_result);

  print_constraints(box2, "*** box2.CC76_narrowing_assign(box1) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001037 */
bool
reject_narrowing_between_different_dimensions() {
  Variable y(1);

  TBox box1(1);
  TBox box2(2);

  Constraint_System cs;
  cs.insert(y >= 6);

  try {
    // This is an invalid use of the method
    // Box::CC76_narrowing_assign(box2, cs): it is
    // illegal to apply this method to two polyhedra that are not
    // dimension-compatible.
    box2.CC76_narrowing_assign(box1);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

} // namespace

namespace {

/*!
  @verifies PPL-SPEC-001037
*/
typedef Box<rt_r_oc> Stable_Narrowing_Box;

/*!
  @verifies PPL-SPEC-001037
*/
struct Narrowing_Range {
  int lower;
  int upper;
  bool lower_finite;
  bool upper_finite;
  bool lower_open;
  bool upper_open;
};

/*!
  @verifies PPL-SPEC-001037
*/
enum Stable_Narrowing_Model {
  NARROW_IDENTICAL_FINITE,
  NARROW_STABLE_LOWER,
  NARROW_STABLE_UPPER,
  NARROW_PREVIOUS_INFINITE,
  NARROW_SHARED_OPEN_ENDPOINTS,
  NARROW_SELF_ALIAS
};

/*!
  @verifies PPL-SPEC-001037
*/
void
insert_narrowing_range(Constraint_System& rows, Variable v,
                       const Narrowing_Range& r, int offset) {
  if (r.lower_finite) {
    const int bound = r.lower + 2*offset;
    rows.insert(r.lower_open ? 2*v > bound : 2*v >= bound);
  }
  if (r.upper_finite) {
    const int bound = r.upper + 2*offset;
    rows.insert(r.upper_open ? 2*v < bound : 2*v <= bound);
  }
}

// The decreasing-iteration precondition is current <= previous. Finite
// previous endpoints are restored where current has finite endpoints;
// infinity in previous leaves the stronger current endpoint unchanged.
// The open-endpoint model uses matching current and previous openness.
/*!
  @verifies PPL-SPEC-001037
*/
bool
stable_narrowing_history(Stable_Narrowing_Model model) {
  for (unsigned axis : {0U, 1U, 2U}) {
    for (int offset : {-3, 0, 4}) {
      for (bool warm : {false, true}) {
        std::array<Narrowing_Range, 3> current = {{
          {0, 4, true, true, false, false},
          {-2, 6, true, true, false, false},
          {10, 10, true, true, false, false}
        }};
        std::array<Narrowing_Range, 3> previous = current;
        std::array<Narrowing_Range, 3> expected = current;
        if (model == NARROW_STABLE_LOWER) {
          previous.at(0).upper = 8;
          expected.at(0).upper = 8;
        }
        else if (model == NARROW_STABLE_UPPER) {
          previous.at(0).lower = -4;
          expected.at(0).lower = -4;
        }
        else if (model == NARROW_PREVIOUS_INFINITE) {
          previous.at(0).lower_finite = false;
          previous.at(0).upper = 8;
          expected.at(0).upper = 8;
          previous.at(1).upper_finite = false;
          previous.at(1).lower = -6;
          expected.at(1).lower = -6;
        }
        else if (model == NARROW_SHARED_OPEN_ENDPOINTS) {
          current.at(0).lower_open = true;
          current.at(0).upper_open = true;
          previous.at(0).lower_open = true;
          previous.at(0).upper_open = true;
          previous.at(0).upper = 8;
          expected.at(0) = current.at(0);
          expected.at(0).upper = 8;
          current.at(1).upper_open = true;
          previous.at(1).upper_open = true;
          expected.at(1) = current.at(1);
        }
        Constraint_System current_rows, previous_rows, expected_rows;
        for (unsigned i = 0; i != 3; ++i) {
          const Variable v((i + axis) % 3);
          insert_narrowing_range(current_rows, v, current.at(i), offset);
          insert_narrowing_range(previous_rows, v, previous.at(i), offset);
          insert_narrowing_range(expected_rows, v, expected.at(i), offset);
        }
        const Rational_Reference::Polyhedron current_set(current_rows);
        const Rational_Reference::Polyhedron previous_set(previous_rows);
        const Rational_Reference::Polyhedron expected_set(expected_rows);
        if (!previous_set.contains(current_set)
            || !previous_set.contains(expected_set)
            || !expected_set.contains(current_set)) {
          return false;
        }
        Stable_Narrowing_Box actual(current_rows), old(previous_rows);
        if (warm) {
          actual.is_empty();
          old.is_empty();
        }
        for (unsigned repetition = 0; repetition != 3; ++repetition) {
          if (model == NARROW_SELF_ALIAS) {
            actual.CC76_narrowing_assign(actual);
          }
          else {
            actual.CC76_narrowing_assign(old);
          }
          if (!actual.OK() || !old.OK()
              || Rational_Reference::Polyhedron(actual.constraints()) != expected_set
              || Rational_Reference::Polyhedron(old.constraints()) != previous_set) {
            nout << "stable narrowing: model=" << model << " axis=" << axis
                 << " offset=" << offset << " warm=" << warm
                 << " repetition=" << repetition << '\n';
            print_constraints(actual, "*** computed narrowing ***");
            print_constraints(expected_set, "*** literal endpoint result ***");
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001037 */
bool
identical_finite_narrowing_endpoints_preserve_the_entire_box() {
  return stable_narrowing_history(NARROW_IDENTICAL_FINITE);
}

/*! @verifies PPL-SPEC-001037 */
bool
narrowing_restores_a_finite_upper_endpoint_beside_a_stable_lower() {
  return stable_narrowing_history(NARROW_STABLE_LOWER);
}

/*! @verifies PPL-SPEC-001037 */
bool
narrowing_restores_a_finite_lower_endpoint_beside_a_stable_upper() {
  return stable_narrowing_history(NARROW_STABLE_UPPER);
}

/*! @verifies PPL-SPEC-001037 */
bool
infinite_previous_endpoints_keep_the_stronger_current_halfline() {
  return stable_narrowing_history(NARROW_PREVIOUS_INFINITE);
}

/*! @verifies PPL-SPEC-001037 */
bool
narrowing_preserves_shared_open_endpoints_at_stable_values() {
  return stable_narrowing_history(NARROW_SHARED_OPEN_ENDPOINTS);
}

/*! @verifies PPL-SPEC-001037 */
bool
self_aliased_finite_narrowing_is_idempotent() {
  return stable_narrowing_history(NARROW_SELF_ALIAS);
}

} // namespace

namespace {

/*!
  @verifies PPL-SPEC-001037
*/
typedef Box<rt_r_oc> Complete_Boundary_Box;

/*!
  @verifies PPL-SPEC-001037
*/
struct Complete_Narrowing_Range {
  int lower;
  int upper;
  bool lower_finite;
  bool upper_finite;
  bool lower_open;
  bool upper_open;
};

/*!
  @verifies PPL-SPEC-001037
*/
enum Complete_Narrowing_Model {
  COMPLETE_OPEN_UPPER,
  COMPLETE_OPEN_LOWER,
  COMPLETE_OPEN_BOTH,
  COMPLETE_CLOSED_PREVIOUS,
  COMPLETE_EQUAL_NUMERIC_VALUES,
  COMPLETE_MIXED_INFINITIES,
  COMPLETE_SELF_ALIAS
};

/*!
  @verifies PPL-SPEC-001037
*/
void
insert_complete_narrowing_range(Constraint_System& rows, Variable v,
                                const Complete_Narrowing_Range& r,
                                int denominator, int offset) {
  if (r.lower_finite) {
    const int lower = r.lower + denominator*offset;
    rows.insert(r.lower_open ? denominator*v > lower : denominator*v >= lower);
  }
  if (r.upper_finite) {
    const int upper = r.upper + denominator*offset;
    rows.insert(r.upper_open ? denominator*v < upper : denominator*v <= upper);
  }
}

// Literal endpoint tables specify the previous finite boundaries, including
// openness. Only a previous infinite endpoint retains the current endpoint.
/*!
  @verifies PPL-SPEC-001037
*/
bool
complete_narrowing_history(Complete_Narrowing_Model model) {
  unsigned calls = 0;
  for (unsigned axis : {0U, 1U, 2U}) {
    for (int denominator : {1, 2}) {
      for (int offset : {-3, 0, 4}) {
        for (bool warm : {false, true}) {
          std::array<Complete_Narrowing_Range, 3> current = {{
            {2, 18, true, true, false, false},
            {-4, 8, true, true, false, false},
            {10, 10, true, true, false, false}
          }};
          std::array<Complete_Narrowing_Range, 3> previous = current;
          previous.at(0) = {0, 20, true, true, false, false};
          if (model == COMPLETE_OPEN_UPPER || model == COMPLETE_OPEN_BOTH) {
            previous.at(0).upper_open = true;
          }
          if (model == COMPLETE_OPEN_LOWER || model == COMPLETE_OPEN_BOTH) {
            previous.at(0).lower_open = true;
          }
          if (model == COMPLETE_CLOSED_PREVIOUS) {
            current.at(0).lower_open = true;
            current.at(0).upper_open = true;
          }
          if (model == COMPLETE_EQUAL_NUMERIC_VALUES) {
            current.at(0) = {0, 20, true, true, true, true};
          }
          std::array<Complete_Narrowing_Range, 3> expected = previous;
          if (model == COMPLETE_MIXED_INFINITIES) {
            previous.at(0) = {0, 20, false, true, false, true};
            expected.at(0) = {2, 20, true, true, false, true};
            current.at(1) = {2, 18, true, true, false, false};
            previous.at(1) = {0, 20, true, false, true, false};
            expected.at(1) = {0, 18, true, true, true, false};
            previous.at(2) = {0, 20, true, true, false, false};
            expected.at(2) = previous.at(2);
          }
          if (model == COMPLETE_SELF_ALIAS) {
            current.at(0).upper_open = true;
            previous = current;
            expected = current;
          }
          Constraint_System current_rows, previous_rows, expected_rows;
          for (unsigned i = 0; i != 3; ++i) {
            const Variable v((i + axis) % 3);
            insert_complete_narrowing_range(current_rows, v, current.at(i),
                                             denominator, offset);
            insert_complete_narrowing_range(previous_rows, v, previous.at(i),
                                             denominator, offset);
            insert_complete_narrowing_range(expected_rows, v, expected.at(i),
                                             denominator, offset);
          }
          const Rational_Reference::Polyhedron current_set(current_rows);
          const Rational_Reference::Polyhedron previous_set(previous_rows);
          const Rational_Reference::Polyhedron expected_set(expected_rows);
          if (!previous_set.contains(current_set)
              || !previous_set.contains(expected_set)
              || !expected_set.contains(current_set)) {
            return false;
          }
          Complete_Boundary_Box actual(current_rows), old(previous_rows);
          if (warm) {
            actual.is_empty();
            old.is_empty();
          }
          for (unsigned repetition = 0; repetition != 3; ++repetition) {
            ++calls;
            if (model == COMPLETE_SELF_ALIAS) {
              actual.CC76_narrowing_assign(actual);
            }
            else {
              actual.CC76_narrowing_assign(old);
            }
            const Rational_Reference::Polyhedron result(actual.constraints());
            if (!actual.OK() || result != expected_set
                || !result.contains(current_set)
                || !previous_set.contains(result)
                || Rational_Reference::Polyhedron(old.constraints()) != previous_set) {
              nout << "complete boundary narrowing: model=" << model
                   << " axis=" << axis << " d=" << denominator
                   << " offset=" << offset << " warm=" << warm
                   << " repetition=" << repetition << " calls=" << calls
                   << '\n';
              print_constraints(result, "*** computed complete-boundary result ***");
              print_constraints(expected_set, "*** literal complete boundaries ***");
              return false;
            }
          }
        }
      }
    }
  }
  nout << "complete boundary narrowing: model=" << model
       << " calls=" << calls << '\n';
  return true;
}

/*! @verifies PPL-SPEC-001037 */
bool
finite_previous_open_upper_bound_is_restored_as_open() {
  return complete_narrowing_history(COMPLETE_OPEN_UPPER);
}

/*! @verifies PPL-SPEC-001037 */
bool
finite_previous_open_lower_bound_is_restored_as_open() {
  return complete_narrowing_history(COMPLETE_OPEN_LOWER);
}

/*! @verifies PPL-SPEC-001037 */
bool
both_previous_open_bounds_survive_signed_rational_frames() {
  return complete_narrowing_history(COMPLETE_OPEN_BOTH);
}

/*! @verifies PPL-SPEC-001037 */
bool
previous_closed_bounds_replace_receiver_openness_when_values_change() {
  return complete_narrowing_history(COMPLETE_CLOSED_PREVIOUS);
}

/*! @verifies PPL-SPEC-001037 */
bool
numerically_equal_previous_closed_bounds_replace_receiver_openness() {
  return complete_narrowing_history(COMPLETE_EQUAL_NUMERIC_VALUES);
}

/*! @verifies PPL-SPEC-001037 */
bool
mixed_infinite_previous_endpoints_keep_only_the_current_finite_bound() {
  return complete_narrowing_history(COMPLETE_MIXED_INFINITIES);
}

/*! @verifies PPL-SPEC-001037 */
bool
self_aliased_complete_boundary_narrowing_preserves_all_properties() {
  return complete_narrowing_history(COMPLETE_SELF_ALIAS);
}

/*! @verifies PPL-SPEC-001037 */
bool
complete_boundary_narrowing_preserves_empty_and_zero_dimensional_sets() {
  for (dimension_type dimension : {0U, 1U, 3U}) {
    for (Degenerate_Element old_kind : {EMPTY, UNIVERSE}) {
      Complete_Boundary_Box current(dimension, EMPTY);
      const Complete_Boundary_Box previous(dimension, old_kind);
      current.CC76_narrowing_assign(previous);
      if (!current.OK() || !current.is_empty()
          || current.space_dimension() != dimension) {
        return false;
      }
    }
  }
  Complete_Boundary_Box point(0, UNIVERSE);
  point.CC76_narrowing_assign(point);
  return point.OK() && !point.is_empty() && point.space_dimension() == 0;
}

/*! @verifies PPL-SPEC-001037 */
bool
complete_boundary_selection_stabilizes_a_monotone_decreasing_iteration() {
  const Variable A(0);
  bool ok = true;
  for (bool initially_open : {false, true}) {
    Complete_Boundary_Box previous(1);
    previous.add_constraint(initially_open ? A > 0 : A >= 0);
    previous.add_constraint(initially_open ? A < 10 : A <= 10);
    for (unsigned step = 0; step != 4; ++step) {
      const Rational_Reference::Polyhedron old(previous.constraints());
      const bool endpoints_present = old.relation_with(point())
        .implies(Poly_Gen_Relation::subsumes())
        && old.relation_with(point(10*A))
             .implies(Poly_Gen_Relation::subsumes());
      Complete_Boundary_Box current(1);
      current.add_constraint(endpoints_present ? A > 0 : A >= 1);
      current.add_constraint(endpoints_present ? A < 10 : A <= 9);
      const Rational_Reference::Polyhedron before(current.constraints());
      const bool valid_precondition = old.contains(before);
      current.CC76_narrowing_assign(previous);
      const Rational_Reference::Polyhedron result(current.constraints());
      const bool includes_current = result.contains(before);
      const bool inside_previous = old.contains(result);
      const bool restored_previous = result == old;
      nout << "stabilization: initial_open=" << initially_open
           << " step=" << step << " precondition=" << valid_precondition
           << " includes_current=" << includes_current
           << " inside_previous=" << inside_previous
           << " restored_previous=" << restored_previous << '\n';
      print_constraints(result, "*** next decreasing-iteration value ***");
      ok = valid_precondition && includes_current && inside_previous
        && restored_previous && current.OK() && ok;
      previous = current;
    }
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(narrowing_replaces_finite_endpoints_from_larger_operand);
  DO_TEST(narrowing_keeps_unbounded_operand_coordinates);
  DO_TEST(narrowing_preserves_hidden_empty_receiver);
  DO_TEST(narrowing_of_two_inconsistent_shapes_is_empty);
  DO_TEST(narrowing_zero_dimensional_empty_receiver);
  DO_TEST(reject_narrowing_between_different_dimensions);
  DO_TEST(identical_finite_narrowing_endpoints_preserve_the_entire_box);
  DO_TEST(narrowing_restores_a_finite_upper_endpoint_beside_a_stable_lower);
  DO_TEST(narrowing_restores_a_finite_lower_endpoint_beside_a_stable_upper);
  DO_TEST(infinite_previous_endpoints_keep_the_stronger_current_halfline);
  DO_TEST(narrowing_preserves_shared_open_endpoints_at_stable_values);
  DO_TEST(self_aliased_finite_narrowing_is_idempotent);
  DO_TEST(finite_previous_open_upper_bound_is_restored_as_open);
  DO_TEST(finite_previous_open_lower_bound_is_restored_as_open);
  DO_TEST(both_previous_open_bounds_survive_signed_rational_frames);
  DO_TEST(previous_closed_bounds_replace_receiver_openness_when_values_change);
  DO_TEST(numerically_equal_previous_closed_bounds_replace_receiver_openness);
  DO_TEST(mixed_infinite_previous_endpoints_keep_only_the_current_finite_bound);
  DO_TEST(self_aliased_complete_boundary_narrowing_preserves_all_properties);
  DO_TEST(complete_boundary_narrowing_preserves_empty_and_zero_dimensional_sets);
  DO_TEST(complete_boundary_selection_stabilizes_a_monotone_decreasing_iteration);
END_MAIN
