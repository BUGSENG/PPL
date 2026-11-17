/* Test Polyhedron::refine_with_congruences().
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

/*!
 * @verifies PPL-SPEC-001339
 */
bool
proper_congruence_refinement_preserves_universe() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.refine_with_congruence(A %= 0);
  ph.refine_with_congruence(B %= 0);

  Congruence_System cgs;

  print_constraints(ph, "*** ph ***");
  print_congruences(cgs, "*** cgs ***");

  C_Polyhedron known_result(2);

  ph.refine_with_congruences(cgs);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
inconsistent_constant_congruence_refinement_empties_halfspace() {
  Variable A(0);
  Variable B(1);

  Constraint_System cs1;
  cs1.insert(A + B >= 0);
  C_Polyhedron ph(cs1);

  print_constraints(ph, "*** ph ***");

  Linear_Expression e(1);
  Congruence_System cgs2;
  cgs2.insert((e %= 0) / 0);
  ph.refine_with_congruences(cgs2);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.refine_with_congruences(cgs2) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
proper_single_congruence_does_not_constrain_universe() {
  Variable A(0);

  C_Polyhedron ph(3);
  ph.refine_with_congruence(A %= 1);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron computed_result(3);

  bool ok = (computed_result == ph);

  print_constraints(computed_result,
                    "*** after refine_with_congruences ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
congruence_system_refinement_preserves_empty() {
  Variable A(0);

  C_Polyhedron ph(3, EMPTY);

  Congruence_System cgs;
  cgs.insert(A %= 4);

  print_constraints(ph, "*** ph ***");
  print_congruences(cgs, "*** cgs ***");

  ph.refine_with_congruences(cgs);

  C_Polyhedron computed_result(3, EMPTY);

  bool ok = (ph == computed_result);

  print_constraints(ph, "*** after refine_with_congruences(cs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
inconsistent_scalar_congruence_empties_zero_dimensional_universe() {
  C_Polyhedron ph;
  ph.refine_with_congruence(Linear_Expression(-2) %= 0);

  Congruence_System cgs;
  cgs.insert((Linear_Expression(-1) %= 0) / 2);

  print_constraints(ph, "*** ph ***");
  print_congruences(cgs, "*** cgs ***");

  ph.refine_with_congruences(cgs);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** after refine_with_congruences ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
proper_congruence_does_not_change_generator_cone() {
  Variable A(0);
  Variable B(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(A));
  gs.insert(ray(A + B));

  C_Polyhedron ph(gs);

  Congruence_System cgs;
  cgs.insert((A %= 3) / 2);

  print_generators(ph, "*** ph ***");
  print_congruences(cgs, "*** cgs ***");

  ph.refine_with_congruences(cgs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(A - B >= 0);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** after refine_with_congruences ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
equality_congruence_refines_to_diagonal() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);

  Congruence_System cgs;
  cgs.insert(A - B == 0);

  print_constraints(ph1, "*** ph1 ***");
  print_congruences(cgs, "*** cgs ***");

  ph1.refine_with_congruences(cgs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - B == 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_congruences(cgs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
zero_modulus_congruence_refines_to_diagonal() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);

  Congruence_System cgs;
  cgs.insert((A - B %= 0) / 0);

  print_constraints(ph1, "*** ph1 ***");
  print_congruences(cgs, "*** cgs ***");

  ph1.refine_with_congruences(cgs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - B == 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_congruences(cgs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
equality_is_kept_while_proper_congruence_is_ignored() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);

  Congruence_System cgs;
  cgs.insert((A - B %= 1) / 0);
  cgs.insert(A + B %= 2);

  print_constraints(ph1, "*** ph1 ***");
  print_congruences(cgs, "*** cgs ***");

  ph1.refine_with_congruences(cgs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A - B == 1);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_congruences(cgs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
nnc_equality_congruence_refines_to_diagonal() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);

  Congruence_System cgs;
  cgs.insert((A - B %= 0) / 0);

  print_constraints(ph1, "*** ph1 ***");
  print_congruences(cgs, "*** cgs ***");

  ph1.refine_with_congruences(cgs);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A - B == 0);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_congruences(cgs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
nnc_equality_is_kept_while_proper_congruence_is_ignored() {
  Variable A(0);
  Variable B(1);


  NNC_Polyhedron ph1(2);
  Congruence_System cgs;
  cgs.insert((A - B %= 1) / 0);
  cgs.insert(A + B %= 2);

  print_constraints(ph1, "*** ph1 ***");
  print_congruences(cgs, "*** cgs ***");

  ph1.refine_with_congruences(cgs);

  NNC_Polyhedron known_result(2);
  known_result.add_constraint(A - B == 1);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.refine_with_congruences(cgs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
inconsistent_scalar_equality_congruence_empties_universe() {
  C_Polyhedron ph;
  ph.refine_with_congruence(Linear_Expression(-2) %= 0);

  Congruence_System cgs;
  cgs.insert((Linear_Expression(-1) %= 0) / 0);

  print_constraints(ph, "*** ph ***");
  print_congruences(cgs, "*** cgs ***");

  ph.refine_with_congruences(cgs);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** after refine_with_congruences ***");

  return ok;
}

/*!
  @verifies PPL-SPEC-001339
*/
template <typename Poly>
bool
equality_system_refinement_owns_transferred_rows_vectors() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    for (unsigned history = 0; history != 3; ++history) {
      Poly actual(3);
      actual.add_constraint(z >= 0);
      actual.add_constraint(z <= 3);
      if (history == 1)
        (void) actual.minimized_constraints();
      else if (history == 2)
        actual = Poly(actual.generators());
      Congruence_System input(3, representation);
      input.insert((2*x %= 2) / 0);
      input.insert((x+y %= 2) / 0);
      input.insert((6*y %= 6) / 0);
      // Proper congruences are ignored even when they contradict the equalities.
      input.insert((y %= 0) / 2);
      std::ostringstream before;
      input.ascii_dump(before);
      actual.refine_with_congruences(input);
      std::ostringstream after;
      input.ascii_dump(after);
      if (before.str() != after.str() || input.representation() != representation)
        return false;
      Poly expected(3);
      expected.add_constraint(x == 1);
      expected.add_constraint(y == 1);
      expected.add_constraint(z >= 0);
      expected.add_constraint(z <= 3);
      if (actual != expected || !actual.OK())
        return false;
      // Reusing the source cannot change the rows owned by the result.
      input.clear();
      input.insert((x %= 7) / 0);
      if (actual != expected || actual.space_dimension() != 3 || !actual.OK())
        return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001339 Checks source preservation and independent
    ownership for repeated equalities, dense/sparse inputs and cache histories. */
bool
equality_system_refinement_owns_transferred_rows() {
  return equality_system_refinement_owns_transferred_rows_vectors<C_Polyhedron>()
    && equality_system_refinement_owns_transferred_rows_vectors<NNC_Polyhedron>();
}

/*!
  @verifies PPL-SPEC-001339
*/
template <typename Poly>
bool
unused_source_dimension_refinement_rejection_preserves_inputs_vectors() {
  const Variable x(0), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Poly actual(3);
    actual.add_constraint(z >= 0);
    actual.add_constraint(z <= 3);
    const Poly saved(actual);
    Congruence_System input(4, representation);
    input.insert((x %= 1) / 0);
    std::ostringstream before;
    input.ascii_dump(before);
    bool rejected = false;
    try { actual.refine_with_congruences(input); }
    catch (const std::invalid_argument&) { rejected = true; }
    std::ostringstream after;
    input.ascii_dump(after);
    if (!rejected || actual != saved || !actual.OK()
        || before.str() != after.str() || input.representation() != representation)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001339 Checks declared dimensions including unused trailing coordinates. */
bool
unused_source_dimension_refinement_rejection_preserves_inputs() {
  return unused_source_dimension_refinement_rejection_preserves_inputs_vectors<C_Polyhedron>()
    && unused_source_dimension_refinement_rejection_preserves_inputs_vectors<NNC_Polyhedron>();
}

} // namespace

BEGIN_MAIN
  DO_TEST(unused_source_dimension_refinement_rejection_preserves_inputs);
  DO_TEST(equality_system_refinement_owns_transferred_rows);
  DO_TEST(proper_congruence_refinement_preserves_universe);
  DO_TEST(inconsistent_constant_congruence_refinement_empties_halfspace);
  DO_TEST(proper_single_congruence_does_not_constrain_universe);
  DO_TEST(congruence_system_refinement_preserves_empty);
  DO_TEST(inconsistent_scalar_congruence_empties_zero_dimensional_universe);
  DO_TEST(proper_congruence_does_not_change_generator_cone);
  DO_TEST(equality_congruence_refines_to_diagonal);
  DO_TEST(zero_modulus_congruence_refines_to_diagonal);
  DO_TEST(equality_is_kept_while_proper_congruence_is_ignored);
  DO_TEST(nnc_equality_congruence_refines_to_diagonal);
  DO_TEST(nnc_equality_is_kept_while_proper_congruence_is_ignored);
  DO_TEST(inconsistent_scalar_equality_congruence_empties_universe);
END_MAIN
