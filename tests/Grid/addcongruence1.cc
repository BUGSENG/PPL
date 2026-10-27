/* Test methods which add a single congruence to a grid.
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

// Many cases are covered in addgenerator1, in which the known grid is
// always created with Grid::add_congruence.

namespace {

// Add to the universe grid.
/*! addcongruence1 behavior checks.
 * @verifies PPL-SPEC-001274
 */
bool
add_coupled_modulus_to_universe() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);

  print_congruences(gr, "*** gr ***");

  gr.add_congruence((A + B %= 0) / 6);

  print_congruences(gr, "*** gr.add_congruence((A + B %= 0) / 6) ***");

  Grid known_gr(2);
  known_gr.add_congruence((A + B %= 0) / 6);

  bool ok = (gr == known_gr) ;

  print_congruences(gr,
                    "*** gr.add_congruence((A + B %= 0) / 3) ***");

  return ok;
}

// Add to an empty grid.
/*! addcongruence1 behavior checks.
 * @verifies PPL-SPEC-001274
 */
bool
adding_congruence_preserves_empty_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3, EMPTY);

  print_congruences(gr, "*** gr ***");

  gr.add_congruence((A + B + C %= 0) / 3);

  Grid known_gr(3, EMPTY);

  bool ok = (gr == known_gr);

  print_congruences(gr, "*** gr.add_congruence((A + B + C %= 0) / 3) ***");

  return ok;
}

// Add a congruence with less dimensions than the grid.
/*! addcongruence1 behavior checks.
 * @verifies PPL-SPEC-001274
 */
bool
lower_dimensional_congruences_leave_extra_coordinate_free() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid gr(3);
  gr.add_congruence((B %= 0) / 7);
  gr.add_congruence((A %= 0) / 7);

  Grid known_gr(3, EMPTY);
  known_gr.add_grid_generator(grid_point());
  known_gr.add_grid_generator(parameter(7*A));
  known_gr.add_grid_generator(parameter(7*B));
  known_gr.add_grid_generator(grid_line(C));

  bool ok = (gr == known_gr);

  print_congruences(gr, "***  gr.add_congruence((A %= 0) / 7) ***");

  return ok;
}

// Space dimension exception.
/*! addcongruence1 behavior checks.
 * @verifies PPL-SPEC-001274
 */
static bool
reject_congruence_beyond_grid_dimension() {
  Variable A(0);
  Variable C(2);

  Grid gr(2);

  try {
    gr.add_congruence(A + C %= 0);
  }
  catch (const std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl;
    return true;
  }
  catch (...) {
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(add_coupled_modulus_to_universe);
  DO_TEST(adding_congruence_preserves_empty_grid);
  DO_TEST(lower_dimensional_congruences_leave_extra_coordinate_free);
  DO_TEST(reject_congruence_beyond_grid_dimension);
END_MAIN
