/* Installed-header octagonal coordinate transformations.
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

#if defined(PPL_NO_AUTOMATIC_INITIALIZATION)
#define PPL_OCTAGONAL_COORDINATES_EXPLICIT_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>

using namespace Parma_Polyhedra_Library;

namespace {

using Shape = Octagonal_Shape<mpq_class>;

Shape
entry() {
  const Variable x(0), y(1), z(2);
  Shape value(3);
  value.add_constraint(x >= 0);
  value.add_constraint(x <= 2);
  value.add_constraint(x + y == 2);
  value.add_constraint(z - y == 1);
  return value;
}

/*! @verifies PPL-SPEC-001198
    @verifies PPL-SPEC-001199 */
bool
extensions() {
  const Variable x(0), y(1), z(2);
  Shape source(1);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 2);
  Shape free(source), zero(source), expected(3);
  free.add_space_dimensions_and_embed(2);
  zero.add_space_dimensions_and_project(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(x <= 2);
  if (free != expected) {
    return false;
  }
  expected.add_constraint(y == 0);
  expected.add_constraint(z == 0);
  return zero == expected;
}

/*! @verifies PPL-SPEC-001200
    @verifies PPL-SPEC-001201
    @verifies PPL-SPEC-001202 */
bool
projections_and_permutations() {
  const Variable x(0), y(1);
  auto selected = entry();
  Variables_Set removed(y);
  selected.remove_space_dimensions(removed);
  Shape expected(2);
  expected.add_constraint(x >= 0);
  expected.add_constraint(x <= 2);
  expected.add_constraint(x + y == 3);
  if (selected != expected) {
    return false;
  }
  auto suffix = entry();
  suffix.remove_higher_space_dimensions(1);
  Shape interval(1);
  interval.add_constraint(x >= 0);
  interval.add_constraint(x <= 2);
  if (suffix != interval) {
    return false;
  }
  Partial_Function mapping;
  mapping.insert(2, 0);
  mapping.insert(0, 1);
  auto mapped = entry();
  mapped.map_space_dimensions(mapping);
  Shape reordered(2);
  reordered.add_constraint(y >= 0);
  reordered.add_constraint(y <= 2);
  reordered.add_constraint(x + y == 3);
  return mapped == reordered && removed.size() == 1 && removed.count(1) == 1;
}

/*! @verifies PPL-SPEC-001203
    @verifies PPL-SPEC-001204 */
bool
expansion_and_folding() {
  const Variable x(0), y(1);
  Shape expanded(1);
  expanded.add_constraint(x >= 0);
  expanded.add_constraint(x <= 2);
  expanded.expand_space_dimension(x, 2);
  Shape cube(3);
  for (unsigned i = 0; i != 3; ++i) {
    cube.add_constraint(Variable(i) >= 0);
    cube.add_constraint(Variable(i) <= 2);
  }
  if (expanded != cube) {
    return false;
  }
  Shape folded(2);
  folded.add_constraint(x >= 0);
  folded.add_constraint(x <= 1);
  folded.add_constraint(y >= 3);
  folded.add_constraint(y <= 4);
  folded.fold_space_dimensions(Variables_Set(x), y);
  Shape interval(1);
  interval.add_constraint(x >= 0);
  interval.add_constraint(x <= 4);
  return folded == interval;
}

/*! @verifies PPL-SPEC-001205 */
bool
forgetting_retains_coordinate_positions() {
  const Variable x(0), y(1), z(2);
  auto single = entry();
  auto set = entry();
  single.unconstrain(y);
  set.unconstrain(Variables_Set(y));
  Shape expected(3);
  expected.add_constraint(x >= 0);
  expected.add_constraint(x <= 2);
  expected.add_constraint(x + z == 3);
  return single == expected && set == expected;
}
} // namespace
int
main() try {
#if defined(PPL_OCTAGONAL_COORDINATES_EXPLICIT_INITIALIZATION)
  Init context;
#endif
  return extensions() && projections_and_permutations() &&
             expansion_and_folding() &&
             forgetting_retains_coordinate_positions()
           ? 0
           : 1;
} catch (const std::exception& error) {
  std::cerr << error.what() << '\n';
  return 1;
}
