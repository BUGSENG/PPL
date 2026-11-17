/* Test Grid::is_bounded().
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
#include <utility>

namespace {

// Empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
empty_grid_is_bounded() {
  Grid gr(7, EMPTY);

  bool ok = (gr.is_bounded());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_empty_grid_is_bounded() {
  Grid gr(0, EMPTY);

  bool ok = (gr.is_bounded());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension universe.
/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_universe_is_bounded() {
  Grid gr(0);

  bool ok = (gr.is_bounded());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Point.
/*!
  @verifies PPL-SPEC-001249
*/
bool
singleton_boundedness_is_representation_independent() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B));

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B));

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_congruence((A == 3) / 0);
  gr_cgs_needs_min.add_congruence((B == 2) / 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = gr_gs_min.is_bounded()
    && gr_gs_needs_min.is_bounded()
    && gr_cgs_needs_min.is_bounded();

  print_congruences(gr_gs_min, "*** gr_gs_min **");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min **");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min **");

  return ok;
}

// Line.
/*!
  @verifies PPL-SPEC-001249
*/
bool
line_is_unbounded_in_every_representation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_min.add_grid_generator(grid_line(C));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_needs_min.add_grid_generator(grid_line(C));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_congruence((A == 3) / 0);
  gr_cgs_needs_min.add_congruence((B == 2) / 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = !gr_gs_min.is_bounded()
    && !gr_gs_needs_min.is_bounded()
    && !gr_cgs_needs_min.is_bounded();

  print_congruences(gr_gs_min, "*** gr_gs_min **");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min **");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min **");

  return ok;
}

// Rectilinear.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rectilinear_lattice_is_unbounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_min.add_grid_generator(grid_point(3*A + B));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + B));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_congruence((A == 3) / 0);
  gr_cgs_needs_min.add_congruence(B %= 0);
  gr_cgs_needs_min.add_congruence((C == 0) / 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = !gr_gs_min.is_bounded()
    && !gr_gs_needs_min.is_bounded()
    && !gr_cgs_needs_min.is_bounded();

  print_congruences(gr_gs_min, "*** gr_gs_min **");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min **");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min **");

  return ok;
}

// Rectilinear with lines.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rectilinear_lattice_with_line_is_unbounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_min.add_grid_generator(grid_point(3*A + B));
  gr_gs_min.add_grid_generator(grid_line(C));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + B));
  gr_gs_needs_min.add_grid_generator(grid_line(C));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_congruence((A == 3) / 0);
  gr_cgs_needs_min.add_congruence(B %= 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = !gr_gs_min.is_bounded()
    && !gr_gs_needs_min.is_bounded()
    && !gr_cgs_needs_min.is_bounded();

  print_congruences(gr_gs_min, "*** gr_gs_min **");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min **");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min **");

  return ok;
}

// Skew.
/*!
  @verifies PPL-SPEC-001249
*/
bool
skew_lattice_is_unbounded() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_point(A));
  gr_gs_min.add_grid_generator(grid_point(3*A + 3*B, 4));

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_point(A));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 3*B, 4));

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_congruence((4*B %= 0) / 3);
  gr_cgs_needs_min.add_congruence(A - B %= 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = !gr_gs_min.is_bounded()
    && !gr_gs_needs_min.is_bounded()
    && !gr_cgs_needs_min.is_bounded();

  print_congruences(gr_gs_min, "*** gr_gs_min **");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min **");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min **");

  return ok;
}

// Skew with lines.
/*!
  @verifies PPL-SPEC-001249
*/
bool
skew_lattice_with_line_is_unbounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_point(A));
  gr_gs_min.add_grid_generator(grid_line(C));
  gr_gs_min.add_grid_generator(grid_point(3*A + 3*B, 4));
  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_point(A));
  gr_gs_needs_min.add_grid_generator(grid_line(C));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 3*B, 4));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_congruence((4*B %= 0) / 3);
  gr_cgs_needs_min.add_congruence(A - B %= 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = !gr_gs_min.is_bounded()
    && !gr_gs_needs_min.is_bounded()
    && !gr_cgs_needs_min.is_bounded();

  print_congruences(gr_gs_min, "*** gr_gs_min **");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min **");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min **");

  return ok;
}

// Plane.
/*!
  @verifies PPL-SPEC-001249
*/
bool
embedded_plane_is_unbounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid gr_gs_min(4, EMPTY);
  gr_gs_min.add_grid_generator(grid_point());
  gr_gs_min.add_grid_generator(grid_line(B));
  gr_gs_min.add_grid_generator(grid_line(C));

  Grid gr_gs_needs_min(4, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point());
  gr_gs_needs_min.add_grid_generator(grid_line(B));
  gr_gs_needs_min.add_grid_generator(grid_line(C));

  Grid gr_cgs_needs_min(4);
  gr_cgs_needs_min.add_congruence((A == 0) / 0);
  gr_cgs_needs_min.add_congruence((D == 0) / 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = !gr_gs_min.is_bounded()
    && !gr_gs_needs_min.is_bounded()
    && !gr_cgs_needs_min.is_bounded();

  print_congruences(gr_gs_min, "*** gr_gs_min **");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min **");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min **");

  return ok;
}

// Point in 6D.
/*!
  @verifies PPL-SPEC-001249
*/
bool
six_dimensional_singleton_is_bounded() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);
  Variable F(5);

  Grid gr_gs_min(6, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(7*A - 11*B + 19*F));

  Grid gr_gs_needs_min(6, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(7*A - 11*B + 19*F));

  Grid gr_cgs_needs_min(6);
  gr_cgs_needs_min.add_congruence((A == 7) / 0);
  gr_cgs_needs_min.add_congruence((B == -11) / 0);
  gr_cgs_needs_min.add_congruence((C == 0) / 0);
  gr_cgs_needs_min.add_congruence((D == 0) / 0);
  gr_cgs_needs_min.add_congruence((E == 0) / 0);
  gr_cgs_needs_min.add_congruence((F == 19) / 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = gr_gs_min.is_bounded()
    && gr_gs_needs_min.is_bounded()
    && gr_cgs_needs_min.is_bounded();

  print_congruences(gr_gs_min, "*** gr_gs_min **");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min **");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min **");

  return ok;
}

// A single point, duplicated.
/*!
  @verifies PPL-SPEC-001249
*/
bool
duplicate_points_still_form_bounded_singleton() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(3*A + 2*B));
  gr.add_grid_generator(grid_point(3*A + 2*B));

  bool ok = (gr.is_bounded());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// A parameter that comes first in the generator system.
/*!
  @verifies PPL-SPEC-001249
*/
bool
leading_parameter_makes_grid_unbounded() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(parameter(3*A + 2*B));
  gs.insert(grid_point(3*A + 2*B));

  Grid gr(gs);

  bool ok = (!gr.is_bounded());

  print_congruences(gr, "*** gr ***");

  return ok;
}


// Distinct residues modulo m cannot have a common real representative:
// A=s+km and A=s+1+jm would imply (k-j)m=1, impossible for m>1.
// Query boundedness first so that it must discover, rather than inherit,
// the empty result of the pending congruence intersection.
/*!
  @verifies PPL-SPEC-001249
*/
bool
inconsistent_residues_are_bounded_before_empty_cache_update() {
  const Variable A(0);
  for (const int modulus : {2, 3, 5}) {
    for (const int shift : {-4, -1, 0, 3}) {
      for (const dimension_type dimension : {1U, 2U, 4U}) {
        Grid grid(dimension);
        grid.add_congruence((A %= shift) / modulus);
        grid.add_congruence((A %= shift + 1) / modulus);
        if (!grid.is_bounded() || !grid.is_empty() || !grid.OK()) {
          nout << "modulus=" << modulus << " shift=" << shift
               << " dimension=" << dimension << endl;
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
copied_inconsistent_residues_resolve_independently() {
  const Variable A(0), B(1);
  for (const int modulus : {2, 3, 5}) {
    for (const int shift : {-4, -1, 0, 3}) {
      Grid source(2);
      source.add_congruence((A - 2*B %= shift) / modulus);
      source.add_congruence((A - 2*B %= shift + 1) / modulus);
      Grid copied(source);
      Grid assigned(2);
      assigned = source;
      if (!copied.is_bounded() || !assigned.is_bounded()
          || !source.is_bounded() || !copied.is_empty()
          || !assigned.is_empty() || !source.is_empty())
        return false;
      copied.add_grid_generator(grid_point(A + B));
      Grid expected(2, EMPTY);
      expected.add_grid_generator(grid_point(A + B));
      if (copied != expected || !assigned.is_empty() || !source.is_empty())
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
inconsistent_affine_equalities_are_bounded_before_empty_cache_update() {
  const Variable A(0), B(1);
  for (const int shift : {-4, -1, 0, 3}) {
    for (const dimension_type dimension : {2U, 3U, 4U}) {
      Grid grid(dimension);
      grid.add_congruence((2*A - 3*B == shift) / 0);
      grid.add_congruence((2*A - 3*B == shift + 1) / 0);
      if (!grid.is_bounded() || !grid.is_empty() || !grid.OK())
        return false;
    }
  }
  return true;
}

// The intersection e=s (mod m) with e=s (mod 2m) is e=s (mod 2m).
// It has infinitely many points, even in one dimension; empty and singleton
// results must not be inferred merely because generators need rebuilding.
/*!
  @verifies PPL-SPEC-001249
*/
bool
compatible_residue_intersections_remain_unbounded() {
  const Variable A(0), B(1);
  for (const int modulus : {2, 3, 5}) {
    for (const int shift : {-4, -1, 0, 3}) {
      Grid grid(2);
      grid.add_congruence((A - 2*B %= shift) / modulus);
      grid.add_congruence((A - 2*B %= shift) / (2*modulus));
      Grid expected(2);
      expected.add_congruence((A - 2*B %= shift) / (2*modulus));
      if (grid.is_bounded() || grid.is_empty() || grid != expected)
        return false;
      grid.add_congruence((A - 2*B %= shift + 1) / modulus);
      if (!grid.is_bounded() || !grid.is_empty())
        return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
lazy_affine_singletons_are_bounded() {
  for (const dimension_type dimension : {1U, 2U, 4U}) {
    for (const int shift : {-4, -1, 0, 3}) {
      Grid grid(dimension);
      Linear_Expression numerator;
      numerator.set_space_dimension(dimension);
      for (dimension_type i = 0; i != dimension; ++i) {
        const int value = shift + static_cast<int>(i);
        grid.add_congruence((2*Variable(i) == value) / 0);
        numerator += value*Variable(i);
      }
      Grid expected(dimension, EMPTY);
      expected.add_grid_generator(grid_point(numerator, 2));
      if (!grid.is_bounded() || grid.is_empty() || grid != expected)
        return false;
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-001249 */
bool
boundedness_uses_independent_equalities_and_survives_cache_changes() {
  for (Representation rep : {DENSE, SPARSE}) {
    for (dimension_type selected : {0U, 1U, 2U}) {
      for (bool periodic : {false, true}) {
        for (bool minimized : {false, true}) {
          Congruence_System rows(3, rep);
          for (dimension_type i = 0; i < 3; ++i) {
            if (i != selected) {
              rows.insert(2*Variable(i) == i+1);
            }
          }
          if (periodic) {
            rows.insert((2*Variable(selected) %= selected+1) / 3);
          }
          Grid grid(std::move(rows));
          if (minimized) {
            (void) grid.minimized_congruences();
          }
          if (grid.is_bounded() || grid.is_bounded() || !grid.OK()) {
            return false;
          }
          const Grid from_generators(grid.grid_generators());
          if (grid != from_generators || grid.is_bounded()) {
            return false;
          }
          // Fix the remaining free or periodic coordinate, then contradict it.
          grid.add_constraint(2*Variable(selected) == selected+1);
          if (!grid.is_bounded() || !grid.is_bounded() || !grid.OK()) {
            return false;
          }
          grid.add_constraint(2*Variable(selected) == selected+2);
          if (!grid.is_bounded() || !grid.is_empty() || !grid.OK()) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001249 */
bool
redundant_equalities_do_not_fix_free_coordinates() {
  const Variable x(0), y(1);
  for (Representation rep : {DENSE, SPARSE}) {
    Congruence_System rows(3, rep);
    rows.insert(x-y == 0);
    rows.insert(2*x-2*y == 0);
    rows.insert(3*x-3*y == 0);
    Grid grid(std::move(rows));
    if (grid.is_bounded() || !grid.OK()) {
      return false;
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_grid_is_bounded);
  DO_TEST(zero_dimensional_empty_grid_is_bounded);
  DO_TEST(zero_dimensional_universe_is_bounded);
  DO_TEST(singleton_boundedness_is_representation_independent);
  DO_TEST(line_is_unbounded_in_every_representation);
  DO_TEST(rectilinear_lattice_is_unbounded);
  DO_TEST(rectilinear_lattice_with_line_is_unbounded);
  DO_TEST(skew_lattice_is_unbounded);
  DO_TEST(skew_lattice_with_line_is_unbounded);
  DO_TEST(embedded_plane_is_unbounded);
  DO_TEST(six_dimensional_singleton_is_bounded);
  DO_TEST(duplicate_points_still_form_bounded_singleton);
  DO_TEST(leading_parameter_makes_grid_unbounded);
  DO_TEST(inconsistent_residues_are_bounded_before_empty_cache_update);
  DO_TEST(copied_inconsistent_residues_resolve_independently);
  DO_TEST(inconsistent_affine_equalities_are_bounded_before_empty_cache_update);
  DO_TEST(compatible_residue_intersections_remain_unbounded);
  DO_TEST(lazy_affine_singletons_are_bounded);
  DO_TEST(boundedness_uses_independent_equalities_and_survives_cache_changes);
  DO_TEST(redundant_equalities_do_not_fix_free_coordinates);
END_MAIN
