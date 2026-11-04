/* Test Polyhedron::refine_with_constraint().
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
closed_refinement_relaxes_imported_nnc_strict_bounds() {
  Variable A(0);
  Variable B(1);

  NNC_Polyhedron ph1(2);
  ph1.refine_with_constraint(A > 0);
  ph1.refine_with_constraint(B == 5);
  ph1.refine_with_constraint(A + B < 6);

  print_constraints(ph1, "*** ph1 ***");

  C_Polyhedron ph2(2);
  for (Constraint_System::const_iterator i = ph1.constraints().begin(),
         cs_end = ph1.constraints().end(); i != cs_end; ++i)
    ph2.refine_with_constraint(*i);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(B == 5);
  known_result.add_constraint(A <= 1);

  bool ok = (ph2 == known_result);

  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
equality_refinement_preserves_empty() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2, EMPTY);

  print_constraints(ph, "*** ph ***");

  C_Polyhedron known_result(ph);

  ph.refine_with_constraint(A == B);

  bool ok = (ph == known_result);

  print_constraints(ph, "*** after ph.refine_with_constraint(A == B) ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001338
 */
bool
closed_refinement_relaxes_new_strict_coordinate_bound() {
  Variable A(0);
  Variable B(1);

  C_Polyhedron ph(2);
  ph.refine_with_constraint(A >= 0);
  ph.refine_with_constraint(A <= 2);
  ph.refine_with_constraint(A >= -1);

  print_constraints(ph, "*** ph ***");

  ph.refine_with_constraint(B > 1);

  C_Polyhedron known_result(2);
  known_result.add_constraint(A >= 0);
  known_result.add_constraint(A <= 2);
  known_result.add_constraint(B >= 1);

  bool ok = (ph == known_result);

  print_constraints(ph,
                    "*** after ph.refine_with_constraint(B >= 1) ***");
  return ok;
}

/*! @verifies PPL-SPEC-001338 Checks false strict constants and ordinary
    strict relaxation with both row representations and cache histories. */
bool
closed_refinement_preserves_false_strict_constants() {
  for (dimension_type n : {0U, 1U, 3U}) {
    for (Representation rep : {DENSE, SPARSE}) {
      for (bool padded : {false, true}) {
        for (unsigned history = 0; history != 3; ++history) {
          for (unsigned form = 0; form != (n ? 5U : 3U); ++form) {
            Linear_Expression e(rep);
            if (padded) e.set_space_dimension(n);
            if (form == 1) e.set_inhomogeneous_term(1);
            else if (form == 2) e.set_inhomogeneous_term(-1);
            else if (form >= 3) {
              if (!padded) e.set_space_dimension(1);
              e.set_coefficient(Variable(0), 1);
              if (form == 4) e.set_inhomogeneous_term(1);
            }
            const Constraint c(e > 0);
            std::ostringstream before;
            c.ascii_dump(before);
            C_Polyhedron actual(n);
            if (n) actual.add_constraint(Variable(0) >= -2);
            if (history) (void)actual.minimized_generators();
            if (history == 2 && n) actual.add_constraint(Variable(0) <= 3);
            C_Polyhedron expected(actual);
            if (form == 0 || form == 2) expected = C_Polyhedron(n, EMPTY);
            else expected.add_constraint(e >= 0);
            actual.refine_with_constraint(c);
            std::ostringstream after;
            c.ascii_dump(after);
            if (!actual.OK() || actual != expected || before.str() != after.str()
                || actual.space_dimension() != n) return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001338 Checks stale constraints and pending generator
    histories against the literal interval after refinement. */
bool
refinement_refreshes_generator_histories() {
  const Variable x(0);
  for (bool pending : {false, true}) {
    Generator_System gs;
    gs.insert(point());
    gs.insert(point(x));
    C_Polyhedron value(gs);
    if (pending) {
      (void)value.minimized_constraints();
      value.add_generator(point(-x));
    }
    value.refine_with_constraint(x >= 0);
    C_Polyhedron expected(1);
    expected.add_constraint(x >= 0);
    expected.add_constraint(x <= 1);
    if (!value.OK() || value != expected) return false;
  }
  return true;
}


} // namespace

BEGIN_MAIN
  DO_TEST(closed_refinement_relaxes_imported_nnc_strict_bounds);
  DO_TEST(equality_refinement_preserves_empty);
  DO_TEST(closed_refinement_relaxes_new_strict_coordinate_bound);
DO_TEST(closed_refinement_preserves_false_strict_constants);
DO_TEST(refinement_refreshes_generator_histories);
END_MAIN
