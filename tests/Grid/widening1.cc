/* Test Grid::congruence_widening_assign().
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

// Initially empty.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_ignores_empty_previous_grid() {
  Variable A(0);

  Grid gr1(2, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.congruence_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Empty after minimization.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_discovers_empty_previous_grid() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_constraint(A == 0);
  gr1.add_constraint(A == 1);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence(A %= 0);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.congruence_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Both empty.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_preserves_both_empty_grids() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_constraint(A == 0);
  gr1.add_constraint(A == 1);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1, EMPTY);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.congruence_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// An equality that becomes a congruence.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_drops_equality_that_became_periodic() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_constraint(A == 0);
  gr1.add_constraint(B == 1);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_constraint(A == 0);
  gr2.add_congruence(B %= 1);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.congruence_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Keep all congruences.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_preserves_stable_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_congruence((B %= 0) / 2);
  gr1.add_congruence(C %= 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(3);
  gr2.add_congruence((A %= 0) / 2);
  gr2.add_congruence(C %= 0);

  print_congruences(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.congruence_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Keep some congruences.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_keeps_only_stable_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_congruence((B %= 0) / 2);
  gr1.add_congruence(C %= 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(3);
  gr2.add_congruence(A %= 0);
  gr2.add_congruence((B %= 0) / 2);
  gr2.add_congruence(C %= 0);

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(3);
  known_gr.add_congruence((B %= 0) / 2);
  known_gr.add_congruence(C %= 0);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Already minimized.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_reuses_minimized_systems() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_congruence((B %= 0) / 2);
  gr1.add_congruence((C %= 0) / 3);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(3);
  gr2.add_congruence(A %= 0);
  gr2.add_congruence((B %= 0) / 2);
  gr2.add_congruence(C %= 0);

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(3);
  known_gr.add_congruence((B %= 0) / 2);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Both universe.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_preserves_universe_grids() {
  Grid gr1(5);
  Grid gr2(5);

  print_congruences(gr1, "*** gr1 ***");

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(5);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Widening when increasing to universe.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_can_reach_universe() {
  Variable A(0);

  Grid gr1(4);
  gr1.add_congruence((A %= 0) / 4);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(4);

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(4);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Tokens.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_consumes_postponement_token() {
  using namespace IO_Operators;

  Variable A(0);

  Grid gr1(2);
  gr1.add_congruence((A %= 0) / 4);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);

  print_congruences(gr2, "*** gr2 ***");

  unsigned int tokens = 4;

  Grid known_gr = gr2;

  gr2.congruence_widening_assign(gr1, &tokens);

  bool ok = ((gr2 == known_gr) && (tokens == 3));

  nout << "*** `tokens' should be 3 ***" << tokens << endl;

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1, &tokens) ***");

  return ok;
}

// Zero dimension.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_preserves_zero_dimensional_universe() {
  Grid gr1(0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(0);

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(0);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// First case of Example 8 in Section 6 of [BagnaraDHMZ05TR].
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_preserves_five_a_plus_b_integrality() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(5*A + B %= 0);
  gr1.add_congruence(22*A %= 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(5*A + B %= 0);
  gr2.add_congruence(44*A %= 0);

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(2);
  known_gr.add_congruence(5*A + B %= 0);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Second case in Example 8 in Section 6 of [BagnaraDHMZ05TR].
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_preserves_nine_a_plus_b_integrality() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(9*A + B %= 0);
  gr1.add_congruence(22*A %= 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(9*A + B %= 0);
  gr2.add_congruence(44*A %= 0);

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(2);
  known_gr.add_congruence(9*A + B %= 0);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// First case in Example 9 in Section 6 of [BagnaraDHMZ05TR].
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_keeps_shared_coordinate_parity() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_congruence((B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);
  gr2.add_congruence((A + B %= 0) / 2);

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(2);
  known_gr.add_congruence((A + B %= 0) / 2);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Second case in Example 9 in Section 6 of [BagnaraDHMZ05TR]
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_recognizes_equivalent_scaled_parity() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_congruence((B %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);
  gr2.add_congruence((3*A + B %= 0) / 2);

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(2);
  known_gr.add_congruence((A + B %= 0) / 2);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// Congruences and equalities.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_keeps_shared_difference_equality() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_congruence(Congruence(A - B == 0));

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);
  gr2.add_congruence(Congruence(A - B == 0));

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(2);
  known_gr.add_congruence(Congruence(A - B == 0));

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

// From generators.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_from_rational_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(C, 3));
  gr1.add_grid_generator(grid_point(C + A - 2*B, 3));

  print_generators(gr1, "*** gr1 ***");

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point(C, 3));
  gr2.add_grid_generator(grid_point(2*C + A - 2*B, 6));

  print_generators(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(C, 3));
  known_gr.add_grid_generator(grid_line(A - 2*B));

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}


// Space dimension exception.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_rejects_dimension_mismatch() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(C, 3));
  gr1.add_grid_generator(grid_point(C + A - 2*B, 3));

  print_generators(gr1, "*** gr1 ***");

  Grid gr2(4, EMPTY);
  gr2.add_grid_generator(grid_point(C, 3));
  gr2.add_grid_generator(grid_point(2*C + A - 2*B, 6));

  print_generators(gr2, "*** gr2 ***");

  try {
    gr2.congruence_widening_assign(gr1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Minimizing the first congruence system finds the empty grid.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_detects_empty_target_during_minimization() {
  Variable A(0);

  Grid gr1(3);
  gr1.add_constraint(A == 0);
  gr1.add_constraint(A == 1);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(3);
  gr2.add_constraint(A == 0);
  gr2.add_constraint(A == 1);

  print_congruences(gr2, "*** gr2 ***");

  gr2.congruence_widening_assign(gr1);

  Grid known_gr(3, EMPTY);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.congruence_widening_assign(gr1) ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001307
*/
Grid
stationary_lattice(bool generators, int a_period = 2, int b_period = 3) {
  const Variable A(0), B(1), C(2);
  if (generators) {
    Grid result(3, EMPTY);
    result.add_grid_generator(grid_point(A + 2*B + 5*C));
    result.add_grid_generator(parameter(a_period*A));
    result.add_grid_generator(parameter(b_period*B));
    return result;
  }
  Grid result(3);
  result.add_congruence((A %= 1) / a_period);
  result.add_congruence((B %= 2) / b_period);
  result.add_constraint(C == 5);
  return result;
}

/*!
  @verifies PPL-SPEC-001307
*/
Grid
stationary_plane(bool keep_a, bool keep_b) {
  const Variable A(0), B(1), C(2);
  Grid result(3);
  result.add_constraint(C == 5);
  if (keep_a)
    result.add_congruence((A %= 1) / 2);
  if (keep_b)
    result.add_congruence((B %= 2) / 3);
  return result;
}

// All of the current congruences survive when the only growth is that one
// previously periodic coordinate becomes free. C==5 and the other period
// stay identical; no widening token should be consumed.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_keeps_stationary_pivots_when_another_coordinate_is_free() {
  for (bool keep_a : {false, true})
    for (bool old_generators : {false, true}) {
      Grid current = stationary_plane(keep_a, !keep_a);
      const Grid old = stationary_lattice(old_generators);
      const Grid expected = stationary_plane(keep_a, !keep_a);
      unsigned tokens = 7;
      current.congruence_widening_assign(old, &tokens);
      if (current != expected || old != stationary_lattice(false)
          || tokens != 7 || !current.contains(old)
          || !current.OK() || !old.OK())
        return false;
    }
  return true;
}

// With the same affine hull, freeing every periodic coordinate retains just
// C==5. This checks the all-selected result even if no proper congruence is
// left in the receiver.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_keeps_a_stationary_affine_hull_without_periods() {
  for (bool old_generators : {false, true}) {
    Grid current = stationary_plane(false, false);
    const Grid old = stationary_lattice(old_generators);
    const Grid expected = stationary_plane(false, false);
    current.congruence_widening_assign(old);
    if (current != expected || old != stationary_lattice(false)
        || !current.contains(old) || !current.OK() || !old.OK())
      return false;
  }
  return true;
}

// A period shrink from 4 to 2 (respectively 9 to 3) retains the affine hull
// but is not stable. Tokens delay precisely this extrapolation; once they
// are gone both changing periods are removed. Further stationary calls do
// not consume a newly supplied token.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_tokens_delay_period_loss_and_then_remain_stationary() {
  for (unsigned initial : {0U, 1U, 2U}) {
    Grid current = stationary_lattice(false);
    const Grid old = stationary_lattice(true, 4, 9);
    unsigned tokens = initial;
    for (unsigned iteration = 0; iteration < initial + 2; ++iteration) {
      const unsigned before = tokens;
      current.congruence_widening_assign(old, &tokens);
      const Grid expected = before != 0 ? stationary_lattice(false)
                                      : stationary_plane(false, false);
      if (current != expected || old != stationary_lattice(false, 4, 9)
          || tokens != (before != 0 ? before - 1 : 0)
          || !current.contains(old) || !current.OK() || !old.OK())
        return false;
    }
    tokens = 5;
    current.congruence_widening_assign(old, &tokens);
    if (current != stationary_plane(false, false) || tokens != 5)
      return false;
  }
  return true;
}

// One stable diagonal period remains while a different one changes; the
// widening is sensitive to lattice pivots rather than just affine rank.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_retains_the_independent_unchanged_period() {
  for (bool keep_a : {false, true})
    for (bool current_generators : {false, true}) {
      Grid current = stationary_lattice(current_generators);
      const Grid old = stationary_lattice(!current_generators,
                                         keep_a ? 2 : 4,
                                         keep_a ? 9 : 3);
      const Grid expected = stationary_plane(keep_a, !keep_a);
      current.congruence_widening_assign(old);
      if (current != expected
          || old != stationary_lattice(false, keep_a ? 2 : 4,
                                              keep_a ? 9 : 3)
          || !current.contains(old) || !current.OK() || !old.OK())
        return false;
    }
  return true;
}

// Self-aliasing is valid for this widening. The receiver's equivalent
// congruence/generator caches must not cause loss of periods or tokens.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_self_alias_is_stationary_after_representation_queries() {
  for (bool generators : {false, true}) {
    Grid current = stationary_lattice(generators);
    (void) current.minimized_congruences();
    (void) current.minimized_grid_generators();
    const Grid expected = stationary_lattice(false);
    unsigned tokens = 3;
    current.congruence_widening_assign(current, &tokens);
    if (current != expected || tokens != 3 || !current.OK())
      return false;
  }
  return true;
}

// Equal grids must be stationary for the widening, including when their
// caches originated in different public representations.
/*! widening1 behavior checks.
 * @verifies PPL-SPEC-001307
 */
bool
congruence_widening_is_stationary_across_equivalent_public_representations() {
  for (bool current_generators : {false, true})
    for (bool old_generators : {false, true}) {
      Grid current = stationary_lattice(current_generators);
      const Grid old = stationary_lattice(old_generators);
      unsigned tokens = 4;
      current.congruence_widening_assign(old, &tokens);
      const Grid expected = stationary_lattice(false);
      if (current != expected || old != expected || tokens != 4
          || !current.OK() || !old.OK())
        return false;
    }
  return true;
}


} // namespace


BEGIN_MAIN
  DO_TEST(congruence_widening_ignores_empty_previous_grid);
  DO_TEST(congruence_widening_discovers_empty_previous_grid);
  DO_TEST(congruence_widening_preserves_both_empty_grids);
  DO_TEST(congruence_widening_drops_equality_that_became_periodic);
  DO_TEST(congruence_widening_preserves_stable_congruences);
  DO_TEST(congruence_widening_keeps_only_stable_congruences);
  DO_TEST(congruence_widening_reuses_minimized_systems);
  DO_TEST(congruence_widening_preserves_universe_grids);
  DO_TEST(congruence_widening_can_reach_universe);
  DO_TEST(congruence_widening_consumes_postponement_token);
  DO_TEST(congruence_widening_preserves_zero_dimensional_universe);
  DO_TEST(congruence_widening_preserves_five_a_plus_b_integrality);
  DO_TEST(congruence_widening_preserves_nine_a_plus_b_integrality);
  DO_TEST(congruence_widening_keeps_shared_coordinate_parity);
  DO_TEST(congruence_widening_recognizes_equivalent_scaled_parity);
  DO_TEST(congruence_widening_keeps_shared_difference_equality);
  DO_TEST(congruence_widening_from_rational_generators);
  DO_TEST(congruence_widening_rejects_dimension_mismatch);
  DO_TEST(congruence_widening_detects_empty_target_during_minimization);
  DO_TEST(congruence_widening_keeps_stationary_pivots_when_another_coordinate_is_free);
  DO_TEST(congruence_widening_keeps_a_stationary_affine_hull_without_periods);
  DO_TEST(congruence_widening_tokens_delay_period_loss_and_then_remain_stationary);
  DO_TEST(congruence_widening_retains_the_independent_unchanged_period);
  DO_TEST(congruence_widening_self_alias_is_stationary_after_representation_queries);
  DO_TEST(congruence_widening_is_stationary_across_equivalent_public_representations);
END_MAIN
