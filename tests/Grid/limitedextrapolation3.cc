/* Test Grid::limited_extrapolation_assign().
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

// These tests are clones of tests in limitedextrapolation1.cc but
// using the widening_assign() instead of the
// congruence_widening_assign().

namespace {

// Initially empty.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_empty_argument_preserves_larger_grid() {
  Variable A(0);

  Grid gr1(2, EMPTY);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);
  print_congruences(gr2, "*** gr2 ***");

  Congruence_System cgs((A %= 0) / 2);

  Grid known_gr = gr2;

  gr2.limited_extrapolation_assign(gr1, cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// Empty after minimization.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_latent_empty_argument_preserves_larger_grid() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_constraint(A == 0);
  gr1.add_constraint(A == 1);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence(A %= 0);
  print_congruences(gr2, "*** gr2 ***");

  Congruence_System cgs((A %= 0) / 3);

  Grid known_gr = gr2;

  gr2.limited_extrapolation_assign(gr1, cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// Equivalent of just widening.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_without_effective_limits_matches_widening() {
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

  Congruence_System cgs(B %= 0);

  gr2.limited_extrapolation_assign(gr1, cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// Keep all congruences, including a limiting congruence.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_retains_all_applicable_limiting_congruences() {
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

  Congruence_System cgs(C %= 0);

  gr2.limited_extrapolation_assign(gr1, cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// Keep some congruences.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_retains_selected_limiting_congruences() {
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

  Congruence_System cgs(A + 0*C %= 0);

  Grid known_gr = gr2;

  gr2.limited_extrapolation_assign(gr1, cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// Both universe.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_preserves_universe_grids() {
  Variable E(4);

  Grid gr1(5);
  print_congruences(gr1, "*** gr1 ***");
  Grid gr2(5);

  Congruence_System cgs(0*E %= 0);

  gr2.limited_extrapolation_assign(gr1, cgs);

  Grid known_gr(5);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// Keeping many limiting congruences.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_retains_multiple_limiting_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A %= 0) / 4);
  gr1.add_congruence((B %= 0) / 4);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((A %= 0) / 2);
  gr2.add_congruence(B %= 0);
  print_congruences(gr2, "*** gr2 ***");

  Congruence_System cgs;
  cgs.insert(A %= 0);
  cgs.insert(B %= 0);

  gr2.limited_extrapolation_assign(gr1, cgs);

  Grid known_gr(cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// Tokens.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_consumes_postponement_token() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A %= 0) / 4);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);
  print_congruences(gr2, "*** gr2 ***");

  unsigned int tokens = 6;

  Congruence_System cgs;
  cgs.insert((A + 0*B %= 0) / 2);

  Grid known_gr = gr2;

  gr2.limited_extrapolation_assign(gr1, cgs, &tokens);

#undef TOKENS
#define TOKENS 5

  bool ok = (gr2 == known_gr) && (tokens == TOKENS);

  nout << "tokens: before " << TOKENS << ", after " << tokens << endl;

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs, &tokens) ***");

  return ok;
}

// 0 tokens.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_zero_tokens_perform_extrapolation() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A %= 0) / 4);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);
  print_congruences(gr2, "*** gr2 ***");

#undef TOKENS
#define TOKENS 0

  unsigned int tokens = TOKENS;

  Congruence_System cgs;
  cgs.insert((A + 0*B %= 0) / 2);

  Grid known_gr(2);

  gr2.limited_extrapolation_assign(gr1, cgs, &tokens);

  bool ok = (gr2 == known_gr) && (tokens == TOKENS);

  nout << "tokens: before " << TOKENS << ", after " << tokens << endl;

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs, &tokens) ***");

  return ok;
}

// Zero dimension.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_preserves_zero_dimensional_universe() {
  Grid gr1(0);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(0);
  print_congruences(gr2, "*** gr2 ***");

  Congruence_System cgs(
     (Linear_Expression::zero() %= Linear_Expression::zero()) / 4);

  gr2.limited_extrapolation_assign(gr1, cgs);

  Grid known_gr(0);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// Congruences and equalities.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_combines_equalities_with_limiting_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A %= 0);
  gr1.add_congruence((A - B == 0) / 27);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);
  gr2.add_congruence((A - B == 0) / 9);
  print_congruences(gr2, "*** gr2 ***");

  Congruence_System cgs;
  cgs.insert((A - B == 0) / 3);

  gr2.limited_extrapolation_assign(gr1, cgs);

  Grid known_gr(2);
  known_gr.add_congruence(A %= 0);
  known_gr.add_congruence((A - B == 0) / 3);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// From generators, with a limiting equality.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_uses_limiting_equality_on_generator_input() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(C, 3));
  gr1.add_grid_generator(grid_line(A - 2*B));
  gr1.add_grid_generator(grid_point(C + 3*A + 3*C, 3));
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point(C, 3));
  gr2.add_grid_generator(grid_line(A - 2*B));
  gr2.add_grid_generator(grid_line(A + C));
  print_generators(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  Congruence_System cgs;
  cgs.insert(A - 0*C == 3);

  gr2.limited_extrapolation_assign(gr1, cgs);

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}

// Exception due to space dimensions of grids.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_rejects_grid_dimension_mismatch() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point(C, 3));
  gr1.add_grid_generator(grid_point(C + A - 2*B, 3));
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(5, EMPTY);
  gr2.add_grid_generator(grid_point(C, 3));
  gr2.add_grid_generator(grid_point(2*C + A - 2*B, 6));
  print_generators(gr2, "*** gr2 ***");

  Congruence_System cgs;
  cgs.insert(A - 0*C == 3);

  try {
    gr2.limited_extrapolation_assign(gr1, cgs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Exception due to space dimension of congruence system.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_rejects_oversized_limiting_system() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(2, EMPTY);
  gr1.add_grid_generator(grid_point(A));
  gr1.add_grid_generator(parameter(B, 3));
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(2, EMPTY);
  gr2.add_grid_generator(grid_point(A));
  gr2.add_grid_generator(parameter(B, 6));
  print_generators(gr2, "*** gr2 ***");

  Congruence_System cgs;
  cgs.insert(A - 0*C == 3);

  try {
    gr2.limited_extrapolation_assign(gr1, cgs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// Limit with an empty congruence system.
/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_default_extrapolation_empty_limiting_system_performs_widening() {
  Variable A(0);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(parameter(A, 3));
  print_generators(gr1, "*** gr1 ***");

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point());
  gr2.add_grid_generator(parameter(A, 6));
  print_generators(gr2, "*** gr2 ***");

  Congruence_System cgs;

  gr2.limited_extrapolation_assign(gr1, cgs);

  Grid known_gr = gr2;
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_line(A));

  bool ok = (gr2 == known_gr);

  print_congruences(gr2, "*** gr2.limited_extrapolation_assign(gr1, cgs) ***");

  return ok;
}


/*!
  @verifies PPL-SPEC-001310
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
  @verifies PPL-SPEC-001310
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
  @verifies PPL-SPEC-001310
*/
bool
check_widening_sets(const Grid& actual, const Grid& expected,
                    const Grid& old, const Grid& literal_old) {
  return actual.OK() && old.OK() && actual == expected && old == literal_old
    && actual.contains(old);
}

/*!
  @verifies PPL-SPEC-001310
*/
Congruence_System
literal_widening_limits(bool keep_a, bool keep_b) {
  const Variable A(0), B(1), C(2), D(3);
  Congruence_System limits;
  if (keep_a)
    limits.insert((A %= 1) / 2);
  if (keep_b)
    limits.insert((B %= 2) / 3);
  // These do not hold everywhere in the current grid and must be ignored.
  limits.insert((D %= 0) / 2);
  limits.insert((A %= 0) / 2);
  limits.insert((C %= 0) / 2);
  return limits;
}

/*!
  @verifies PPL-SPEC-001310
*/
std::string
literal_widening_limit_text(const Congruence_System& limits) {
  std::ostringstream output;
  limits.ascii_dump(output);
  return output.str();
}

/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_dispatched_grid_only_valid_limits_retain_literal_residue_classes() {
  for (bool keep_a : {false,true})
    for (bool keep_b : {false,true})
      for (bool congruences : {false,true}) {
        Grid current = literal_widening_lattice(2,3,congruences,false);
        const Grid old = literal_widening_lattice(4,9,!congruences,true);
        const Congruence_System limits = literal_widening_limits(keep_a,keep_b);
        const std::string before = literal_widening_limit_text(limits);
        current.limited_extrapolation_assign(old,limits);
        if (literal_widening_limit_text(limits) != before
            || !check_widening_sets(current,literal_widening_plane(keep_a,keep_b),
                  old,literal_widening_lattice(4,9,true,false)))
          return false;
      }
  return true;
}

/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_dispatched_grid_tokens_delay_partial_residue_loss_without_mutating_limits() {
  for (unsigned initial : {0U,1U,2U}) {
    Grid current = literal_widening_lattice(2,3,false,true);
    const Grid old = literal_widening_lattice(4,9,true,false);
    const Congruence_System limits = literal_widening_limits(true,false);
    const std::string before_limits = literal_widening_limit_text(limits);
    unsigned tokens = initial;
    for (unsigned iteration = 0; iteration < initial+3; ++iteration) {
      const unsigned before = tokens;
      current.limited_extrapolation_assign(old,limits,&tokens);
      const Grid expected = before != 0
        ? literal_widening_lattice(2,3,true,false)
        : literal_widening_plane(true,false);
      if (tokens != (before != 0 ? before-1 : 0)
          || literal_widening_limit_text(limits) != before_limits
          || !check_widening_sets(current,expected,old,
                literal_widening_lattice(4,9,true,false)))
        return false;
    }
  }
  return true;
}

/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_dispatched_grid_empty_limit_systems_have_the_literal_unlimited_result() {
  for (bool left_congruences : {false,true})
    for (bool right_congruences : {false,true}) {
      Grid current = literal_widening_lattice(2,3,left_congruences,true);
      const Grid old = literal_widening_lattice(4,9,right_congruences,false);
      const Congruence_System limits;
      current.limited_extrapolation_assign(old,limits);
      if (!check_widening_sets(current,literal_widening_plane(false,false),
            old,literal_widening_lattice(4,9,true,false)))
        return false;
    }
  return true;
}

/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_dispatched_grid_dimension_guards_precede_degenerate_state_shortcuts() {
  for (dimension_type dim : {0U,1U,3U})
    for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
      Grid current(dim,kind);
      const Grid before(current), old(dim,EMPTY), wrong(dim+1,EMPTY);
      Congruence tautology = (Linear_Expression(0) %= 0) / 3;
      tautology.set_space_dimension(dim+1);
      const Congruence_System oversized(tautology), valid;
      unsigned tokens = 2;
      bool caught = false;
      try { current.limited_extrapolation_assign(wrong,valid,&tokens); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || current != before || tokens != 2)
        return false;
      caught = false;
      try { current.limited_extrapolation_assign(old,oversized,&tokens); }
      catch (const std::invalid_argument&) { caught = true; }
      if (!caught || current != before || tokens != 2)
        return false;
      // A nonempty valid limiting system exercises the degenerate case too.
      const Congruence_System valid_limit((Linear_Expression(0) %= 0) / 3);
      current.limited_extrapolation_assign(old,valid_limit,&tokens);
      if (current != before || tokens != 2)
        return false;
      current.limited_extrapolation_assign(before,valid_limit,&tokens);
      if (current != before || tokens != 2)
        return false;
    }
  // Both operands are empty by incompatible public congruences/equalities,
  // without first asking either representation to detect that emptiness.
  const Variable A(0);
  Grid latent(2), prior(2);
  latent.add_congruence((A %= 0) / 2);
  latent.add_congruence((A %= 1) / 2);
  prior.add_constraint(A == 0); prior.add_constraint(A == 1);
  const Congruence_System limits((A %= 0) / 3);
  unsigned tokens = 4;
  latent.limited_extrapolation_assign(prior,limits,&tokens);
  if (!latent.is_empty() || !prior.is_empty() || tokens != 4)
    return false;
  return true;
}

// Both grids denote the empty set, so the widening inclusion precondition
// holds. Only the current one is explicitly marked empty: do not query the
// contradictory old equalities before dispatching the public operation.
/*!
  @verifies PPL-SPEC-001310
*/
bool
check_marked_empty_current_with_latent_empty_previous(unsigned operation) {
  const Variable A(0), B(1);
  for (const unsigned initial_tokens : {0U, 2U}) {
    Grid previous(2);
    previous.add_constraint(A - B == 0);
    previous.add_constraint(A - B == 1);
    Grid current(2, EMPTY);
    Congruence_System limits;
    limits.insert((A %= 0) / 2);
    limits.insert((B %= 1) / 3);
    const std::string saved_limits = literal_widening_limit_text(limits);
    unsigned tokens = initial_tokens;
    switch (operation) {
    case 0:
      current.limited_congruence_extrapolation_assign(previous, limits, &tokens);
      break;
    case 1:
      current.limited_generator_extrapolation_assign(previous, limits, &tokens);
      break;
    default:
      current.limited_extrapolation_assign(previous, limits, &tokens);
      break;
    }
    const Grid empty(2, EMPTY);
    if (current != empty || !previous.is_empty()
        || current.space_dimension() != 2 || previous.space_dimension() != 2
        || tokens != initial_tokens
        || literal_widening_limit_text(limits) != saved_limits
        || !current.OK() || !previous.OK())
      return false;
  }
  return true;
}

/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_congruence_extrapolation_handles_marked_and_latent_bottom() {
  return check_marked_empty_current_with_latent_empty_previous(0);
}

/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_generator_extrapolation_handles_marked_and_latent_bottom() {
  return check_marked_empty_current_with_latent_empty_previous(1);
}

/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_dispatched_extrapolation_handles_marked_and_latent_bottom() {
  return check_marked_empty_current_with_latent_empty_previous(2);
}

// The two different contradictions both denote bottom, so previous <= current.
// No set query may materialize either emptiness before the operation.
/*!
  @verifies PPL-SPEC-001310
*/
bool
check_both_latent_bottom_limited_updates(bool generators) {
  const Variable A(0), B(1);
  for (unsigned initial : {0U, 2U}) {
    Grid current(2), previous(2);
    current.add_constraint(A - B == 0);
    current.add_constraint(A - B == 1);
    previous.add_constraint(A + B == 0);
    previous.add_constraint(A + B == 1);
    Congruence_System limits;
    limits.insert((A + 2*B %= 1) / 3);
    const std::string saved_limits = literal_widening_limit_text(limits);
    unsigned tokens = initial;
    if (generators)
      current.limited_generator_extrapolation_assign(previous, limits, &tokens);
    else
      current.limited_congruence_extrapolation_assign(previous, limits, &tokens);
    if (!current.is_empty() || !previous.is_empty()
        || current.space_dimension() != 2 || previous.space_dimension() != 2
        || tokens != initial || !current.OK() || !previous.OK()
        || literal_widening_limit_text(limits) != saved_limits)
      return false;
  }
  return true;
}

/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_congruence_extrapolation_discovers_both_latent_empty_operands() {
  return check_both_latent_bottom_limited_updates(false);
}

/*! limitedextrapolation3 behavior checks.
 * @verifies PPL-SPEC-001310
 */
bool
limited_generator_extrapolation_discovers_both_latent_empty_operands() {
  return check_both_latent_bottom_limited_updates(true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(limited_default_extrapolation_empty_argument_preserves_larger_grid);
  DO_TEST(limited_default_extrapolation_latent_empty_argument_preserves_larger_grid);
  DO_TEST(limited_default_extrapolation_without_effective_limits_matches_widening);
  DO_TEST(limited_default_extrapolation_retains_all_applicable_limiting_congruences);
  DO_TEST(limited_default_extrapolation_retains_selected_limiting_congruences);
  DO_TEST(limited_default_extrapolation_preserves_universe_grids);
  DO_TEST(limited_default_extrapolation_retains_multiple_limiting_congruences);
  DO_TEST(limited_default_extrapolation_consumes_postponement_token);
  DO_TEST(limited_default_extrapolation_zero_tokens_perform_extrapolation);
  DO_TEST(limited_default_extrapolation_preserves_zero_dimensional_universe);
  DO_TEST(limited_default_extrapolation_combines_equalities_with_limiting_congruences);
  DO_TEST(limited_default_extrapolation_uses_limiting_equality_on_generator_input);
  DO_TEST(limited_default_extrapolation_rejects_grid_dimension_mismatch);
  DO_TEST(limited_default_extrapolation_rejects_oversized_limiting_system);
  DO_TEST(limited_default_extrapolation_empty_limiting_system_performs_widening);
  DO_TEST(limited_dispatched_grid_only_valid_limits_retain_literal_residue_classes);
  DO_TEST(limited_dispatched_grid_tokens_delay_partial_residue_loss_without_mutating_limits);
  DO_TEST(limited_dispatched_grid_empty_limit_systems_have_the_literal_unlimited_result);
  DO_TEST(limited_dispatched_grid_dimension_guards_precede_degenerate_state_shortcuts);
  DO_TEST(limited_congruence_extrapolation_handles_marked_and_latent_bottom);
  DO_TEST(limited_generator_extrapolation_handles_marked_and_latent_bottom);
  DO_TEST(limited_dispatched_extrapolation_handles_marked_and_latent_bottom);
  DO_TEST(limited_congruence_extrapolation_discovers_both_latent_empty_operands);
  DO_TEST(limited_generator_extrapolation_discovers_both_latent_empty_operands);
END_MAIN
