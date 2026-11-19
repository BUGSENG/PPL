/* gridpersistenceoracle.hh checks for rational-grid text and ownership.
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

#ifndef PPL_gridpersistenceoracle_hh
#define PPL_gridpersistenceoracle_hh 1

#include "gridvalueoracle.hh"
#include <utility>

namespace Grid_Persistence_Oracle {

using namespace Parma_Polyhedra_Library;

/*!
  @verifies PPL-SPEC-001263
*/
inline std::string
dump(const Grid& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/* @verifies PPL-SPEC-001261
   @verifies PPL-SPEC-001262 */
inline std::string
replace_system(std::string data, const char* name,
               const std::string& system) {
  const auto a = data.find('\n', data.find(std::string(name) + " (")) + 1;
  const auto b = data.find(
    std::string(name) == "gen_sys" ? "dimension_kinds" : "gen_sys (", a);
  if (a == 0 || b == std::string::npos) {
    throw std::logic_error("Invalid grid fixture.");
  }
  data.replace(a, b - a, system);
  return data;
}

/* @verifies PPL-SPEC-001261
   @verifies PPL-SPEC-001262 */
template <class T>
std::string
system_dump(const T& system) {
  std::ostringstream out;
  system.ascii_dump(out);
  return out.str();
}

/* @verifies PPL-SPEC-001261
   @verifies PPL-SPEC-001262 */
inline std::vector<std::pair<std::string, std::string>>
invalid_records() {
  const Variable x(0), y(1);
  Grid_Generator_System gs;
  gs.insert(grid_point(0 * y));
  gs.insert(grid_line(x));
  const Grid generator_only(gs);
  const auto base = dump(generator_only);
  std::vector<std::pair<std::string, std::string>> records;
  auto mismatch = base;
  mismatch.replace(0, 11, "space_dim 3");
  records.push_back({"ambient mismatch", mismatch});
  mismatch = base;
  mismatch.replace(
    0, 11, "space_dim " + std::to_string(Grid::max_space_dimension() + 1));
  records.push_back({"unsupported dimension", mismatch});
  const Grid empty_grid(2, EMPTY);
  records.push_back(
    {"empty current generators",
     replace_system(base, "gen_sys",
                    system_dump(empty_grid.grid_generators()))});
  Grid_Generator_System directions;
  directions.insert(grid_line(x + 0 * y));
  records.push_back(
    {"current generators without point",
     replace_system(base, "gen_sys", system_dump(directions))});
  auto none = base;
  const auto pos = none.find("+GS");
  none.replace(pos, 3, "-GS");
  const auto label = none.find("gen_sys (up-to-date)");
  none.replace(label, 20, "gen_sys (not_up-to-date)");
  records.push_back({"no current description", none});
  Grid a(2);
  a.add_congruence((x == 0) / 0);
  a.minimized_grid_generators();
  Grid b(2);
  b.add_congruence((x == 1) / 0);
  b.minimized_grid_generators();
  records.push_back(
    {"different affine restrictions",
     replace_system(dump(a), "gen_sys", system_dump(b.grid_generators()))});
  Grid lattice(2);
  lattice.add_congruence((x %= 0) / 2);
  lattice.minimized_grid_generators();
  Grid finer(2);
  finer.add_congruence((x %= 0) / 4);
  finer.minimized_grid_generators();
  records.push_back({"proper sublattice",
                     replace_system(dump(lattice), "gen_sys",
                                    system_dump(finer.grid_generators()))});
  Grid universe(2);
  universe.minimized_grid_generators();
  records.push_back({"sublattice inside universe",
                     replace_system(dump(universe), "gen_sys",
                                    system_dump(lattice.grid_generators()))});
  Congruence_System contradictory;
  contradictory.set_space_dimension(2);
  contradictory.insert((x == 0) / 0);
  contradictory.insert((x == 1) / 0);
  records.push_back(
    {"inconsistent congruences with supporting point",
     replace_system(dump(universe), "con_sys", system_dump(contradictory))});
  Congruence_System tautology;
  tautology.set_space_dimension(2);
  records.push_back({"empty flag with universe congruences",
                     replace_system(dump(Grid(2, EMPTY)), "con_sys",
                                    system_dump(tautology))});
  return records;
}
} // namespace Grid_Persistence_Oracle
#endif // !defined(PPL_gridpersistenceoracle_hh)
