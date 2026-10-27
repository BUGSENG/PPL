/* Test Grid::bounded_affine_image().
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

// Non-empty grid.
/*! boundedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001294
 */
bool
bounded_affine_preimage_releases_updated_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A ==  0) / 0);
  gr.add_congruence((B ==  0) / 0);
  gr.add_congruence((C == -2) / 0);

  print_congruences(gr, "*** gr ***");

  gr.bounded_affine_preimage(A, 7-B, B+3);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(-2*C));
  known_gr.add_grid_generator(grid_line(A));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.bounded_affine_preimage(A, 7-B, B+3) ***");

  return ok;
}

// Empty grid.
/*! boundedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001294
 */
bool
bounded_affine_preimage_preserves_empty_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A ==  0) / 0);
  gr.add_congruence((A ==  1) / 0);
  gr.add_congruence((C == -2) / 0);

  print_congruences(gr, "*** gr ***");

  gr.bounded_affine_preimage(A, 7-B, B+3);

  Grid known_gr(3, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.bounded_affine_preimage(A, 7-B, B+3) ***");

  return ok;
}

/*! boundedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001294
 */
bool
bounded_affine_preimage_rejects_zero_denominator() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A - B %= 0);

  try {
    // This is an incorrect use of function
    // Grid::bounded_affine_preimage(v, lb_expr, ub_expr, d):
    // any call with a denominator equal to zero is illegal.
    Coefficient d = 0;
    gr.bounded_affine_preimage(B, A - 7, B + 2, d);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! boundedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001294
 */
bool
bounded_affine_preimage_rejects_oversized_lower_expression() {
  Variable A(0);
  Variable B(1);

  Grid gr(1);
  gr.add_congruence(A %= 0);

  try {
    // This is an incorrect use of function
    // Grid::bounded_affine_preimage(v, lb_expr, ub_expr, d):
    // it is illegal to use a variable in the lower bounding expression
    // that does not appear in the grid.
    gr.bounded_affine_preimage(A, B, A + 7);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! boundedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001294
 */
bool
bounded_affine_preimage_rejects_oversized_upper_expression() {
  Variable A(0);
  Variable B(1);

  Grid gr(1);
  gr.add_congruence(A %= 0);

  try {
    // This is an incorrect use of function
    // Grid::bounded_affine_preimage(v, lb_expr, ub_expr, d):
    // it is illegal to use a variable in the upper bounding expression
    // that does not appear in the grid.
    gr.bounded_affine_preimage(A, A + 7, B);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! boundedaffinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001294
 */
bool
bounded_affine_preimage_rejects_oversized_target_variable() {
  Variable A(0);
  Variable B(1);

  Grid gr(1);
  gr.add_congruence(A %= 1);

  try {
    // This is an incorrect use of function
    // Grid::bounded_affine_preimage(v, lb_expr, ub_expr, d):
    // it is illegal to bound a variable not occurring in the
    // vector space embedding the grid.
    gr.bounded_affine_preimage(B, A - 7, 2*A - 2);
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(bounded_affine_preimage_releases_updated_coordinate);
  DO_TEST(bounded_affine_preimage_preserves_empty_grid);
  DO_TEST(bounded_affine_preimage_rejects_zero_denominator);
  DO_TEST(bounded_affine_preimage_rejects_oversized_lower_expression);
  DO_TEST(bounded_affine_preimage_rejects_oversized_upper_expression);
  DO_TEST(bounded_affine_preimage_rejects_oversized_target_variable);
END_MAIN
