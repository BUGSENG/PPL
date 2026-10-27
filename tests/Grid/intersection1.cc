/* Test Grid::intersection_assign().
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

// Simple grids, one dimensions.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
intersect_coprime_scalar_residues() {
  Variable A(0);

  Congruence_System cgs1;
  cgs1.insert((A %= 1) / 2);

  Congruence_System cgs2;
  cgs2.insert((A %= 0) / 3);

  Grid gr1(cgs1);
  print_congruences(gr1, "*** gr1 ***");
  Grid gr2(cgs2);
  print_congruences(gr2, "*** gr2 ***");

  gr1.intersection_assign(gr2);

  Congruence_System known_cgs;
  known_cgs.insert((A %= 3) / 6);

  Grid known_gr(known_cgs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr.intersection_assign(gr2) ***");

  return ok;
}

// Simple grids, many dimensions.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
intersect_independent_coordinate_periods() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs1;
  cgs1.insert((A + 0*C %= 0) / 2);

  Congruence_System cgs2;
  cgs2.insert((B + 0*C %= 0) / 2);

  Grid gr1(cgs1);
  print_congruences(gr1, "*** gr1 ***");
  Grid gr2(cgs2);
  print_congruences(gr2, "*** gr2 ***");

  gr1.intersection_assign(gr2);

  Congruence_System known_cgs;
  known_cgs.insert((A + 0*C %= 0) / 2);
  known_cgs.insert((B %= 0) / 2);

  Grid known_gr(known_cgs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr.intersection_assign(gr2) ***");

  return ok;
}

// First grid empty.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
empty_left_grid_annihilates_intersection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((B + 0*C %= 0) / 2);

  Grid gr1(3, EMPTY);
  print_congruences(gr1, "*** gr1 ***");
  Grid gr2(cgs);
  print_congruences(gr2, "*** gr2 ***");

  gr1.intersection_assign(gr2);

  Grid known_gr(3, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr.intersection_assign(gr2) ***");

  return ok;
}

// Second grid empty.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
empty_right_grid_annihilates_intersection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((B + 0*C %= 0) / 2);

  Grid gr1(cgs);
  print_congruences(gr1, "*** gr1 ***");
  Grid gr2(3, EMPTY);
  print_congruences(gr2, "*** gr2 ***");

  gr1.intersection_assign(gr2);

  Grid known_gr(3, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.intersection_assign(gr2) ***");

  return ok;
}

// First grid universe.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
universe_left_grid_is_intersection_identity() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((5*A + 3*B + C %= 7) / 9);

  Grid gr1(3, UNIVERSE);
  print_congruences(gr1, "*** gr1 ***");
  Grid gr2(cgs);
  print_congruences(gr2, "*** gr2 ***");

  gr1.intersection_assign(gr2);

  Congruence_System known_cgs;
  known_cgs.insert((5*A + 3*B + C %= 7) / 9);

  Grid known_gr(known_cgs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.intersection_assign(gr2) ***");

  return ok;
}

// Second grid universe.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
universe_right_grid_is_intersection_identity() {
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((2*B + 2*C %= 1) / 3);

  Grid gr1(cgs);
  print_congruences(gr1, "*** gr1 ***");
  Grid gr2(3, UNIVERSE);
  print_congruences(gr2, "*** gr2 ***");

  gr1.intersection_assign(gr2);

  Congruence_System known_cgs;
  known_cgs.insert((2*B + 2*C %= 1) / 3);

  Grid known_gr(known_cgs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.intersection_assign(gr2) ***");

  return ok;
}

// Zero dimension grids.

/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
intersect_zero_dimensional_congruence_grids() {
  Congruence_System cgs;
  Linear_Expression le;
  cgs.insert((le %= le) / 1);   // (0 %= 0) / 1

  Grid gr1(cgs);
  print_congruences(gr1, "*** gr1 ***");
  Grid gr2(0, UNIVERSE);
  print_congruences(gr2, "*** gr2 ***");

  gr1.intersection_assign(gr2);

  Grid known_gr(cgs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.intersection_assign(gr2) ***");

  return ok;
}

// Many dimensioned grids from generators.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
intersect_generator_defined_multidimensional_grids() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs1;
  gs1.insert(grid_point(A + C));
  gs1.insert(grid_line(C));

  Grid_Generator_System gs2;
  gs2.insert(grid_point(A));
  gs2.insert(grid_point(A + B));

  Grid gr1(gs1);
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(3, EMPTY);
  gr2.add_grid_generators(gs2);
  print_generators(gr2, "*** gr2 ***");

  gr1.intersection_assign(gr2);

  Congruence_System known_cgs;
  known_cgs.insert((C == 0) / 0);
  known_cgs.insert((A == 1) / 0);
  known_cgs.insert((B == 0) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.intersection_assign(gr2) ***");

  return ok;
}

// Space dimension exception.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
grid_intersection_rejects_dimension_mismatch() {
  Grid gr1(1, EMPTY);
  gr1.add_grid_generator(grid_point());

  Grid gr2(3);

  try {
    gr1.intersection_assign(gr2);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Both empty and both not in minimal form.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
intersection_discovers_both_grids_latently_empty() {
  Variable A(0);
  Grid gr1(1);
  gr1.add_congruence((A %= 1) / 2);
  gr1.add_congruence((A %= 0) / 2);

  Grid gr2(1);
  gr2.add_congruence((A %= 1) / 2);
  gr2.add_congruence((A %= 0) / 2);

  gr1.intersection_assign(gr2);
  bool ok = (gr1.is_empty());

  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// The two half-integral progressions meet at 9/2 with period 6.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
fractional_crt_intersection() {
  Variable A(0);

  Grid left(1);
  left.add_congruence((2*A %= 1) / 4);
  const Grid saved_left(left);
  Grid right(1);
  right.add_congruence((2*A %= 3) / 6);
  const Grid saved_right(right);

  Grid_Generator_System generators;
  generators.insert(grid_point(9*A, 2));
  generators.insert(parameter(6*A));
  const Grid expected(generators);

  left.intersection_assign(right);
  const bool right_preserved = right == saved_right;
  right.intersection_assign(saved_left);
  const bool ok = left == expected && right == expected
    && right_preserved && saved_right.OK() && saved_left.OK()
    && left.OK() && right.OK();
  print_congruences(left, "*** fractional CRT intersection ***");
  return ok;
}

// A half-integral residue combined with a shared integer period.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
relational_fractional_intersection() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid left(3);
  left.add_congruence((2*A %= 1) / 4);
  Grid right(3);
  right.add_constraint(2*A - 2*B == 1);
  right.add_congruence((B %= 0) / 6);
  const Grid saved_right(right);

  Grid expected(3, EMPTY);
  expected.add_grid_generator(grid_point(A, 2));
  expected.add_grid_generator(parameter(6*A + 6*B));
  expected.add_grid_generator(grid_line(C));

  left.intersection_assign(right);
  const bool ok = left == expected && right == saved_right
    && left.OK() && right.OK();
  print_generators(left, "*** relational fractional intersection ***");
  return ok;
}

// The odd and even values of 2*A cannot meet, even with a common relation.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
incompatible_fractional_intersection() {
  Variable A(0);
  Variable B(1);

  Grid left(2, EMPTY);
  left.add_grid_generator(grid_point(A + 5*B, 2));
  left.add_grid_generator(parameter(2*A + 2*B));
  Grid right(2);
  right.add_congruence((2*A %= 2) / 6);
  right.add_constraint(B - A == 2);
  const Grid saved_right(right);
  const bool inputs_nonempty = !left.is_empty() && !right.is_empty();

  left.intersection_assign(right);
  const Grid expected(2, EMPTY);
  const bool ok = inputs_nonempty && left == expected
    && right == saved_right && left.space_dimension() == 2
    && left.OK() && right.OK();
  print_congruences(left, "*** incompatible half-integral residues ***");
  return ok;
}

// Successive cuts restrict the same lattice index to multiples of 3 and 6.
/*! intersection1 behavior checks.
 * @verifies PPL-SPEC-001281
 */
bool
generator_congruence_intersection_history() {
  Variable A(0);
  Variable B(1);

  Grid actual(2, EMPTY);
  actual.add_grid_generator(grid_point(A + 3*B, 2));
  actual.add_grid_generator(parameter(3*A + 2*B));
  Grid first_cut(2);
  first_cut.add_congruence((2*B %= 3) / 12);
  const Grid saved_first_cut(first_cut);

  Grid first_expected(2, EMPTY);
  first_expected.add_grid_generator(grid_point(A + 3*B, 2));
  first_expected.add_grid_generator(parameter(9*A + 6*B));
  actual.intersection_assign(first_cut);
  const bool first_ok = actual == first_expected && actual.OK();
  const Grid copied_first(actual);

  Grid second_cut(2);
  second_cut.add_congruence((2*A %= 1) / 36);
  const Grid saved_second_cut(second_cut);
  Grid expected(2, EMPTY);
  expected.add_grid_generator(grid_point(A + 3*B, 2));
  expected.add_grid_generator(parameter(18*A + 12*B));
  actual.intersection_assign(second_cut);

  const bool ok = first_ok && actual == expected
    && copied_first == first_expected && first_cut == saved_first_cut
    && second_cut == saved_second_cut && actual.OK() && copied_first.OK();
  print_generators(actual, "*** successive generator/congruence cuts ***");
  return ok;
}
} // namespace

BEGIN_MAIN
  DO_TEST(intersect_coprime_scalar_residues);
  DO_TEST(intersect_independent_coordinate_periods);
  DO_TEST(empty_left_grid_annihilates_intersection);
  DO_TEST(empty_right_grid_annihilates_intersection);
  DO_TEST(universe_left_grid_is_intersection_identity);
  DO_TEST(universe_right_grid_is_intersection_identity);
  DO_TEST(intersect_zero_dimensional_congruence_grids);
  DO_TEST(intersect_generator_defined_multidimensional_grids);
  DO_TEST(grid_intersection_rejects_dimension_mismatch);
  DO_TEST(intersection_discovers_both_grids_latently_empty);
  DO_TEST(fractional_crt_intersection);
  DO_TEST(relational_fractional_intersection);
  DO_TEST(incompatible_fractional_intersection);
  DO_TEST(generator_congruence_intersection_history);
END_MAIN
