/* Test operator==(const Grid&, const Grid&)
   and operator!=(const Grid&, const Grid&).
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

// Grids the same, gr defined by generators and known_gr by congruences.
/*!
  @verifies PPL-SPEC-001251
*/
bool
generator_lattice_equals_congruence_lattice() {
  Variable A(0);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_point(3*A));

  Grid gr(gs);

  Congruence_System known_cgs;
  known_cgs.insert((A %= 0) / 3);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr ***");
  print_congruences(known_gr, "*** known_gr ***");

  return ok;
}

// Grids the same, gr defined by congruences and known_gr by generators.
/*!
  @verifies PPL-SPEC-001251
*/
bool
congruence_lattice_equals_generator_lattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert(A - B %= 0);
  cgs.insert((C %= 0) / 7);

  Grid gr(cgs);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_line(A + B));
  gs.insert(grid_point(B));
  gs.insert(grid_point(7*C));

  Grid known_gr(gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr ***");
  print_congruences(known_gr, "*** known_gr ***");

  return ok;
}

// Grids differ, gr defined by congruences and known_gr by generators.
/*!
  @verifies PPL-SPEC-001251
*/
bool
different_generator_and_congruence_lattices_compare_unequal() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert(A - B %= 0);
  cgs.insert((C %= 0) / 7);

  Grid gr(cgs);

  Grid_Generator_System gs;
  gs.insert(grid_point());
  gs.insert(grid_line(A - B));
  gs.insert(grid_point(B));
  gs.insert(grid_point(7*C, 3));

  Grid known_gr(gs);

  bool ok = (gr != known_gr);

  print_congruences(gr, "*** gr ***");
  print_congruences(known_gr, "*** known_gr ***");

  return ok;
}

// Grids differ by the affine dimension and are defined by points.
/*!
  @verifies PPL-SPEC-001251
*/
bool
different_affine_dimensions_compare_unequal() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_point(0*A));
  gs.insert(grid_point(1*A));

  Grid gr(gs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(0*A + 0*B));
  known_gs.insert(grid_point(1*A + 0*B));
  known_gs.insert(grid_point(0*A + 1*B));

  Grid known_gr(known_gs);

  bool ok = (gr != known_gr);

  print_congruences(gr, "*** gr ***");
  print_congruences(known_gr, "*** known_gr ***");

  return ok;
}

// Where the equality of two grids is decided by comparing the number
// of equalities.
/*!
  @verifies PPL-SPEC-001251
*/
bool
different_equality_counts_compare_unequal() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3);
  gr1.add_constraint(A == 0);

  gr1.minimized_congruences();

  Grid gr2(3);
  gr2.add_congruence(B %= 0);

  gr2.minimized_congruences();

  bool ok = (gr1 != gr2);
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Where the equality of two grids is decided by comparing the number
// of generators.
/*!
  @verifies PPL-SPEC-001251
*/
bool
different_generator_counts_compare_unequal() {
  Variable A(0);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point());

  gr1.minimized_grid_generators();

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point());
  gr2.add_grid_generator(grid_line(A));

  gr2.minimized_grid_generators();

  bool ok = (gr1 != gr2);
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// Where the equality of two grids is decided by comparing the number
// of lines.
/*!
  @verifies PPL-SPEC-001251
*/
bool
different_line_counts_compare_unequal() {
  Variable A(0);
  Variable B(1);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(parameter(B));

  gr1.minimized_grid_generators();

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point());
  gr2.add_grid_generator(grid_line(A));

  gr2.minimized_grid_generators();

  bool ok = (gr1 != gr2);
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// No equalities and no lines, number of congruences and generators
// are the same. But the generators are different.
/*!
  @verifies PPL-SPEC-001251
*/
bool
equal_sized_distinct_parameter_systems_compare_unequal() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(parameter(A));
  gr1.add_grid_generator(parameter(B));
  gr1.add_grid_generator(parameter(C));

  gr1.minimized_grid_generators();

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point());
  gr2.add_grid_generator(parameter(2*A));
  gr2.add_grid_generator(parameter(2*B));
  gr2.add_grid_generator(parameter(2*C));

  gr2.minimized_grid_generators();

  bool ok = (gr1 != gr2);
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// No equalities and no lines, number of congruences and generators
// are the same. But the generators are syntactically the same.
/*!
  @verifies PPL-SPEC-001251
*/
bool
identical_minimized_parameter_systems_compare_equal() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(parameter(A));
  gr1.add_grid_generator(parameter(B));
  gr1.add_grid_generator(parameter(C));

  gr1.minimized_grid_generators();

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point());
  gr2.add_grid_generator(parameter(A));
  gr2.add_grid_generator(parameter(B));
  gr2.add_grid_generator(parameter(C));

  gr2.minimized_grid_generators();

  bool ok = (gr1 == gr2);
  print_congruences(gr1, "*** gr1 ***");
  print_congruences(gr2, "*** gr2 ***");

  return ok;
}

// The same rational coset can be specified by any point translated by an
// integer parameter. Odd periods must have one centered representative, just
// as even periods do; a unit residue shift gives a genuinely different coset.
/*!
  @verifies PPL-SPEC-001251
*/
bool
grid_equality_balances_odd_and_even_rational_cosets() {
  const Variable A(0);
  for (int period : {1, 2, 3, 4, 5})
    for (int divisor : {1, 2, 3})
      for (int point : {-(period + 1)/2, (period + 1)/2})
        for (int shift : {-1, 0, 1}) {
          Grid generators(1, EMPTY);
          generators.add_grid_generator
            (grid_point((point + shift*period)*A, divisor));
          generators.add_grid_generator(parameter(period*A, divisor));
          Grid congruences(1);
          congruences.add_congruence((divisor*A %= point) / period);
          (void) generators.minimized_grid_generators();
          (void) congruences.minimized_grid_generators();
          if (generators != congruences
              || !(generators.minimized_grid_generators()
                   == congruences.minimized_grid_generators())
              || !generators.contains(congruences)
              || !congruences.contains(generators)
              || !generators.OK() || !congruences.OK())
            return false;
          (void) generators.minimized_congruences();
          (void) congruences.minimized_congruences();
          if (!(generators.minimized_congruences()
                == congruences.minimized_congruences()))
            return false;
          if (period != 1) {
            Grid different(1);
            different.add_congruence((divisor*A %= point + 1) / period);
            if (generators == different || generators.contains(different)
                || different.contains(generators) || !different.OK())
              return false;
          }
        }
  return true;
}

// Adding k*q times d*A-2 to the second congruence preserves its residue
// modulo p*q, because the first congruence makes d*A-2 a multiple of p.
// In particular, integral A makes A-B==0 (mod 3) equivalent to 2*A+B==0
// (mod 3). Query only congruences before the first equality comparison.
/*!
  @verifies PPL-SPEC-001251
*/
bool
grid_equality_matches_equivalent_coupled_congruences() {
  const Variable A(0), B(1);
  for (int p : {1, 2})
    for (int q : {3, 4, 5})
      for (int divisor : {1, 2})
        for (int slope : {-3, 1, 2})
          for (int shift : {-1, 1}) {
            Grid first(2), second(2);
            first.add_congruence((divisor*A %= 2) / p);
            second.add_congruence((divisor*A %= 2) / p);
            first.add_congruence
              ((p*divisor*B - slope*divisor*A %= -p - 2*slope) / (p*q));
            second.add_congruence
              ((p*divisor*B + (-slope + shift*q)*divisor*A
                %= -p - 2*slope + 2*shift*q) / (p*q));
            (void) first.minimized_congruences();
            (void) second.minimized_congruences();
            if (first != second
                || !(first.minimized_congruences()
                     == second.minimized_congruences())
                || !first.contains(second) || !second.contains(first)
                || !first.OK() || !second.OK())
              return false;
          }
  return true;
}

/*!
  @verifies PPL-SPEC-001251
*/
bool
grid_equality_preserves_affine_lattices_and_free_directions() {
  const Variable A(0), B(1), C(2);
  for (int period : {2, 3, 4, 5})
    for (int divisor : {1, 2})
      for (int shift : {-1, 1}) {
        for (int slope : {-2, 1}) {
          // (d*A,d*B) = (2,-1) + n*(period,slope).
          Grid generators(2, EMPTY);
          generators.add_grid_generator
            (grid_point((2 + shift*period)*A + (-1 + shift*slope)*B,
                        divisor));
          generators.add_grid_generator
            (parameter(period*A + slope*B, divisor));
          Grid congruences(2);
          congruences.add_congruence((divisor*A %= 2) / period);
          congruences.add_constraint
            (period*divisor*B - slope*divisor*A == -period - 2*slope);
          (void) generators.minimized_grid_generators();
          (void) congruences.minimized_grid_generators();
          if (generators != congruences
              || !generators.contains(congruences)
              || !congruences.contains(generators)
              || !generators.OK() || !congruences.OK())
            return false;
        }
        // The same periodic A with B free and C fixed checks line pivots.
        Grid generators(3, EMPTY);
        generators.add_grid_generator
          (grid_point((2 + shift*period)*A + 3*B + 5*C, divisor));
        generators.add_grid_generator(parameter(period*A, divisor));
        generators.add_grid_generator(grid_line(B));
        Grid congruences(3);
        congruences.add_congruence((divisor*A %= 2) / period);
        congruences.add_constraint(divisor*C == 5);
        (void) generators.minimized_grid_generators();
        (void) congruences.minimized_grid_generators();
        if (generators != congruences
            || !generators.contains(congruences)
            || !congruences.contains(generators)
            || !generators.OK() || !congruences.OK())
          return false;
      }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(generator_lattice_equals_congruence_lattice);
  DO_TEST(congruence_lattice_equals_generator_lattice);
  DO_TEST(different_generator_and_congruence_lattices_compare_unequal);
  DO_TEST(different_affine_dimensions_compare_unequal);
  DO_TEST(different_equality_counts_compare_unequal);
  DO_TEST(different_generator_counts_compare_unequal);
  DO_TEST(different_line_counts_compare_unequal);
  DO_TEST(equal_sized_distinct_parameter_systems_compare_unequal);
  DO_TEST(identical_minimized_parameter_systems_compare_equal);
  DO_TEST(grid_equality_balances_odd_and_even_rational_cosets);
  DO_TEST(grid_equality_matches_equivalent_coupled_congruences);
  DO_TEST(grid_equality_preserves_affine_lattices_and_free_directions);
END_MAIN
