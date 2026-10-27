/* Test Pointset_Powerset<PH>::is_bounded().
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

// Powerset of C polyhedra: is_bounded().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
zero_dimensional_empty_and_universe_powersets_are_bounded() {
  Pointset_Powerset<C_Polyhedron> ps(0, EMPTY);
  bool b = ps.is_bounded();

  ps.add_disjunct(C_Polyhedron(0));
  // A zero-dimension universe is bounded.
  bool b1 = ps.is_bounded();
  return b && b1;
}

// Powerset of NNC polyhedra: is_bounded().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
unbounded_nnc_disjunct_makes_powerset_unbounded() {
  Variable x(0);
  Constraint_System cs;
  Pointset_Powerset<NNC_Polyhedron> ps(1, EMPTY);

  cs.clear();
  cs.insert(x > 0);
  cs.insert(x <= 1);
  ps.add_disjunct(NNC_Polyhedron(cs));

  cs.clear();
  cs.insert(x >= 2);
  ps.add_disjunct(NNC_Polyhedron(cs));

  bool b = !ps.is_bounded();
  return b;
}

// Powerset of C polyhedra: is_bounded().
/*!
 * @verifies PPL-SPEC-001401
 */
bool
positive_dimensional_universe_disjunct_is_unbounded() {
  Pointset_Powerset<C_Polyhedron> ps(1, EMPTY);
  bool b = ps.is_bounded();

  ps.add_disjunct(C_Polyhedron(1));

  bool b1 = !ps.is_bounded();
  return b && b1;
}

} // namespace

BEGIN_MAIN
  DO_TEST(zero_dimensional_empty_and_universe_powersets_are_bounded);
  DO_TEST(unbounded_nnc_disjunct_makes_powerset_unbounded);
  DO_TEST(positive_dimensional_universe_disjunct_is_unbounded);
END_MAIN
