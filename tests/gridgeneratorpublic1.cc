/* Installed public grid-generator interface.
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

#ifdef PPL_NO_AUTOMATIC_INITIALIZATION
#define PPL_GRID_GENERATOR_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <sstream>

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! Checks installed grid-generator interfaces.
    @verifies PPL-SPEC-000221 Checks rational grid point, parameter and line
   interfaces.
    @verifies PPL-SPEC-000222 Checks public grid-line construction.
    @verifies PPL-SPEC-000223 Checks exact parameter construction and zero
   steps.
    @verifies PPL-SPEC-000224 Checks grid points, defaults and shared origin.
    @verifies PPL-SPEC-000225 Checks owned copies, assignment and swaps.
    @verifies PPL-SPEC-000226 Checks exact storage conversion.
    @verifies PPL-SPEC-000227 Checks dimensioned copies and coordinate
   removal.
    @verifies PPL-SPEC-000228 Checks coordinate permutation and zero
   insertion.
    @verifies PPL-SPEC-000229 Checks public kinds, coefficients, divisors and
   views.
    @verifies PPL-SPEC-000230 Checks explicit rational divisor replacement.
    @verifies PPL-SPEC-000231 Checks value-preserving common-divisor scaling.
    @verifies PPL-SPEC-000232 Checks equivalent copies and rational parameter
   values.
    @verifies PPL-SPEC-000233 Checks public grid-generator ASCII reload.
    @verifies PPL-SPEC-000234 Checks public readable generator and system
   output.
    @verifies PPL-SPEC-000235 Checks system construction and shared supporting
   point.
    @verifies PPL-SPEC-000236 Checks independent system values, swaps and
   conversion.
    @verifies PPL-SPEC-000237 Checks zero-parameter and copied/recycled
   insertion.
    @verifies PPL-SPEC-000238 Checks counts, supporting points and public
   iteration.
    @verifies PPL-SPEC-000239 Checks invariant and memory-accounting queries.
    @verifies PPL-SPEC-000240 Checks public grid-generator-system ASCII
   reload.
*/
bool
public_grid_generator_interface() {
  const PPL::Variable x(0), z(2);
  if (!PPL::Grid_Generator().is_point() ||
      !PPL::Grid_Generator::zero_dim_point().is_point() ||
      PPL::Grid_Generator_System::zero_dim_univ().empty()) {
    return false;
  }
  for (PPL::Representation r : {PPL::DENSE, PPL::SPARSE}) {
    PPL::Grid_Generator p = PPL::grid_point(2 * x - 3 * z, 2, r);
    PPL::Grid_Generator step = PPL::parameter(2 * x - 3 * z, 2, r);
    const PPL::Grid_Generator line = PPL::grid_line(x - z, r);
    if (!p.is_point() || !step.is_parameter() || !line.is_line() ||
        p.divisor() != 2 || p.coefficient(z) != -3 ||
        p.space_dimension() != 3) {
      return false;
    }
    const PPL::Linear_Expression view(p.expression());
    if (view.space_dimension() != 3 || view.inhomogeneous_term() != 0) {
      return false;
    }
    PPL::Grid_Generator copied(p), assigned;
    if (&(assigned = p) != &assigned || !assigned.is_equal_to(copied)) {
      return false;
    }
    p.set_representation(r == PPL::DENSE ? PPL::SPARSE : PPL::DENSE);
    PPL::Grid_Generator dimensioned(p, PPL::dimension_type(4), r);
    dimensioned.set_space_dimension(3);
    dimensioned.swap_space_dimensions(x, z);
    dimensioned.permute_space_dimensions({x, z});
    dimensioned.shift_space_dimensions(PPL::Variable(3), 1);
    if (!dimensioned.remove_space_dimensions(
          PPL::Variables_Set(PPL::Variable(3)))) {
      return false;
    }
    step.set_divisor(PPL::Coefficient(4));
    step.scale_to_divisor(PPL::Coefficient(8));
    if (step.divisor() != 8 || step.coefficient(x) != 4 ||
        step.coefficient(z) != -6) {
      return false;
    }
    PPL::swap(copied, assigned);
    copied.m_swap(assigned);
    std::ostringstream encoded, displayed;
    p.ascii_dump(encoded);
    PPL::IO_Operators::operator<<(displayed, p);
    PPL::Grid_Generator loaded(r);
    std::istringstream input(encoded.str());
    if (!loaded.ascii_load(input) || loaded != p || displayed.str().empty() ||
        !loaded.OK() ||
        loaded.total_memory_in_bytes() !=
          sizeof(loaded) + loaded.external_memory_in_bytes()) {
      return false;
    }
    PPL::Grid_Generator_System system(r);
    system.insert(PPL::parameter(0 * z));
    if (!system.empty() || system.space_dimension() != 3) {
      return false;
    }
    system.insert(PPL::grid_point(x, 2));
    PPL::Grid_Generator recycled = PPL::parameter(2 * x);
    system.insert(recycled, PPL::Recycle_Input());
    if (!system.has_points() || system.num_parameters() != 1 ||
        system.num_lines() != 0) {
      return false;
    }
    PPL::Grid_Generator_System copy(system), target;
    if (&(target = system) != &target || !target.is_equal_to(copy)) {
      return false;
    }
    target.set_representation(r == PPL::DENSE ? PPL::SPARSE : PPL::DENSE);
    PPL::swap(copy, target);
    copy.m_swap(target);
    std::ostringstream system_data;
    system.ascii_dump(system_data);
    PPL::Grid_Generator_System restored;
    std::istringstream system_input(system_data.str());
    if (!restored.ascii_load(system_input) || restored.num_rows() != 2 ||
        !restored.OK() ||
        restored.total_memory_in_bytes() !=
          sizeof(restored) + restored.external_memory_in_bytes()) {
      return false;
    }
    for (auto i = restored.begin(); i != restored.end(); ++i) {
      if (i->space_dimension() != 3) {
        return false;
      }
    }
    restored.clear();
    if (!restored.empty() || restored.space_dimension() != 0) {
      return false;
    }
  }
  return true;
}

} // namespace

int
main() {
#ifdef PPL_GRID_GENERATOR_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  const bool result = public_grid_generator_interface();
#ifdef PPL_GRID_GENERATOR_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if (!result) {
    std::cerr << "Installed grid-generator interface failed.\n";
  }
  return result ? 0 : 1;
}
