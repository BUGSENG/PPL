/* Test Pointset_Powerset<PH>::is_topologically_closed().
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

// Powerset of C polyhedra: is_topologically_closed().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
zero_dimensional_powersets_are_closed() {
  Pointset_Powerset<C_Polyhedron> ps(0, EMPTY);
  bool b = ps.is_topologically_closed();

  ps.add_disjunct(C_Polyhedron(0));
  bool b1 = ps.is_topologically_closed();
  return b && b1;
}

// Powerset of NNC polyhedra: is_topologically_closed().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
containing_closed_disjunct_covers_open_endpoints() {
  Variable x(0);
  Constraint_System cs;
  Pointset_Powerset<NNC_Polyhedron> ps(1, EMPTY);

  cs.clear();
  cs.insert(x > 0);
  cs.insert(x <= 1);
  ps.add_disjunct(NNC_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 2);
  ps.add_disjunct(NNC_Polyhedron(cs));

  bool b = ps.is_topologically_closed();
  return b;
}

// Powerset of NNC polyhedra: is_topologically_closed().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
uncovered_open_endpoint_makes_union_nonclosed() {
  Variable x(0);
  Constraint_System cs;
  Pointset_Powerset<NNC_Polyhedron> ps(1, EMPTY);

  cs.clear();
  cs.insert(x >= 0);
  cs.insert(x <= 1);
  ps.add_disjunct(NNC_Polyhedron(cs));

  cs.clear();
  cs.insert(x > 0);
  cs.insert(x < 2);
  ps.add_disjunct(NNC_Polyhedron(cs));

  bool b = !ps.is_topologically_closed();
  return b;
}

// Powerset of C polyhedra: is_topologically_closed().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
closed_empty_and_universal_disjuncts_are_closed() {
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);
  bool b = ps.is_topologically_closed();

  ps.add_disjunct(C_Polyhedron(1));

  bool b1 = ps.is_topologically_closed();
  return b && b1;
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_powersets_are_closed);
  DO_TEST(containing_closed_disjunct_covers_open_endpoints);
  DO_TEST(uncovered_open_endpoint_makes_union_nonclosed);
  DO_TEST(closed_empty_and_universal_disjuncts_are_closed);
END_MAIN
