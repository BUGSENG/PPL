/* Test method which can add multiple generators to a grid.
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

// grid1.cc also tests add_grid_generators.

// add_recycled_grid_generators -- space dimension exception.
/*! @verifies PPL-SPEC-001272 */
bool
recycled_generators_reject_dimension_mismatch() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_point(B));

  Grid gr(1);

  try {
    gr.add_recycled_grid_generators(gs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// add_recycled_grid_generators -- zero dimension universe.
/*! @verifies PPL-SPEC-001272 */
bool
recycled_point_preserves_zero_dimensional_universe() {
  Grid_Generator_System gs;
  gs.insert(grid_point());

  Grid gr(0);

  print_generators(gr, "*** gr ***");

  gr.add_recycled_grid_generators(gs);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_grid_generators(gs) ***");

  return ok;
}

// add_recycled_grid_generators -- zero dimension empty.
/*! @verifies PPL-SPEC-001272 */
bool
recycled_point_fills_zero_dimensional_empty_grid() {
  Grid_Generator_System gs;
  gs.insert(grid_point());

  Grid gr(0, EMPTY);

  print_generators(gr, "*** gr ***");

  gr.add_recycled_grid_generators(gs);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_grid_generators(gs) ***");

  return ok;
}

// add_recycled_grid_generators -- add system with a single parameter
// generator to the empty grid.
/*! @verifies PPL-SPEC-001272 */
bool
recycled_parameter_system_requires_a_point() {
  Variable A(0);

  Grid_Generator_System gs;
  gs.insert(parameter(A));

  Grid gr(2, EMPTY);

  try {
    gr.add_recycled_grid_generators(gs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// add_recycled_grid_generators -- add an empty system.
/*! @verifies PPL-SPEC-001272
 * @verifies PPL-SPEC-001273 */
bool
empty_recycled_generators_preserve_existing_point() {
  Grid_Generator_System gs;

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point());

  print_generators(gr, "*** gr ***");

  Grid known_gr = gr;

  gr.add_recycled_grid_generators(gs);

  bool ok = (gr == known_gr);

  print_generators(gr,
                   "*** gr.add_recycled_grid_generators(gs) ***");

  return ok;
}

// add_grid_generators -- add a zero dimension universe system.
/*! @verifies PPL-SPEC-001271 */
bool
zero_dimensional_universe_generators_preserve_universe() {
  Grid gr(0);

  print_generators(gr, "*** gr ***");

  Grid known_gr = gr;

  gr.add_grid_generators(Grid_Generator_System::zero_dim_univ());

  bool ok = (gr == known_gr);

  print_generators(gr,
                   "*** gr.add_grid_generators(Grid_Generator_System::zero_dim_univ()) ***");

  return ok;
}

// add_grid_generators -- add to a grid where the generator system of the
// grid starts with a parameter (test point finding loop in
// Grid::normalize_divisors(gs, gs)).
/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001273 */
bool
normalize_divisors_when_parameter_precedes_point() {
  Variable A(0);

  Grid_Generator_System gs1;
  gs1.insert(parameter(2*A));
  gs1.insert(grid_point());

  Grid gr(gs1);

  Grid_Generator_System gs2;
  gs2.insert(grid_point());
  gs2.insert(parameter(A));

  gr.add_grid_generators(gs2);

  print_generators(gr, "*** gr ***");

  Grid known_gr(1, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(parameter(A));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

// add_recycled_grid_generators -- add to a zero
// dimension universe grid.
/*! @verifies PPL-SPEC-001272 */
bool
empty_recycled_generators_preserve_zero_dimensional_universe() {
  Grid gr(0);

  Grid_Generator_System gs2(grid_point());

  gr.add_recycled_grid_generators(gs2);

  print_generators(gr, "*** gr ***");

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.add_grid_generators(gs2) ***");

  return ok;
}


// Inconsistent pending residues denote the empty set before it is cached as
// empty. Adding one point must therefore produce that singleton; a parameter
// or line still cannot seed an empty grid. These use only ordinary public
// mutators and do not read or alter the cache flags.
/*! @verifies PPL-SPEC-001273 */
bool
point_insertion_resolves_pending_residue_contradictions() {
  const Variable A(0), B(1);
  for (const int modulus : {2, 3, 5}) {
    for (const int shift : {-4, -1, 0, 3}) {
      for (const int divisor : {1, 2, 3}) {
        Grid grid(2);
        grid.add_congruence((A - 2*B %= shift) / modulus);
        grid.add_congruence((A - 2*B %= shift + 1) / modulus);
        const Grid_Generator seed = grid_point((shift + 2)*A - B, divisor);
        grid.add_grid_generator(seed);
        Grid expected(2, EMPTY);
        expected.add_grid_generator(seed);
        if (grid != expected || grid.is_empty() || !grid.is_bounded()
            || !grid.OK())
          return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001273 */
bool
parameter_insertion_rejects_pending_residue_contradictions() {
  const Variable A(0), B(1);
  for (const int modulus : {2, 3, 5}) {
    for (const int shift : {-4, -1, 0, 3}) {
      Grid grid(2);
      grid.add_congruence((A - 2*B %= shift) / modulus);
      grid.add_congruence((A - 2*B %= shift + 1) / modulus);
      bool rejected = false;
      try {
        grid.add_grid_generator(parameter(A + B, 2));
      }
      catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || !grid.is_empty() || !grid.OK())
        return false;
      grid.add_grid_generator(grid_point(A - B, 3));
      Grid expected(2, EMPTY);
      expected.add_grid_generator(grid_point(A - B, 3));
      if (grid != expected)
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001273 */
bool
line_insertion_rejects_pending_residue_contradictions() {
  const Variable A(0), B(1);
  for (const int modulus : {2, 3, 5}) {
    for (const int shift : {-4, -1, 0, 3}) {
      Grid grid(2);
      grid.add_congruence((A - 2*B %= shift) / modulus);
      grid.add_congruence((A - 2*B %= shift + 1) / modulus);
      bool rejected = false;
      try {
        grid.add_grid_generator(grid_line(A + B));
      }
      catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (!rejected || !grid.is_empty() || !grid.OK())
        return false;
      grid.add_grid_generator(grid_point(A - B));
      Grid expected(2, EMPTY);
      expected.add_grid_generator(grid_point(A - B));
      if (grid != expected)
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001273 */
bool
point_insertion_preserves_a_nonempty_pending_lattice() {
  const Variable A(0), B(1);
  for (const int modulus : {2, 3, 5}) {
    for (const int shift : {-4, -1, 0, 3}) {
      Grid grid(2);
      grid.add_congruence((A - 2*B %= shift) / modulus);
      grid.add_congruence((A - 2*B %= shift) / (2*modulus));
      // This seed already belongs to e=shift (mod 2m). Its insertion
      // must keep the complete lattice, rather than replace it by a point.
      grid.add_grid_generator(grid_point(shift*A));
      Grid expected(2);
      expected.add_congruence((A - 2*B %= shift) / (2*modulus));
      if (grid != expected || grid.is_bounded() || grid.is_empty())
        return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(recycled_generators_reject_dimension_mismatch);
  DO_TEST(recycled_point_preserves_zero_dimensional_universe);
  DO_TEST(recycled_point_fills_zero_dimensional_empty_grid);
  DO_TEST(recycled_parameter_system_requires_a_point);
  DO_TEST(empty_recycled_generators_preserve_existing_point);
  DO_TEST(zero_dimensional_universe_generators_preserve_universe);
  DO_TEST(normalize_divisors_when_parameter_precedes_point);
  DO_TEST(empty_recycled_generators_preserve_zero_dimensional_universe);
  DO_TEST(point_insertion_resolves_pending_residue_contradictions);
  DO_TEST(parameter_insertion_rejects_pending_residue_contradictions);
  DO_TEST(line_insertion_rejects_pending_residue_contradictions);
  DO_TEST(point_insertion_preserves_a_nonempty_pending_lattice);
END_MAIN
