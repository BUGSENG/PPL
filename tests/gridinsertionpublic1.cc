/* Bulk generator-insertion checks for rational grids.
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
#define PPL_GRID_INSERTION_MANUAL_INITIALIZATION 1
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
#ifdef PPL_GRID_INSERTION_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }

  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  ~Initialization() {
#ifdef PPL_GRID_INSERTION_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};

/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001272 */
bool
installed_bulk_generator_insertion() {
  using namespace PPL;
  const Variable x(0), y(1);
  for (bool recycled : {false, true}) {
    for (bool directions_only : {false, true}) {
      Congruence_System rows;
      rows.set_space_dimension(2);
      rows.insert((x %= 0) / 2);
      rows.insert((x %= 1) / 2);
      Grid value(rows);
      Grid_Generator_System input;
      input.insert(parameter(3 * x + 0 * y, 2));
      if (!directions_only) {
        input.insert(grid_point(x + 3 * y, 2));
      }
      bool rejected = false;
      try {
        if (recycled) {
          value.add_recycled_grid_generators(input);
        } else {
          value.add_grid_generators(input);
        }
      } catch (const std::invalid_argument&) {
        rejected = true;
      }
      if (rejected != directions_only) {
        return false;
      }
      if (rejected) {
        continue;
      }
      Congruence_System expected;
      expected.set_space_dimension(2);
      expected.insert((2 * x %= 1) / 3);
      expected.insert((2 * y == 3) / 0);
      if (value != Grid(expected) || !value.OK()) {
        return false;
      }
      value.add_grid_generators(value.grid_generators());
      if (value != Grid(expected) || !value.OK()) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001272
 * @verifies PPL-SPEC-001273 */
bool
installed_borrowed_generators_and_fractional_origins() {
  using namespace PPL;
  const Variable x(0), y(1);
  for (unsigned kind = 0; kind < 3; ++kind) {
    Grid_Generator_System rows;
    rows.insert(grid_point(x + 3 * y, 2));
    if (kind == 1) {
      rows.insert(parameter(2 * x, 3));
    }
    if (kind == 2) {
      rows.insert(grid_line(y));
    }
    Grid value(rows);
    const Grid expected(value);
    const auto& gs = value.grid_generators();
    auto i = gs.begin();
    while (!(kind == 0   ? i->is_point()
             : kind == 1 ? i->is_parameter()
                         : i->is_line())) {
      ++i;
    }
    value.add_grid_generator(*i);
    if (value != expected || !value.OK()) {
      return false;
    }
  }
  for (bool recycled : {false, true}) {
    Grid value(Grid_Generator_System(grid_point(x + 0 * y, 2)));
    Grid_Generator_System origin(grid_point());
    if (recycled) {
      value.add_recycled_grid_generators(origin);
    } else {
      value.add_grid_generators(origin);
    }
    Congruence_System expected;
    expected.set_space_dimension(2);
    expected.insert((2 * x %= 0) / 1);
    expected.insert((y == 0) / 0);
    if (value != Grid(expected) || !value.OK()) {
      return false;
    }
  }
  return true;
}
} // namespace

/*!
  \brief Run the gridinsertionpublic1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001271
  @verifies PPL-SPEC-001272
  @verifies PPL-SPEC-001273
*/
int
main() {
  Initialization initialization;
  try {
    if (installed_bulk_generator_insertion() &&
        installed_borrowed_generators_and_fractional_origins()) {
      return 0;
    }
  } catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
  }
  std::cerr << "Installed bulk generator insertion failed.\n";
  return 1;
}
