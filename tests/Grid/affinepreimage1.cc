/* Test Grid::affine_preimage().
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
#include <cstdlib>
#include <initializer_list>

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// The first twelve tests mirror those in affineimage1.cc.

// Grid defined by generators.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
coordinate_overwrite_preimage_releases_generator_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(2*B - 2*C));

  print_generators(gr, "*** gr ***");

  gr.affine_preimage(B, A + 2, 1);

  Grid known_gr(3);
  known_gr.add_congruence((C == -2) / 0);
  known_gr.add_congruence((A ==  0) / 0);

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.affine_preimage(B, A + 2, 1) ***");

  return ok;
}

// Grid defined by congruences.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
self_referential_preimage_restores_diagonal_period() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 1) / 6);
  gr.add_congruence((3*A - 6*B %= 3) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_preimage(A, A + B + 1);

  Grid known_gr(3);
  known_gr.add_congruence((A - B %= 0) / 0);
  known_gr.add_congruence((A %= 0) / 3);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_preimage(A, A + B + 1) ***");

  return ok;
}

// Denominator.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
rational_preimage_recovers_fixed_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(2*A + 2*B));
  gr.add_grid_generator(grid_line(C));

  print_generators(gr, "*** gr ***");

  gr.affine_preimage(A, A + 1, 2);

  Grid known_gr(3);
  known_gr.add_congruence((A %= 3) / 0);
  known_gr.add_congruence((B %= 2) / 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_preimage(A, A + 1, 2) ***");

  return ok;
}

// Invertible transformation with denominator, modulus and up-to-date
// congruences.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
rational_invertible_preimage_from_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr(3);
  gr.add_congruence((B %= 2) / 0);
  gr.add_congruence((3*A %= 4) / 5);

  print_congruences(gr, "*** gr ***");

  gr.affine_preimage(A, A + 1, 3);

  Grid known_gr(3);
  known_gr.add_congruence((A %= 3) / 5);
  known_gr.add_congruence((B %= 2) / 0);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_preimage(A, A + 1, 3) ***");

  return ok;
}

// Simple invertible transformation with denominator and modulus.
// Congruences are out-of-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
rational_invertible_preimage_from_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(4*A + 6*B, 3));
  gr.add_grid_generator(grid_point(9*A + 6*B, 3));
  gr.add_grid_generator(grid_line(C));

  print_generators(gr, "*** gr ***");

  gr.affine_preimage(A, A + 1, 3);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(3*A + 2*B));
  known_gr.add_grid_generator(grid_point(8*A + 2*B));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.affine_preimage(A, A + 1, 3) ***");

  return ok;
}

// Simple invertible transformation with denominator and modulus.
// Congruences are up-to-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
rational_invertible_preimage_from_current_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr = Grid(3);
  gr.add_congruence((3*A %= 4) / 5);
  gr.add_congruence((B %= 2) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_preimage(A, A + 1, 3);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(3*A + 2*B));
  known_gr.add_grid_generator(grid_point(8*A + 2*B));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_preimage(A, A + 1, 3) ***");

  return ok;
}

// Invertible transformation which changes the modulus.
// Congruences are out-of-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
modulus_changing_preimage_from_generator_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(4*A));
  gr.add_grid_generator(grid_point(7*A));
  gr.add_grid_generator(grid_point(6*A + B));

  print_generators(gr, "*** gr ***");

  gr.affine_preimage(A, 3*A + 2*B + 4);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(B));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.affine_preimage(A, 3*A + 2*B + 4) ***");

  return ok;
}

// Invertible transformation which changes the modulus.
// Congruences are up-to-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
modulus_changing_preimage_from_congruence_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr = Grid(2);
  gr.add_congruence((A - 2*B %= 4) / 3);
  gr.add_congruence(B %= 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_preimage(A, 3*A + 2*B + 4);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_preimage(A, 3*A + 2*B + 4) ***");

  return ok;
}

// One dimension.
// Congruences are out-of-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
doubling_preimage_recovers_integer_generator_lattice() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(2*A));

  print_generators(gr, "*** gr ***");

  gr.affine_preimage(A, 2*A);

  Grid known_gr(1, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.affine_preimage(A, 2*A) ***");

  return ok;
}

// One dimension.
// Congruences are up-to-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
doubling_preimage_recovers_integer_congruence_lattice() {
  Variable A(0);

  Grid gr = Grid(1);
  gr.add_congruence((A %= 0) / 2);

  print_congruences(gr, "*** gr ***");

  gr.affine_preimage(A, 2*A);

  Grid known_gr(1, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(A));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_preimage(A, 2*A) ***");

  return ok;
}

// The first affine_image example described at anchor
// grid_affine_transformation in definitions.dox.
// Congruences are out-of-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
three_step_lattice_preimage_from_generators() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(7*A + 3*B));
  gr.add_grid_generator(grid_point(10*A));

  print_generators(gr, "*** gr ***");

  gr.affine_preimage(A, 3*A + 2*B + 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(3*A));
  known_gr.add_grid_generator(grid_point(3*B));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.affine_preimage(A, 3*A + 2*B + 1) ***");

  return ok;
}

// The first affine_image example described at anchor
// grid_affine_transformation in definitions.dox.
// Congruences are up-to-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
three_step_lattice_preimage_from_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr = Grid(2);

  gr.add_congruence((3*A - 6*B %= 3) / 9);
  gr.add_congruence((A - 2*B %= 1) / 9);
  gr.add_congruence((B %= 0) / 3);

  print_congruences(gr, "*** gr ***");

  gr.affine_preimage(A, 3*A + 2*B + 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(3*A));
  known_gr.add_grid_generator(grid_point(3*B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_preimage(A, 3*A + 2*B + 1) ***");

  return ok;
}

// The second affine_image example described at anchor
// grid_affine_transformation in definitions.dox.
// Congruences are out-of-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
coordinate_copy_preimage_releases_coordinate_from_generators() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(3*A + 3*B));

  print_generators(gr, "*** gr ***");

  gr.affine_preimage(A, B);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_line(A));
  known_gr.add_grid_generator(grid_point(3*B));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr ***");

  return ok;
}

// The second affine_image example described at anchor
// grid_affine_transformation in definitions.dox.
// Congruences are up-to-date.
/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
coordinate_copy_preimage_releases_coordinate_from_congruences() {
  Variable A(0);
  Variable B(1);

  Grid gr = Grid(2);
  gr.add_congruence((A - B == 0) / 0);
  gr.add_congruence((A %= 0) / 3);

  print_congruences(gr, "*** gr ***");

  gr.affine_preimage(A, B);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_line(A));
  known_gr.add_grid_generator(grid_point(3*B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_preimage(A, B) ***");

  return ok;
}

} // namespace



namespace {

// A = 1/2 + 2m, B = -1/3 + period*n, C = 4, for integers m and n.
// The optional free B coordinate replaces its integer parameter by a line.
/*!
  @verifies PPL-SPEC-001288
*/
Grid
rational_affine_source(bool free_b, int period) {
  const Variable A(0), B(1), C(2);
  Grid result(3);
  result.add_congruence((2 *A %= 1) / 4);
  if (!free_b) {
    result.add_congruence((3 *B %= -1) / (3 * period));
  }
  result.add_constraint(C == 4);
  return result;
}

/*!
  @verifies PPL-SPEC-001288
*/
void
warm_affine_source(Grid &input, unsigned history) {
  switch (history) {
  case 1:
    (void)input.grid_generators();
    break;
  case 2:
    (void)input.minimized_congruences();
    break;
  case 3:
    (void)input.minimized_grid_generators();
    break;
  default:
    break;
  }
}

// Direct substitution into 2*A=1 mod 4 gives
// 2*(a*A+b*B+c*C+e) = d mod 4*abs(d).
// No inverse transformation is used to construct this expected grid.
/*!
  @verifies PPL-SPEC-001288
*/
bool
check_rational_lattice_preimage(int a, int b, int c, int e, int d,
                                bool free_b = false, int period = 3) {
  const Variable A(0), B(1), C(2);
  for (unsigned history = 0; history != 4; ++history) {
    for (Representation representation : {DENSE, SPARSE}) {
      nout << "affine coefficients (" << a << "," << b << "," << c
           << "," << e << ") / " << d << ", history " << history
           << ", representation " << representation << "\n";
      Grid input(rational_affine_source(free_b, period));
      warm_affine_source(input, history);
      Linear_Expression expression(a * A + b * B + c * C + e);
      expression.set_representation(representation);
      input.affine_preimage(A, expression, d);

      Grid expected(3);
      expected.add_constraint(C == 4);
      if (!free_b) {
        expected.add_congruence((3 *B %= -1) / (3 * period));
      }
      expected.add_congruence((2 *a *A + 2 *b *B + 2 *c *C + 2 *e %= d) /
                              (4 * std::abs(d)));
      if (input != expected || !input.OK()) {
        print_congruences(input, "*** affine preimage ***");
        print_congruences(expected, "*** direct-substitution oracle ***");
        return false;
      }

      // Independent exact membership on a denominator-six lattice.
      for (int u : {-4, -1, 0, 1, 3}) {
        for (int v : {-2, -1, 0, 1, 4}) {
          for (int w : {23, 24, 25}) {
            const int numerator = a * u + b * v + c * w + 6 * e;
            const bool b_valid = free_b || (v + 2) % (6 * period) == 0;
            const bool a_valid = (2 * numerator - 6 * d) % (24 * d) == 0;
            const bool wanted = w == 24 && b_valid && a_valid;
            const bool actual =
              input.relation_with(grid_point(u * A + v * B + w * C, 6))
                .implies(Poly_Gen_Relation::subsumes());
            if (actual != wanted) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
translation_preimages_shift_rational_lattice_origins() {
  return check_rational_lattice_preimage(1, 0, 0, 3, 1) &&
         check_rational_lattice_preimage(1, 0, 1, -5, 1);
}

/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
integer_expansion_preimages_refine_the_target_period() {
  return check_rational_lattice_preimage(2, 1, 0, 1, 1) &&
         check_rational_lattice_preimage(-3, 2, 0, -2, 1);
}

/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
fractional_preimages_enforce_exact_scaled_congruences() {
  return check_rational_lattice_preimage(3, -2, 1, 5, 2) &&
         check_rational_lattice_preimage(2, 3, -1, -4, 3);
}

/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
negative_denominator_preimages_preserve_signed_residues() {
  return check_rational_lattice_preimage(3, 1, 2, -7, -2, false, 2) &&
         check_rational_lattice_preimage(-2, -3, -1, 4, -5, false, 2);
}

/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
compatible_donor_preimages_free_the_old_target_axis() {
  return check_rational_lattice_preimage(0, 3, 0, 0, 2) &&
         check_rational_lattice_preimage(0, -3, 0, 0, 2);
}

/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
incompatible_donor_preimages_detect_empty_parameter_classes() {
  return check_rational_lattice_preimage(0, 3, 0, 0, 1) &&
         check_rational_lattice_preimage(0, 0, 1, 0, 1);
}

/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
accepted_constant_preimages_preserve_only_other_coordinates() {
  return check_rational_lattice_preimage(0, 0, 0, 1, 2) &&
         check_rational_lattice_preimage(0, 0, 0, -3, 2);
}

/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
rejected_constant_preimages_are_empty_in_every_cache_history() {
  return check_rational_lattice_preimage(0, 0, 0, 0, 1) &&
         check_rational_lattice_preimage(0, 0, 0, 1, 3);
}

/*! affinepreimage1 behavior checks.
 * @verifies PPL-SPEC-001288
 */
bool
preimages_with_real_donors_preserve_coupled_affine_lines() {
  return check_rational_lattice_preimage(2, 3, 0, 1, 5, true) &&
         check_rational_lattice_preimage(0, -1, 0, 4, 2, true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(coordinate_overwrite_preimage_releases_generator_coordinate);
  DO_TEST(self_referential_preimage_restores_diagonal_period);
  DO_TEST(rational_preimage_recovers_fixed_coordinates);
  DO_TEST(rational_invertible_preimage_from_congruences);
  DO_TEST(rational_invertible_preimage_from_generators);
  DO_TEST(rational_invertible_preimage_from_current_congruences);
  DO_TEST(modulus_changing_preimage_from_generator_lattice);
  DO_TEST(modulus_changing_preimage_from_congruence_lattice);
  DO_TEST(doubling_preimage_recovers_integer_generator_lattice);
  DO_TEST(doubling_preimage_recovers_integer_congruence_lattice);
  DO_TEST(three_step_lattice_preimage_from_generators);
  DO_TEST(three_step_lattice_preimage_from_congruences);
  DO_TEST(coordinate_copy_preimage_releases_coordinate_from_generators);
  DO_TEST(coordinate_copy_preimage_releases_coordinate_from_congruences);
  DO_TEST(translation_preimages_shift_rational_lattice_origins);
  DO_TEST(integer_expansion_preimages_refine_the_target_period);
  DO_TEST(fractional_preimages_enforce_exact_scaled_congruences);
  DO_TEST(negative_denominator_preimages_preserve_signed_residues);
  DO_TEST(compatible_donor_preimages_free_the_old_target_axis);
  DO_TEST(incompatible_donor_preimages_detect_empty_parameter_classes);
  DO_TEST(accepted_constant_preimages_preserve_only_other_coordinates);
  DO_TEST(rejected_constant_preimages_are_empty_in_every_cache_history);
  DO_TEST(preimages_with_real_donors_preserve_coupled_affine_lines);
END_MAIN
