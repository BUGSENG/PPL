/* Test Grid::expand_space_dimension().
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

// Universe.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
expanding_universe_preserves_universe() {
  Variable A(0);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");

  gr.expand_space_dimension(A, 1);

  Grid known_gr(4);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.expand_space_dimension(A, 1) ***");

  return ok;
}

// Empty.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
expanding_empty_grid_preserves_emptiness() {
  Variable B(1);

  Grid gr(3, EMPTY);
  print_congruences(gr, "*** gr ***");

  gr.expand_space_dimension(B, 1);

  Grid known_gr(4, EMPTY);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.expand_space_dimension(B, 1) ***");

  return ok;
}

// Trivial expansion.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
zero_expansion_preserves_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(A + B %= 2);

  gr.expand_space_dimension(A, 0);

  Grid known_gr(2);
  known_gr.add_congruence(A %= 0);
  known_gr.add_congruence(A + B %= 2);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.expand_space_dimension(A, 0) ***");

  return ok;
}

// From generators, expanding one dimension.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
expand_coordinate_from_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(A + 2*B));
  gr.add_grid_generator(grid_point());
  print_generators(gr, "*** gr ***");

  gr.expand_space_dimension(A, 1);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(A + 2*B));
  known_gr.add_grid_generator(grid_point(C));

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.expand_space_dimension(A, 1) ***");

  return ok;
}

// From congruences, expanding one dimension.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
expand_periodic_coordinate_from_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(2);
  gr.add_congruence((A + B %= 2) / 7);
  print_generators(gr, "***  ***");

  gr.expand_space_dimension(A, 1);

  Grid known_gr(3);
  known_gr.add_congruence((A + B     %= 2) / 7);
  known_gr.add_congruence((    B + C %= 2) / 7);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.expand_space_dimension(A, 1) ***");

  return ok;
}

// From congruences, expanding two dimensions.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
expand_periodic_coordinate_into_two_copies() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr(2);
  gr.add_congruence((A + 2*B %= 3) / 5);
  print_generators(gr, "***  ***");

  gr.expand_space_dimension(B, 2);

  Grid known_gr(4);
  known_gr.add_congruence((A + 2*B             %= 3) / 5);
  known_gr.add_congruence((A       + 2*C       %= 3) / 5);
  known_gr.add_congruence((A             + 2*D %= 3) / 5);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.expand_space_dimension(B, 2) ***");

  return ok;
}

// From congruences, with an equality.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
coordinate_expansion_preserves_unrelated_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Grid gr(3);
  gr.add_constraint(2*C == 1);
  gr.add_congruence(A - B %= 0);

  gr.expand_space_dimension(A, 1);
  gr.expand_space_dimension(C, 1);

  Grid known_gr(5);
  known_gr.add_constraint(2*C == 1);
  known_gr.add_constraint(2*E == 1);
  known_gr.add_congruence(A - B         %= 0);
  known_gr.add_congruence(  - B + D     %= 0);

  bool ok = (gr == known_gr);
  print_congruences(gr, "*** gr.expand_space_dimension(...) ***");

  return ok;
}

// Variable of higher space dimension than grid.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
expansion_rejects_out_of_range_variable() {
  Variable B(1);

  Grid gr(1, EMPTY);

  try {
    gr.expand_space_dimension(B, 3);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Add more dimensions than are available.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
expansion_rejects_dimension_capacity_overflow() {
  Variable B(1);

  Grid gr(10, EMPTY);

  try {
    gr.expand_space_dimension(B, Grid::max_space_dimension());
  }
  catch (const std::length_error& e) {
    nout << "length_error: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// With no other coordinates, the two copies choose their residues independently.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
independent_fractional_expansion() {
  Variable A(0);
  Variable B(1);

  Grid actual(1);
  actual.add_congruence((2*A %= 1) / 4);
  Grid expected(2, EMPTY);
  expected.add_grid_generator(grid_point(A + B, 2));
  expected.add_grid_generator(parameter(2*A));
  expected.add_grid_generator(parameter(2*B));
  actual.expand_space_dimension(A, 1);

  const bool ok = actual == expected && actual.space_dimension() == 2
    && actual.OK();
  print_generators(actual, "*** independent half-integral replicas ***");
  return ok;
}

// A shared rational context fixes both replicas to the same affine value.
/*! expandspacedim1 behavior checks.
 * @verifies PPL-SPEC-001301
 */
bool
shared_context_fractional_expansion() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid actual(2);
  actual.add_congruence((3*B %= 1) / 6);
  actual.add_constraint(2*A - 4*B == 1);
  Grid expected(3, EMPTY);
  expected.add_grid_generator(grid_point(7*A + 2*B + 7*C, 6));
  expected.add_grid_generator(parameter(4*A + 2*B + 4*C));
  actual.expand_space_dimension(A, 1);

  const bool ok = actual == expected && actual.space_dimension() == 3
    && actual.OK();
  print_generators(actual, "*** rational shared-context replicas ***");
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(expanding_universe_preserves_universe);
  DO_TEST(expanding_empty_grid_preserves_emptiness);
  DO_TEST(zero_expansion_preserves_grid);
  DO_TEST(expand_coordinate_from_generators);
  DO_TEST(expand_periodic_coordinate_from_congruences);
  DO_TEST(expand_periodic_coordinate_into_two_copies);
  DO_TEST(coordinate_expansion_preserves_unrelated_equality);
  DO_TEST(expansion_rejects_out_of_range_variable);
  DO_TEST(expansion_rejects_dimension_capacity_overflow);
  DO_TEST(independent_fractional_expansion);
  DO_TEST(shared_context_fractional_expansion);
END_MAIN
