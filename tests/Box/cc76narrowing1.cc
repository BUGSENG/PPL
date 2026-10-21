/* Test Box::CC76_narrowing_assign().
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#include "ppl_test.hh"
#include <array>

namespace {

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

typedef Box<rt_r_oc> Stable_Narrowing_Box;

struct Narrowing_Range {
  int lower;
  int upper;
  bool lower_finite;
  bool upper_finite;
  bool lower_open;
  bool upper_open;
};

enum Stable_Narrowing_Model {
  NARROW_IDENTICAL_FINITE,
  NARROW_STABLE_LOWER,
  NARROW_STABLE_UPPER,
  NARROW_PREVIOUS_INFINITE,
  NARROW_SHARED_OPEN_ENDPOINTS,
  NARROW_SELF_ALIAS
};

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
        const NNC_Polyhedron current_set(current_rows);
        const NNC_Polyhedron previous_set(previous_rows);
        const NNC_Polyhedron expected_set(expected_rows);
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
              || NNC_Polyhedron(actual.constraints()) != expected_set
              || NNC_Polyhedron(old.constraints()) != previous_set) {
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

bool
identical_finite_narrowing_endpoints_preserve_the_entire_box() {
  return stable_narrowing_history(NARROW_IDENTICAL_FINITE);
}

bool
narrowing_restores_a_finite_upper_endpoint_beside_a_stable_lower() {
  return stable_narrowing_history(NARROW_STABLE_LOWER);
}

bool
narrowing_restores_a_finite_lower_endpoint_beside_a_stable_upper() {
  return stable_narrowing_history(NARROW_STABLE_UPPER);
}

bool
infinite_previous_endpoints_keep_the_stronger_current_halfline() {
  return stable_narrowing_history(NARROW_PREVIOUS_INFINITE);
}

bool
narrowing_preserves_shared_open_endpoints_at_stable_values() {
  return stable_narrowing_history(NARROW_SHARED_OPEN_ENDPOINTS);
}

bool
self_aliased_finite_narrowing_is_idempotent() {
  return stable_narrowing_history(NARROW_SELF_ALIAS);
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
END_MAIN
