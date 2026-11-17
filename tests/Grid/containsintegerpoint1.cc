/* Test Grid::contains_integer_point().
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
#include <iostream>

namespace {

// Empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
empty_grid_contains_no_integer_point() {
  Grid gr(7, EMPTY);

  bool ok = (!gr.contains_integer_point());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_empty_contains_no_integer_point() {

  Grid gr(0, EMPTY);

  bool ok = (!gr.contains_integer_point());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Zero dimension universe.
/*!
  @verifies PPL-SPEC-001249
*/
bool
zero_dimensional_universe_contains_integer_point() {
  Grid gr(0);

  bool ok = (gr.contains_integer_point());

  print_congruences(gr, "*** gr ***");

  return ok;
}

// Point.
/*!
  @verifies PPL-SPEC-001249
*/
bool
integral_singleton_feasibility_is_representation_independent() {
  Variable A(0);
  Variable B(1);

  Grid gr_gs_min(2, EMPTY);
  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B));
  print_congruences(gr_gs_min, "*** gr_gs_min ***");

  Grid gr_gs_needs_min(2, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B));

  Grid gr_cgs_needs_min(2);
  gr_cgs_needs_min.add_constraint(A == 3);
  gr_cgs_needs_min.add_constraint(B == 2);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (gr_gs_min.contains_integer_point())
    && (gr_gs_needs_min.contains_integer_point())
    && (gr_cgs_needs_min.contains_integer_point());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Line.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rational_offset_line_has_no_integer_point() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B, 5));
  gr_gs_min.add_grid_generator(grid_line(C));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B, 5));
  gr_gs_needs_min.add_grid_generator(grid_line(C));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_constraint(5*A == 3);
  gr_cgs_needs_min.add_constraint(5*B == 2);

  Grid gr_cgs_min(3);
  gr_cgs_min.add_constraint(5*A == 3);
  gr_cgs_min.add_constraint(5*B == 2);
  // Minimize the congruences.
  gr_cgs_min.minimized_congruences();

  // Grids gr_gs_min, gr_gs_needs_min, gr_cgs_needs_min and gr_cgs_min
  // are the same grids.

  bool ok = (!gr_gs_min.contains_integer_point())
    && (!gr_gs_needs_min.contains_integer_point())
    && (!gr_cgs_needs_min.contains_integer_point())
    && (!gr_cgs_min.contains_integer_point());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");
  print_congruences(gr_cgs_min, "*** gr_cgs_min ***");

  return ok;
}

// Rectilinear.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rational_rectilinear_lattice_has_no_integer_point() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B, 5));
  gr_gs_min.add_grid_generator(grid_point(3*A + B, 5));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B, 5));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + B, 5));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_constraint(5*A == 3);
  gr_cgs_needs_min.add_congruence(5*B %= 0);
  gr_cgs_needs_min.add_constraint(C == 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (!gr_gs_min.contains_integer_point())
    && (!gr_gs_needs_min.contains_integer_point())
    && (!gr_cgs_needs_min.contains_integer_point());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Rectilinear with lines.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rectilinear_lattice_with_line_contains_integer_point() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr_gs_min(3, EMPTY);
  gr_gs_min.add_grid_generator(grid_point(3*A + 2*B, 3));
  gr_gs_min.add_grid_generator(grid_point(3*A + B, 3));
  gr_gs_min.add_grid_generator(grid_line(C));

  Grid gr_gs_needs_min(3, EMPTY);
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + 2*B, 3));
  gr_gs_needs_min.add_grid_generator(grid_point(3*A + B, 3));
  gr_gs_needs_min.add_grid_generator(grid_line(C));

  Grid gr_cgs_needs_min(3);
  gr_cgs_needs_min.add_constraint(A == 1);
  gr_cgs_needs_min.add_congruence(3*B %= 0);

  // Grids gr_gs_min, gr_gs_needs_min and gr_cgs_needs_min are the
  // same grids.

  bool ok = (gr_gs_min.contains_integer_point())
    && (gr_gs_needs_min.contains_integer_point())
    && (gr_cgs_needs_min.contains_integer_point());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Skew.
/*!
  @verifies PPL-SPEC-001249
*/
bool
skew_lattice_contains_integer_point() {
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

  bool ok = (gr_gs_min.contains_integer_point())
    && (gr_gs_needs_min.contains_integer_point())
    && (gr_cgs_needs_min.contains_integer_point());

  print_congruences(gr_gs_min, "*** gr_gs_min ***");
  print_congruences(gr_gs_needs_min, "*** gr_gs_needs_min ***");
  print_congruences(gr_cgs_needs_min, "*** gr_cgs_needs_min ***");

  return ok;
}

// Empty.
/*!
  @verifies PPL-SPEC-001249
*/
bool
inconsistent_equalities_exclude_integer_points() {
  Variable A(0);

  Grid gr(3);
  gr.add_constraint(A == 1);
  gr.add_constraint(A == 2);

  bool ok = (!gr.contains_integer_point());

  print_congruences(gr, "*** gr ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001249
*/
bool
integer_feasibility_query_preserves_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence(4*A %= 0);

  Grid gr_copy = gr;

  bool ok = (gr.contains_integer_point() && gr == gr_copy);

  print_congruences(gr, "*** gr ***");
  print_congruences(gr_copy, "*** gr_copy ***");

  return ok;
}

// Integer feasibility is a Diophantine condition, not point-coordinate rounding.
/*!
  @verifies PPL-SPEC-001249
*/
bool
scalar_integer_feasibility_obeys_diophantine_residues() {
  Variable A(0);
  const struct {
    int numerator;
    int divisor;
    int step;
    bool feasible;
  } cases[] = {
    {1, 2, 3, true}, {-1, 2, 3, true}, {1, 3, 2, true}, {1, 2, 2, false}
  };
  for (const auto& test : cases) {
    Grid gr(1, EMPTY);
    gr.add_grid_generator(grid_point(test.numerator*A, test.divisor));
    gr.add_grid_generator(parameter(test.step*A, test.divisor));
    const Grid saved(gr);
    if (gr.contains_integer_point() != test.feasible
        || gr.contains_integer_point() != test.feasible || gr != saved) {
      return false;
    }
  }
  return true;
}

// Compatible coprime residues have the integer witness (2,1).
/*!
  @verifies PPL-SPEC-001249
*/
bool
coprime_shared_parameter_residues_admit_integer_witness() {
  Variable A(0);
  Variable B(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point(3*A + 2*B, 6));
  source.add_grid_generator(parameter(9*A + 4*B, 6));
  const Grid saved(source);
  Grid congruence_history(source);
  congruence_history.minimized_congruences();
  Grid both_history(congruence_history);
  both_history.minimized_grid_generators();
  Grid witness(2, EMPTY);
  witness.add_grid_generator(grid_point(2*A + B));
  return source.contains_integer_point()
    && congruence_history.contains_integer_point()
    && both_history.contains_integer_point()
    && source.contains(witness) && source == saved
    && congruence_history == saved && both_history == saved;
}

// Each coordinate attains integers, but A-B=1/2 excludes an integer tuple.
/*!
  @verifies PPL-SPEC-001249
*/
bool
incompatible_coordinate_parities_exclude_integer_tuple() {
  Variable A(0);
  Variable B(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point(A, 2));
  source.add_grid_generator(parameter(A + B, 2));
  const Grid saved(source);
  Grid a_integral_witness(2, EMPTY);
  a_integral_witness.add_grid_generator(grid_point(2*A + B, 2));
  Grid b_integral_witness(2, EMPTY);
  b_integral_witness.add_grid_generator(grid_point(A, 2));
  bool ok = (!source.contains_integer_point()
             && source.contains(a_integral_witness)
             && source.contains(b_integral_witness));
  source.minimized_congruences();
  source.minimized_grid_generators();
  return ok && !source.contains_integer_point() && source == saved;
}

// Free continuous support can supply integrality, but not change a fixed sum.
/*!
  @verifies PPL-SPEC-001249
*/
bool
continuous_support_preserves_fixed_sum_integrality_obstruction() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Grid feasible(3, EMPTY);
  feasible.add_grid_generator(grid_point(A + B, 6));
  feasible.add_grid_generator(parameter(A + B, 3));
  feasible.add_grid_generator(grid_line(A - B));
  feasible.add_grid_generator(grid_line(C));
  Grid witness(3, EMPTY);
  witness.add_grid_generator(grid_point(A + 2*C));
  Grid impossible(3, EMPTY);
  impossible.add_grid_generator(grid_point(A + B, 6));
  impossible.add_grid_generator(parameter(A + B));
  impossible.add_grid_generator(grid_line(A - B));
  impossible.add_grid_generator(grid_line(C));
  // Feasible sums are (1+2*n)/3, including 1.  Impossible sums are
  // 1/3+2*n, which are never integral; the independent C line cannot help.
  const Grid saved_feasible(feasible);
  const Grid saved_impossible(impossible);
  return feasible.contains_integer_point() && feasible.contains(witness)
    && !impossible.contains_integer_point()
    && feasible == saved_feasible && impossible == saved_impossible;
}

// New congruences after cached generators distinguish half, odd, and no points.
/*!
  @verifies PPL-SPEC-001249
*/
bool
pending_congruences_distinguish_half_odd_and_empty_lattices() {
  Variable A(0);
  Variable B(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point());
  source.add_grid_generator(parameter(A, 2));
  source.add_grid_generator(grid_line(B));
  source.minimized_congruences();
  source.minimized_grid_generators();
  const Grid saved(source);
  Grid odd(source);
  odd.add_congruence((A %= 1) / 2);
  Grid known_odd(2, EMPTY);
  known_odd.add_grid_generator(grid_point(A));
  known_odd.add_grid_generator(parameter(2*A));
  known_odd.add_grid_generator(grid_line(B));
  Grid half(source);
  half.add_congruence((2*A %= 1) / 2);
  Grid known_half(2, EMPTY);
  known_half.add_grid_generator(grid_point(A, 2));
  known_half.add_grid_generator(parameter(A));
  known_half.add_grid_generator(grid_line(B));
  Grid empty(source);
  empty.add_congruence((A %= 0) / 2);
  empty.add_congruence((A %= 1) / 2);
  bool ok = (odd.contains_integer_point() && !half.contains_integer_point()
             && !empty.contains_integer_point());
  return ok && odd == known_odd && half == known_half && empty.is_empty()
    && source == saved && source.contains_integer_point();
}

// On a rational line, gcd(3,2)=1 makes 3*A-2*B integral sufficient.
/*!
  @verifies PPL-SPEC-001249
*/
bool
rational_line_integer_feasibility_uses_coprime_normal() {
  Variable A(0);
  Variable B(1);
  const struct {
    int a;
    int b;
    bool feasible;
    int witness_a;
    int witness_b;
  } cases[] = {
    {2, 3, true, 0, 0}, {3, 2, false, 0, 0},
    {2, 0, true, 1, 1}, {-2, 0, true, -1, -1}
  };
  for (const auto& test : cases) {
    Grid gr(2, EMPTY);
    gr.add_grid_generator(grid_point(test.a*A + test.b*B, 6));
    gr.add_grid_generator(grid_line(2*A + 3*B));
    const Grid saved(gr);
    if (gr.contains_integer_point() != test.feasible || gr != saved) {
      return false;
    }
    if (test.feasible) {
      Grid witness(2, EMPTY);
      witness.add_grid_generator(grid_point(test.witness_a*A + test.witness_b*B));
      if (!gr.contains(witness)) {
        return false;
      }
    }
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(empty_grid_contains_no_integer_point);
  DO_TEST(zero_dimensional_empty_contains_no_integer_point);
  DO_TEST(zero_dimensional_universe_contains_integer_point);
  DO_TEST(integral_singleton_feasibility_is_representation_independent);
  DO_TEST(rational_offset_line_has_no_integer_point);
  DO_TEST(rational_rectilinear_lattice_has_no_integer_point);
  DO_TEST(rectilinear_lattice_with_line_contains_integer_point);
  DO_TEST(skew_lattice_contains_integer_point);
  DO_TEST(inconsistent_equalities_exclude_integer_points);
  DO_TEST(integer_feasibility_query_preserves_grid);
  DO_TEST(scalar_integer_feasibility_obeys_diophantine_residues);
  DO_TEST(coprime_shared_parameter_residues_admit_integer_witness);
  DO_TEST(incompatible_coordinate_parities_exclude_integer_tuple);
  DO_TEST(continuous_support_preserves_fixed_sum_integrality_obstruction);
  DO_TEST(pending_congruences_distinguish_half_odd_and_empty_lattices);
  DO_TEST(rational_line_integer_feasibility_uses_coprime_normal);
END_MAIN
