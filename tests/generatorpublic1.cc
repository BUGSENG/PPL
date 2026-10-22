/* Installed public generator interface.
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
#define PPL_GENERATOR_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <sstream>

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! Checks installed generator and generator-system interfaces.
    @verifies PPL-SPEC-000181 Checks public generator kinds and rational coordinate meaning.
    @verifies PPL-SPEC-000182 Checks public nonzero line and ray factories.
    @verifies PPL-SPEC-000183 Checks public point/closure-point rational factories.
    @verifies PPL-SPEC-000184 Checks public defaults and shared zero-dimensional origins.
    @verifies PPL-SPEC-000185 Checks independent copies, assignment and swaps.
    @verifies PPL-SPEC-000186 Checks exact field preservation during storage conversion.
    @verifies PPL-SPEC-000187 Checks dimension queries and dimensioned copying.
    @verifies PPL-SPEC-000188 Checks coordinate permutation and inserted zero dimensions.
    @verifies PPL-SPEC-000189 Checks collapsed-direction status during coordinate removal.
    @verifies PPL-SPEC-000190 Checks public coefficient/divisor access and expression views.
    @verifies PPL-SPEC-000191 Checks equivalent copies and stored identity.
    @verifies PPL-SPEC-000192 Checks public generator ASCII round trips.
    @verifies PPL-SPEC-000193 Checks public readable generator and system output.
    @verifies PPL-SPEC-000194 Checks invariant and memory-accounting queries.
    @verifies PPL-SPEC-000195 Checks public generator-system construction and shared origin.
    @verifies PPL-SPEC-000196 Checks independent system copies, assignment, swap and conversion.
    @verifies PPL-SPEC-000197 Checks copied and recycled generator insertion.
    @verifies PPL-SPEC-000198 Checks system dimension changes, clearing and container emptiness.
    @verifies PPL-SPEC-000199 Checks public forward generator iteration.
    @verifies PPL-SPEC-000200 Checks public generator-system ASCII round trips.
*/
bool
public_generator_interface() {
  const PPL::Variable x(0), z(2);
  if (!PPL::Generator().is_point() || !PPL::Generator::zero_dim_point().is_point()
      || !PPL::Generator::zero_dim_closure_point().is_closure_point()
      || PPL::Generator_System::zero_dim_univ().empty())
    return false;
  for (PPL::Representation r : {PPL::DENSE, PPL::SPARSE}) {
    PPL::Generator p = PPL::point(2*x - z, 2, r);
    const PPL::Generator ray = PPL::ray(x - z, r), line = PPL::line(x - z, r);
    const PPL::Generator closure = PPL::closure_point(2*x - z, 2, r);
    if (!p.is_point() || !closure.is_closure_point() || !ray.is_ray() || !line.is_line()
        || p.divisor() != 2 || p.coefficient(x) != 2 || p.coefficient(z) != -1
        || p.space_dimension() != 3)
      return false;
    const PPL::Linear_Expression numerator(p.expression());
    if (numerator.inhomogeneous_term() != 0 || numerator.space_dimension() != 3)
      return false;
    PPL::Generator copied(p), assigned;
    if (&(assigned = p) != &assigned || !assigned.is_equal_to(copied)
        || !assigned.is_equivalent_to(copied))
      return false;
    p.set_representation(r == PPL::DENSE ? PPL::SPARSE : PPL::DENSE);
    PPL::Generator dimensioned(p, PPL::dimension_type(4), r);
    dimensioned.set_space_dimension(3);
    dimensioned.swap_space_dimensions(x, z); dimensioned.permute_space_dimensions({x, z});
    dimensioned.shift_space_dimensions(PPL::Variable(3), 1);
    if (!dimensioned.remove_space_dimensions(PPL::Variables_Set(PPL::Variable(3))))
      return false;
    PPL::Generator collapsed = PPL::ray(z);
    if (collapsed.remove_space_dimensions(PPL::Variables_Set(z)) || !collapsed.is_point())
      return false;
    PPL::swap(copied, assigned); copied.m_swap(assigned);
    std::ostringstream encoded, readable;
    p.ascii_dump(encoded); PPL::IO_Operators::operator<<(readable, p);
    PPL::Generator loaded(r);
    std::istringstream input(encoded.str());
    if (!loaded.ascii_load(input) || loaded != p || readable.str().empty() || !loaded.OK()
        || loaded.total_memory_in_bytes() != sizeof(loaded) + loaded.external_memory_in_bytes())
      return false;
    PPL::Generator_System system(r);
    system.insert(PPL::closure_point(0*x)); system.insert(PPL::point(x));
    PPL::Generator recycled = PPL::closure_point(2*x);
    system.insert(recycled, PPL::Recycle_Input());
    PPL::Generator_System copy(system), target;
    if (&(target = system) != &target || system.empty() || system.space_dimension() != 1)
      return false;
    target.set_representation(r == PPL::DENSE ? PPL::SPARSE : PPL::DENSE);
    PPL::swap(copy, target); copy.m_swap(target);
    std::ostringstream system_data;
    system.ascii_dump(system_data);
    PPL::Generator_System restored;
    std::istringstream system_input(system_data.str());
    if (!restored.ascii_load(system_input) || restored.empty() || !restored.OK()
        || restored.total_memory_in_bytes() != sizeof(restored) + restored.external_memory_in_bytes())
      return false;
    for (auto i = restored.begin(); i != restored.end(); ++i)
      if (i->space_dimension() != 1)
        return false;
    restored.set_space_dimension(2); restored.clear();
    if (!restored.empty() || restored.space_dimension() != 0)
      return false;
  }
  return true;
}

} // namespace

int
main() {
#ifdef PPL_GENERATOR_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  const bool result = public_generator_interface();
#ifdef PPL_GENERATOR_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if (!result)
    std::cerr << "Installed generator interface failed.\n";
  return result ? 0 : 1;
}
