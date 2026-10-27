/* Test Polyhedron::add_constraint().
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
import_nonstrict_nnc_constraints_into_closed_polyhedron() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.add_constraint(A >= 0);
  ph1.add_constraint(B == 5);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2);
  for (Constraint_System::const_iterator i = ph1.constraints().begin(),
         cs_end = ph1.constraints().end(); i != cs_end; ++i)
    ph2.add_constraint(*i);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B == 5);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
equality_preserves_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(ph);

  ph.add_constraint(A == B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.add_constraint(A == B) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
add_independent_bound_after_redundant_constraint() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.add_constraint(A >= 0);
  ph.add_constraint(A <= 2);
  ph.add_constraint(A >= -1);

  print_constraints(ph, "*** ph ***");

  ph.add_constraint(B >= 1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B >= 1);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.add_constraint(B >= 1) ***");
  return ok;
}


/*!
 * @verifies PPL-SPEC-001338
 */
bool
constraint_coefficient_crop_is_not_existential_projection() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Constraint actual(2*x - 3*y + 6*z >= 5, representation);
    const Constraint saved(actual);
    if (!actual.remove_space_dimensions(Variables_Set(y))
        || actual != Constraint(2*x + 6*y >= 5, representation)
        || actual.space_dimension() != 2 || !actual.OK()) return false;
    C_Polyhedron cropped(2);
    cropped.add_constraint(actual);
    C_Polyhedron expected(2);
    expected.add_constraint(2*x + 6*y >= 5);
    if (cropped != expected
        || !cropped.relation_with(point(5*x, 2))
              .implies(Poly_Gen_Relation::subsumes())
        || cropped.relation_with(point(0*y))
              .implies(Poly_Gen_Relation::subsumes()))
      return false;
    C_Polyhedron projected(3);
    projected.add_constraint(saved);
    projected.remove_space_dimensions(Variables_Set(y));
    // Existentially choosing y can always satisfy the original inequality.
    if (!projected.is_universe() || projected == cropped || !projected.OK()
        || saved != Constraint(2*x - 3*y + 6*z >= 5, representation))
      return false;
  }
  return true;
}


/*!
 * @verifies PPL-SPEC-001338
 */
bool
constraint_crop_retains_strict_boundary_and_rational_equality() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Constraint strict(2*x - 3*y + 6*z > 5, representation);
    Constraint equality(2*x + 3*y - 6*z == 1, representation);
    if (!strict.remove_space_dimensions(Variables_Set(y))
        || !equality.remove_space_dimensions(Variables_Set(y))
        || strict != Constraint(2*x + 6*y > 5, representation)
        || equality != Constraint(2*x - 6*y == 1, representation)
        || !strict.is_strict_inequality() || !equality.is_equality()
        || !strict.OK() || !equality.OK()) return false;
    NNC_Polyhedron open_halfspace(2);
    open_halfspace.add_constraint(strict);
    C_Polyhedron affine_line(2);
    affine_line.add_constraint(equality);
    if (open_halfspace.relation_with(point(5*x, 2))
          .implies(Poly_Gen_Relation::subsumes())
        || !open_halfspace.relation_with(point(3*x))
              .implies(Poly_Gen_Relation::subsumes())
        || !affine_line.relation_with(point(x, 2))
              .implies(Poly_Gen_Relation::subsumes())
        || affine_line.relation_with(point(0*y))
              .implies(Poly_Gen_Relation::subsumes()))
      return false;
  }
  return true;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
constraint_crop_then_shift_places_retained_coefficient() {
  const Variable x(0), y(1), z(2);
  for (Representation representation : {DENSE, SPARSE}) {
    Constraint actual(2*x - 3*y + 6*z >= 5, representation);
    const Constraint original(actual);
    Variables_Set discarded(y); discarded.insert(z);
    if (!actual.remove_space_dimensions(discarded)
        || actual != Constraint(2*x >= 5, representation)
        || actual.space_dimension() != 1) return false;
    actual.shift_space_dimensions(x, 2);
    if (actual != Constraint(2*z >= 5, representation)
        || actual.coefficient(x) != 0 || actual.coefficient(y) != 0
        || actual.space_dimension() != 3 || !actual.OK()) return false;
    actual.shift_space_dimensions(y, 0);
    if (!actual.remove_space_dimensions(Variables_Set())
        || actual != Constraint(2*z >= 5, representation) || !actual.OK())
      return false;
    C_Polyhedron actual_set(3);
    actual_set.add_constraint(actual);
    C_Polyhedron expected(3);
    expected.add_constraint(2*z >= 5);
    if (actual_set != expected || !actual_set.OK()
        || original != Constraint(2*x - 3*y + 6*z >= 5, representation))
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(import_nonstrict_nnc_constraints_into_closed_polyhedron);
  DO_TEST(equality_preserves_empty);
  DO_TEST(add_independent_bound_after_redundant_constraint);
  DO_TEST(constraint_coefficient_crop_is_not_existential_projection);
  DO_TEST(constraint_crop_retains_strict_boundary_and_rational_equality);
  DO_TEST(constraint_crop_then_shift_places_retained_coefficient);
END_MAIN
