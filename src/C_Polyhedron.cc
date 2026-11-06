/* C_Polyhedron class implementation (non-inline functions).
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#include "ppl-config.h"
#include "C_Polyhedron_defs.hh"
#include "NNC_Polyhedron_defs.hh"
#include "Grid_defs.hh"
#include "algorithms.hh"
#include "Scalar_Products_inlines.hh"

namespace PPL = Parma_Polyhedra_Library;

PPL::C_Polyhedron::C_Polyhedron(const NNC_Polyhedron& y, Complexity_Class)
  : Polyhedron(NECESSARILY_CLOSED, y.space_dimension(), UNIVERSE) {
  const Constraint_System& cs = y.constraints();
  for (const Constraint& c : std::as_const(cs)) {
    if (c.is_strict_inequality()) {
      const Linear_Expression expr(c.expression());
      add_constraint(expr >= 0);
    }
    else {
      add_constraint(c);
    }
  }
  PPL_ASSERT_HEAVY(OK());
}

PPL::C_Polyhedron::C_Polyhedron(const Congruence_System& cgs)
  : Polyhedron(NECESSARILY_CLOSED,
               check_space_dimension_overflow(cgs.space_dimension(),
                                              NECESSARILY_CLOSED,
                                              "C_Polyhedron(cgs)",
                                              "the space dimension of cgs "
                                              "exceeds the maximum allowed "
                                              "space dimension"),
               UNIVERSE) {
  add_congruences(cgs);
}

PPL::C_Polyhedron::C_Polyhedron(Congruence_System& cgs, Recycle_Input)
  : Polyhedron(NECESSARILY_CLOSED,
               check_space_dimension_overflow(cgs.space_dimension(),
                                              NECESSARILY_CLOSED,
                                              "C_Polyhedron(cgs, recycle)",
                                              "the space dimension of cgs "
                                              "exceeds the maximum allowed "
                                              "space dimension"),
               UNIVERSE) {
  add_congruences(cgs);
}

PPL::C_Polyhedron::C_Polyhedron(const Grid& grid, Complexity_Class)
  : Polyhedron(NECESSARILY_CLOSED,
               check_space_dimension_overflow(grid.space_dimension(),
                                              NECESSARILY_CLOSED,
                                              "C_Polyhedron(grid)",
                                              "the space dimension of grid "
                                              "exceeds the maximum allowed "
                                              "space dimension"),
               UNIVERSE) {
  add_constraints(grid.constraints());
}

bool
PPL::C_Polyhedron::poly_hull_assign_if_exact(const C_Polyhedron& y) {
  // Dimension-compatibility check.
  if (space_dimension() != y.space_dimension()) {
    throw_dimension_incompatible("poly_hull_assign_if_exact(y)", "y", y);
  }
#define USE_BHZ09 0
#define USE_BFT00 1
#if USE_BHZ09 // [BagnaraHZ09]
  return BHZ09_poly_hull_assign_if_exact(y);
#elif USE_BFT00 // [BemporadFT00TR].
  return BFT00_poly_hull_assign_if_exact(y);
#else // Old implementation.
  return PPL::poly_hull_assign_if_exact(*this, y);
#endif
#undef USE_BHZ09
#undef USE_BFT00
}


void
PPL::C_Polyhedron::positive_time_elapse_assign(const Polyhedron& y) {
  NNC_Polyhedron nnc_this(*this);
  nnc_this.positive_time_elapse_assign(y);
  *this = nnc_this;
}


/*! @satisfies PPL-SPEC-001665 */
void
PPL::C_Polyhedron::HPW01_extrapolation_assign(const C_Polyhedron& y) {
  if (space_dimension() != y.space_dimension()) {
    throw_dimension_incompatible("HPW01_extrapolation_assign(y)", "y", y);
  }
  if (this == &y) {
    return;
  }
  if (is_empty()) {
    *this = y;
    return;
  }
  if (y.is_empty() || space_dimension() == 0) {
    return;
  }
  C_Polyhedron hull(*this);
  hull.upper_bound_assign(y);
  const Constraint_System& facets = hull.minimized_constraints();
  const Generator_System& points = generators();
  Constraint_System kept;
  kept.set_space_dimension(space_dimension());
  for (const Constraint& c : facets) {
    bool touches = c.is_equality();
    if (!touches) {
      for (const Generator& g : points) {
        if (g.is_point() && Scalar_Products::sign(c, g) == 0) {
          touches = true;
          break;
        }
      }
    }
    if (touches) {
      kept.insert(c);
    }
  }
  C_Polyhedron result(kept, Recycle_Input());
  m_swap(result);
  PPL_ASSERT_HEAVY(OK());
}

/*! @satisfies PPL-SPEC-001666 */
void
PPL::C_Polyhedron::refine_with_chvatal_cuts(dimension_type max_pair_tests) {
  drop_some_non_integer_points();
  if (max_pair_tests == 0 || is_empty()) {
    return;
  }
  const Constraint_System& entry = minimized_constraints();
  Constraint_System cuts;
  dimension_type remaining = max_pair_tests;
  // Minimized closed systems store their equalities before inequalities.
  auto first = entry.begin();
  while (first != entry.end() && first->is_equality()) {
    ++first;
  }
  for (auto i = first; i != entry.end() && remaining != 0; ++i) {
    auto j = i;
    for (++j; j != entry.end() && remaining != 0; ++j) {
      --remaining;
      const Coefficient constant
        = i->inhomogeneous_term() + j->inhomogeneous_term();
      if (constant % 2 == 0) {
        continue;
      }
      Linear_Expression expression;
      expression.set_space_dimension(space_dimension());
      bool even = true;
      for (dimension_type k = 0; k < space_dimension(); ++k) {
        const Variable v(k);
        const Coefficient sum = i->coefficient(v) + j->coefficient(v);
        if (sum % 2 != 0) {
          even = false;
          break;
        }
        expression.set_coefficient(v, sum / 2);
      }
      if (even) {
        // Floor, including a negative odd constant, preserves integer points.
        PPL_DIRTY_TEMP_COEFFICIENT(rounded);
        div_2exp_assign_r(rounded, constant, 1, ROUND_DOWN);
        expression.set_inhomogeneous_term(rounded);
        cuts.insert(expression >= 0);
      }
    }
  }
  if (!cuts.empty()) {
    add_recycled_constraints(cuts);
  }
  PPL_ASSERT_HEAVY(OK());
}
