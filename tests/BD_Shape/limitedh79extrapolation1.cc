/* Test BD_Shape::limited_H79_extrapolation_assign().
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

/*! @verifies PPL-SPEC-001127 Checks limiting constraints keep only satisfied bounds. */
bool
limiting_constraints_keep_only_satisfied_bounds() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x <= 1);
  cs1.insert(y >= 4);

  TBD_Shape bds1(cs1);

  print_constraints(bds1, "*** bds1 ***");

  Constraint_System cs2;
  cs2.insert(x == 0);
  cs2.insert(y >= 5);

  TBD_Shape bds2(cs2);

  print_constraints(bds2, "*** bds2 ***");

  Constraint_System cs;
  cs.insert(x >= 20);
  cs.insert(y >= 3);

  print_constraints(cs, "*** cs ***");

  bds1.limited_H79_extrapolation_assign(bds2, cs);

  BD_Shape<mpq_class> known_result(2);
  known_result.add_constraint(y >= 3);

  bool ok = check_result(bds1, known_result);

  print_constraints(bds1, "*** bds1.limited_H79_extrapolation_assign(bds2) ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001127
*/
bool
check_limited_h79_result(const TBD_Shape& result,
                         const TBD_Shape& previous,
                         const TBD_Shape& current,
                         const C_Polyhedron& expected,
                         const Constraint& original_limit,
                         const Generator& outside_witness) {
  const C_Polyhedron before(current.constraints());
  const C_Polyhedron actual(result.constraints());
  const bool input_satisfies = before.relation_with(original_limit)
    .implies(Poly_Con_Relation::is_included());
  const bool result_satisfies = actual.relation_with(original_limit)
    .implies(Poly_Con_Relation::is_included());
  const bool includes_witness = actual.relation_with(outside_witness)
    .implies(Poly_Gen_Relation::subsumes());

  print_constraints(result, "*** limited H79 result ***");
  print_constraints(expected, "*** literal known_result ***");
  nout << "input satisfies original limit: " << input_satisfies
       << ", result satisfies it: " << result_satisfies
       << ", includes outside witness: " << includes_witness << '\n';
  return result.OK() && expected.OK() && actual == expected
    && result.contains(previous) && result.contains(current)
    && input_satisfies && !result_satisfies && includes_witness;
}

/*! @verifies PPL-SPEC-001127 Checks nonrepresentable limit is approximated with rectangular limits. */
bool
nonrepresentable_limit_is_approximated_with_rectangular_limits() {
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
  const TBD_Shape before(current);

  const Constraint original_limit(A + 2*B <= 16);
  Constraint_System limits;
  limits.insert(A <= 5);
  limits.insert(B <= 7);
  limits.insert(original_limit);
  current.limited_H79_extrapolation_assign(previous, limits);

  // The clipped polyhedron has extrema A=5, B=7, A-B=5, B-A=7.
  // Its smallest BD hull is the rectangle, which includes (5,7).
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 5);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 7);
  return check_limited_h79_result(current, previous, before, expected,
                                  original_limit, point(5*A + 7*B));
}

/*! @verifies PPL-SPEC-001127 Checks single relational limit produces triangle difference hull. */
bool
single_relational_limit_produces_triangle_difference_hull() {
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
  const TBD_Shape before(current);

  const Constraint original_limit(A + 2*B <= 16);
  Constraint_System limits;
  limits.insert(original_limit);
  current.limited_H79_extrapolation_assign(previous, limits);

  // The non-BD limit clips the widened quadrant to the triangle
  // with vertices (0,0), (16,0), (0,8). Its BD hull keeps finite axis
  // bounds, while A-B<=16 and B-A<=8 are redundant in the rectangle.
  C_Polyhedron expected(2);
  expected.add_constraint(A >= 0);
  expected.add_constraint(A <= 16);
  expected.add_constraint(B >= 0);
  expected.add_constraint(B <= 8);
  return check_limited_h79_result(current, previous, before, expected,
                                  original_limit, point(16*A + 8*B));
}

/*!
  @verifies PPL-SPEC-001127
*/
bool
rejects_invalid_h79_limit(const TBD_Shape& current,
                           const TBD_Shape& previous,
                           const Constraint_System& limits) {
  TBD_Shape actual(current);
  try {
    actual.limited_H79_extrapolation_assign(previous, limits);
  }
  catch (const std::invalid_argument& e) {
    nout << "expected invalid H79 input: " << e.what() << '\n';
    return actual.OK() && actual == current;
  }
  return false;
}

/*! @verifies PPL-SPEC-001127 Checks invalid limits leave current geometry unchanged. */
bool
invalid_limits_leave_current_geometry_unchanged() {
  const Variable A(0), B(1), C(2);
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

  Constraint_System strict_limit;
  strict_limit.insert(A > 0);
  Constraint_System extra_dimension;
  extra_dimension.insert(C <= 1);
  Constraint_System valid_limit;
  valid_limit.insert(A <= 5);
  TBD_Shape wrong_previous(previous);
  wrong_previous.add_space_dimensions_and_embed(1);

  // All invalid calls must reject the input without changing its geometry.
  return rejects_invalid_h79_limit(current, previous, strict_limit)
    && rejects_invalid_h79_limit(current, previous, extra_dimension)
    && rejects_invalid_h79_limit(current, wrong_previous, valid_limit);
}

} // namespace

BEGIN_MAIN
  DO_TEST(limiting_constraints_keep_only_satisfied_bounds);
  DO_TEST(nonrepresentable_limit_is_approximated_with_rectangular_limits);
  DO_TEST(single_relational_limit_produces_triangle_difference_hull);
  DO_TEST(invalid_limits_leave_current_geometry_unchanged);
END_MAIN
