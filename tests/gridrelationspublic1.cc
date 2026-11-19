/* gridrelationspublic1.cc checks for grid comparisons and relations.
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
#define PPL_GRID_RELATIONS_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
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
#ifdef PPL_GRID_RELATIONS_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }

  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  ~Initialization() {
#ifdef PPL_GRID_RELATIONS_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};

/*! @verifies PPL-SPEC-001251
 * @verifies PPL-SPEC-001252
 * @verifies PPL-SPEC-001253
 * @verifies PPL-SPEC-001254
 * @verifies PPL-SPEC-001255
 * @verifies PPL-SPEC-001256
 * @verifies PPL-SPEC-001257
 * @verifies PPL-SPEC-001258
 * @verifies PPL-SPEC-001259 */
bool
public_grid_values() {
  using namespace PPL;
  static_assert(std::is_same_v<decltype(Grid().hash_code()), int32_t>);
  const Variable x(0), y(1);
  Congruence_System rows;
  rows.set_space_dimension(2);
  rows.insert((x %= 1) / 2);
  const Grid odd(rows), integer(2, UNIVERSE), empty(2, EMPTY);
  Grid copy(odd.grid_generators());
  if (!(copy == odd) || copy != odd || copy.hash_code() != odd.hash_code() ||
      !integer.contains(odd) || !integer.strictly_contains(odd) ||
      odd.strictly_contains(copy) || empty.strictly_contains(odd) ||
      !odd.contains(empty) || !empty.is_disjoint_from(odd) ||
      odd.is_disjoint_from(odd)) {
    return false;
  }
  if (odd.relation_with((x %= 0) / 2) != Poly_Con_Relation::is_disjoint() ||
      odd.relation_with(y >= 0) != Poly_Con_Relation::strictly_intersects() ||
      odd.relation_with(grid_point(x)) != Poly_Gen_Relation::subsumes() ||
      odd.relation_with(parameter(2 * x)) != Poly_Gen_Relation::subsumes() ||
      odd.relation_with(grid_line(x)) != Poly_Gen_Relation::nothing() ||
      odd.relation_with(closure_point(x)) != Poly_Gen_Relation::subsumes() ||
      odd.relation_with(ray(y)) != Poly_Gen_Relation::subsumes()) {
    return false;
  }
  rows.insert((x %= 0) / 2);
  for (unsigned q = 0; q < 2; ++q) {
    const Grid cold(rows);
    const auto relation =
      q == 0 ? cold.relation_with(parameter(y)) : cold.relation_with(ray(y));
    if (relation != Poly_Gen_Relation::nothing() || !cold.is_empty()) {
      return false;
    }
  }
  return odd.OK() && copy.OK();
}
} // namespace

/*!
  \brief Run the gridrelationspublic1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001251
  @verifies PPL-SPEC-001252
  @verifies PPL-SPEC-001253
  @verifies PPL-SPEC-001254
  @verifies PPL-SPEC-001255
  @verifies PPL-SPEC-001256
  @verifies PPL-SPEC-001257
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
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
  std::cerr << "Public grid relation interfaces failed.\n";
  return 1;
}
