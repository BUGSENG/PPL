/* Adapters for polyhedral operations in the language interfaces.
   Copyright (C) 2001-2010 Roberto Bagnara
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
site: https://bugseng.com/ppl . */

#ifndef PPL_interfaced_polyhedra_hh
#define PPL_interfaced_polyhedra_hh 1

#include <stdexcept>
#include <utility>

namespace Parma_Polyhedra_Library::Interfaces {

/* @satisfies PPL-SPEC-001557 */
inline const C_Polyhedron&
closed_polyhedron_for_interfaces(const Polyhedron& ph) {
  if (!is_necessarily_closed_for_interfaces(ph)) {
    throw std::invalid_argument("This operation requires a closed polyhedron.");
  }
  return static_cast<const C_Polyhedron&>(ph);
}

/* @satisfies PPL-SPEC-001557 */
inline C_Polyhedron&
closed_polyhedron_for_interfaces(Polyhedron& ph) {
  (void) closed_polyhedron_for_interfaces(std::as_const(ph));
  return static_cast<C_Polyhedron&>(ph);
}

// Lists have no ambient-dimension metadata. Complete omitted zero
// coordinates after rejecting generators outside the receiver's space.
/* @satisfies PPL-SPEC-001557 */
inline void
complete_generator_space_for_interfaces(Generator_System& rates,
                                        dimension_type dimension) {
  if (rates.space_dimension() > dimension) {
    throw std::invalid_argument("A rate generator exceeds the ambient dimension.");
  }
  rates.set_space_dimension(dimension);
}

/*! @satisfies PPL-SPEC-001669 */
inline bool
mixed_integer_satisfiable_for_interfaces(dimension_type dimension,
                                         Constraint_System cs,
                                         const Variables_Set& integers) {
  if (dimension > MIP_Problem::max_space_dimension()) {
    throw std::length_error("Mixed-integer feasibility dimension limit exceeded.");
  }
  if (cs.space_dimension() > dimension) {
    throw std::invalid_argument("A constraint exceeds the ambient dimension.");
  }
  cs.set_space_dimension(dimension);
  return is_mixed_integer_satisfiable(cs, integers);
}

} // namespace Parma_Polyhedra_Library::Interfaces

#endif // !defined(PPL_interfaced_polyhedra_hh)
