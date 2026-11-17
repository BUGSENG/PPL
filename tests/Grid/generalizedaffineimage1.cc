/* Test Grid::generalized_affine_image(var, ...).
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

// Simplest expression.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
constant_equality_image_fixes_target_coordinate() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((B %= 0) / 2);

  gr.generalized_affine_image(B, EQUAL, Linear_Expression::zero(), 1, 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(B, EQUAL, Linear_Expression::zero(), 1, 0) ***");

  return ok;
}

// Simplest expression, with denominator.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
constant_modular_image_with_denominator() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(B, EQUAL, Linear_Expression::zero(), 2, 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(B, EQUAL, Linear_Expression::zero(), 2, 1) ***");

  return ok;
}

// Simple expression.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
translated_modular_coordinate_image() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A + B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(B, EQUAL, A + 1, 1, 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A - B));
  known_gr.add_grid_generator(grid_point(B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(B, EQUAL, A + 1, 1, 1) ***");

  return ok;
}

// Simple expression, with denominator.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
translated_modular_image_with_fractional_denominator() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A + B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(B, EQUAL, A + 1, 2, 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(B, 2));
  known_gr.add_grid_generator(grid_point(B + A));
  known_gr.add_grid_generator(grid_point(3*B, 2));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(B, EQUAL, A + 1, 2, 1) ***");

  return ok;
}

// Simple expression, with denominator and modulus.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
translated_modular_image_combines_period_and_denominator() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A + B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(B, EQUAL, A + 1, 2, 3);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(B, 2));
  known_gr.add_grid_generator(grid_point(A + B));
  known_gr.add_grid_generator(grid_point(7*B, 2));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(B, EQUAL, A + 1, 2, 3) ***");

  return ok;
}

// Negative denominator.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
generalized_image_handles_negative_denominator() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A - B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(B, EQUAL, A + 2, -2, 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-B));
  known_gr.add_grid_generator(grid_point(-3*B + 2*A, 2));
  known_gr.add_grid_generator(grid_point(-2*B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(B, EQUAL, A + 2, -2, 1) ***");

  return ok;
}

// Negative modulus.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
generalized_image_handles_negative_modulus() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A - B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(B, EQUAL, A + 2, 1, -7);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(2*B));
  known_gr.add_grid_generator(grid_point(A + 3*B));
  known_gr.add_grid_generator(grid_point(9*B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(B, EQUAL, A + 2, 1, -7) ***");

  return ok;
}

// Expression of many variables.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
multivariable_modular_image_combines_original_and_new_periods() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((B %= 0) / 3);
  gr.add_congruence((A - 2*C %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A, EQUAL, A - C + 2, 1, 5);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(2*A));
  known_gr.add_grid_generator(grid_point(2*A + 3*B));
  known_gr.add_grid_generator(grid_line(A + C));
  known_gr.add_grid_generator(grid_point(4*A));  // Original modulus.
  known_gr.add_grid_generator(grid_point(7*A));  // Transformation modulus.

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A, EQUAL, A - C + 2, 1, 5) ***");

  return ok;
}

// Equality expression comparing
// generalized_affine_image and affine_image
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
zero_modulus_image_matches_affine_image() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((B %= 0) / 3);
  gr.add_congruence((A - 2*C %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A, EQUAL, A - C + 2, 1, 0);

  Grid known_gr = Grid(3);
  known_gr.add_congruence((B %= 0) / 3);
  known_gr.add_congruence((A - 2*C %= 0) / 2);

  known_gr.affine_image(A, A - C + 2);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A, EQUAL, A - C + 2, 1, 0) ***");

  return ok;
}

// Empty grid.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
modular_image_preserves_marked_empty_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(5, EMPTY);

  print_generators(gr, "*** gr ***");

  gr.generalized_affine_image(A, EQUAL, A - 2*C + 3, 4, 7);

  Grid known_gr(5, EMPTY);

  bool ok = (gr == known_gr);

  print_generators(gr,
                   "*** gr.generalized_affine_image(A, EQUAL, A - 2*C + 3, 4, 7) ***");

  return ok;
}

// Empty with congruences.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
modular_image_preserves_latent_empty_grid() {
  Variable A(0);

  Grid gr(1);
  gr.add_constraint(A == 0);
  gr.add_constraint(A == 3);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A, EQUAL, A + 2, 1, 1);

  Grid known_gr(1, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A, EQUAL, A + 2, 1, 1) ***");

  return ok;
}

// Universe.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
modular_translation_preserves_universe() {
  Variable A(0);

  Grid gr(1);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A, EQUAL, A + 2, 1, 1);

  Grid known_gr(1);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A, EQUAL, A + 2, 1, 1) ***");

  return ok;
}

// Zero denominator.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
modular_image_rejects_zero_denominator() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  try {
    gr.generalized_affine_image(B, EQUAL, A + 2, 0, 1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Expression of a greater space dimension than the grid.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
modular_image_rejects_oversized_expression() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  try {
    gr.generalized_affine_image(B, EQUAL, D + 2, 1, 1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Variable of a greater space dimension than the grid.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
modular_image_rejects_oversized_target() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  try {
    gr.generalized_affine_image(D, EQUAL, A + 2, 1, 1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Expressions having common variables.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
common_variable_expression_image_forgets_affected_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((C %= 0) / 3);
  gr.add_constraint(A - 2*B == 1);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A - B + C, EQUAL, 2*A - B - C, 5);

  Grid known_gr(3);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A - B + C, EQUAL, 2*A - B - C, 5) ***");

  return ok;
}

// Expressions having common variables, where generalized_affine_image
// must minimize the grid.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
scaled_common_variable_image_minimizes_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A - B == 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A - B, EQUAL, 2*A - 2*B, 5);

  Grid known_gr(2);
  known_gr.add_congruence((A - B %= 0) / 5);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A - B, EQUAL, 2*A - 2*B, 5) ***");

  return ok;
}

// Expressions having common variables.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
scaled_left_expression_changes_difference_modulus() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A - B == 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(2*A - 2*B, EQUAL, A - B, 5);

  Grid known_gr(2);
  known_gr.add_congruence((2*A - 2*B %= 0) / 5);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(2*A - 2*B, EQUAL, A - B, 5) ***");

  return ok;
}

// Right hand side expression of greater space dimension than the
// grid.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_image_rejects_oversized_right_side() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence(C %= -2);

  try {
    gr.generalized_affine_image(B + C, EQUAL, D + 2, 1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Left hand side expression of space dimension greater than the grid.
/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_image_rejects_oversized_left_side() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);

  try {
    gr.generalized_affine_image(A + D, EQUAL, A + 2, 1);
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
  @verifies PPL-SPEC-001289
*/
template <typename Operation>
bool
grid_transform_rejection_preserves_input(const Grid& original,
                                        Operation operation) {
  Grid actual(original);
  bool caught = false;
  try { operation(actual); }
  catch (const std::invalid_argument&) { caught = true; }
  return caught && actual.OK() && actual == original;
}

/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
grid_image_rejects_bad_variable_and_expression_contracts() {
  for (dimension_type dim : {0U, 2U}) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      const Grid original(dim, kind);
      Linear_Expression oversized(1);
      oversized.set_space_dimension(dim+1);
      if (!grid_transform_rejection_preserves_input(original, [](Grid& x) {
            x.generalized_affine_image(Variable(0), EQUAL, Linear_Expression(1), 0);
          })
          || !grid_transform_rejection_preserves_input(original,
                 [dim](Grid& x) {
                   x.generalized_affine_image(Variable(dim), EQUAL, Linear_Expression(1));
                 })
          || !grid_transform_rejection_preserves_input(original,
                 [&oversized](Grid& x) {
                   x.generalized_affine_image(oversized, EQUAL, Linear_Expression(1));
                 })
          || !grid_transform_rejection_preserves_input(original,
                 [&oversized](Grid& x) {
                   x.generalized_affine_image(Linear_Expression(1), EQUAL, oversized);
                 })
          || !grid_transform_rejection_preserves_input(original,
                 [](Grid& x) {
                   x.generalized_affine_image(Linear_Expression(0), NOT_EQUAL,
                            Linear_Expression(0));
                 }))
        return false;
      if (dim != 0
          && (!grid_transform_rejection_preserves_input(original,
                 [&oversized](Grid& x) {
                   x.generalized_affine_image(Variable(0), EQUAL, oversized);
                 })
              || !grid_transform_rejection_preserves_input(original,
                 [](Grid& x) {
                   x.generalized_affine_image(Variable(0), NOT_EQUAL, Linear_Expression(1));
                 })))
        return false;
      Grid valid(original);
      valid.add_space_dimensions_and_embed(1);
      valid.generalized_affine_image(Variable(0), EQUAL, 2*Variable(0)+1);
      if (!valid.OK() || valid != Grid(dim+1, kind))
        return false;
    }
  }
  return true;
}

/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
grid_image_rejects_modulated_inequalities_on_nonempty_inputs() {
  const Variable A(0), B(1);
  Grid original(2);
  original.add_congruence((A == 2) / 0);
  original.add_congruence((B == 1) / 0);
  for (Relation_Symbol symbol :
       {LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
    for (int modulus : {-3, 3}) {
      if (!grid_transform_rejection_preserves_input(original,
            [=](Grid& x) { x.generalized_affine_image(A, symbol, B+1, 1, modulus); })
          || !grid_transform_rejection_preserves_input(original,
            [=](Grid& x) { x.generalized_affine_image(2*A, symbol, B+1, modulus); }))
        return false;
    }
  }
  Grid valid(original);
  valid.generalized_affine_image(A, EQUAL, A+1);
  Grid literal(2);
  literal.add_congruence((A == 3) / 0);
  literal.add_congruence((B == 1) / 0);
  return valid.OK() && valid == literal;
}

/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
grid_image_of_a_point_has_the_literal_modular_parameter() {
  const Variable A(0), B(1);
  for (int d : {-2, -1, 1, 2}) {
    for (int modulus : {-3, 0, 3}) {
      Grid actual(2);
      actual.add_congruence((A == 2) / 0);
      actual.add_congruence((B == 1) / 0);
      actual.generalized_affine_image(A, EQUAL, A+2*B+3, d, modulus);
      Grid_Generator_System rows;
      // A' = 7/d + modulus*k, B'=1.
      rows.insert(grid_point(7*A+d*B, d));
      if (modulus != 0) rows.insert(parameter(modulus*A));
      Grid literal(rows);
      if (!actual.OK() || actual != literal)
        return false;
    }
  }
  return true;
}

/*! generalizedaffineimage1 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
grid_image_handles_coupled_lhs_and_inequality_hulls() {
  const Variable A(0), B(1);
  for (int modulus : {-3, 0, 3}) {
    Grid actual(2);
    actual.add_congruence((A == 2) / 0);
    actual.add_congruence((B == 1) / 0);
    actual.generalized_affine_image(2*A, EQUAL, A+B, modulus);
    Grid_Generator_System rows;
    // 2A' = 3 + modulus*k, B'=1.
    rows.insert(grid_point(3*A+2*B, 2));
    if (modulus != 0) rows.insert(parameter(modulus*A, 2));
    Grid literal(rows);
    if (!actual.OK() || actual != literal)
      return false;
  }
  for (Relation_Symbol symbol :
       {LESS_THAN, LESS_OR_EQUAL, GREATER_OR_EQUAL, GREATER_THAN}) {
    Grid actual(2);
    actual.add_congruence((A == 2) / 0);
    actual.add_congruence((B == 1) / 0);
    actual.generalized_affine_image(A, symbol, A+B);
    Grid literal(2);
    literal.add_congruence((B == 1) / 0);
    if (!actual.OK() || actual != literal)
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(constant_equality_image_fixes_target_coordinate);
  DO_TEST(constant_modular_image_with_denominator);
  DO_TEST(translated_modular_coordinate_image);
  DO_TEST(translated_modular_image_with_fractional_denominator);
  DO_TEST(translated_modular_image_combines_period_and_denominator);
  DO_TEST(generalized_image_handles_negative_denominator);
  DO_TEST(generalized_image_handles_negative_modulus);
  DO_TEST(multivariable_modular_image_combines_original_and_new_periods);
  DO_TEST(zero_modulus_image_matches_affine_image);
  DO_TEST(modular_image_preserves_marked_empty_grid);
  DO_TEST(modular_image_preserves_latent_empty_grid);
  DO_TEST(modular_translation_preserves_universe);
  DO_TEST(modular_image_rejects_zero_denominator);
  DO_TEST(modular_image_rejects_oversized_expression);
  DO_TEST(modular_image_rejects_oversized_target);
  DO_TEST(common_variable_expression_image_forgets_affected_coordinates);
  DO_TEST(scaled_common_variable_image_minimizes_congruences);
  DO_TEST(scaled_left_expression_changes_difference_modulus);
  DO_TEST(expression_image_rejects_oversized_right_side);
  DO_TEST(expression_image_rejects_oversized_left_side);
  DO_TEST(grid_image_rejects_bad_variable_and_expression_contracts);
  DO_TEST(grid_image_rejects_modulated_inequalities_on_nonempty_inputs);
  DO_TEST(grid_image_of_a_point_has_the_literal_modular_parameter);
  DO_TEST(grid_image_handles_coupled_lhs_and_inequality_hulls);
END_MAIN
