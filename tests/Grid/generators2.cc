/* Test class Grid_Generator_System.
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
#include <utility>

namespace {

// recycling_insert(g) where the dimension of g is greater than the
// generator system.
/*!
  \brief Check recycled generator insertion extends system dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000237
*/
bool
recycled_generator_insertion_extends_system_dimension() {
  Variable A(0);
  Variable B(1);

  Grid_Generator_System gs(1);

  Grid_Generator g = grid_point(A + B);

  gs.insert(std::move(g));

  print_generators(gs, "*** gs ***");

  Grid_Generator_System known_gs(grid_point(A + B));

  bool ok = (gs == known_gs);

  print_generators(known_gs, "*** known_gs ***");

  return ok;
}

} // namespace

BEGIN_MAIN
  DO_TEST(recycled_generator_insertion_extends_system_dimension);
END_MAIN
