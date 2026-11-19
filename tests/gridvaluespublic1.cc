/* gridvaluespublic1 checks for rational-grid values.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_GRID_VALUES_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <utility>
#include <iostream>
#include <stdexcept>
#include <type_traits>
namespace PPL = Parma_Polyhedra_Library;

namespace {

/* @verifies PPL-SPEC-000031
   @verifies PPL-SPEC-000032 */
struct Initialization {
  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  Initialization() {
#ifdef PPL_GRID_VALUES_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }

  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  ~Initialization() {
#ifdef PPL_GRID_VALUES_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};

/*! @verifies PPL-SPEC-001241
 * @verifies PPL-SPEC-001242
 * @verifies PPL-SPEC-001243
 * @verifies PPL-SPEC-001244
 * @verifies PPL-SPEC-001245
 * @verifies PPL-SPEC-001246
 * @verifies PPL-SPEC-001247
 * @verifies PPL-SPEC-001248
 * @verifies PPL-SPEC-001249
 * @verifies PPL-SPEC-001250 */
bool
public_grid_values() {
  using namespace PPL;
  static_assert(std::is_same_v<Grid::coefficient_type, Coefficient>);
  if (!Grid::can_recycle_congruence_systems() ||
      !Grid::can_recycle_constraint_systems()) {
    return false;
  }
  const Variable x(0), y(1);
  Congruence_System cgs;
  cgs.insert((2 * x %= 1) / 4);
  cgs.set_space_dimension(2);
  const Grid original(cgs);
  if (original.space_dimension() != 2 || original.affine_dimension() != 2 ||
      original.is_empty() || original.is_universe() ||
      original.is_bounded() || original.is_discrete() ||
      !original.is_topologically_closed() ||
      original.contains_integer_point() || !original.constrains(x) ||
      original.constrains(y)) {
    return false;
  }
  for (auto complexity :
       {ANY_COMPLEXITY, SIMPLEX_COMPLEXITY, POLYNOMIAL_COMPLEXITY}) {
    Grid copy(original, complexity), assigned(3, EMPTY);
    if (&(assigned = copy) != &assigned || assigned != original) {
      return false;
    }
    copy.m_swap(assigned);
    swap(copy, assigned);
    copy.m_swap(copy);
    swap(copy, copy);
    if (copy != original || assigned != original) {
      return false;
    }
  }
  const Congruence_System saved = original.minimized_congruences();
  const Grid_Generator_System points = original.minimized_grid_generators();
  if (Grid(original.congruences()) != original ||
      Grid(original.grid_generators()) != original ||
      Grid(saved) != original || Grid(points) != original) {
    return false;
  }
  auto recycled_rows = saved;
  const Grid a(std::move(recycled_rows));
  auto recycled_generators = points;
  const Grid b(std::move(recycled_generators));
  Constraint_System equalities;
  equalities.insert(2 * x - y == 1);
  const Grid affine(equalities);
  auto consumed = equalities;
  const Grid affine_recycled(std::move(consumed));
  if (a != original || b != original || affine != affine_recycled ||
      affine.affine_dimension() != 1 || !affine.contains_integer_point()) {
    return false;
  }
  const Grid zero, empty(2, EMPTY);
  if (zero.space_dimension() != 0 || !zero.is_universe() ||
      !zero.is_discrete() || !empty.is_empty() || !empty.is_discrete() ||
      empty.contains_integer_point()) {
    return false;
  }
  try {
    (void)empty.constrains(Variable(2));
    return false;
  } catch (const std::invalid_argument&) {
  }
  try {
    const Grid rejected(Grid::max_space_dimension() + 1);
    return false;
  } catch (const std::length_error&) {
  }
  return a.OK() && b.OK() && affine.OK();
}
} // namespace

/*!
  \brief Run the gridvaluespublic1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001241
  @verifies PPL-SPEC-001242
  @verifies PPL-SPEC-001243
  @verifies PPL-SPEC-001244
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001247
  @verifies PPL-SPEC-001248
  @verifies PPL-SPEC-001249
  @verifies PPL-SPEC-001250
*/
int
main() {
  Initialization initialization;
  try {
    if (public_grid_values()) {
      return 0;
    }
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
  }
  std::cerr << "Public grid foundation interfaces failed.\n";
  return 1;
}
