/* Octagonal_Shape class implementation (non-inline functions).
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

#include "ppl-config.h"
#include "Octagonal_Shape_defs.hh"

namespace PPL = Parma_Polyhedra_Library;

/*! \if Include_Implementation_Details
  \relates Parma_Polyhedra_Library::Octagonal_Shape
    Extracts signed coordinates for an octagonal constraint.
    @satisfies PPL-SPEC-001151
    @satisfies PPL-SPEC-001152
    @satisfies PPL-SPEC-001167
    @satisfies PPL-SPEC-001168
    @satisfies PPL-SPEC-001169
    @satisfies PPL-SPEC-001170

  \endif
*/
bool
PPL::Octagonal_Shape_Helper
::extract_octagonal_difference(const Constraint& c,
                               const dimension_type c_space_dim,
                               dimension_type& c_num_vars,
                               dimension_type& c_first_var,
                               dimension_type& c_second_var,
                               Coefficient& c_coeff) {
  // Check for preconditions.
  PPL_ASSERT(c.space_dimension() == c_space_dim);
  PPL_ASSERT(c_num_vars == 0 && c_first_var == 0 && c_second_var == 0);

  c_first_var = c.expression().first_nonzero(dimension_type{1}, c_space_dim + 1);

  if (c_first_var == (c_space_dim + 1)) {
    return true;
  }

  ++c_num_vars;
  --c_first_var;

  c_second_var = c.expression().first_nonzero(c_first_var + 2, c_space_dim + 1);

  if (c_second_var == (c_space_dim + 1)) {
    const Coefficient& c0 = c.coefficient(Variable(c_first_var));
    c_first_var *= 2;
    if (sgn(c0) < 0) {
      c_second_var = c_first_var;
      ++c_first_var;
    }
    else {
      c_second_var = c_first_var + 1;
    }
    c_coeff = c0;
    return true;
  }

  ++c_num_vars;
  --c_second_var;

  if (!c.expression().all_zeroes(c_second_var + 2, c_space_dim + 1)) {
    return false;
  }

  using std::swap;

  // Put the larger variable first so that the signed matrix indices below
  // identify an entry in the stored half of the coherent OR_Matrix.
  // Callers use direct row access and rely on this ordering.
  swap(c_first_var, c_second_var);

  // Make sure that `c' is indeed an octagonal difference,
  // i.e., it is of this form:
  //   (+/-) a*x (+/-) a*y <=/= b.
  const Coefficient& c0 = c.coefficient(Variable(c_first_var));
  const Coefficient& c1 = c.coefficient(Variable(c_second_var));
  if ((c0 != c1) && (c0 != -c1)) {
    // Constraint `c' is not an octagonal difference.
    return false;
  }
  c_first_var *= 2;
  c_second_var *= 2;
  if (sgn(c0) < 0) {
    ++c_first_var;
  }
  if (sgn(c1) > 0) {
    ++c_second_var;
  }
  c_coeff = c0;

  return true;
}

// Preserve the scaled-term interface used by existing query paths.
bool
PPL::Octagonal_Shape_Helper
::extract_octagonal_difference(const Constraint& c,
                               const dimension_type c_space_dim,
                               dimension_type& c_num_vars,
                               dimension_type& c_first_var,
                               dimension_type& c_second_var,
                               Coefficient& c_coeff,
                               Coefficient& c_term) {
  if (!extract_octagonal_difference(c, c_space_dim, c_num_vars,
                                    c_first_var, c_second_var, c_coeff)) {
    return false;
  }
  c_term = c.inhomogeneous_term();
  if (c_num_vars == 1) {
    c_term *= 2;
  }
  return true;
}
