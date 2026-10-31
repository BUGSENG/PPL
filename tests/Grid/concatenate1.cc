/* Test Grid::concatenate_assign().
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

// From congruences.
/*! concatenate1 behavior checks.
 * @verifies PPL-SPEC-001297
 */
bool
concatenate_congruence_defined_grids() {
  Variable B(1);
  Variable A(0);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);

  Grid gr1(cgs);

  print_congruences(gr1, "*** gr1 ***");

  cgs.clear();
  cgs.insert((A %= 1) / 2);

  Grid gr2(cgs);

  print_congruences(gr2, "*** gr2 ***");

  gr1.concatenate_assign(gr2);

  Congruence_System known_cgs;
  known_cgs.insert((A %= 0) / 2);
  known_cgs.insert((B %= 1) / 2);

  Grid known_gr(known_cgs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.concatenate_assign(gr2) ***");

  return ok;
}

// First grid empty.
/*! concatenate1 behavior checks.
 * @verifies PPL-SPEC-001297
 */
bool
empty_first_grid_makes_concatenation_empty() {
  Variable A(0);
  Variable C(2);

  Grid gr1(2, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  Congruence_System cgs;
  cgs.insert((A + 0*C %= 0) / 2);

  Grid gr2(cgs);

  print_congruences(gr2, "*** gr2 ***");

  gr1.concatenate_assign(gr2);

  Grid known_gr(5, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.concatenate_assign(gr2) ***");

  return ok;
}

// Second grid empty.
/*! concatenate1 behavior checks.
 * @verifies PPL-SPEC-001297
 */
bool
empty_second_grid_makes_concatenation_empty() {
  Variable A(0);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + 0*C %= 0) / 2);

  Grid gr1(cgs);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2, EMPTY);

  print_congruences(gr2, "*** gr2 ***");

  gr1.concatenate_assign(gr2);

  Grid known_gr(5, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.concatenate_assign(gr2) ***");

  return ok;
}

// First grid a universe.
/*! concatenate1 behavior checks.
 * @verifies PPL-SPEC-001297
 */
bool
concatenate_free_prefix_with_generator_lattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr1(1, UNIVERSE);

  Grid_Generator_System gs;
  gs.insert(grid_point(A));
  gs.insert(grid_point(A + C));

  print_generators(gr1, "*** gr1 ***");

  Grid gr2(gs);

  print_generators(gr2, "*** gr2 ***");

  gr1.concatenate_assign(gr2);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(B));
  known_gs.insert(grid_point(B + D));
  known_gs.insert(grid_line(A));

  Grid known_gr(known_gs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.concatenate_assign(gr2) ***");

  return ok;
}

// From generators.
/*! concatenate1 behavior checks.
 * @verifies PPL-SPEC-001297
 */
bool
concatenate_generator_defined_grids() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Grid_Generator_System gs;
  gs.insert(grid_point(A));
  gs.insert(grid_point(A + C));

  Grid gr1(gs);

  print_generators(gr1, "*** gr1 ***");

  gs.clear();
  gs.insert(grid_point(0*B));
  gs.insert(grid_point(B));

  Grid gr2(gs);

  print_generators(gr2, "*** gr2 ***");

  gr1.concatenate_assign(gr2);

  Congruence_System known_cgs;
  known_cgs.insert((A == 1) / 0);
  known_cgs.insert((B == 0) / 0);
  known_cgs.insert((C %= 0) / 1);
  known_cgs.insert((D == 0) / 0);
  known_cgs.insert((E %= 0) / 1);

  Grid known_gr(known_cgs);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.concatenate_assign(gr2) ***");

  return ok;
}

// First grid empty via the congruence system.
/*! concatenate1 behavior checks.
 * @verifies PPL-SPEC-001297
 */
bool
latent_empty_first_grid_makes_concatenation_empty() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_congruence((A %= 1) / 2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);

  print_congruences(gr2, "*** gr2 ***");

  gr1.concatenate_assign(gr2);

  Grid known_gr(3, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.concatenate_assign(gr2) ***");

  return ok;
}

// Second grid empty via the congruence system.
/*! concatenate1 behavior checks.
 * @verifies PPL-SPEC-001297
 */
bool
latent_empty_second_grid_makes_concatenation_empty() {
  Variable A(0);

  Grid gr1(2);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence((A %= 0) / 2);
  gr2.add_congruence((A %= 1) / 2);

  print_congruences(gr2, "*** gr2 ***");

  gr1.concatenate_assign(gr2);

  Grid known_gr(3, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.concatenate_assign(gr2) ***");

  return ok;
}

// Zero dimension universe.
/*! concatenate1 behavior checks.
 * @verifies PPL-SPEC-001297
 */
bool
zero_dimensional_universe_is_left_concatenation_identity() {
  Variable A(0);

  Grid gr1(0);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence((A %= 0) / 2);

  print_congruences(gr2, "*** gr2 ***");

  gr1.concatenate_assign(gr2);

  Grid known_gr(1);
  known_gr.add_congruence((A %= 0) / 2);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.concatenate_assign(gr2) ***");

  return ok;
}

// Zero dimension empty.
/*! concatenate1 behavior checks.
 * @verifies PPL-SPEC-001297
 */
bool
zero_dimensional_empty_annihilates_concatenation() {
  Variable A(0);

  Grid gr1(0, EMPTY);

  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence((A %= 0) / 2);

  print_congruences(gr2, "*** gr2 ***");

  gr1.concatenate_assign(gr2);

  Grid known_gr(1, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.concatenate_assign(gr2) ***");

  return ok;
}

// Empty grids retain sparse constant-false rows and no generator rows.
// Their ambient dimension can reach the advertised limit without creating
// a dense integrality row or allocating one generator per coordinate.
/*! @verifies PPL-SPEC-001297 */
bool
concatenation_rejects_dimension_capacity_overflow() {
  const dimension_type limit = Grid::max_space_dimension();
  Grid wide(limit - 1, EMPTY);
  const Grid unit(1);
  wide.concatenate_assign(unit);
  if (wide.space_dimension() != limit || !wide.is_empty() || !wide.OK())
    return false;

  const Grid saved_wide(wide);
  try {
    wide.concatenate_assign(unit);
    return false;
  }
  catch (const std::length_error&) {
  }
  Grid first(unit);
  try {
    first.concatenate_assign(wide);
    return false;
  }
  catch (const std::length_error&) {
  }
  return wide == saved_wide && wide.OK() && first == unit && first.OK();
}


/*! @verifies PPL-SPEC-001297 */
bool
concatenation_preserves_mixed_storage_and_entry_self_input() {
  const Variable x(0), y(1), z(2);
  for (Representation left_rep : {DENSE, SPARSE}) {
    for (Representation right_rep : {DENSE, SPARSE}) {
      for (unsigned history : {0U, 1U, 2U}) {
        for (bool self : {false, true}) {
          Congruence_System left_rows(2, left_rep);
          left_rows.insert(2*x == 1);
          left_rows.insert((y %= 1) / 3);
          Grid left(left_rows, Recycle_Input());
          Congruence_System right_rows(3, right_rep);
          right_rows.insert((x-y %= 2) / 5);
          right_rows.insert(z == 2);
          Grid right(right_rows, Recycle_Input());
          if (history == 1) {
            (void) left.minimized_congruences();
            (void) right.minimized_congruences();
          }
          else if (history == 2) {
            left = Grid(left.grid_generators());
            right = Grid(right.grid_generators());
          }
          const Grid saved_right(right);
          const Representation target_rep = left.congruences().representation();
          left.concatenate_assign(self ? left : right);

          // Construct the two independent coordinate blocks explicitly.
          Congruence_System expected(self ? 4 : 5, target_rep);
          expected.insert(2*x == 1);
          expected.insert((y %= 1) / 3);
          if (self) {
            expected.insert(2*z == 1);
            expected.insert((Variable(3) %= 1) / 3);
          }
          else {
            expected.insert((z-Variable(3) %= 2) / 5);
            expected.insert(Variable(4) == 2);
          }
          if (left != Grid(expected) || !left.OK()
              || left.congruences().representation() != target_rep
              || right != saved_right || !right.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(concatenate_congruence_defined_grids);
  DO_TEST(empty_first_grid_makes_concatenation_empty);
  DO_TEST(empty_second_grid_makes_concatenation_empty);
  DO_TEST(concatenate_free_prefix_with_generator_lattice);
  DO_TEST(concatenate_generator_defined_grids);
  DO_TEST(latent_empty_first_grid_makes_concatenation_empty);
  DO_TEST(latent_empty_second_grid_makes_concatenation_empty);
  DO_TEST(zero_dimensional_universe_is_left_concatenation_identity);
  DO_TEST(zero_dimensional_empty_annihilates_concatenation);
  DO_TEST(concatenation_rejects_dimension_capacity_overflow);
  DO_TEST(concatenation_preserves_mixed_storage_and_entry_self_input);
END_MAIN
