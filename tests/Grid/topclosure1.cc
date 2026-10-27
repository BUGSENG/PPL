/* Test Grid::topological_closure_assign().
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

// Empty.
/*! topclosure1 behavior checks.
 * @verifies PPL-SPEC-001306
 */
bool
topological_closure_preserves_empty_grid() {
  Grid gr(6, EMPTY);
  print_generators(gr, "*** gr ***");

  Grid known_gr = gr;

  gr.topological_closure_assign();

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.topological_closure_assign() ***");

  return ok;
}

// Universe
/*! topclosure1 behavior checks.
 * @verifies PPL-SPEC-001306
 */
bool
topological_closure_preserves_universe() {
  Grid gr(5);
  print_generators(gr, "*** gr ***");

  Grid known_gr = gr;

  gr.topological_closure_assign();

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.topological_closure_assign() ***");

  return ok;
}

/*! topclosure1 behavior checks.
 * @verifies PPL-SPEC-001306
 */
bool
topological_closure_preserves_mixed_line_and_parameter_grid() {
  Variable A(0);
  Variable B(1);
  Variable C(2);

  Grid_Generator_System gs;
  gs.insert(grid_point(0*C));
  gs.insert(grid_line(A));
  gs.insert(grid_line(B));
  gs.insert(parameter(-C));

  Grid gr(gs);
  print_generators(gr, "*** gr ***");

  Grid known_gr = gr;

  gr.topological_closure_assign();

  bool ok = (gr == known_gr);

  print_generators(gr, "*** gr.topological_closure_assign() ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(topological_closure_preserves_empty_grid);
  DO_TEST(topological_closure_preserves_universe);
  DO_TEST(topological_closure_preserves_mixed_line_and_parameter_grid);
END_MAIN
