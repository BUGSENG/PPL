/* Descriptor identity and revised PIP tableau tests.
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

#include "ppl_test.hh"

namespace {

/*! @verifies PPL-SPEC-001645 */
bool
retained_constraint_sequence_identity() {
  Variable x(0), y(1);
  Constraint_System first;
  first.insert(x >= 0);
  first.insert(y <= 2);
  Constraint_System copy(first);
  copy.set_representation(copy.representation() == DENSE ? SPARSE : DENSE);
  if (!(first == copy) || first != copy) {
    return false;
  }
  Constraint_System changed(copy);
  changed.insert(x <= 7);
  if (first == changed || !(first != changed)) {
    return false;
  }
  Constraint_System empty, dimensioned;
  dimensioned.set_space_dimension(2);
  return !(empty == dimensioned) && empty != dimensioned &&
         first.space_dimension() == 2 && copy.space_dimension() == 2;
}

/*! @verifies PPL-SPEC-001645 */
bool
retained_generator_sequence_identity() {
  Variable x(0), y(1);
  Generator_System first;
  first.insert(point(x));
  first.insert(ray(y));
  Generator_System copy(first);
  copy.set_representation(copy.representation() == DENSE ? SPARSE : DENSE);
  if (!(first == copy) || first != copy) {
    return false;
  }
  Generator_System changed(copy);
  changed.insert(point(2 * x));
  if (first == changed || !(first != changed)) {
    return false;
  }
  Generator_System empty, dimensioned;
  dimensioned.set_space_dimension(2);
  return !(empty == dimensioned) && empty != dimensioned;
}

/*! @verifies PPL-SPEC-001645 */
bool
zero_extended_affine_comparison() {
  Variable x(0), y(1);
  for (Representation a : {DENSE, SPARSE}) {
    for (Representation b : {DENSE, SPARSE}) {
      Linear_Expression first(2 * x + 3, a), same(2 * x + 3, b);
      same.set_space_dimension(4);
      Linear_Expression constant(2 * x + 4, b), homogeneous(3 * x - 5, b);
      if (compare(first, same) != 0 || compare(same, first) != 0 ||
          compare(first, constant) != -1 || compare(constant, first) != 1 ||
          compare(first, homogeneous) != -2 ||
          compare(homogeneous, first) != 2) {
        return false;
      }
      Linear_Expression high(2 * x + y + 3, b);
      if (compare(first, high) != -2 || compare(high, first) != 2) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001316 */
bool
interface_topology_adapter() {
  const C_Polyhedron closed(1);
  const NNC_Polyhedron open(1);
  return Interfaces::is_necessarily_closed_for_interfaces(closed) &&
         !Interfaces::is_necessarily_closed_for_interfaces(open);
}

} // namespace

BEGIN_MAIN
DO_TEST(retained_constraint_sequence_identity);
DO_TEST(retained_generator_sequence_identity);
DO_TEST(zero_extended_affine_comparison);
DO_TEST(interface_topology_adapter);
END_MAIN
