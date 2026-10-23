/* Test BD_Shape::limited_BHMZ05_extrapolation_assign().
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

namespace {

/*! @verifies PPL-SPEC-001123 Checks retain only satisfied limiting halfspaces. */
bool
retain_only_satisfied_limiting_halfspaces() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x <= 1);
  cs1.insert(y >= 4);

  Constraint_System cs2;
  cs2.insert(x <= 0);
  cs2.insert(y >= 5);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(cs2);

  Constraint_System cs;
  cs.insert(x >= 20);
  cs.insert(y >= 3);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_BHMZ05_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(y >= 3);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_BHMZ05_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001123 Checks limit expanding triangle with finite axis bound. */
bool
limit_expanding_triangle_with_finite_axis_bound() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(x <= 2);
  cs1.insert(y >= 0);
  cs1.insert(x - y >= 0);

  Constraint_System cs2;
  cs2.insert(x >= 0);
  cs2.insert(x <= 1);
  cs2.insert(y >= 0);
  cs2.insert(x - y >= 0);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(cs2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(y >= 0);
  cs.insert(x <= 5);
  cs.insert(y <= 5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_BHMZ05_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(y - x <= 0);
  known_result.add_constraint(x >= 0);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_BHMZ05_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001123 Checks limited widening of two empty shapes stays empty. */
bool
limited_widening_of_two_empty_shapes_stays_empty() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x >= 3);
  cs1.insert(x <= 2);
  cs1.insert(y >= 0);
  cs1.insert(x - y >= 0);

  Constraint_System cs2;
  cs2.insert(x >= 2);
  cs2.insert(x <= 1);
  cs2.insert(y >= 0);
  cs2.insert(x - y >= 0);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(cs2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(y >= 0);
  cs.insert(x <= 5);
  cs.insert(y <= 5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_BHMZ05_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(bds2);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_BHMZ05_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001123 Checks empty history ignores limiting constraints. */
bool
empty_history_ignores_limiting_constraints() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(x <= 1);
  cs1.insert(y >= 0);
  cs1.insert(x - y >= 0);

  Constraint_System cs2;
  cs2.insert(x >= 3);
  cs2.insert(x <= 2);
  cs2.insert(y >= 0);
  cs2.insert(x - y >= 0);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(y >= 0);
  cs.insert(x + y <= 0);
  cs.insert(x - y >= 0);
  cs.insert(x <= 5);
  cs.insert(y <= 5);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(cs2);
  BD_Shape<mpq_class> known_result(bds1);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_BHMZ05_extrapolation_assign(bds2, cs);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_BHMZ05_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001123 Checks zero dimensional limited widening is identity. */
bool
zero_dimensional_limited_widening_is_identity() {
  TBD_Shape bds1;
  TBD_Shape bds2;
  Constraint_System cs;

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_BHMZ05_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result;

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_BHMZ05_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001123 Checks higher dimensional limit preserves stable axis. */
bool
higher_dimensional_limit_preserves_stable_axis() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(x <= 2);
  cs1.insert(y >= 0);
  cs1.insert(x - y >= 0);
  cs1.insert(z <= 0);

  Constraint_System cs2;
  cs2.insert(x >= 0);
  cs2.insert(x <= 1);
  cs2.insert(y >= 0);
  cs2.insert(x - y >= 0);
  cs2.insert(z <= 0);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(cs2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(y >= 0);
  cs.insert(x <= 5);
  cs.insert(y <= 5);
  cs.insert(x - y + z <= 5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_BHMZ05_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(y - x <= 0);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(z <= 0);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_BHMZ05_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001123 Checks fixed equality survives unstable third axis. */
bool
fixed_equality_survives_unstable_third_axis() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs1;
  cs1.insert(x == 0);
  cs1.insert(y >= 0);
  cs1.insert(x - y >= 0);
  cs1.insert(z <= 0);

  Constraint_System cs2;
  cs2.insert(x == 0);
  cs2.insert(y >= 0);
  cs2.insert(x - y >= 0);
  cs2.insert(z <= -1);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(cs2);

  Constraint_System cs;
  cs.insert(x == 0);
  cs.insert(y >= 0);
  cs.insert(y <= 5);
  cs.insert(x - y + z <= 5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_BHMZ05_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(y - x <= 0);
  known_result.add_constraint(x == 0);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_BHMZ05_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001123 Checks non difference limit is approximated safely. */
bool
non_difference_limit_is_approximated_safely() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(x <= 2);
  cs1.insert(y >= 0);
  cs1.insert(x - y >= 0);
  cs1.insert(z <= 0);

  Constraint_System cs2;
  cs2.insert(x >= 0);
  cs2.insert(x <= 1);
  cs2.insert(y >= 0);
  cs2.insert(x - y >= 0);
  cs2.insert(z <= 0);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(cs2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(y >= 0);
  cs.insert(x <= 5);
  cs.insert(y <= 5);
  cs.insert(2*x - 3*y <= 5);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_BHMZ05_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(y - x <= 0);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(z <= 0);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_BHMZ05_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001123 Checks difference limit preserves stable triangle. */
bool
difference_limit_preserves_stable_triangle() {
  Variable x(0);
  Variable y(1);
  Variable z(2);

  Constraint_System cs1;
  cs1.insert(x >= 0);
  cs1.insert(x <= 2);
  cs1.insert(y >= 0);
  cs1.insert(x - y >= 0);
  cs1.insert(z <= 0);

  Constraint_System cs2;
  cs2.insert(x >= 0);
  cs2.insert(x <= 1);
  cs2.insert(y >= 0);
  cs2.insert(x - y >= 0);
  cs2.insert(z <= 0);

  TBD_Shape bds1(cs1);
  TBD_Shape bds2(cs2);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(y >= 0);
  cs.insert(x <= 5);
  cs.insert(y <= 5);
  cs.insert(x - y >= 0);

  print_constraints(bds1, "*** bds1 ***");
  print_constraints(bds2, "*** bds2 ***");
  print_constraints(cs, "*** cs ***");

  bds1.limited_BHMZ05_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(3);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(x <= 5);
  known_result.add_constraint(y - x <= 0);
  known_result.add_constraint(x >= 0);
  known_result.add_constraint(z <= 0);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1,
                    "*** bds1.limited_BHMZ05_extrapolation_assign(bds2) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001123 Checks reject limit system outside space. */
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
    // BD_Shape::limited_BHMZ05_extrapolation_assign(bds, cs): it is
    // illegal to apply the method to a system of constraints that
    // is not dimension-compatible with the two polyhedra.
    bds2.limited_BHMZ05_extrapolation_assign(bds1, cs);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001123 Checks reject limited widening between different dimensions. */
bool
reject_limited_widening_between_different_dimensions() {
  Variable y(1);

  TBD_Shape bds1(1);
  TBD_Shape bds2(2);

  Constraint_System cs;
  cs.insert(y <= 9);

  try {
    // This is an invalid use of the method
    // BD_Shape::limited_BHMZ05_extrapolation_assign(bds2, cs): it is
    // illegal to apply the method to two polyhedra that are not
    // dimension-compatible.
    bds2.limited_BHMZ05_extrapolation_assign(bds1, cs);
  }
  catch (std::invalid_argument&) {
    nout << "std::invalid_argument: " << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! @verifies PPL-SPEC-001123 Checks reject strict limiting constraint. */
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
    // BD_Shape::limited_BHMZ05_extrapolation_assign(bds, cs): it is
    // illegal to apply the method to a system of constraints that
    // has a strict-inequality.
    bds2.limited_BHMZ05_extrapolation_assign(bds1, cs);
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
/*! @verifies PPL-SPEC-001123 Checks partially satisfied equality is not selected as limit. */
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
  current.limited_BHMZ05_extrapolation_assign(previous, cs);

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
/*! @verifies PPL-SPEC-001123 Checks equality limit selection is independent of row order. */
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
    current.limited_BHMZ05_extrapolation_assign(previous, cs);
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
/*! @verifies PPL-SPEC-001123 Checks test satisfied non fragment limit. */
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
  current.limited_BHMZ05_extrapolation_assign(previous, limits);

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

BEGIN_MAIN
  DO_TEST(retain_only_satisfied_limiting_halfspaces);
  DO_TEST(limit_expanding_triangle_with_finite_axis_bound);
  DO_TEST(limited_widening_of_two_empty_shapes_stays_empty);
  DO_TEST(empty_history_ignores_limiting_constraints);
  DO_TEST(zero_dimensional_limited_widening_is_identity);
  DO_TEST(higher_dimensional_limit_preserves_stable_axis);
  DO_TEST(fixed_equality_survives_unstable_third_axis);
  DO_TEST(non_difference_limit_is_approximated_safely);
  DO_TEST(difference_limit_preserves_stable_triangle);
  DO_TEST(reject_limit_system_outside_space);
  DO_TEST(reject_limited_widening_between_different_dimensions);
  DO_TEST(reject_strict_limiting_constraint);
  DO_TEST(partially_satisfied_equality_is_not_selected_as_limit);
  DO_TEST(equality_limit_selection_is_independent_of_row_order);
  DO_TEST(test_satisfied_non_fragment_limit);
END_MAIN
