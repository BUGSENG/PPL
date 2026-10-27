/* Test Polyhedron::add_congruences().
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
#include <initializer_list>

namespace {

/*!
 * @verifies PPL-SPEC-001339
 */
bool
intersect_generator_cone_with_congruence_equality() {
  Variable x(0);
  Variable y(1);

  Generator_System gs;
  gs.insert(point());
  gs.insert(ray(x));
  gs.insert(ray(x + y));

  Congruence_System cgs;
  cgs.insert(0*x %= 0);
  cgs.insert(y == 3);

  C_Polyhedron ph(gs);

  print_generators(ph, "*** ph ***");
  print_congruences(cgs, "*** cgs ***");

  ph.add_congruences(cgs);

  C_Polyhedron known_result(2);
  known_result.add_constraint(y == 3);
  known_result.add_constraint(x - y >= 0);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** after add_congruences ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
congruence_system_preserves_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2, EMPTY);

  Congruence_System cgs;
  cgs.insert(Linear_Expression(0) %= 0);
  cgs.insert(B == 7);

  print_constraints(ph1, "*** ph1 ***");
  print_congruences(cgs, "*** cgs ***");

  ph1.add_congruences(cgs);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.add_congruences(cgs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
empty_congruence_system_preserves_bounds() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(B >= 0);

  Congruence_System cgs;

  print_constraints(ph, "*** ph ***");
  print_congruences(cgs, "*** cgs ***");

  C_Polyhedron known_result(ph);

  ph.add_congruences(cgs);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** ph ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
inconsistent_constant_congruence_empties_halfspace() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x + y >= 0);
  C_Polyhedron ph(cs);

  print_constraints(ph, "*** ph ***");

  Linear_Expression e(1);
  Congruence_System cgs;
  cgs.insert(e == 0);

  ph.add_congruences(cgs);

  C_Polyhedron known_result(2, EMPTY);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.add_congruences(cgs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool inconsistent_congruence_preserves_zero_dimensional_empty() {
  C_Polyhedron ph;
  ph.add_constraint(Linear_Expression(-2) >= 0);

  print_constraints(ph, "*** ph ***");

  Congruence_System cgs;
  cgs.insert(Linear_Expression(-1) %= 0);

  print_congruences(cgs, "*** cgs ***");

  ph.add_congruences(cgs);

  C_Polyhedron known_result(0, EMPTY);

  bool ok = (known_result == ph);

  print_constraints(ph, "*** after add_constraints ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
divisible_constant_congruence_with_equality() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);

  Congruence_System cgs;
  cgs.insert((Linear_Expression(26) %= 0) / 13);
  cgs.insert(B == 7);

  print_constraints(ph1, "*** ph1 ***");
  print_congruences(cgs, "*** cgs ***");

  ph1.add_congruences(cgs);

  C_Polyhedron known_result(cgs);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.add_congruences(cgs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
recycle_tautology_and_fixed_coordinate() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);

  Congruence_System cgs;
  cgs.insert(Linear_Expression(0) %= 0);
  cgs.insert(B == 7);

  Congruence_System cgs_copy = cgs;

  print_constraints(ph1, "*** ph1 ***");
  print_congruences(cgs, "*** cgs ***");

  ph1.add_recycled_congruences(cgs);

  C_Polyhedron known_result(cgs_copy);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.add_congruences(cgs) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
recycle_redundant_equalities_with_divisible_constant() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);

  Congruence_System cgs;
  cgs.insert((Linear_Expression(18) %= 3) / 5);
  cgs.insert(A == 0);
  cgs.insert(A + B == 7);
  cgs.insert(B == 7);

  Congruence_System cgs_copy = cgs;

  print_constraints(ph1, "*** ph1 ***");
  print_congruences(cgs, "*** cgs ***");

  ph1.add_recycled_congruences(cgs);

  C_Polyhedron known_result(cgs_copy);

  bool ok = (ph1 == known_result);

  print_constraints(ph1, "*** after ph1.add_congruences(cgs) ***");

  return ok;
}

// Proper constant congruences can be valid contradictions. They need no
// nonconvex abstraction: intersecting any polyhedron with them gives EMPTY.
/*!
 * @verifies PPL-SPEC-001339
 */
bool
proper_constant_contradiction_after_equalities() {
  const Variable A(0), B(1);
  for (const int constant : {-5, -1, 1, 5}) {
    for (const bool contradiction_first : {false, true}) {
      C_Polyhedron actual(2);
      actual.add_constraint(A+B >= -1);
      actual.add_constraint(A+B <= 2);
      Congruence_System congruences;
      const Congruence contradiction = (Linear_Expression(constant) %= 0)/3;
      if (contradiction_first) congruences.insert(contradiction);
      congruences.insert((2*A-3*B %= 1)/0);
      if (!contradiction_first) congruences.insert(contradiction);
      const Congruence_System saved(congruences);
      if (!contradiction.is_proper_congruence()
          || !contradiction.is_inconsistent()) return false;
      actual.add_congruences(congruences);
      const C_Polyhedron empty(2, EMPTY);
      if (actual != empty || !actual.OK()
          || !congruences.is_equal_to(saved)) return false;
    }
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001339
 */
bool
recycled_proper_constant_contradiction() {
  const Variable A(0), B(1), C(2);
  C_Polyhedron actual(3);
  actual.add_constraint(2*A-B == 1);
  actual.add_constraint(B >= -1);
  actual.add_constraint(B <= 2);
  actual.add_constraint(2*C == 3);
  const C_Polyhedron untouched(actual);
  Congruence_System congruences;
  congruences.insert((2*A-B %= 1)/0);
  congruences.insert((0*C+1 %= 0)/2);
  actual.add_recycled_congruences(congruences);
  // The consumed system is only destroyed; its contents are unspecified.
  const C_Polyhedron empty(3, EMPTY);
  C_Polyhedron original(3);
  original.add_constraint(2*A-B == 1);
  original.add_constraint(B >= -1);
  original.add_constraint(B <= 2);
  original.add_constraint(2*C == 3);
  return actual == empty && actual.OK()
    && untouched == original && untouched.OK();
}

} // namespace

BEGIN_MAIN
  DO_TEST(intersect_generator_cone_with_congruence_equality);
  DO_TEST(congruence_system_preserves_empty);
  DO_TEST(empty_congruence_system_preserves_bounds);
  DO_TEST(inconsistent_constant_congruence_empties_halfspace);
  DO_TEST(inconsistent_congruence_preserves_zero_dimensional_empty);
  DO_TEST(divisible_constant_congruence_with_equality);
  DO_TEST(recycle_tautology_and_fixed_coordinate);
  DO_TEST(recycle_redundant_equalities_with_divisible_constant);
  DO_TEST(proper_constant_contradiction_after_equalities);
  DO_TEST(recycled_proper_constant_contradiction);
END_MAIN

