/* Test Polyhedron::add_constrains().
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
 * @verifies PPL-SPEC-001338
 */
bool
zero_dimensional_constraint_system_truth() {
  // For const-correctness, making a copy is required.
  Constraint_System cs1 = Constraint_System::zero_dim_empty();
  C_Polyhedron ph1;
  ph1.add_constraints(cs1);

  Constraint_System cs2;
  cs2.insert(Linear_Expression::zero() >= 7);
  C_Polyhedron ph2;
  ph2.add_constraints(cs2);

  Constraint_System cs3;
  cs3.insert(Linear_Expression::zero() >= -3);
  C_Polyhedron ph3;
  ph3.add_constraints(cs3);

  C_Polyhedron empty_result(0, EMPTY);
  C_Polyhedron univ_result;

  bool ok = (ph1 == empty_result
             && ph2 == empty_result
             && ph3 == univ_result);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(ph2, "*** ph2 ***");
  print_constraints(ph3, "*** ph3 ***");
  print_constraints(empty_result, "*** empty_result ***");
  print_constraints(univ_result, "*** univ_result ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
empty_constraint_system_preserves_quadrant() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  Constraint_System cs;

  print_constraints(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  C_Polyhedron known_result(ph);

  ph.add_constraints(cs);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
inconsistent_scalar_constraint_empties_halfspace() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs1;
  cs1.insert(x + y >= 0);
  C_Polyhedron ph(cs1);

  print_constraints(ph, "*** ph ***");

  Linear_Expression e(1);
  Constraint_System cs2;
  cs2.insert(e == 0);
  ph.add_constraints(cs2);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.add_constraints(cs2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
empty_system_preserves_cylindrical_bound() {
  Variable x(0);

  C_Polyhedron ph(3);
  ph.add_constraint(x >= 1);

  print_constraints(ph, "*** ph ***");

  Constraint_System cs;

  C_Polyhedron computed_result(ph);

  computed_result.add_constraints(cs);

  bool ok = (computed_result == ph);

  print_constraints(computed_result, "*** after add_constraints ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
constraints_preserve_empty() {
  Variable x(0);

  C_Polyhedron ph(3, EMPTY);

  Constraint_System cs;
  cs.insert(x >= 4);

  print_constraints(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  ph.add_constraints(cs);

  C_Polyhedron computed_result(3, EMPTY);

  bool ok = (ph == computed_result);

  print_constraints(ph, "*** after add_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
add_coupled_halfspaces_to_universe() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(3);

  Constraint_System cs;
  cs.insert(x >= 4);
  cs.insert(x - y >= 0);

  print_constraints(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  ph.add_constraints(cs);

  C_Polyhedron known_result(3);
  known_result.add_constraint(x >= 4);
  known_result.add_constraint(x - y >= 0);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after add_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
inconsistent_added_bounds_make_empty() {
  Variable x(0);
  Variable y(1);

  C_Polyhedron ph(3);
  ph.add_constraint(y >= 1);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(y <= 0);

  print_constraints(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  ph.add_constraints(cs);

  C_Polyhedron known_result(3, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after add_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
scalar_contradiction_preserves_empty() {
  C_Polyhedron ph;
  ph.add_constraint(Linear_Expression(-2) >= 0);

  Constraint_System cs;
  cs.insert(Linear_Expression(-1) >= 0);

  print_constraints(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  ph.add_constraints(cs);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** after add_constraints ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
clip_generator_cone_with_upper_bound() {
  Variable x(0);
  Variable y(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(x));
  gs.insert(ray(x + y));

  C_Polyhedron ph(gs);

  Constraint_System cs;
  cs.insert(x <= 3);

  print_generators(ph, "*** ph ***");
  print_constraints(cs, "*** cs ***");

  ph.add_constraints(cs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(y >= 0);
  known_result.add_constraint(x - y >= 0);
  known_result.add_constraint(x <= 3);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** after add_constraints ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
constraints_preserve_two_dimensional_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);

  Constraint_System cs;
  cs.insert(A - B >= 0);

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(cs, "*** cs ***");

  ph1.add_constraints(cs);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.add_constraints(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
copied_pending_equalities_have_same_effect() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.generators();
  ph.add_constraint(A >= 0);
  C_Polyhedron copy_ph(ph);

  Constraint_System cs1;
  cs1.insert(A == 0);
  cs1.insert(B >= 0);
  Constraint_System cs2(cs1);

  ph.add_constraints(cs1);
  copy_ph.add_constraints(cs2);

  bool ok = (ph == copy_ph);

  print_constraints(ph, "*** after ph.add_constraints(cs1) ***");
  print_constraints(ph, "*** after copy_ph.add_constraints(cs2) ***");
  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
constrain_copied_pending_generator_lines() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);
  ph1.add_generator(point());
  ph1.constraints();
  ph1.add_generator(line(A + B));
  C_Polyhedron copy_ph1 = ph1;

  C_Polyhedron ph2(2, EMPTY);
  ph2.add_generator(point());
  ph2.constraints();
  ph2.add_generator(ray(A));
  ph2.add_generator(ray(B));

  print_generators(ph1, "*** ph1 ***");
  print_generators(ph2, "*** ph2 ***");

  Constraint_System cs1 = ph2.constraints();
  Constraint_System cs2 = ph2.constraints();

  ph1.add_constraints(cs1);
  copy_ph1.add_constraints(cs2);

  bool ok = (ph1 == copy_ph1);

  print_constraints(ph1, "*** after add_constraints_assign ***");
  print_constraints(copy_ph1, "*** after add_constraints ***");

  return ok;
}

} // namespace


namespace {

/*!
 * @verifies PPL-SPEC-001338
 */
bool
closed_polyhedra_accept_strict_contradictions_in_recycled_constraint_systems() {
  for (Representation representation : {DENSE, SPARSE})
    for (dimension_type dim : {0U, 2U})
      for (Degenerate_Element kind : {EMPTY, UNIVERSE})
        for (int constant : {-1, 0}) {
          Constraint_System constraints(representation);
          constraints.insert(Linear_Expression(constant) > 0);
          if (dim != 0) constraints.insert(Variable(0) >= 1);
          C_Polyhedron actual(dim, kind);
          // Every strict row is a contradiction, so their conjunction is
          // the empty set and is representable in the closed topology.
          actual.add_recycled_constraints(constraints);
          // The recycled system is only safe to destroy; do not inspect it.
          if (actual != C_Polyhedron(dim, EMPTY)
              || actual.space_dimension() != dim || !actual.OK())
            return false;
        }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_constraint_system_truth);
  DO_TEST(empty_constraint_system_preserves_quadrant);
  DO_TEST(inconsistent_scalar_constraint_empties_halfspace);
  DO_TEST(empty_system_preserves_cylindrical_bound);
  DO_TEST(constraints_preserve_empty);
  DO_TEST(add_coupled_halfspaces_to_universe);
  DO_TEST(inconsistent_added_bounds_make_empty);
  DO_TEST(scalar_contradiction_preserves_empty);
  DO_TEST(clip_generator_cone_with_upper_bound);
  DO_TEST(constraints_preserve_two_dimensional_empty);
  DO_TEST(copied_pending_equalities_have_same_effect);
  DO_TEST(constrain_copied_pending_generator_lines);
  DO_TEST(closed_polyhedra_accept_strict_contradictions_in_recycled_constraint_systems);
END_MAIN
