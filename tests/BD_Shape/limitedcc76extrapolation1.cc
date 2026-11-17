/* Test BD_Shape::limited_CC76_extrapolation_assign().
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

/*! @verifies PPL-SPEC-001125 Checks zero dimensional limited extrapolation is identity. */
bool
zero_dimensional_limited_extrapolation_is_identity() {
  TBD_Shape bds1(0);
  TBD_Shape bds2(0);
  Constraint_System cs;

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");

  BD_Shape<mpq_class> known_result(bds1);

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks fixed axis survives affine dimension growth. */
bool
fixed_axis_survives_affine_dimension_growth() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A == -2);

  TBD_Shape bds2(2);
  bds2.add_constraint(A == -2);
  bds2.add_constraint(B == 3);

  Constraint_System cs;
  cs.insert(A <= 0);
  cs.insert(A - B <= 6);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  BD_Shape<mpq_class> known_result(bds1);

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2, cs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks unsatisfied limits do not restore unstable bound. */
bool
unsatisfied_limits_do_not_restore_unstable_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A <= 4);

  TBD_Shape bds2(2);
  bds2.add_constraint(A == -2);

  Constraint_System cs;
  cs.insert(A <= 0);
  cs.insert(A - B <= 6);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2, cs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks satisfied unary limit caps expanding axis. */
bool
satisfied_unary_limit_caps_expanding_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBD_Shape bds1(3);
  bds1.add_constraint(A <= 4);
  bds1.add_constraint(B >= 1);

  TBD_Shape bds2(3);
  bds2.add_constraint(A <= -2);
  bds2.add_constraint(B >= 4);

  Constraint_System cs;
  cs.insert(A <= 5);
  cs.insert(A - B + C <= 6);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(A <= 5);
  known_result.add_constraint(B >= 1);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2, cs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks unsatisfied non difference limits preserve only stable bound. */
bool
unsatisfied_non_difference_limits_preserve_only_stable_bound() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A <= 4);
  bds1.add_constraint(B >= 1);

  TBD_Shape bds2(2);
  bds2.add_constraint(A <= -2);
  bds2.add_constraint(B >= 4);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A + B <= 6);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 1);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2, cs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks satisfied difference limit bounds expanding axis. */
bool
satisfied_difference_limit_bounds_expanding_axis() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A <= 4);
  bds1.add_constraint(B >= 1);

  TBD_Shape bds2(2);
  bds2.add_constraint(A <= -2);
  bds2.add_constraint(B >= 4);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A - B <= 6);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(B >= 1);
  known_result.add_constraint(A - B <= 6);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2, cs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks limited extrapolation of two empty shapes stays empty. */
bool
limited_extrapolation_of_two_empty_shapes_stays_empty() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A <= 4);
  bds1.add_constraint(A >= 5);
  bds1.add_constraint(B >= 1);

  TBD_Shape bds2(2);
  bds2.add_constraint(A <= -2);
  bds2.add_constraint(A >= 3);
  bds2.add_constraint(B >= 4);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A - B <= 6);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(2, EMPTY);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2, cs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks empty previous shape ignores limits. */
bool
empty_previous_shape_ignores_limits() {
  Variable A(0);
  Variable B(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(A <= 4);
  bds1.add_constraint(B >= 1);

  TBD_Shape bds2(2);
  bds2.add_constraint(A <= -2);
  bds2.add_constraint(A >= 3);
  bds2.add_constraint(B >= 4);

  Constraint_System cs;
  cs.insert(A >= 0);
  cs.insert(A - B <= 6);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  BD_Shape<mpq_class> known_result(bds1);

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2, cs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks equality limit preserves stable difference class. */
bool
equality_limit_preserves_stable_difference_class() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  TBD_Shape bds1(4);
  bds1.add_constraint(A <= 4);
  bds1.add_constraint(B <= 6);
  bds1.add_constraint(C - D == 5);

  TBD_Shape bds2(4);
  bds2.add_constraint(A <= 4);
  bds2.add_constraint(C - D == 5);
  bds2.add_constraint(B <= 5);

  Constraint_System cs;
  cs.insert(A == 4);
  cs.insert(C - D == 5);
  cs.insert(A - B <= 6);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(4);
  known_result.add_constraint(A <= 4);
  known_result.add_constraint(C - D == 5);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2, cs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks default stop point and limit bound both axes. */
bool
default_stop_point_and_limit_bound_both_axes() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x <= 1);
  cs1.insert(y >= 4);

  Constraint_System cs2;
  cs2.insert(x == 0);
  cs2.insert(y >= 5);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(cs2);

  Constraint_System cs;
  cs.insert(x >= 20);
  cs.insert(y >= 3);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(x <= 1);
  known_result.add_constraint(y >= 3);
  known_result.add_constraint(y - x >= 2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks explicit empty operands ignore limits. */
bool
explicit_empty_operands_ignore_limits() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(3, EMPTY);
  TBD_Shape bds2(3, EMPTY);

  Constraint_System cs;
  cs.insert(x <= 1);
  cs.insert(y >= 4);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  BD_Shape<mpq_class> known_result(bds1);

  bds1.limited_CC76_extrapolation_assign(bds2, cs);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks hidden empty receiver stays empty with empty history. */
bool
hidden_empty_receiver_stays_empty_with_empty_history() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x <= 1);
  cs1.insert(y >= 4);
  cs1.insert(x - y >= 2);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(2, EMPTY);

  Constraint_System cs2;
  cs2.insert(x <= 0);
  cs2.insert(y >= 3);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs2, "*** cs2 ***");

  BD_Shape<mpq_class> known_result(bds1);

  bds1.limited_CC76_extrapolation_assign(bds2, cs2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_CC76_extrapolation_assign(bds2, cs2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001125 Checks reject limited extrapolation between different dimensions. */
bool
reject_limited_extrapolation_between_different_dimensions() {
  Variable y(1);

  TBD_Shape bds1(1);
  TBD_Shape bds2(2);

  Constraint_System cs;
  cs.insert(y <= 9);

  try {
    // This is an invalid use of the method
    // BD_Shape::limited_CC76_extrapolation_assign(bds2, cs): it is
    // illegal to apply the method to two polyhedra that are not
    // dimension-compatible.
    bds2.limited_CC76_extrapolation_assign(bds1, cs);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001125 Checks reject limit system outside space. */
bool
reject_limit_system_outside_space() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  TBD_Shape bds1(2);
  bds1.add_constraint(x - y >= 0);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(x <= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(x - y >= 0);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(x <= 5);

  Constraint_System cs;
  cs.insert(z <= 5);

  try {
    // This is an invalid use of the method
    // BD_Shape::limited_CC76_extrapolation_assign(bds, cs): it is
    // illegal to apply the method to a system of constraints that
    // is not dimension-compatible with the two polyhedra.
    bds2.limited_CC76_extrapolation_assign(bds1, cs);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001125 Checks reject strict limiting constraint. */
bool
reject_strict_limiting_constraint() {
  Variable x(0);
  Variable y(1);

  TBD_Shape bds1(2);
  bds1.add_constraint(x - y >= 0);
  bds1.add_constraint(x >= 0);
  bds1.add_constraint(x <= 2);

  TBD_Shape bds2(2);
  bds2.add_constraint(x - y >= 0);
  bds2.add_constraint(x >= 0);
  bds2.add_constraint(x <= 5);

  Constraint_System cs;
  cs.insert(x < 5);

  try {
    // This is an invalid use of the method
    // BD_Shape::limited_CC76_extrapolation_assign(bds, cs): it is
    // illegal to apply the method to a system of constraints that
    // in which there is a strict inequality.
    bds2.limited_CC76_extrapolation_assign(bds1, cs);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// A == 4 is not satisfied by the whole current interval, even though
// its lower-bound direction is satisfied.
/*! @verifies PPL-SPEC-001125 Checks partially satisfied equality is not selected as limit. */
bool
partially_satisfied_equality_is_not_selected_as_limit() {
  const Variable A(0);

  TBD_Shape previous(1);
  previous.add_constraint(A >= 4);
  previous.add_constraint(A <= 5);
  TBD_Shape current(1);
  current.add_constraint(A >= 4);
  current.add_constraint(A <= 6);
  const C_Polyhedron before(current), old(previous);

  Constraint_System cs;
  cs.insert(A == 4);
  cs.insert(A <= 7);
  current.limited_CC76_extrapolation_assign(previous, cs);

  C_Polyhedron expected(1);
  expected.add_constraint(A >= 4);
  expected.add_constraint(A <= 7);
  const C_Polyhedron after(current);
  print_constraints(current, "*** one-sided equality limit ***");
  return current.OK() && after == expected
    && after.contains(before) && after.contains(old);
}

// Selecting A <= 4 before A == 4 has already filled one direction of
// the equality.  Reversing their order must give the same result.
/*! @verifies PPL-SPEC-001125 Checks equality limit selection is independent of row order. */
bool
equality_limit_selection_is_independent_of_row_order() {
  const Variable A(0), B(1);
  C_Polyhedron expected(2);
  expected.add_constraint(A == 4);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 9);

  for (unsigned order = 0; order != 2; ++order) {
    TBD_Shape previous(2);
    previous.add_constraint(A == 4);
    previous.add_constraint(B >= 0);
    previous.add_constraint(B <= 7);
    TBD_Shape current(2);
    current.add_constraint(A == 4);
    current.add_constraint(B >= 0);
    current.add_constraint(B <= 8);
    const C_Polyhedron before(current), old(previous);

    Constraint_System cs;
    if (order == 0) {
      cs.insert(A <= 4);
      cs.insert(A == 4);
    }
    else {
      cs.insert(A == 4);
      cs.insert(A <= 4);
    }
    cs.insert(B <= 9);
    // Both the growing B bound and the derived B - A bound exceed
    // the last default stop point, so the selected limit restores 9.
    current.limited_CC76_extrapolation_assign(previous, cs);
    const C_Polyhedron after(current);
    print_constraints(current, "*** partially selected equality limit ***");
    if (!current.OK() || after != expected
        || !after.contains(before) || !after.contains(old)) {
      return false;
    }
  }
  return true;
}

// The current rectangle satisfies this supplied limit, but its unequal
// coefficients are outside the bounded-difference fragment.
/*! @verifies PPL-SPEC-001125 Checks test satisfied non fragment limit. */
bool
test_satisfied_non_fragment_limit() {
  const Variable A(0), B(1);

  TBD_Shape previous(2);
  previous.add_constraint(A >= 0);
  previous.add_constraint(A <= 3);
  previous.add_constraint(B >= 0);
  previous.add_constraint(B <= 5);
  TBD_Shape current(2);
  current.add_constraint(A >= 0);
  current.add_constraint(A <= 4);
  current.add_constraint(B >= 0);
  current.add_constraint(B <= 6);
  const C_Polyhedron before(current.constraints()), old(previous.constraints());

  const Constraint non_fragment_limit(A + 2*B <= 16);
  if (!before.contains(old)
      || !before.relation_with(non_fragment_limit)
          .implies(Poly_Con_Relation::is_included())) {
    return false;
  }
  Constraint_System limits;
  limits.insert(A <= 5);
  limits.insert(B <= 7);
  limits.insert(non_fragment_limit);
  current.limited_CC76_extrapolation_assign(previous, limits);

  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 5);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 7);
  const C_Polyhedron after(current.constraints());

  // The result includes (5,7), where A + 2*B = 19 > 16.
  const Generator corner(point(5*A + 7*B));
  C_Polyhedron witness(2, EMPTY);
  witness.add_generator(corner);
  print_constraints(current, "*** satisfied non-fragment limit ***");
  print_constraints(expected, "*** expected rectangle ***");
  return current.OK() && previous.OK() && before.OK() && old.OK()
    && after.OK() && expected.OK() && witness.OK()
    && after == expected && after.contains(before) && after.contains(old)
    && after.relation_with(corner).implies(Poly_Gen_Relation::subsumes())
    && witness.relation_with(non_fragment_limit)
         .implies(Poly_Con_Relation::is_disjoint())
    && !after.relation_with(non_fragment_limit)
          .implies(Poly_Con_Relation::is_included());
}

} // namespace


namespace {

/*!
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001127
*/
enum Duplicate_Limit_Algorithm {
  DUPLICATE_CC76,
  DUPLICATE_H79,
  DUPLICATE_BHMZ05
};

// Every equality is satisfied by the whole current shape. Repeating it must
// be harmless even after both of its directions have already been selected.
// The independent growing coordinate widens and is cut back to the limit 9.
/*!
  @verifies PPL-SPEC-001123
  @verifies PPL-SPEC-001125
  @verifies PPL-SPEC-001127
*/
bool
duplicate_limit_history(Duplicate_Limit_Algorithm algorithm, bool binary) {
  const Variable A(0), B(1), C(2);
  const Variable growing(binary ? C : B);
  const Linear_Expression stable = binary
    ? Linear_Expression(A - B) : Linear_Expression(A);
  for (int value : {-3, 0, 5}) {
    for (bool warm : {false, true}) {
      for (unsigned order = 0; order != 4; ++order) {
        const dimension_type dimension = binary ? 3 : 2;
        Constraint_System previous_rows;
        previous_rows.insert(stable == value);
        previous_rows.insert(growing >= 0);
        previous_rows.insert(growing <= 7);
        if (binary) {
          previous_rows.insert(B >= -1);
          previous_rows.insert(B <= 2);
        }
        Constraint_System current_rows;
        current_rows.insert(stable == value);
        current_rows.insert(growing >= 0);
        current_rows.insert(growing <= 8);
        if (binary) {
          current_rows.insert(B >= -1);
          current_rows.insert(B <= 2);
        }
        TBD_Shape previous(dimension), current(dimension);
        previous.add_constraints(previous_rows);
        current.add_constraints(current_rows);
        if (warm) {
          current.minimized_constraints();
          previous.minimized_constraints();
        }
        Constraint_System limits;
        if (order == 1 || order == 3) {
          limits.insert(stable >= value);
        }
        if (order == 2 || order == 3) {
          limits.insert(stable <= value);
        }
        limits.insert(stable == value);
        limits.insert(stable == value);
        limits.insert(growing <= 9);
        if (algorithm == DUPLICATE_CC76) {
          current.limited_CC76_extrapolation_assign(previous, limits);
        }
        else if (algorithm == DUPLICATE_H79) {
          current.limited_H79_extrapolation_assign(previous, limits);
        }
        else {
          current.limited_BHMZ05_extrapolation_assign(previous, limits);
        }
        C_Polyhedron expected(dimension);
        expected.add_constraint(stable == value);
        expected.add_constraint(growing >= 0);
        expected.add_constraint(growing <= 9);
        if (binary) {
          expected.add_constraint(B >= -1);
          expected.add_constraint(B <= 2);
        }
        const C_Polyhedron actual(current);
        if (!current.OK() || actual != expected
            || !actual.contains(C_Polyhedron(current_rows))
            || C_Polyhedron(previous) != C_Polyhedron(previous_rows)) {
          nout << "duplicate limit: algorithm=" << algorithm
               << " binary=" << binary << " value=" << value
               << " warm=" << warm << " order=" << order << '\n';
          print_constraints(actual, "*** computed widening ***");
          print_constraints(expected, "*** literal widening ***");
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001125 Checks cc76 duplicate unary equalities preserve the selected limit. */
bool
cc76_duplicate_unary_equalities_preserve_the_selected_limit() {
  return duplicate_limit_history(DUPLICATE_CC76, false);
}

/*! @verifies PPL-SPEC-001125 Checks cc76 duplicate difference equalities preserve the selected limit. */
bool
cc76_duplicate_difference_equalities_preserve_the_selected_limit() {
  return duplicate_limit_history(DUPLICATE_CC76, true);
}

/*! @verifies PPL-SPEC-001127 Checks h79 duplicate unary equalities preserve the selected limit. */
bool
h79_duplicate_unary_equalities_preserve_the_selected_limit() {
  return duplicate_limit_history(DUPLICATE_H79, false);
}

/*! @verifies PPL-SPEC-001127 Checks h79 duplicate difference equalities preserve the selected limit. */
bool
h79_duplicate_difference_equalities_preserve_the_selected_limit() {
  return duplicate_limit_history(DUPLICATE_H79, true);
}

/*! @verifies PPL-SPEC-001123 Checks bhmz05 duplicate unary equalities preserve the selected limit. */
bool
bhmz05_duplicate_unary_equalities_preserve_the_selected_limit() {
  return duplicate_limit_history(DUPLICATE_BHMZ05, false);
}

/*! @verifies PPL-SPEC-001123 Checks bhmz05 duplicate difference equalities preserve the selected limit. */
bool
bhmz05_duplicate_difference_equalities_preserve_the_selected_limit() {
  return duplicate_limit_history(DUPLICATE_BHMZ05, true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_limited_extrapolation_is_identity);
  DO_TEST(fixed_axis_survives_affine_dimension_growth);
  DO_TEST(unsatisfied_limits_do_not_restore_unstable_bound);
  DO_TEST(satisfied_unary_limit_caps_expanding_axis);
  DO_TEST(unsatisfied_non_difference_limits_preserve_only_stable_bound);
  DO_TEST(satisfied_difference_limit_bounds_expanding_axis);
  DO_TEST(limited_extrapolation_of_two_empty_shapes_stays_empty);
  DO_TEST(empty_previous_shape_ignores_limits);
  DO_TEST(equality_limit_preserves_stable_difference_class);
  DO_TEST(default_stop_point_and_limit_bound_both_axes);
  DO_TEST(explicit_empty_operands_ignore_limits);
  DO_TEST(hidden_empty_receiver_stays_empty_with_empty_history);
  DO_TEST(reject_limited_extrapolation_between_different_dimensions);
  DO_TEST(reject_limit_system_outside_space);
  DO_TEST(reject_strict_limiting_constraint);
  DO_TEST(partially_satisfied_equality_is_not_selected_as_limit);
  DO_TEST(equality_limit_selection_is_independent_of_row_order);
  DO_TEST(test_satisfied_non_fragment_limit);
  DO_TEST(cc76_duplicate_unary_equalities_preserve_the_selected_limit);
  DO_TEST(cc76_duplicate_difference_equalities_preserve_the_selected_limit);
  DO_TEST(h79_duplicate_unary_equalities_preserve_the_selected_limit);
  DO_TEST(h79_duplicate_difference_equalities_preserve_the_selected_limit);
  DO_TEST(bhmz05_duplicate_unary_equalities_preserve_the_selected_limit);
  DO_TEST(bhmz05_duplicate_difference_equalities_preserve_the_selected_limit);
END_MAIN
