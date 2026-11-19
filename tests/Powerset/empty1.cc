/* Test Pointset_Powerset<PH>::is_empty(),
        Pointset_Powerset<PH>::empty().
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

// Powerset of C polyhedra: empty().
/*!
  \brief Check populated polyhedral powerset is structurally nonempty.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001399
  @verifies PPL-SPEC-001393
*/
bool
populated_polyhedral_powerset_is_structurally_nonempty() {
  Variable x(0);
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  c_ps.add_disjunct(C_Polyhedron(cs));

  Pointset_Powerset<C_Polyhedron> c_ps1;
  c_ps1 = c_ps;

  bool ok = !c_ps.empty();
  return ok;
}

// Powerset of C polyhedra: empty().
/*!
  \brief Check swap polyhedral powerset with empty union.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001399
  @verifies PPL-SPEC-001393
*/
bool
swap_polyhedral_powerset_with_empty_union() {
  Variable x(0);
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  c_ps.add_disjunct(C_Polyhedron(cs));

  Pointset_Powerset<C_Polyhedron> c_ps1(1, EMPTY);
  swap(c_ps, c_ps1);

  bool ok = (c_ps.empty() && !c_ps1.empty());
  return ok;
}

// Powerset of C polyhedra: is_empty().
/*!
 * @verifies PPL-SPEC-001399
 */
bool
zero_dimensional_semantic_emptiness_changes_after_origin_disjunct() {
  Pointset_Powerset<C_Polyhedron> ps(0, EMPTY);
  bool b = ps.is_empty();

  ps.add_disjunct(C_Polyhedron(0));
  bool b1 = !ps.is_empty();
  return b && b1;
}

// Powerset of NNC polyhedra: is_empty().
/*!
 * @verifies PPL-SPEC-001399
 */
bool
complementary_half_open_disjuncts_are_nonempty() {
  Variable x(0);
  Constraint_System cs;
  Pointset_Powerset<NNC_Polyhedron> ps(1, EMPTY);

  cs.clear();
  cs.insert(x > 0);
  cs.insert(x <= 1);
  ps.add_disjunct(NNC_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x < 1);
  ps.add_disjunct(NNC_Polyhedron(cs));

  bool b = !ps.is_empty();
  return b;
}

// Powerset of boxes: !empty().
/*!
  \brief Check populated box powerset is structurally nonempty.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001399
  @verifies PPL-SPEC-001393
*/
bool
populated_box_powerset_is_structurally_nonempty() {
  Variable x(0);
  Pointset_Powerset<TBox> pps_box(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  pps_box.add_disjunct(TBox(cs));

  Pointset_Powerset<TBox> pps_box1;
  pps_box1 = pps_box;

  bool ok = !pps_box.empty();
  return ok;
}

// Powerset of boxes: empty().
/*!
  \brief Check swap box powerset with empty union.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001399
  @verifies PPL-SPEC-001393
*/
bool
swap_box_powerset_with_empty_union() {
  Variable x(0);
  Pointset_Powerset<TBox> pps_box(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  pps_box.add_disjunct(TBox(cs));

  Pointset_Powerset<TBox> pps_box1(1, EMPTY);
  swap(pps_box, pps_box1);

  bool ok = (pps_box.empty() && !pps_box1.empty());
  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(populated_polyhedral_powerset_is_structurally_nonempty);
  DO_TEST(swap_polyhedral_powerset_with_empty_union);
  DO_TEST(zero_dimensional_semantic_emptiness_changes_after_origin_disjunct);
  DO_TEST(complementary_half_open_disjuncts_are_nonempty);
  DO_TEST(populated_box_powerset_is_structurally_nonempty);
  DO_TEST(swap_box_powerset_with_empty_union);
END_MAIN
