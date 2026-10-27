/* Test Polyhedron::minimized_constraints().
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
 * @verifies PPL-SPEC-001327
 */
bool
minimized_constraints_remove_redundant_halfspaces() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B >= 0);
  ph1.add_constraint(A + B >= -2);
  ph1.add_constraint(A >= -3);

  const Constraint_System cs = ph1.minimized_constraints();

  C_Polyhedron ph2(cs);
  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B >= 0);

  bool ok = (known_result == ph2);

  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
minimized_constraints_roundtrip_empty_polyhedron() {
  C_Polyhedron ph1(2, EMPTY);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron known_result;
  known_result = ph1;

  Constraint_System cs = ph1.minimized_constraints();

  C_Polyhedron ph2(cs);

  bool ok = (ph2 == known_result);

  print_constraints(cs, "*** cs ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
implicit_equalities_ray_bookkeeping_geometry() {
  Variable A(0);
  Variable B(1);
  Constraint_System constraints;
  constraints.insert(A >= 0);
  constraints.insert(-A >= 0);
  constraints.insert(B >= 0);
  C_Polyhedron subject(constraints);
  // Minimize before constructing the expected result, so it cannot populate
  // shared scratch storage before the operation under test.
  const Constraint_System reduced = subject.minimized_constraints();

  C_Polyhedron known(2, EMPTY);
  known.add_generator(point());
  known.add_generator(ray(B));
  C_Polyhedron reconstructed(reduced);
  const bool ok = !subject.is_empty() && subject == known
    && reconstructed == known;
  if (!ok) {
    nout << "minimized constraints differ from the literal generator system"
         << std::endl;
  }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
explicit_redundant_equalities_ray_bookkeeping_geometry() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Constraint_System constraints;
  constraints.insert(A == 0);
  constraints.insert(B == 0);
  constraints.insert(A + B == 0);
  constraints.insert(C >= 0);
  C_Polyhedron subject(constraints);
  // Minimize before constructing the expected result, so it cannot populate
  // shared scratch storage before the operation under test.
  const Constraint_System reduced = subject.minimized_constraints();

  C_Polyhedron known(3, EMPTY);
  known.add_generator(point());
  known.add_generator(ray(C));
  C_Polyhedron reconstructed(reduced);
  const bool ok = !subject.is_empty() && subject == known
    && reconstructed == known;
  if (!ok) {
    nout << "minimized constraints differ from the literal generator system"
         << std::endl;
  }
  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
explicit_redundant_equalities_point_bookkeeping_geometry() {
  Variable A(0);
  Variable B(1);
  Variable C(2);
  Constraint_System constraints;
  constraints.insert(A == 1);
  constraints.insert(B == 2);
  constraints.insert(A + B == 3);
  constraints.insert(C == 0);
  C_Polyhedron subject(constraints);
  // Minimize before constructing the expected result, so it cannot populate
  // shared scratch storage before the operation under test.
  const Constraint_System reduced = subject.minimized_constraints();

  C_Polyhedron known(3, EMPTY);
  known.add_generator(point(A + 2*B));
  C_Polyhedron reconstructed(reduced);
  const bool ok = !subject.is_empty() && subject == known
    && reconstructed == known;
  if (!ok) {
    nout << "minimized constraints differ from the literal generator system"
         << std::endl;
  }
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(minimized_constraints_remove_redundant_halfspaces);
  DO_TEST(minimized_constraints_roundtrip_empty_polyhedron);
  DO_TEST(implicit_equalities_ray_bookkeeping_geometry);
  DO_TEST(explicit_redundant_equalities_ray_bookkeeping_geometry);
  DO_TEST(explicit_redundant_equalities_point_bookkeeping_geometry);
END_MAIN
