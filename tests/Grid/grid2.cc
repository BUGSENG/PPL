/* Test reduction and conversion of grids created from congruences.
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

// add_congruence, one dimension.
/*!
  \brief Check scalar even congruence generates even parameter.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
scalar_even_congruence_generates_even_parameter() {
  Variable A(0);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);

  Grid gr(cgs);

  Congruence cg(A %= 0);
  print_congruences(gr, "*** gr ***");
  gr.add_congruence(cg);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(0*A));
  known_gs.insert(grid_point(2*A));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruence(cg) ***");

  return ok;
}

// add_congruence, two dimensions.
/*!
  \brief Check shifted coupled congruence generates rational grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
shifted_coupled_congruence_generates_rational_grid() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A - 3*B %= 4) / 5);

  Grid gr(cgs);

  Congruence cg((2*A - B %= 3) / 4);
  print_congruences(gr, "*** gr ***");
  gr.add_congruence(cg);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(0*A - 15*B, 5));
  known_gs.insert(grid_point(  A + 27*B, 5));
  known_gs.insert(grid_point(0*A + 85*B, 5));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruence(cg) ***");

  return ok;
}

// add_congruences, one dimension.
/*!
  \brief Check add scalar modulus three system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
add_scalar_modulus_three_system() {
  Variable A(0);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 3);

  Grid gr(1);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(0*A));
  known_gs.insert(grid_point(3*A));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

// add_congruences, one dimension with factors.
/*!
  \brief Check add shifted scalar modulus three system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
add_shifted_scalar_modulus_three_system() {
  Variable A(0);

  Congruence_System cgs;
  cgs.insert((A %= 7) / 3);

  Grid gr(1);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(1*A));
  known_gs.insert(grid_point(4*A));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

// add_congruences, two dimensions.
/*!
  \brief Check add coupled difference period system.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
add_coupled_difference_period_system() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A - B %= 0) / 3);

  Grid gr(2);
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point());
  known_gs.insert(grid_point(3*A));
  known_gs.insert(grid_point(3*B));
  known_gs.insert(grid_line(A + B));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

/*!
  \brief Check coupled integrality congruences generate integer coordinates.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
coupled_integrality_congruences_generate_integer_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert(A %= 0);
  cgs.insert(A + B %= 0);
  cgs.insert(A + B + C %= 0);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point());
  known_gs.insert(grid_point(A));
  known_gs.insert(grid_point(B));
  known_gs.insert(grid_point(C));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

/*!
  \brief Check negative coefficient congruences generate normalized
  parameters.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
negative_coefficient_congruences_generate_normalized_parameters() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert(  -A %= 64);
  cgs.insert(-6*A +   B + 0*C %= -8);
  cgs.insert( 3*A + 2*B +   C %= -4);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point());
  known_gs.insert(grid_point(A));
  known_gs.insert(grid_point(B));
  known_gs.insert(grid_point(C));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

// Adding a false equality.
/*!
  \brief Check false constant equality makes congruence grid empty.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
false_constant_equality_makes_congruence_grid_empty() {
  Variable A(0);

  Congruence_System cgs;
  cgs.insert((0*A %= -1) / 0);
  cgs.insert((  A %= -1) / 2);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid known_gr(3, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
 }

/*!
  \brief Check independent even coordinates generate rectilinear lattice.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
independent_even_coordinates_generate_rectilinear_lattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A         %= 0) / 2);
  cgs.insert((    B     %= 0) / 2);
  cgs.insert((A + B + C %= 0) / 2);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point());
  known_gs.insert(grid_point(2*A));
  known_gs.insert(grid_point(2*B));
  known_gs.insert(grid_point(2*C));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

/*!
  \brief Check coupled modulus five rows generate shifted lattice.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
coupled_modulus_five_rows_generate_shifted_lattice() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + 2*B +   C %= -2) / 5);
  cgs.insert((    3*B       %=  0) / 5);
  cgs.insert((      B       %=  0) / 5);
  cgs.insert((          3*C %= -4) / 5);
  cgs.insert((    3*B +   C %= -3) / 5);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(  A       - 3*C));
  known_gs.insert(grid_point(6*A       - 3*C));
  known_gs.insert(grid_point(  A + 5*B - 3*C));
  known_gs.insert(grid_point(  A       + 2*C));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

/*!
  \brief Check fractional coordinate and coupled modulus five rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
fractional_coordinate_and_coupled_modulus_five_rows() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((3*A           %= -2) / 5);
  cgs.insert((      B + 2*C %=  0) / 5);
  cgs.insert((    2*B + 3*C %= -3) / 5);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(-2*A -  3*B - 6*C, 3));
  known_gs.insert(grid_point( 3*A -  3*B - 6*C, 3));
  known_gs.insert(grid_point(-2*A + 12*B - 6*C, 3));
  known_gs.insert(grid_point(-2*A -  3*B + 9*C, 3));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

/*!
  \brief Check coordinate equalities generate single point.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
coordinate_equalities_generate_single_point() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 1) / 0);
  cgs.insert((B %= 1) / 0);
  cgs.insert((C %= 1) / 0);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(A + B + C));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

/*!
  \brief Check fixed coordinate and integrality generate point sequence.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
fixed_coordinate_and_integrality_generate_point_sequence() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 1) / 0);
  cgs.insert(B %= 1);
  cgs.insert((C %= 1) / 0);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(A + C));
  known_gs.insert(grid_point(A + B + C));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

// An empty grid constructed from congruences.
/*!
  \brief Check incompatible equal modulus residues make grid empty.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
incompatible_equal_modulus_residues_make_grid_empty() {
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((C %= 2) / 5);
  cgs.insert((C %= 3) / 5);

  Grid gr(3);
  print_congruences(gr, "*** gr ***");
  gr.add_congruences(cgs);

  Grid known_gr(3, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

// Adding a congruence system with a capacity larger than the capacity
// of the existing system.
/*!
  \brief Check add larger capacity congruence system preserves existing rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
add_larger_capacity_congruence_system_preserves_existing_rows() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs1;
  cgs1.insert(B %= 2);

  Grid gr(2);
  gr.add_congruences(cgs1);

  gr.add_space_dimensions_and_embed(1);
  print_congruences(gr, "*** gr ***");

  // gr.con_sys is likely to be expanded within capacity.

  Congruence_System cgs2;
  cgs2.insert(C %= 2);

  // cgs2 is likely to now have more capacity than gr.con_sys does.

  gr.add_congruences(cgs2);

  Congruence_System cgs3;
  cgs3.insert(B %= 2);
  cgs3.insert(C %= 2);

  Grid known_gr(cgs3);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs2) ***");

  return ok;
}

// Zero dimension empty grid.

/*!
  \brief Check false zero dimensional congruence constructs empty grid.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
false_zero_dimensional_congruence_constructs_empty_grid() {
  Congruence_System cgs;
  cgs.insert(Congruence::zero_dim_false());

  Grid gr(cgs);

  Grid known_gr(0, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(cgs) ***");

  return ok;
}

// Zero dimension universe grid.
/*!
  \brief Check trivial zero dimensional congruence constructs universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
trivial_zero_dimensional_congruence_constructs_universe() {
  Congruence_System cgs;
  cgs.insert(Congruence::zero_dim_integrality());

  Grid gr(cgs);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr(cgs) ***");

  return ok;
}

// add_recycled_congruence, add empty system to zero dimension
// universe.
/*!
  \brief Check empty recycled congruences preserve zero dimensional universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
empty_recycled_congruences_preserve_zero_dimensional_universe() {
  Grid gr(0);

  Congruence_System cgs;
  gr.add_recycled_congruences(cgs);

  Grid known_gr(0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

// add_recycled_congruence, zero dimension empty.
/*!
  \brief Check false recycled congruence empties zero dimensional universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
false_recycled_congruence_empties_zero_dimensional_universe() {
  Grid gr(0);

  Congruence_System cgs;
  cgs.insert(Congruence::zero_dim_false());
  print_congruences(gr, "*** gr ***");

  gr.add_recycled_congruences(cgs);

  Grid known_gr(0, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

/*!
  \brief Check fractional anchor with mixed modulus three rows.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
fractional_anchor_with_mixed_modulus_three_rows() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((3*A             %= -2) / 3);
  cgs.insert((5*A + 9*B +   C %= -1) / 3);
  cgs.insert((        B + 3*C %= -2) / 3);
  cgs.insert((      2*B + 3*C %= -2) / 3);

  Grid gr(3);

  gr.add_congruences(cgs);

  Grid_Generator_System known_gs;
  known_gs.insert(grid_point(-2*A + 0*B +  7*C, 3));
  known_gs.insert(grid_point( 1*A + 0*B +    C, 3));
  known_gs.insert(grid_point(-2*A + 9*B +  7*C, 3));
  known_gs.insert(grid_point(-2*A + 0*B + 16*C, 3));

  Grid known_gr(known_gs);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

// OK(true) and OK(false) test.
/*!
  \brief Check grid invariant checker supports both verbosity modes.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
grid_invariant_checker_supports_both_verbosity_modes() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((3*A %= 2) / 3);

  Grid gr(3);

  gr.add_congruences(cgs);

  bool ok = (gr.OK(true) && gr.OK(false));
  print_generators(gr, "*** gr.add_congruences(cgs) ***");

  Grid gr1(1, EMPTY);

  if (ok)
    ok = (gr1.OK(false));
  print_generators(gr1, "*** gr1(1, EMPTY) ***");

  Grid gr2(0);

  if (ok)
    ok = (gr2.OK(true) && gr2.OK(false));
  print_generators(gr2, "*** gr2(0) ***");

  return ok;
}

// Non-zero dimension universe when there are two congruences.
// This showed a bug in Grid_simplify which is now corrected.
/*!
  \brief Check redundant zero equalities preserve positive dimensional
  universe.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001250
*/
bool
redundant_zero_equalities_preserve_positive_dimensional_universe() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs1(0*A == 0);
  cgs1.insert(0*B == 0);
  print_congruences(cgs1, "*** cgs1 ***");

  Grid gr(cgs1);
  print_congruences(gr, "*** gr(cgs1) ***");

  Grid known_gr(2);
  print_congruences(known_gr, "*** known_gr ***");

  bool ok = (gr == known_gr);

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(scalar_even_congruence_generates_even_parameter);
  DO_TEST(shifted_coupled_congruence_generates_rational_grid);
  DO_TEST(add_scalar_modulus_three_system);
  DO_TEST(add_shifted_scalar_modulus_three_system);
  DO_TEST(add_coupled_difference_period_system);
  DO_TEST(coupled_integrality_congruences_generate_integer_coordinates);
  DO_TEST(negative_coefficient_congruences_generate_normalized_parameters);
  DO_TEST(false_constant_equality_makes_congruence_grid_empty);
  DO_TEST(independent_even_coordinates_generate_rectilinear_lattice);
  DO_TEST(coupled_modulus_five_rows_generate_shifted_lattice);
  DO_TEST(fractional_coordinate_and_coupled_modulus_five_rows);
  DO_TEST(coordinate_equalities_generate_single_point);
  DO_TEST(fixed_coordinate_and_integrality_generate_point_sequence);
  DO_TEST(incompatible_equal_modulus_residues_make_grid_empty);
  DO_TEST(add_larger_capacity_congruence_system_preserves_existing_rows);
  DO_TEST(false_zero_dimensional_congruence_constructs_empty_grid);
  DO_TEST(trivial_zero_dimensional_congruence_constructs_universe);
  DO_TEST(empty_recycled_congruences_preserve_zero_dimensional_universe);
  DO_TEST(false_recycled_congruence_empties_zero_dimensional_universe);
  DO_TEST(fractional_anchor_with_mixed_modulus_three_rows);
  DO_TEST(grid_invariant_checker_supports_both_verbosity_modes);
  DO_TEST(redundant_zero_equalities_preserve_positive_dimensional_universe);
END_MAIN
