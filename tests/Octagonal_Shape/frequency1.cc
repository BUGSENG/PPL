/* Test Octagonal_Shape::frequency().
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
#include <initializer_list>

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// Universe and empty bd shape.
/*!
    @verifies PPL-SPEC-001161
*/
bool
universe_and_empty_have_no_variable_frequency() {
  Variable A(0);

  TOctagonal_Shape os1(1);

  TOctagonal_Shape os2(1, EMPTY);

  Coefficient num1;
  Coefficient den1;
  Coefficient valn1;
  Coefficient vald1;
  Coefficient num2;
  Coefficient den2;
  Coefficient valn2;
  Coefficient vald2;
  bool ok = (!os1.frequency(A, num1, den1, valn1, vald1)
             && !os2.frequency(A, num2, den2, valn2, vald2));
  print_constraints(os1, "*** os1 ***");
  print_constraints(os2, "*** os2 ***");

  return ok;
}

// 0-dimension polyhedra.
/*!
    @verifies PPL-SPEC-001161
*/
bool
zero_dimensional_constant_has_zero_frequency_only_in_universe() {
  TOctagonal_Shape os1(0);

  TOctagonal_Shape os2(0, EMPTY);

  Coefficient num1;
  Coefficient den1;
  Coefficient valn1;
  Coefficient vald1;
  Coefficient num2;
  Coefficient den2;
  Coefficient valn2;
  Coefficient vald2;
  bool ok = (os1.frequency(Linear_Expression(3), num1, den1, valn1, vald1)
             && num1 == 0 && den1 == 1 && valn1 == 3 && vald1 == 1
             && !os2.frequency(Linear_Expression(3), num2, den2, valn2, vald2));
  print_constraints(os1, "*** os1 ***");
  print_constraints(os2, "*** os2 ***");

  return ok;
}

// Non-relational test.
/*!
    @verifies PPL-SPEC-001161
*/
bool
fixed_zero_coordinate_has_zero_frequency_and_value() {
  Variable A(0);

  TOctagonal_Shape os(1);
  os.add_constraint(A == 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (os.frequency(Linear_Expression(A), num, den, valn, vald)
             && num == 0 && den == 1 && valn == 0 && vald == 1);
  print_constraints(os, "*** os ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
varying_halfline_coordinate_has_no_frequency() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape os(2);
  os.add_constraint(A >= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!os.frequency(Linear_Expression(A), num, den, valn, vald));
  print_constraints(os, "*** os ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
varying_coordinate_with_a_difference_bound_has_no_frequency() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape os(2);
  os.add_constraint(A <= 0);
  os.add_constraint(A - B >= 5);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!os.frequency(Linear_Expression(B), num, den, valn, vald));
  print_constraints(os, "*** os ***");

  return ok;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
fixed_fractional_sum_has_zero_frequency_and_negative_half_value() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape os(2);
  os.add_constraint(2*A == 1);
  os.add_constraint(B == 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (os.frequency(Linear_Expression(A + B - 3), num, den, valn, vald)
             && num == 0 && den == 1 && valn == -1 && vald == 2);
  print_constraints(os, "*** os ***");
  nout << "valn " << valn << ", vald " << vald << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
free_coordinate_prevents_a_difference_frequency() {
  Variable A(0);
  Variable B(1);

  TOctagonal_Shape os(2);
  os.add_constraint(A <= 1);
  os.add_constraint(A >= 0);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!os.frequency(Linear_Expression(A - B), num, den, valn, vald));
  print_constraints(os, "*** os ***");

  return ok;
}

/*!
  \brief Check difference and fixed coordinate determine a constant
  expression.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001161
*/
bool
difference_and_fixed_coordinate_determine_a_constant_expression() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape os(3);
  os.add_constraint(2*A - 2*B == 2);
  os.add_constraint(2*C == 2);
  os.add_constraint(B <= 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (os.frequency(Linear_Expression(A - B + C + 1),
                           num, den, valn, vald)
             && num == 0 && den == 1 && valn == 3 && vald == 1);
  print_constraints(os, "*** os ***");
  nout << "valn " << valn << ", vald " << vald << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
repeat_difference_and_fixed_coordinate_frequency_fixture() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape os(3);
  os.add_constraint(2*A - 2*B == 2);
  os.add_constraint(2*C == 2);
  os.add_constraint(B <= 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (os.frequency(Linear_Expression(A - B + C + 1),
                           num, den, valn, vald)
             && num == 0 && den == 1 && valn == 3 && vald == 1);
  print_constraints(os, "*** os ***");
  nout << "valn " << valn << ", vald " << vald << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
sum_and_fixed_coordinate_determine_a_constant_expression() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape os(3);
  os.add_constraint(2*A + 2*B == 2);
  os.add_constraint(2*C == 2);
  os.add_constraint(B <= 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (os.frequency(Linear_Expression(A + B + C + 1),
                           num, den, valn, vald)
             && num == 0 && den == 1 && valn == 3 && vald == 1);
  print_constraints(os, "*** os ***");
  nout << "valn " << valn << ", vald " << vald << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
opposite_equalities_cancel_a_weighted_expression_to_negative_two() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape os(3);
  os.add_constraint(2*A + 2*B == 2);
  os.add_constraint(B - C == 2);
  os.add_constraint(B <= 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (os.frequency(Linear_Expression(A - B + 2*C + 1),
                           num, den, valn, vald)
             && num == 0 && den == 1 && valn == -2 && vald == 1);
  print_constraints(os, "*** os ***");
  nout << "valn " << valn << ", vald " << vald << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
linked_difference_and_sum_equalities_determine_value_four() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape os(3);
  os.add_constraint(2*A - 2*B == 2);
  os.add_constraint(B + C == 1);
  os.add_constraint(B <= 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (os.frequency(Linear_Expression(A + B + 2*C + 1),
                           num, den, valn, vald)
             && num == 0 && den == 1 && valn == 4 && vald == 1);
  print_constraints(os, "*** os ***");
  nout << "valn " << valn << ", vald " << vald << endl;

  return ok;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
fractional_difference_frequency_reflects_coefficient_approximation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  TOctagonal_Shape os(3);
  os.add_constraint(4*A - 4*B == 1);
  os.add_constraint(3*C == 1);
  os.add_constraint(B <= 2);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool discrete = os.frequency(Linear_Expression(A - B),
                                num, den, valn, vald);
  // If the shape is based on an integral coefficient type, then
  // approximations will induce non discreteness of the linear expression.
  bool ok
    = std::numeric_limits<TOctagonal_Shape::coefficient_type_base>::is_integer
      ? (!discrete && num == 0 && den == 0 && valn == 0 && vald == 0)
      : (discrete && num == 0 && den == 1 && valn == 1 && vald == 4);
  print_constraints(os, "*** os ***");
  nout << "num " << num << ", den " << den << endl;
  nout << "valn " << valn << ", vald " << vald << endl;

  return ok;
}

// Test of an empty octagonal_shape in 1-dimension.
/*!
    @verifies PPL-SPEC-001161
*/
bool
inconsistent_unary_bounds_have_no_frequency() {
  Variable A(0);

  TOctagonal_Shape os(1);
  os.add_constraint(A <= 0);
  os.add_constraint(A >= 1);

  Coefficient num;
  Coefficient den;
  Coefficient valn;
  Coefficient vald;
  bool ok = (!os.frequency(Linear_Expression(A), num, den, valn, vald));
  print_constraints(os, "*** os ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001161
*/
bool
check_literal_frequency_query(const TOctagonal_Shape& shape,
                              const C_Polyhedron& literal,
                              const Linear_Expression& expr,
                              bool expected_constant, int value) {
  Coefficient fn = 17, fd = 19, vn = 23, vd = 29;
  const bool constant = shape.frequency(expr, fn, fd, vn, vd);
  if (constant != expected_constant)
    return false;
  if (constant) {
    if (fn != 0 || fd != 1 || vd <= 0 || vn != value*vd)
      return false;
  }
  else if (fn != 17 || fd != 19 || vn != 23 || vd != 29)
    return false;
  return shape.OK() && C_Polyhedron(shape) == literal;
}

/*!
  @verifies PPL-SPEC-001161
*/
Constraint_System
constant_frequency_diagonal_rows() {
  const Variable A(0), B(1), C(2);
  Constraint_System rows;
  rows.insert(A-B == 1);
  rows.insert(B-C == 2);
  return rows;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
constant_frequency_distinguishes_empty_and_unique_zero_dimensional_points() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TOctagonal_Shape shape(dim, kind);
      const C_Polyhedron literal(dim, kind);
      for (int c : {-7, 0, 11}) {
        Linear_Expression expr(c);
        expr.set_space_dimension(dim);
        if (!check_literal_frequency_query(shape, literal, expr,
                                           kind == UNIVERSE, c))
          return false;
      }
    }
  }
  TOctagonal_Shape contradictory(3);
  contradictory.add_constraint(Variable(0) >= 0);
  contradictory.add_constraint(Variable(0) <= -1);
  return check_literal_frequency_query(contradictory, C_Polyhedron(3, EMPTY),
                                        Linear_Expression(11), false, 0);
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
mixed_affine_frequencies_are_constant_on_a_free_diagonal() {
  const Variable A(0), B(1), C(2);
  const Constraint_System rows = constant_frequency_diagonal_rows();
  const TOctagonal_Shape shape(rows);
  const C_Polyhedron literal(rows);
  // A=t+3, B=t+2, C=t: the first form is 0, the next two are 5.
  for (int c : {-7, 0, 11}) {
    if (!check_literal_frequency_query(shape, literal, 2*A-3*B+C+c, true, c)
        || !check_literal_frequency_query(shape, literal, 3*A-2*B-C+c, true, c+5)
        || !check_literal_frequency_query(shape, literal, A+B-2*C+c, true, c+5)
        || !check_literal_frequency_query(shape, literal, A+B+C+c, false, 0))
      return false;
  }
  return true;
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
frequency_cache_history_tracks_released_and_renumbered_coordinates() {
  const Variable A(0), B(1), C(2);
  const Constraint_System rows = constant_frequency_diagonal_rows();
  TOctagonal_Shape shape(rows);
  if (!check_literal_frequency_query(shape, C_Polyhedron(rows), A-B+7, true, 8))
    return false;
  shape.unconstrain(A);
  C_Polyhedron released(3);
  released.add_constraint(B-C == 2);
  if (!check_literal_frequency_query(shape, released, A-B+7, false, 0))
    return false;
  shape.add_constraint(A-B == -1);
  C_Polyhedron recut(3);
  recut.add_constraint(A-B == -1);
  recut.add_constraint(B-C == 2);
  if (!check_literal_frequency_query(shape, recut, A-B+7, true, 6))
    return false;
  Variables_Set middle;
  middle.insert(B);
  shape.remove_space_dimensions(middle);
  // Old C is now coordinate B: A-C=(-1)+2=1.
  C_Polyhedron projected(2);
  projected.add_constraint(A-B == 1);
  if (!check_literal_frequency_query(shape, projected, A-B+7, true, 8))
    return false;
  Variables_Set all;
  all.insert(A); all.insert(B);
  shape.remove_space_dimensions(all);
  if (!check_literal_frequency_query(shape, C_Polyhedron(0),
                                     Linear_Expression(-7), true, -7))
    return false;
  shape = TOctagonal_Shape(0, EMPTY);
  return check_literal_frequency_query(shape, C_Polyhedron(0, EMPTY),
                                        Linear_Expression(-7), false, 0);
}

/*!
    @verifies PPL-SPEC-001161
*/
bool
constant_frequency_rejects_declared_dimension_mismatch() {
  for (dimension_type dim : {0U, 1U, 3U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const TOctagonal_Shape shape(dim, kind);
      const C_Polyhedron literal(dim, kind);
      Linear_Expression oversized(11);
      oversized.set_space_dimension(dim+1);
      Coefficient fn = 17, fd = 19, vn = 23, vd = 29;
      bool caught = false;
      try { shape.frequency(oversized, fn, fd, vn, vd); }
      catch (const std::invalid_argument&) { caught = true; }
      // Exception output contents are unspecified and are not inspected.
      if (!caught || !shape.OK() || C_Polyhedron(shape) != literal)
        return false;
      Linear_Expression valid(11);
      valid.set_space_dimension(dim);
      if (!check_literal_frequency_query(shape, literal, valid,
                                         kind == UNIVERSE, 11))
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(universe_and_empty_have_no_variable_frequency);
  DO_TEST(zero_dimensional_constant_has_zero_frequency_only_in_universe);
  DO_TEST(fixed_zero_coordinate_has_zero_frequency_and_value);
  DO_TEST(varying_halfline_coordinate_has_no_frequency);
  DO_TEST(varying_coordinate_with_a_difference_bound_has_no_frequency);
  DO_TEST(fixed_fractional_sum_has_zero_frequency_and_negative_half_value);
  DO_TEST(free_coordinate_prevents_a_difference_frequency);
  DO_TEST_MAY_OVERFLOW_IF_INEXACT(difference_and_fixed_coordinate_determine_a_constant_expression, TOctagonal_Shape);
  DO_TEST(repeat_difference_and_fixed_coordinate_frequency_fixture);
  DO_TEST(sum_and_fixed_coordinate_determine_a_constant_expression);
  DO_TEST(opposite_equalities_cancel_a_weighted_expression_to_negative_two);
  DO_TEST(linked_difference_and_sum_equalities_determine_value_four);
  DO_TEST(fractional_difference_frequency_reflects_coefficient_approximation);
  DO_TEST(inconsistent_unary_bounds_have_no_frequency);
  DO_TEST(constant_frequency_distinguishes_empty_and_unique_zero_dimensional_points);
  DO_TEST(mixed_affine_frequencies_are_constant_on_a_free_diagonal);
  DO_TEST(frequency_cache_history_tracks_released_and_renumbered_coordinates);
  DO_TEST(constant_frequency_rejects_declared_dimension_mismatch);
END_MAIN
