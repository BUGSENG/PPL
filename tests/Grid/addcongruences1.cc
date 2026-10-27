/* Test methods which can add multiple congruences to a grid.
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

using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

// add_congruences
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
add_even_coordinate_and_fixed_coordinate_congruences() {

  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 2);
  cgs.insert((B == 0) / 2);

  Grid gr(2);

  print_congruences(gr, "*** gr ***");

  gr.add_congruences(cgs);

  Grid known_gr(2);
  known_gr.add_congruence((A %= 0) / 2);
  known_gr.add_congruence((B == 0) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruences(cgs) ***");

  return ok;
}

// add_recycled_congruences
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
recycle_coupled_modular_congruence() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A + B %= 0) / 2);

  Grid gr(2);

  print_congruences(gr, "*** gr ***");

  gr.add_recycled_congruences(cgs);

  Grid known_gr(2);
  known_gr.add_congruence((A + B %= 0) / 2);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

// add_recycled_congruences(cgs) -- space dimension exception
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
recycled_congruences_reject_dimension_mismatch() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Congruence_System cgs;
  cgs.insert((A + B %= 0) / 2);

  Grid gr(1);

  try {
    gr.add_recycled_congruences(cgs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// add_recycled_congruences, empty grid.
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
recycled_modular_congruence_preserves_empty_grid() {
  Variable A(0);
  Variable B(1);

  Congruence_System cgs;
  cgs.insert((A + B %= 0) / 2);

  Grid gr(2, EMPTY);

  print_congruences(gr, "*** gr ***");

  gr.add_recycled_congruences(cgs);

  Grid known_gr(2, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** add_recycled_congruences(cgs) ***");

  return ok;
}

// add_recycled_congruences, add system of single trivial
// congruence to zero dim grid.
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
recycled_integrality_preserves_zero_dimensional_universe() {

  Grid gr(0);

  print_congruences(gr, "*** gr ***");

  Grid known_gr = gr;

  Congruence_System cgs;
  cgs.insert(Congruence::zero_dim_integrality());

  gr.add_recycled_congruences(cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

// add_congruences(cgs) -- space dimension exception
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
copied_congruences_reject_dimension_mismatch() {
  Variable B(1);

  Congruence_System cgs;
  cgs.insert(B == 0);

  Grid gr(1);

  try {
    gr.add_congruences(cgs);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

// add_recycled_congruences, add to empty grid.
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
recycled_equality_preserves_empty_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);

  print_congruences(gr, "*** gr ***");

  Grid known_gr = gr;

  Congruence_System cgs;
  cgs.insert(A + B == 0);

  gr.add_recycled_congruences(cgs);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

// add_recycled_congruences, add empty system to grid
// with minimized generators and up to date congruences.
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
empty_recycled_system_preserves_minimal_generators() {
  Variable A(0);

  Grid gr(2);

  // Ensure both systems are up to date with only generators minimal.
  gr.affine_image(A, 1*A);
  gr.minimized_grid_generators();

  print_congruences(gr, "*** gr ***");

  Congruence_System cgs;

  gr.add_recycled_congruences(cgs);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

// add_recycled_congruences, add empty system to grid
// with up to date congruences and generators.
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
empty_recycled_system_preserves_current_representations() {
  Variable A(0);

  Grid gr(2);

  // Ensure both systems are just up to date.
  gr.affine_image(A, 1*A);

  print_congruences(gr, "*** gr ***");

  Congruence_System cgs;

  gr.add_recycled_congruences(cgs);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

// add_recycled_congruences, add congruence in 1D to
// universe grid in 2D.
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
recycle_lower_dimensional_congruence_into_universe() {
  Variable A(0);
  Variable B(1);

  Grid gr1(2);

  Congruence_System cgs;
  cgs.insert((A %= 0) / 7);

  gr1.add_recycled_congruences(cgs);
  print_generators(gr1, "*** gr1 ***");
  print_congruences(gr1, "*** gr1 ***");

  Grid gr2(2);
  gr2.add_congruence((A %= 0) / 7);
  print_generators(gr2, "*** gr2 ***");
  print_congruences(gr2, "*** gr2 ***");

  Grid known_gr = gr2;

  bool ok = (gr1 == known_gr);

  print_congruences(gr1, "*** gr1.add_recycled_congruences(cgs) ***");

  return ok;
}

// add_recycled_congruences, add empty system to grid
// with minimized congruences and up to date generators.
/*! addcongruences1 behavior checks.
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 */
bool
empty_recycled_system_preserves_minimal_congruences() {
  Variable A(0);

  Grid gr(2);
  gr.add_grid_generator(grid_point());
  gr.add_grid_generator(parameter(3*A));

  // Ensure both systems are up to date with only congruences minimal.
  gr.affine_image(A, 1*A);
  gr.minimized_congruences();

  print_congruences(gr, "*** gr ***");

  Congruence_System cgs;

  gr.add_recycled_congruences(cgs);

  Grid known_gr(2);

  bool ok = (gr == known_gr);

  print_congruences(gr,
                    "*** gr.add_recycled_congruences(cgs) ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(add_even_coordinate_and_fixed_coordinate_congruences);
  DO_TEST(recycle_coupled_modular_congruence);
  DO_TEST(recycled_congruences_reject_dimension_mismatch);
  DO_TEST(recycled_modular_congruence_preserves_empty_grid);
  DO_TEST(recycled_integrality_preserves_zero_dimensional_universe);
  DO_TEST(copied_congruences_reject_dimension_mismatch);
  DO_TEST(recycled_equality_preserves_empty_grid);
  DO_TEST(empty_recycled_system_preserves_minimal_generators);
  DO_TEST(empty_recycled_system_preserves_current_representations);
  DO_TEST(recycle_lower_dimensional_congruence_into_universe);
  DO_TEST(empty_recycled_system_preserves_minimal_congruences);
END_MAIN
