/* Const Grid representation and certificate caches.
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

#include "ppl.hh"
#include <array>
#include <cstdio>
using namespace Parma_Polyhedra_Library;

// @verifies PPL-SPEC-001250
// Query genuinely const grids whose congruences or generators are authoritative.
int main() {
  const Variable x(0), y(1);
  Congruence_System congruences;
  congruences.insert((x %= 1) / 2);
  congruences.insert(y == x + 1);
  Grid from_congruences(congruences);
  from_congruences.add_congruence((2*x %= 2) / 4);
  Grid_Generator_System generators;
  generators.insert(grid_point(x + 2*y));
  generators.insert(parameter(2*x + 2*y));
  Grid from_generators(generators);
  from_generators.add_grid_generator(parameter(4*x + 4*y));
  Grid inconsistent(2);
  inconsistent.add_constraint(x == 0);
  inconsistent.add_constraint(x == 1);
  const std::array<Grid, 4> grids{
    from_congruences, from_generators, inconsistent, Grid(0)};
  for (const Grid& grid : grids) {
    const Grid original(grid);
    for (unsigned repeat = 0; repeat != 3; ++repeat) {
      (void) grid.minimized_congruences();
      (void) grid.minimized_grid_generators();
      if (!grid.is_empty()) {
        const Grid_Certificate certificate(grid);
        if (!certificate.OK()) {
          return 1;
        }
      }
      if (!grid.OK() || grid != original) {
        return 1;
      }
    }
  }
  if (grids[0] != grids[1] || !grids[2].is_empty()
      || grids[3].space_dimension() != 0) {
    return 2;
  }
  Grid wider(2);
  const Grid source(from_generators);
  wider.congruence_widening_assign(source);
  wider.generator_widening_assign(source);
  if (!wider.contains(source) || !source.OK()) {
    return 3;
  }
  std::puts("Const Grid representation, emptiness and certificate caches passed.");
}
