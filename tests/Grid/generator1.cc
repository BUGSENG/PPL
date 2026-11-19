/* Test class Grid_Generator.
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

// Point.
/*!
  \brief Check point expression order preserves generator equality.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
point_expression_order_preserves_generator_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(grid_point(A + 2*B + 3*C));

  Grid_Generator b(grid_point(3*C + A + 2*B));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Point with divisor.
/*!
  \brief Check scaled rational points compare equal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
scaled_rational_points_compare_equal() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(grid_point(A + 2*B + 3*C, 5));

  Grid_Generator b(grid_point(15*C + 5*A + 10*B, 25));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Line.
/*!
  \brief Check scaled grid lines compare equal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
scaled_grid_lines_compare_equal() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(grid_line(A + 2*B + 3*C));

  Grid_Generator b(grid_line(15*C + 5*A + 10*B));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Parameter.
/*!
  \brief Check equivalent parameter expressions compare equal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
equivalent_parameter_expressions_compare_equal() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(parameter(A + 2*B + 3*C));

  Grid_Generator b(parameter(2*B + 2*A - A + 3*C));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Parameter with divisor.
/*!
  \brief Check scaled rational parameters compare equal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
scaled_rational_parameters_compare_equal() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(parameter(A + 2*B + 3*C, 4));

  Grid_Generator b(parameter(6*B + 3*A + 9*C, 12));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Negative first coefficient.
/*!
  \brief Check negative leading point coefficient preserves scaling.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
negative_leading_point_coefficient_preserves_scaling() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(grid_point(- A + 2*B + 3*C, 4));

  Grid_Generator b(grid_point(6*B - 3*A + 9*C, 12));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Construction from Generator.
/*!
  \brief Check scaled negative leading points have equal values.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
scaled_negative_leading_points_have_equal_values() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(grid_point(- A + 2*B + 3*C, 4));

  Grid_Generator b(grid_point(6*B - 3*A + 9*C, 12));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Construction from reference to Generator.
/*!
  \brief Check copy grid generator through reference.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000225
*/
bool
copy_grid_generator_through_reference() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator g = grid_point(- A + 2*B + 3*C, 4);
  Grid_Generator& g_ref = g;

  Grid_Generator a(g_ref);

  Grid_Generator b(grid_point(6*B - 3*A + 9*C, 12));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Create from empty linear expression.
/*!
  \brief Check empty expression constructs origin generator.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000224
*/
bool
empty_expression_constructs_origin_generator() {
  Linear_Expression le;
  Grid_Generator a(grid_point(le));

  Grid_Generator b(grid_point(le));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Parameter with negative divisor.
/*!
  \brief Check negative parameter divisor normalizes sign.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000223
*/
bool
negative_parameter_divisor_normalizes_sign() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(parameter(-A - 2*B - 3*C, -4));

  Grid_Generator b(parameter(6*B + 3*A + 9*C, 12));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Point with negative divisor.
/*!
  \brief Check negative point divisor normalizes sign.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000224
*/
bool
negative_point_divisor_normalizes_sign() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(grid_point(A + 2*B + 3*C, 5));

  Grid_Generator b(grid_point(-15*C - 5*A - 10*B, -25));

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Parameter with zero divisor.
/*!
  \brief Check reject parameter with zero divisor.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000223
*/
bool
reject_parameter_with_zero_divisor() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  try {
    Grid_Generator a(parameter(-A - 2*B - 3*C, 0));
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Point with zero divisor.
/*!
  \brief Check reject point with zero divisor.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000224
*/
bool
reject_point_with_zero_divisor() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  try {
    Grid_Generator a(grid_point(A + 2*B + 3*C, 0));
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Line.
/*!
  \brief Check reject zero direction grid line.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000222
*/
bool
reject_zero_direction_grid_line() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  try {
    Grid_Generator a(grid_line(0*A + 0*B + 0*C));
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// is_equivalent_to() and is_equal_to(): generators have different types
/*!
  \brief Check generator kind distinguishes equality and equivalence.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
generator_kind_distinguishes_equality_and_equivalence() {
  Variable A(0);

  Grid_Generator a(grid_point(A));
  Grid_Generator b(grid_point(A, 2));
  Grid_Generator c(parameter(A));
  Grid_Generator d(grid_line(A));
  Grid_Generator e(grid_point(2*A, 4));
  Grid_Generator f(parameter(2*A, 2));

  bool ok = (!c.is_equivalent_to(d));
  ok &= (!a.is_equivalent_to(b));
  ok &= (!c.is_equal_to(d));
  ok &= (!a.is_equal_to(b));
  ok &= (b.is_equal_to(e));
  ok &= (!c.is_equal_to(f));

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");
  print_generator(c, "*** c ***");
  print_generator(d, "*** d ***");
  print_generator(e, "*** e ***");
  print_generator(f, "*** f ***");

  return ok;
}

// is_equivalent_to(): generators have different space dimensions
/*!
  \brief Check generator equivalence checks space dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
generator_equivalence_checks_space_dimension() {
  Variable A(0);
  Variable B(1);

  Grid_Generator a(grid_point(A));
  Grid_Generator b(grid_point(B));
  Grid_Generator c(parameter(A));
  Grid_Generator d(parameter(B));
  Grid_Generator e(grid_line(B));
  Grid_Generator f(grid_line(A));

  bool ok = (!a.is_equivalent_to(b));
  ok &= (!c.is_equivalent_to(d));
  ok &= (!e.is_equivalent_to(f));

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");
  print_generator(c, "*** c ***");
  print_generator(d, "*** d ***");
  print_generator(e, "*** e ***");
  print_generator(f, "*** f ***");

  return ok;
}

// Getting coefficients of dimensions and rebuilding a generator from
// them. This is based on Example 6 in Grid_Generator_defs.hh
/*!
  \brief Check rebuild parameter from coefficients and divisor.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000223
*/
bool
rebuild_parameter_from_coefficients_and_divisor() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(grid_point(2*A - B + 3*C, 2));
  print_generator(a, "*** a ***");

  Linear_Expression e;

  for (dimension_type i = a.space_dimension(); i-- > 0; )
    e += (i + 1) * a.coefficient(Variable(i)) * Variable(i);
  Grid_Generator b = parameter(e, 2);

  Grid_Generator c(parameter(2*A - 2*B + 9*C, a.divisor()));

  bool ok = (b.is_equivalent_to(c));
  print_generator(b, "*** b ***");

  return ok;
}

// Copy construction of a grid generator.
/*!
  \brief Check copy construction preserves grid generator.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000225
*/
bool
copy_construction_preserves_grid_generator() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator a(parameter(A - 2*B + 3*C, -2));

  Grid_Generator b(a);

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Method zero_dim_point.
/*!
  \brief Check zero dimensional point factory matches origin.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000224
*/
bool
zero_dimensional_point_factory_matches_origin() {
  Grid_Generator a(Grid_Generator::zero_dim_point());

  Grid_Generator b(grid_point());

  bool ok = (a == b);

  print_generator(a, "*** a ***");
  print_generator(b, "*** b ***");

  return ok;
}

// Method `type'.
/*!
  \brief Check point generators report same kind.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000229
*/
bool
point_generators_report_same_kind() {
  Variable C(2);

  Grid_Generator::Type a = grid_point(2*C).type();

  Grid_Generator::Type b = grid_point(3*C).type();

  bool ok = (a == b);

  nout << "*** a ***" << a << std::endl;
  nout << "*** b ***" << b << std::endl;

  return ok;
}

// Exception when trying to get the divisor of a line.
/*!
  \brief Check line generator has no divisor.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000229
*/
bool
line_generator_has_no_divisor() {
  Variable C(2);

  Grid_Generator a = grid_line(2*C);

  print_generator(a, "*** a ***");

  try {
    a.divisor();
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  \brief Check identical negative coordinate points compare equal.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000232
*/
bool
identical_negative_coordinate_points_compare_equal() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  bool ok = (grid_point(A - B - 2*C) == grid_point(A - B - 2*C));

  return ok;
}


// Swapping axes preserves divisors; a line may need its sign normalized.
/*!
  \brief Check generator coordinate swaps.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000228
*/
bool
generator_coordinate_swaps() {
  Variable A(0), B(1);
  Grid_Generator point = grid_point(-2*A + 4*B, 3);
  Grid_Generator step = parameter(-2*A + 4*B, 3);
  Grid_Generator line = grid_line(-2*A + 4*B);
  const Grid_Generator original_point(point);
  const Grid_Generator original_step(step);
  const Grid_Generator original_line(line);

  point.swap_space_dimensions(A, B);
  step.swap_space_dimensions(A, B);
  line.swap_space_dimensions(A, B);
  if (point != grid_point(4*A - 2*B, 3)
      || step != parameter(4*A - 2*B, 3)
      || line != grid_line(2*A - B)
      || !point.OK() || !step.OK() || !line.OK()) {
    return false;
  }
  point.swap_space_dimensions(A, B);
  step.swap_space_dimensions(A, B);
  line.swap_space_dimensions(A, B);
  point.swap_space_dimensions(A, A);
  step.swap_space_dimensions(B, B);
  line.swap_space_dimensions(A, A);
  return point == original_point && step == original_step
    && line == original_line && point.OK() && step.OK() && line.OK();
}

/*!
  \brief Check representation selected grid origins.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000226
*/
bool
representation_selected_grid_origins() {
  for (Representation rep : {DENSE, SPARSE}) {
    const Grid_Generator points[] = {
      Grid_Generator::grid_point(rep), grid_point(rep)};
    for (const Grid_Generator& g : points) {
      if (!g.is_point() || g.space_dimension() != 0
          || g.divisor() != 1 || g.representation() != rep || !g.OK())
        return false;
    }
  }
  return true;
}

/*!
  \brief Check representation selected grid integer points.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000226
*/
bool
representation_selected_grid_integer_points() {
  const Variable A(0), B(1), C(2);
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression expression(2*A - 3*B + 11,
                                 rep == DENSE ? SPARSE : DENSE);
    expression.set_space_dimension(3);
    const Linear_Expression original(expression);
    const Grid_Generator points[] = {
      Grid_Generator::grid_point(expression, rep), grid_point(expression, rep)};
    for (const Grid_Generator& g : points) {
      if (!g.is_point() || g.space_dimension() != 3
          || g.coefficient(A) != 2*g.divisor()
          || g.coefficient(B) != -3*g.divisor() || g.coefficient(C) != 0
          || g.representation() != rep || !g.OK())
        return false;
      Grid_Generator_System gs;
      gs.insert(g);
      const Grid actual(gs);
      Grid expected(3);
      expected.add_congruence((A %= 2) / 0);
      expected.add_congruence((B %= -3) / 0);
      expected.add_congruence((C %= 0) / 0);
      if (actual != expected || !actual.OK())
        return false;
    }
    if (!expression.is_equal_to(original) || !expression.OK())
      return false;
  }
  return true;
}

/*!
  \brief Check representation selected zero parameters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000226
*/
bool
representation_selected_zero_parameters() {
  for (Representation rep : {DENSE, SPARSE}) {
    const Grid_Generator steps[] = {
      Grid_Generator::parameter(rep), parameter(rep)};
    for (const Grid_Generator& g : steps) {
      if (!g.is_parameter() || g.space_dimension() != 0
          || g.divisor() != 1 || g.representation() != rep || !g.OK())
        return false;
    }
  }
  return true;
}

/*!
  \brief Check representation selected integer parameters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000226
*/
bool
representation_selected_integer_parameters() {
  const Variable A(0), B(1), C(2);
  for (Representation rep : {DENSE, SPARSE}) {
    Linear_Expression expression(2*A - 3*B + 11,
                                 rep == DENSE ? SPARSE : DENSE);
    expression.set_space_dimension(3);
    const Linear_Expression original(expression);
    const Grid_Generator steps[] = {
      Grid_Generator::parameter(expression, rep), parameter(expression, rep)};
    for (const Grid_Generator& g : steps) {
      if (!g.is_parameter() || g.space_dimension() != 3
          || g.coefficient(A) != 2*g.divisor()
          || g.coefficient(B) != -3*g.divisor() || g.coefficient(C) != 0
          || g.representation() != rep || !g.OK())
        return false;
      Grid_Generator_System gs;
      gs.insert(grid_point(Linear_Expression(0*C), rep));
      gs.insert(g);
      const Grid actual(gs);
      Grid expected(3);
      // k*(2,-3,0), k integral: A is even, 3A+2B=0, C=0.
      expected.add_congruence((A %= 0) / 2);
      expected.add_congruence((3*A + 2*B %= 0) / 0);
      expected.add_congruence((C %= 0) / 0);
      if (actual != expected || !actual.OK())
        return false;
    }
    if (!expression.is_equal_to(original) || !expression.OK())
      return false;
  }
  return true;
}


/* @verifies PPL-SPEC-000228 */
Grid_Generator
literal_shift_grid_generator(Grid_Generator::Type kind,
                             const Linear_Expression& e,
                             Representation representation) {
  switch (kind) {
  case Grid_Generator::POINT: return grid_point(e, 6, representation);
  case Grid_Generator::PARAMETER: return parameter(e, 6, representation);
  case Grid_Generator::LINE: return grid_line(e, representation);
  }
  throw std::logic_error("unexpected grid generator kind");
}

/*!
  \brief Check grid generator interior shift preserves parameter step.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000228
*/
bool
grid_generator_interior_shift_preserves_parameter_step() {
  const Variable x(0), y(1), z(2), w(3), v(4);
  for (Representation representation : {DENSE, SPARSE}) {
    for (Grid_Generator::Type kind : {Grid_Generator::POINT,
                                       Grid_Generator::PARAMETER,
                                       Grid_Generator::LINE}) {
      const Grid_Generator original
        = literal_shift_grid_generator(kind, 2*x - 3*y + 6*z, representation);
      Grid_Generator actual(original);
      actual.shift_space_dimensions(y, 2);
      const Grid_Generator expected
        = literal_shift_grid_generator(kind, 2*x - 3*w + 6*v, representation);
      if (actual != expected || actual.space_dimension() != 5
          || actual.type() != kind || actual.coefficient(y) != 0
          || actual.coefficient(z) != 0 || !actual.OK() || !original.OK())
        return false;
      if (kind != Grid_Generator::LINE && actual.divisor() != 6)
        return false;
      if (original != literal_shift_grid_generator(kind, 2*x - 3*y + 6*z,
                                                    representation))
        return false;
    }
  }
  return true;
}

/*!
  \brief Check grid generator append then crop restores literal coefficients.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000228
*/
bool
grid_generator_append_then_crop_restores_literal_coefficients() {
  const Variable x(0), y(1), z(2), w(3), v(4);
  for (Representation representation : {DENSE, SPARSE}) {
    for (Grid_Generator::Type kind : {Grid_Generator::POINT,
                                       Grid_Generator::PARAMETER,
                                       Grid_Generator::LINE}) {
      Grid_Generator actual
        = literal_shift_grid_generator(kind, 2*x - 3*y + 6*z, representation);
      const Grid_Generator original(actual);
      actual.shift_space_dimensions(x, 0);
      if (actual != original || !actual.OK()) return false;
      actual.shift_space_dimensions(w, 2);
      const Grid_Generator expected
        = literal_shift_grid_generator(kind, 2*x - 3*y + 6*z + 0*v,
                                         representation);
      if (actual != expected || actual.space_dimension() != 5
          || actual.type() != kind || actual.coefficient(w) != 0
          || actual.coefficient(v) != 0 || !actual.OK()) return false;
      Variables_Set inserted(w); inserted.insert(v);
      if (!actual.remove_space_dimensions(inserted) || actual != original
          || actual.space_dimension() != 3 || !actual.OK())
        return false;
    }
  }
  return true;
}

/*!
  \brief Check cropped grid parameter retains exact rational step.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000227
  @verifies PPL-SPEC-000228
*/
bool
cropped_grid_parameter_retains_exact_rational_step() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Grid_Generator actual = parameter(-6*x + 9*y + 12*z, 10, representation);
    const Grid_Generator original(actual);
    if (!actual.remove_space_dimensions(Variables_Set(y))
        || actual != parameter(-3*x + 6*y, 5, representation)
        || actual == parameter(-6*x + 12*y, 5, representation)
        || actual.space_dimension() != 2 || !actual.OK()) return false;
    Grid_Generator_System generators;
    generators.insert(grid_point(0*y));
    generators.insert(actual);
    const Grid lattice(generators);
    Grid expected(2);
    expected.add_congruence((2*x + y %= 0) / 0);
    expected.add_congruence((5*x %= 0) / 3);
    // Integer multiples of (-3/5,6/5); one step is included, half is not.
    if (lattice != expected || !lattice.OK()
        || !lattice.relation_with(grid_point(-3*x + 6*y, 5))
              .implies(Poly_Gen_Relation::subsumes())
        || lattice.relation_with(grid_point(-3*x + 6*y, 10))
              .implies(Poly_Gen_Relation::subsumes())
        || original != parameter(-6*x + 9*y + 12*z, 10, representation))
      return false;
  }
  return true;
}

/*!
  \brief Check zero parameter is redundant but preserves ambient dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000237
*/
bool
zero_parameter_is_redundant_but_preserves_ambient_dimension() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (const int divisor : {2, -3}) {
      const Grid_Generator zero = parameter(0*z + 19, divisor, representation);
      if (!zero.is_parameter() || zero.space_dimension() != 3
          || zero.divisor() != (divisor < 0 ? -divisor : divisor)
          || zero.coefficient(x) != 0 || zero.coefficient(y) != 0
          || zero.coefficient(z) != 0 || !zero.OK()) return false;
      Grid_Generator_System generators;
      generators.insert(grid_point(3*x - 2*y + 7*z, 6));
      generators.insert(zero);
      const Grid actual(generators);
      Grid expected(3);
      expected.add_congruence((2*x %= 1) / 0);
      expected.add_congruence((3*y %= -1) / 0);
      expected.add_congruence((6*z %= 7) / 0);
      if (actual != expected || actual.space_dimension() != 3 || !actual.OK())
        return false;
      Grid_Generator_System raised_dimension;
      raised_dimension.insert(grid_point(x, 2));
      raised_dimension.insert(zero);
      const Grid raised(raised_dimension);
      Grid expected_raised(3);
      expected_raised.add_congruence((2*x %= 1) / 0);
      expected_raised.add_congruence((y %= 0) / 0);
      expected_raised.add_congruence((z %= 0) / 0);
      if (raised_dimension.space_dimension() != 3 || raised != expected_raised
          || !raised.OK()) return false;
      Grid_Generator_System no_supporting_point;
      no_supporting_point.insert(zero);
      const Grid no_points(no_supporting_point);
      if (!no_supporting_point.empty()
          || no_supporting_point.space_dimension() != 3
          || !no_supporting_point.OK() || !no_points.is_empty()
          || no_points.space_dimension() != 3 || !no_points.OK())
        return false;
    }
    Grid_Generator cropped = parameter(2*x + 6*z, 3, representation);
    Variables_Set all(x); all.insert(y); all.insert(z);
    if (!cropped.remove_space_dimensions(all) || !cropped.is_parameter()
        || cropped.space_dimension() != 0 || cropped.divisor() != 3
        || !cropped.OK()) return false;
    Grid_Generator_System unchanged;
    unchanged.insert(grid_point(3*x - 2*y + 7*z, 6));
    const Grid before(unchanged);
    unchanged.insert(cropped);
    const Grid after(unchanged);
    if (after != before || after.space_dimension() != 3 || !after.OK())
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(point_expression_order_preserves_generator_equality);
  DO_TEST(scaled_rational_points_compare_equal);
  DO_TEST(scaled_grid_lines_compare_equal);
  DO_TEST(equivalent_parameter_expressions_compare_equal);
  DO_TEST(scaled_rational_parameters_compare_equal);
  DO_TEST(negative_leading_point_coefficient_preserves_scaling);
  DO_TEST(scaled_negative_leading_points_have_equal_values);
  DO_TEST(copy_grid_generator_through_reference);
  DO_TEST(empty_expression_constructs_origin_generator);
  DO_TEST(negative_parameter_divisor_normalizes_sign);
  DO_TEST(negative_point_divisor_normalizes_sign);
  DO_TEST(reject_parameter_with_zero_divisor);
  DO_TEST(reject_point_with_zero_divisor);
  DO_TEST(reject_zero_direction_grid_line);
  DO_TEST(generator_kind_distinguishes_equality_and_equivalence);
  DO_TEST(generator_equivalence_checks_space_dimension);
  DO_TEST(rebuild_parameter_from_coefficients_and_divisor);
  DO_TEST(copy_construction_preserves_grid_generator);
  DO_TEST(zero_dimensional_point_factory_matches_origin);
  DO_TEST(point_generators_report_same_kind);
  DO_TEST(line_generator_has_no_divisor);
  DO_TEST(identical_negative_coordinate_points_compare_equal);
  DO_TEST(generator_coordinate_swaps);
  DO_TEST(representation_selected_grid_origins);
  DO_TEST(representation_selected_grid_integer_points);
  DO_TEST(representation_selected_zero_parameters);
  DO_TEST(representation_selected_integer_parameters);
  DO_TEST(grid_generator_interior_shift_preserves_parameter_step);
  DO_TEST(grid_generator_append_then_crop_restores_literal_coefficients);
  DO_TEST(cropped_grid_parameter_retains_exact_rational_step);
  DO_TEST(zero_parameter_is_redundant_but_preserves_ambient_dimension);
END_MAIN
