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


/*! @verifies PPL-SPEC-001275 */
bool
copied_congruences_preserve_rational_cosets_and_source_storage() {
  const Variable x(0), y(1), z(2);
  for (dimension_type n : {3, 6}) {
    for (auto target : {DENSE, SPARSE}) {
      for (auto source : {DENSE, SPARSE}) {
        for (unsigned history = 0; history != 3; ++history) {
          Congruence_System initial(n, target);
          initial.insert((2*x == 1) / 0);
          Grid value(initial, Recycle_Input());
          if (history == 1) {
            value.add_grid_generator(grid_point(x, 2));
          } else if (history == 2) {
            value.minimized_congruences();
          }
          Congruence_System input(dimension_type(3), source);
          input.insert((3*y - x %= 1) / 2);
          input.insert((2*z + y == 2) / 0);
          std::ostringstream before;
          input.ascii_dump(before);
          value.add_congruences(input);
          // x=1/2, y=1/2+2t/3, z=3/4-t/3, t in Z.
          Grid_Generator_System generators(n);
          generators.insert(grid_point(2*x + 2*y + 3*z, 4));
          generators.insert(parameter(2*y - z, 3));
          for (dimension_type i = 3; i < n; ++i) {
            generators.insert(grid_line(Variable(i)));
          }
          std::ostringstream after;
          input.ascii_dump(after);
          if (!value.OK() || value != Grid(generators)
              || value.space_dimension() != n || before.str() != after.str()
              || input.representation() != source) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001275 */
bool
copied_congruence_edges_preserve_borrowed_and_zero_dimensional_values() {
  for (dimension_type n : {0, 1, 3}) {
    for (auto storage : {DENSE, SPARSE}) {
      for (unsigned state = 0; state != 3; ++state) {
        Grid value(n, state == 1 ? EMPTY : UNIVERSE);
        if (state == 2) {
          value.add_congruence((Linear_Expression(0) %= 1) / 2);
        }
        const Grid expected(value);
        value.add_congruences(value.congruences());
        if (!value.OK() || value != expected) {
          return false;
        }
        Congruence_System nothing(n, storage);
        value.add_congruences(nothing);
        if (value != expected) {
          return false;
        }
        for (bool truth : {false, true}) {
          Congruence_System input(n, storage);
          input.insert((Linear_Expression(0) %= truth ? 0 : 1) / 0);
          Grid copy(expected);
          copy.add_congruences(input);
          if (!copy.OK() || (truth ? copy != expected : !copy.is_empty())) {
            return false;
          }
        }
        Congruence_System oversized(n + 1, storage);
        bool rejected = false;
        try {
          value.add_congruences(oversized);
        } catch (const std::invalid_argument&) {
          rejected = true;
        }
        if (!rejected || value != expected) {
          return false;
        }
      }
    }
  }
  return true;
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
  DO_TEST(copied_congruences_preserve_rational_cosets_and_source_storage);
  DO_TEST(copied_congruence_edges_preserve_borrowed_and_zero_dimensional_values);
END_MAIN
