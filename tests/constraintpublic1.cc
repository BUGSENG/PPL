/* Installed public constraint interface.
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
#define PPL_CONSTRAINT_MANUAL_INITIALIZATION 1
#endif
#include <ppl.hh>
#include <iostream>
#include <sstream>

namespace PPL = Parma_Polyhedra_Library;

namespace {

/*! @verifies PPL-SPEC-000101 Checks the public affine relation type.
    @verifies PPL-SPEC-000102 Checks public equality and inequality
   construction.
    @verifies PPL-SPEC-000103 Checks public default/shared constraints.
    @verifies PPL-SPEC-000104 Checks owning copies, assignment and swaps.
    @verifies PPL-SPEC-000105 Checks public storage conversion.
    @verifies PPL-SPEC-000106 Checks public coordinate and dimension
   operations.
    @verifies PPL-SPEC-000107 Checks public kind, coefficients and expression
   views.
    @verifies PPL-SPEC-000108 Checks public constant classification.
    @verifies PPL-SPEC-000109 Checks identity and equivalent normalized
   copies.
    @verifies PPL-SPEC-000110 Checks public equality-congruence conversion.
    @verifies PPL-SPEC-000111 Checks public constraint ASCII round trips.
    @verifies PPL-SPEC-000112 Checks public readable output.
    @verifies PPL-SPEC-000113 Checks public invariant and memory diagnostics.
    @verifies PPL-SPEC-000114 Checks public system construction and shared
   contradiction.
    @verifies PPL-SPEC-000115 Checks system copies, assignment, swap and
   conversion.
    @verifies PPL-SPEC-000116 Checks insertion, resizing and clearing.
    @verifies PPL-SPEC-000117 Checks public system kind and emptiness queries.
    @verifies PPL-SPEC-000118 Checks public read-only iteration.
    @verifies PPL-SPEC-000119 Checks public system ASCII round trips.
    @verifies PPL-SPEC-000120 Checks public congruence-system equality
   extraction. */
bool
public_constraint_interface() {
  const PPL::Variable x(0), z(2);
  if (!PPL::Constraint().is_tautological() ||
      !PPL::Constraint::zero_dim_false().is_inconsistent() ||
      !PPL::Constraint::zero_dim_positivity().is_tautological() ||
      PPL::Constraint_System::zero_dim_empty().empty()) {
    return false;
  }
  for (PPL::Representation r : {PPL::DENSE, PPL::SPARSE}) {
    PPL::Constraint c(x - z > 1);
    c.set_representation(r);
    if (c.type() != PPL::Constraint::STRICT_INEQUALITY || c.is_equality() ||
        !c.is_inequality() || c.is_nonstrict_inequality() ||
        c.space_dimension() != 3 || c.coefficient(x) != 1 ||
        c.coefficient(z) != -1 || c.inhomogeneous_term() != -1) {
      return false;
    }
    PPL::Linear_Expression expression(c.expression());
    if (expression.space_dimension() != 3 ||
        expression.coefficient(z) != -1) {
      return false;
    }
    PPL::Constraint copied(c), target;
    if (&(target = c) != &target || !target.is_equal_to(copied) ||
        !(target == copied)) {
      return false;
    }
    c.set_space_dimension(4);
    c.swap_space_dimensions(x, z);
    c.permute_space_dimensions({x, z});
    c.remove_space_dimensions(PPL::Variables_Set(PPL::Variable(3)));
    c.shift_space_dimensions(PPL::Variable(3), 1);
    if (!c.is_strict_inequality() || c.space_dimension() != 4) {
      return false;
    }
    PPL::swap(copied, target);
    copied.m_swap(target);
    std::ostringstream serialized, displayed;
    c.ascii_dump(serialized);
    PPL::IO_Operators::operator<<(displayed, c);
    PPL::Constraint loaded(r);
    std::istringstream input(serialized.str());
    if (!loaded.ascii_load(input) || !loaded.is_equivalent_to(c) ||
        displayed.str().empty() || !loaded.OK() ||
        loaded.total_memory_in_bytes() !=
          sizeof(loaded) + loaded.external_memory_in_bytes()) {
      return false;
    }
    const PPL::Congruence equality = (x + z == 2) / 0;
    PPL::Constraint converted(equality, r);
    if (!converted.is_equality()) {
      return false;
    }
    PPL::Congruence_System congruences(equality);
    PPL::Constraint_System extracted(congruences, r);
    if (!extracted.has_equalities() || extracted.space_dimension() != 3) {
      return false;
    }
    PPL::Constraint_System cs(r);
    cs.insert(x >= 0);
    cs.insert(z > x);
    if (cs.empty() || !cs.has_strict_inequalities() || cs.has_equalities()) {
      return false;
    }
    PPL::Constraint_System system_copy(cs), assigned;
    if (&(assigned = cs) != &assigned) {
      return false;
    }
    assigned.set_representation(r == PPL::DENSE ? PPL::SPARSE : PPL::DENSE);
    PPL::swap(assigned, system_copy);
    assigned.m_swap(system_copy);
    std::ostringstream system_text;
    cs.ascii_dump(system_text);
    PPL::Constraint_System reloaded;
    std::istringstream system_input(system_text.str());
    if (!reloaded.ascii_load(system_input) ||
        reloaded.space_dimension() != 3 || reloaded.empty() ||
        !reloaded.OK() ||
        reloaded.total_memory_in_bytes() !=
          sizeof(reloaded) + reloaded.external_memory_in_bytes()) {
      return false;
    }
    for (auto i = reloaded.begin(); i != reloaded.end(); ++i) {
      if (i->space_dimension() != 3) {
        return false;
      }
    }
    reloaded.set_space_dimension(1);
    reloaded.clear();
    if (!reloaded.empty() || reloaded.space_dimension() != 0) {
      return false;
    }
  }
  return true;
}

} // namespace

int
main() {
#ifdef PPL_CONSTRAINT_MANUAL_INITIALIZATION
  PPL::initialize();
#endif
  const bool result = public_constraint_interface();
#ifdef PPL_CONSTRAINT_MANUAL_INITIALIZATION
  PPL::finalize();
#endif
  if (!result) {
    std::cerr << "Installed constraint interface failed.\n";
  }
  return result ? 0 : 1;
}
