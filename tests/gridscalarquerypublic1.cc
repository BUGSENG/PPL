/* Affine scalar-query checks for rational grids.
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
#define PPL_GRID_SCALAR_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <stdexcept>
namespace PPL = Parma_Polyhedra_Library;

namespace {

/* @verifies PPL-SPEC-000031
   @verifies PPL-SPEC-000032 */
struct Initialization {
  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  Initialization() {
#ifdef PPL_GRID_SCALAR_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }

  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  ~Initialization() {
#ifdef PPL_GRID_SCALAR_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};

/*! @verifies PPL-SPEC-001265
 * @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269
 * @verifies PPL-SPEC-001270 */
bool
installed_affine_grid_queries() {
  using namespace PPL;
  const Variable x(0), y(1);
  Congruence_System rows;
  rows.set_space_dimension(2);
  rows.insert((2 * x == 1) / 0);
  rows.insert((y %= 0) / 3);
  const Grid grid(rows);
  Coefficient n, d, vn, vd;
  bool attained = false;
  Generator witness = ray(y);
  if (!grid.bounds_from_above(2 * x) || !grid.bounds_from_below(x) ||
      grid.bounds_from_above(y) || grid.bounds_from_below(y)) {
    return false;
  }
  if (!grid.maximize(x, n, d, attained) || n != 1 || d != 2 || !attained ||
      !grid.minimize(x, n, d, attained) || n != 1 || d != 2 || !attained) {
    return false;
  }
  for (bool maximum : {false, true}) {
    if (!(maximum ? grid.maximize(x, n, d, attained, witness)
                  : grid.minimize(x, n, d, attained, witness)) ||
        n != 1 || d != 2 || !attained || !witness.is_point() ||
        grid.relation_with(witness) != Poly_Gen_Relation::subsumes()) {
      return false;
    }
  }
  if (!grid.frequency(x + y, n, d, vn, vd) || n != 3 || d != 1 || vn != 1 ||
      vd != 2) {
    return false;
  }
  const Grid empty(2, EMPTY);
  n = 17;
  d = 19;
  vn = 23;
  vd = 29;
  return !empty.frequency(x, n, d, vn, vd) && n == 17 && d == 19 &&
         vn == 23 && vd == 29 && grid.OK();
}
} // namespace

/*!
  \brief Run the gridscalarquerypublic1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001265
  @verifies PPL-SPEC-001266
  @verifies PPL-SPEC-001267
  @verifies PPL-SPEC-001268
  @verifies PPL-SPEC-001269
  @verifies PPL-SPEC-001270
*/
int
main() {
  Initialization initialization;
  try {
    if (installed_affine_grid_queries()) {
      return 0;
    }
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
  }
  std::cerr << "Installed affine grid queries failed.\n";
  return 1;
}
