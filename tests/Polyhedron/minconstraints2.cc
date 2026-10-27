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
#include <algorithm>

namespace {

/*!
 * @verifies PPL-SPEC-001327
 */
bool
minimized_zero_dimensional_universe_has_no_constraints() {
  NNC_Polyhedron ph1;

  Constraint_System cs = ph1.minimized_constraints();

  NNC_Polyhedron ph2(cs);

  const Constraint_System& min_cs = ph2.minimized_constraints();

  bool ok = (ph1 == ph2
             && min_cs.begin() == min_cs.end());

  print_constraints(ph1, "*** ph1 ***");
  print_constraints(cs, "*** cs ***");
  print_constraints(ph2, "*** ph2 ***");

  return ok;
}

/*!
 * @verifies PPL-SPEC-001327
 */
bool
minimize_mixed_open_and_closed_bounds() {
  Variable x(0);
  Variable y(1);

  Constraint_System cs;
  cs.insert(x >= 0);
  cs.insert(x < 1);
  cs.insert(y > 0);

  NNC_Polyhedron ph(cs);
  const Constraint_System& min_cs = ph.minimized_constraints();
  return std::distance(min_cs.begin(), min_cs.end()) == 3;
}

} // namespace


BEGIN_MAIN
  DO_TEST(minimized_zero_dimensional_universe_has_no_constraints);
  DO_TEST(minimize_mixed_open_and_closed_bounds);
END_MAIN

