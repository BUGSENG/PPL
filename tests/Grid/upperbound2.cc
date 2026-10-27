/* Test Grid::upper_bound_assign().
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

/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
join_distinct_parallel_point_lattices() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs1;
  gs1.insert(grid_point(A + 0*C));

  Grid_Generator_System gs2;
  gs2.insert(grid_point(2*A + 0*C));

  Grid gr1(gs1);
  print_generators(gr1, "*** gr1 ***");
  Grid gr2(gs2);
  print_generators(gr2, "*** gr2 ***");

  gr1.upper_bound_assign(gr2);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(A + 0*C));
  known_gs.insert(grid_point(2*A));

  Grid known_gr(known_gs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign(gr2) ***");

  return ok;
}

// upper_bound_assign and upper_bound_assign_if_exact - Two empty grids.
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
exact_join_of_empty_grids_is_empty() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(4, EMPTY);
  print_generators(gr1, "*** gr1 ***");
  Grid gr2(4, EMPTY);
  print_generators(gr2, "*** gr2 ***");

  Grid known_gr(4, EMPTY);

  bool ok = (gr1.upper_bound_assign_if_exact(gr2));

  if (ok)
    ok &= (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign_if_exact(gr2) ***");

  return ok;
}

// upper_bound_assign_if_exact - First grid empty.
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
exact_join_with_empty_left_grid_returns_right() {
  Variable A(0);

  Grid gr1(4, EMPTY);
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(4, EMPTY);
  gr2.add_grid_generator(grid_point(2*A));
  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  bool ok = (gr1.upper_bound_assign_if_exact(gr2));

  if (ok)
    ok &= (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign_if_exact(gr2) ***");

  return ok;
}

// upper_bound_assign_if_exact - Second grid empty.
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
exact_join_with_empty_right_grid_is_identity() {
  Variable B(1);

  Grid gr1(4, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(grid_line(B));
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(4, EMPTY);
  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr1;

  bool ok = (gr1.upper_bound_assign_if_exact(gr2));

  if (ok)
    ok &= (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign_if_exact(gr2) ***");

  return ok;
}

// upper_bound_assign_if_exact - Zero dimension universes.
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
zero_dimensional_universe_join_is_exact() {
  Grid gr1(0);
  print_generators(gr1, "*** gr1 ***");
  Grid gr2(0);
  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr1;

  bool ok = (gr1.upper_bound_assign_if_exact(gr2));

  if (ok)
    ok &= (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign_if_exact(gr2) ***");

  return ok;
}

// upper_bound_assign_if_exact - First included in second.
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
exact_join_returns_containing_right_grid() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_congruence((A %= 0) / 2);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence(A %= 0);
  print_congruences(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  bool ok = (gr1.upper_bound_assign_if_exact(gr2));

  if (ok)
    ok &= (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign_if_exact(gr2) ***");

  return ok;
}

// upper_bound_assign_if_exact - Second included in first.
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
exact_join_preserves_containing_left_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A - B %= 0);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_constraint(A - B == 0);
  print_congruences(gr2, "*** gr2 ***");

  Grid known_gr = gr1;

  bool ok = (gr1.upper_bound_assign_if_exact(gr2));

  if (ok)
    ok &= (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign_if_exact(gr2) ***");

  return ok;
}

// upper_bound_assign_if_exact - Exact join.
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
complementary_parity_grids_have_exact_join() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_congruence((B %= 0) / 2);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((A %= 1) / 2);
  gr2.add_congruence((B %= 1) / 2);
  print_congruences(gr2, "*** gr2 ***");

  Grid known_gr(2);
  known_gr.add_congruence((A - B %= 0) / 2);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr1.upper_bound_assign_if_exact(gr2));

  if (ok)
    ok &= (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign_if_exact(gr2) ***");

  return ok;
}

// upper_bound_assign_if_exact - Two points (join adds more points).
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
two_distinct_rational_points_have_inexact_grid_join() {
  Variable A(0);

  Grid_Generator_System gs1;
  gs1.insert(grid_point(A));

  Grid_Generator_System gs2;
  gs2.insert(grid_point(3*A, 5));

  Grid gr1(gs1);
  print_generators(gr1, "*** gr1 ***");
  Grid gr2(gs2);
  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr1;

  bool ok = (!gr1.upper_bound_assign_if_exact(gr2));

  if (ok)
    ok &= (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign_if_exact(gr2) ***");

  return ok;
}

// upper_bound_assign_if_exact - Space dimension exception.
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
exact_grid_join_rejects_dimension_mismatch() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(B + 0*C));

  Grid gr1(gs);

  Grid gr2(4);
  gr2.add_constraint(A == 0);
  gr2.add_constraint(B == 0);
  gr2.add_constraint(C == 0);

  try {
    gr1.upper_bound_assign_if_exact(gr2);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// upper_bound_assign - Divisor normalization.
/*! upperbound2 behavior checks.
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 */
bool
join_normalizes_divisors_across_generator_systems() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs1;
  gs1.insert(grid_point(0*C));
  gs1.insert(grid_line(A));
  gs1.insert(grid_line(B));

  Grid gr1(gs1);
  print_generators(gr1, "*** gr1 ***");

  Grid_Generator_System gs2;
  gs2.insert(grid_point());
  gs2.insert(grid_point(C, 3));

  Grid gr2(gs2);
  print_generators(gr2, "*** gr2 ***");

  gr1.upper_bound_assign(gr2);

  Congruence_System known_cgs;
  known_cgs.insert((3*C %= 0) / 1);

  Grid known_gr(known_cgs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.upper_bound_assign(gr2) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(join_distinct_parallel_point_lattices);
  DO_TEST(exact_join_of_empty_grids_is_empty);
  DO_TEST(exact_join_with_empty_left_grid_returns_right);
  DO_TEST(exact_join_with_empty_right_grid_is_identity);
  DO_TEST(zero_dimensional_universe_join_is_exact);
  DO_TEST(exact_join_returns_containing_right_grid);
  DO_TEST(exact_join_preserves_containing_left_grid);
  DO_TEST(complementary_parity_grids_have_exact_join);
  DO_TEST(two_distinct_rational_points_have_inexact_grid_join);
  DO_TEST(exact_grid_join_rejects_dimension_mismatch);
  DO_TEST(join_normalizes_divisors_across_generator_systems);
END_MAIN
