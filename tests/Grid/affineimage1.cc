/* Test Grid::affine_image().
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
#include <limits>
#include <utility>

namespace {

// Variable to be updated does not occur in expression.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
overwrite_coordinate_absent_from_affine_expression() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((C == -2) / 0);
  gr.add_congruence((A ==  0) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(B, A + 2, 1);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(2*B - 2*C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(B, A + 2, 1) ***");

  return ok;
}

// Variable to be updated occurs in expression.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
self_referential_affine_image_changes_diagonal_period() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A - B %= 0) / 0);
  gr.add_congruence((A %= 0) / 3);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, A + B + 1);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(7*A + 3*B));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.affine_image(A, A + B + 1) ***");

  return ok;
}

// Denominator.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
rational_affine_image_of_fixed_coordinates() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 3) / 0);
  gr.add_congruence((B %= 2) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, A + 1, 2);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(2*A + 2*B));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, A + 1, 2) ***");

  return ok;
}

// Invertible transformation with denominator, modulus and up-to-date
// congruences.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
rational_invertible_image_from_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((A %= 3) / 5);
  gr.add_congruence((B %= 2) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, A + 1, 3);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A + 6*B, 3));
  known_gr.add_grid_generator(grid_point(9*A + 6*B, 3));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, A + 1, 3) ***");

  return ok;
}

// Simple invertible transformation with denominator and modulus.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
rational_invertible_image_from_generators() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);
  gr.add_grid_generator(grid_point(3*A + 2*B));
  gr.add_grid_generator(grid_point(8*A + 2*B));
  gr.add_grid_generator(grid_line(C));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, A + 1, 3);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A + 6*B, 3));
  known_gr.add_grid_generator(grid_point(9*A + 6*B, 3));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, A + 1, 3) ***");

  return ok;
}

// Simple invertible transformation with denominator and modulus
// Congruences are up-to-date and minimized.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
rational_invertible_image_from_minimized_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr = Grid(3);
  gr.add_congruence((A %= 3) / 5);
  gr.add_congruence((B %= 2) / 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, A + 1, 3);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A + 6*B, 3));
  known_gr.add_grid_generator(grid_point(9*A + 6*B, 3));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, A + 1, 3) ***");

  return ok;
}

// Invertible transformation which changes the modulus.
// Congruences are out-of-date.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
modulus_changing_image_from_generator_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));
  gr.add_grid_generator(grid_point(B));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, 3*A + 2*B + 4);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A));
  known_gr.add_grid_generator(grid_point(7*A));
  known_gr.add_grid_generator(grid_point(6*A + B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 3*A + 2*B + 4) ***");

  return ok;
}

// Invertible transformation which changes the modulus.
// Congruences are up-to-date.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
modulus_changing_image_from_congruence_lattice() {
  Variable A(0);
  Variable B(1);

  Grid gr = Grid(2);
  gr.add_congruence(A %= 0);
  gr.add_congruence(B %= 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, 3*A + 2*B + 4);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(4*A));
  known_gr.add_grid_generator(grid_point(7*A));
  known_gr.add_grid_generator(grid_point(6*A + B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 3*A + 2*B + 4) ***");

  return ok;
}

// One dimension.
// Congruences are out-of-date.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
doubling_image_from_integer_generators() {
  Variable A(0);

  Grid gr(1, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(A));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, 2*A);

  Grid known_gr(1);
  known_gr.add_congruence((A %= 0) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 2*A) ***");

  return ok;
}

// One dimension.
// Congruences are up-to-date.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
doubling_image_from_integer_congruence() {
  Variable A(0);

  Grid gr = Grid(1);
  gr.add_congruence(A %= 0);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, 2*A);

  Grid known_gr(1);
  known_gr.add_congruence((A %= 0) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 2*A) ***");

  return ok;
}

// The first example described at anchor grid_affine_transformation in
// definitions.dox.
// Congruences are out-of-date.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
three_step_lattice_image_matches_documented_transformation() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(3*A));
  gr.add_grid_generator(grid_point(3*B));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, 3*A + 2*B + 1);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point(A));
  known_gr.add_grid_generator(grid_point(7*A + 3*B));
  known_gr.add_grid_generator(grid_point(10*A));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, 3*A + 2*B + 1) ***");

  return ok;
}

// This example considers the case when the congruences are out-of-date.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
coordinate_copy_collapses_generator_lattice_to_diagonal() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(grid_point(3*A));
  gr.add_grid_generator(grid_point(3*B));

  print_generators(gr, "*** gr ***");

  gr.affine_image(A, B);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(3*A + 3*B));

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.affine_image(A, B) ***");

  return ok;
}

// This example is as described at anchor grid_affine_transformation
// in definitions.dox.
/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
coordinate_copy_collapses_congruence_lattice_to_diagonal() {
  Variable A(0);
  Variable B(1);

  Grid gr = Grid(2);
  gr.add_congruence((A %= 0) / 3);
  gr.add_congruence((B %= 0) / 3);

  print_congruences(gr, "*** gr ***");

  gr.affine_image(A, B);

  Grid known_gr(2, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(grid_point(3*A + 3*B));

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.affine_image(A, B) ***");

  return ok;
}

} // namespace


namespace {

// A = 1/2 + 2m, B = -1/3 + period*n, C = 4, for integers m and n.
// The optional free B coordinate replaces its integer parameter by a line.
/*!
  @verifies PPL-SPEC-001287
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
  @verifies PPL-SPEC-001287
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

// The expected congruences are obtained by eliminating the OLD coordinate:
// 2*old_A = 1 mod 4 and d*new_A = a*old_A+b*B+c*C+e.
// If a is zero, old_A is existentially discarded, leaving one equality.
/*!
  @verifies PPL-SPEC-001287
*/
bool
check_rational_lattice_image(int a, int b, int c, int e, int d,
                             bool free_b = false, int period = 3) {
  const Variable A(0), B(1), C(2);
  // Nine pairs exercise both parameter signs while keeping every homogeneous
  // image coordinate within int8 for the transformations below. In particular,
  // d=5 gives the C numerator 120; larger samples can exceed the input range
  // before the membership query is reached.
  constexpr std::pair<int, int> small_samples[] = {
    {-1, -1}, {-1, 0}, {-1, 1},
    {0, -1}, {0, 0}, {0, 1},
    {1, 0}, {1, 1}, {2, 1}
  };
  constexpr std::pair<int, int> original_samples[] = {
    {-2, -1}, {-2, 0}, {-2, 2},
    {0, -1}, {0, 0}, {0, 2},
    {3, -1}, {3, 0}, {3, 2}
  };
  constexpr bool small_coefficients
    = std::numeric_limits<Coefficient>::is_bounded
      && std::numeric_limits<Coefficient>::digits == 7;
  const auto& parameter_samples
    = small_coefficients ? small_samples : original_samples;
  for (unsigned history = 0; history != 4; ++history) {
    for (Representation representation : {DENSE, SPARSE}) {
      nout << "affine coefficients (" << a << "," << b << "," << c
           << "," << e << ") / " << d << ", history " << history
           << ", representation " << representation << "\n";
      Grid input(rational_affine_source(free_b, period));
      warm_affine_source(input, history);
      Linear_Expression expression(a * A + b * B + c * C + e);
      expression.set_representation(representation);
      input.affine_image(A, expression, d);

      Grid expected(3);
      expected.add_constraint(C == 4);
      if (!free_b) {
        expected.add_congruence((3 *B %= -1) / (3 * period));
      }
      if (a != 0) {
        expected.add_congruence((2 *d *A - 2 *b *B - 2 *c *C - 2 *e %= a) /
                                (4 * std::abs(a)));
      } else {
        expected.add_constraint(d * A - b * B - c * C == e);
      }
      if (input != expected || !input.OK()) {
        print_congruences(input, "*** affine image ***");
        print_congruences(expected, "*** eliminated-coordinate oracle ***");
        return false;
      }

      // Every original integer parameter pair supplies a literal image point.
      // This supplements, rather than replaces, the full congruence proof.
      for (const auto& [m, n] : parameter_samples) {
        const int old_a = 3 + 12 * m;
        const int old_b = -2 + 6 * period * n;
        int divisor = 6 * d;
        Linear_Expression point_expression(
          (a * old_a + b * old_b + 24 * c + 6 * e) * A + d * old_b * B +
          24 * d * C);
        if (divisor < 0) {
          divisor = -divisor;
          point_expression *= -1;
        }
        if (!input.relation_with(grid_point(point_expression, divisor))
               .implies(Poly_Gen_Relation::subsumes())) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
unit_shears_preserve_coupled_rational_cosets() {
  return check_rational_lattice_image(1, 1, 0, 0, 1) &&
         check_rational_lattice_image(1, -2, 0, 0, 1);
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
nonunit_self_coefficients_change_lattice_periods() {
  return check_rational_lattice_image(2, 1, 0, 1, 1) &&
         check_rational_lattice_image(-3, 2, 0, -2, 1);
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
fractional_images_preserve_exact_mixed_congruences() {
  return check_rational_lattice_image(3, -2, 1, 5, 2);
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
fractional_fifth_images_require_wider_normal_form_coefficients() {
  // The primitive common-modulus normal form contains 180*A=0 mod 36.
  // This homogeneous coefficient cannot be reduced modulo 36 over real
  // coordinates. The full oracle is valid for wider coefficient profiles.
  return check_rational_lattice_image(2, 3, -1, -4, 5, false, 3);
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
negative_denominators_reverse_all_affine_numerators() {
  return check_rational_lattice_image(3, 1, 2, -7, -2, false, 2) &&
         check_rational_lattice_image(-2, -3, -1, 4, -5, false, 2);
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
fixed_coordinate_offsets_survive_large_signed_translations() {
  return check_rational_lattice_image(1, 0, 3, -17, 3) &&
         check_rational_lattice_image(-1, 0, -2, 11, 2);
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
singular_donor_images_drop_only_the_old_target_lattice() {
  return check_rational_lattice_image(0, 3, 1, -2, 2) &&
         check_rational_lattice_image(0, -2, -1, 5, 3);
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
constant_images_keep_unmodified_coordinate_cosets() {
  return check_rational_lattice_image(0, 0, 0, 7, 3) &&
         check_rational_lattice_image(0, 0, 0, -5, -2);
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
invertible_images_preserve_a_transverse_real_line() {
  return check_rational_lattice_image(2, 3, 0, 1, 5, true) &&
         check_rational_lattice_image(-1, -2, 1, 3, -2, true);
}

/*! affineimage1 behavior checks.
 * @verifies PPL-SPEC-001287
 */
bool
singular_images_turn_real_donors_into_affine_lines() {
  return check_rational_lattice_image(0, 2, 1, -3, 3, true) &&
         check_rational_lattice_image(0, -1, 0, 4, 2, true);
}

} // namespace

BEGIN_MAIN
  DO_TEST(overwrite_coordinate_absent_from_affine_expression);
  DO_TEST(self_referential_affine_image_changes_diagonal_period);
  DO_TEST(rational_affine_image_of_fixed_coordinates);
  DO_TEST(rational_invertible_image_from_congruences);
  DO_TEST(rational_invertible_image_from_generators);
  DO_TEST(rational_invertible_image_from_minimized_congruences);
  DO_TEST(modulus_changing_image_from_generator_lattice);
  DO_TEST(modulus_changing_image_from_congruence_lattice);
  DO_TEST(doubling_image_from_integer_generators);
  DO_TEST(doubling_image_from_integer_congruence);
  DO_TEST(three_step_lattice_image_matches_documented_transformation);
  DO_TEST(coordinate_copy_collapses_generator_lattice_to_diagonal);
  DO_TEST(coordinate_copy_collapses_congruence_lattice_to_diagonal);
  DO_TEST(unit_shears_preserve_coupled_rational_cosets);
  DO_TEST(nonunit_self_coefficients_change_lattice_periods);
  DO_TEST(fractional_images_preserve_exact_mixed_congruences);
  DO_TEST_F8(fractional_fifth_images_require_wider_normal_form_coefficients);
  DO_TEST(negative_denominators_reverse_all_affine_numerators);
  DO_TEST(fixed_coordinate_offsets_survive_large_signed_translations);
  DO_TEST(singular_donor_images_drop_only_the_old_target_lattice);
  DO_TEST(constant_images_keep_unmodified_coordinate_cosets);
  DO_TEST(invertible_images_preserve_a_transverse_real_line);
  DO_TEST(singular_images_turn_real_donors_into_affine_lines);
END_MAIN
