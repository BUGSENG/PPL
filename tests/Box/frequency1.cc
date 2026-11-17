/* Test Box::frequency().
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

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// Universe and empty bd shape.
/*! @verifies PPL-SPEC-001033 */
bool
universe_and_empty_box_have_no_variable_frequency() {
  Variable A(0);

  TBox box1(1);

  TBox box2(1, EMPTY);

  Coefficient num1;
  Coefficient den1;
  Coefficient valn1;
  Coefficient vald1;
  Coefficient num2;
  Coefficient den2;
  Coefficient valn2;
  Coefficient vald2;
  bool ok = (!box1.frequency(A, num1, den1, valn1, vald1)
             && !box2.frequency(A, num2, den2, valn2, vald2));
  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  return ok;
}

// 0-dimension polyhedra.
/*! @verifies PPL-SPEC-001033 */
bool
constant_frequency_on_zero_dimensional_universe() {
  TBox box1(0);

  TBox box2(0, EMPTY);

  Coefficient num1;
  Coefficient den1;
  Coefficient valn1;
  Coefficient vald1;
  Coefficient num2;
  Coefficient den2;
  Coefficient valn2;
  Coefficient vald2;
  bool ok = (box1.frequency(Linear_Expression(3), num1, den1, valn1, vald1)
             && num1 == 0 && den1 == 1 && valn1 == 3 && vald1 == 1
             && !box2.frequency(Linear_Expression(3), num2, den2, valn2, vald2));
  print_constraints(box1, "*** box1 ***");
  print_constraints(box2, "*** box2 ***");

  return ok;
}

// Non-relational test.
/*! @verifies PPL-SPEC-001033 */
bool
fixed_zero_coordinate_has_zero_frequency() {
  Variable A(0);

  TBox box(1);
  box.add_constraint(A == 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (box.frequency(Linear_Expression(A), num, den, valn, vald)
             && num == 0 && den == 1 && valn == 0 && vald == 1);
  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001033 */
bool
lower_halfline_has_no_discrete_frequency() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!box.frequency(Linear_Expression(A), num, den, valn, vald));
  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001033 */
bool
unbounded_coordinate_has_no_discrete_frequency() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A <= 0);
  box.add_constraint(B >= 5);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!box.frequency(Linear_Expression(B), num, den, valn, vald));
  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001033 */
bool
fractional_singleton_expression_has_constant_value() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(2*A == 1);
  box.add_constraint(B == 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (box.frequency(Linear_Expression(A + B - 3), num, den, valn, vald)
             && num == 0 && den == 1 && valn == -1 && vald == 2);
  print_constraints(box, "*** box ***");
  nout << "valn " << valn << ", vald " << vald << endl;

  return ok;
}

/*! @verifies PPL-SPEC-001033 */
bool
bounded_axis_minus_free_axis_has_no_frequency() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A <= 1);
  box.add_constraint(A >= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!box.frequency(Linear_Expression(A - B), num, den, valn, vald));
  print_constraints(box, "*** box ***");

  return ok;
}

/*! @verifies PPL-SPEC-001033 */
bool
three_fixed_coordinates_make_constant_expression() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TBox box(3);
  box.add_constraint(A == 1);
  box.add_constraint(2*B == -1);
  box.add_constraint(2*C == 1);
  box.add_constraint(B <= 4);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (box.frequency(Linear_Expression(A - B + C + 1),
                           num, den, valn, vald)
             && num == 0 && den == 1 && valn == 3 && vald == 1);
  print_constraints(box, "*** box ***");
  nout << "valn " << valn << ", vald " << vald << endl;

  return ok;
}

// Non-relational test of an empty box in 1-dimension.
/*! @verifies PPL-SPEC-001033 */
bool
contradictory_bounds_have_no_frequency() {
  Variable A(0);

  TBox box(1);
  box.add_constraint(A <= 0);
  box.add_constraint(A >= 1);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!box.frequency(Linear_Expression(A), num, den, valn, vald));
  print_constraints(box, "*** box ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001033
*/
bool
check_box_literal_frequency(const TBox& box, const C_Polyhedron& literal,
                           const Linear_Expression& expression,
                           bool expected_constant, int value) {
  Coefficient fn=17, fd=19, vn=23, vd=29;
  const bool constant = box.frequency(expression, fn, fd, vn, vd);
  if (constant != expected_constant)
    return false;
  if (constant) {
    if (fn != 0 || fd != 1 || vd <= 0 || vn != value*vd)
      return false;
  }
  else if (fn != 17 || fd != 19 || vn != 23 || vd != 29)
    return false;
  return box.OK() && C_Polyhedron(box) == literal;
}

/*! @verifies PPL-SPEC-001033 */
bool
box_frequency_of_constants_respects_dimension_and_empty_histories() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TBox box(dim, kind);
      for (int c : {-7, 0, 11}) {
        Linear_Expression expression(c);
        expression.set_space_dimension(dim);
        if (!check_box_literal_frequency(box, C_Polyhedron(dim, kind),
                                         expression, kind == UNIVERSE, c))
          return false;
      }
    }
  }
  TBox contradictory(3);
  contradictory.add_constraint(Variable(0) >= 0);
  contradictory.add_constraint(Variable(0) <= -1);
  return check_box_literal_frequency(contradictory, C_Polyhedron(3, EMPTY),
                                     Linear_Expression(11), false, 0);
}

/*! @verifies PPL-SPEC-001033 */
bool
box_frequency_ignores_only_free_coordinates_with_zero_coefficients() {
  const Variable A(0), B(1), C(2);
  TBox box(3);
  box.add_constraint(A == 2); box.add_constraint(C == -3);
  C_Polyhedron literal(3);
  literal.add_constraint(A == 2); literal.add_constraint(C == -3);
  for (int c : {-7, 0, 11}) {
    if (!check_box_literal_frequency(box, literal, 3*A-2*C+c, true, 12+c)
        || !check_box_literal_frequency(box, literal, 3*A+B-2*C+c, false, 0)
        || !check_box_literal_frequency(box, literal, 3*A-B-2*C+c, false, 0))
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001033 */
bool
box_frequency_tracks_release_projection_and_assignment() {
  const Variable A(0), B(1), C(2);
  TBox box(3);
  box.add_constraint(A == 2); box.add_constraint(B == 1);
  box.add_constraint(C == -3);
  C_Polyhedron first(3);
  first.add_constraint(A == 2); first.add_constraint(B == 1);
  first.add_constraint(C == -3);
  if (!check_box_literal_frequency(box, first, A+B-C, true, 6))
    return false;
  box.unconstrain(B);
  C_Polyhedron released(3);
  released.add_constraint(A == 2); released.add_constraint(C == -3);
  if (!check_box_literal_frequency(box, released, A+B-C, false, 0)
      || !check_box_literal_frequency(box, released, A-C, true, 5))
    return false;
  Variables_Set middle;
  middle.insert(B);
  box.remove_space_dimensions(middle);
  C_Polyhedron projected(2);
  projected.add_constraint(A == 2); projected.add_constraint(B == -3);
  if (!check_box_literal_frequency(box, projected, A-B, true, 5))
    return false;
  box = TBox(0);
  if (!check_box_literal_frequency(box, C_Polyhedron(0),
                                   Linear_Expression(-7), true, -7))
    return false;
  box = TBox(0, EMPTY);
  return check_box_literal_frequency(box, C_Polyhedron(0, EMPTY),
                                     Linear_Expression(-7), false, 0);
}

/*! @verifies PPL-SPEC-001033 */
bool
box_frequency_rejects_oversized_declared_constants_before_empty_checks() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TBox box(dim, kind);
      const C_Polyhedron literal(dim, kind);
      Linear_Expression oversized(11);
      oversized.set_space_dimension(dim+1);
      Coefficient fn=17, fd=19, vn=23, vd=29;
      bool caught = false;
      try { box.frequency(oversized, fn, fd, vn, vd); }
      catch (const std::invalid_argument&) { caught = true; }
      // Exception outputs are unspecified and must not be inspected.
      if (!caught || !box.OK() || C_Polyhedron(box) != literal)
        return false;
      Linear_Expression valid(11);
      valid.set_space_dimension(dim);
      if (!check_box_literal_frequency(box, literal, valid,
                                       kind == UNIVERSE, 11))
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(universe_and_empty_box_have_no_variable_frequency);
  DO_TEST(constant_frequency_on_zero_dimensional_universe);
  DO_TEST(fixed_zero_coordinate_has_zero_frequency);
  DO_TEST(lower_halfline_has_no_discrete_frequency);
  DO_TEST(unbounded_coordinate_has_no_discrete_frequency);
  DO_TEST(fractional_singleton_expression_has_constant_value);
  DO_TEST(bounded_axis_minus_free_axis_has_no_frequency);
  DO_TEST(three_fixed_coordinates_make_constant_expression);
  DO_TEST(contradictory_bounds_have_no_frequency);
  DO_TEST(box_frequency_of_constants_respects_dimension_and_empty_histories);
  DO_TEST(box_frequency_ignores_only_free_coordinates_with_zero_coefficients);
  DO_TEST(box_frequency_tracks_release_projection_and_assignment);
  DO_TEST(box_frequency_rejects_oversized_declared_constants_before_empty_checks);
END_MAIN
