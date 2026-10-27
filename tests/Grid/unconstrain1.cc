/* Test Grid::unconstrain().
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

namespace {

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
single_coordinate_forgetting_preserves_empty_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  print_generators(gr, "*** gr ***");

  gr.unconstrain(A);

  Grid known_result(2, EMPTY);
  bool ok = (gr == known_result);

  print_generators(gr, "*** after gr.unconstrain(A) ***");

  return ok;
}

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
coordinate_set_forgetting_preserves_empty_grid() {
  Variable A(0);
  Variable B(1);

  Grid gr(2, EMPTY);
  print_generators(gr, "*** gr ***");

  Variables_Set vs(A, B);
  gr.unconstrain(vs);

  Grid known_result(2, EMPTY);
  bool ok = (gr == known_result);

  print_generators(gr, "*** after gr.unconstrain(vs) ***");

  return ok;
}

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
single_coordinate_forgetting_preserves_other_integrality() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_constraint(A == B);
  gr.add_congruence(B %= 0);
  print_generators(gr, "*** gr ***");

  gr.unconstrain(B);

  Grid known_result(2);
  known_result.add_congruence(A %= 0);

  bool ok = (gr == known_result);

  print_generators(gr, "*** after gr.unconstrain(B) ***");

  return ok;
}

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
coordinate_set_forgetting_preserves_other_integrality() {
  Variable A(0);
  Variable B(1);

  Grid gr(2);
  gr.add_congruence((A %= B) / 0);
  gr.add_congruence(B %= 0);
  print_generators(gr, "*** gr ***");

  Variables_Set vs(B);
  gr.unconstrain(vs);

  Grid known_result(2);
  known_result.add_congruence(A %= 0);

  bool ok = (gr == known_result);

  print_generators(gr, "*** after gr.unconstrain(vs) ***");

  return ok;
}

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
empty_selection_preserves_zero_dimensional_empty_grid() {
  Grid gr(0, EMPTY);
  print_generators(gr, "*** gr ***");

  Variables_Set vs;
  gr.unconstrain(vs);

  Grid known_result(0, EMPTY);

  bool ok = (gr == known_result);

  print_generators(gr, "*** after gr.unconstrain(vs) ***");

  return ok;
}

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
empty_selection_preserves_zero_dimensional_universe() {
  Grid gr(0);
  print_generators(gr, "*** gr ***");

  Variables_Set vs;
  gr.unconstrain(vs);

  Grid known_result(0);

  bool ok = (gr == known_result);

  print_generators(gr, "*** after gr.unconstrain(vs) ***");

  return ok;
}

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
single_coordinate_forgetting_rejects_out_of_range_variable() {
  try {
    Grid gr(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    gr.unconstrain(Variable(7));

    // It is an error if the exception is not thrown.
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
coordinate_set_forgetting_rejects_out_of_range_variable() {
  try {
    Grid gr(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    Variables_Set vs(Variable(0), Variable(3));
    gr.unconstrain(vs);

    // It is an error if the exception is not thrown.
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
forget_multiple_coordinates_preserves_unselected_congruences() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  Grid gr(5);
  gr.add_congruence((A + 3*B - 7 %= 9) / 0);
  gr.add_congruence(A - 3*B - D + E %= 0);
  gr.add_congruence(C %= D);
  gr.add_congruence(E %= 2*B + D);
  gr.add_congruence(E %= 0);
  print_generators(gr, "*** gr ***");

  Variables_Set vs(A, B);
  vs.insert(D);
  gr.unconstrain(vs);

  Grid known_result(5);
  known_result.add_congruence((2*C %= 0) / 1);
  known_result.add_congruence(E %= 0);

  bool ok = (gr == known_result);

  print_generators(gr, "*** after gr.unconstrain(vs) ***");

  return ok;
}

/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
coordinate_set_forgetting_rejects_oversized_highest_variable() {
  try {
    Grid gr(15);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    gr.unconstrain(Variable(15));

    // It is an error if the exception is not thrown.
  }
  catch (std::invalid_argument& e) {
    nout << "invalid_argument: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}


// Eliminating B leaves A+C=4/3+2Z: the projected parameter steps
// are 2 and 6, and the continuous line has A+C=0.
/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
rational_relational_projection_preserves_sum_period() {
  const Variable A(0), B(1), C(2);
  Grid actual(3, EMPTY);
  actual.add_grid_generator(grid_point(A + 2*B + 3*C, 3));
  actual.add_grid_generator(parameter(2*A + B));
  actual.add_grid_generator(parameter(3*B + 6*C));
  actual.add_grid_generator(grid_line(A - C));
  actual.unconstrain(B);
  Grid expected(3);
  expected.add_congruence((3*A + 3*C %= 4) / 6);
  bool ok = actual == expected && actual.OK();
  print_congruences(actual, "*** after coupled rational projection ***");
  // Eliminating C as well removes the final restriction on A.
  actual.unconstrain(C);
  const Grid universe(3);
  ok &= actual == universe && actual.OK();
  return ok;
}

// Projecting the lattice steps (2,0),(1,3) onto retained (B,D)
// leaves D=4/5+3Z and 15B-5D=2+30Z.
/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
sparse_coordinate_forgetting_preserves_coupled_residue_frame() {
  const Variable A(0), B(1), C(2), D(3);
  Grid actual(4, EMPTY);
  actual.add_grid_generator(grid_point(A + 2*B + 3*C + 4*D, 5));
  actual.add_grid_generator(parameter(3*A + 2*B + C));
  actual.add_grid_generator(parameter(B + 3*D));
  actual.add_grid_generator(grid_line(A - C));
  Variables_Set vars;
  vars.insert(A);
  vars.insert(C);
  actual.unconstrain(vars);
  Grid expected(4);
  expected.add_congruence((5*D %= 4) / 15);
  expected.add_congruence((15*B - 5*D %= 2) / 30);
  const bool ok = actual == expected && actual.space_dimension() == 4
    && actual.OK();
  print_congruences(actual, "*** after nonadjacent lattice projection ***");
  print_congruences(expected, "*** expected retained lattice ***");
  return ok;
}

// Existentially forgetting contradictory coordinates cannot turn an
// empty grid into a nonempty cylinder.  No query minimizes the input first.
/*! unconstrain1 behavior checks.
 * @verifies PPL-SPEC-001286
 */
bool
forgetting_contradictory_coordinates_preserves_latent_emptiness() {
  const Variable A(0), B(1), C(2);
  Grid post(3);
  post.add_constraint(A == B);
  post.add_constraint(A - B == 1);
  post.add_congruence((C %= 1) / 2);
  Grid single(post);
  Grid multiple(post);
  single.unconstrain(A);
  const Variables_Set vars(A, B);
  multiple.unconstrain(vars);
  const Grid expected(3, EMPTY);
  const bool ok = single == expected && multiple == expected
    && single.OK() && multiple.OK();
  print_congruences(single, "*** single-variable latent-empty projection ***");
  print_congruences(multiple, "*** set latent-empty projection ***");
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(single_coordinate_forgetting_preserves_empty_grid);
  DO_TEST(coordinate_set_forgetting_preserves_empty_grid);
  DO_TEST(single_coordinate_forgetting_preserves_other_integrality);
  DO_TEST(coordinate_set_forgetting_preserves_other_integrality);
  DO_TEST(empty_selection_preserves_zero_dimensional_empty_grid);
  DO_TEST(empty_selection_preserves_zero_dimensional_universe);
  DO_TEST(single_coordinate_forgetting_rejects_out_of_range_variable);
  DO_TEST(coordinate_set_forgetting_rejects_out_of_range_variable);
  DO_TEST(forget_multiple_coordinates_preserves_unselected_congruences);
  DO_TEST(coordinate_set_forgetting_rejects_oversized_highest_variable);
  DO_TEST(rational_relational_projection_preserves_sum_period);
  DO_TEST(sparse_coordinate_forgetting_preserves_coupled_residue_frame);
  DO_TEST(forgetting_contradictory_coordinates_preserves_latent_emptiness);
END_MAIN
