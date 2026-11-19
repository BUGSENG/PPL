/* gridpersistencepublic1.cc checks for rational-grid text and ownership.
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
#define PPL_GRID_PERSISTENCE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <sstream>
namespace PPL = Parma_Polyhedra_Library;

namespace {

/* @verifies PPL-SPEC-000031
   @verifies PPL-SPEC-000032 */
struct Initialization {
  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  Initialization() {
#ifdef PPL_GRID_PERSISTENCE_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }

  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  ~Initialization() {
#ifdef PPL_GRID_PERSISTENCE_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};

/*! @verifies PPL-SPEC-001260
 * @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262
 * @verifies PPL-SPEC-001263
 * @verifies PPL-SPEC-001264 */
bool
public_grid_values() {
  using namespace PPL;
  using namespace IO_Operators;
  const Variable x(0);
  Grid value(2);
  value.add_congruence((2 * x %= 1) / 4);
  std::ostringstream out;
  value.ascii_dump(out);
  Grid copy;
  std::istringstream input(out.str());
  if (!copy.ascii_load(input) || copy != value || !copy.OK(true) ||
      copy.space_dimension() != 2 ||
      copy.total_memory_in_bytes() !=
        sizeof(Grid) + copy.external_memory_in_bytes()) {
    return false;
  }
  std::ostringstream display;
  display << Grid(2, EMPTY);
  return display.str() == "false";
}
} // namespace

/*!
  \brief Run the gridpersistencepublic1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001260
  @verifies PPL-SPEC-001261
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001263
  @verifies PPL-SPEC-001264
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
  std::cerr << "Public grid persistence interfaces failed.\n";
  return 1;
}
