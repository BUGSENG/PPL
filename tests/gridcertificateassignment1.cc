/* Grid certificate assignment value histories.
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

#include "ppl_header.hh"
#include <array>
#include <cstdio>

using namespace Parma_Polyhedra_Library;

/*!
  \brief Run the gridcertificateassignment1 contract controls and report
    their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001311
*/
int
main() {
  const Variable x(0), y(1);
  std::array<Grid, 4> grids{Grid(2), Grid(2), Grid(2), Grid(2)};
  grids[1].add_constraint(x == 0);
  grids[2].add_congruence((x %= 0) / 2);
  grids[3].add_constraint(x == 0);
  grids[3].add_constraint(y == 0);
  unsigned cases = 0;
  for (const auto& grid : grids) {
    const Grid_Certificate source(grid);
    for (const auto& initial : grids) {
      Grid_Certificate target(initial);
      target = source;
      if (!target.OK() || target.compare(source) != 0) {
        return 1;
      }
      Grid_Certificate& self = target;
      target = self;
      if (target.compare(source) != 0) {
        return 2;
      }
      Grid_Certificate independent(target);
      target = Grid_Certificate();
      if (independent.compare(source) != 0) {
        return 3;
      }
      ++cases;
    }
  }
  std::printf(
    "%u nontrivial certificate assignment, self-assignment "
    "and ownership histories passed\n",
    cases);
}
