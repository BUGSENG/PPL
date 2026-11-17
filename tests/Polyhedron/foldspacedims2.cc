/* Test Polyhedron::fold_space_dimensions() for non-closed polyhedra.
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
#include <type_traits>

namespace {

// Test with an empty polyhedron.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_nnc_empty_preserves_emptiness() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(3, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);

  ph1.fold_space_dimensions(to_fold, B);

  NNC_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {A} into B ***");

  return ok;
}

// Trivial fold.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
empty_fold_set_preserves_strict_constraints() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  NNC_Polyhedron ph1(3);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(A + B + C < 2);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;

  ph1.fold_space_dimensions(to_fold, B);

  NNC_Polyhedron known_result(3);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A + B + C < 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {} into B ***");

  return ok;
}

// Test as given in [GopanDMDRS04] on page 519 but with strict constraints.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_open_gopan_example_to_open_interval() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(A > 1);
  ph1.add_constraint(A < 3);
  ph1.add_constraint(B > 7);
  ph1.add_constraint(B < 12);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);

  ph1.fold_space_dimensions(to_fold, B);

  NNC_Polyhedron known_result(1);
  known_result.add_constraint(A > 1);
  known_result.add_constraint(A < 12);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {A} into B ***");

  return ok;
}

// Test folding several dimensions into a higher dimension.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_open_coordinates_into_higher_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  NNC_Polyhedron ph1(3);
  ph1.add_constraint(A > 1);
  ph1.add_constraint(A <= 3);
  ph1.add_constraint(B > 7);
  ph1.add_constraint(B < 12);
  ph1.add_constraint(C == 15);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(A);
  to_fold.insert(B);

  ph1.fold_space_dimensions(to_fold, C);

  NNC_Polyhedron known_result(1);
  known_result.add_constraint(A > 1);
  known_result.add_constraint(A <= 15);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {A,B} into C ***");

  return ok;
}

// Test folding dimensions into a lower dimension.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_open_coordinates_into_lower_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  NNC_Polyhedron ph1(4);
  ph1.add_constraint(A > 0);
  ph1.add_constraint(A + B < 2);
  ph1.add_constraint(C > 0);
  ph1.add_constraint(C + B < 2);
  ph1.add_constraint(D > 0);
  ph1.add_constraint(D + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(C);
  to_fold.insert(D);

  ph1.fold_space_dimensions(to_fold, A);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A > 0);
  known_result.add_constraint(A + B <= 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {C,D} into A ***");

  return ok;
}

// Test folding dimensions into an intermediate dimension.
/*!
 * @verifies PPL-SPEC-001359
 */
bool
fold_open_coordinates_into_intermediate_coordinate() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);

  NNC_Polyhedron ph1(4);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B > 0);
  ph1.add_constraint(A + B <= 2);
  ph1.add_constraint(C > 0);
  ph1.add_constraint(C + B <= 2);
  ph1.add_constraint(D > 0);
  ph1.add_constraint(D + B <= 2);

  print_constraints(ph1, "*** ph1 ***");

  // This is the set of the variables that we want to fold.
  Variables_Set to_fold;
  to_fold.insert(B);
  to_fold.insert(D);

  ph1.fold_space_dimensions(to_fold, C);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A < 2);
  known_result.add_constraint(B > 0);
  known_result.add_constraint(B < 2);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after folding {B,D} into C ***");

  return ok;
}


// Join images of the entry value, independently of the folding recurrence.
/*!
  @verifies PPL-SPEC-001359
*/
template <typename PH>
bool
fold_original_images_for_topology() {
  for (const Representation rep : {DENSE, SPARSE}) {
    for (const dimension_type destination : {0U, 2U, 4U}) {
      const Variable dest(destination);
      for (unsigned kind = 0; kind < 5; ++kind) {
        Generator_System gs(rep);
        Linear_Expression a(rep);
        a.set_space_dimension(5);
        a.set_coefficient(Variable(0), 1);
        a.set_coefficient(Variable(2), -1);
        a.set_coefficient(Variable(4), 1);
        gs.insert(point(a, 2));
        gs.insert(point(a + Variable(1) + Variable(3), 2));
        if (kind == 3) {
          gs.insert(ray(dest));
          gs.insert(line(Variable(1) - Variable(3)));
        }
        if (kind == 4) {
          if (std::is_same<PH, NNC_Polyhedron>::value) {
            gs.insert(closure_point(a + Variable(0) + Variable(4), 2));
          }
          else {
            gs.insert(point(a + Variable(0) + Variable(4), 2));
          }
        }
        const PH seed = kind == 0 ? PH(5, UNIVERSE)
                       : kind == 1 ? PH(5, EMPTY) : PH(gs);
        for (unsigned history = 0; history < 3; ++history) {
          PH input(seed);
          if (history == 1) {
            input.minimized_constraints();
            input.minimized_generators();
          }
          else if (history == 2) {
            input.add_constraint(Variable(1) >= -1);
          }
          for (const unsigned count : {0U, 1U, 3U}) {
            Variables_Set sources;
            for (dimension_type i = 0; i < 5 && sources.size() < count; ++i) {
              if (i != destination) {
                sources.insert(Variable(i));
              }
            }
            PH expected(input);
            for (const dimension_type i : sources) {
              PH image(input);
              image.affine_image(dest, Variable(i));
              expected.poly_hull_assign(image);
            }
            expected.remove_space_dimensions(sources);
            PH actual(input);
            actual.fold_space_dimensions(sources, dest);
            if (actual != expected || !actual.OK()
                || actual.space_dimension() != 5 - count) {
              return false;
            }
          }
        }
      }
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001359
 */
bool
folding_original_images_preserves_correlations() {
  // Closure-point fixtures require the NNC topology.
  return fold_original_images_for_topology<NNC_Polyhedron>();
}

/*!
 * @verifies PPL-SPEC-001359
 */
bool
closed_folding_reuses_original_images() {
  // Construct closed inputs from the same exact rational generators.
  return fold_original_images_for_topology<C_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(folding_original_images_preserves_correlations);
  DO_TEST(closed_folding_reuses_original_images);
  DO_TEST(fold_nnc_empty_preserves_emptiness);
  DO_TEST(empty_fold_set_preserves_strict_constraints);
  DO_TEST(fold_open_gopan_example_to_open_interval);
  DO_TEST(fold_open_coordinates_into_higher_coordinate);
  DO_TEST(fold_open_coordinates_into_lower_coordinate);
  DO_TEST(fold_open_coordinates_into_intermediate_coordinate);
END_MAIN
