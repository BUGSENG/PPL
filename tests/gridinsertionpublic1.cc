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
site: http://bugseng.com/products/ppl/ . */


#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_GRID_INSERTION_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <stdexcept>
namespace PPL=Parma_Polyhedra_Library;
namespace {
struct Initialization {
  Initialization() {
#ifdef PPL_GRID_INSERTION_MANUAL_INITIALIZATION
    PPL::initialize();
#endif
  }
  ~Initialization() {
#ifdef PPL_GRID_INSERTION_MANUAL_INITIALIZATION
    PPL::finalize();
#endif
  }
};
/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001272 */
bool installed_bulk_generator_insertion() {
  using namespace PPL;const Variable x(0),y(1);
  for(bool recycled:{false,true}) for(bool directions_only:{false,true}) {
    Congruence_System rows;rows.set_space_dimension(2);
    rows.insert((x%=0)/2);rows.insert((x%=1)/2);Grid value(rows);
    Grid_Generator_System input;input.insert(parameter(3*x+0*y,2));
    if(!directions_only) input.insert(grid_point(x+3*y,2));
    bool rejected=false;
    try {if(recycled) value.add_recycled_grid_generators(input);else value.add_grid_generators(input);}
    catch(const std::invalid_argument&) {rejected=true;}
    if(rejected!=directions_only) return false;
    if(rejected) continue;
    Congruence_System expected;expected.set_space_dimension(2);
    expected.insert((2*x%=1)/3);expected.insert((2*y==3)/0);
    if(value!=Grid(expected) || !value.OK()) return false;
    value.add_grid_generators(value.grid_generators());
    if(value!=Grid(expected) || !value.OK()) return false;
  }
  return true;
}
}
int main() {
  Initialization initialization;
  try {if(installed_bulk_generator_insertion()) return 0;}
  catch(const std::exception& e) {std::cerr<<e.what()<<'\n';}
  std::cerr<<"Installed bulk generator insertion failed.\n";return 1;
}
