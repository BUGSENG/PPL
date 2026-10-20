/* Test Grid::affine_image().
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

// Variable to be updated does not occur in expression.
bool
overwrite_coordinate_absent_from_affine_expression() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(B, A + 2, 1);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(2*B - 2*C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(B, A + 2, 1) ***");

  return ok;
}

// Variable to be updated occurs in expression.
bool
self_referential_affine_image_changes_diagonal_period() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A - B %= 0) / 0);
  gr.add_congruence((A %= 0) / 3);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, A + B + 1);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(7*A + 3*B));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.affine_image(A, A + B + 1) ***");

  return ok;
}

// Denominator.
bool
rational_affine_image_of_fixed_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 3) / 0);
  gr.add_congruence((B %= 2) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, A + 1, 2);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(2*A + 2*B));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, A + 1, 2) ***");

  return ok;
}

// Invertible transformation with denominator, modulus and up-to-date
// congruences.
bool
rational_invertible_image_from_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 3) / 5);
  gr.add_congruence((B %= 2) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, A + 1, 3);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A + 6*B, 3));
  known_gr.add_grid_generator(grid_point(9*A + 6*B, 3));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, A + 1, 3) ***");

  return ok;
}

// Simple invertible transformation with denominator and modulus.
bool
rational_invertible_image_from_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(3*A + 2*B));
  gr.add_grid_generator(grid_point(8*A + 2*B));
  gr.add_grid_generator(grid_line(C));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, A + 1, 3);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A + 6*B, 3));
  known_gr.add_grid_generator(grid_point(9*A + 6*B, 3));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, A + 1, 3) ***");

  return ok;
}

// Simple invertible transformation with denominator and modulus
// Congruences are up-to-date and minimized.
bool
rational_invertible_image_from_minimized_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr = Grid(3);
  gr.add_congruence((A %= 3) / 5);
  gr.add_congruence((B %= 2) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, A + 1, 3);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A + 6*B, 3));
  known_gr.add_grid_generator(grid_point(9*A + 6*B, 3));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, A + 1, 3) ***");

  return ok;
}

// Invertible transformation which changes the modulus.
// Congruences are out-of-date.
bool
modulus_changing_image_from_generator_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(B));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, 3*A + 2*B + 4);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A));
  known_gr.add_grid_generator(grid_point(7*A));
  known_gr.add_grid_generator(grid_point(6*A + B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 3*A + 2*B + 4) ***");

  return ok;
}

// Invertible transformation which changes the modulus.
// Congruences are up-to-date.
bool
modulus_changing_image_from_congruence_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr = Grid(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, 3*A + 2*B + 4);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A));
  known_gr.add_grid_generator(grid_point(7*A));
  known_gr.add_grid_generator(grid_point(6*A + B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 3*A + 2*B + 4) ***");

  return ok;
}

// One dimension.
// Congruences are out-of-date.
bool
doubling_image_from_integer_generators() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, 2*A);

  Grid known_gr(1);
  known_gr.add_congruence((A %= 0) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 2*A) ***");

  return ok;
}

// One dimension.
// Congruences are up-to-date.
bool
doubling_image_from_integer_congruence() {
  Variable A(0);

  Grid gr = Grid(1);
  gr.add_congruence(A %= 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, 2*A);

  Grid known_gr(1);
  known_gr.add_congruence((A %= 0) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 2*A) ***");

  return ok;
}

// The first example described at anchor grid_affine_transformation in
// definitions.dox.
// Congruences are out-of-date.
bool
three_step_lattice_image_matches_documented_transformation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(3*A));
  gr.add_grid_generator(grid_point(3*B));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, 3*A + 2*B + 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(7*A + 3*B));
  known_gr.add_grid_generator(grid_point(10*A));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 3*A + 2*B + 1) ***");

  return ok;
}

// This example considers the case when the congruences are out-of-date.
bool
coordinate_copy_collapses_generator_lattice_to_diagonal() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(3*A));
  gr.add_grid_generator(grid_point(3*B));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, B);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(3*A + 3*B));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.affine_image(A, B) ***");

  return ok;
}

// This example is as described at anchor grid_affine_transformation
// in definitions.dox.
bool
coordinate_copy_collapses_congruence_lattice_to_diagonal() {
  Variable A(0);
  Variable B(1);

  Grid gr = Grid(2);
  gr.add_congruence((A %= 0) / 3);
  gr.add_congruence((B %= 0) / 3);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, B);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(3*A + 3*B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, B) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(overwrite_coordinate_absent_from_affine_expression);
  DO_TEST(self_referential_affine_image_changes_diagonal_period);
  DO_TEST(rational_affine_image_of_fixed_coordinates);
  DO_TEST(rational_invertible_image_from_congruences);
  DO_TEST(rational_invertible_image_from_generators);
  DO_TEST(rational_invertible_image_from_minimized_congruences);
  DO_TEST(modulus_changing_image_from_generator_lattice);
  DO_TEST(modulus_changing_image_from_congruence_lattice);
  DO_TEST(doubling_image_from_integer_generators);
  DO_TEST(doubling_image_from_integer_congruence);
  DO_TEST(three_step_lattice_image_matches_documented_transformation);
  DO_TEST(coordinate_copy_collapses_generator_lattice_to_diagonal);
  DO_TEST(coordinate_copy_collapses_congruence_lattice_to_diagonal);
END_MAIN
