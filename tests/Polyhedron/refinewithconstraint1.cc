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

} // namespace

BEGIN_MAIN
  DO_TEST(closed_refinement_relaxes_imported_nnc_strict_bounds);
  DO_TEST(equality_refinement_preserves_empty);
  DO_TEST(closed_refinement_relaxes_new_strict_coordinate_bound);
END_MAIN
