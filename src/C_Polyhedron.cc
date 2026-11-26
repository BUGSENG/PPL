/* C_Polyhedron class implementation (non-inline functions).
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
#include "C_Polyhedron_defs.hh"
#include "NNC_Polyhedron_defs.hh"
#include "Grid_defs.hh"
#include "algorithms.hh"
#include <optional>
#include <utility>
#include <vector>
#include "Scalar_Products_inlines.hh"

namespace PPL = Parma_Polyhedra_Library;

PPL::C_Polyhedron::C_Polyhedron(const NNC_Polyhedron& y, Complexity_Class)
  : Polyhedron(NECESSARILY_CLOSED, y.space_dimension(), UNIVERSE) {
  if (y.is_empty()) {
    // The topological closure of the empty set is empty.
    add_constraint(Constraint::zero_dim_false());
    return;
  }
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

/*!
  \brief Recycles a representable congruence system into its exact closed or
    NNC polyhedron.
  \param cgs Source descriptor or row system.
  @satisfies PPL-SPEC-001321
*/
PPL::C_Polyhedron::C_Polyhedron(const Congruence_System& cgs, Recycle_Input)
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
  const Constraint_System cs = grid.constraints();
  add_constraints(cs);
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
  C_Polyhedron result(std::move(kept));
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

/*! @satisfies PPL-SPEC-001667 */
void
PPL::C_Polyhedron::HH95_extrapolation_assign(const C_Polyhedron& y) {
  if (space_dimension() != y.space_dimension()) {
    throw_dimension_incompatible("HH95_extrapolation_assign(y)", "y", y);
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
  const Generator_System& generators = hull.minimized_generators();
  const Constraint_System& constraints = hull.minimized_constraints();
  std::vector<const Generator*> nonlines;
  std::vector<std::size_t> vertices;
  std::optional<C_Polyhedron> projected_old;
  for (const Generator& g : generators) {
    if (g.is_line()) {
      if (!projected_old) {
        projected_old.emplace(*this);
      }
      projected_old->add_generator(g);
    }
    else {
      if (g.is_point()) {
        vertices.push_back(nonlines.size());
      }
      nonlines.push_back(&g);
    }
  }
  const C_Polyhedron& old = projected_old ? *projected_old : *this;
  std::vector<const Constraint*> facets;
  for (const Constraint& c : constraints) {
    facets.push_back(&c);
  }
  std::vector<bool> is_old;
  is_old.reserve(vertices.size());
  for (const std::size_t k : vertices) {
    is_old.push_back(old.relation_with(*nonlines[k])
                    .implies(Poly_Gen_Relation::subsumes()));
  }
  // A pair's minimal face is determined by its common saturated facets.
  // Minimal generators avoid assuming simplicity or counting incident facets.
  std::vector<std::vector<bool>> saturates;
  saturates.reserve(nonlines.size());
  for (const Generator* const g : nonlines) {
    std::vector<bool> row;
    row.reserve(facets.size());
    for (const Constraint* const c : facets) {
      row.push_back(Scalar_Products::sign(*c, *g) == 0);
    }
    saturates.push_back(std::move(row));
  }
  Generator_System rays;
  rays.set_space_dimension(space_dimension());
  std::vector<std::size_t> common;
  common.reserve(facets.size());
  for (std::size_t i = 0; i < vertices.size(); ++i) {
    if (!is_old[i]) {
      continue;
    }
    for (std::size_t j = 0; j < vertices.size(); ++j) {
      if (is_old[j]) {
        continue;
      }
      const std::size_t a = vertices[i];
      const std::size_t b = vertices[j];
      common.clear();
      for (std::size_t f = 0; f < facets.size(); ++f) {
        if (saturates[a][f] && saturates[b][f]) {
          common.push_back(f);
        }
      }
      bool adjacent = true;
      for (std::size_t k = 0; k < nonlines.size(); ++k) {
        if (k == a || k == b) {
          continue;
        }
        bool in_face = true;
        for (const std::size_t f : common) {
          if (!saturates[k][f]) {
            in_face = false;
            break;
          }
        }
        if (in_face) {
          adjacent = false;
          break;
        }
      }
      if (adjacent) {
        const Generator& origin = *nonlines[a];
        const Generator& target = *nonlines[b];
        PPL_DIRTY_TEMP_COEFFICIENT(common_divisor);
        PPL_DIRTY_TEMP_COEFFICIENT(target_scale);
        PPL_DIRTY_TEMP_COEFFICIENT(origin_scale);
        gcd_assign(common_divisor, origin.divisor(), target.divisor());
        exact_div_assign(target_scale, origin.divisor(), common_divisor);
        exact_div_assign(origin_scale, target.divisor(), common_divisor);
        Linear_Expression direction(target.expression());
        Linear_Expression base(origin.expression());
        // Divisors scale coordinates; they are not displacement coordinates.
        direction.set_inhomogeneous_term(Coefficient_zero());
        base.set_inhomogeneous_term(Coefficient_zero());
        direction.linear_combine(base, target_scale, -origin_scale);
        rays.insert(ray(direction));
      }
    }
  }
  if (!rays.empty()) {
    hull.add_recycled_generators(rays);
  }
  m_swap(hull);
  PPL_ASSERT_HEAVY(OK());
}
