/* Test Polyhedron::unconstrain().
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

/*!
 * @verifies PPL-SPEC-001345
 */
bool
unconstrain_coordinate_preserves_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  print_generators(ph, "*** ph ***");

  ph.unconstrain(A);

  C_Polyhedron known_result(2, EMPTY);
  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.unconstrain(A) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001345
 */
bool
unconstrain_coordinate_set_preserves_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);
  print_generators(ph, "*** ph ***");

  Variables_Set vs(A, B);
  ph.unconstrain(vs);

  C_Polyhedron known_result(2, EMPTY);
  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.unconstrain(vs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001345
 */
bool
unconstrain_diagonal_coordinate_transfers_lower_bound() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A == B);
  ph.add_constraint(B >= 0);
  print_generators(ph, "*** ph ***");

  ph.unconstrain(B);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.unconstrain(B) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001345
 */
bool
unconstrain_singleton_set_transfers_lower_bound() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A == B);
  ph.add_constraint(B >= 0);
  print_generators(ph, "*** ph ***");

  Variables_Set vs(B);
  ph.unconstrain(vs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.unconstrain(vs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001345
 */
bool
unconstrain_no_coordinates_preserves_zero_empty() {
  C_Polyhedron ph(0, EMPTY);
  print_generators(ph, "*** ph ***");

  Variables_Set vs;
  ph.unconstrain(vs);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.unconstrain(vs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001345
 */
bool
unconstrain_no_coordinates_preserves_zero_universe() {
  C_Polyhedron ph(0);
  print_generators(ph, "*** ph ***");

  Variables_Set vs;
  ph.unconstrain(vs);

  C_Polyhedron known_result(0);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.unconstrain(vs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001345
 */
bool
reject_unconstrain_distant_coordinate() {
  try {
    C_Polyhedron ph(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    ph.unconstrain(Variable(7));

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

/*!
 * @verifies PPL-SPEC-001345
 */
bool
reject_unconstrain_set_with_out_of_range_coordinate() {
  try {
    C_Polyhedron ph(1);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    Variables_Set vs(Variable(0), Variable(3));
    ph.unconstrain(vs);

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

/*!
 * @verifies PPL-SPEC-001345
 */
bool
unconstrain_multiple_coordinates_preserves_implied_remaining_bound() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Variable D(3);
  Variable E(4);

  C_Polyhedron ph(5);
  ph.add_constraint(A + 3*B - 7 == 9);
  ph.add_constraint(A - 3*B - D + E >= 0);
  ph.add_constraint(C <= D);
  ph.add_constraint(E <= 2*B + D);
  ph.add_constraint(E >= 0);
  print_generators(ph, "*** ph ***");

  Variables_Set vs(A, B);
  vs.insert(D);
  ph.unconstrain(vs);

  C_Polyhedron known_result(5);
  known_result.add_constraint(E >= 0);

  bool ok = (ph == known_result);

  print_generators(ph, "*** after ph.unconstrain(vs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001345
 */
bool
reject_unconstrain_coordinate_at_dimension() {
  try {
    C_Polyhedron ph(8);
    // This is an invalid use of the method unconstrain(Variable):
    // it is illegal to (try to) unconstrain a space dimension
    // that is not in the polyhedron.
    ph.unconstrain(Variable(8));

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


// Generator-only history: freeing nonadjacent coordinates creates a cylinder.
/*!
 * @verifies PPL-SPEC-001345
 */
bool
rational_generator_cylinder() {
  const Variable A(0), B(1), C(2);
  Generator_System gs;
  gs.insert(point(3*A + 2*B, 6));
  C_Polyhedron ph(gs);
  ph.add_space_dimensions_and_embed(1);
  Variables_Set free;
  free.insert(A);
  free.insert(C);
  ph.unconstrain(free);
  C_Polyhedron expected(3);
  expected.add_constraint(3*B == 1);
  C_Polyhedron witness(3, EMPTY);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  witness.add_generator(point(6*A + B - 9*C, 3));
#else
  witness.add_generator(point(300*A + B - 600*C, 3));
#endif
  return ph == expected && ph.contains(witness) && ph.OK();
}

// Eliminate A,C from A=B+1/2, B=C+1/3, D=A+B+C, 0<=C<=2.
// The retained relation is D=3B+1/6, 1/3<=B<=7/3.
/*!
 * @verifies PPL-SPEC-001345
 */
bool
coupled_segment_projection_histories() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System gs;
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  // Two dyadic offsets keep the same correlated segment and nonzero
  // retained affine offset, with room for double-description products.
  gs.insert(point(2*A + B + 4*D, 2));
  gs.insert(point(4*A + 3*B + 2*C + 10*D, 2));
#else
  gs.insert(point(5*A + 2*B + 7*D, 6));
  gs.insert(point(17*A + 14*B + 12*C + 43*D, 6));
#endif
  C_Polyhedron from_generators(gs);
  C_Polyhedron from_constraints(4);
  from_constraints.add_constraint(2*A - 2*B == 1);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  from_constraints.add_constraint(2*B - 2*C == 1);
  from_constraints.add_constraint(2*D == 2*A + 2*B + 2*C + 1);
#else
  from_constraints.add_constraint(3*B - 3*C == 1);
  from_constraints.add_constraint(D == A + B + C);
#endif
  from_constraints.add_constraint(C >= 0);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  from_constraints.add_constraint(C <= 1);
#else
  from_constraints.add_constraint(C <= 2);
#endif
  Variables_Set free;
  free.insert(A);
  free.insert(C);
  C_Polyhedron expected(4);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  expected.add_constraint(2*B >= 1);
  expected.add_constraint(2*B <= 3);
  expected.add_constraint(2*D - 6*B == 1);
#else
  expected.add_constraint(3*B >= 1);
  expected.add_constraint(3*B <= 7);
  expected.add_constraint(6*D - 18*B == 1);
#endif
  from_generators.unconstrain(free);
  from_constraints.unconstrain(free);
  return from_generators == expected && from_constraints == expected
    && from_generators.OK() && from_constraints.OK();
}

#if defined(DERIVED_TEST)
// Open segment endpoints must remain excluded after eliminating A,C.
/*!
 * @verifies PPL-SPEC-001345
 */
bool
open_segment_projection() {
  const Variable A(0), B(1), C(2), D(3);
  Generator_System gs;
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  gs.insert(closure_point(2*A + B + 4*D, 2));
  gs.insert(closure_point(4*A + 3*B + 2*C + 10*D, 2));
  gs.insert(point(3*A + 2*B + C + 7*D, 2));
#else
  gs.insert(closure_point(5*A + 2*B + 7*D, 6));
  gs.insert(closure_point(17*A + 14*B + 12*C + 43*D, 6));
  gs.insert(point(11*A + 8*B + 6*C + 25*D, 6));
#endif
  NNC_Polyhedron ph(gs);
  Variables_Set free;
  free.insert(A);
  free.insert(C);
  ph.unconstrain(free);
  NNC_Polyhedron expected(4);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  expected.add_constraint(2*B > 1);
  expected.add_constraint(2*B < 3);
  expected.add_constraint(2*D - 6*B == 1);
#else
  expected.add_constraint(3*B > 1);
  expected.add_constraint(3*B < 7);
  expected.add_constraint(6*D - 18*B == 1);
#endif
  NNC_Polyhedron endpoint(4, EMPTY);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  endpoint.add_generator(point(B + 4*D, 2));
#else
  endpoint.add_generator(point(2*B + 7*D, 6));
#endif
  NNC_Polyhedron interior(4, EMPTY);
#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
  interior.add_generator(point(4*A + 2*B - 6*C + 7*D, 2));
#else
  interior.add_generator(point(60*A + 8*B - 120*C + 25*D, 6));
#endif
  const bool ok = ph == expected && !ph.contains(endpoint)
    && ph.contains(interior) && ph.OK();
  ph.unconstrain(free);
  return ph == expected && ph.OK() && ok;
}
#endif // defined(DERIVED_TEST)

// Neither pending contradictions nor a generator query may resurrect emptiness.
/*!
 * @verifies PPL-SPEC-001345
 */
bool
latent_empty_projection_histories() {
  const Variable A(0), B(1), C(2);
  Variables_Set free;
  free.insert(A);
  free.insert(C);
  C_Polyhedron latent(3);
  latent.add_constraint(A + B >= 2);
  latent.add_constraint(A + B <= 1);
  latent.unconstrain(free);
  C_Polyhedron pending(3);
  pending.add_constraint(A + B >= 2);
  pending.generators();
  pending.add_constraint(A + B <= 1);
  pending.unconstrain(free);
  const C_Polyhedron expected(3, EMPTY);
  return latent == expected && pending == expected
    && latent.OK() && pending.OK();
}

// A nonempty lower-dimensional polyhedron becomes the universe when all
// coordinates are freed, regardless of whether its bounds are strict.
/*!
 * @verifies PPL-SPEC-001345
 */
bool
all_coordinates_free_projection() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron ph(3);
  ph.add_constraint(2*A == 1);
  ph.add_constraint(3*B == 1);
  ph.add_constraint(C >= -2);
  ph.add_constraint(C <= 3);
#if defined(DERIVED_TEST)
  ph.add_constraint(C > -2);
  ph.add_constraint(C < 3);
#endif // defined(DERIVED_TEST)
  Variables_Set free(A, C);
  ph.unconstrain(free);
  const C_Polyhedron expected(3);
  return ph == expected && ph.space_dimension() == 3 && ph.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(unconstrain_coordinate_preserves_empty);
  DO_TEST(unconstrain_coordinate_set_preserves_empty);
  DO_TEST(unconstrain_diagonal_coordinate_transfers_lower_bound);
  DO_TEST(unconstrain_singleton_set_transfers_lower_bound);
  DO_TEST(unconstrain_no_coordinates_preserves_zero_empty);
  DO_TEST(unconstrain_no_coordinates_preserves_zero_universe);
  DO_TEST(reject_unconstrain_distant_coordinate);
  DO_TEST(reject_unconstrain_set_with_out_of_range_coordinate);
  DO_TEST(unconstrain_multiple_coordinates_preserves_implied_remaining_bound);
  DO_TEST(reject_unconstrain_coordinate_at_dimension);
  DO_TEST(rational_generator_cylinder);
  DO_TEST(coupled_segment_projection_histories);
  DO_TEST(latent_empty_projection_histories);
  DO_TEST(all_coordinates_free_projection);

#if defined(DERIVED_TEST)
  DO_TEST(open_segment_projection);
#endif // defined(DERIVED_TEST)
END_MAIN
