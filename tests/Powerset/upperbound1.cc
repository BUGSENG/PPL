/* Test Pointset_Powerset<PH>::upper_bound_assign(),
        Pointset_Powerset<PH>::least_upper_bound_assign().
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

// Powerset of C polyhedra: least_upper_bound_assign().
/*!
 * @verifies PPL-SPEC-001384
 */
bool
polyhedral_least_upper_bound_preserves_disjunctive_entailment() {
  Variable x(0);
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  c_ps.add_disjunct(C_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);

  Pointset_Powerset<C_Polyhedron> c_ps1(1, EMPTY);
  c_ps1.add_disjunct(C_Polyhedron(cs));
  c_ps.least_upper_bound_assign(c_ps1);

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 3);

  Pointset_Powerset<C_Polyhedron> c_ps2(1, EMPTY);
  c_ps2.add_disjunct(C_Polyhedron(cs));

  bool ok = c_ps.definitely_entails(c_ps2);
  bool ok1 = !c_ps2.definitely_entails(c_ps);

  return ok && ok1;
}

// Powerset of C polyhedra: upper_bound_assign().
/*!
 * @verifies PPL-SPEC-001384
 */
bool
polyhedral_upper_bound_preserves_disjunctive_entailment() {
  Variable x(0);
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  c_ps.add_disjunct(C_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);

  Pointset_Powerset<C_Polyhedron> c_ps1(1, EMPTY);
  c_ps1.add_disjunct(C_Polyhedron(cs));
  c_ps.upper_bound_assign(c_ps1);

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 3);

  Pointset_Powerset<C_Polyhedron> c_ps2(1, EMPTY);
  c_ps2.add_disjunct(C_Polyhedron(cs));

  bool ok = c_ps.definitely_entails(c_ps2);
  bool ok1 = !c_ps2.definitely_entails(c_ps);

  return ok && ok1;
}

// Powerset of boxes: upper_bound_assign().
/*!
 * @verifies PPL-SPEC-001384
 */
bool
box_upper_bound_preserves_disjunctive_entailment() {
  Variable x(0);
  Pointset_Powerset<TBox> pps_box(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  pps_box.add_disjunct(TBox(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);

  Pointset_Powerset<TBox> pps_box1(1, EMPTY);
  pps_box1.add_disjunct(TBox(cs));
  pps_box.upper_bound_assign(pps_box1);

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 3);

  Pointset_Powerset<TBox> pps_box2(1, EMPTY);
  pps_box2.add_disjunct(TBox(cs));

  bool ok = pps_box.definitely_entails(pps_box2);
  bool ok1 = !pps_box2.definitely_entails(pps_box);

  return ok && ok1;
}

// Powerset of boxes: least_upper_bound_assign().
/*!
 * @verifies PPL-SPEC-001384
 */
bool
box_least_upper_bound_preserves_disjunctive_entailment() {
  Variable x(0);
  Pointset_Powerset<TBox> pps_box(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  pps_box.add_disjunct(TBox(cs));

  cs.clear();
  cs.insert(x >= 1);
  cs.insert(x <= 3);

  Pointset_Powerset<TBox> pps_box1(1, EMPTY);
  pps_box1.add_disjunct(TBox(cs));
  pps_box.least_upper_bound_assign(pps_box1);

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 3);

  Pointset_Powerset<TBox> pps_box2(1, EMPTY);
  pps_box2.add_disjunct(TBox(cs));

  bool ok = pps_box.definitely_entails(pps_box2);
  bool ok1 = !pps_box2.definitely_entails(pps_box);

  return ok && ok1;
}

} // namespace

BEGIN_MAIN
  DO_TEST(polyhedral_least_upper_bound_preserves_disjunctive_entailment);
  DO_TEST(polyhedral_upper_bound_preserves_disjunctive_entailment);
  DO_TEST(box_upper_bound_preserves_disjunctive_entailment);
  DO_TEST(box_least_upper_bound_preserves_disjunctive_entailment);
END_MAIN
