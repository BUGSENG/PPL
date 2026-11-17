/* Test Grid::difference_assign() (a.k.a. Grid::difference_assign()).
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

// Simple grids.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
integer_lattice_minus_even_lattice_is_odd_lattice() {
  Variable A(0);

  Grid gr1(1);
  gr1.add_congruence(A %= 0);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(1);
  gr2.add_congruence((A %= 0) / 2);

  gr1.difference_assign(gr2);

  Grid known_gr(1, EMPTY);
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(3*A));

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// Both universe.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
universe_minus_itself_is_empty() {
  Grid gr1;
  print_congruences(gr1, "*** gr1 ***");
  Grid gr2;

  gr1.difference_assign(gr2);

  Grid known_gr(0, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// First contained in second.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
contained_grid_difference_is_empty() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A - B %= 0) / 3);
  gr1.add_congruence((A %= 0) / 2);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A %= 0);
  gr2.add_congruence(B %= 0);

  gr1.difference_assign(gr2);

  Grid known_gr(2, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// Second contains single equality.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
removing_single_equality_keeps_grid_hull() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence((A - B %= 0) / 3);
  gr1.add_congruence((A %= 0) / 2);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_constraint(A == 5);

  Grid known_gr(gr1);

  gr1.difference_assign(gr2);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// First empty.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
subtracting_empty_grid_is_identity() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);
  gr1.add_congruence(A + 2*B %= 0);

  Grid gr2(2, EMPTY);

  Grid known_gr(gr1);

  gr1.difference_assign(gr2);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// Second empty.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
empty_grid_minus_nonempty_grid_stays_empty() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2, EMPTY);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence(A + 2*B %= 0);

  gr1.difference_assign(gr2);

  Grid known_gr(2, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// More complex example, from generators.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
generator_lattice_difference_changes_parameter_parity() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(grid_point(A - 2*C));
  gr1.add_grid_generator(grid_point(3*B));
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(3, EMPTY);
  gr2.add_grid_generator(grid_point(A));
  gr2.add_grid_generator(grid_point(A + 2*C));
  gr2.add_grid_generator(grid_point(3*A));
  gr2.add_grid_generator(grid_point(A + 3*B));

  gr1.difference_assign(gr2);

  Grid known_gr(3);
  known_gr.add_constraint(2*A + C == 0);
  known_gr.add_congruence((B %= 0) / 3);
  known_gr.add_congruence((A %= 0) / 2);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// Zero dimension grids.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
zero_dimensional_universe_difference_is_empty() {
  Grid gr1(0);

  Grid gr2(0);

  gr1.difference_assign(gr2);

  Grid known_gr(0, EMPTY);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// The smallest resulting grid is the first grid, even though the
// first grid has more points than the second.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
difference_hull_can_equal_larger_original_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(grid_line(A));
  gr1.add_grid_generator(grid_point(B));
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((B %= 0) / 3);

  Grid known_gr(gr1);

  gr1.difference_assign(gr2);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// Simpler example where the resulting grid contains points.

/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
integer_lattice_difference_retains_odd_coordinate_difference() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2, EMPTY);
  gr1.add_grid_generator(grid_point());
  gr1.add_grid_generator(grid_point(A));
  gr1.add_grid_generator(grid_point(B));
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((A - B %= 0) / 2);
  gr2.add_congruence(A %= 0);

  gr1.difference_assign(gr2);

  Grid known_gr(2);
  known_gr.add_congruence((A - B %= 1) / 2);
  known_gr.add_congruence(A %= 0);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// Where the 2-complements of more than one congruence are added to
// the result.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
difference_joins_multiple_congruence_complements() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr1(3);
  gr1.add_congruence((A %= 0) / 2);
  gr1.add_constraint(B == 0);
  gr1.add_constraint(C == 0);
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(3);
  gr2.add_congruence((A + C %= 0) / 4);
  gr2.add_congruence((A + B %= 0) / 4);

  gr1.difference_assign(gr2);

  Grid known_gr(3);
  known_gr.add_congruence((A %= 2) / 4);
  known_gr.add_constraint(B == 0);
  known_gr.add_constraint(C == 0);

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.difference_assign(gr2) ***");

  return ok;
}

// Space dimension exception.
/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
grid_difference_rejects_dimension_mismatch() {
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
    gr1.difference_assign(gr2);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001284
*/
bool
grid_difference_matches(const Grid& source, const Grid& cut,
                        const Grid& expected) {
  const Grid saved_source(source), saved_cut(cut);
  // Exercise both generator-led and minimized-congruence-led histories.
  for (bool minimize_first : {false, true}) {
    Grid actual(source), context(cut);
    if (minimize_first) {
      (void) actual.minimized_congruences();
      (void) context.minimized_grid_generators();
    }
    actual.difference_assign(context);
    if (actual != expected || !actual.OK() || !context.OK()
        || actual.space_dimension() != source.space_dimension()
        || context != saved_cut) {
      print_congruences(actual, "*** grid difference ***");
      print_congruences(expected, "*** independent lattice oracle ***");
      return false;
    }
  }
  return source == saved_source && cut == saved_cut
    && source.OK() && cut.OK() && expected.OK();
}

/*!
  @verifies PPL-SPEC-001284
*/
Grid
rational_affine_lattice() {
  const Variable A(0), B(1);
  Grid result(2, EMPTY);
  result.add_grid_generator(grid_point(3*A - 2*B, 6));
  result.add_grid_generator(parameter(2*A + 4*B, 3));
  return result;
}

/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
index_two_rational_affine_lattice_has_exact_complement_coset() {
  const Variable A(0), B(1);
  const Grid source = rational_affine_lattice();
  Grid cut(2, EMPTY), expected(2, EMPTY);
  cut.add_grid_generator(grid_point(3*A - 2*B, 6));
  cut.add_grid_generator(parameter(4*A + 8*B, 3));
  expected.add_grid_generator(grid_point(7*A + 6*B, 6));
  expected.add_grid_generator(parameter(4*A + 8*B, 3));
  // For p=(1/2,-1/3), u=(2/3,4/3), removing p+2Zu from
  // p+Zu leaves precisely p+u+2Zu.
  return grid_difference_matches(source, cut, expected);
}

/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
index_three_rational_affine_lattice_difference_recovers_its_hull() {
  const Variable A(0), B(1);
  const Grid source = rational_affine_lattice();
  Grid cut(2, EMPTY);
  cut.add_grid_generator(grid_point(3*A - 2*B, 6));
  cut.add_grid_generator(parameter(2*A + 4*B));
  // The remaining cosets p+u+3Zu and p+2u+3Zu have difference u.
  // Their grid hull is p+Zu, although p itself was removed.
  return grid_difference_matches(source, cut, source)
    && cut.relation_with(grid_point(3*A - 2*B, 6))
         .implies(Poly_Gen_Relation::subsumes());
}

/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
rank_two_rational_parity_cut_has_exact_odd_coset() {
  const Variable A(0), B(1);
  Grid source(2, EMPTY);
  source.add_grid_generator(grid_point(3*A + 2*B, 12));
  source.add_grid_generator(parameter(A, 2));
  source.add_grid_generator(parameter(B, 3));
  Grid cut(source), expected(2, EMPTY);
  cut.add_congruence((2*A + 3*B %= 1) / 2);
  expected.add_grid_generator(grid_point(9*A + 2*B, 12));
  expected.add_grid_generator(parameter(A));
  expected.add_grid_generator(parameter(-3*A + 2*B, 6));
  // For p=(1/4,1/6), u=(1/2,0), v=(0,1/3), the cut selects
  // p+ku+lv with k+l even. Its complement has anchor p+u
  // and period basis 2u, v-u.
  return grid_difference_matches(source, cut, expected);
}

/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
continuous_affine_line_minus_a_point_or_lattice_keeps_its_grid_hull() {
  const Variable A(0), B(1);
  Grid source(2, EMPTY), point_cut(2, EMPTY), lattice_cut(2, EMPTY);
  source.add_grid_generator(grid_point(B));
  source.add_grid_generator(grid_line(A + 2*B));
  point_cut.add_grid_generator(grid_point(B));
  lattice_cut.add_grid_generator(grid_point(B));
  lattice_cut.add_grid_generator(parameter(A + 2*B));
  // On B=2A+1 a proper rational grid is a discrete coset. Neither
  // removal leaves a discrete set, so both grid hulls contain the line.
  return grid_difference_matches(source, point_cut, source)
    && grid_difference_matches(source, lattice_cut, source);
}

/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
index_four_rank_two_sublattice_difference_has_full_grid_hull() {
  const Variable A(0), B(1);
  Grid source(2, EMPTY), cut(2, EMPTY);
  source.add_grid_generator(grid_point());
  source.add_grid_generator(parameter(A));
  source.add_grid_generator(parameter(B));
  cut.add_grid_generator(grid_point());
  cut.add_grid_generator(parameter(2*A));
  cut.add_grid_generator(parameter(2*B));
  // Z^2\(2Z)^2 contains (1,0), (0,1), (1,1). Their affine
  // integer combinations generate 0 and both unit periods, hence Z^2.
  return grid_difference_matches(source, cut, source);
}

/*! griddifference1 behavior checks.
 * @verifies PPL-SPEC-001284
 */
bool
noncontained_rational_cut_removes_exactly_the_even_integers() {
  const Variable A(0);
  Grid source(1, EMPTY), cut(1, EMPTY), expected(1, EMPTY);
  source.add_grid_generator(grid_point());
  source.add_grid_generator(parameter(A));
  cut.add_grid_generator(grid_point());
  cut.add_grid_generator(parameter(2*A, 3));
  expected.add_grid_generator(grid_point(A));
  expected.add_grid_generator(parameter(2*A));
  // An integer n is in (2/3)Z iff 3n=2m for an integer m,
  // equivalently n is even. The cut also contains noninteger points.
  return grid_difference_matches(source, cut, expected);
}


/*!
 * @verifies PPL-SPEC-001284
 */
bool
difference_cosets_own_their_representations() {
  for (const Representation rep : {DENSE, SPARSE}) {
    for (const dimension_type dim : {1U, 2U, 8U, 16U}) {
      const Variable a(0);
      for (unsigned kind = 0; kind < 7; ++kind) {
        Congruence_System cs(rep);
        cs.set_space_dimension(dim);
        for (dimension_type i = 0; i < dim; ++i) {
          cs.insert(Variable(i) %= 0);
        }
        if (kind == 4) {
          cs.insert((a %= 0) / 2);
        }
        if (kind == 6) {
          cs.insert(a == 0);
        }
        const Grid entry = kind == 0 ? Grid(dim, EMPTY) : Grid(cs);
        for (unsigned history = 0; history < 3; ++history) {
          Grid actual(entry), expected(entry);
          {
            Grid operand(dim);
            if (kind == 1) {
              operand = Grid(dim, EMPTY);
            }
            else if (kind == 5) {
              operand.add_constraint(a == 0);
            }
            else if (kind == 3) {
              operand.add_congruence((a %= 0) / 2);
            }
            else if (kind != 2) {
              operand.add_congruence((a %= 1) / 2);
            }
            if (kind == 2) {
              expected = Grid(dim, EMPTY);
            }
            else if (kind == 3) {
              // Z minus 2Z is the odd coset; all other factors stay Z.
              expected.add_congruence((a %= 1) / 2);
            }
            if (history != 0) {
              actual.minimized_congruences();
              actual.minimized_grid_generators();
              operand.minimized_congruences();
              operand.minimized_grid_generators();
            }
            if (history == 2) {
              actual.add_congruence(a %= 0);
            }
            const Grid operand_copy(operand);
            actual.difference_assign(operand);
            if (operand != operand_copy) {
              return false;
            }
          }
          if (actual != expected || !actual.OK()
              || actual.space_dimension() != dim) {
            return false;
          }
          Grid independent(actual);
          actual.difference_assign(actual);
          if (!actual.is_empty() || !actual.OK() || independent != expected) {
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
  DO_TEST(difference_cosets_own_their_representations);
  DO_TEST(integer_lattice_minus_even_lattice_is_odd_lattice);
  DO_TEST(universe_minus_itself_is_empty);
  DO_TEST(contained_grid_difference_is_empty);
  DO_TEST(removing_single_equality_keeps_grid_hull);
  DO_TEST(subtracting_empty_grid_is_identity);
  DO_TEST(empty_grid_minus_nonempty_grid_stays_empty);
  DO_TEST(generator_lattice_difference_changes_parameter_parity);
  DO_TEST(zero_dimensional_universe_difference_is_empty);
  DO_TEST(difference_hull_can_equal_larger_original_grid);
  DO_TEST(integer_lattice_difference_retains_odd_coordinate_difference);
  DO_TEST(difference_joins_multiple_congruence_complements);
  DO_TEST(grid_difference_rejects_dimension_mismatch);
  DO_TEST(index_two_rational_affine_lattice_has_exact_complement_coset);
  DO_TEST(index_three_rational_affine_lattice_difference_recovers_its_hull);
  DO_TEST(rank_two_rational_parity_cut_has_exact_odd_coset);
  DO_TEST(continuous_affine_line_minus_a_point_or_lattice_keeps_its_grid_hull);
  DO_TEST(index_four_rank_two_sublattice_difference_has_full_grid_hull);
  DO_TEST(noncontained_rational_cut_removes_exactly_the_even_integers);
END_MAIN
