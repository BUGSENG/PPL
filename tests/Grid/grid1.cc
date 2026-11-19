/* Test reduction and conversion of grids created from generators.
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

// add_grid_generator, one variable.
/*! @verifies PPL-SPEC-001273 */
bool
two_integer_points_generate_scalar_integrality() {
  Variable A(0);

  Grid_Generator_System gs;
  gs.insert(grid_point(A));

  Grid gr(gs);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generator(grid_point(2*A));

  Congruence_System known_cgs;
  known_cgs.insert(A %= 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.add_grid_generator(grid_point(2*A)) ***");

  return ok;
}

// add_grid_generator, two variables.
/*! @verifies PPL-SPEC-001273 */
bool
point_insertion_generates_integral_vertical_sequence() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_point(A + B));

  Grid gr(gs);
  print_generators(gr, "*** gr ***");

  Grid_Generator g(grid_point(A + 2*B));
  gr.add_grid_generator(g);

  Congruence_System known_cgs;
  known_cgs.insert( 0*A + 0*B %= -1);
  known_cgs.insert((  A + 0*B %=  1) / 0);
  known_cgs.insert( 0*A + 1*B %=  1);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generator(g) ***");

  return ok;
}

// add_grid_generators
/*! @verifies PPL-SPEC-001271 */
bool
join_generator_system_with_vertical_line() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs;
  gs.insert(grid_line(0*A +   B));
  gs.insert(grid_point(3*A + 4*B));
  gs.insert(grid_point(9*A + 0*B));

  Grid gr(2, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_line(0*A +   B));
  known_gs.insert(grid_point(3*A + 4*B));
  known_gs.insert(grid_point(9*A + 0*B));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
rational_point_line_and_parameters_match_redundant_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(4*A -   B + 0*C, 3));
  gs.insert(grid_line(2*A + 3*B + 0*C));
  gs.insert(grid_point(4*A + 0*B + 0*C, 3));
  gs.insert(grid_point(4*A -   B +   C, 3));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert(( 0*A + 0*B + 0*C %= -2) / 2);
  known_cgs.insert((-9*A + 6*B + 0*C %= 14) / 2);
  known_cgs.insert(( 0*A - 0*B + 6*C %=  0) / 2);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
two_independent_lines_leave_one_affine_equality() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(-1*A + 4*B + 3*C, 2));
  gs.insert(grid_line( 3*A + 2*B - 4*C));
  gs.insert(grid_line( 0*A + 0*B - 2*C));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert(0*A + 0*B + 0*C %= -1);
  known_cgs.insert((-2*A + 3*B + 0*C %= 7) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
rational_point_lattice_with_free_axis_has_periodic_normals() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(-1*A + 4*B +  3*C, 2));
  gs.insert(grid_point( 2*A + 6*B -    C, 2));
  gs.insert(grid_point(-1*A + 9*B +  7*C, 2));
  gs.insert(grid_line( 0*A + 0*B -  2*C));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((  0*A + 0*B + 0*C %=  15) / 15);
  known_cgs.insert((-10*A + 0*B + 0*C %=   5) / 15);
  known_cgs.insert((  4*A - 6*B + 0*C %= -14) / 15);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
skew_parameter_and_line_retain_affine_plane() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(-1*A + 4*B + 3*C, 2));
  gs.insert(grid_line( 2*A +   B - 2*C));
  gs.insert(grid_point(-1*A + 9*B + 7*C, 2));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert(( 0*A + 0*B + 0*C %= -10) / 10);
  known_cgs.insert((-2*A + 4*B + 0*C %=   9) / 10);
  known_cgs.insert(( 7*A - 4*B + 5*C %=  -4) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
coordinate_point_differences_generate_integer_lattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(A));
  gs.insert(grid_point(2*A));
  gs.insert(grid_point(A + B));
  gs.insert(grid_point(A + C));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert(A %= 0);
  known_cgs.insert(B %= 0);
  known_cgs.insert(C %= 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
vertical_point_sequence_preserves_fixed_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(A +   B));
  gs.insert(grid_point(A + 2*B));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((A %= 1) / 0);
  known_cgs.insert(B %= 0);
  known_cgs.insert((C %= 0) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
adding_transverse_point_extends_vertical_lattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(A +   B + 0*C));
  gs.insert(grid_point(A + 2*B + 0*C));
  gs.insert(grid_point(A +   B +   C));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((A %=  1) / 0);
  known_cgs.insert(B %= 0);
  known_cgs.insert(C %= 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
rational_anchor_and_two_lines_span_affine_plane() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(0*A + 7*B + 0*C, 3));
  gs.insert(grid_line(3*A + 2*B + 0*C));
  gs.insert(grid_line(0*A + 0*B +   C));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert(( 0*A + 0*B + 0*C %= -1) / 1);
  known_cgs.insert((-2*A + 3*B + 0*C %=  7) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
quarter_rational_anchor_and_lines_have_fractional_normal() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(-1*A + 0*B + 3*C, 4));
  gs.insert(grid_line( 3*A + 2*B + 0*C));
  gs.insert(grid_line( 0*A + 0*B +   C));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((-4*A + 6*B + 0*C %= 1) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

// Empty grid, one dimension.
/*!
  \brief Check construct one dimensional empty grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001242
*/
bool
construct_one_dimensional_empty_grid() {
  Grid gr(1, EMPTY);

  Grid known_gr(1, EMPTY);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr(1, EMPTY) ***");

  return ok;
}

// Empty grid, many dimensions.
/*!
  \brief Check construct high dimensional empty grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001242
*/
bool
construct_high_dimensional_empty_grid() {
  Grid gr(112, EMPTY);

  Grid known_gr(112, EMPTY);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr(112, EMPTY) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
dependent_lines_preserve_fixed_rational_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point( -A + 0*B + 3*C, 4));
  gs.insert(grid_line(0*A + 2*B + 0*C));
  gs.insert(grid_line(0*A + 4*B + 0*C));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((4*A + 0*B + 0*C %= -1) / 0);
  known_cgs.insert((0*A + 0*B + 4*C %=  3) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
rational_extra_points_change_diagonal_lattice_period() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(   A));
  gs.insert(grid_point( 2*A +    B));
  gs.insert(grid_point(12*A + 11*B));
  gs.insert(grid_point(10*A + 12*B));
  gs.insert(grid_point( 2*A + 33*B, 2));
  gs.insert(grid_point( 4*A + 35*B, 2));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((C %= 0) / 0);
  known_cgs.insert((-2*A + 2*B %= 1) / 3);
  known_cgs.insert(( 3*A %= 0) / 3);
  known_cgs.insert(( 0*A %= 3) / 3);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
rational_point_line_and_parameters_match_simplified_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(4*A -   B + 0*C, 3));
  gs.insert(grid_line(2*A + 3*B));
  gs.insert(grid_point(4*A            , 3));
  gs.insert(grid_point(4*A -   B +   C, 3));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((-9*A + 6*B + 0*C %= 0) / 2);
  known_cgs.insert((             6*C %= 0) / 2);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

// Universe grid, one dimension.
/*!
  \brief Check construct one dimensional universe grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001242
*/
bool
construct_one_dimensional_universe_grid() {
  Grid gr(1);

  Grid known_gr(1);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr(1) ***");

  return ok;
}

// Universe grid, many dimensions.
/*!
  \brief Check construct high dimensional universe grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001242
*/
bool
construct_high_dimensional_universe_grid() {
  Grid gr(21);

  Grid known_gr(21);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(21) ***");

  return ok;
}

// Universe grid, zero dimensions.
/*!
  \brief Check construct zero dimensional universe grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001242
*/
bool
construct_zero_dimensional_universe_grid() {
  Grid gr(0);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr(0) ***");

  return ok;
}

// Using large values for the coordinates
/*! @verifies PPL-SPEC-001271 */
bool
large_rational_point_coordinates_generate_exact_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(-9933*A + 2000*B + 3953*C, 9113));
  gs.insert(grid_point(    0*A +    0*B + 8888*C, 7302));
  gs.insert(grid_point(   29*A +   23*B + 1111*C, 1010));
  gs.insert(grid_point( 2394*A + 7273*B +    0*C,   30));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;

  // Create coefficients with string constructors as they're too big
  // for the long type.

  // 37315344498526  0  0  0  congruence, modulus = 37315344498526
  // 0  343455281759218112380  0  0  congruence, modulus = 37315344498526
  // 0  -133815138923073144612  223892066991156  0  congruence, modulus = 37315344498526
  // -22220  -31385495955559489171  93798931757298  18255  congruence, modulus = 37315344498526

  Coefficient* tem1 = new Coefficient("37315344498526");
  known_cgs.insert((     0*A +     0*B +     0*C %= -*tem1) / *tem1);

  Coefficient* tem2 = new Coefficient("343455281759218112380");
  known_cgs.insert(( *tem2*A +     0*B +     0*C %= 0) / *tem1);
  delete tem2;

  tem2 = new Coefficient("-133815138923073144612");
  Coefficient* tem3 = new Coefficient("223892066991156");
  known_cgs.insert(( *tem2*A + *tem3*B +     0*C %= 0) / *tem1);
  delete tem2; delete tem3;

  tem2 = new Coefficient("-31385495955559489171");
  tem3 = new Coefficient("93798931757298");
  known_cgs.insert(( *tem2*A + *tem3*B + 18255*C %= 22220) / *tem1);
  delete tem1; delete tem2; delete tem3;


  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  //print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

// Using large values for the coefficients.
/*! @verifies PPL-SPEC-001271 */
bool
large_line_coefficients_generate_exact_affine_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(-93*A +   0*B +  39*C, 113));
  gs.insert(grid_line( 29*A +  23*B + 111*C));
  gs.insert(grid_point(117*A + 200*B +  88*C, 33));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((       0*A +       0*B +      0*C %=  280730) / 280730);
  known_cgs.insert((  -85767*A +  108141*B +      0*C %=   70587) / 280730);
  known_cgs.insert((-2309489*A + 1557137*B + 280730*C %= 1997619) / 0);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
rational_parameter_lattice_matches_redundant_periods() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid_Generator_System gs;
  gs.insert(grid_point( 3*A +   B + 0*C, 4));
  gs.insert(grid_point(11*A + 2*B + 0*C, 4));
  gs.insert(grid_point( 3*A + 6*B + 0*C, 4));
  gs.insert(grid_point( 3*A +   B + 2*C, 4));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert(( 0*A +  0*B +  0*C %= -40) / 40);
  known_cgs.insert((20*A +  0*B +  0*C %=  15) / 40);
  known_cgs.insert((-4*A + 32*B +  0*C %=   5) / 40);
  known_cgs.insert(( 0*A +  0*B + 80*C %=   0) / 40);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001271 */
bool
rational_parameter_lattice_matches_simplified_periods() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid_Generator_System gs;
  gs.insert(grid_point( 3*A +   B + 0*C, 4));
  gs.insert(grid_point(11*A + 2*B + 0*C, 4));
  gs.insert(grid_point( 3*A + 6*B + 0*C, 4));
  gs.insert(grid_point( 3*A +   B + 2*C, 4));

  Grid gr(3, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((20*A +  0*B        %= 15) / 40);
  known_cgs.insert((-4*A + 32*B        %=  5) / 40);
  known_cgs.insert((              80*C %=  0) / 40);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

// add_grid_generators, with more rows than columns.
/*! @verifies PPL-SPEC-001271 */
bool
generator_system_with_more_rows_than_columns() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid_Generator_System gs;
  gs.insert(grid_point(3*A + 7*B - 2*C + 3*D));
  gs.insert(grid_point(0*A + 0*B +   C +   D));
  gs.insert(grid_point(3*A + 4*B + 2*C + 0*D));
  gs.insert(grid_point(3*A + 2*B +   C + 2*D));
  gs.insert(grid_point(9*A + 0*B + 4*C +   D));

  Grid gr(4, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((  9*A +   0*B +  0*C + 0*D %=   0) / 27);
  known_cgs.insert((-18*A +  27*B +  0*C + 0*D %=   0) / 27);
  known_cgs.insert((-90*A + 135*B + 27*C + 0*D %=  27) / 27);
  known_cgs.insert((-17*A +  25*B +  6*C +   D %=   7) / 27);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

// Example from Muller-Olm and Seidl SAS 2005 paper
/*! @verifies PPL-SPEC-001271 */
bool
documented_procedure_point_lattice_matches_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  Grid_Generator_System gs;
  gs.insert(grid_point(2*A + 0*B));
  gs.insert(grid_point(30*A + 36*B));
  gs.insert(grid_point(450*A + 564*B));

  Grid gr(2, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.add_grid_generators(gs);

  Congruence_System known_cgs;
  known_cgs.insert((A %= 2) / 28);
  known_cgs.insert((B %= 0) / 12);

  Grid known_gr(known_cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_grid_generators(gs) ***");

  return ok;
}

// A generator system with only a line.
/*!
  \brief Check generator system without point is rejected.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
generator_system_without_point_is_rejected() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_line(0*A + 2*B + 0*C));

  try {
    Grid gr(gs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// A generator system containing a parameter.
/*!
  \brief Check mixed line and parameter generators preserve discrete axis.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001246
*/
bool
mixed_line_and_parameter_generators_preserve_discrete_axis() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(0*C));
  gs.insert(grid_line(A));
  gs.insert(grid_line(B));
  gs.insert(parameter(-C));

  Grid gr(gs);

  Grid known_gr(3);
  known_gr.add_congruence(C %= 0);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr(gs) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(two_integer_points_generate_scalar_integrality);
  DO_TEST(point_insertion_generates_integral_vertical_sequence);
  DO_TEST(join_generator_system_with_vertical_line);
  DO_TEST(rational_point_line_and_parameters_match_redundant_congruences);
  DO_TEST(two_independent_lines_leave_one_affine_equality);
  DO_TEST(rational_point_lattice_with_free_axis_has_periodic_normals);
  DO_TEST(skew_parameter_and_line_retain_affine_plane);
  DO_TEST(coordinate_point_differences_generate_integer_lattice);
  DO_TEST(vertical_point_sequence_preserves_fixed_coordinates);
  DO_TEST(adding_transverse_point_extends_vertical_lattice);
  DO_TEST(rational_anchor_and_two_lines_span_affine_plane);
  DO_TEST(quarter_rational_anchor_and_lines_have_fractional_normal);
  DO_TEST(construct_one_dimensional_empty_grid);
  DO_TEST(construct_high_dimensional_empty_grid);
  DO_TEST(dependent_lines_preserve_fixed_rational_coordinates);
  DO_TEST(rational_extra_points_change_diagonal_lattice_period);
  DO_TEST(rational_point_line_and_parameters_match_simplified_congruences);
  DO_TEST(construct_one_dimensional_universe_grid);
  DO_TEST(construct_high_dimensional_universe_grid);
  DO_TEST(construct_zero_dimensional_universe_grid);
#ifndef PPL_NATIVE_INTEGERS
  // The oracle exceeds bounded widths; unchecked arithmetic does not
  // promise the overflow exception required by DO_TEST_F64.
  DO_TEST_F64(large_rational_point_coordinates_generate_exact_congruences);
#endif
  DO_TEST_F32(large_line_coefficients_generate_exact_affine_constraints);
  DO_TEST(rational_parameter_lattice_matches_redundant_periods);
  DO_TEST(rational_parameter_lattice_matches_simplified_periods);
  DO_TEST_F8(generator_system_with_more_rows_than_columns);
  DO_TEST_F8(documented_procedure_point_lattice_matches_congruences);
  DO_TEST(generator_system_without_point_is_rejected);
  DO_TEST(mixed_line_and_parameter_generators_preserve_discrete_axis);
END_MAIN
