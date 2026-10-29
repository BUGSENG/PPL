/* Test Grid::generalized_affine_image(lhs, rhs, modulus).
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

// The initial constant, modular and degenerate expression-image cases
// mirror the variable-image cases in generalizedaffineimage1.cc.

// Simplest expression.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_constant_equality_image_fixes_coordinate() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(1*B, EQUAL, Linear_Expression::zero(), 0);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(1*B, Linear_Expression::zero(), 0) ***");

  return ok;
}

// Simplest expression, with denominator.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
scaled_left_constant_image_creates_half_integral_period() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(2*B, EQUAL, Linear_Expression::zero(), 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(B, 2));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(2*B, Linear_Expression::zero()) ***");

  return ok;
}

// Simple expression.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_translation_modular_image() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A + B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(1*B, EQUAL, A + 1, 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A - B));
  known_gr.add_grid_generator(grid_point(B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.generalized_affine_image(1*B, A + 1) ***");

  return ok;
}

// Simple expression, with denominator.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
scaled_left_expression_image_creates_fractional_period() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A + B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(2*B, EQUAL, A + 1, 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(B, 2));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.generalized_affine_image(2*B, A + 1) ***");

  return ok;
}

// Simple expression, with denominator and modulus.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
scaled_left_modular_image_with_period_three() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A + B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(2*B, EQUAL, A + 1, 3);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(B, 2));
  known_gr.add_grid_generator(grid_point(A + B));
  known_gr.add_grid_generator(grid_point(2*B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.generalized_affine_image(2*B, A + 1, 3) ***");

  return ok;
}

// Simple expression, with denominator and modulus.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
scaled_left_modular_image_matches_generator_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A + B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(2*B, EQUAL, A + 1, 3);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(B, 2));
  known_gr.add_grid_generator(grid_point(A + B));
  known_gr.add_grid_generator(grid_point(2*B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.generalized_affine_image(2*B, A + 1, 3) ***");

  return ok;
}

// Negative denominator.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
negative_left_coefficient_modular_image() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A - B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(-2*B, EQUAL, A + 2, 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(-B, 2));
  known_gr.add_grid_generator(grid_point(2*A + -3*B, 2));
  known_gr.add_grid_generator(grid_point(-B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.generalized_affine_image(-2*B, A + 2) ***");

  return ok;
}

// Negative modulus.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_image_handles_negative_modulus() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence((A - B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(1*B, EQUAL, A + 2, -7);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(2*B));
  known_gr.add_grid_generator(grid_point(A + 3*B));
  known_gr.add_grid_generator(grid_point(9*B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.generalized_affine_image(1*B, A + 2, -7) ***");

  return ok;
}

// Expression of many variables.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
multivariable_expression_image_combines_periods() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((B %= 0) / 3);
  gr.add_congruence((A - 2*C %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(1*A, EQUAL, A - C + 2, 5);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(2*A));
  known_gr.add_grid_generator(grid_point(2*A + 3*B));
  known_gr.add_grid_generator(grid_line(A + C));
  known_gr.add_grid_generator(grid_point(4*A));  // Original modulus.
  known_gr.add_grid_generator(grid_point(7*A));  // Transformation modulus.

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(1*A, A - C + 2, 5) ***");

  return ok;
}

// Equality expression.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_zero_modulus_image_matches_affine_image() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((B %= 0) / 3);
  gr.add_congruence((A - 2*C %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(1*A, EQUAL, A - C + 2, 0);

  Grid known_gr = Grid(3);
  known_gr.add_congruence((B %= 0) / 3);
  known_gr.add_congruence((A - 2*C %= 0) / 2);

  known_gr.affine_image(A, A - C + 2);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(1*A, A - C + 2, 0) ***");

  return ok;
}

// Empty grid.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_modular_image_preserves_marked_empty_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(5, EMPTY);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(4*A, EQUAL, A - 2*C + 3, 7);

  Grid known_gr(5, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.generalized_affine_image(1*A, A + 2) ***");

  return ok;
}

// Empty with congruences.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_modular_image_preserves_latent_empty_grid() {
  Variable A(0);

  Grid gr(1);
  gr.add_constraint(A == 0);
  gr.add_constraint(A == 3);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(1*A, EQUAL, A + 2, 1);

  Grid known_gr(1, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.generalized_affine_image(1*A, A + 2) ***");

  return ok;
}

// Universe.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_modular_translation_preserves_universe() {
  Variable A(0);

  Grid gr(1);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(1*A, EQUAL, A + 2, 1);

  Grid known_gr(1);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.generalized_affine_image(1*A, A + 2) ***");

  return ok;
}

// Expressions both constants.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
constant_sides_expression_image_preserves_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(Linear_Expression::zero(), EQUAL,
                              Linear_Expression(1), 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(Linear_Expression::zero(), EQUAL, Linear_Expression(1), 1) ***");

  return ok;
}

// Left hand side constant.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
constant_left_expression_image_refines_difference_residue() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(Linear_Expression::zero(), EQUAL, A - B, 5);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A + B));
  known_gr.add_grid_generator(grid_point(5*A));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(Linear_Expression::zero(), EQUAL, A - B, 5) ***");

  return ok;
}

// Expressions with unique variables.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
disjoint_variable_expression_image_preserves_relation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_constraint(A - B == 0);
  gr.add_congruence((C %= 0) / 3);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A - B, EQUAL, C, 1);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_line(A + B));
  known_gr.add_grid_generator(grid_point(B));
  known_gr.add_grid_generator(grid_point(3*C));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A - B, EQUAL, C, 1) ***");

  return ok;
}

// Simple expressions having common variables.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
shared_variable_expression_image_forgets_difference_equality() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A - B == 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A - B, EQUAL, A);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A - B, EQUAL, A) ***");

  return ok;
}

// Expressions having common variables.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
shared_variable_modular_image_retains_skew_line() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((A %= 0) / 1);
  gr.add_congruence((B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A + 2*B, EQUAL, A - B, 3);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(B, 2));
  known_gr.add_grid_generator(grid_line(2*A - B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A + 2*B, EQUAL, A - B, 3) ***");

  return ok;
}

// The equivalent of expression_equality_image_forgets_overwritten_equalities
// from Polyhedron/generalizedaffineimage2.cc
// (expressions with unique variables).
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
expression_equality_image_forgets_overwritten_grid_equalities() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_constraint(C == 0);
  gr.add_constraint(A + 3*B == 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_image(A - C, EQUAL, B + 3, 0);

  Grid known_gr(3);
  known_gr.add_constraint(A - C == B + 3);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_image(A - C, EQUAL, B + 3, 0) ***");

  return ok;
}

// The incompatible proper congruences have not yet been minimized.
// Forgetting the left hand side must not create points in an empty grid.
/*! generalizedaffineimage2 behavior checks.
 * @verifies PPL-SPEC-001289
 */
bool
latent_empty_expression_image_cannot_create_points() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 0) / 2);
  gr.add_congruence((A %= 1) / 2);
  gr.add_constraint(C == 5);

  gr.generalized_affine_image(1*B, EQUAL, C, 2);
  Grid known_gr(3, EMPTY);
  print_congruences(gr, "*** lazy-empty disjoint expression image ***");
  return gr == known_gr && gr.space_dimension() == 3;
}

// For entry A=1+2k and B=3, the right side 2A-B+1 is 4k.
// Adding mZ yields gcd(4,m)Z; the new A and B share only their sum.
/*! @verifies PPL-SPEC-001289 Checks shared-variable substitution for zero,
    positive and negative moduli and both cached representations. */
bool
shared_expression_image_matches_independent_lattice() {
  const Variable A(0), B(1), C(2);
  for (unsigned history = 0; history != 3; ++history) {
    Grid initial(3);
    initial.add_congruence((A %= 1) / 2);
    initial.add_constraint(B == 3);
    initial.add_constraint(C == -2);
    if (history == 1)
      (void) initial.minimized_congruences();
    else if (history == 2)
      initial = Grid(initial.grid_generators());
    for (int modulus : {0, 2, -2, 3, -3, 4}) {
      Grid actual(initial);
      actual.generalized_affine_image(A+B, EQUAL, 2*A-B+1, modulus);
      const int period = modulus == 0 || modulus == 4 ? 4
                         : (modulus == 2 || modulus == -2 ? 2 : 1);
      Grid expected(3, EMPTY);
      expected.add_grid_generator(grid_point(-2*C));
      expected.add_grid_generator(parameter(period*A));
      expected.add_grid_generator(grid_line(A-B));
      if (actual.space_dimension() != 3 || actual != expected || !actual.OK())
        return false;
      (void) actual.minimized_congruences();
      if (actual != expected)
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001289 Checks lazy emptiness on the shared-variable
    image path and removal of its temporary dimension. */
bool
empty_shared_expression_image_preserves_dimension() {
  const Variable A(0), B(1);
  for (bool latent : {false, true}) {
    for (int modulus : {0, 2, -3}) {
      Grid actual(2, latent ? UNIVERSE : EMPTY);
      if (latent) {
        actual.add_congruence((A %= 0) / 2);
        actual.add_congruence((A %= 1) / 2);
      }
      actual.generalized_affine_image(A+B, EQUAL, 2*A-B+1, modulus);
      if (actual.space_dimension() != 2 || !actual.is_empty() || !actual.OK())
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_shared_expression_image_preserves_dimension);
  DO_TEST(shared_expression_image_matches_independent_lattice);
  DO_TEST(expression_constant_equality_image_fixes_coordinate);
  DO_TEST(scaled_left_constant_image_creates_half_integral_period);
  DO_TEST(expression_translation_modular_image);
  DO_TEST(scaled_left_expression_image_creates_fractional_period);
  DO_TEST(scaled_left_modular_image_with_period_three);
  DO_TEST(scaled_left_modular_image_matches_generator_lattice);
  DO_TEST(negative_left_coefficient_modular_image);
  DO_TEST(expression_image_handles_negative_modulus);
  DO_TEST(multivariable_expression_image_combines_periods);
  DO_TEST(expression_zero_modulus_image_matches_affine_image);
  DO_TEST(expression_modular_image_preserves_marked_empty_grid);
  DO_TEST(expression_modular_image_preserves_latent_empty_grid);
  DO_TEST(expression_modular_translation_preserves_universe);
  DO_TEST(constant_sides_expression_image_preserves_grid);
  DO_TEST(constant_left_expression_image_refines_difference_residue);
  DO_TEST(disjoint_variable_expression_image_preserves_relation);
  DO_TEST(shared_variable_expression_image_forgets_difference_equality);
  DO_TEST(shared_variable_modular_image_retains_skew_line);
  DO_TEST(expression_equality_image_forgets_overwritten_grid_equalities);
  DO_TEST(latent_empty_expression_image_cannot_create_points);
END_MAIN
