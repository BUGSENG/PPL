/* Test Grid::time_elapse_assign().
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

// Zero dimension.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
zero_dimensional_time_elapse_preserves_universe() {
  Grid gr1(0);
  print_generators(gr1, "*** gr1 ***");
  Grid gr2(0);
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(0);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Zero dimension, second grid empty.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
zero_dimensional_empty_rate_makes_time_elapse_empty() {
  Grid gr1(0);
  print_generators(gr1, "*** gr1 ***");
  Grid gr2(0, EMPTY);
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(0, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// First grid empty.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
empty_start_grid_has_empty_time_elapse() {
  Variable A(0);

  Grid gr1(4, EMPTY);
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(4);
  gr2.add_congruence(A %= 3);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(4, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Second grid empty.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
empty_rate_grid_has_empty_time_elapse() {
  Variable A(0);

  Grid gr1(4);
  gr1.add_congruence(A %= 3);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(4, EMPTY);
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(4, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Second grid a single point at the origin.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
zero_rate_point_preserves_start_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A + 2*B %= 0);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2, EMPTY);
  gr2.add_grid_generator(grid_point());
  print_generators(gr2, "*** gr2 ***");

  Grid known_gr(gr1);

  gr1.time_elapse_assign(gr2);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}


// One dimension grids of equalities.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
scalar_point_time_elapse_generates_integral_period() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_constraint(A == 2);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_constraint(A == 1);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(1);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// One dimension grids with congruences.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
scalar_periodic_rate_changes_reachable_residue() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_constraint(A == 2);
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence((A %= 0) / 3);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(1);
  known_gr.add_congruence((A %= 2) / 3);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Multi-dimension grids.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
multidimensional_time_elapse_combines_difference_periods() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A - B %= 1) / 6);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((A %= 0) / 2);
  gr2.add_constraint(B == 0);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(2);
  known_gr.add_congruence((A - B %= 1) / 2);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Multi-dimension grids with denominators, in timeelapse2.

// Multi-dimension grids from generators in sub-optimal form.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
time_elapse_handles_unminimized_generator_systems() {
  Variable A(0);
  Variable D(3);

  Grid gr1(4, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(grid_point(2*A));
  gr1.add_grid_generator(grid_point(4*A));
  gr1.add_grid_generator(grid_point(D));
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(4, EMPTY);
  gr2.add_grid_generator(grid_point(A));
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(4, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(D));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// A grid of a single point, where the position of the second grid
// causes the result to be more dense than the second grid.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
shifted_rate_point_densifies_scalar_period() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_constraint(A == 2);
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence((A %= 1) / 3);
  print_congruences(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(1);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

// Space dimension exception.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
time_elapse_rejects_dimension_mismatch() {
  Grid gr1(1, EMPTY);
  gr1.add_grid_generator(grid_point());
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(19, EMPTY);
  print_generators(gr2, "*** gr2 ***");

  try {
    gr1.time_elapse_assign(gr2);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Multi-dimension grids with denominators.
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
rational_time_elapse_preserves_generator_divisors() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(grid_point(A + 2*B - 3*C, 3));
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point(3*A - B + 4*C, 7));
  print_generators(gr2, "*** gr2 ***");

  gr1.time_elapse_assign(gr2);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A + 2*B - 3*C, 3));
  known_gr.add_grid_generator(grid_point(3*A - B + 4*C, 7));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.time_elapse_assign(gr2) ***");

  return ok;
}

/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool
lazy_time_elapse_operands() {
  const Variable A(0), B(1);
  const Grid empty(2, EMPTY);
  bool ok = true;
  for (unsigned int operand = 0; operand != 2; ++operand) {
    Grid pending(2);
    pending.add_congruence((A %= 0) / 2);
    pending.add_congruence((A %= 1) / 2);
    Grid point_grid(2, EMPTY);
    point_grid.add_grid_generator(grid_point(A + B));
    Grid receiver(operand == 0 ? pending : point_grid);
    const Grid donor(operand == 0 ? point_grid : pending);
    const Grid saved_donor(donor);
    // Keep the contradiction pending until the operation under test.
    receiver.time_elapse_assign(donor);
    const Grid expected_donor(operand == 0 ? point_grid : empty);
    const bool geometry = receiver == empty;
    const bool preserved = donor == expected_donor && donor == saved_donor;
    const bool invariants = receiver.space_dimension() == 2 && receiver.OK()
      && donor.space_dimension() == 2 && donor.OK();
    nout << "lazy grid time elapse: empty-operand=" << operand
         << " geometry=" << geometry << " preserved=" << preserved
         << " invariants=" << invariants << '\n';
    ok = geometry && preserved && invariants && ok;
  }

  Grid receiver(2);
  receiver.add_constraint(2*A == 1);
  receiver.add_constraint(3*B == 1);
  const Grid input(receiver);
  Grid pending_donor(2);
  pending_donor.add_constraint(3*A == 1);
  pending_donor.add_constraint(2*B == -1);
  const Grid donor(pending_donor);
  const Grid saved_donor(donor);
  // For singleton grids p and q, the exact result is p+Z*q.
  Grid expected(2, EMPTY);
  expected.add_grid_generator(grid_point(3*A + 2*B, 6));
  expected.add_grid_generator(parameter(2*A - 3*B, 6));
  receiver.time_elapse_assign(donor);
  Grid expected_input(2, EMPTY);
  expected_input.add_grid_generator(grid_point(3*A + 2*B, 6));
  Grid expected_donor(2, EMPTY);
  expected_donor.add_grid_generator(grid_point(2*A - 3*B, 6));
  const bool geometry = receiver == expected;
  const bool preserved = input == expected_input
    && donor == expected_donor && donor == saved_donor;
  const bool invariants = receiver.space_dimension() == 2 && receiver.OK()
    && donor.space_dimension() == 2 && donor.OK();
  nout << "lazy grid time elapse: fractional-points geometry=" << geometry
       << " preserved=" << preserved << " invariants=" << invariants << '\n';
  return geometry && preserved && invariants && ok;
}

} // namespace


namespace {
/*!
  @verifies PPL-SPEC-001303
*/
Grid rational_time_initial_frame(bool generators) {
  const Variable A(0),B(1),C(2);
  if (generators) {
    Grid_Generator_System rows(dimension_type(3));
    rows.insert(grid_point(3*A+2*B,6));rows.insert(parameter(-2*A,3));
    rows.insert(grid_line(C));return Grid(rows);
  }
  Grid result(3);result.add_congruence((6*A%=3)/4);
  result.add_constraint(3*B==1);return result;
}
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool rational_velocity_steps_preserve_the_independently_eliminated_residue_system() {
  const Variable A(0),B(1),C(2);
  for (bool generators : {false,true}) for (int sign : {-1,1}) {
    Grid input=rational_time_initial_frame(generators);
    Grid_Generator_System rates(dimension_type(3));
    rates.insert(grid_point(sign*(A+3*B),6));const Grid velocity(rates);
    input.time_elapse_assign(velocity);
    // A=1/2+2*n/3+mu/6, B=1/3+mu/2; eliminate integer n,mu.
    Grid expected(3);expected.add_congruence((6*B%=2)/3);
    expected.add_congruence((18*A-6*B%=7)/12);
    if (input!=expected || velocity!=Grid(rates) || !input.OK())return false;
  }
  return true;
}
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool affine_velocity_families_have_the_independently_derived_least_grid_closure() {
  const Variable A(0),B(1),C(2);
  for (bool continuous : {false,true}) {
    Grid_Generator_System initial;initial.insert(grid_point(2*C));Grid input(initial);
    Grid_Generator_System rates(dimension_type(3));rates.insert(grid_point(A));
    if (continuous)rates.insert(grid_line(B));else rates.insert(parameter(B));
    const Grid velocity(rates);input.time_elapse_assign(velocity);
    Grid expected(3);expected.add_congruence((A%=0)/1);expected.add_constraint(C==2);
    if (!continuous)expected.add_congruence((B%=0)/1);
    // Raw integer-time points are (mu,mu*z,2), whose least grid contains
    // (0,1,2): differences of the mu=1 points force the B direction.
    if (input!=expected || !input.OK() || velocity!=Grid(rates)
        || input.relation_with(grid_point(B+2*C))!=Poly_Gen_Relation::subsumes())return false;
  }
  return true;
}
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool origin_and_universe_velocities_have_literal_identity_and_universe_effects() {
  for (bool generators : {false,true}) {
    Grid input=rational_time_initial_frame(generators);
    const Grid expected=rational_time_initial_frame(false);
    Grid_Generator_System zero_rows(dimension_type(3));zero_rows.insert(grid_point());
    const Grid zero(zero_rows);input.time_elapse_assign(zero);
    if (input!=expected || !input.OK())return false;
    const Grid universe(3);input.time_elapse_assign(universe);
    if (input!=Grid(3) || !input.OK())return false;
  }
  return true;
}
/*! timeelapse1 behavior checks.
 * @verifies PPL-SPEC-001303
 */
bool grid_time_elapse_degenerate_products_and_dimension_recovery_preserve_literal_sets() {
  for (Degenerate_Element left : {EMPTY,UNIVERSE}) for (Degenerate_Element right : {EMPTY,UNIVERSE}) {
    Grid input(0,left);const Grid velocity(0,right);input.time_elapse_assign(velocity);
    if (input!=Grid(0,left==EMPTY || right==EMPTY ? EMPTY : UNIVERSE))return false;
  }
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    Grid input(dim,kind);const Grid before(input),wrong(dim+1,EMPTY);
    bool caught=false;try { input.time_elapse_assign(wrong); }
    catch (const std::invalid_argument&) { caught=true; }
    if (!caught || input!=before || !input.OK())return false;
    Grid_Generator_System zero_rows{dim};zero_rows.insert(grid_point());
    const Grid zero(zero_rows);input.time_elapse_assign(zero);if (input!=before)return false;
    input.time_elapse_assign(Grid(dim,EMPTY));if (!input.is_empty())return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_time_elapse_preserves_universe);
  DO_TEST(zero_dimensional_empty_rate_makes_time_elapse_empty);
  DO_TEST(empty_start_grid_has_empty_time_elapse);
  DO_TEST(empty_rate_grid_has_empty_time_elapse);
  DO_TEST(zero_rate_point_preserves_start_grid);
  DO_TEST(scalar_point_time_elapse_generates_integral_period);
  DO_TEST(scalar_periodic_rate_changes_reachable_residue);
  DO_TEST(multidimensional_time_elapse_combines_difference_periods);
  DO_TEST(time_elapse_handles_unminimized_generator_systems);
  DO_TEST(shifted_rate_point_densifies_scalar_period);
  DO_TEST(time_elapse_rejects_dimension_mismatch);
  DO_TEST_F8(rational_time_elapse_preserves_generator_divisors);
  DO_TEST(lazy_time_elapse_operands);
  DO_TEST(rational_velocity_steps_preserve_the_independently_eliminated_residue_system);
  DO_TEST(affine_velocity_families_have_the_independently_derived_least_grid_closure);
  DO_TEST(origin_and_universe_velocities_have_literal_identity_and_universe_effects);
  DO_TEST(grid_time_elapse_degenerate_products_and_dimension_recovery_preserve_literal_sets);
END_MAIN
