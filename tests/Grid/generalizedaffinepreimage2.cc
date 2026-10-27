/* Test Grid::generalized_affine_preimage(lhs, rhs, modulus).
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

// Expressions both constants.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
constant_expression_modular_preimage() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(Linear_Expression::zero(), EQUAL,
                                 Linear_Expression(1), 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(B));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(Linear_Expression::zero(), EQUAL, Linear_Expression(1), 1) ***");

  return ok;
}

// Left hand side constant.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
constant_left_expression_preimage_refines_difference_residue() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(Linear_Expression::zero(), EQUAL, A - B, 5);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A + B));
  known_gr.add_grid_generator(grid_point(5*A));

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(Linear_Expression::zero(), EQUAL, A - B, 5) ***");

  return ok;
}

// Expressions with unique variables.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
disjoint_variable_expression_preimage() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_constraint(A - B == 0);
  gr.add_congruence((C %= 0) / 3);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A - B, EQUAL, C, 1);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_line(A));
  known_gr.add_grid_generator(grid_line(B));
  known_gr.add_grid_generator(grid_point(3*C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Simple expressions having common variables.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
common_variable_equality_preimage_fixes_source_coordinate() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A - B == 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A - B, EQUAL, A, 0);

  Grid known_gr(2);
  known_gr.add_constraint(A == 0);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A - B, EQUAL, A, 0) ***");

  return ok;
}

// Expressions having common variables.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
common_variable_modular_preimage_retains_diagonal_line() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((A %= 0) / 1);
  gr.add_congruence((B %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A + 2*B, EQUAL, A - B, 3);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_line(A + B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Expressions having common variables.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
multivariable_common_expression_preimage() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((C %= 0) / 3);
  gr.add_constraint(A - 2*B == 1);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A - B + C, EQUAL, 2*A - B - C, 5);

  Grid known_gr(3);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A - B + C, EQUAL, 2*A - B - C, 5) ***");

  return ok;
}

// Expressions having common variables, where
// generalized_affine_preimage must minimize the grid.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
scaled_rhs_preimage_minimizes_difference_congruence() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A - B == 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A - B, EQUAL, 2*A - 2*B, 5);

  Grid known_gr(2);
  known_gr.add_congruence((2*A - 2*B %= 0) / 5);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A - B, EQUAL, 2*A - 2*B, 5) ***");

  return ok;
}

// Expressions having common variables, where
// generalized_affine_preimage must minimize the grid.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
scaled_lhs_preimage_changes_difference_period() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A - B == 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(2*A - 2*B, EQUAL, A - B, 5);

  Grid known_gr(2);
  known_gr.add_congruence((A - B %= 0) / 5);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(2*A - 2*B, EQUAL, A - B, 5) ***");

  return ok;
}

// Right hand side expression of greater space dimension than the
// grid.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
expression_preimage_rejects_oversized_right_side() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence(C %= -2);

  try {
    gr.generalized_affine_preimage(B + C, EQUAL, D + 2, 1);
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
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
expression_preimage_rejects_oversized_left_side() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);

  try {
    gr.generalized_affine_preimage(A + D, EQUAL, A + 2);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Expressions having common variables, with a negative modulus.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
negative_modulus_expression_preimage_preserves_periodic_frame() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((C %= 0) / 3);
  gr.add_constraint(A - B == 0);

  print_congruences(gr, "*** gr ***");

  gr.generalized_affine_preimage(A - B, EQUAL, C, -5);

  Grid known_gr(3);
  known_gr.add_congruence((C %= 0) / 15);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.generalized_affine_preimage(A - B, EQUAL, C, -5) ***");

  return ok;
}

// The post-state is nonempty, but its odd A - B cannot be congruent
// modulo 2 to the even C.  Check emptiness before forgetting A and B.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
incompatible_odd_and_even_expression_preimage_is_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_constraint(A - B == 1);
  gr.add_congruence((C %= 0) / 2);
  if (gr.is_empty()) {
    return false;
  }

  gr.generalized_affine_preimage(A - B, EQUAL, C, 2);
  Grid known_gr(3, EMPTY);
  print_congruences(gr, "*** incompatible disjoint expression preimage ***");
  return gr == known_gr && gr.space_dimension() == 3;
}

// The incompatible proper congruences have not yet been minimized.
// Common variables require a temporary dimension, which must be removed
// even when the intermediate grid is found to be empty.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
latent_empty_common_expression_preimage_removes_temporary_dimension() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 0) / 2);
  gr.add_congruence((A %= 1) / 2);
  gr.add_constraint(C == 5);

  gr.generalized_affine_preimage(A + B, EQUAL, A - B, 3);
  Grid known_gr(3, EMPTY);
  print_congruences(gr, "*** lazy-empty common-variable preimage ***");
  return gr == known_gr && gr.space_dimension() == 3;
}

// A marked empty grid stays empty without introducing a temporary
// dimension for the common variable.
/*! generalizedaffinepreimage2 behavior checks.
 * @verifies PPL-SPEC-001290
 */
bool
marked_empty_common_expression_preimage_preserves_dimension() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.generalized_affine_preimage(A - B, EQUAL, A + B, -3);
  Grid known_gr(2, EMPTY);
  print_congruences(gr, "*** marked-empty expression preimage ***");
  return gr == known_gr && gr.space_dimension() == 2;
}

} // namespace

BEGIN_MAIN
  DO_TEST(constant_expression_modular_preimage);
  DO_TEST(constant_left_expression_preimage_refines_difference_residue);
  DO_TEST(disjoint_variable_expression_preimage);
  DO_TEST(common_variable_equality_preimage_fixes_source_coordinate);
  DO_TEST(common_variable_modular_preimage_retains_diagonal_line);
  DO_TEST(multivariable_common_expression_preimage);
  DO_TEST(scaled_rhs_preimage_minimizes_difference_congruence);
  DO_TEST(scaled_lhs_preimage_changes_difference_period);
  DO_TEST(expression_preimage_rejects_oversized_right_side);
  DO_TEST(expression_preimage_rejects_oversized_left_side);
  DO_TEST(negative_modulus_expression_preimage_preserves_periodic_frame);
  DO_TEST(incompatible_odd_and_even_expression_preimage_is_empty);
  DO_TEST(latent_empty_common_expression_preimage_removes_temporary_dimension);
  DO_TEST(marked_empty_common_expression_preimage_preserves_dimension);
END_MAIN
