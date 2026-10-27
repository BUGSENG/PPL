/* Test Pointset_Powerset<PH>::omega_reduce().
        Pointset_Powerset<PH>::pairwise_reduce().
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

// Powerset of polyhedra: omega_reduce().
/*!
 * @verifies PPL-SPEC-001383
 */
bool
omega_reduce_removes_contained_polyhedral_interval() {
  Variable x(0);
  Pointset_Powerset<C_Polyhedron> c_ps(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  c_ps.add_disjunct(C_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 3);
  c_ps.add_disjunct(C_Polyhedron(cs));
  c_ps.omega_reduce();

  bool ok = (c_ps.size() == 1);

  return ok;
}

// Powerset of boxes: omega_reduce().
/*!
 * @verifies PPL-SPEC-001383
 */
bool
omega_reduce_removes_contained_box_interval() {
  Variable x(0);
  Pointset_Powerset<TBox> pps_box(1, EMPTY);
  Constraint_System cs;

  cs.insert(x >= 0);
  cs.insert(x <= 2);
  pps_box.add_disjunct(TBox(cs));

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 3);
  pps_box.add_disjunct(TBox(cs));
  pps_box.omega_reduce();

  bool ok = (pps_box.size() == 1);

  return ok;
}

/* cross_minus_squares_has_only_boundary_overlap_and_reconstructs_union()
   in difference1.cc includes a use of pairwise_reduce
   for C polyhedra. */

} // namespace

BEGIN_MAIN
  DO_TEST(omega_reduce_removes_contained_polyhedral_interval);
  DO_TEST(omega_reduce_removes_contained_box_interval);
END_MAIN
