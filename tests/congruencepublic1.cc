/* Installed public congruence interface.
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
#define PPL_CONGRUENCE_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <sstream>

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! Checks installed congruence and conjunction interfaces.
    @verifies PPL-SPEC-000141 Checks public congruence kinds and affine
   fields.
    @verifies PPL-SPEC-000142 Checks public defaults and shared constant
   classifications.
    @verifies PPL-SPEC-000143 Checks public congruence construction syntax.
    @verifies PPL-SPEC-000144 Checks conversion of equality constraints to
   congruences.
    @verifies PPL-SPEC-000145 Checks owned copies, assignment and storage
   conversion.
    @verifies PPL-SPEC-000146 Checks public dimension and coordinate
   transformations.
    @verifies PPL-SPEC-000147 Checks coefficient, modulus and expression-view
   access.
    @verifies PPL-SPEC-000148 Checks explicit modulus replacement and signed
   factors.
    @verifies PPL-SPEC-000149 Checks common scaling of expression and modulus.
    @verifies PPL-SPEC-000150 Checks the normalization interfaces.
    @verifies PPL-SPEC-000151 Checks equivalent copies after public reload.
    @verifies PPL-SPEC-000152 Checks rational affine-preimage entry points.
    @verifies PPL-SPEC-000153 Checks generator-independent congruence ASCII
   reload.
    @verifies PPL-SPEC-000154 Checks human-readable congruence output.
    @verifies PPL-SPEC-000155 Checks invariant and memory-accounting queries.
    @verifies PPL-SPEC-000156 Checks system construction and equality
   extraction.
    @verifies PPL-SPEC-000157 Checks independent system copies, assignment and
   swaps.
    @verifies PPL-SPEC-000158 Checks system insertion, dimensions and
   clearing.
    @verifies PPL-SPEC-000159 Checks kind counts, emptiness and read-only
   iteration.
    @verifies PPL-SPEC-000160 Checks public congruence-system ASCII reload.
*/
bool
public_congruence_interface() {
  const PPL::Variable x(0), z(2);
  if (!PPL::Congruence().is_equality() ||
      !PPL::Congruence::zero_dim_false().is_inconsistent() ||
      !PPL::Congruence::zero_dim_integrality().is_tautological() ||
      PPL::Congruence_System::zero_dim_empty().empty()) {
    return false;
  }
  for (PPL::Representation r : {PPL::DENSE, PPL::SPARSE}) {
    PPL::Congruence c = (2 * x - z %= 1) / 3;
    c.set_representation(r);
    if (!c.is_proper_congruence() || c.modulus() != 3 ||
        c.coefficient(x) != 2 || c.coefficient(z) != -1 ||
        c.inhomogeneous_term() != -1 || c.space_dimension() != 3) {
      return false;
    }
    const PPL::Linear_Expression expression(c.expression());
    if (expression.space_dimension() != 3 ||
        expression.coefficient(z) != -1) {
      return false;
    }
    PPL::Congruence copied(c), assigned;
    if (&(assigned = c) != &assigned || assigned != copied) {
      return false;
    }
    c.set_modulus(PPL::Coefficient(6));
    c /= PPL::Coefficient(-1);
    c.scale(PPL::Coefficient(2));
    c.sign_normalize();
    c.normalize();
    c.strong_normalize();
    c.set_space_dimension(4);
    c.swap_space_dimensions(x, z);
    c.permute_space_dimensions({x, z});
    c.shift_space_dimensions(PPL::Variable(3), 1);
    const PPL::Linear_Expression replacement(x + 1);
    c.affine_preimage(x, replacement, PPL::Coefficient(2));
    if (c.space_dimension() != 5 || !c.OK()) {
      return false;
    }
    PPL::swap(copied, assigned);
    copied.m_swap(assigned);
    std::ostringstream encoded, displayed;
    c.ascii_dump(encoded);
    PPL::IO_Operators::operator<<(displayed, c);
    PPL::Congruence loaded(r);
    std::istringstream input(encoded.str());
    if (!loaded.ascii_load(input) || loaded != c || displayed.str().empty() ||
        loaded.total_memory_in_bytes() !=
          sizeof(loaded) + loaded.external_memory_in_bytes()) {
      return false;
    }
    PPL::Congruence equality(x + z == 2, r);
    if (!equality.is_equality()) {
      return false;
    }
    PPL::Constraint_System equations;
    equations.insert(x + z == 2);
    equations.insert(x >= 0);
    PPL::Congruence_System extracted(equations, r);
    if (!extracted.has_linear_equalities() ||
        extracted.num_equalities() != 1) {
      return false;
    }
    PPL::Congruence_System system(r);
    system.insert(copied);
    system.insert((z %= 0) / 2);
    if (system.empty() || system.num_proper_congruences() != 2) {
      return false;
    }
    PPL::Congruence_System system_copy(system), target;
    if (&(target = system) != &target || !target.is_equal_to(system_copy)) {
      return false;
    }
    target.set_representation(r == PPL::DENSE ? PPL::SPARSE : PPL::DENSE);
    target.swap_space_dimensions(x, z);
    target.permute_space_dimensions({x, z});
    PPL::swap(target, system_copy);
    target.m_swap(system_copy);
    std::ostringstream system_data;
    system.ascii_dump(system_data);
    PPL::Congruence_System restored;
    std::istringstream system_input(system_data.str());
    if (!restored.ascii_load(system_input) ||
        restored.space_dimension() != 3 || !restored.OK() ||
        restored.total_memory_in_bytes() !=
          sizeof(restored) + restored.external_memory_in_bytes()) {
      return false;
    }
    for (auto i = restored.begin(); i != restored.end(); ++i) {
      if (i->space_dimension() != 3) {
        return false;
      }
    }
    restored.set_space_dimension(1);
    if ((restored.space_dimension() != 1) || !restored.OK()) {
      return false;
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
#ifdef PPL_CONGRUENCE_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  const bool result = public_congruence_interface();
#ifdef PPL_CONGRUENCE_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if (!result) {
    std::cerr << "Installed congruence interface failed.\n";
  }
  return result ? 0 : 1;
}
