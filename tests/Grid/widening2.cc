/* Test Grid::generator_widening_assign().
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
#include <sstream>
#include <initializer_list>

namespace {

// Initially empty.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_ignores_empty_previous_grid() {
  Variable A(0);

  Grid gr1(2, EMPTY);

  print_generators(gr1, "*** gr1 ***");

  Grid gr2(2, EMPTY);
  gr2.add_grid_generator(grid_point());
  gr2.add_grid_generator(grid_point(A));

  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.generator_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2.generator_widening_assign(gr1) ***");

  return ok;
}

// Initially non-empty changing to the universe.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_promotes_growing_scalar_grid_to_universe() {
  Variable A(0);

  Grid gr1(1, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(parameter(A));

  print_generators(gr1, "*** gr1 ***");

  Grid gr2(1);

  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.generator_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2.generator_widening_assign(gr1) ***");

  return ok;
}

// Both empty.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_preserves_both_empty_grids() {
  Variable A(0);

  Grid gr1(1, EMPTY);

  print_generators(gr1, "*** gr1 ***");

  Grid gr2(1, EMPTY);

  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.generator_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2.generator_widening_assign(gr1) ***");

  return ok;
}

// An extra affine dimension as a parameter.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_handles_new_parameter_dimension() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2, EMPTY);
  gr1.add_grid_generator(grid_point(B));
  gr1.add_grid_generator(parameter(A));

  print_generators(gr1, "*** gr1 ***");

  Grid gr2(2, EMPTY);
  gr2.add_grid_generator(grid_point(B));
  gr2.add_grid_generator(parameter(A));
  gr2.add_grid_generator(parameter(A + B));

  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.generator_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2.generator_widening_assign(gr1) ***");

  return ok;
}

// Widening does not change the grid.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_preserves_stable_generator_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(A, 2));
  gr1.add_grid_generator(grid_point(B, 2));
  gr1.add_grid_generator(grid_point(C));

  print_generators(gr1, "*** gr1 ***");

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point(A, 2));
  gr2.add_grid_generator(grid_point(B, 2));
  gr2.add_grid_generator(grid_point(C));
  gr2.add_grid_generator(grid_point(4*C + A, 4));

  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  gr2.generator_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2.generator_widening_assign(gr1) ***");

  return ok;
}

// Widening adds a line.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_promotes_unstable_parameter_to_line() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(A, 2));
  gr1.add_grid_generator(parameter(B));
  gr1.add_grid_generator(parameter(C));

  print_generators(gr1, "*** gr1 ***");

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point(A, 2));
  gr2.add_grid_generator(parameter(B, 2));
  gr2.add_grid_generator(parameter(C, 2));

  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr2;
  known_gr.add_grid_generator(grid_line(B));
  known_gr.add_grid_generator(grid_line(C));

  gr2.generator_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_generators(gr2, "*** gr2.generator_widening_assign(gr1) ***");

  return ok;
}

// The next two tests are based on an example in [BagnaraDHMZ06a].
// Widening should only be applied where the grid to be widened is in
// strong minimal form.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_uses_strongly_minimized_representation() {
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

  Grid known_gr(2);
  known_gr.add_congruence((A - B %= 0) / 2);

  gr2.generator_widening_assign(gr1);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.generator_widening_assign(gr1) ***");

  return ok;
}

// This uses the same grids as before but with the given representation
// not in strong minimal form.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_normalizes_equivalent_nonminimal_representation() {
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

  gr2.generator_widening_assign(gr1);

  Grid known_gr(2);
  known_gr.add_congruence((A - B %= 0) / 2);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.widening_assign(gr1) ***");

  return ok;
}

// Token used.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_consumes_needed_postponement_token() {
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

  gr2.generator_widening_assign(gr1, &tokens);

  bool ok = ((gr2 == known_gr) && (tokens == 3));

  nout << "*** `tokens' (which should be 3), are = *** " << tokens << endl;

  print_congruences(gr2, "*** gr2.widening_assign(gr1, &tokens) ***");

  return ok;
}

// Token not used.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_preserves_unused_postponement_token() {
  //  using namespace IO_Operators;

  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A %= 0) / 4);
  gr1.add_congruence((B %= 0) / 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);
  gr2.add_congruence(B %= 0);

  print_congruences(gr2, "*** gr2 ***");

  unsigned int tokens = 4;

  Grid known_gr = gr2;

  gr2.generator_widening_assign(gr1, &tokens);

  bool ok = ((gr2 == known_gr) && (tokens == 4));

  nout << "*** `tokens' (which should be 4), are = *** " << tokens << endl;

  print_congruences(gr2, "*** gr2.widening_assign(gr1, &tokens) ***");

  return ok;
}

// Zero dimension.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_preserves_zero_dimensional_universe() {
  Grid gr1(0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(0);

  print_congruences(gr2, "*** gr2 ***");

  gr2.generator_widening_assign(gr1);

  Grid known_gr(0);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.widening_assign(gr1) ***");

  return ok;
}

// First case of Example 8 in Section 6 of [BagnaraDHMZ05TR].
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_preserves_five_a_plus_b_integrality() {
  Variable A(0);
  Variable B(1);
  // Preserve the factor-two growth without wide intermediate products.
  const int density = PPL_COEFFICIENT_BITS == 8 ? 6 : 22;

  Grid gr1(2);
  gr1.add_congruence(5*A + B %= 0);
  gr1.add_congruence(density*A %= 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(5*A + B %= 0);
  gr2.add_congruence((2*density)*A %= 0);

  print_congruences(gr2, "*** gr2 ***");

  gr2.generator_widening_assign(gr1);

  Grid known_gr(2);
  known_gr.add_congruence(5*A + B %= 0);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.widening_assign(gr1) ***");

  return ok;
}

// Second case in Example 8 in Section 6 of [BagnaraDHMZ05TR].
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_preserves_alternate_coupled_integrality() {
  Variable A(0);
  Variable B(1);
  // Preserve the factor-two growth without wide intermediate products.
  const int density = PPL_COEFFICIENT_BITS == 8 ? 6 : 22;
  const int slope = PPL_COEFFICIENT_BITS == 8 ? 4 : 9;

  Grid gr1(2);
  gr1.add_congruence(slope*A + B %= 0);
  gr1.add_congruence(density*A %= 0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(slope*A + B %= 0);
  gr2.add_congruence((2*density)*A %= 0);

  print_congruences(gr2, "*** gr2 ***");

  gr2.generator_widening_assign(gr1);

  Grid known_gr(2);
  known_gr.add_congruence(slope*A + B %= 0);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.widening_assign(gr1) ***");

  return ok;
}

// Space dimension exception.
/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_rejects_dimension_mismatch() {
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
    gr2.generator_widening_assign(gr1);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_widening_preserves_shifted_odd_lattice() {
  Variable A(0);
  Grid gr1(1);
  gr1.add_congruence((A %= 1) / 2);
  gr1.add_congruence((A %= 0) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence((A %= 1) / 2);
  gr2.add_congruence((A %= 0) / 2);

  print_congruences(gr2, "*** gr2 ***");

  gr2.generator_widening_assign(gr1);
  bool ok = (gr1 == gr2);

  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2.generator_widening_assign ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001308
*/
Grid
literal_widening_lattice(int period_a, int period_b,
                         bool congruence_source, bool reverse) {
  const Variable A(0), B(1), C(2), D(3);
  if (congruence_source) {
    Grid grid(4);
    grid.add_constraint(C == 3);
    if (reverse) {
      grid.add_congruence((B %= 2) / period_b);
      grid.add_congruence((A %= 1) / period_a);
    }
    else {
      grid.add_congruence((A %= 1) / period_a);
      grid.add_congruence((B %= 2) / period_b);
    }
    return grid;
  }
  Grid_Generator_System generators;
  generators.insert(grid_point(A+2*B+3*C));
  if (reverse) {
    generators.insert(parameter(-period_b*B));
    generators.insert(parameter(-period_a*A));
  }
  else {
    generators.insert(parameter(period_a*A));
    generators.insert(parameter(period_b*B));
  }
  generators.insert(grid_line(D));
  return Grid(generators);
}

/*!
  @verifies PPL-SPEC-001308
*/
Grid
literal_widening_plane(bool keep_a, bool keep_b) {
  const Variable A(0), B(1), C(2);
  Grid grid(4);
  grid.add_constraint(C == 3);
  if (keep_a)
    grid.add_congruence((A %= 1) / 2);
  if (keep_b)
    grid.add_congruence((B %= 2) / 3);
  return grid;
}

/*!
  @verifies PPL-SPEC-001308
*/
bool
check_widening_sets(const Grid& actual, const Grid& expected,
                    const Grid& old, const Grid& literal_old) {
  return actual.OK() && old.OK() && actual == expected && old == literal_old
    && actual.contains(old);
}

/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_grid_independent_period_changes_retain_the_literal_affine_plane() {
  for (bool left_congruences : {false, true})
    for (bool right_congruences : {false, true})
      for (bool reverse : {false, true}) {
        Grid current = literal_widening_lattice(2,3,left_congruences,reverse);
        const Grid old = literal_widening_lattice(4,9,right_congruences,!reverse);
        // Inclusion follows from 4Z subset 2Z and 9Z subset 3Z. Do not
        // query the operands before widening: their public origins differ.
        current.generator_widening_assign(old);
        if (!check_widening_sets(current,literal_widening_plane(false,false),
                                old,literal_widening_lattice(4,9,true,false)))
          return false;
      }
  return true;
}

/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_grid_unchanged_periods_survive_selective_affine_growth() {
  for (bool keep_a : {false, true})
    for (bool congruences : {false, true}) {
      Grid current = literal_widening_lattice(2,3,congruences,false);
      const Grid old = literal_widening_lattice(keep_a ? 2 : 4,
                                               keep_a ? 9 : 3,
                                               !congruences,true);
      current.generator_widening_assign(old);
      if (!check_widening_sets(current,literal_widening_plane(keep_a,!keep_a),
             old,literal_widening_lattice(keep_a ? 2 : 4,
                                          keep_a ? 9 : 3,true,false)))
        return false;
    }
  // Equality B=2 is lost in the increasing history, while C=3 stays.
  // The receiver is already the full affine plane of that growing history.
  const Variable A(0), B(1), C(2);
  Grid current = literal_widening_plane(false,false);
  Grid old(4);
  old.add_constraint(B == 2); old.add_constraint(C == 3);
  old.add_congruence((A %= 1) / 2);
  const Grid literal_old(old);
  unsigned tokens = 5;
  current.generator_widening_assign(old,&tokens);
  if (tokens != 5
      || !check_widening_sets(current,literal_widening_plane(false,false),
                              old,literal_old))
    return false;
  return true;
}

/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_grid_tokens_delay_loss_then_reach_a_stable_affine_plane() {
  for (unsigned initial : {0U,1U,2U}) {
    Grid current = literal_widening_lattice(2,3,false,false);
    const Grid old = literal_widening_lattice(4,9,true,true);
    unsigned tokens = initial;
    for (unsigned iteration = 0; iteration < initial+3; ++iteration) {
      const unsigned before = tokens;
      current.generator_widening_assign(old,&tokens);
      const Grid expected = before != 0
        ? literal_widening_lattice(2,3,true,false)
        : literal_widening_plane(false,false);
      if (tokens != (before != 0 ? before-1 : 0)
          || !check_widening_sets(current,expected,old,
                literal_widening_lattice(4,9,true,false)))
        return false;
    }
    // A stable result consumes no extra token even when a fresh one is given.
    tokens = 7;
    current.generator_widening_assign(old,&tokens);
    if (tokens != 7 || current != literal_widening_plane(false,false))
      return false;
  }
  return true;
}

/*! widening2 behavior checks.
 * @verifies PPL-SPEC-001308
 */
bool
generator_grid_empty_zero_dimension_and_rejected_histories_keep_literal_sets() {
  const Variable A(0);
  Grid current(2), old(2);
  current.add_congruence((A %= 0) / 2);
  current.add_congruence((A %= 1) / 2);
  old.add_constraint(A == 0);
  old.add_constraint(A == 1);
  unsigned tokens = 3;
  current.generator_widening_assign(old,&tokens);
  if (!current.is_empty() || !old.is_empty() || tokens != 3)
    return false;
  for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    Grid zero(0,kind);
    const Grid contained(0,EMPTY);
    zero.generator_widening_assign(contained,&tokens);
    if (zero != Grid(0,kind) || tokens != 3)
      return false;
    for (dimension_type dim : {0U,3U}) {
      Grid input(dim,kind);
      const Grid before(input), wrong(dim+1,EMPTY);
      bool caught = false;
      try { input.generator_widening_assign(wrong,&tokens); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || input != before || tokens != 3)
        return false;
      input.generator_widening_assign(before,&tokens);
      if (input != before || tokens != 3)
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(generator_widening_ignores_empty_previous_grid);
  DO_TEST(generator_widening_promotes_growing_scalar_grid_to_universe);
  DO_TEST(generator_widening_preserves_both_empty_grids);
  DO_TEST(generator_widening_handles_new_parameter_dimension);
  DO_TEST(generator_widening_preserves_stable_generator_grid);
  DO_TEST(generator_widening_promotes_unstable_parameter_to_line);
  DO_TEST(generator_widening_uses_strongly_minimized_representation);
  DO_TEST(generator_widening_normalizes_equivalent_nonminimal_representation);
  DO_TEST(generator_widening_consumes_needed_postponement_token);
  DO_TEST(generator_widening_preserves_unused_postponement_token);
  DO_TEST(generator_widening_preserves_zero_dimensional_universe);
  DO_TEST(generator_widening_preserves_five_a_plus_b_integrality);
  DO_TEST(generator_widening_preserves_alternate_coupled_integrality);
  DO_TEST(generator_widening_rejects_dimension_mismatch);
  DO_TEST(generator_widening_preserves_shifted_odd_lattice);
  DO_TEST(generator_grid_independent_period_changes_retain_the_literal_affine_plane);
  DO_TEST(generator_grid_unchanged_periods_survive_selective_affine_growth);
  DO_TEST(generator_grid_tokens_delay_loss_then_reach_a_stable_affine_plane);
  DO_TEST(generator_grid_empty_zero_dimension_and_rejected_histories_keep_literal_sets);
END_MAIN
